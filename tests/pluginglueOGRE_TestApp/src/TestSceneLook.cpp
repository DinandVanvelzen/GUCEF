/*
 *  pluginglueOGRE_TestApp: Tests of the scene look data and of the CPU math of the scene look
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

#ifndef GUCEF_TEST_FRAMEWORK_H
#include "gucef_test_framework.h"
#define GUCEF_TEST_FRAMEWORK_H
#endif /* GUCEF_TEST_FRAMEWORK_H ? */

#ifndef GUCEF_CORE_H
#include "gucefCORE.h"
#define GUCEF_CORE_H
#endif /* GUCEF_CORE_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRE_CLOOKSETTINGS_H
#include "pluginglueOGRE_CLookSettings.h"
#define GUCEF_PLUGINGLUE_OGRE_CLOOKSETTINGS_H
#endif /* GUCEF_PLUGINGLUE_OGRE_CLOOKSETTINGS_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRE_CSCENELOOKDEFINITION_H
#include "pluginglueOGRE_CSceneLookDefinition.h"
#define GUCEF_PLUGINGLUE_OGRE_CSCENELOOKDEFINITION_H
#endif /* GUCEF_PLUGINGLUE_OGRE_CSCENELOOKDEFINITION_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRE_CEXPOSUREMATH_H
#include "pluginglueOGRE_CExposureMath.h"
#define GUCEF_PLUGINGLUE_OGRE_CEXPOSUREMATH_H
#endif /* GUCEF_PLUGINGLUE_OGRE_CEXPOSUREMATH_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRE_CCOLOURGRADINGLUT_H
#include "pluginglueOGRE_CColourGradingLut.h"
#define GUCEF_PLUGINGLUE_OGRE_CCOLOURGRADINGLUT_H
#endif /* GUCEF_PLUGINGLUE_OGRE_CCOLOURGRADINGLUT_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRE_CATMOSPHEREMODEL_H
#include "pluginglueOGRE_CAtmosphereModel.h"
#define GUCEF_PLUGINGLUE_OGRE_CATMOSPHEREMODEL_H
#endif /* GUCEF_PLUGINGLUE_OGRE_CATMOSPHEREMODEL_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRE_CCLOUDNOISE_H
#include "pluginglueOGRE_CCloudNoise.h"
#define GUCEF_PLUGINGLUE_OGRE_CCLOUDNOISE_H
#endif /* GUCEF_PLUGINGLUE_OGRE_CCLOUDNOISE_H ? */

#ifndef GUCEF_MT_GUCEFMT_H
#include "gucefMT.h"
#define GUCEF_MT_GUCEFMT_H
#endif /* GUCEF_MT_GUCEFMT_H ? */

#ifndef GUCEF_VFS_H
#include "gucefVFS.h"
#define GUCEF_VFS_H
#endif /* GUCEF_VFS_H ? */

#include <math.h>
#include <stdio.h>
#include <limits>

#include "TestSupport.h"
#include "TestSceneLook.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

using namespace GUCEF;

#define ERRORHERE       GUCEF_TESTFW_ERRORHERE
#define ASSERT_TRUE(t)  GUCEF_TESTFW_ASSERT_TRUE(t)
#define ASSERT_FALSE(t) GUCEF_TESTFW_ASSERT_FALSE(t)

/*-------------------------------------------------------------------------//
//                                                                         //
//      TESTS                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

typedef PLUGINGLUE::OGRE::CLookSettings TSettings;
typedef PLUGINGLUE::OGRE::CColourGradingLut TLut;
typedef PLUGINGLUE::OGRE::CSceneLookDefinition TDefinition;
typedef PLUGINGLUE::OGRE::CExposureMath TExposure;
typedef PLUGINGLUE::OGRE::CAtmosphereModel TAtmosphere;
typedef PLUGINGLUE::OGRE::CCloudNoise TNoise;

bool
Near( Float64 a, Float64 b, Float64 tolerance )
{
    if ( ::fabs( a - b ) <= tolerance )
        return true;
    GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "SceneLook mismatch: " << a << " against " << b << ", tolerance " << tolerance );
    return false;
}

void
Report( const char* name, Float64 value )
{GUCEF_TRACE;

    GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "SceneLook measured: " << name << " = " << value );
}

bool
LoadJsonCodec( void )
{GUCEF_TRACE;

    CORE::CDStoreCodecRegistry::TDStoreCodecPtr codec;
    CORE::CDStoreCodecRegistry& registry = CORE::CCoreGlobal::Instance()->GetDStoreCodecRegistry();
    if ( registry.TryLookup( "json", codec, false ) && !codec.IsNULL() )
        return true;
    CORE::CPluginControl& pluginControl = CORE::CCoreGlobal::Instance()->GetPluginControl();
    if ( !pluginControl.AddPluginFromDir( "$MODULEDIR$/dstorepluginJSONPARSER", "test", true ) )
        pluginControl.AddPluginFromDir( "$MODULEDIR$/dstorepluginJSONPARSER_d", "test", true );
    return registry.TryLookup( "json", codec, false ) && !codec.IsNULL();
}

/** The settings of the grey card scene: no tonemapper, every grading value neutral */
TSettings
NeutralSettings( void )
{
    TSettings settings;
    settings.tonemapper = TSettings::TONEMAPPER_NONE;
    return settings;
}

/** Runs the whole chain on a grey value and gives the red channel */
Float64
EvaluateGrey( const TSettings& settings, Float32 value )
{GUCEF_TRACE;

    TLut lut;
    CORE::CString problem;
    const Float32 in[ 3 ] = { value, value, value };
    Float32 out[ 3 ] = { -1.0f, -1.0f, -1.0f };
    if ( !lut.Evaluate( settings, in, out, problem ) )
        return -1000.0;
    return out[ 0 ];
}


/** Runs the whole chain on a colour */
void
EvaluateColour( const TSettings& settings, Float32 r, Float32 g, Float32 b, Float32 out[ 3 ] )
{GUCEF_TRACE;

    TLut lut;
    CORE::CString problem;
    const Float32 in[ 3 ] = { r, g, b };
    out[ 0 ] = out[ 1 ] = out[ 2 ] = -1000.0f;
    lut.Evaluate( settings, in, out, problem );
}

/** The three channels of a colour against reference values */
bool
NearColour( const Float32 out[ 3 ], Float64 r, Float64 g, Float64 b, Float64 tolerance )
{
    return Near( out[ 0 ], r, tolerance ) && Near( out[ 1 ], g, tolerance ) && Near( out[ 2 ], b, tolerance );
}

/** Trilinear lookup in a baked table, red fastest, the table indexed by the shaper encoded value */
void
SampleBaked( const TLut::TFloatVector& texels, const Float32 rgbIn[ 3 ], Float32 rgbOut[ 3 ] )
{GUCEF_TRACE;

    const UInt32 size = TLut::LutSize;
    Float64 coord[ 3 ];
    UInt32 base[ 3 ];
    for ( UInt32 i=0; i<3; ++i )
    {
        coord[ i ] = TLut::ShaperEncode( rgbIn[ i ] ) * ( size - 1 );
        base[ i ] = (UInt32) coord[ i ];
        if ( base[ i ] > size - 2 )
            base[ i ] = size - 2;
    }
    for ( UInt32 c=0; c<3; ++c )
    {
        Float64 result = 0.0;
        for ( UInt32 corner=0; corner<8; ++corner )
        {
            const UInt32 d[ 3 ] = { corner & 1, ( corner >> 1 ) & 1, ( corner >> 2 ) & 1 };
            Float64 weight = 1.0;
            for ( UInt32 i=0; i<3; ++i )
            {
                const Float64 t = coord[ i ] - base[ i ];
                weight *= d[ i ] ? t : 1.0 - t;
            }
            const size_t index = ( ( (size_t) ( base[ 2 ] + d[ 2 ] ) * size + ( base[ 1 ] + d[ 1 ] ) ) * size + ( base[ 0 ] + d[ 0 ] ) ) * 3 + c;
            result += weight * texels[ index ];
        }
        rgbOut[ c ] = (Float32) result;
    }
}

Float64
SrgbByte( Float64 linear )
{
    const Float64 encoded = linear <= 0.0031308 ? linear * 12.92 : 1.055 * ::pow( linear, 1.0 / 2.4 ) - 0.055;
    return ::floor( encoded * 255.0 + 0.5 );
}

/** A volume of a box with the exposure of its look set */
TDefinition::SVolume
MakeVolume( Float32 extent, Float32 ev100, Float32 blendDistance, Float32 priority, Float32 weight )
{
    TDefinition::SVolume volume;
    volume.node = "volume";
    volume.extents[ 0 ] = volume.extents[ 1 ] = volume.extents[ 2 ] = extent;
    volume.blendDistance = blendDistance;
    volume.priority = priority;
    volume.weight = weight;
    volume.look.overrides = TSettings::OVERRIDE_EXPOSURE;
    volume.look.exposureEv100 = ev100;
    return volume;
}

Float64
BlendedEv( const TDefinition& definition, Float32 x, Float32 y, Float32 z )
{GUCEF_TRACE;

    const Float32 camera[ 3 ] = { x, y, z };
    TSettings out;
    CORE::CString problem;
    if ( !definition.Blend( camera, out, problem ) )
        return -1000.0;
    return out.exposureEv100;
}

bool
SameLook( const TSettings& a, const TSettings& b )
{
    if ( a.overrides != b.overrides || a.exposureMode != b.exposureMode || a.tonemapper != b.tonemapper || a.centreWeighted != b.centreWeighted ||
         a.exposureEv100 != b.exposureEv100 || a.exposureMinEv100 != b.exposureMinEv100 || a.exposureMaxEv100 != b.exposureMaxEv100 ||
         a.exposureCompensation != b.exposureCompensation || a.adaptationSpeedUp != b.adaptationSpeedUp || a.adaptationSpeedDown != b.adaptationSpeedDown ||
         a.histogramLowPercent != b.histogramLowPercent || a.histogramHighPercent != b.histogramHighPercent ||
         a.filmSlope != b.filmSlope || a.filmToe != b.filmToe || a.filmShoulder != b.filmShoulder || a.filmBlackClip != b.filmBlackClip ||
         a.filmWhiteClip != b.filmWhiteClip || a.whiteTemperature != b.whiteTemperature || a.whiteTint != b.whiteTint ||
         a.customCurveGamma != b.customCurveGamma || a.blueCorrection != b.blueCorrection || a.expandGamut != b.expandGamut ||
         a.whiteBalanceModel != b.whiteBalanceModel || a.highlightsMax != b.highlightsMax ||
         a.shadowsMax != b.shadowsMax || a.highlightsMin != b.highlightsMin || a.hueShift != b.hueShift ||
         a.gradingLutTexture != b.gradingLutTexture || a.gradingLutIntensity != b.gradingLutIntensity || a.bloomIntensity != b.bloomIntensity ||
         a.bloomThreshold != b.bloomThreshold || a.bloomScatter != b.bloomScatter || a.bloomKernel != b.bloomKernel ||
         a.vignetteIntensity != b.vignetteIntensity || a.vignetteSmoothness != b.vignetteSmoothness )
        return false;
    for ( UInt32 i=0; i<4; ++i )
    {
        if ( a.saturation[ i ] != b.saturation[ i ] || a.contrast[ i ] != b.contrast[ i ] || a.gamma[ i ] != b.gamma[ i ] ||
             a.gain[ i ] != b.gain[ i ] || a.offset[ i ] != b.offset[ i ] )
            return false;
        for ( UInt32 v=0; v<TSettings::RANGEVALUE_COUNT; ++v )
            if ( a.shadows[ v ][ i ] != b.shadows[ v ][ i ] || a.midtones[ v ][ i ] != b.midtones[ v ][ i ] || a.highlights[ v ][ i ] != b.highlights[ v ][ i ] )
                return false;
    }
    for ( UInt32 i=0; i<3; ++i )
        if ( a.colourFilter[ i ] != b.colourFilter[ i ] || a.bloomTint[ i ] != b.bloomTint[ i ] || a.vignetteColour[ i ] != b.vignetteColour[ i ] )
            return false;
    return true;
}

