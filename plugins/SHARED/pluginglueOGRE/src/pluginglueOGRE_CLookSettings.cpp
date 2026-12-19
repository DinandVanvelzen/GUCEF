/*
 *  pluginglueOGRE: the look settings of a scene at run time: exposure, tonemapping, grading, bloom and vignette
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

#include <stdlib.h>

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRE_CLOOKSETTINGS_H
#include "pluginglueOGRE_CLookSettings.h"
#define GUCEF_PLUGINGLUE_OGRE_CLOOKSETTINGS_H
#endif /* GUCEF_PLUGINGLUE_OGRE_CLOOKSETTINGS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace PLUGINGLUE {
namespace OGRE {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CLookSettings::CLookSettings( void )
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
    , gradingLutTexture()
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
CLookSettings::IsEmpty( void ) const
{GUCEF_TRACE;

    return 0 == overrides;
}

/*-------------------------------------------------------------------------*/

namespace {

const char* const ExposureModeNames[] = { "fixed", "autoAverage", "autoHistogram" };
const char* const TonemapperNames[] = { "none", "unrealFilmic", "aces", "neutral", "custom" };
const char* const WhiteBalanceModelNames[] = { "unreal", "unity" };
const char* const RangeNames[] = { "shadows", "midtones", "highlights" };
const char* const RangeValueNames[] = { "saturation", "contrast", "gamma", "gain", "offset" };

inline bool
IsFinite( Float32 value )
{
    return value == value && value - value == 0.0f;
}

bool
AreFinite( const Float32* values, UInt32 count )
{GUCEF_TRACE;

    for ( UInt32 i=0; i<count; ++i )
        if ( !IsFinite( values[ i ] ) )
            return false;
    return true;
}

bool
AreEqual( const Float32* a, const Float32* b, UInt32 count )
{GUCEF_TRACE;

    for ( UInt32 i=0; i<count; ++i )
        if ( a[ i ] != b[ i ] )
            return false;
    return true;
}

/** Stores the values as the children of an array node; false when the node cannot be made */
bool
WriteFloats( CORE::CDataNode& node, const char* name, const Float32* values, UInt32 count )
{GUCEF_TRACE;

    CORE::CDataNode* array = node.AddChild( name, GUCEF_DATATYPE_ARRAY );
    if ( GUCEF_NULL == array )
        return false;
    for ( UInt32 i=0; i<count; ++i )
        if ( GUCEF_NULL == array->AddValueAsChild( CORE::CVariant( values[ i ] ) ) )
            return false;
    return true;
}

/**
 *  Reads 'count' values from the children of an array node or from a text with blanks, commas or semicolons between the
 *  values; the values that are not there keep what 'values' holds
 */
void
ReadFloats( const CORE::CDataNode& node, const char* name, Float32* values, UInt32 count )
{GUCEF_TRACE;

    const CORE::CDataNode* array = node.FindChild( name );
    if ( GUCEF_NULL != array && array->HasChildren() )
    {
        UInt32 index = 0;
        for ( const CORE::CDataNode* child = array->GetFirstChild(); GUCEF_NULL != child && index < count; child = child->GetNext(), ++index )
            values[ index ] = child->GetValue().AsFloat32( values[ index ] );
        return;
    }

    const CORE::CString text = node.GetAttributeValueOrChildValueByName( name ).AsString();
    const char* cursor = text.C_String();
    if ( GUCEF_NULL == cursor )
        return;
    UInt32 index = 0;
    while ( '\0' != *cursor && index < count )
    {
        while ( ' ' == *cursor || ',' == *cursor || ';' == *cursor || '\t' == *cursor )
            ++cursor;
        if ( '\0' == *cursor )
            break;
        char* end = GUCEF_NULL;
        const double parsed = ::strtod( cursor, &end );
        if ( end == cursor )
            break;
        values[ index++ ] = (Float32) parsed;
        cursor = end;
    }
}

CORE::CString
ReadString( const CORE::CDataNode& node, const char* name )
{GUCEF_TRACE;

    return node.GetAttributeValueOrChildValueByName( name ).AsString();
}

/** Reads an enumeration written as a name or as its number */
UInt32
ReadEnum( const CORE::CDataNode& node, const char* name, const char* const* names, UInt32 count, UInt32 defaultValue )
{GUCEF_TRACE;

    const CORE::CVariant& variant = node.GetAttributeValueOrChildValueByName( name );
    const CORE::CString text = variant.AsString();
    if ( text.IsNULLOrEmpty() )
        return defaultValue;
    for ( UInt32 i=0; i<count; ++i )
        if ( text.Equals( names[ i ], false ) )
            return i;
    const UInt32 number = variant.AsUInt32( count );
    return number < count ? number : defaultValue;
}

inline Float32
Lerp( Float32 from, Float32 to, Float32 weight )
{
    return from * ( 1.0f - weight ) + to * weight;
}

void
LerpFloats( Float32* values, const Float32* target, UInt32 count, Float32 weight )
{GUCEF_TRACE;

    for ( UInt32 i=0; i<count; ++i )
        values[ i ] = Lerp( values[ i ], target[ i ], weight );
}

}

