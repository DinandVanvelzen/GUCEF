/*
 *  gucefMATERIAL: the look settings of a scene at run time: exposure, tonemapping, grading, bloom and vignette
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

#ifndef GUCEF_MATERIAL_CLOOKSETTINGS_H
#include "gucefMATERIAL_CLookSettings.h"
#define GUCEF_MATERIAL_CLOOKSETTINGS_H
#endif /* GUCEF_MATERIAL_CLOOKSETTINGS_H ? */

#ifndef GUCEF_MATH_SCALARFUNCTIONS_H
#include "gucefMATH_ScalarFunctions.h"
#define GUCEF_MATH_SCALARFUNCTIONS_H
#endif /* GUCEF_MATH_SCALARFUNCTIONS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace MATERIAL {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

bool
CLookSettings::WriteFloatArray( CORE::CDataNode& node, const char* name, const Float32* values, UInt32 count )
{GUCEF_TRACE;

    CORE::CDataNode* array = node.AddChild( name, GUCEF_DATATYPE_ARRAY );
    if ( GUCEF_NULL == array )
        return false;
    for ( UInt32 i=0; i<count; ++i )
        if ( GUCEF_NULL == array->AddValueAsChild( CORE::CVariant( values[ i ] ) ) )
            return false;
    return true;
}

/*-------------------------------------------------------------------------*/

void
CLookSettings::ReadFloatArray( const CORE::CDataNode& node, const char* name, Float32* values, UInt32 count )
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

/*-------------------------------------------------------------------------*/

CLookSettings::CLookSettings( void )
    : m_overrides( 0 )
    , m_exposureMode( EXPOSUREMODE_FIXED )
    , m_exposureEv100( 0.0f )
    , m_exposureMinEv100( -10.0f )
    , m_exposureMaxEv100( 20.0f )
    , m_exposureCompensation( 0.0f )
    , m_adaptationSpeedUp( 3.0f )
    , m_adaptationSpeedDown( 1.0f )
    , m_histogramLowPercent( 10.0f )
    , m_histogramHighPercent( 90.0f )
    , m_centreWeighted( false )
    , m_tonemapper( TONEMAPPER_NONE )
    , m_filmSlope( 0.88f )
    , m_filmToe( 0.55f )
    , m_filmShoulder( 0.26f )
    , m_filmBlackClip( 0.0f )
    , m_filmWhiteClip( 0.04f )
    , m_customCurveGamma( 1.0f )
    , m_blueCorrection( 0.6f )
    , m_expandGamut( 1.0f )
    , m_whiteBalanceModel( WHITEBALANCE_UNREAL )
    , m_whiteTemperature( 6500.0f )
    , m_whiteTint( 0.0f )
    , m_shadowsMax( 0.09f )
    , m_highlightsMin( 0.5f )
    , m_highlightsMax( 1.0f )
    , m_hueShift( 0.0f )
    , m_gradingLutTexture()
    , m_gradingLutIntensity( 1.0f )
    , m_bloomIntensity( 0.0f )
    , m_bloomThreshold( 0.0f )
    , m_bloomScatter( 0.7f )
    , m_bloomKernel( 0 )
    , m_vignetteIntensity( 0.0f )
    , m_vignetteSmoothness( 0.2f )
    , m_indirectDiffuseIntensity( 1.0f )
    , m_reflectionIntensity( 1.0f )
    , m_notConverted( "notConverted", GUCEF_DATATYPE_OBJECT )
{GUCEF_TRACE;

    for ( UInt32 i=0; i<4; ++i )
    {
        m_saturation[ i ] = m_contrast[ i ] = m_gamma[ i ] = m_gain[ i ] = 1.0f;
        m_offset[ i ] = 0.0f;
    }
    for ( UInt32 v=0; v<RANGEVALUE_COUNT; ++v )
    {
        const Float32 value = RANGEVALUE_OFFSET == v ? 0.0f : 1.0f;
        for ( UInt32 i=0; i<4; ++i )
            m_shadows[ v ][ i ] = m_midtones[ v ][ i ] = m_highlights[ v ][ i ] = value;
    }
    m_colourFilter[ 0 ] = m_colourFilter[ 1 ] = m_colourFilter[ 2 ] = 1.0f;
    m_bloomTint[ 0 ] = m_bloomTint[ 1 ] = m_bloomTint[ 2 ] = 1.0f;
    m_vignetteColour[ 0 ] = m_vignetteColour[ 1 ] = m_vignetteColour[ 2 ] = 0.0f;
    m_indirectDiffuseColour[ 0 ] = m_indirectDiffuseColour[ 1 ] = m_indirectDiffuseColour[ 2 ] = 1.0f;
}

