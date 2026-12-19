/*
 *  AssetConverterLib: the look settings of a scene: exposure, tonemapping, grading, bloom and vignette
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

#include "AssetConverterLib_CAssetLookSettings.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETCONVERTER {

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

const char* const ExposureModeNames[] = { "fixed", "autoAverage", "autoHistogram" };
const char* const TonemapperNames[] = { "none", "unrealFilmic", "aces", "neutral", "custom" };
const char* const WhiteBalanceModelNames[] = { "unreal", "unity" };
const UInt32 WhiteBalanceModelCount = 2;
const UInt32 ExposureModeCount = 3;
const UInt32 TonemapperCount = 5;

UInt32
FindName( const CORE::CString& name, const char* const* names, UInt32 count, UInt32 defaultIndex )
{
    for ( UInt32 i=0; i<count; ++i )
        if ( name == names[ i ] )
            return i;
    return defaultIndex;
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CAssetLookSettings::CAssetLookSettings( void )
    : overrides( 0 )
    , exposureMode( EXPOSUREMODE_FIXED )
    , exposureEv100( 0.0f )
    , exposureMinEv100( -10.0f )
    , exposureMaxEv100( 20.0f )
    , exposureCompensation( 0.0f )
    , adaptationSpeedUp( 3.0f )
    , adaptationSpeedDown( 1.0f )
    , histogramLowPercent( 10.0f )
    , histogramHighPercent( 90.0f )
    , centreWeighted( false )
    , tonemapper( TONEMAPPER_NONE )
    , filmSlope( 0.88f )
    , filmToe( 0.55f )
    , filmShoulder( 0.26f )
    , filmBlackClip( 0.0f )
    , filmWhiteClip( 0.04f )
    , customCurveGamma( 1.0f )
    , blueCorrection( 0.6f )
    , expandGamut( 1.0f )
    , whiteBalanceModel( WHITEBALANCE_UNREAL )
    , whiteTemperature( 6500.0f )
    , whiteTint( 0.0f )
    , shadowsMax( 0.09f )
    , highlightsMin( 0.5f )
    , highlightsMax( 1.0f )
    , hueShift( 0.0f )
    , gradingLut( -1 )
    , gradingLutIntensity( 1.0f )
    , bloomIntensity( 0.0f )
    , bloomThreshold( 0.0f )
    , bloomScatter( 0.7f )
    , bloomKernel( 0 )
    , vignetteIntensity( 0.0f )
    , vignetteSmoothness( 0.2f )
    , indirectDiffuseIntensity( 1.0f )
    , reflectionIntensity( 1.0f )
    , notConverted( "notConverted", GUCEF_DATATYPE_OBJECT )
{GUCEF_TRACE;

    for ( UInt32 i=0; i<4; ++i )
    {
        saturation[ i ] = contrast[ i ] = gamma[ i ] = gain[ i ] = 1.0f;
        offset[ i ] = 0.0f;
    }
    for ( UInt32 v=0; v<RANGEVALUE_COUNT; ++v )
    {
        const Float32 value = RANGEVALUE_OFFSET == v ? 0.0f : 1.0f;
        for ( UInt32 i=0; i<4; ++i )
            shadows[ v ][ i ] = midtones[ v ][ i ] = highlights[ v ][ i ] = value;
    }
    colourFilter[ 0 ] = colourFilter[ 1 ] = colourFilter[ 2 ] = 1.0f;
    bloomTint[ 0 ] = bloomTint[ 1 ] = bloomTint[ 2 ] = 1.0f;
    vignetteColour[ 0 ] = vignetteColour[ 1 ] = vignetteColour[ 2 ] = 0.0f;
    indirectDiffuseColour[ 0 ] = indirectDiffuseColour[ 1 ] = indirectDiffuseColour[ 2 ] = 1.0f;
}

/*-------------------------------------------------------------------------*/