/*-------------------------------------------------------------------------*/

bool
CLookSettings::Validate( CORE::CString& problem ) const
{GUCEF_TRACE;

    const Float32 scalars[] = { exposureEv100, exposureMinEv100, exposureMaxEv100, exposureCompensation, adaptationSpeedUp,
                                adaptationSpeedDown, histogramLowPercent, histogramHighPercent, filmSlope, filmToe, filmShoulder,
                                filmBlackClip, filmWhiteClip, customCurveGamma, blueCorrection, expandGamut, whiteTemperature, whiteTint,
                                shadowsMax, highlightsMin, highlightsMax, hueShift,
                                gradingLutIntensity, bloomIntensity, bloomThreshold, bloomScatter, vignetteIntensity,
                                vignetteSmoothness, indirectDiffuseIntensity, reflectionIntensity };
    if ( !AreFinite( scalars, (UInt32) ( sizeof( scalars ) / sizeof( scalars[ 0 ] ) ) ) ||
         !AreFinite( saturation, 4 ) || !AreFinite( contrast, 4 ) || !AreFinite( gamma, 4 ) || !AreFinite( gain, 4 ) ||
         !AreFinite( offset, 4 ) || !AreFinite( colourFilter, 3 ) || !AreFinite( bloomTint, 3 ) || !AreFinite( vignetteColour, 3 ) ||
         !AreFinite( indirectDiffuseColour, 3 ) )
    {
        problem = "a look setting is not a finite number";
        return false;
    }
    for ( UInt32 v=0; v<RANGEVALUE_COUNT; ++v )
    {
        if ( !AreFinite( shadows[ v ], 4 ) || !AreFinite( midtones[ v ], 4 ) || !AreFinite( highlights[ v ], 4 ) )
        {
            problem = CORE::CString( "a grading value of a range (" ) + RangeValueNames[ v ] + ") is not a finite number";
            return false;
        }
    }
    if ( adaptationSpeedUp < 0.0f || adaptationSpeedDown < 0.0f )
    {
        problem = "the adaptation speeds cannot be negative";
        return false;
    }
    if ( histogramLowPercent < 0.0f || histogramHighPercent > 100.0f || histogramLowPercent > histogramHighPercent )
    {
        problem = "the histogram percentiles must be between 0 and 100 with the low one not above the high one";
        return false;
    }
    if ( WHITEBALANCE_UNREAL == whiteBalanceModel && whiteTemperature <= 0.0f )
    {
        problem = "the white balance temperature must be positive";
        return false;
    }
    if ( (UInt32) whiteBalanceModel > (UInt32) WHITEBALANCE_UNITY )
    {
        problem = "unknown white balance model";
        return false;
    }
    if ( (UInt32) exposureMode > (UInt32) EXPOSUREMODE_AUTO_HISTOGRAM )
    {
        problem = "unknown exposure mode";
        return false;
    }
    if ( (UInt32) tonemapper > (UInt32) TONEMAPPER_CUSTOM )
    {
        problem = "unknown tonemapper";
        return false;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CLookSettings::Serialize( CORE::CDataNode& node ) const
{GUCEF_TRACE;

    CORE::CString problem;
    if ( !Validate( problem ) )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "CLookSettings::Serialize: " << problem );
        return false;
    }

    const CLookSettings defaults;
    bool ok = true;

    if ( 0 != overrides )
        ok = ok && node.SetAttribute( "overrides", overrides );
    if ( exposureMode != defaults.exposureMode )
        ok = ok && node.SetAttribute( "exposureMode", CORE::CVariant( CORE::CString( ExposureModeNames[ exposureMode ] ) ) );
    if ( tonemapper != defaults.tonemapper )
        ok = ok && node.SetAttribute( "tonemapper", CORE::CVariant( CORE::CString( TonemapperNames[ tonemapper ] ) ) );
    if ( whiteBalanceModel != defaults.whiteBalanceModel )
        ok = ok && node.SetAttribute( "whiteBalanceModel", CORE::CVariant( CORE::CString( WhiteBalanceModelNames[ whiteBalanceModel ] ) ) );
    if ( centreWeighted != defaults.centreWeighted )
        ok = ok && node.SetAttribute( "centreWeighted", centreWeighted );

    #define GUCEF_LOOK_WRITE_SCALAR( member ) if ( member != defaults.member ) ok = ok && node.SetAttribute( #member, member );
    GUCEF_LOOK_WRITE_SCALAR( exposureEv100 )
    GUCEF_LOOK_WRITE_SCALAR( exposureMinEv100 )
    GUCEF_LOOK_WRITE_SCALAR( exposureMaxEv100 )
    GUCEF_LOOK_WRITE_SCALAR( exposureCompensation )
    GUCEF_LOOK_WRITE_SCALAR( adaptationSpeedUp )
    GUCEF_LOOK_WRITE_SCALAR( adaptationSpeedDown )
    GUCEF_LOOK_WRITE_SCALAR( histogramLowPercent )
    GUCEF_LOOK_WRITE_SCALAR( histogramHighPercent )
    GUCEF_LOOK_WRITE_SCALAR( filmSlope )
    GUCEF_LOOK_WRITE_SCALAR( filmToe )
    GUCEF_LOOK_WRITE_SCALAR( filmShoulder )
    GUCEF_LOOK_WRITE_SCALAR( filmBlackClip )
    GUCEF_LOOK_WRITE_SCALAR( filmWhiteClip )
    GUCEF_LOOK_WRITE_SCALAR( customCurveGamma )
    GUCEF_LOOK_WRITE_SCALAR( blueCorrection )
    GUCEF_LOOK_WRITE_SCALAR( expandGamut )
    GUCEF_LOOK_WRITE_SCALAR( whiteTemperature )
    GUCEF_LOOK_WRITE_SCALAR( whiteTint )
    GUCEF_LOOK_WRITE_SCALAR( shadowsMax )
    GUCEF_LOOK_WRITE_SCALAR( highlightsMin )
    GUCEF_LOOK_WRITE_SCALAR( highlightsMax )
    GUCEF_LOOK_WRITE_SCALAR( hueShift )
    GUCEF_LOOK_WRITE_SCALAR( gradingLutIntensity )
    GUCEF_LOOK_WRITE_SCALAR( bloomIntensity )
    GUCEF_LOOK_WRITE_SCALAR( bloomThreshold )
    GUCEF_LOOK_WRITE_SCALAR( bloomScatter )
    GUCEF_LOOK_WRITE_SCALAR( vignetteIntensity )
    GUCEF_LOOK_WRITE_SCALAR( vignetteSmoothness )
    GUCEF_LOOK_WRITE_SCALAR( indirectDiffuseIntensity )
    GUCEF_LOOK_WRITE_SCALAR( reflectionIntensity )
    #undef GUCEF_LOOK_WRITE_SCALAR

    if ( bloomKernel != defaults.bloomKernel )
        ok = ok && node.SetAttribute( "bloomKernel", bloomKernel );
    if ( !gradingLutTexture.IsNULLOrEmpty() )
        ok = ok && node.SetAttribute( "gradingLutTexture", CORE::CVariant( gradingLutTexture ) );

    #define GUCEF_LOOK_WRITE_ARRAY( member, count ) if ( !AreEqual( member, defaults.member, count ) ) ok = ok && WriteFloats( node, #member, member, count );
    GUCEF_LOOK_WRITE_ARRAY( saturation, 4 )
    GUCEF_LOOK_WRITE_ARRAY( contrast, 4 )
    GUCEF_LOOK_WRITE_ARRAY( gamma, 4 )
    GUCEF_LOOK_WRITE_ARRAY( gain, 4 )
    GUCEF_LOOK_WRITE_ARRAY( offset, 4 )
    GUCEF_LOOK_WRITE_ARRAY( colourFilter, 3 )
    GUCEF_LOOK_WRITE_ARRAY( bloomTint, 3 )
    GUCEF_LOOK_WRITE_ARRAY( vignetteColour, 3 )
    GUCEF_LOOK_WRITE_ARRAY( indirectDiffuseColour, 3 )
    #undef GUCEF_LOOK_WRITE_ARRAY

    const Float32 ( *ranges[ 3 ] )[ 4 ] = { shadows, midtones, highlights };
    const Float32 ( *defaultRanges[ 3 ] )[ 4 ] = { defaults.shadows, defaults.midtones, defaults.highlights };
    for ( UInt32 r=0; r<3; ++r )
    {
        CORE::CDataNode* range = GUCEF_NULL;
        for ( UInt32 v=0; v<RANGEVALUE_COUNT; ++v )
        {
            if ( AreEqual( ranges[ r ][ v ], defaultRanges[ r ][ v ], 4 ) )
                continue;
            if ( GUCEF_NULL == range )
                range = node.AddChild( RangeNames[ r ], GUCEF_DATATYPE_OBJECT );
            ok = ok && GUCEF_NULL != range && WriteFloats( *range, RangeValueNames[ v ], ranges[ r ][ v ], 4 );
        }
    }

    if ( notConverted.HasChildren() || GUCEF_NULL != notConverted.GetAttribute( (UInt32) 0 ) )
        ok = ok && GUCEF_NULL != node.AddChild( notConverted );
    return ok;
}