/*-------------------------------------------------------------------------*/

bool
CLookSettings::IsEmpty( void ) const
{GUCEF_TRACE;

    return 0 == m_overrides;
}

/*-------------------------------------------------------------------------*/

namespace {

const char* const ExposureModeNames[] = { "fixed", "autoAverage", "autoHistogram" };
const char* const TonemapperNames[] = { "none", "unrealFilmic", "aces", "neutral", "custom" };
const char* const WhiteBalanceModelNames[] = { "unreal", "unity" };
const char* const RangeNames[] = { "shadows", "midtones", "highlights" };
const char* const RangeValueNames[] = { "saturation", "contrast", "gamma", "gain", "offset" };

bool
AreEqual( const Float32* a, const Float32* b, UInt32 count )
{GUCEF_TRACE;

    for ( UInt32 i=0; i<count; ++i )
        if ( a[ i ] != b[ i ] )
            return false;
    return true;
}

/** Stores the values as the children of an array node; false when the node cannot be made */

/**
 *  Reads 'count' values from the children of an array node or from a text with blanks, commas or semicolons between the
 *  values; the values that are not there keep what 'values' holds
 */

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

    const Float32 scalars[] = { m_exposureEv100, m_exposureMinEv100, m_exposureMaxEv100, m_exposureCompensation, m_adaptationSpeedUp,
                                m_adaptationSpeedDown, m_histogramLowPercent, m_histogramHighPercent, m_filmSlope, m_filmToe, m_filmShoulder,
                                m_filmBlackClip, m_filmWhiteClip, m_customCurveGamma, m_blueCorrection, m_expandGamut, m_whiteTemperature, m_whiteTint,
                                m_shadowsMax, m_highlightsMin, m_highlightsMax, m_hueShift,
                                m_gradingLutIntensity, m_bloomIntensity, m_bloomThreshold, m_bloomScatter, m_vignetteIntensity,
                                m_vignetteSmoothness, m_indirectDiffuseIntensity, m_reflectionIntensity };
    if ( !MATH::AreFinite( scalars, (UInt32) ( sizeof( scalars ) / sizeof( scalars[ 0 ] ) ) ) ||
         !MATH::AreFinite( m_saturation, 4 ) || !MATH::AreFinite( m_contrast, 4 ) || !MATH::AreFinite( m_gamma, 4 ) || !MATH::AreFinite( m_gain, 4 ) ||
         !MATH::AreFinite( m_offset, 4 ) || !MATH::AreFinite( m_colourFilter, 3 ) || !MATH::AreFinite( m_bloomTint, 3 ) || !MATH::AreFinite( m_vignetteColour, 3 ) ||
         !MATH::AreFinite( m_indirectDiffuseColour, 3 ) )
    {
        problem = "a look setting is not a finite number";
        return false;
    }
    for ( UInt32 v=0; v<RANGEVALUE_COUNT; ++v )
    {
        if ( !MATH::AreFinite( m_shadows[ v ], 4 ) || !MATH::AreFinite( m_midtones[ v ], 4 ) || !MATH::AreFinite( m_highlights[ v ], 4 ) )
        {
            problem = CORE::CString( "a grading value of a range (" ) + RangeValueNames[ v ] + ") is not a finite number";
            return false;
        }
    }
    if ( m_adaptationSpeedUp < 0.0f || m_adaptationSpeedDown < 0.0f )
    {
        problem = "the adaptation speeds cannot be negative";
        return false;
    }
    if ( m_histogramLowPercent < 0.0f || m_histogramHighPercent > 100.0f || m_histogramLowPercent > m_histogramHighPercent )
    {
        problem = "the histogram percentiles must be between 0 and 100 with the low one not above the high one";
        return false;
    }
    if ( WHITEBALANCE_UNREAL == m_whiteBalanceModel && m_whiteTemperature <= 0.0f )
    {
        problem = "the white balance temperature must be positive";
        return false;
    }
    if ( (UInt32) m_whiteBalanceModel > (UInt32) WHITEBALANCE_UNITY )
    {
        problem = "unknown white balance model";
        return false;
    }
    if ( (UInt32) m_exposureMode > (UInt32) EXPOSUREMODE_AUTO_HISTOGRAM )
    {
        problem = "unknown exposure mode";
        return false;
    }
    if ( (UInt32) m_tonemapper > (UInt32) TONEMAPPER_CUSTOM )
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