/** Settings with a non-default value in every group and nearly every member */
TSettings
MakeBusyLook( void )
{
    TSettings s;
    s.overrides = TSettings::OVERRIDE_EXPOSURE | TSettings::OVERRIDE_GRADING | TSettings::OVERRIDE_TONEMAP | TSettings::OVERRIDE_BLOOM | TSettings::OVERRIDE_VIGNETTE;
    s.exposureMode = TSettings::EXPOSUREMODE_AUTO_HISTOGRAM;
    s.exposureEv100 = 9.907f; s.exposureMinEv100 = -2.5f; s.exposureMaxEv100 = 14.25f; s.exposureCompensation = 1.0f;
    s.adaptationSpeedUp = 2.0f; s.adaptationSpeedDown = 0.5f; s.histogramLowPercent = 15.0f; s.histogramHighPercent = 85.0f;
    s.centreWeighted = true;
    s.tonemapper = TSettings::TONEMAPPER_ACES;
    s.filmSlope = 0.91f; s.filmToe = 0.5f; s.filmShoulder = 0.3f; s.filmBlackClip = 0.01f; s.filmWhiteClip = 0.05f;
    s.whiteTemperature = 7200.0f; s.whiteTint = -0.25f; s.whiteBalanceModel = TSettings::WHITEBALANCE_UNITY;
    s.customCurveGamma = 1.2f; s.blueCorrection = 0.45f; s.expandGamut = 0.75f; s.highlightsMax = 0.9f;
    s.saturation[ 0 ] = 1.1f; s.saturation[ 3 ] = 0.9f; s.contrast[ 1 ] = 1.2f; s.gamma[ 2 ] = 0.95f; s.gain[ 0 ] = 1.05f; s.offset[ 1 ] = 0.01f;
    s.shadows[ TSettings::RANGEVALUE_SATURATION ][ 2 ] = 0.8f;
    s.midtones[ TSettings::RANGEVALUE_GAMMA ][ 0 ] = 1.1f;
    s.highlights[ TSettings::RANGEVALUE_OFFSET ][ 3 ] = -0.02f;
    s.shadowsMax = 0.1f; s.highlightsMin = 0.6f;
    s.colourFilter[ 0 ] = 1.0f; s.colourFilter[ 1 ] = 0.9f; s.colourFilter[ 2 ] = 0.8f;
    s.hueShift = 12.5f;
    s.gradingLutTexture = "grade_lut.png"; s.gradingLutIntensity = 0.75f;
    s.bloomIntensity = 0.675f; s.bloomThreshold = 1.25f; s.bloomScatter = 0.6f; s.bloomTint[ 0 ] = 0.9f; s.bloomKernel = 1;
    s.vignetteIntensity = 0.4f; s.vignetteSmoothness = 0.35f; s.vignetteColour[ 2 ] = 0.1f;
    s.notConverted.SetAttribute( "AmbientOcclusionIntensity", 3 );
    return s;
}

}