bool
CAssetLookSettings::IsEmpty( void ) const
{GUCEF_TRACE;

    CORE::CDataNode node( "look", GUCEF_DATATYPE_OBJECT );
    Serialize( node );
    return CAssetValueCodec::IsEmptyNode( node );
}

/*-------------------------------------------------------------------------*/

bool
CAssetLookSettings::Serialize( CORE::CDataNode& node ) const
{GUCEF_TRACE;

    const CAssetLookSettings d;
    typedef CAssetValueCodec C;

    C::WriteUInt32( node, "overrides", overrides, d.overrides );

    if ( exposureMode != d.exposureMode )
        node.SetAttribute( "exposureMode", ExposureModeNames[ exposureMode ] );
    C::WriteFloat( node, "exposureEv100", exposureEv100, d.exposureEv100 );
    C::WriteFloat( node, "exposureMinEv100", exposureMinEv100, d.exposureMinEv100 );
    C::WriteFloat( node, "exposureMaxEv100", exposureMaxEv100, d.exposureMaxEv100 );
    C::WriteFloat( node, "exposureCompensation", exposureCompensation, d.exposureCompensation );
    C::WriteFloat( node, "adaptationSpeedUp", adaptationSpeedUp, d.adaptationSpeedUp );
    C::WriteFloat( node, "adaptationSpeedDown", adaptationSpeedDown, d.adaptationSpeedDown );
    C::WriteFloat( node, "histogramLowPercent", histogramLowPercent, d.histogramLowPercent );
    C::WriteFloat( node, "histogramHighPercent", histogramHighPercent, d.histogramHighPercent );
    C::WriteBool( node, "centreWeighted", centreWeighted, d.centreWeighted );

    if ( tonemapper != d.tonemapper )
        node.SetAttribute( "tonemapper", TonemapperNames[ tonemapper ] );
    C::WriteFloat( node, "filmSlope", filmSlope, d.filmSlope );
    C::WriteFloat( node, "filmToe", filmToe, d.filmToe );
    C::WriteFloat( node, "filmShoulder", filmShoulder, d.filmShoulder );
    C::WriteFloat( node, "filmBlackClip", filmBlackClip, d.filmBlackClip );
    C::WriteFloat( node, "filmWhiteClip", filmWhiteClip, d.filmWhiteClip );
    C::WriteFloat( node, "customCurveGamma", customCurveGamma, d.customCurveGamma );
    C::WriteFloat( node, "blueCorrection", blueCorrection, d.blueCorrection );
    C::WriteFloat( node, "expandGamut", expandGamut, d.expandGamut );

    if ( whiteBalanceModel != d.whiteBalanceModel )
        node.SetAttribute( "whiteBalanceModel", WhiteBalanceModelNames[ whiteBalanceModel ] );
    C::WriteFloat( node, "whiteTemperature", whiteTemperature, d.whiteTemperature );
    C::WriteFloat( node, "whiteTint", whiteTint, d.whiteTint );
    C::WriteFloats( node, "saturation", saturation, d.saturation, 4 );
    C::WriteFloats( node, "contrast", contrast, d.contrast, 4 );
    C::WriteFloats( node, "gamma", gamma, d.gamma, 4 );
    C::WriteFloats( node, "gain", gain, d.gain, 4 );
    C::WriteFloats( node, "offset", offset, d.offset, 4 );
    C::WriteFloats( node, "shadows", &shadows[ 0 ][ 0 ], &d.shadows[ 0 ][ 0 ], RANGEVALUE_COUNT * 4 );
    C::WriteFloats( node, "midtones", &midtones[ 0 ][ 0 ], &d.midtones[ 0 ][ 0 ], RANGEVALUE_COUNT * 4 );
    C::WriteFloats( node, "highlights", &highlights[ 0 ][ 0 ], &d.highlights[ 0 ][ 0 ], RANGEVALUE_COUNT * 4 );
    C::WriteFloat( node, "shadowsMax", shadowsMax, d.shadowsMax );
    C::WriteFloat( node, "highlightsMin", highlightsMin, d.highlightsMin );
    C::WriteFloat( node, "highlightsMax", highlightsMax, d.highlightsMax );
    C::WriteFloats( node, "colourFilter", colourFilter, d.colourFilter, 3 );
    C::WriteFloat( node, "hueShift", hueShift, d.hueShift );
    C::WriteInt32( node, "gradingLut", gradingLut, d.gradingLut );
    C::WriteFloat( node, "gradingLutIntensity", gradingLutIntensity, d.gradingLutIntensity );

    C::WriteFloat( node, "bloomIntensity", bloomIntensity, d.bloomIntensity );
    C::WriteFloat( node, "bloomThreshold", bloomThreshold, d.bloomThreshold );
    C::WriteFloat( node, "bloomScatter", bloomScatter, d.bloomScatter );
    C::WriteFloats( node, "bloomTint", bloomTint, d.bloomTint, 3 );
    C::WriteInt32( node, "bloomKernel", bloomKernel, d.bloomKernel );

    C::WriteFloat( node, "vignetteIntensity", vignetteIntensity, d.vignetteIntensity );
    C::WriteFloat( node, "vignetteSmoothness", vignetteSmoothness, d.vignetteSmoothness );
    C::WriteFloats( node, "vignetteColour", vignetteColour, d.vignetteColour, 3 );

    C::WriteFloats( node, "indirectDiffuseColour", indirectDiffuseColour, d.indirectDiffuseColour, 3 );
    C::WriteFloat( node, "indirectDiffuseIntensity", indirectDiffuseIntensity, d.indirectDiffuseIntensity );
    C::WriteFloat( node, "reflectionIntensity", reflectionIntensity, d.reflectionIntensity );

    if ( !C::IsEmptyNode( notConverted ) )
    {
        CORE::CDataNode* copy = node.AddChild( notConverted );
        if ( GUCEF_NULL == copy )
            return false;
        copy->SetName( "notConverted" );
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CAssetLookSettings::Deserialize( const CORE::CDataNode& node )
{GUCEF_TRACE;

    const CAssetLookSettings d;
    typedef CAssetValueCodec C;
    *this = d;

    overrides = C::ReadUInt32( node, "overrides", d.overrides );

    exposureMode = (EExposureMode) FindName( C::ReadString( node, "exposureMode", "" ), ExposureModeNames, ExposureModeCount, (UInt32) d.exposureMode );
    exposureEv100 = C::ReadFloat( node, "exposureEv100", d.exposureEv100 );
    exposureMinEv100 = C::ReadFloat( node, "exposureMinEv100", d.exposureMinEv100 );
    exposureMaxEv100 = C::ReadFloat( node, "exposureMaxEv100", d.exposureMaxEv100 );
    exposureCompensation = C::ReadFloat( node, "exposureCompensation", d.exposureCompensation );
    adaptationSpeedUp = C::ReadFloat( node, "adaptationSpeedUp", d.adaptationSpeedUp );
    adaptationSpeedDown = C::ReadFloat( node, "adaptationSpeedDown", d.adaptationSpeedDown );
    histogramLowPercent = C::ReadFloat( node, "histogramLowPercent", d.histogramLowPercent );
    histogramHighPercent = C::ReadFloat( node, "histogramHighPercent", d.histogramHighPercent );
    centreWeighted = C::ReadBool( node, "centreWeighted", d.centreWeighted );

    tonemapper = (ETonemapper) FindName( C::ReadString( node, "tonemapper", "" ), TonemapperNames, TonemapperCount, (UInt32) d.tonemapper );
    filmSlope = C::ReadFloat( node, "filmSlope", d.filmSlope );
    filmToe = C::ReadFloat( node, "filmToe", d.filmToe );
    filmShoulder = C::ReadFloat( node, "filmShoulder", d.filmShoulder );
    filmBlackClip = C::ReadFloat( node, "filmBlackClip", d.filmBlackClip );
    filmWhiteClip = C::ReadFloat( node, "filmWhiteClip", d.filmWhiteClip );
    customCurveGamma = C::ReadFloat( node, "customCurveGamma", d.customCurveGamma );
    blueCorrection = C::ReadFloat( node, "blueCorrection", d.blueCorrection );
    expandGamut = C::ReadFloat( node, "expandGamut", d.expandGamut );

    whiteBalanceModel = (EWhiteBalanceModel) FindName( C::ReadString( node, "whiteBalanceModel", "" ), WhiteBalanceModelNames, WhiteBalanceModelCount, (UInt32) d.whiteBalanceModel );
    whiteTemperature = C::ReadFloat( node, "whiteTemperature", d.whiteTemperature );
    whiteTint = C::ReadFloat( node, "whiteTint", d.whiteTint );
    C::ReadFloats( node, "saturation", saturation, d.saturation, 4 );
    C::ReadFloats( node, "contrast", contrast, d.contrast, 4 );
    C::ReadFloats( node, "gamma", gamma, d.gamma, 4 );
    C::ReadFloats( node, "gain", gain, d.gain, 4 );
    C::ReadFloats( node, "offset", offset, d.offset, 4 );
    C::ReadFloats( node, "shadows", &shadows[ 0 ][ 0 ], &d.shadows[ 0 ][ 0 ], RANGEVALUE_COUNT * 4 );
    C::ReadFloats( node, "midtones", &midtones[ 0 ][ 0 ], &d.midtones[ 0 ][ 0 ], RANGEVALUE_COUNT * 4 );
    C::ReadFloats( node, "highlights", &highlights[ 0 ][ 0 ], &d.highlights[ 0 ][ 0 ], RANGEVALUE_COUNT * 4 );
    shadowsMax = C::ReadFloat( node, "shadowsMax", d.shadowsMax );
    highlightsMin = C::ReadFloat( node, "highlightsMin", d.highlightsMin );
    highlightsMax = C::ReadFloat( node, "highlightsMax", d.highlightsMax );
    C::ReadFloats( node, "colourFilter", colourFilter, d.colourFilter, 3 );
    hueShift = C::ReadFloat( node, "hueShift", d.hueShift );
    gradingLut = C::ReadInt32( node, "gradingLut", d.gradingLut );
    gradingLutIntensity = C::ReadFloat( node, "gradingLutIntensity", d.gradingLutIntensity );

    bloomIntensity = C::ReadFloat( node, "bloomIntensity", d.bloomIntensity );
    bloomThreshold = C::ReadFloat( node, "bloomThreshold", d.bloomThreshold );
    bloomScatter = C::ReadFloat( node, "bloomScatter", d.bloomScatter );
    C::ReadFloats( node, "bloomTint", bloomTint, d.bloomTint, 3 );
    bloomKernel = C::ReadInt32( node, "bloomKernel", d.bloomKernel );

    vignetteIntensity = C::ReadFloat( node, "vignetteIntensity", d.vignetteIntensity );
    vignetteSmoothness = C::ReadFloat( node, "vignetteSmoothness", d.vignetteSmoothness );
    C::ReadFloats( node, "vignetteColour", vignetteColour, d.vignetteColour, 3 );

    C::ReadFloats( node, "indirectDiffuseColour", indirectDiffuseColour, d.indirectDiffuseColour, 3 );
    indirectDiffuseIntensity = C::ReadFloat( node, "indirectDiffuseIntensity", d.indirectDiffuseIntensity );
    reflectionIntensity = C::ReadFloat( node, "reflectionIntensity", d.reflectionIntensity );

    const CORE::CDataNode* converted = node.FindChild( "notConverted" );
    if ( GUCEF_NULL != converted )
    {
        notConverted = *converted;
        notConverted.SetName( "notConverted" );
    }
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