    if ( 0 != m_overrides )
        ok = ok && node.SetAttribute( "overrides", m_overrides );
    if ( m_exposureMode != defaults.m_exposureMode )
        ok = ok && node.SetAttribute( "exposureMode", CORE::CVariant( CORE::CString( ExposureModeNames[ m_exposureMode ] ) ) );
    if ( m_tonemapper != defaults.m_tonemapper )
        ok = ok && node.SetAttribute( "tonemapper", CORE::CVariant( CORE::CString( TonemapperNames[ m_tonemapper ] ) ) );
    if ( m_whiteBalanceModel != defaults.m_whiteBalanceModel )
        ok = ok && node.SetAttribute( "whiteBalanceModel", CORE::CVariant( CORE::CString( WhiteBalanceModelNames[ m_whiteBalanceModel ] ) ) );
    if ( m_centreWeighted != defaults.m_centreWeighted )
        ok = ok && node.SetAttribute( "centreWeighted", m_centreWeighted );

    #define GUCEF_LOOK_WRITE_SCALAR( member ) if ( member != defaults.member ) ok = ok && node.SetAttribute( #member, member );
    GUCEF_LOOK_WRITE_SCALAR( m_exposureEv100 )
    GUCEF_LOOK_WRITE_SCALAR( m_exposureMinEv100 )
    GUCEF_LOOK_WRITE_SCALAR( m_exposureMaxEv100 )
    GUCEF_LOOK_WRITE_SCALAR( m_exposureCompensation )
    GUCEF_LOOK_WRITE_SCALAR( m_adaptationSpeedUp )
    GUCEF_LOOK_WRITE_SCALAR( m_adaptationSpeedDown )
    GUCEF_LOOK_WRITE_SCALAR( m_histogramLowPercent )
    GUCEF_LOOK_WRITE_SCALAR( m_histogramHighPercent )
    GUCEF_LOOK_WRITE_SCALAR( m_filmSlope )
    GUCEF_LOOK_WRITE_SCALAR( m_filmToe )
    GUCEF_LOOK_WRITE_SCALAR( m_filmShoulder )
    GUCEF_LOOK_WRITE_SCALAR( m_filmBlackClip )
    GUCEF_LOOK_WRITE_SCALAR( m_filmWhiteClip )
    GUCEF_LOOK_WRITE_SCALAR( m_customCurveGamma )
    GUCEF_LOOK_WRITE_SCALAR( m_blueCorrection )
    GUCEF_LOOK_WRITE_SCALAR( m_expandGamut )
    GUCEF_LOOK_WRITE_SCALAR( m_whiteTemperature )
    GUCEF_LOOK_WRITE_SCALAR( m_whiteTint )
    GUCEF_LOOK_WRITE_SCALAR( m_shadowsMax )
    GUCEF_LOOK_WRITE_SCALAR( m_highlightsMin )
    GUCEF_LOOK_WRITE_SCALAR( m_highlightsMax )
    GUCEF_LOOK_WRITE_SCALAR( m_hueShift )
    GUCEF_LOOK_WRITE_SCALAR( m_gradingLutIntensity )
    GUCEF_LOOK_WRITE_SCALAR( m_bloomIntensity )
    GUCEF_LOOK_WRITE_SCALAR( m_bloomThreshold )
    GUCEF_LOOK_WRITE_SCALAR( m_bloomScatter )
    GUCEF_LOOK_WRITE_SCALAR( m_vignetteIntensity )
    GUCEF_LOOK_WRITE_SCALAR( m_vignetteSmoothness )
    GUCEF_LOOK_WRITE_SCALAR( m_indirectDiffuseIntensity )
    GUCEF_LOOK_WRITE_SCALAR( m_reflectionIntensity )
    #undef GUCEF_LOOK_WRITE_SCALAR

