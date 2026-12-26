/*
 *  gucefMATERIAL: the parameters of the screen space effects of a scene look: ambient occlusion, reflections, depth of field and motion blur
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

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_MATERIAL_CSCREENSPACESETTINGS_H
#include "gucefMATERIAL_CScreenSpaceSettings.h"
#define GUCEF_MATERIAL_CSCREENSPACESETTINGS_H
#endif /* GUCEF_MATERIAL_CSCREENSPACESETTINGS_H ? */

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

CScreenSpaceSettings::CScreenSpaceSettings( void )
    : m_aoIntensity( 0.0f )
    , m_aoRadius( 0.0f )
    , m_aoFalloffRange( 0.615f )
    , m_aoSliceCount( 3 )
    , m_aoStepCount( 3 )
    , m_aoFinalPower( 1.0f )
    , m_ssrIntensity( 0.0f )
    , m_ssrReflectance( 0.04f )
    , m_ssrMaxDistance( 0.0f )
    , m_ssrThickness( 0.0f )
    , m_ssrStepCount( 0 )
    , m_dofFocalLength( 0.0f )
    , m_dofFStop( 0.0f )
    , m_dofFocusDistance( 0.0f )
    , m_dofSensorWidth( 0.0f )
    , m_dofMaxBlurRadius( 0.0f )
    , m_dofTapCount( 0 )
    , m_motionBlurShutter( 0.0f )
    , m_motionBlurSampleCount( 0 )
    , m_motionBlurMaxPixels( 0.0f )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

bool CScreenSpaceSettings::IsAmbientOcclusionOn( void ) const { return m_aoIntensity > 0.0f; }
bool CScreenSpaceSettings::IsReflectionOn( void ) const { return m_ssrIntensity > 0.0f; }
bool CScreenSpaceSettings::IsDepthOfFieldOn( void ) const { return m_dofFocalLength > 0.0f; }
bool CScreenSpaceSettings::IsMotionBlurOn( void ) const { return m_motionBlurShutter > 0.0f; }

/*-------------------------------------------------------------------------*/

bool
CScreenSpaceSettings::HasSameValues( const CScreenSpaceSettings& other ) const
{GUCEF_TRACE;

    return m_aoIntensity == other.m_aoIntensity && m_aoRadius == other.m_aoRadius && m_aoFalloffRange == other.m_aoFalloffRange &&
           m_aoSliceCount == other.m_aoSliceCount && m_aoStepCount == other.m_aoStepCount && m_aoFinalPower == other.m_aoFinalPower &&
           m_ssrIntensity == other.m_ssrIntensity && m_ssrReflectance == other.m_ssrReflectance && m_ssrMaxDistance == other.m_ssrMaxDistance &&
           m_ssrThickness == other.m_ssrThickness && m_ssrStepCount == other.m_ssrStepCount && m_dofFocalLength == other.m_dofFocalLength &&
           m_dofFStop == other.m_dofFStop && m_dofFocusDistance == other.m_dofFocusDistance && m_dofSensorWidth == other.m_dofSensorWidth &&
           m_dofMaxBlurRadius == other.m_dofMaxBlurRadius && m_dofTapCount == other.m_dofTapCount && m_motionBlurShutter == other.m_motionBlurShutter &&
           m_motionBlurSampleCount == other.m_motionBlurSampleCount && m_motionBlurMaxPixels == other.m_motionBlurMaxPixels;
}

/*-------------------------------------------------------------------------*/

bool
CScreenSpaceSettings::IsEmpty( void ) const
{GUCEF_TRACE;

    return HasSameValues( CScreenSpaceSettings() );
}

/*-------------------------------------------------------------------------*/

/*-------------------------------------------------------------------------*/