/*-------------------------------------------------------------------------*/

bool
CLookSettings::Deserialize( const CORE::CDataNode& node, CORE::CString& problem )
{GUCEF_TRACE;

    CLookSettings parsed;

    parsed.overrides = node.GetAttributeValueOrChildValueByName( "overrides" ).AsUInt32( 0 );
    parsed.exposureMode = (EExposureMode) ReadEnum( node, "exposureMode", ExposureModeNames, 3, (UInt32) parsed.exposureMode );
    parsed.tonemapper = (ETonemapper) ReadEnum( node, "tonemapper", TonemapperNames, 5, (UInt32) parsed.tonemapper );
    parsed.whiteBalanceModel = (EWhiteBalanceModel) ReadEnum( node, "whiteBalanceModel", WhiteBalanceModelNames, 2, (UInt32) parsed.whiteBalanceModel );
    parsed.centreWeighted = node.GetAttributeValueOrChildValueByName( "centreWeighted" ).AsBool( parsed.centreWeighted );

    #define GUCEF_LOOK_READ_SCALAR( member ) parsed.member = node.GetAttributeValueOrChildValueByName( #member ).AsFloat32( parsed.member );
    GUCEF_LOOK_READ_SCALAR( exposureEv100 )
    GUCEF_LOOK_READ_SCALAR( exposureMinEv100 )
    GUCEF_LOOK_READ_SCALAR( exposureMaxEv100 )
    GUCEF_LOOK_READ_SCALAR( exposureCompensation )
    GUCEF_LOOK_READ_SCALAR( adaptationSpeedUp )
    GUCEF_LOOK_READ_SCALAR( adaptationSpeedDown )
    GUCEF_LOOK_READ_SCALAR( histogramLowPercent )
    GUCEF_LOOK_READ_SCALAR( histogramHighPercent )
    GUCEF_LOOK_READ_SCALAR( filmSlope )
    GUCEF_LOOK_READ_SCALAR( filmToe )
    GUCEF_LOOK_READ_SCALAR( filmShoulder )
    GUCEF_LOOK_READ_SCALAR( filmBlackClip )
    GUCEF_LOOK_READ_SCALAR( filmWhiteClip )
    GUCEF_LOOK_READ_SCALAR( customCurveGamma )
    GUCEF_LOOK_READ_SCALAR( blueCorrection )
    GUCEF_LOOK_READ_SCALAR( expandGamut )
    GUCEF_LOOK_READ_SCALAR( whiteTemperature )
    GUCEF_LOOK_READ_SCALAR( whiteTint )
    GUCEF_LOOK_READ_SCALAR( shadowsMax )
    GUCEF_LOOK_READ_SCALAR( highlightsMin )
    GUCEF_LOOK_READ_SCALAR( highlightsMax )
    GUCEF_LOOK_READ_SCALAR( hueShift )
    GUCEF_LOOK_READ_SCALAR( gradingLutIntensity )
    GUCEF_LOOK_READ_SCALAR( bloomIntensity )
    GUCEF_LOOK_READ_SCALAR( bloomThreshold )
    GUCEF_LOOK_READ_SCALAR( bloomScatter )
    GUCEF_LOOK_READ_SCALAR( vignetteIntensity )
    GUCEF_LOOK_READ_SCALAR( vignetteSmoothness )
    GUCEF_LOOK_READ_SCALAR( indirectDiffuseIntensity )
    GUCEF_LOOK_READ_SCALAR( reflectionIntensity )
    #undef GUCEF_LOOK_READ_SCALAR

    parsed.bloomKernel = node.GetAttributeValueOrChildValueByName( "bloomKernel" ).AsInt32( parsed.bloomKernel );
    parsed.gradingLutTexture = ReadString( node, "gradingLutTexture" );

    ReadFloats( node, "saturation", parsed.saturation, 4 );
    ReadFloats( node, "contrast", parsed.contrast, 4 );
    ReadFloats( node, "gamma", parsed.gamma, 4 );
    ReadFloats( node, "gain", parsed.gain, 4 );
    ReadFloats( node, "offset", parsed.offset, 4 );
    ReadFloats( node, "colourFilter", parsed.colourFilter, 3 );
    ReadFloats( node, "bloomTint", parsed.bloomTint, 3 );
    ReadFloats( node, "vignetteColour", parsed.vignetteColour, 3 );
    ReadFloats( node, "indirectDiffuseColour", parsed.indirectDiffuseColour, 3 );

    Float32 ( *ranges[ 3 ] )[ 4 ] = { parsed.shadows, parsed.midtones, parsed.highlights };
    for ( UInt32 r=0; r<3; ++r )
    {
        const CORE::CDataNode* range = node.FindChild( RangeNames[ r ] );
        if ( GUCEF_NULL == range )
            continue;
        for ( UInt32 v=0; v<RANGEVALUE_COUNT; ++v )
            ReadFloats( *range, RangeValueNames[ v ], ranges[ r ][ v ], 4 );
    }

    const CORE::CDataNode* source = node.FindChild( "notConverted" );
    if ( GUCEF_NULL != source )
        parsed.notConverted.Copy( *source );

    if ( !parsed.Validate( problem ) )
        return false;
    *this = parsed;
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CLookSettings::Blend( const CLookSettings& other, Float32 weight, CORE::CString& problem )
{GUCEF_TRACE;

    if ( !IsFinite( weight ) )
    {
        problem = "the blend weight is not a finite number";
        return false;
    }
    if ( weight > 1.0f )
        weight = 1.0f;
    if ( !( weight > 0.0f ) || 0 == other.overrides )
        return true;

    const bool discrete = weight >= 0.5f;

    if ( 0 != ( other.overrides & OVERRIDE_EXPOSURE ) )
    {
        exposureEv100 = Lerp( exposureEv100, other.exposureEv100, weight );
        exposureMinEv100 = Lerp( exposureMinEv100, other.exposureMinEv100, weight );
        exposureMaxEv100 = Lerp( exposureMaxEv100, other.exposureMaxEv100, weight );
        exposureCompensation = Lerp( exposureCompensation, other.exposureCompensation, weight );
        adaptationSpeedUp = Lerp( adaptationSpeedUp, other.adaptationSpeedUp, weight );
        adaptationSpeedDown = Lerp( adaptationSpeedDown, other.adaptationSpeedDown, weight );
        histogramLowPercent = Lerp( histogramLowPercent, other.histogramLowPercent, weight );
        histogramHighPercent = Lerp( histogramHighPercent, other.histogramHighPercent, weight );
        if ( discrete )
        {
            exposureMode = other.exposureMode;
            centreWeighted = other.centreWeighted;
        }
    }

    if ( 0 != ( other.overrides & OVERRIDE_GRADING ) )
    {
        if ( whiteBalanceModel == other.whiteBalanceModel )
        {
            whiteTemperature = Lerp( whiteTemperature, other.whiteTemperature, weight );
            whiteTint = Lerp( whiteTint, other.whiteTint, weight );
        }
        else if ( discrete )
        {
            // the values of the two models do not mix: the model of the volume takes over from half way
            whiteBalanceModel = other.whiteBalanceModel;
            whiteTemperature = other.whiteTemperature;
            whiteTint = other.whiteTint;
        }
        LerpFloats( saturation, other.saturation, 4, weight );
        LerpFloats( contrast, other.contrast, 4, weight );
        LerpFloats( gamma, other.gamma, 4, weight );
        LerpFloats( gain, other.gain, 4, weight );
        LerpFloats( offset, other.offset, 4, weight );
        for ( UInt32 v=0; v<RANGEVALUE_COUNT; ++v )
        {
            LerpFloats( shadows[ v ], other.shadows[ v ], 4, weight );
            LerpFloats( midtones[ v ], other.midtones[ v ], 4, weight );
            LerpFloats( highlights[ v ], other.highlights[ v ], 4, weight );
        }
        shadowsMax = Lerp( shadowsMax, other.shadowsMax, weight );
        highlightsMin = Lerp( highlightsMin, other.highlightsMin, weight );
        highlightsMax = Lerp( highlightsMax, other.highlightsMax, weight );
        LerpFloats( colourFilter, other.colourFilter, 3, weight );
        hueShift = Lerp( hueShift, other.hueShift, weight );
        gradingLutIntensity = Lerp( gradingLutIntensity, other.gradingLutIntensity, weight );
        if ( discrete )
            gradingLutTexture = other.gradingLutTexture;
    }

    if ( 0 != ( other.overrides & OVERRIDE_TONEMAP ) )
    {
        filmSlope = Lerp( filmSlope, other.filmSlope, weight );
        filmToe = Lerp( filmToe, other.filmToe, weight );
        filmShoulder = Lerp( filmShoulder, other.filmShoulder, weight );
        filmBlackClip = Lerp( filmBlackClip, other.filmBlackClip, weight );
        filmWhiteClip = Lerp( filmWhiteClip, other.filmWhiteClip, weight );
        customCurveGamma = Lerp( customCurveGamma, other.customCurveGamma, weight );
        blueCorrection = Lerp( blueCorrection, other.blueCorrection, weight );
        expandGamut = Lerp( expandGamut, other.expandGamut, weight );
        if ( discrete )
            tonemapper = other.tonemapper;
    }

    if ( 0 != ( other.overrides & OVERRIDE_BLOOM ) )
    {
        bloomIntensity = Lerp( bloomIntensity, other.bloomIntensity, weight );
        bloomThreshold = Lerp( bloomThreshold, other.bloomThreshold, weight );
        bloomScatter = Lerp( bloomScatter, other.bloomScatter, weight );
        LerpFloats( bloomTint, other.bloomTint, 3, weight );
        if ( discrete )
            bloomKernel = other.bloomKernel;
    }

    if ( 0 != ( other.overrides & OVERRIDE_VIGNETTE ) )
    {
        vignetteIntensity = Lerp( vignetteIntensity, other.vignetteIntensity, weight );
        vignetteSmoothness = Lerp( vignetteSmoothness, other.vignetteSmoothness, weight );
        LerpFloats( vignetteColour, other.vignetteColour, 3, weight );
    }

    if ( 0 != ( other.overrides & OVERRIDE_INDIRECT ) )
    {
        LerpFloats( indirectDiffuseColour, other.indirectDiffuseColour, 3, weight );
        indirectDiffuseIntensity = Lerp( indirectDiffuseIntensity, other.indirectDiffuseIntensity, weight );
        reflectionIntensity = Lerp( reflectionIntensity, other.reflectionIntensity, weight );
    }

    overrides |= other.overrides;
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CLookSettings::HasSameGrading( const CLookSettings& other ) const
{GUCEF_TRACE;

    const Float32 scalars[] = { filmSlope, filmToe, filmShoulder, filmBlackClip, filmWhiteClip, customCurveGamma, blueCorrection,
                                expandGamut, whiteTemperature, whiteTint, shadowsMax, highlightsMin, highlightsMax, hueShift,
                                gradingLutIntensity };
    const Float32 otherScalars[] = { other.filmSlope, other.filmToe, other.filmShoulder, other.filmBlackClip, other.filmWhiteClip,
                                     other.customCurveGamma, other.blueCorrection, other.expandGamut, other.whiteTemperature,
                                     other.whiteTint, other.shadowsMax, other.highlightsMin, other.highlightsMax, other.hueShift,
                                     other.gradingLutIntensity };
    for ( UInt32 i=0; i<sizeof( scalars ) / sizeof( scalars[ 0 ] ); ++i )
    {
        if ( scalars[ i ] != otherScalars[ i ] )
            return false;
    }
    if ( tonemapper != other.tonemapper || whiteBalanceModel != other.whiteBalanceModel || gradingLutTexture != other.gradingLutTexture )
        return false;
    for ( UInt32 i=0; i<4; ++i )
    {
        if ( saturation[ i ] != other.saturation[ i ] || contrast[ i ] != other.contrast[ i ] || gamma[ i ] != other.gamma[ i ] ||
             gain[ i ] != other.gain[ i ] || offset[ i ] != other.offset[ i ] )
            return false;
        for ( UInt32 r=0; r<RANGEVALUE_COUNT; ++r )
        {
            if ( shadows[ r ][ i ] != other.shadows[ r ][ i ] || midtones[ r ][ i ] != other.midtones[ r ][ i ] ||
                 highlights[ r ][ i ] != other.highlights[ r ][ i ] )
                return false;
        }
    }
    for ( UInt32 i=0; i<3; ++i )
    {
        if ( colourFilter[ i ] != other.colourFilter[ i ] )
            return false;
    }
    return true;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace OGRE */
}; /* namespace PLUGINGLUE */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