    if ( m_bloomKernel != defaults.m_bloomKernel )
        ok = ok && node.SetAttribute( "bloomKernel", m_bloomKernel );
    if ( !m_gradingLutTexture.IsNULLOrEmpty() )
        ok = ok && node.SetAttribute( "gradingLutTexture", CORE::CVariant( m_gradingLutTexture ) );

    #define GUCEF_LOOK_WRITE_ARRAY( member, count ) if ( !AreEqual( member, defaults.member, count ) ) ok = ok && CLookSettings::WriteFloatArray( node, #member, member, count );
    GUCEF_LOOK_WRITE_ARRAY( m_saturation, 4 )
    GUCEF_LOOK_WRITE_ARRAY( m_contrast, 4 )
    GUCEF_LOOK_WRITE_ARRAY( m_gamma, 4 )
    GUCEF_LOOK_WRITE_ARRAY( m_gain, 4 )
    GUCEF_LOOK_WRITE_ARRAY( m_offset, 4 )
    GUCEF_LOOK_WRITE_ARRAY( m_colourFilter, 3 )
    GUCEF_LOOK_WRITE_ARRAY( m_bloomTint, 3 )
    GUCEF_LOOK_WRITE_ARRAY( m_vignetteColour, 3 )
    GUCEF_LOOK_WRITE_ARRAY( m_indirectDiffuseColour, 3 )
    #undef GUCEF_LOOK_WRITE_ARRAY

    const Float32 ( *ranges[ 3 ] )[ 4 ] = { m_shadows, m_midtones, m_highlights };
    const Float32 ( *defaultRanges[ 3 ] )[ 4 ] = { defaults.m_shadows, defaults.m_midtones, defaults.m_highlights };
    for ( UInt32 r=0; r<3; ++r )
    {
        CORE::CDataNode* range = GUCEF_NULL;
        for ( UInt32 v=0; v<RANGEVALUE_COUNT; ++v )
        {
            if ( AreEqual( ranges[ r ][ v ], defaultRanges[ r ][ v ], 4 ) )
                continue;
            if ( GUCEF_NULL == range )
                range = node.AddChild( RangeNames[ r ], GUCEF_DATATYPE_OBJECT );
            ok = ok && GUCEF_NULL != range && CLookSettings::WriteFloatArray( *range, RangeValueNames[ v ], ranges[ r ][ v ], 4 );
        }
    }

    if ( m_notConverted.HasChildren() || GUCEF_NULL != m_notConverted.GetAttribute( (UInt32) 0 ) )
        ok = ok && GUCEF_NULL != node.AddChild( m_notConverted );
    return ok;
}

/*-------------------------------------------------------------------------*/