void
PerformSceneLookTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( "pluginglueOGRE.SceneLook" );

    GUCEF_TESTFW_TESTCASE( "Exposure math: EV100 of a luminance, the exposure scale, the physical camera and the Lambert grey card" )
        try
        {
            ASSERT_TRUE( TExposure::IsImplemented() );
            ASSERT_TRUE( Near( TExposure::Ev100FromLuminance( 1.0f ), 3.0, 1.0e-5 ) );                  // log2( 100 / 12.5 )
            ASSERT_TRUE( Near( TExposure::Ev100FromLuminance( 12.5f ), 6.643856, 1.0e-4 ) );            // log2( 100 )
            ASSERT_TRUE( Near( TExposure::LuminanceFromEv100( 3.0f ), 1.0, 1.0e-5 ) );
            ASSERT_TRUE( Near( TExposure::LuminanceFromEv100( TExposure::Ev100FromLuminance( 250.0f ) ), 250.0, 1.0e-2 ) );
            ASSERT_TRUE( Near( TExposure::ExposureScale( 15.0f, 0.0f ) / 2.5431e-5, 1.0, 1.0e-4 ) );
            ASSERT_TRUE( Near( TExposure::ExposureScale( 15.0f, 1.0f ) / ( 2.0 * 2.5431e-5 ), 1.0, 1.0e-4 ) );
            ASSERT_TRUE( Near( TExposure::Ev100FromCamera( 4.0f, 1.0f / 60.0f, 100.0f ), 9.907, 1.0e-3 ) );
            ASSERT_TRUE( Near( TExposure::Ev100FromCamera( 4.0f, 1.0f / 60.0f, 200.0f ), 8.907, 1.0e-3 ) );

            // albedo 0.18 under 100,000 lux at EV100 15
            const Float64 lambert = TExposure::ExposedLambert( 0.18f, 100000.0f, 15.0f, 0.0f );
            Report( "grey card before tonemapping", lambert );
            ASSERT_TRUE( Near( lambert, 0.14571, 1.0e-4 ) );
            ASSERT_TRUE( 107.0 == SrgbByte( lambert ) );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Exposure math: adaptation, metering and the limits" )
        try
        {
            // from EV 10 to a target of 12 with speed 3 over 0.1 s: a darker image uses the speed down
            const Float32 darker = TExposure::AdaptEv100( 10.0f, 12.0f, 3.0f, 3.0f, 0.1f );
            ASSERT_TRUE( Near( darker, 10.5184, 1.0e-3 ) );
            ASSERT_TRUE( Near( TExposure::AdaptEv100( 10.0f, 12.0f, 9.0f, 3.0f, 0.1f ), 10.5184, 1.0e-3 ) );     // speed up is not used
            ASSERT_TRUE( Near( TExposure::AdaptEv100( 12.0f, 10.0f, 3.0f, 9.0f, 0.1f ), 11.4816, 1.0e-3 ) );     // a brighter image uses the speed up
            ASSERT_TRUE( 12.0f == TExposure::AdaptEv100( 10.0f, 12.0f, 3.0f, 0.0f, 0.1f ) );                  // speed 0: immediate
            ASSERT_TRUE( 10.0f == TExposure::AdaptEv100( 10.0f, 12.0f, 3.0f, 3.0f, 0.0f ) );                   // no time, no change
            Float32 ev = 10.0f;
            for ( UInt32 i=0; i<600; ++i )
                ev = TExposure::AdaptEv100( ev, 12.0f, 3.0f, 3.0f, 0.016f );
            ASSERT_TRUE( Near( ev, 12.0, 1.0e-3 ) );                                                           // converges

            ASSERT_TRUE( Near( TExposure::TargetEv100( 1.0f, -10.0f, 20.0f ), 3.0, 1.0e-5 ) );
            ASSERT_TRUE( 5.0f == TExposure::TargetEv100( 1.0f, 5.0f, 20.0f ) );                                // clamped up
            ASSERT_TRUE( 2.0f == TExposure::TargetEv100( 1.0f, -10.0f, 2.0f ) );                               // clamped down
            ASSERT_TRUE( -10.0f == TExposure::TargetEv100( 0.0f, -10.0f, 20.0f ) );                            // a black frame meters as the darkest scene
            ASSERT_TRUE( 4.0f == TExposure::TargetEv100( 1.0f, 4.0f, 4.0f ) );                                 // min == max: the fixed exposure
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Colour grading LUT: the shaper, neutral grading without tonemapper, clipping and the baked table" )
        try
        {
            ASSERT_TRUE( Near( TLut::ShaperEncode( 0.18f ), 0.5, 1.0e-6 ) );
            ASSERT_TRUE( Near( TLut::ShaperDecode( 0.5f ), 0.18, 1.0e-6 ) );
            ASSERT_TRUE( Near( TLut::ShaperEncode( TLut::ShaperDecode( 0.8f ) ), 0.8, 1.0e-5 ) );
            ASSERT_TRUE( Near( TLut::ShaperDecode( 1.0f ), 0.18 * 4096.0, 1.0e-2 ) );
            ASSERT_TRUE( 0.0f == TLut::ShaperEncode( 0.0f ) );

            const TSettings neutral = NeutralSettings();
            ASSERT_TRUE( Near( EvaluateGrey( neutral, 0.18f ), 0.18, 1.0f / 255.0f ) );
            // the white balance of Unreal at its reference setting adapts the 6500 K white of its formulas to D65: the default look moves a grey by less than 0.1 percent
            ASSERT_TRUE( Near( EvaluateGrey( neutral, 0.5f ), 0.5, 5.0e-4 ) );
            ASSERT_TRUE( 1.0 == EvaluateGrey( neutral, 4.0f ) );
            ASSERT_TRUE( 0.0 == EvaluateGrey( neutral, 0.0f ) );

            // a colour keeps its ratios through the colour space round trip
            TLut lut;
            CORE::CString problem;
            const Float32 colour[ 3 ] = { 0.4f, 0.2f, 0.05f };
            Float32 out[ 3 ];
            ASSERT_TRUE( lut.Evaluate( neutral, colour, out, problem ) );
            ASSERT_TRUE( Near( out[ 0 ], 0.4, 5.0e-4 ) && Near( out[ 1 ], 0.2, 5.0e-4 ) && Near( out[ 2 ], 0.05, 5.0e-4 ) );

            // the baked table
            ASSERT_FALSE( lut.IsBaked() );
            ASSERT_TRUE( lut.Bake( neutral, problem ) );
            ASSERT_TRUE( lut.IsBaked() );
            ASSERT_TRUE( 32 * 32 * 32 * 3 == lut.GetTexels().size() );
            // a texel is the chain of its decoded colour
            const UInt32 probes[ 3 ][ 3 ] = { { 0, 0, 0 }, { 15, 20, 31 }, { 31, 5, 17 } };
            for ( UInt32 p=0; p<3; ++p )
            {
                const Float32 in[ 3 ] = { TLut::ShaperDecode( probes[ p ][ 0 ] / 31.0f ), TLut::ShaperDecode( probes[ p ][ 1 ] / 31.0f ), TLut::ShaperDecode( probes[ p ][ 2 ] / 31.0f ) };
                ASSERT_TRUE( lut.Evaluate( neutral, in, out, problem ) );
                const size_t index = ( ( (size_t) probes[ p ][ 2 ] * 32 + probes[ p ][ 1 ] ) * 32 + probes[ p ][ 0 ] ) * 3;
                ASSERT_TRUE( out[ 0 ] == lut.GetTexels()[ index ] && out[ 1 ] == lut.GetTexels()[ index + 1 ] && out[ 2 ] == lut.GetTexels()[ index + 2 ] );
            }
            // sampling the table of a neutral grading: log interpolation of a linear ramp stays close
            const Float32 mid[ 3 ] = { 0.18f, 0.18f, 0.18f };
            Float32 sampled[ 3 ];
            SampleBaked( lut.GetTexels(), mid, sampled );
            Report( "neutral table sampled at 0.18", sampled[ 0 ] );
            ASSERT_TRUE( Near( sampled[ 0 ], 0.18, 0.01 ) );
            const Float32 dark[ 3 ] = { 0.01f, 0.01f, 0.01f };
            SampleBaked( lut.GetTexels(), dark, sampled );
            ASSERT_TRUE( Near( sampled[ 0 ], 0.01, 0.002 ) );

            // a setting that is not finite fails the bake
            TSettings broken = neutral;
            broken.exposureCompensation = std::numeric_limits< Float32 >::quiet_NaN();
            ASSERT_FALSE( lut.Bake( broken, problem ) );
            ASSERT_FALSE( problem.IsNULLOrEmpty() );
            const Float32 nan3[ 3 ] = { std::numeric_limits< Float32 >::quiet_NaN(), 1.0f, 1.0f };
            ASSERT_FALSE( lut.Evaluate( neutral, nan3, out, problem ) );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Colour grading LUT: white balance, contrast, saturation, gain, gamma and hue shift" )
        try
        {
            TLut lut;
            CORE::CString problem;
            const TSettings neutral = NeutralSettings();

            // the white balance of Unreal at the reference temperature is the adaptation from the 6500 K white of the
            // engine formulas to the white D65: it is not the identity, the reference is the independent evaluation of the
            // published formulas (double precision, ws21b2_ref.py of the work package)
            TSettings balance = neutral;
            balance.whiteTemperature = 6500.0f;
            balance.whiteTint = 0.0f;
            const Float32 grey[ 3 ] = { 0.18f, 0.18f, 0.18f };
            Float32 out[ 3 ];
            EvaluateColour( balance, 0.18f, 0.18f, 0.18f, out );
            ASSERT_TRUE( NearColour( out, 0.180098217, 0.179954042, 0.180166144, 2.0e-6 ) );
            EvaluateColour( balance, 0.4f, 0.2f, 0.05f, out );
            ASSERT_TRUE( NearColour( out, 0.400143979, 0.199948334, 0.050064350, 2.0e-6 ) );
            // daylight locus (from 4000 K), Planckian locus (below 4000 K) and the tint along the isotherm
            balance.whiteTemperature = 4500.0f;
            EvaluateColour( balance, 0.4f, 0.2f, 0.05f, out );
            ASSERT_TRUE( NearColour( out, 0.334294388, 0.210129971, 0.091266027, 2.0e-6 ) );
            EvaluateColour( balance, 0.18f, 0.18f, 0.18f, out );
            ASSERT_TRUE( NearColour( out, 0.133218642, 0.186487058, 0.286823519, 2.0e-6 ) );
            balance.whiteTemperature = 8500.0f;
            balance.whiteTint = 0.3f;
            EvaluateColour( balance, 0.4f, 0.2f, 0.05f, out );
            ASSERT_TRUE( NearColour( out, 0.491280957, 0.181296121, 0.043006856, 2.0e-6 ) );
            balance.whiteTemperature = 3200.0f;
            balance.whiteTint = -0.5f;
            EvaluateColour( balance, 0.4f, 0.2f, 0.05f, out );
            ASSERT_TRUE( NearColour( out, 0.167992384, 0.266631529, 0.101173654, 2.0e-6 ) );
            balance.whiteTemperature = 12000.0f;
            balance.whiteTint = 0.0f;
            EvaluateColour( balance, 0.4f, 0.2f, 0.05f, out );
            ASSERT_TRUE( NearColour( out, 0.461921555, 0.194621376, 0.024156526, 2.0e-6 ) );
            // a light bluer than the reference makes grey warmer (more red than blue) and the other way round
            balance.whiteTemperature = 8500.0f;
            ASSERT_TRUE( lut.Evaluate( balance, grey, out, problem ) );
            ASSERT_TRUE( out[ 0 ] > out[ 1 ] && out[ 1 ] > out[ 2 ] );
            balance.whiteTemperature = 4500.0f;
            ASSERT_TRUE( lut.Evaluate( balance, grey, out, problem ) );
            ASSERT_TRUE( out[ 2 ] > out[ 0 ] );

            // the white balance of Unity: the LMS balance of its White Balance override, temperature and tint -100 to +100
            TSettings unity = neutral;
            unity.whiteBalanceModel = TSettings::WHITEBALANCE_UNITY;
            unity.whiteTemperature = 0.0f; unity.whiteTint = 0.0f;
            EvaluateColour( unity, 0.4f, 0.2f, 0.05f, out );
            ASSERT_TRUE( NearColour( out, 0.400000119, 0.199999767, 0.050000763, 2.0e-6 ) );
            unity.whiteTemperature = 30.0f; unity.whiteTint = -20.0f;
            EvaluateColour( unity, 0.4f, 0.2f, 0.05f, out );
            ASSERT_TRUE( NearColour( out, 0.406852308, 0.208159359, 0.025332705, 2.0e-6 ) );
            EvaluateColour( unity, 0.18f, 0.18f, 0.18f, out );
            ASSERT_TRUE( NearColour( out, 0.182611329, 0.187163491, 0.122911200, 2.0e-6 ) );
            unity.whiteTemperature = -50.0f; unity.whiteTint = 40.0f;
            EvaluateColour( unity, 0.4f, 0.2f, 0.05f, out );
            ASSERT_TRUE( NearColour( out, 0.329971089, 0.203210187, 0.183242934, 2.0e-6 ) );
            unity.whiteTemperature = 100.0f; unity.whiteTint = 100.0f;
            EvaluateColour( unity, 0.4f, 0.2f, 0.05f, out );
            ASSERT_TRUE( NearColour( out, 0.673071291, 0.151177397, 0.026478941, 2.0e-6 ) );
            // the temperature of Unity is not a temperature in kelvin: 6500 is not neutral for it, a validation of the Unreal model does not apply
            unity.whiteTemperature = 0.0f; unity.whiteTint = 0.0f;
            ASSERT_TRUE( unity.Validate( problem ) );

            // contrast 1.4 (Unity +40) leaves mid grey where it is and opens up the rest
            TSettings contrast = neutral;
            for ( UInt32 i=0; i<3; ++i )
                contrast.contrast[ i ] = 1.4f;
            ASSERT_TRUE( Near( EvaluateGrey( contrast, 0.18f ), 0.18, 1.0e-3 ) );
            ASSERT_TRUE( EvaluateGrey( contrast, 0.36f ) > 0.36 );
            ASSERT_TRUE( EvaluateGrey( contrast, 0.09f ) < 0.09 );

            // saturation 1 is the identity, saturation 0 gives the luminance
            TSettings saturation = neutral;
            const Float32 colour[ 3 ] = { 0.4f, 0.2f, 0.05f };
            ASSERT_TRUE( lut.Evaluate( saturation, colour, out, problem ) );
            ASSERT_TRUE( Near( out[ 0 ], 0.4, 5.0e-4 ) );
            for ( UInt32 i=0; i<3; ++i )
                saturation.saturation[ i ] = 0.0f;
            ASSERT_TRUE( lut.Evaluate( saturation, colour, out, problem ) );
            ASSERT_TRUE( Near( out[ 0 ], out[ 1 ], 1.0e-4 ) && Near( out[ 1 ], out[ 2 ], 1.0e-4 ) );
            const Float64 luminance = 0.2126 * 0.4 + 0.7152 * 0.2 + 0.0722 * 0.05;
            ASSERT_TRUE( Near( out[ 1 ], luminance, 0.01 ) );

            // gain, offset and gamma
            TSettings gain = neutral;
            gain.gain[ 3 ] = 2.0f;
            ASSERT_TRUE( Near( EvaluateGrey( gain, 0.18f ), 0.36, 1.0e-3 ) );
            TSettings offset = neutral;
            offset.offset[ 3 ] = 0.1f;
            ASSERT_TRUE( Near( EvaluateGrey( offset, 0.18f ), 0.28, 1.0e-3 ) );
            TSettings gamma = neutral;
            gamma.gamma[ 3 ] = 2.0f;
            ASSERT_TRUE( Near( EvaluateGrey( gamma, 0.25f ), 0.5, 1.0e-3 ) );

            // a range that is graded: shadows halved only where the luminance is low
            TSettings range = neutral;
            range.shadows[ TSettings::RANGEVALUE_GAIN ][ 3 ] = 0.5f;
            ASSERT_TRUE( Near( EvaluateGrey( range, 0.01f ), 0.005, 1.0e-3 ) );
            ASSERT_TRUE( Near( EvaluateGrey( range, 0.5f ), 0.5, 1.0e-3 ) );

            // the grade of Unreal: global and range values are combined (vectors multiplied, offsets added) before they are applied,
            // the three results are weighed by the luminance of the colour that goes in; reference: the published ColorCorrect
            TSettings graded = neutral;
            graded.whiteTemperature = 6500.0f;
            const Float32 globalSat[ 4 ] = { 1.2f, 1.2f, 1.2f, 1.0f }, globalCon[ 4 ] = { 1.3f, 1.3f, 1.3f, 1.0f }, globalGam[ 4 ] = { 1.1f, 1.1f, 1.1f, 1.0f };
            const Float32 globalGain[ 4 ] = { 1.1f, 1.0f, 0.9f, 1.2f }, globalOff[ 4 ] = { 0.01f, 0.0f, -0.01f, 0.02f };
            for ( UInt32 i=0; i<4; ++i )
            {
                graded.saturation[ i ] = globalSat[ i ]; graded.contrast[ i ] = globalCon[ i ]; graded.gamma[ i ] = globalGam[ i ];
                graded.gain[ i ] = globalGain[ i ]; graded.offset[ i ] = globalOff[ i ];
            }
            for ( UInt32 i=0; i<3; ++i )
            {
                graded.shadows[ TSettings::RANGEVALUE_SATURATION ][ i ] = 0.7f;
                graded.shadows[ TSettings::RANGEVALUE_GAIN ][ i ] = 0.8f;
                graded.highlights[ TSettings::RANGEVALUE_CONTRAST ][ i ] = 0.9f;
                graded.highlights[ TSettings::RANGEVALUE_GAMMA ][ i ] = 1.2f;
            }
            graded.shadows[ TSettings::RANGEVALUE_OFFSET ][ 3 ] = 0.005f;
            graded.shadowsMax = 0.09f; graded.highlightsMin = 0.5f; graded.highlightsMax = 0.8f;
            EvaluateColour( graded, 0.3f, 0.15f, 0.04f, out );
            ASSERT_TRUE( NearColour( out, 0.598316393, 0.208286893, 0.007513833, 2.0e-5 ) );
            EvaluateColour( graded, 0.04f, 0.02f, 0.01f, out );
            ASSERT_TRUE( NearColour( out, 0.080301888, 0.038539946, 0.019064290, 2.0e-5 ) );
            EvaluateColour( graded, 1.2f, 0.8f, 0.5f, out );
            ASSERT_TRUE( NearColour( out, 1.0, 1.0, 0.621837747, 2.0e-5 ) );
            EvaluateColour( graded, 0.9f, 0.6f, 0.3f, out );
            ASSERT_TRUE( NearColour( out, 1.0, 0.987753172, 0.321034155, 2.0e-5 ) );

            // the colour filter and the hue shift keep grey on its axis or tint it
            TSettings filter = neutral;
            filter.colourFilter[ 2 ] = 0.5f;
            ASSERT_TRUE( lut.Evaluate( filter, grey, out, problem ) );
            ASSERT_TRUE( Near( out[ 2 ], 0.09, 1.0e-3 ) && Near( out[ 0 ], 0.18, 1.0e-3 ) );
            TSettings hue = neutral;
            hue.hueShift = 90.0f;
            ASSERT_TRUE( Near( EvaluateGrey( hue, 0.18f ), 0.18, 1.0e-3 ) );
            ASSERT_TRUE( lut.Evaluate( hue, colour, out, problem ) );
            ASSERT_TRUE( !Near( out[ 0 ], 0.4, 0.01 ) );
            hue.hueShift = 360.0f;
            ASSERT_TRUE( lut.Evaluate( hue, colour, out, problem ) );
            ASSERT_TRUE( Near( out[ 0 ], 0.4, 1.0e-3 ) && Near( out[ 1 ], 0.2, 1.0e-3 ) && Near( out[ 2 ], 0.05, 1.0e-3 ) );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Colour grading LUT: ACES 1.0 RRT and sRGB ODT against the output of the Academy CTL" )
        try
        {
            TSettings aces = NeutralSettings();
            aces.tonemapper = TSettings::TONEMAPPER_ACES;
            TLut lut;
            CORE::CString problem;

            // reference values: the Academy aces-dev v1.3 CTL ( RRT.ctl, ODT.Academy.sRGB_100nits_dim.ctl ) transcribed in a
            // scratch script, Rec.709 linear scene colour in, display linear Rec.709 out
            struct SReference { Float32 in[ 3 ]; Float32 out[ 3 ]; };
            const SReference references[] = {
                { { 0.18f, 0.18f, 0.18f }, { 0.104064f, 0.104064f, 0.104064f } },
                { { 1.0f, 1.0f, 1.0f }, { 0.624316f, 0.624316f, 0.624316f } },
                { { 4.0f, 4.0f, 4.0f }, { 0.901268f, 0.901268f, 0.901268f } },
                { { 0.01f, 0.01f, 0.01f }, { 0.000993f, 0.000993f, 0.000993f } },
                { { 0.18f, 0.05f, 0.02f }, { 0.082222f, 0.015393f, 0.004491f } },
                { { 0.02f, 0.1f, 0.4f }, { 0.000000f, 0.041961f, 0.279374f } },
                { { 0.5f, 0.4f, 0.1f }, { 0.371642f, 0.297376f, 0.061021f } },
                { { 16.0f, 8.0f, 2.0f }, { 1.000000f, 0.967631f, 0.863265f } }
            };
            Float64 worst = 0.0;
            for ( UInt32 r=0; r<(UInt32) ( sizeof( references ) / sizeof( references[ 0 ] ) ); ++r )
            {
                Float32 out[ 3 ];
                ASSERT_TRUE( lut.Evaluate( aces, references[ r ].in, out, problem ) );
                for ( UInt32 c=0; c<3; ++c )
                {
                    const Float64 error = ::fabs( (Float64) out[ c ] - references[ r ].out[ c ] );
                    if ( error > worst )
                        worst = error;
                    ASSERT_TRUE( error <= 0.002 );
                }
            }
            Report( "ACES worst error against the CTL", worst );

            // the baked table follows the curve
            ASSERT_TRUE( lut.Bake( aces, problem ) );
            const Float32 mid[ 3 ] = { 0.18f, 0.18f, 0.18f };
            Float32 sampled[ 3 ];
            SampleBaked( lut.GetTexels(), mid, sampled );
            Report( "ACES table sampled at 0.18", sampled[ 0 ] );
            ASSERT_TRUE( Near( sampled[ 0 ], 0.104064, 0.005 ) );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Colour grading LUT: the Unreal filmic, the neutral and the custom tonemapper: monotonic curves from 0 to 1 and the values of the engine formulas" )
        try
        {
            const TSettings::ETonemapper kinds[] = { TSettings::TONEMAPPER_UNREAL_FILMIC, TSettings::TONEMAPPER_NEUTRAL, TSettings::TONEMAPPER_CUSTOM, TSettings::TONEMAPPER_ACES };
            for ( UInt32 k=0; k<4; ++k )
            {
                TSettings settings = NeutralSettings();
                settings.tonemapper = kinds[ k ];
                if ( TSettings::TONEMAPPER_CUSTOM == kinds[ k ] )
                {
                    settings.filmToe = 0.5f; settings.filmSlope = 0.5f; settings.filmShoulder = 0.5f; settings.filmBlackClip = 0.5f; settings.filmWhiteClip = 0.5f;
                }
                const Float64 atZero = EvaluateGrey( settings, 0.0f );
                // the ACES RRT has a positive black floor in its spline; the other curves map 0 to exactly 0
                if ( 0.0 != atZero )
                    Report( "tonemapper output at 0", atZero );
                ASSERT_TRUE( TSettings::TONEMAPPER_ACES == kinds[ k ] ? atZero >= 0.0 && atZero < 5.0e-3 : 0.0 == atZero );
                Float64 previous = 0.0;
                bool monotonic = true;
                for ( UInt32 i=0; i<=400; ++i )
                {
                    const Float32 x = (Float32) ( 0.18 * ::pow( 2.0, -12.0 + 24.0 * i / 400.0 ) );
                    const Float64 y = EvaluateGrey( settings, x );
                    if ( y < previous - 1.0e-6 || y < 0.0 || y > 1.0 )
                        monotonic = false;
                    previous = y;
                }
                ASSERT_TRUE( monotonic );
                const Float64 large = EvaluateGrey( settings, 100000.0f );
                Report( TSettings::TONEMAPPER_UNREAL_FILMIC == kinds[ k ] ? "filmic at 100000" : "tonemapper at 100000", large );
                ASSERT_TRUE( large > 0.95 && large <= 1.0 );
                Report( TSettings::TONEMAPPER_UNREAL_FILMIC == kinds[ k ] ? "filmic at 0.18" : "tonemapper at 0.18", EvaluateGrey( settings, 0.18f ) );
            }

            // the filmic tonemapper of Unreal with the default parameters (slope 0.88, toe 0.55, shoulder 0.26, black clip 0,
            // white clip 0.04), blue correction 0.6 and gamut expansion 1: the reference is the independent evaluation of the
            // published formulas (FilmToneMap with the glow and red modifier, desaturations, the log curve; ws21b2_ref.py)
            TSettings filmic = NeutralSettings();
            filmic.tonemapper = TSettings::TONEMAPPER_UNREAL_FILMIC;
            Float32 rgb[ 3 ];
            EvaluateColour( filmic, 0.02f, 0.02f, 0.02f, rgb );
            ASSERT_TRUE( NearColour( rgb, 0.005359244, 0.005352690, 0.005362283, 5.0e-6 ) );
            EvaluateColour( filmic, 0.18f, 0.18f, 0.18f, rgb );
            ASSERT_TRUE( NearColour( rgb, 0.180121492, 0.179944199, 0.180203660, 5.0e-6 ) );
            EvaluateColour( filmic, 0.5f, 0.5f, 0.5f, rgb );
            ASSERT_TRUE( NearColour( rgb, 0.518576783, 0.518330221, 0.518690996, 5.0e-6 ) );
            EvaluateColour( filmic, 1.0f, 1.0f, 1.0f, rgb );
            ASSERT_TRUE( NearColour( rgb, 0.723482258, 0.723303053, 0.723565289, 5.0e-6 ) );
            EvaluateColour( filmic, 4.0f, 4.0f, 4.0f, rgb );
            ASSERT_TRUE( NearColour( rgb, 0.944198601, 0.944134727, 0.944228192, 5.0e-6 ) );
            // the curve itself, without the white balance of the grey: through the slope of the straight part
            EvaluateColour( filmic, 100000.0f, 100000.0f, 100000.0f, rgb );
            ASSERT_TRUE( NearColour( rgb, 1.0, 1.0, 1.0, 1.0e-6 ) );

            // colours: the glow, the red modifier, the desaturations, the expansion of the gamut and the blue correction
            EvaluateColour( filmic, 0.4f, 0.2f, 0.05f, rgb );
            ASSERT_TRUE( NearColour( rgb, 0.436583203, 0.210842493, 0.036711553, 5.0e-6 ) );
            EvaluateColour( filmic, 0.05f, 0.3f, 0.9f, rgb );
            ASSERT_TRUE( NearColour( rgb, 0.050354774, 0.370465834, 0.699686678, 5.0e-6 ) );
            EvaluateColour( filmic, 2.0f, 0.1f, 0.05f, rgb );
            ASSERT_TRUE( NearColour( rgb, 1.0, 0.174582900, 0.050887133, 5.0e-6 ) );
            EvaluateColour( filmic, 0.9f, 0.9f, 0.1f, rgb );
            ASSERT_TRUE( NearColour( rgb, 0.722716041, 0.733026549, 0.138905647, 5.0e-6 ) );
            filmic.blueCorrection = 0.0f; filmic.expandGamut = 0.0f;
            EvaluateColour( filmic, 0.4f, 0.2f, 0.05f, rgb );
            ASSERT_TRUE( NearColour( rgb, 0.429840479, 0.213476512, 0.039974733, 5.0e-6 ) );
            EvaluateColour( filmic, 0.05f, 0.3f, 0.9f, rgb );
            ASSERT_TRUE( NearColour( rgb, 0.067632758, 0.335997088, 0.689565378, 5.0e-6 ) );
            EvaluateColour( filmic, 0.9f, 0.9f, 0.1f, rgb );
            ASSERT_TRUE( NearColour( rgb, 0.713021050, 0.696259189, 0.213451354, 5.0e-6 ) );
            filmic.blueCorrection = 0.6f; filmic.expandGamut = 1.0f;

            // other parameters: a toe at 0.18 on the toe segment with a black clip, and a toe above 0.8 (0.18 on the straight part)
            filmic.filmSlope = 0.7f; filmic.filmToe = 0.3f; filmic.filmShoulder = 0.4f; filmic.filmBlackClip = 0.05f; filmic.filmWhiteClip = 0.1f;
            ASSERT_TRUE( Near( EvaluateGrey( filmic, 0.02f ), 0.0, 5.0e-6 ) );
            ASSERT_TRUE( Near( EvaluateGrey( filmic, 0.18f ), 0.180078410, 5.0e-6 ) );
            ASSERT_TRUE( Near( EvaluateGrey( filmic, 0.5f ), 0.389749586, 5.0e-6 ) );
            ASSERT_TRUE( Near( EvaluateGrey( filmic, 2.0f ), 0.755154717, 5.0e-6 ) );
            filmic.filmSlope = 1.1f; filmic.filmToe = 0.9f; filmic.filmShoulder = 0.15f; filmic.filmBlackClip = 0.02f; filmic.filmWhiteClip = 0.0f;
            ASSERT_TRUE( Near( EvaluateGrey( filmic, 0.18f ), 0.180224516, 5.0e-6 ) );
            ASSERT_TRUE( Near( EvaluateGrey( filmic, 0.5f ), 0.612370411, 5.0e-6 ) );
            ASSERT_TRUE( Near( EvaluateGrey( filmic, 2.0f ), 0.900490559, 5.0e-6 ) );

            // the Neutral tonemapper of Unity (Unity white balance at its neutral setting)
            TSettings neutralMap = NeutralSettings();
            neutralMap.whiteBalanceModel = TSettings::WHITEBALANCE_UNITY;
            neutralMap.whiteTemperature = 0.0f;
            neutralMap.tonemapper = TSettings::TONEMAPPER_NEUTRAL;
            ASSERT_TRUE( Near( EvaluateGrey( neutralMap, 0.01f ), 0.010643108, 5.0e-6 ) );
            ASSERT_TRUE( Near( EvaluateGrey( neutralMap, 0.18f ), 0.181668691, 5.0e-6 ) );
            ASSERT_TRUE( Near( EvaluateGrey( neutralMap, 0.5f ), 0.416090601, 5.0e-6 ) );
            ASSERT_TRUE( Near( EvaluateGrey( neutralMap, 1.0f ), 0.631119435, 5.0e-6 ) );
            ASSERT_TRUE( Near( EvaluateGrey( neutralMap, 5.3f ), 1.0, 1.0e-6 ) );
            EvaluateColour( neutralMap, 0.4f, 0.2f, 0.05f, rgb );
            ASSERT_TRUE( NearColour( rgb, 0.353961193, 0.199666567, 0.053127631, 5.0e-6 ) );

            // the Custom tonemapper of Unity: Hable's piecewise power curve from toe strength, toe length, shoulder strength, shoulder length, shoulder angle and gamma
            TSettings custom = NeutralSettings();
            custom.whiteBalanceModel = TSettings::WHITEBALANCE_UNITY;
            custom.whiteTemperature = 0.0f;
            custom.tonemapper = TSettings::TONEMAPPER_CUSTOM;
            custom.filmToe = 0.5f; custom.filmSlope = 0.5f; custom.filmShoulder = 0.5f; custom.filmBlackClip = 0.5f; custom.filmWhiteClip = 0.5f; custom.customCurveGamma = 1.0f;
            ASSERT_TRUE( Near( EvaluateGrey( custom, 0.05f ), 0.010885654, 5.0e-6 ) );
            ASSERT_TRUE( Near( EvaluateGrey( custom, 0.18f ), 0.119016050, 5.0e-6 ) );
            ASSERT_TRUE( Near( EvaluateGrey( custom, 0.5f ), 0.422264332, 5.0e-6 ) );
            ASSERT_TRUE( Near( EvaluateGrey( custom, 1.0f ), 0.813973265, 5.0e-6 ) );
            ASSERT_TRUE( Near( EvaluateGrey( custom, 2.0f ), 1.0, 1.0e-6 ) );
            EvaluateColour( custom, 0.4f, 0.2f, 0.05f, rgb );
            ASSERT_TRUE( NearColour( rgb, 0.327499226, 0.137968782, 0.010885979, 5.0e-6 ) );
            // toe strength 0.3, toe length 0.7, shoulder strength 0.8, shoulder length 1.5 EV, shoulder angle 0.2, gamma 1.4
            custom.filmToe = 0.3f; custom.filmSlope = 0.7f; custom.filmShoulder = 0.8f; custom.filmBlackClip = 1.5f; custom.filmWhiteClip = 0.2f; custom.customCurveGamma = 1.4f;
            ASSERT_TRUE( Near( EvaluateGrey( custom, 0.05f ), 0.003117412, 5.0e-6 ) );
            ASSERT_TRUE( Near( EvaluateGrey( custom, 0.18f ), 0.040401662, 5.0e-6 ) );
            ASSERT_TRUE( Near( EvaluateGrey( custom, 0.5f ), 0.253684991, 5.0e-6 ) );
            ASSERT_TRUE( Near( EvaluateGrey( custom, 1.0f ), 0.552498874, 5.0e-6 ) );
            ASSERT_TRUE( Near( EvaluateGrey( custom, 2.0f ), 0.887837046, 5.0e-6 ) );
            EvaluateColour( custom, 0.4f, 0.2f, 0.05f, rgb );
            ASSERT_TRUE( NearColour( rgb, 0.180464343, 0.049878444, 0.003117505, 5.0e-6 ) );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Colour grading LUT: the lookup table of the source" )
        try
        {
            TLut lut;
            CORE::CString problem;
            TLut::TFloatVector identity, inverted;
            const UInt32 size = 17;
            for ( UInt32 b=0; b<size; ++b )
            {
                for ( UInt32 g=0; g<size; ++g )
                {
                    for ( UInt32 r=0; r<size; ++r )
                    {
                        const Float32 v[ 3 ] = { (Float32) r / ( size - 1 ), (Float32) g / ( size - 1 ), (Float32) b / ( size - 1 ) };
                        for ( UInt32 c=0; c<3; ++c )
                        {
                            identity.push_back( v[ c ] );
                            inverted.push_back( 1.0f - v[ c ] );
                        }
                    }
                }
            }
            ASSERT_FALSE( lut.SetSourceLut( identity, 16, problem ) );              // the wrong number of texels
            ASSERT_FALSE( lut.SetSourceLut( identity, 1, problem ) );
            ASSERT_FALSE( problem.IsNULLOrEmpty() );

            TSettings settings = NeutralSettings();
            settings.gradingLutTexture = "lut.png";
            settings.gradingLutIntensity = 1.0f;
            ASSERT_TRUE( lut.SetSourceLut( identity, size, problem ) );
            const Float32 colour[ 3 ] = { 0.5f, 0.25f, 0.1f };
            Float32 out[ 3 ];
            ASSERT_TRUE( lut.Evaluate( settings, colour, out, problem ) );
            ASSERT_TRUE( Near( out[ 0 ], 0.5, 1.0f / 255.0f ) && Near( out[ 1 ], 0.25, 1.0f / 255.0f ) && Near( out[ 2 ], 0.1, 1.0f / 255.0f ) );

            ASSERT_TRUE( lut.SetSourceLut( inverted, size, problem ) );
            ASSERT_TRUE( lut.Evaluate( settings, colour, out, problem ) );
            // display encoded inversion: 1 - srgb( colour ), decoded
            const Float64 expected = ( 1.0 - ( 1.055 * ::pow( 0.5, 1.0 / 2.4 ) - 0.055 ) );
            const Float64 decoded = expected <= 0.04045 ? expected / 12.92 : ::pow( ( expected + 0.055 ) / 1.055, 2.4 );
            ASSERT_TRUE( Near( out[ 0 ], decoded, 0.01 ) );

            settings.gradingLutIntensity = 0.0f;
            ASSERT_TRUE( lut.Evaluate( settings, colour, out, problem ) );
            ASSERT_TRUE( Near( out[ 0 ], 0.5, 5.0e-4 ) );
            settings.gradingLutIntensity = 1.0f;
            settings.gradingLutTexture.Clear();
            ASSERT_TRUE( lut.Evaluate( settings, colour, out, problem ) );
            ASSERT_TRUE( Near( out[ 0 ], 0.5, 5.0e-4 ) );
            lut.ClearSourceLut();
            settings.gradingLutTexture = "lut.png";
            ASSERT_TRUE( lut.Evaluate( settings, colour, out, problem ) );
            ASSERT_TRUE( Near( out[ 0 ], 0.5, 5.0e-4 ) );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Atmosphere model: transmittance of the Earth defaults against a brute force integration, sun colour, solar position" )
        try
        {
            TDefinition::SSky sky;
            CORE::CString problem;
            Float32 rgb[ 3 ];

            // reference: a scratch script integrating the Hillaire defaults with 200000 steps
            ASSERT_TRUE( TAtmosphere::Transmittance( sky, 0.0f, 1.57079633f, rgb, problem ) );
            Report( "transmittance zenith R", rgb[ 0 ] ); Report( "transmittance zenith G", rgb[ 1 ] ); Report( "transmittance zenith B", rgb[ 2 ] );
            ASSERT_TRUE( Near( rgb[ 0 ], 0.940356, 0.002 ) && Near( rgb[ 1 ], 0.867667, 0.002 ) && Near( rgb[ 2 ], 0.762421, 0.002 ) );
            ASSERT_TRUE( TAtmosphere::Transmittance( sky, 0.0f, 0.52359878f, rgb, problem ) );               // 30 degrees
            ASSERT_TRUE( Near( rgb[ 0 ], 0.884778, 0.002 ) && Near( rgb[ 1 ], 0.753945, 0.002 ) && Near( rgb[ 2 ], 0.582447, 0.002 ) );
            ASSERT_TRUE( TAtmosphere::Transmittance( sky, 0.0f, 0.08726646f, rgb, problem ) );               // 5 degrees
            ASSERT_TRUE( Near( rgb[ 0 ], 0.543572, 0.003 ) && Near( rgb[ 1 ], 0.249555, 0.003 ) && Near( rgb[ 2 ], 0.063683, 0.003 ) );
            ASSERT_TRUE( TAtmosphere::Transmittance( sky, 1000.0f, 0.17453293f, rgb, problem ) );            // 1 km up, 10 degrees
            ASSERT_TRUE( Near( rgb[ 0 ], 0.747464, 0.003 ) && Near( rgb[ 1 ], 0.501463, 0.003 ) && Near( rgb[ 2 ], 0.268151, 0.003 ) );
            ASSERT_TRUE( rgb[ 0 ] > rgb[ 1 ] && rgb[ 1 ] > rgb[ 2 ] );                                           // the sun reddens at a low angle

            // a ray into the planet is blocked, a ray out of the atmosphere is free
            ASSERT_TRUE( TAtmosphere::Transmittance( sky, 0.0f, -0.017453f, rgb, problem ) );
            ASSERT_TRUE( 0.0f == rgb[ 0 ] && 0.0f == rgb[ 1 ] && 0.0f == rgb[ 2 ] );
            ASSERT_TRUE( TAtmosphere::Transmittance( sky, 200000.0f, 1.57079633f, rgb, problem ) );
            ASSERT_TRUE( 1.0f == rgb[ 0 ] && 1.0f == rgb[ 1 ] && 1.0f == rgb[ 2 ] );
            ASSERT_TRUE( TAtmosphere::Transmittance( sky, 200000.0f, -1.57079633f, rgb, problem ) );         // from space straight down: the ground is hit
            ASSERT_TRUE( 0.0f == rgb[ 0 ] );

            // the sun colour is the source colour times the transmittance
            const Float32 source[ 3 ] = { 10.0f, 8.0f, 6.0f };
            Float32 sun[ 3 ], direct[ 3 ];
            ASSERT_TRUE( TAtmosphere::SunColour( sky, 0.0f, 0.52359878f, source, sun, problem ) );
            ASSERT_TRUE( TAtmosphere::Transmittance( sky, 0.0f, 0.52359878f, direct, problem ) );
            ASSERT_TRUE( Near( sun[ 0 ], 10.0 * direct[ 0 ], 1.0e-5 ) && Near( sun[ 2 ], 6.0 * direct[ 2 ], 1.0e-5 ) );

            // an atmosphere without air is transparent
            TDefinition::SSky clear = sky;
            for ( UInt32 i=0; i<3; ++i )
                clear.rayleighScattering[ i ] = clear.mieScattering[ i ] = clear.mieAbsorption[ i ] = clear.ozoneAbsorption[ i ] = 0.0f;
            ASSERT_TRUE( TAtmosphere::Transmittance( clear, 0.0f, 0.1f, rgb, problem ) );
            ASSERT_TRUE( 1.0f == rgb[ 0 ] && 1.0f == rgb[ 2 ] );

            // a planet of another size
            TDefinition::SSky small = sky;
            small.planetRadius = 600000.0f;
            small.atmosphereHeight = 20000.0f;
            ASSERT_TRUE( TAtmosphere::Transmittance( small, 0.0f, 1.57079633f, rgb, problem ) );
            ASSERT_TRUE( rgb[ 0 ] > 0.0f && rgb[ 0 ] < 1.0f );

            // parameters that cannot be used
            TDefinition::SSky broken = sky;
            broken.planetRadius = 0.0f;
            ASSERT_FALSE( TAtmosphere::Transmittance( broken, 0.0f, 0.5f, rgb, problem ) );
            ASSERT_FALSE( problem.IsNULLOrEmpty() );
            broken = sky;
            broken.rayleighScaleHeight = -1.0f;
            ASSERT_FALSE( TAtmosphere::Transmittance( broken, 0.0f, 0.5f, rgb, problem ) );

            // the position of the sun
            Float32 elevation = 0.0f, azimuth = 0.0f;
            ASSERT_TRUE( TAtmosphere::SolarPosition( 12.0f, 52.0f, 172, elevation, azimuth, problem ) );     // 21 June, solar noon
            Report( "solar elevation 21 June noon latitude 52", elevation * 180.0 / 3.14159265358979 );
            ASSERT_TRUE( Near( elevation * 180.0 / 3.14159265358979, 61.45, 0.05 ) );
            ASSERT_TRUE( Near( azimuth * 180.0 / 3.14159265358979, 180.0, 0.5 ) );                             // due south
            ASSERT_TRUE( TAtmosphere::SolarPosition( 18.0f, 52.0f, 172, elevation, azimuth, problem ) );
            ASSERT_TRUE( Near( elevation * 180.0 / 3.14159265358979, 18.28, 0.1 ) && azimuth > 3.14159f );    // in the west
            ASSERT_TRUE( TAtmosphere::SolarPosition( 6.0f, 52.0f, 172, elevation, azimuth, problem ) );
            ASSERT_TRUE( azimuth < 3.14159f );                                                                  // in the east
            ASSERT_TRUE( TAtmosphere::SolarPosition( 0.0f, 52.0f, 172, elevation, azimuth, problem ) );
            ASSERT_TRUE( elevation < 0.0f );                                                                    // midnight
            ASSERT_TRUE( TAtmosphere::SolarPosition( 12.0f, 0.0f, 80, elevation, azimuth, problem ) );          // equinox on the equator
            ASSERT_TRUE( Near( elevation * 180.0 / 3.14159265358979, 90.0, 0.5 ) );
            ASSERT_FALSE( TAtmosphere::SolarPosition( 12.0f, 95.0f, 80, elevation, azimuth, problem ) );
            ASSERT_FALSE( TAtmosphere::SolarPosition( 12.0f, 52.0f, 0, elevation, azimuth, problem ) );
            ASSERT_FALSE( TAtmosphere::SolarPosition( 12.0f, 52.0f, 367, elevation, azimuth, problem ) );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Cloud noise: statistics, determinism, seeds and tiling of the shape and detail volumes" )
        try
        {
            CORE::CString problem;
            TNoise::TByteVector shape;
            const UInt32 size = TNoise::DefaultShapeSize;
            const UInt64 started = MT::PrecisionTickCount();
            ASSERT_TRUE( TNoise::GenerateShapeVolume( 1234, size, shape, problem ) );
            Report( "shape volume milliseconds", MT::PrecisionTimerTicksToMs( MT::PrecisionTickCount() - started ) );
            ASSERT_TRUE( (size_t) size * size * size * 4 == shape.size() );

            Float64 sums[ 4 ] = { 0.0, 0.0, 0.0, 0.0 };
            UInt32 lowest[ 4 ] = { 255, 255, 255, 255 }, highest[ 4 ] = { 0, 0, 0, 0 };
            for ( size_t i=0; i<shape.size(); i+=4 )
            {
                for ( UInt32 c=0; c<4; ++c )
                {
                    sums[ c ] += shape[ i + c ];
                    if ( shape[ i + c ] < lowest[ c ] ) lowest[ c ] = shape[ i + c ];
                    if ( shape[ i + c ] > highest[ c ] ) highest[ c ] = shape[ i + c ];
                }
            }
            const Float64 texelCount = (Float64) size * size * size;
            for ( UInt32 c=0; c<4; ++c )
            {
                const Float64 mean = sums[ c ] / texelCount / 255.0;
                Report( "shape channel mean", mean );
                ASSERT_TRUE( mean > 0.4 && mean < 0.6 );
                ASSERT_TRUE( highest[ c ] - lowest[ c ] > 100 );          // the channel varies
            }

            // the same seed, the same texels; another seed, other texels
            TNoise::TByteVector again, other;
            ASSERT_TRUE( TNoise::GenerateShapeVolume( 1234, 32, again, problem ) );
            TNoise::TByteVector small;
            ASSERT_TRUE( TNoise::GenerateShapeVolume( 1234, 32, small, problem ) );
            ASSERT_TRUE( again == small );
            ASSERT_TRUE( TNoise::GenerateShapeVolume( 4321, 32, other, problem ) );
            ASSERT_TRUE( other != small );

            // tiling: the step across the seam of the volume is as small as a step inside it
            for ( UInt32 axis=0; axis<3; ++axis )
            {
                Float64 seam = 0.0, inside = 0.0;
                UInt32 samples = 0;
                for ( UInt32 a=0; a<size; ++a )
                {
                    for ( UInt32 b=0; b<size; ++b )
                    {
                        UInt32 first[ 3 ], last[ 3 ], next[ 3 ];
                        const UInt32 u = ( axis + 1 ) % 3, v = ( axis + 2 ) % 3;
                        first[ axis ] = 0; last[ axis ] = size - 1; next[ axis ] = size / 2;
                        first[ u ] = last[ u ] = next[ u ] = a;
                        first[ v ] = last[ v ] = next[ v ] = b;
                        UInt32 after[ 3 ] = { next[ 0 ], next[ 1 ], next[ 2 ] };
                        after[ axis ] = size / 2 + 1;
                        const size_t i0 = ( ( (size_t) first[ 2 ] * size + first[ 1 ] ) * size + first[ 0 ] ) * 4;
                        const size_t i1 = ( ( (size_t) last[ 2 ] * size + last[ 1 ] ) * size + last[ 0 ] ) * 4;
                        const size_t i2 = ( ( (size_t) next[ 2 ] * size + next[ 1 ] ) * size + next[ 0 ] ) * 4;
                        const size_t i3 = ( ( (size_t) after[ 2 ] * size + after[ 1 ] ) * size + after[ 0 ] ) * 4;
                        seam += ::fabs( (Float64) shape[ i0 ] - shape[ i1 ] );
                        inside += ::fabs( (Float64) shape[ i2 ] - shape[ i3 ] );
                        ++samples;
                    }
                }
                Report( "tiling seam step", seam / samples );
                Report( "tiling inside step", inside / samples );
                ASSERT_TRUE( seam / samples < 1.5 * inside / samples + 1.0 );
            }

            // the detail volume
            TNoise::TByteVector detail;
            ASSERT_TRUE( TNoise::GenerateDetailVolume( 99, TNoise::DefaultDetailSize, detail, problem ) );
            ASSERT_TRUE( (size_t) TNoise::DefaultDetailSize * TNoise::DefaultDetailSize * TNoise::DefaultDetailSize * 4 == detail.size() );
            Float64 detailSum = 0.0;
            for ( size_t i=0; i<detail.size(); ++i )
                detailSum += detail[ i ];
            Report( "detail volume mean", detailSum / detail.size() / 255.0 );
            ASSERT_TRUE( detailSum / detail.size() / 255.0 > 0.3 && detailSum / detail.size() / 255.0 < 0.7 );

            // sizes
            ASSERT_FALSE( TNoise::GenerateShapeVolume( 1, 0, again, problem ) );
            ASSERT_FALSE( problem.IsNULLOrEmpty() );
            ASSERT_FALSE( TNoise::GenerateDetailVolume( 1, 0, again, problem ) );
            ASSERT_TRUE( TNoise::GenerateDetailVolume( 1, 1, again, problem ) );
            ASSERT_TRUE( 4 == again.size() );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Look settings: serialization round trip, validation and blending" )
        try
        {
            ASSERT_TRUE( LoadJsonCodec() );
            CORE::CString problem;

            // an empty look writes nothing and reads back as the defaults
            {
                CORE::CDataNode node( "look", GUCEF_DATATYPE_OBJECT );
                TSettings empty;
                ASSERT_TRUE( empty.Serialize( node ) );
                ASSERT_FALSE( node.HasChildren() );
                TSettings back = MakeBusyLook();
                ASSERT_TRUE( back.Deserialize( node, problem ) );
                ASSERT_TRUE( SameLook( back, empty ) );
            }

            // a look with values everywhere, through the data tree and through the JSON codec of a file
            const TSettings busy = MakeBusyLook();
            {
                CORE::CDataNode node( "look", GUCEF_DATATYPE_OBJECT );
                ASSERT_TRUE( busy.Serialize( node ) );
                TSettings back;
                ASSERT_TRUE( back.Deserialize( node, problem ) );
                ASSERT_TRUE( SameLook( back, busy ) );
                ASSERT_TRUE( 0 != back.notConverted.GetAttributeValue( "AmbientOcclusionIntensity" ).AsInt32( 0 ) );
            }
            {
                const CORE::CString dir = MakeCleanTestDir( "look_settings" );
                VFS::CVFS& vfs = VFS::CVfsGlobal::Instance()->GetVfs();
                ASSERT_TRUE( vfs.AddRoot( dir, "ogre_test_look", true, false, "/look" ) );
                CORE::CDataNode node( "look", GUCEF_DATATYPE_OBJECT );
                ASSERT_TRUE( busy.Serialize( node ) );
                ASSERT_TRUE( vfs.StoreAsFile( "/look/busy.json", node, "json", true ) );
                CORE::CDataNode loaded;
                ASSERT_TRUE( vfs.LoadFile( loaded, "/look/busy.json", "json" ) );
                TSettings back;
                ASSERT_TRUE( back.Deserialize( loaded, problem ) );
                ASSERT_TRUE( SameLook( back, busy ) );
                vfs.UnmountArchiveByName( "ogre_test_look" );
            }

            // the values are read from names or numbers and from a text of blank separated values
            {
                CORE::CDataNode node( "look", GUCEF_DATATYPE_OBJECT );
                node.SetAttribute( "tonemapper", CORE::CVariant( CORE::CString( "aces" ) ) );
                node.SetAttribute( "exposureMode", 2 );
                node.SetAttribute( "colourFilter", CORE::CVariant( CORE::CString( "0.5 0.25, 0.125" ) ) );
                TSettings back;
                ASSERT_TRUE( back.Deserialize( node, problem ) );
                ASSERT_TRUE( TSettings::TONEMAPPER_ACES == back.tonemapper );
                ASSERT_TRUE( TSettings::EXPOSUREMODE_AUTO_HISTOGRAM == back.exposureMode );
                ASSERT_TRUE( 0.5f == back.colourFilter[ 0 ] && 0.25f == back.colourFilter[ 1 ] && 0.125f == back.colourFilter[ 2 ] );
            }

            // validation
            TSettings bad;
            bad.adaptationSpeedUp = -1.0f;
            ASSERT_FALSE( bad.Validate( problem ) );
            bad = TSettings();
            bad.histogramLowPercent = 95.0f;
            ASSERT_FALSE( bad.Validate( problem ) );
            bad = TSettings();
            bad.whiteTemperature = 0.0f;
            ASSERT_FALSE( bad.Validate( problem ) );
            CORE::CDataNode badNode( "look", GUCEF_DATATYPE_OBJECT );
            badNode.SetAttribute( "adaptationSpeedUp", -2.0f );
            TSettings target;
            ASSERT_FALSE( target.Deserialize( badNode, problem ) );
            ASSERT_FALSE( problem.IsNULLOrEmpty() );

            // blending: only the groups that the other sets, continuous values by weight, discrete ones from one half
            TSettings base;
            base.overrides = TSettings::OVERRIDE_EXPOSURE;
            base.exposureEv100 = 10.0f;
            TSettings other;
            other.overrides = TSettings::OVERRIDE_EXPOSURE | TSettings::OVERRIDE_TONEMAP;
            other.exposureEv100 = 12.0f;
            other.exposureMode = TSettings::EXPOSUREMODE_AUTO_AVERAGE;
            other.tonemapper = TSettings::TONEMAPPER_ACES;
            other.bloomIntensity = 5.0f;                                // a group that other does not set
            TSettings blended = base;
            ASSERT_TRUE( blended.Blend( other, 0.25f, problem ) );
            ASSERT_TRUE( Near( blended.exposureEv100, 10.5, 1.0e-5 ) );
            ASSERT_TRUE( TSettings::EXPOSUREMODE_FIXED == blended.exposureMode && TSettings::TONEMAPPER_NONE == blended.tonemapper );
            ASSERT_TRUE( 0.0f == blended.bloomIntensity );
            ASSERT_TRUE( ( TSettings::OVERRIDE_EXPOSURE | TSettings::OVERRIDE_TONEMAP ) == blended.overrides );
            ASSERT_TRUE( blended.Blend( other, 1.0f, problem ) );
            ASSERT_TRUE( 12.0f == blended.exposureEv100 || Near( blended.exposureEv100, 12.0, 1.0e-5 ) );
            ASSERT_TRUE( TSettings::EXPOSUREMODE_AUTO_AVERAGE == blended.exposureMode && TSettings::TONEMAPPER_ACES == blended.tonemapper );
            TSettings untouched = base;
            ASSERT_TRUE( untouched.Blend( other, 0.0f, problem ) );
            ASSERT_TRUE( SameLook( untouched, base ) );
            ASSERT_TRUE( untouched.Blend( TSettings(), 1.0f, problem ) );
            ASSERT_TRUE( SameLook( untouched, base ) );
            ASSERT_FALSE( untouched.Blend( other, std::numeric_limits< Float32 >::quiet_NaN(), problem ) );

            // the white balance values of the two models do not mix: the model of the other takes over from half way, with its values
            TSettings balanceBase;
            TSettings balanceOther;
            balanceOther.overrides = TSettings::OVERRIDE_GRADING;
            balanceOther.whiteBalanceModel = TSettings::WHITEBALANCE_UNITY;
            balanceOther.whiteTemperature = 30.0f;
            balanceOther.whiteTint = -10.0f;
            TSettings balanceBlended = balanceBase;
            ASSERT_TRUE( balanceBlended.Blend( balanceOther, 0.25f, problem ) );
            ASSERT_TRUE( TSettings::WHITEBALANCE_UNREAL == balanceBlended.whiteBalanceModel && 6500.0f == balanceBlended.whiteTemperature );
            ASSERT_TRUE( balanceBlended.Blend( balanceOther, 0.75f, problem ) );
            ASSERT_TRUE( TSettings::WHITEBALANCE_UNITY == balanceBlended.whiteBalanceModel && 30.0f == balanceBlended.whiteTemperature && -10.0f == balanceBlended.whiteTint );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Scene look definition: blending of volumes by position, blend distance, priority and weight" )
        try
        {
            CORE::CString problem;

            // a camera inside a box volume of exposure 12 over a global 10
            TDefinition definition;
            definition.look.overrides = TSettings::OVERRIDE_EXPOSURE;
            definition.look.exposureEv100 = 10.0f;
            definition.volumes.push_back( MakeVolume( 10.0f, 12.0f, 4.0f, 1.0f, 1.0f ) );          // a box of 10 m: it reaches to 5
            ASSERT_TRUE( Near( BlendedEv( definition, 0.0f, 0.0f, 0.0f ), 12.0, 1.0e-5 ) );
            ASSERT_TRUE( Near( BlendedEv( definition, 4.9f, 0.0f, 0.0f ), 12.0, 1.0e-5 ) );
            ASSERT_TRUE( Near( BlendedEv( definition, 7.0f, 0.0f, 0.0f ), 11.0, 1.0e-4 ) );        // half the blend distance outside
            ASSERT_TRUE( Near( BlendedEv( definition, 6.0f, 6.0f, 0.0f ), 10.0 + 2.0 * ( 1.0 - ::sqrt( 2.0 ) / 4.0 ), 1.0e-4 ) );   // the distance to the edge of the box is that of the corner
            ASSERT_TRUE( Near( BlendedEv( definition, 9.0f, 0.0f, 0.0f ), 10.0, 1.0e-5 ) );        // at the blend distance: nothing
            ASSERT_TRUE( Near( BlendedEv( definition, 50.0f, 0.0f, 0.0f ), 10.0, 1.0e-5 ) );

            // the falloff of Unity (Volume of the render pipelines core): 1 - d^2 / blend^2, d the distance outside the box
            definition.volumes[ 0 ].falloff = TDefinition::SVolume::FALLOFF_QUADRATIC;
            ASSERT_TRUE( Near( BlendedEv( definition, 4.9f, 0.0f, 0.0f ), 12.0, 1.0e-5 ) );
            ASSERT_TRUE( Near( BlendedEv( definition, 7.0f, 0.0f, 0.0f ), 10.0 + 2.0 * ( 1.0 - 4.0 / 16.0 ), 1.0e-4 ) );
            ASSERT_TRUE( Near( BlendedEv( definition, 8.0f, 0.0f, 0.0f ), 10.0 + 2.0 * ( 1.0 - 9.0 / 16.0 ), 1.0e-4 ) );
            ASSERT_TRUE( Near( BlendedEv( definition, 9.0f, 0.0f, 0.0f ), 10.0, 1.0e-5 ) );
            // Unity Post Processing v2 halves the distance: the influence reaches twice as far
            definition.volumes[ 0 ].falloff = TDefinition::SVolume::FALLOFF_QUADRATIC_HALVED_DISTANCE;
            ASSERT_TRUE( Near( BlendedEv( definition, 7.0f, 0.0f, 0.0f ), 10.0 + 2.0 * ( 1.0 - 1.0 / 16.0 ), 1.0e-4 ) );
            ASSERT_TRUE( Near( BlendedEv( definition, 9.0f, 0.0f, 0.0f ), 10.0 + 2.0 * ( 1.0 - 4.0 / 16.0 ), 1.0e-4 ) );
            ASSERT_TRUE( Near( BlendedEv( definition, 12.0f, 0.0f, 0.0f ), 10.0 + 2.0 * ( 1.0 - 12.25 / 16.0 ), 1.0e-4 ) );
            ASSERT_TRUE( Near( BlendedEv( definition, 13.0f, 0.0f, 0.0f ), 10.0, 1.0e-5 ) );
            // no blend distance: only inside, in both engines
            definition.volumes[ 0 ].blendDistance = 0.0f;
            ASSERT_TRUE( Near( BlendedEv( definition, 4.9f, 0.0f, 0.0f ), 12.0, 1.0e-5 ) );
            ASSERT_TRUE( Near( BlendedEv( definition, 5.1f, 0.0f, 0.0f ), 10.0, 1.0e-5 ) );
            definition.volumes[ 0 ].falloff = TDefinition::SVolume::FALLOFF_LINEAR;
            ASSERT_TRUE( Near( BlendedEv( definition, 5.1f, 0.0f, 0.0f ), 10.0, 1.0e-5 ) );
            // Unreal does not fall off for a blend radius below 1 cm: the volume counts in full up to that distance
            definition.volumes[ 0 ].blendDistance = 0.005f;
            ASSERT_TRUE( Near( BlendedEv( definition, 5.004f, 0.0f, 0.0f ), 12.0, 1.0e-4 ) );
            ASSERT_TRUE( Near( BlendedEv( definition, 5.006f, 0.0f, 0.0f ), 10.0, 1.0e-4 ) );
            definition.volumes[ 0 ].blendDistance = 4.0f;

            // no volumes: the global look
            TDefinition plain;
            plain.look.overrides = TSettings::OVERRIDE_EXPOSURE;
            plain.look.exposureEv100 = 7.0f;
            ASSERT_TRUE( Near( BlendedEv( plain, 1.0f, 2.0f, 3.0f ), 7.0, 1.0e-6 ) );

            // the weight of the volume
            definition.volumes[ 0 ].weight = 0.5f;
            ASSERT_TRUE( Near( BlendedEv( definition, 0.0f, 0.0f, 0.0f ), 11.0, 1.0e-5 ) );
            definition.volumes[ 0 ].weight = 1.0f;

            // two volumes: the higher priority is applied later, whatever the order of the list
            definition.volumes.push_back( MakeVolume( 10.0f, 14.0f, 0.0f, 0.0f, 1.0f ) );          // priority 0, same place
            ASSERT_TRUE( Near( BlendedEv( definition, 0.0f, 0.0f, 0.0f ), 12.0, 1.0e-5 ) );        // priority 1 wins
            definition.volumes[ 1 ].priority = 5.0f;
            ASSERT_TRUE( Near( BlendedEv( definition, 0.0f, 0.0f, 0.0f ), 14.0, 1.0e-5 ) );
            definition.volumes[ 1 ].priority = 1.0f;                                                // the same priority: the later one in the list
            ASSERT_TRUE( Near( BlendedEv( definition, 0.0f, 0.0f, 0.0f ), 14.0, 1.0e-5 ) );

            // a sphere of 4 m diameter: radius 2
            TDefinition sphere;
            sphere.look.overrides = TSettings::OVERRIDE_EXPOSURE;
            sphere.look.exposureEv100 = 0.0f;
            TDefinition::SVolume ball = MakeVolume( 4.0f, 8.0f, 2.0f, 0.0f, 1.0f );
            ball.shape = TDefinition::SVolume::SHAPE_SPHERE;
            sphere.volumes.push_back( ball );
            ASSERT_TRUE( Near( BlendedEv( sphere, 1.0f, 1.0f, 1.0f ), 8.0, 1.0e-5 ) );             // inside: 1.73 from the centre
            ASSERT_TRUE( Near( BlendedEv( sphere, 3.0f, 0.0f, 0.0f ), 4.0, 1.0e-4 ) );             // 1 m outside of a blend distance of 2
            ASSERT_TRUE( Near( BlendedEv( sphere, 5.0f, 0.0f, 0.0f ), 0.0, 1.0e-5 ) );

            // a volume that is moved and rotated: a box of 10 x 2 x 2 turned a quarter about the up axis (y) at x = 20
            TDefinition moved;
            moved.look.overrides = TSettings::OVERRIDE_EXPOSURE;
            moved.look.exposureEv100 = 0.0f;
            TDefinition::SVolume slab = MakeVolume( 2.0f, 6.0f, 0.0f, 0.0f, 1.0f );
            slab.extents[ 0 ] = 10.0f;
            moved.volumes.push_back( slab );
            const Float32 position[ 3 ] = { 20.0f, 0.0f, 0.0f };
            const Float32 quarterTurn[ 4 ] = { 0.0f, 0.70710678f, 0.0f, 0.70710678f };
            ASSERT_TRUE( moved.SetVolumeTransform( 0, position, quarterTurn ) );
            ASSERT_FALSE( moved.SetVolumeTransform( 1, position, quarterTurn ) );
            ASSERT_TRUE( Near( BlendedEv( moved, 20.0f, 0.0f, 4.0f ), 6.0, 1.0e-5 ) );             // the long axis now runs along z
            ASSERT_TRUE( Near( BlendedEv( moved, 24.0f, 0.0f, 0.0f ), 0.0, 1.0e-5 ) );

            // volumes without settings do nothing; a camera that is not a number fails
            definition.volumes.clear();
            TDefinition::SVolume nothing = MakeVolume( 10.0f, 99.0f, 0.0f, 0.0f, 1.0f );
            nothing.look = TSettings();
            definition.volumes.push_back( nothing );
            ASSERT_TRUE( Near( BlendedEv( definition, 0.0f, 0.0f, 0.0f ), 10.0, 1.0e-6 ) );
            const Float32 nanCamera[ 3 ] = { 0.0f, std::numeric_limits< Float32 >::quiet_NaN(), 0.0f };
            TSettings out;
            ASSERT_FALSE( definition.Blend( nanCamera, out, problem ) );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Scene look definition: validation, the data tree and files of the .guplook.json form" )
        try
        {
            ASSERT_TRUE( LoadJsonCodec() );
            CORE::CString problem;

            // defaults
            TDefinition empty;
            ASSERT_TRUE( empty.IsEmpty() );
            ASSERT_TRUE( empty.Validate( problem ) );

            // a scene with everything
            TDefinition scene;
            scene.lightingUnits = "physical";
            scene.sunNode = "Sun";
            scene.look = MakeBusyLook();
            scene.fog.mode = TDefinition::FOGMODE_EXP;
            scene.fog.colour[ 0 ] = 0.4f; scene.fog.colour[ 1 ] = 0.5f; scene.fog.colour[ 2 ] = 0.6f;
            scene.fog.density = 0.002f; scene.fog.heightFalloff = 0.0002f; scene.fog.height = 12.5f; scene.fog.maxOpacity = 0.8f;
            scene.fog.directionalInscattering[ 0 ] = 2.0f; scene.fog.directionalExponent = 6.0f; scene.fog.directionalStart = 250.0f;
            scene.fog.secondDensity = 0.001f; scene.fog.secondHeightFalloff = 0.0004f; scene.fog.secondHeightOffset = -30.0f;
            scene.sky.kind = "atmosphere";
            scene.sky.texture = "skycube";
            scene.sky.intensity = 1.5f;
            scene.sky.planetRadius = 6371000.0f;
            scene.sky.rayleighScattering[ 0 ] = 5.5e-6f;
            scene.sky.mieAnisotropy = 0.75f;
            scene.sky.sunDiscAngle = 0.0093f;
            scene.sky.coloursFromSun = true;
            scene.sky.starsBrightness = 0.7f;
            scene.sky.unityProcedural[ 3 ] = 1.1f;
            scene.sky.ambientFromSky = true;
            scene.sky.lowerHemisphereBlack = true;
            scene.sky.clouds.kind = TDefinition::CLOUDS_VOLUMETRIC;
            scene.sky.clouds.bottomAltitude = 4000.0f; scene.sky.clouds.thickness = 6000.0f; scene.sky.clouds.coverage = 0.65f;
            scene.sky.clouds.windDirection[ 0 ] = 0.6f; scene.sky.clouds.windDirection[ 1 ] = 0.8f; scene.sky.clouds.windSpeed = 12.0f;
            scene.sky.clouds.castsShadows = false;
            scene.ambient.hasAmbient = true;
            scene.ambient.colour[ 0 ] = 0.1f; scene.ambient.colour[ 1 ] = 0.2f; scene.ambient.colour[ 2 ] = 0.3f;
            scene.ambient.fromSky = true;
            scene.volumes.push_back( MakeVolume( 10.0f, 12.0f, 4.0f, 1.0f, 0.5f ) );
            scene.volumes.push_back( MakeVolume( 6.0f, 3.0f, 0.0f, 2.0f, 1.0f ) );
            scene.volumes[ 1 ].shape = TDefinition::SVolume::SHAPE_SPHERE;
            scene.volumes[ 1 ].node = "Sphere";
            scene.volumes[ 1 ].falloff = TDefinition::SVolume::FALLOFF_QUADRATIC;
            ASSERT_FALSE( scene.IsEmpty() );
            ASSERT_TRUE( scene.IsPhysical() );
            ASSERT_TRUE( scene.Validate( problem ) );

            CORE::CDataNode tree( "guplook", GUCEF_DATATYPE_OBJECT );
            const CORE::CDataNodeSerializableSettings settings;
            ASSERT_TRUE( scene.Serialize( tree, settings ) );
            TDefinition back;
            ASSERT_TRUE( back.Deserialize( tree, settings ) );

            // the comparison goes through the second serialization of what was read: it must give the same tree values
            ASSERT_TRUE( back.lightingUnits == scene.lightingUnits && back.sunNode == scene.sunNode );
            ASSERT_TRUE( SameLook( back.look, scene.look ) );
            ASSERT_TRUE( back.fog.mode == scene.fog.mode && back.fog.density == scene.fog.density && back.fog.heightFalloff == scene.fog.heightFalloff &&
                         back.fog.height == scene.fog.height && back.fog.maxOpacity == scene.fog.maxOpacity && back.fog.colour[ 2 ] == scene.fog.colour[ 2 ] &&
                         back.fog.directionalInscattering[ 0 ] == scene.fog.directionalInscattering[ 0 ] && back.fog.directionalExponent == scene.fog.directionalExponent &&
                         back.fog.directionalStart == scene.fog.directionalStart && back.fog.secondDensity == scene.fog.secondDensity &&
                         back.fog.secondHeightFalloff == scene.fog.secondHeightFalloff && back.fog.secondHeightOffset == scene.fog.secondHeightOffset );
            ASSERT_TRUE( back.sky.kind == scene.sky.kind && back.sky.texture == scene.sky.texture && back.sky.intensity == scene.sky.intensity &&
                         back.sky.planetRadius == scene.sky.planetRadius && back.sky.rayleighScattering[ 0 ] == scene.sky.rayleighScattering[ 0 ] &&
                         back.sky.rayleighScattering[ 2 ] == scene.sky.rayleighScattering[ 2 ] && back.sky.mieAnisotropy == scene.sky.mieAnisotropy &&
                         back.sky.sunDiscAngle == scene.sky.sunDiscAngle && back.sky.coloursFromSun && back.sky.starsBrightness == scene.sky.starsBrightness &&
                         back.sky.unityProcedural[ 3 ] == 1.1f && back.sky.ambientFromSky && back.sky.lowerHemisphereBlack );
            ASSERT_TRUE( back.sky.clouds.kind == scene.sky.clouds.kind && back.sky.clouds.bottomAltitude == 4000.0f && back.sky.clouds.thickness == 6000.0f &&
                         back.sky.clouds.coverage == 0.65f && back.sky.clouds.windDirection[ 1 ] == 0.8f && back.sky.clouds.windSpeed == 12.0f && !back.sky.clouds.castsShadows );
            ASSERT_TRUE( back.ambient.hasAmbient && back.ambient.fromSky && back.ambient.colour[ 1 ] == 0.2f );
            ASSERT_TRUE( 2 == back.volumes.size() );
            ASSERT_TRUE( back.volumes[ 0 ].node == "volume" && back.volumes[ 0 ].blendDistance == 4.0f && back.volumes[ 0 ].priority == 1.0f &&
                         back.volumes[ 0 ].weight == 0.5f && back.volumes[ 0 ].extents[ 2 ] == 10.0f && back.volumes[ 0 ].look.exposureEv100 == 12.0f );
            ASSERT_TRUE( back.volumes[ 1 ].node == "Sphere" && TDefinition::SVolume::SHAPE_SPHERE == back.volumes[ 1 ].shape );
            ASSERT_TRUE( TDefinition::SVolume::FALLOFF_QUADRATIC == back.volumes[ 1 ].falloff && TDefinition::SVolume::FALLOFF_LINEAR == back.volumes[ 0 ].falloff );

            // files: the codec is the last extension
            const CORE::CString dir = MakeCleanTestDir( "scene_look" );
            VFS::CVFS& vfs = VFS::CVfsGlobal::Instance()->GetVfs();
            ASSERT_TRUE( vfs.AddRoot( dir, "ogre_test_scene_look", true, false, "/look" ) );
            ASSERT_TRUE( TDefinition::Save( "/look/level.guplook.json", scene, problem ) );
            TDefinition loaded;
            ASSERT_TRUE( TDefinition::Load( "/look/level.guplook.json", loaded, problem ) );
            ASSERT_TRUE( SameLook( loaded.look, scene.look ) && loaded.sky.planetRadius == 6371000.0f && 2 == loaded.volumes.size() && loaded.fog.secondHeightOffset == -30.0f );
            const CORE::CString written = ReadTestFile( dir + "/level.guplook.json" );
            ASSERT_TRUE( written.HasSubstr( "guplook" ) >= 0 );
            ASSERT_TRUE( WriteTestFile( dir + "/broken.guplook.json", "this is not json" ) );
            ASSERT_TRUE( WriteTestFile( dir + "/other.guplook.json", "{\"format\":\"other\",\"version\":1}" ) );
            ASSERT_TRUE( WriteTestFile( dir + "/future.guplook.json", "{\"format\":\"guplook\",\"version\":99}" ) );
            ASSERT_FALSE( TDefinition::Load( "/look/broken.guplook.json", loaded, problem ) );
            ASSERT_FALSE( problem.IsNULLOrEmpty() );
            ASSERT_FALSE( TDefinition::Load( "/look/other.guplook.json", loaded, problem ) );
            ASSERT_FALSE( TDefinition::Load( "/look/future.guplook.json", loaded, problem ) );
            ASSERT_FALSE( TDefinition::Load( "/look/missing.guplook.json", loaded, problem ) );
            TDefinition bad = scene;
            bad.sky.kind = "nonsense";
            ASSERT_FALSE( TDefinition::Save( "/look/bad.guplook.json", bad, problem ) );
            vfs.UnmountArchiveByName( "ogre_test_scene_look" );

            // validation
            TDefinition invalid;
            invalid.lightingUnits = "lumens";
            ASSERT_FALSE( invalid.Validate( problem ) );
            invalid = TDefinition();
            invalid.fog.maxOpacity = 1.5f;
            ASSERT_FALSE( invalid.Validate( problem ) );
            invalid = TDefinition();
            invalid.volumes.push_back( MakeVolume( 0.0f, 1.0f, 0.0f, 0.0f, 1.0f ) );
            ASSERT_FALSE( invalid.Validate( problem ) );
            invalid = TDefinition();
            invalid.volumes.push_back( MakeVolume( 1.0f, 1.0f, 0.0f, 0.0f, 2.0f ) );
            ASSERT_FALSE( invalid.Validate( problem ) );
            invalid = TDefinition();
            invalid.sky.planetRadius = -1.0f;
            ASSERT_FALSE( invalid.Validate( problem ) );
            invalid = TDefinition();
            invalid.sky.clouds.kind = TDefinition::CLOUDS_LAYER2D;
            invalid.sky.clouds.thickness = 0.0f;
            ASSERT_FALSE( invalid.Validate( problem ) );

            // a clone is a copy
            TDefinition* clone = static_cast< TDefinition* >( scene.Clone() );
            ASSERT_TRUE( GUCEF_NULL != clone && clone->sunNode == "Sun" && 2 == clone->volumes.size() );
            delete clone;
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Scene look definition: the screen space effects and the volumetric fog: defaults, validation, refusals and the .guplook.json form" )
        try
        {
            ASSERT_TRUE( LoadJsonCodec() );
            CORE::CString problem;
            typedef PLUGINGLUE::OGRE::CScreenSpaceSettings TScreenSpace;
            typedef PLUGINGLUE::OGRE::CVolumetricFogSettings TFog;

            // defaults: everything off, the values the public sources fix
            TDefinition empty;
            ASSERT_TRUE( empty.screenSpace.IsEmpty() && empty.volumetricFog.IsEmpty() && empty.IsEmpty() );
            ASSERT_FALSE( empty.screenSpace.IsAmbientOcclusionOn() || empty.screenSpace.IsReflectionOn() || empty.screenSpace.IsDepthOfFieldOn() || empty.screenSpace.IsMotionBlurOn() );
            ASSERT_FALSE( empty.volumetricFog.IsOn() );
            ASSERT_TRUE( 0.615f == empty.screenSpace.aoFalloffRange && 3 == empty.screenSpace.aoSliceCount && 3 == empty.screenSpace.aoStepCount && 1.0f == empty.screenSpace.aoFinalPower );
            ASSERT_TRUE( 0.04f == empty.screenSpace.ssrReflectance );
            ASSERT_TRUE( 160 == empty.volumetricFog.gridWidth && 90 == empty.volumetricFog.gridHeight && 64 == empty.volumetricFog.gridDepth );

            // everything on
            TDefinition scene;
            TScreenSpace& s = scene.screenSpace;
            s.aoIntensity = 0.75f; s.aoRadius = 1.5f; s.aoFalloffRange = 0.3f; s.aoSliceCount = 4; s.aoStepCount = 6; s.aoFinalPower = 1.5f;
            s.ssrIntensity = 0.9f; s.ssrReflectance = 0.1f; s.ssrMaxDistance = 20.0f; s.ssrThickness = 0.4f; s.ssrStepCount = 48;
            s.dofFocalLength = 85.0f; s.dofFStop = 1.8f; s.dofFocusDistance = 4.0f; s.dofSensorWidth = 36.0f; s.dofMaxBlurRadius = 9.0f; s.dofTapCount = 48;
            s.motionBlurShutter = 0.5f; s.motionBlurSampleCount = 12; s.motionBlurMaxPixels = 24.0f;
            TFog& f = scene.volumetricFog;
            f.scattering[ 0 ] = 0.02f; f.scattering[ 1 ] = 0.03f; f.scattering[ 2 ] = 0.04f; f.absorption[ 1 ] = 0.01f; f.anisotropy = 0.6f;
            f.height = 2.0f; f.heightFalloff = 0.1f; f.ambient[ 2 ] = 0.5f; f.start = 0.5f; f.range = 80.0f; f.gridWidth = 96; f.gridHeight = 54; f.gridDepth = 48; f.maxLights = 6;
            ASSERT_TRUE( scene.Validate( problem ) && !scene.IsEmpty() );
            ASSERT_TRUE( s.IsAmbientOcclusionOn() && s.IsReflectionOn() && s.IsDepthOfFieldOn() && s.IsMotionBlurOn() && f.IsOn() );

            CORE::CDataNode tree( "guplook", GUCEF_DATATYPE_OBJECT );
            const CORE::CDataNodeSerializableSettings settings;
            ASSERT_TRUE( scene.Serialize( tree, settings ) );
            ASSERT_TRUE( GUCEF_NULL != tree.FindChild( "screenSpace" ) && GUCEF_NULL != tree.FindChild( "volumetricFog" ) );
            TDefinition back;
            ASSERT_TRUE( back.Deserialize( tree, settings ) );
            ASSERT_TRUE( back.screenSpace.HasSameValues( s ) && back.volumetricFog.HasSameValues( f ) );

            // files: the codec is the last extension; the settings survive Save() and Load()
            const CORE::CString dir = MakeCleanTestDir( "scene_look_screen_space" );
            VFS::CVFS& vfs = VFS::CVfsGlobal::Instance()->GetVfs();
            ASSERT_TRUE( vfs.AddRoot( dir, "ogre_test_scene_look_ss", true, false, "/lookss" ) );
            ASSERT_TRUE( TDefinition::Save( "/lookss/level.guplook.json", scene, problem ) );
            TDefinition loaded;
            ASSERT_TRUE( TDefinition::Load( "/lookss/level.guplook.json", loaded, problem ) );
            ASSERT_TRUE( loaded.screenSpace.HasSameValues( s ) && loaded.volumetricFog.HasSameValues( f ) );
            ASSERT_TRUE( ReadTestFile( dir + "/level.guplook.json" ).HasSubstr( "volumetricFog" ) >= 0 );

            // refusals by name: an effect that is on without a value it needs, and values outside what the formulas allow
            TScreenSpace bad;
            bad.aoIntensity = 1.0f;
            ASSERT_FALSE( bad.Validate( problem ) );
            ASSERT_TRUE( problem.HasSubstr( "ambient occlusion" ) >= 0 && problem.HasSubstr( "radius" ) >= 0 );
            bad = TScreenSpace();
            bad.ssrIntensity = 1.0f; bad.ssrMaxDistance = 5.0f;
            ASSERT_FALSE( bad.Validate( problem ) );
            ASSERT_TRUE( problem.HasSubstr( "reflections" ) >= 0 && problem.HasSubstr( "thickness" ) >= 0 );
            bad = TScreenSpace();
            bad.dofFocalLength = 50.0f; bad.dofFStop = 2.0f; bad.dofFocusDistance = 0.04f; bad.dofMaxBlurRadius = 4.0f; bad.dofTapCount = 16;
            ASSERT_FALSE( bad.Validate( problem ) );
            ASSERT_TRUE( problem.HasSubstr( "depth of field" ) >= 0 && problem.HasSubstr( "focus distance" ) >= 0 );
            bad = TScreenSpace();
            bad.motionBlurShutter = 0.5f;
            ASSERT_FALSE( bad.Validate( problem ) );
            ASSERT_TRUE( problem.HasSubstr( "motion blur" ) >= 0 );
            bad = TScreenSpace();
            bad.aoIntensity = 2.0f;
            ASSERT_FALSE( bad.Validate( problem ) );
            bad = TScreenSpace();
            bad.aoFalloffRange = -0.1f;
            ASSERT_FALSE( bad.Validate( problem ) );
            TFog badFog;
            badFog.scattering[ 0 ] = 0.1f;
            ASSERT_FALSE( badFog.Validate( problem ) );
            ASSERT_TRUE( problem.HasSubstr( "start" ) >= 0 );
            badFog.start = 1.0f; badFog.range = 50.0f; badFog.anisotropy = 1.0f;
            ASSERT_FALSE( badFog.Validate( problem ) );
            ASSERT_TRUE( problem.HasSubstr( "anisotropy" ) >= 0 );
            badFog.anisotropy = 0.0f; badFog.gridDepth = 0;
            ASSERT_FALSE( badFog.Validate( problem ) );
            ASSERT_TRUE( problem.HasSubstr( "grid" ) >= 0 );
            badFog.gridDepth = 64; badFog.absorption[ 2 ] = -1.0f;
            ASSERT_FALSE( badFog.Validate( problem ) );
            // a document that holds a value that does not validate is not read and leaves the object as it was
            ASSERT_TRUE( WriteTestFile( dir + "/bad.guplook.json", "{\"format\":\"guplook\",\"version\":1,\"screenSpace\":{\"aoIntensity\":1.0}}" ) );
            TDefinition kept = scene;
            ASSERT_FALSE( TDefinition::Load( "/lookss/bad.guplook.json", kept, problem ) );
            ASSERT_TRUE( kept.screenSpace.HasSameValues( s ) );

            // the thin lens: values worked out by hand. f 50 mm, f/2 (A = 25 mm), focus 2000 mm, surface 4000 mm: 25 x 50 x 2000 / ( 4000 x 1950 ) = 0.3205 mm
            ASSERT_TRUE( fabs( TScreenSpace::CircleOfConfusionDiameter( 50.0, 2.0, 2000.0, 4000.0 ) - 0.320512820512820 ) < 1.0e-12 );
            ASSERT_TRUE( 0.0 == TScreenSpace::CircleOfConfusionDiameter( 50.0, 2.0, 2000.0, 2000.0 ) );
            ASSERT_TRUE( fabs( TScreenSpace::SensorWidthForFov( 50.0, 0.6911111611634243 ) - 36.0 ) < 1.0e-9 );
            // the slices: slice k begins at start ( range / start )^( k / depth ), slice 0 at the camera
            TFog grid;
            grid.start = 1.0f; grid.range = 256.0f; grid.gridDepth = 8;
            ASSERT_TRUE( 0.0 == grid.SliceStart( 0 ) && fabs( grid.SliceStart( 4 ) - 16.0 ) < 1.0e-9 && fabs( grid.SliceStart( 8 ) - 256.0 ) < 1.0e-9 );
            ASSERT_TRUE( 0 == grid.SliceOf( 0.2 ) && 3 == grid.SliceOf( 15.9 ) && 4 == grid.SliceOf( 16.1 ) && 7 == grid.SliceOf( 5000.0 ) );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Scene look definition: a .guplook.json text with the keys of the Unity and Unreal converters loads by name" )
        try
        {
            ASSERT_TRUE( LoadJsonCodec() );
            CORE::CString problem;

            // written by hand with the key names and enum names the cooker writes from CAssetLookSettings, CAssetLookVolume and CAssetSky,
            // independent of the runtime writer
            const char* const text =
                "{\"format\":\"guplook\",\"version\":1,"
                "\"look\":{\"overrides\":70,\"tonemapper\":\"custom\",\"whiteBalanceModel\":\"unity\",\"customCurveGamma\":1.25,"
                         "\"blueCorrection\":0.5,\"expandGamut\":0.75,\"highlightsMax\":0.875,"
                         "\"indirectDiffuseColour\":[1.0,0.5,0.25],\"indirectDiffuseIntensity\":0.5,\"reflectionIntensity\":0.25},"
                "\"sky\":{\"kind\":\"\",\"skyLightCubemap\":\"level_skylight\",\"skyLightCubemapAngle\":0.5,\"skyLightIntensity\":2.0,"
                        "\"skyLightRecaptureAngle\":0.125,\"skyLightRecaptureInterval\":4.0},"
                "\"volumes\":[{\"node\":\"Room.volume\",\"shape\":\"box\",\"extents\":[2.0,3.0,4.0],\"blend\":1.5,"
                             "\"falloff\":\"quadraticHalvedDistance\",\"priority\":2.0,\"weight\":1.0,"
                             "\"look\":{\"overrides\":64,\"reflectionIntensity\":0.5}}]}";

            const CORE::CString dir = MakeCleanTestDir( "scene_look_cooked" );
            VFS::CVFS& vfs = VFS::CVfsGlobal::Instance()->GetVfs();
            ASSERT_TRUE( vfs.AddRoot( dir, "ogre_test_scene_look_cooked", true, false, "/cooked" ) );
            ASSERT_TRUE( WriteTestFile( dir + "/level.guplook.json", text ) );
            TDefinition loaded;
            const bool isLoaded = TDefinition::Load( "/cooked/level.guplook.json", loaded, problem );
            vfs.UnmountArchiveByName( "ogre_test_scene_look_cooked" );
            ASSERT_TRUE( isLoaded );

            const TSettings& look = loaded.look;
            ASSERT_TRUE( ( TSettings::OVERRIDE_GRADING | TSettings::OVERRIDE_TONEMAP | TSettings::OVERRIDE_INDIRECT ) == look.overrides );
            ASSERT_TRUE( TSettings::TONEMAPPER_CUSTOM == look.tonemapper && TSettings::WHITEBALANCE_UNITY == look.whiteBalanceModel );
            ASSERT_TRUE( 1.25f == look.customCurveGamma && 0.5f == look.blueCorrection && 0.75f == look.expandGamut && 0.875f == look.highlightsMax );
            ASSERT_TRUE( 1.0f == look.indirectDiffuseColour[ 0 ] && 0.5f == look.indirectDiffuseColour[ 1 ] && 0.25f == look.indirectDiffuseColour[ 2 ] );
            ASSERT_TRUE( 0.5f == look.indirectDiffuseIntensity && 0.25f == look.reflectionIntensity );

            ASSERT_TRUE( loaded.sky.kind.IsNULLOrEmpty() && loaded.sky.skyLightCubemap == "level_skylight" );
            ASSERT_TRUE( 0.5f == loaded.sky.skyLightCubemapAngle && 2.0f == loaded.sky.skyLightIntensity );
            ASSERT_TRUE( 0.125f == loaded.sky.skyLightRecaptureAngle && 4.0f == loaded.sky.skyLightRecaptureInterval );

            ASSERT_TRUE( 1 == loaded.volumes.size() );
            const TDefinition::SVolume& volume = loaded.volumes[ 0 ];
            ASSERT_TRUE( volume.node == "Room.volume" && TDefinition::SVolume::SHAPE_BOX == volume.shape && 4.0f == volume.extents[ 2 ] );
            ASSERT_TRUE( TDefinition::SVolume::FALLOFF_QUADRATIC_HALVED_DISTANCE == volume.falloff && 1.5f == volume.blendDistance && 2.0f == volume.priority );
            ASSERT_TRUE( TSettings::OVERRIDE_INDIRECT == volume.look.overrides && 0.5f == volume.look.reflectionIntensity );
            ASSERT_TRUE( loaded.Validate( problem ) );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/