bool
CScreenSpaceSettings::Validate( CORE::CString& problem ) const
{GUCEF_TRACE;

    const Float32 scalars[] = { m_aoIntensity, m_aoRadius, m_aoFalloffRange, m_aoFinalPower, m_ssrIntensity, m_ssrReflectance, m_ssrMaxDistance, m_ssrThickness,
                                m_dofFocalLength, m_dofFStop, m_dofFocusDistance, m_dofSensorWidth, m_dofMaxBlurRadius, m_motionBlurShutter, m_motionBlurMaxPixels };
    for ( UInt32 i=0; i<(UInt32) ( sizeof( scalars ) / sizeof( scalars[ 0 ] ) ); ++i )
    {
        if ( !MATH::IsFinite( scalars[ i ] ) || scalars[ i ] < 0.0f )
        {
            problem = "a screen space effect value is negative or not a finite number";
            return false;
        }
    }
    if ( m_aoIntensity > 1.0f || m_ssrIntensity > 1.0f || m_ssrReflectance > 1.0f || m_aoFalloffRange > 1.0f || m_motionBlurShutter > 1.0f )
    {
        problem = "a screen space effect intensity, share or reflectance is above 1";
        return false;
    }
    if ( IsAmbientOcclusionOn() )
    {
        if ( !( m_aoRadius > 0.0f ) || 0 == m_aoSliceCount || 0 == m_aoStepCount || !( m_aoFinalPower > 0.0f ) || m_aoSliceCount > 16 || m_aoStepCount > 16 )
        {
            problem = "ambient occlusion needs a radius above 0, 1 to 16 slices and 1 to 16 steps and a power above 0";
            return false;
        }
    }
    if ( IsReflectionOn() )
    {
        if ( !( m_ssrMaxDistance > 0.0f ) || !( m_ssrThickness > 0.0f ) || 0 == m_ssrStepCount || m_ssrStepCount > 512 )
        {
            problem = "screen space reflections need a maximum distance and a thickness above 0 and 1 to 512 steps";
            return false;
        }
    }
    if ( IsDepthOfFieldOn() )
    {
        if ( !( m_dofFStop > 0.0f ) || !( m_dofFocusDistance * 1000.0f > m_dofFocalLength ) || !( m_dofMaxBlurRadius > 0.0f ) || 0 == m_dofTapCount || m_dofTapCount > 128 )
        {
            problem = "depth of field needs an f number above 0, a focus distance beyond the focal length, a largest blur radius above 0 and 1 to 128 taps";
            return false;
        }
    }
    if ( IsMotionBlurOn() && ( 0 == m_motionBlurSampleCount || m_motionBlurSampleCount > 128 ) )
    {
        problem = "motion blur needs 1 to 128 samples";
        return false;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CScreenSpaceSettings::Serialize( CORE::CDataNode& node ) const
{GUCEF_TRACE;

    CORE::CString problem;
    if ( !Validate( problem ) )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "CScreenSpaceSettings::Serialize: " << problem );
        return false;
    }
    const CScreenSpaceSettings defaults;
    bool ok = true;
    #define GUCEF_SSS_WRITE( member ) if ( member != defaults.member ) ok = ok && node.SetAttribute( #member, member );
    GUCEF_SSS_WRITE( m_aoIntensity ) GUCEF_SSS_WRITE( m_aoRadius ) GUCEF_SSS_WRITE( m_aoFalloffRange ) GUCEF_SSS_WRITE( m_aoSliceCount )
    GUCEF_SSS_WRITE( m_aoStepCount ) GUCEF_SSS_WRITE( m_aoFinalPower ) GUCEF_SSS_WRITE( m_ssrIntensity ) GUCEF_SSS_WRITE( m_ssrReflectance )
    GUCEF_SSS_WRITE( m_ssrMaxDistance ) GUCEF_SSS_WRITE( m_ssrThickness ) GUCEF_SSS_WRITE( m_ssrStepCount ) GUCEF_SSS_WRITE( m_dofFocalLength )
    GUCEF_SSS_WRITE( m_dofFStop ) GUCEF_SSS_WRITE( m_dofFocusDistance ) GUCEF_SSS_WRITE( m_dofSensorWidth ) GUCEF_SSS_WRITE( m_dofMaxBlurRadius )
    GUCEF_SSS_WRITE( m_dofTapCount ) GUCEF_SSS_WRITE( m_motionBlurShutter ) GUCEF_SSS_WRITE( m_motionBlurSampleCount ) GUCEF_SSS_WRITE( m_motionBlurMaxPixels )
    #undef GUCEF_SSS_WRITE
    return ok;
}

/*-------------------------------------------------------------------------*/

bool
CScreenSpaceSettings::Deserialize( const CORE::CDataNode& node, CORE::CString& problem )
{GUCEF_TRACE;

    CScreenSpaceSettings parsed;
    #define GUCEF_SSS_READ_F( member ) parsed.member = node.GetAttributeValueOrChildValueByName( #member ).AsFloat32( parsed.member );
    #define GUCEF_SSS_READ_U( member ) parsed.member = node.GetAttributeValueOrChildValueByName( #member ).AsUInt32( parsed.member );
    GUCEF_SSS_READ_F( m_aoIntensity ) GUCEF_SSS_READ_F( m_aoRadius ) GUCEF_SSS_READ_F( m_aoFalloffRange ) GUCEF_SSS_READ_U( m_aoSliceCount )
    GUCEF_SSS_READ_U( m_aoStepCount ) GUCEF_SSS_READ_F( m_aoFinalPower ) GUCEF_SSS_READ_F( m_ssrIntensity ) GUCEF_SSS_READ_F( m_ssrReflectance )
    GUCEF_SSS_READ_F( m_ssrMaxDistance ) GUCEF_SSS_READ_F( m_ssrThickness ) GUCEF_SSS_READ_U( m_ssrStepCount ) GUCEF_SSS_READ_F( m_dofFocalLength )
    GUCEF_SSS_READ_F( m_dofFStop ) GUCEF_SSS_READ_F( m_dofFocusDistance ) GUCEF_SSS_READ_F( m_dofSensorWidth ) GUCEF_SSS_READ_F( m_dofMaxBlurRadius )
    GUCEF_SSS_READ_U( m_dofTapCount ) GUCEF_SSS_READ_F( m_motionBlurShutter ) GUCEF_SSS_READ_U( m_motionBlurSampleCount ) GUCEF_SSS_READ_F( m_motionBlurMaxPixels )
    #undef GUCEF_SSS_READ_F
    #undef GUCEF_SSS_READ_U
    if ( !parsed.Validate( problem ) )
        return false;
    *this = parsed;
    return true;
}

/*-------------------------------------------------------------------------*/

Float64
CScreenSpaceSettings::CircleOfConfusionDiameter( Float64 focalLength, Float64 fStop, Float64 focusDistance, Float64 surfaceDistance )
{GUCEF_TRACE;

    if ( !( fStop > 0.0 ) || !( focusDistance > focalLength ) || !( surfaceDistance > focalLength ) )
        return 0.0;
    const Float64 aperture = focalLength / fStop;
    return aperture * focalLength * fabs( surfaceDistance - focusDistance ) / ( surfaceDistance * ( focusDistance - focalLength ) );
}

/*-------------------------------------------------------------------------*/

Float64
CScreenSpaceSettings::SensorWidthForFov( Float64 focalLength, Float64 horizontalFov )
{GUCEF_TRACE;

    return 2.0 * focalLength * tan( 0.5 * horizontalFov );
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace MATERIAL */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