bool
CLookSettings::Deserialize( const CORE::CDataNode& node, CORE::CString& problem )
{GUCEF_TRACE;

    CLookSettings parsed;

    parsed.m_overrides = node.GetAttributeValueOrChildValueByName( "overrides" ).AsUInt32( 0 );
    parsed.m_exposureMode = (EExposureMode) ReadEnum( node, "exposureMode", ExposureModeNames, 3, (UInt32) parsed.m_exposureMode );
    parsed.m_tonemapper = (ETonemapper) ReadEnum( node, "tonemapper", TonemapperNames, 5, (UInt32) parsed.m_tonemapper );
    parsed.m_whiteBalanceModel = (EWhiteBalanceModel) ReadEnum( node, "whiteBalanceModel", WhiteBalanceModelNames, 2, (UInt32) parsed.m_whiteBalanceModel );
    parsed.m_centreWeighted = node.GetAttributeValueOrChildValueByName( "centreWeighted" ).AsBool( parsed.m_centreWeighted );

    #define GUCEF_LOOK_READ_SCALAR( member ) parsed.member = node.GetAttributeValueOrChildValueByName( #member ).AsFloat32( parsed.member );
    GUCEF_LOOK_READ_SCALAR( m_exposureEv100 )
    GUCEF_LOOK_READ_SCALAR( m_exposureMinEv100 )
    GUCEF_LOOK_READ_SCALAR( m_exposureMaxEv100 )
    GUCEF_LOOK_READ_SCALAR( m_exposureCompensation )
    GUCEF_LOOK_READ_SCALAR( m_adaptationSpeedUp )
    GUCEF_LOOK_READ_SCALAR( m_adaptationSpeedDown )
    GUCEF_LOOK_READ_SCALAR( m_histogramLowPercent )
    GUCEF_LOOK_READ_SCALAR( m_histogramHighPercent )
    GUCEF_LOOK_READ_SCALAR( m_filmSlope )
    GUCEF_LOOK_READ_SCALAR( m_filmToe )
    GUCEF_LOOK_READ_SCALAR( m_filmShoulder )
    GUCEF_LOOK_READ_SCALAR( m_filmBlackClip )
    GUCEF_LOOK_READ_SCALAR( m_filmWhiteClip )
    GUCEF_LOOK_READ_SCALAR( m_customCurveGamma )
    GUCEF_LOOK_READ_SCALAR( m_blueCorrection )
    GUCEF_LOOK_READ_SCALAR( m_expandGamut )
    GUCEF_LOOK_READ_SCALAR( m_whiteTemperature )
    GUCEF_LOOK_READ_SCALAR( m_whiteTint )
    GUCEF_LOOK_READ_SCALAR( m_shadowsMax )
    GUCEF_LOOK_READ_SCALAR( m_highlightsMin )
    GUCEF_LOOK_READ_SCALAR( m_highlightsMax )
    GUCEF_LOOK_READ_SCALAR( m_hueShift )
    GUCEF_LOOK_READ_SCALAR( m_gradingLutIntensity )
    GUCEF_LOOK_READ_SCALAR( m_bloomIntensity )
    GUCEF_LOOK_READ_SCALAR( m_bloomThreshold )
    GUCEF_LOOK_READ_SCALAR( m_bloomScatter )
    GUCEF_LOOK_READ_SCALAR( m_vignetteIntensity )
    GUCEF_LOOK_READ_SCALAR( m_vignetteSmoothness )
    GUCEF_LOOK_READ_SCALAR( m_indirectDiffuseIntensity )
    GUCEF_LOOK_READ_SCALAR( m_reflectionIntensity )
    #undef GUCEF_LOOK_READ_SCALAR

    parsed.m_bloomKernel = node.GetAttributeValueOrChildValueByName( "bloomKernel" ).AsInt32( parsed.m_bloomKernel );
    parsed.m_gradingLutTexture = ReadString( node, "gradingLutTexture" );

    CLookSettings::ReadFloatArray( node, "saturation", parsed.m_saturation, 4 );
    CLookSettings::ReadFloatArray( node, "contrast", parsed.m_contrast, 4 );
    CLookSettings::ReadFloatArray( node, "gamma", parsed.m_gamma, 4 );
    CLookSettings::ReadFloatArray( node, "gain", parsed.m_gain, 4 );
    CLookSettings::ReadFloatArray( node, "offset", parsed.m_offset, 4 );
    CLookSettings::ReadFloatArray( node, "colourFilter", parsed.m_colourFilter, 3 );
    CLookSettings::ReadFloatArray( node, "bloomTint", parsed.m_bloomTint, 3 );
    CLookSettings::ReadFloatArray( node, "vignetteColour", parsed.m_vignetteColour, 3 );
    CLookSettings::ReadFloatArray( node, "indirectDiffuseColour", parsed.m_indirectDiffuseColour, 3 );

    Float32 ( *ranges[ 3 ] )[ 4 ] = { parsed.m_shadows, parsed.m_midtones, parsed.m_highlights };
    for ( UInt32 r=0; r<3; ++r )
    {
        const CORE::CDataNode* range = node.FindChild( RangeNames[ r ] );
        if ( GUCEF_NULL == range )
            continue;
        for ( UInt32 v=0; v<RANGEVALUE_COUNT; ++v )
            CLookSettings::ReadFloatArray( *range, RangeValueNames[ v ], ranges[ r ][ v ], 4 );
    }

    const CORE::CDataNode* source = node.FindChild( "notConverted" );
    if ( GUCEF_NULL != source )
        parsed.m_notConverted.Copy( *source );

    if ( !parsed.Validate( problem ) )
        return false;
    *this = parsed;
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CLookSettings::Blend( const CLookSettings& other, Float32 weight, CORE::CString& problem )
{GUCEF_TRACE;

    if ( !MATH::IsFinite( weight ) )
    {
        problem = "the blend weight is not a finite number";
        return false;
    }
    if ( weight > 1.0f )
        weight = 1.0f;
    if ( !( weight > 0.0f ) || 0 == other.m_overrides )
        return true;

    const bool discrete = weight >= 0.5f;

    if ( 0 != ( other.m_overrides & OVERRIDE_EXPOSURE ) )
    {
        m_exposureEv100 = Lerp( m_exposureEv100, other.m_exposureEv100, weight );
        m_exposureMinEv100 = Lerp( m_exposureMinEv100, other.m_exposureMinEv100, weight );
        m_exposureMaxEv100 = Lerp( m_exposureMaxEv100, other.m_exposureMaxEv100, weight );
        m_exposureCompensation = Lerp( m_exposureCompensation, other.m_exposureCompensation, weight );
        m_adaptationSpeedUp = Lerp( m_adaptationSpeedUp, other.m_adaptationSpeedUp, weight );
        m_adaptationSpeedDown = Lerp( m_adaptationSpeedDown, other.m_adaptationSpeedDown, weight );
        m_histogramLowPercent = Lerp( m_histogramLowPercent, other.m_histogramLowPercent, weight );
        m_histogramHighPercent = Lerp( m_histogramHighPercent, other.m_histogramHighPercent, weight );
        if ( discrete )
        {
            m_exposureMode = other.m_exposureMode;
            m_centreWeighted = other.m_centreWeighted;
        }
    }

    if ( 0 != ( other.m_overrides & OVERRIDE_GRADING ) )
    {
        if ( m_whiteBalanceModel == other.m_whiteBalanceModel )
        {
            m_whiteTemperature = Lerp( m_whiteTemperature, other.m_whiteTemperature, weight );
            m_whiteTint = Lerp( m_whiteTint, other.m_whiteTint, weight );
        }
        else if ( discrete )
        {
            // the values of the two models do not mix: the model of the volume takes over from half way
            m_whiteBalanceModel = other.m_whiteBalanceModel;
            m_whiteTemperature = other.m_whiteTemperature;
            m_whiteTint = other.m_whiteTint;
        }
        LerpFloats( m_saturation, other.m_saturation, 4, weight );
        LerpFloats( m_contrast, other.m_contrast, 4, weight );
        LerpFloats( m_gamma, other.m_gamma, 4, weight );
        LerpFloats( m_gain, other.m_gain, 4, weight );
        LerpFloats( m_offset, other.m_offset, 4, weight );
        for ( UInt32 v=0; v<RANGEVALUE_COUNT; ++v )
        {
            LerpFloats( m_shadows[ v ], other.m_shadows[ v ], 4, weight );
            LerpFloats( m_midtones[ v ], other.m_midtones[ v ], 4, weight );
            LerpFloats( m_highlights[ v ], other.m_highlights[ v ], 4, weight );
        }
        m_shadowsMax = Lerp( m_shadowsMax, other.m_shadowsMax, weight );
        m_highlightsMin = Lerp( m_highlightsMin, other.m_highlightsMin, weight );
        m_highlightsMax = Lerp( m_highlightsMax, other.m_highlightsMax, weight );
        LerpFloats( m_colourFilter, other.m_colourFilter, 3, weight );
        m_hueShift = Lerp( m_hueShift, other.m_hueShift, weight );
        m_gradingLutIntensity = Lerp( m_gradingLutIntensity, other.m_gradingLutIntensity, weight );
        if ( discrete )
            m_gradingLutTexture = other.m_gradingLutTexture;
    }

    if ( 0 != ( other.m_overrides & OVERRIDE_TONEMAP ) )
    {
        m_filmSlope = Lerp( m_filmSlope, other.m_filmSlope, weight );
        m_filmToe = Lerp( m_filmToe, other.m_filmToe, weight );
        m_filmShoulder = Lerp( m_filmShoulder, other.m_filmShoulder, weight );
        m_filmBlackClip = Lerp( m_filmBlackClip, other.m_filmBlackClip, weight );
        m_filmWhiteClip = Lerp( m_filmWhiteClip, other.m_filmWhiteClip, weight );
        m_customCurveGamma = Lerp( m_customCurveGamma, other.m_customCurveGamma, weight );
        m_blueCorrection = Lerp( m_blueCorrection, other.m_blueCorrection, weight );
        m_expandGamut = Lerp( m_expandGamut, other.m_expandGamut, weight );
        if ( discrete )
            m_tonemapper = other.m_tonemapper;
    }

    if ( 0 != ( other.m_overrides & OVERRIDE_BLOOM ) )
    {
        m_bloomIntensity = Lerp( m_bloomIntensity, other.m_bloomIntensity, weight );
        m_bloomThreshold = Lerp( m_bloomThreshold, other.m_bloomThreshold, weight );
        m_bloomScatter = Lerp( m_bloomScatter, other.m_bloomScatter, weight );
        LerpFloats( m_bloomTint, other.m_bloomTint, 3, weight );
        if ( discrete )
            m_bloomKernel = other.m_bloomKernel;
    }

    if ( 0 != ( other.m_overrides & OVERRIDE_VIGNETTE ) )
    {
        m_vignetteIntensity = Lerp( m_vignetteIntensity, other.m_vignetteIntensity, weight );
        m_vignetteSmoothness = Lerp( m_vignetteSmoothness, other.m_vignetteSmoothness, weight );
        LerpFloats( m_vignetteColour, other.m_vignetteColour, 3, weight );
    }

    if ( 0 != ( other.m_overrides & OVERRIDE_INDIRECT ) )
    {
        LerpFloats( m_indirectDiffuseColour, other.m_indirectDiffuseColour, 3, weight );
        m_indirectDiffuseIntensity = Lerp( m_indirectDiffuseIntensity, other.m_indirectDiffuseIntensity, weight );
        m_reflectionIntensity = Lerp( m_reflectionIntensity, other.m_reflectionIntensity, weight );
    }

    m_overrides |= other.m_overrides;
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CLookSettings::HasSameGrading( const CLookSettings& other ) const
{GUCEF_TRACE;

    const Float32 scalars[] = { m_filmSlope, m_filmToe, m_filmShoulder, m_filmBlackClip, m_filmWhiteClip, m_customCurveGamma, m_blueCorrection,
                                m_expandGamut, m_whiteTemperature, m_whiteTint, m_shadowsMax, m_highlightsMin, m_highlightsMax, m_hueShift,
                                m_gradingLutIntensity };
    const Float32 otherScalars[] = { other.m_filmSlope, other.m_filmToe, other.m_filmShoulder, other.m_filmBlackClip, other.m_filmWhiteClip,
                                     other.m_customCurveGamma, other.m_blueCorrection, other.m_expandGamut, other.m_whiteTemperature,
                                     other.m_whiteTint, other.m_shadowsMax, other.m_highlightsMin, other.m_highlightsMax, other.m_hueShift,
                                     other.m_gradingLutIntensity };
    for ( UInt32 i=0; i<sizeof( scalars ) / sizeof( scalars[ 0 ] ); ++i )
    {
        if ( scalars[ i ] != otherScalars[ i ] )
            return false;
    }
    if ( m_tonemapper != other.m_tonemapper || m_whiteBalanceModel != other.m_whiteBalanceModel || m_gradingLutTexture != other.m_gradingLutTexture )
        return false;
    for ( UInt32 i=0; i<4; ++i )
    {
        if ( m_saturation[ i ] != other.m_saturation[ i ] || m_contrast[ i ] != other.m_contrast[ i ] || m_gamma[ i ] != other.m_gamma[ i ] ||
             m_gain[ i ] != other.m_gain[ i ] || m_offset[ i ] != other.m_offset[ i ] )
            return false;
        for ( UInt32 r=0; r<RANGEVALUE_COUNT; ++r )
        {
            if ( m_shadows[ r ][ i ] != other.m_shadows[ r ][ i ] || m_midtones[ r ][ i ] != other.m_midtones[ r ][ i ] ||
                 m_highlights[ r ][ i ] != other.m_highlights[ r ][ i ] )
                return false;
        }
    }
    for ( UInt32 i=0; i<3; ++i )
    {
        if ( m_colourFilter[ i ] != other.m_colourFilter[ i ] )
            return false;
    }
    return true;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace MATERIAL */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
