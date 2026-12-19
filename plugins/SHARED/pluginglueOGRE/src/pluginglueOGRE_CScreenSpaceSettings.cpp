/*
 *  pluginglueOGRE: the parameters of the screen space effects of a scene look: ambient occlusion, reflections, depth of field and motion blur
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

#ifndef GUCEF_PLUGINGLUE_OGRE_CSCREENSPACESETTINGS_H
#include "pluginglueOGRE_CScreenSpaceSettings.h"
#define GUCEF_PLUGINGLUE_OGRE_CSCREENSPACESETTINGS_H
#endif /* GUCEF_PLUGINGLUE_OGRE_CSCREENSPACESETTINGS_H ? */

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

CScreenSpaceSettings::CScreenSpaceSettings( void )
    : aoIntensity( 0.0f )
    , aoRadius( 0.0f )
    , aoFalloffRange( 0.615f )
    , aoSliceCount( 3 )
    , aoStepCount( 3 )
    , aoFinalPower( 1.0f )
    , ssrIntensity( 0.0f )
    , ssrReflectance( 0.04f )
    , ssrMaxDistance( 0.0f )
    , ssrThickness( 0.0f )
    , ssrStepCount( 0 )
    , dofFocalLength( 0.0f )
    , dofFStop( 0.0f )
    , dofFocusDistance( 0.0f )
    , dofSensorWidth( 0.0f )
    , dofMaxBlurRadius( 0.0f )
    , dofTapCount( 0 )
    , motionBlurShutter( 0.0f )
    , motionBlurSampleCount( 0 )
    , motionBlurMaxPixels( 0.0f )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

bool CScreenSpaceSettings::IsAmbientOcclusionOn( void ) const { return aoIntensity > 0.0f; }
bool CScreenSpaceSettings::IsReflectionOn( void ) const { return ssrIntensity > 0.0f; }
bool CScreenSpaceSettings::IsDepthOfFieldOn( void ) const { return dofFocalLength > 0.0f; }
bool CScreenSpaceSettings::IsMotionBlurOn( void ) const { return motionBlurShutter > 0.0f; }

/*-------------------------------------------------------------------------*/

bool
CScreenSpaceSettings::HasSameValues( const CScreenSpaceSettings& other ) const
{GUCEF_TRACE;

    return aoIntensity == other.aoIntensity && aoRadius == other.aoRadius && aoFalloffRange == other.aoFalloffRange &&
           aoSliceCount == other.aoSliceCount && aoStepCount == other.aoStepCount && aoFinalPower == other.aoFinalPower &&
           ssrIntensity == other.ssrIntensity && ssrReflectance == other.ssrReflectance && ssrMaxDistance == other.ssrMaxDistance &&
           ssrThickness == other.ssrThickness && ssrStepCount == other.ssrStepCount && dofFocalLength == other.dofFocalLength &&
           dofFStop == other.dofFStop && dofFocusDistance == other.dofFocusDistance && dofSensorWidth == other.dofSensorWidth &&
           dofMaxBlurRadius == other.dofMaxBlurRadius && dofTapCount == other.dofTapCount && motionBlurShutter == other.motionBlurShutter &&
           motionBlurSampleCount == other.motionBlurSampleCount && motionBlurMaxPixels == other.motionBlurMaxPixels;
}

/*-------------------------------------------------------------------------*/

bool
CScreenSpaceSettings::IsEmpty( void ) const
{GUCEF_TRACE;

    return HasSameValues( CScreenSpaceSettings() );
}

/*-------------------------------------------------------------------------*/

namespace {

bool
IsFinite( Float32 value )
{
    return value == value && value - value == 0.0f;
}

}

/*-------------------------------------------------------------------------*/

bool
CScreenSpaceSettings::Validate( CORE::CString& problem ) const
{GUCEF_TRACE;

    const Float32 scalars[] = { aoIntensity, aoRadius, aoFalloffRange, aoFinalPower, ssrIntensity, ssrReflectance, ssrMaxDistance, ssrThickness,
                                dofFocalLength, dofFStop, dofFocusDistance, dofSensorWidth, dofMaxBlurRadius, motionBlurShutter, motionBlurMaxPixels };
    for ( UInt32 i=0; i<(UInt32) ( sizeof( scalars ) / sizeof( scalars[ 0 ] ) ); ++i )
    {
        if ( !IsFinite( scalars[ i ] ) || scalars[ i ] < 0.0f )
        {
            problem = "a screen space effect value is negative or not a finite number";
            return false;
        }
    }
    if ( aoIntensity > 1.0f || ssrIntensity > 1.0f || ssrReflectance > 1.0f || aoFalloffRange > 1.0f || motionBlurShutter > 1.0f )
    {
        problem = "a screen space effect intensity, share or reflectance is above 1";
        return false;
    }
    if ( IsAmbientOcclusionOn() )
    {
        if ( !( aoRadius > 0.0f ) || 0 == aoSliceCount || 0 == aoStepCount || !( aoFinalPower > 0.0f ) || aoSliceCount > 16 || aoStepCount > 16 )
        {
            problem = "ambient occlusion needs a radius above 0, 1 to 16 slices and 1 to 16 steps and a power above 0";
            return false;
        }
    }
    if ( IsReflectionOn() )
    {
        if ( !( ssrMaxDistance > 0.0f ) || !( ssrThickness > 0.0f ) || 0 == ssrStepCount || ssrStepCount > 512 )
        {
            problem = "screen space reflections need a maximum distance and a thickness above 0 and 1 to 512 steps";
            return false;
        }
    }
    if ( IsDepthOfFieldOn() )
    {
        if ( !( dofFStop > 0.0f ) || !( dofFocusDistance * 1000.0f > dofFocalLength ) || !( dofMaxBlurRadius > 0.0f ) || 0 == dofTapCount || dofTapCount > 128 )
        {
            problem = "depth of field needs an f number above 0, a focus distance beyond the focal length, a largest blur radius above 0 and 1 to 128 taps";
            return false;
        }
    }
    if ( IsMotionBlurOn() && ( 0 == motionBlurSampleCount || motionBlurSampleCount > 128 ) )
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
    GUCEF_SSS_WRITE( aoIntensity ) GUCEF_SSS_WRITE( aoRadius ) GUCEF_SSS_WRITE( aoFalloffRange ) GUCEF_SSS_WRITE( aoSliceCount )
    GUCEF_SSS_WRITE( aoStepCount ) GUCEF_SSS_WRITE( aoFinalPower ) GUCEF_SSS_WRITE( ssrIntensity ) GUCEF_SSS_WRITE( ssrReflectance )
    GUCEF_SSS_WRITE( ssrMaxDistance ) GUCEF_SSS_WRITE( ssrThickness ) GUCEF_SSS_WRITE( ssrStepCount ) GUCEF_SSS_WRITE( dofFocalLength )
    GUCEF_SSS_WRITE( dofFStop ) GUCEF_SSS_WRITE( dofFocusDistance ) GUCEF_SSS_WRITE( dofSensorWidth ) GUCEF_SSS_WRITE( dofMaxBlurRadius )
    GUCEF_SSS_WRITE( dofTapCount ) GUCEF_SSS_WRITE( motionBlurShutter ) GUCEF_SSS_WRITE( motionBlurSampleCount ) GUCEF_SSS_WRITE( motionBlurMaxPixels )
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
    GUCEF_SSS_READ_F( aoIntensity ) GUCEF_SSS_READ_F( aoRadius ) GUCEF_SSS_READ_F( aoFalloffRange ) GUCEF_SSS_READ_U( aoSliceCount )
    GUCEF_SSS_READ_U( aoStepCount ) GUCEF_SSS_READ_F( aoFinalPower ) GUCEF_SSS_READ_F( ssrIntensity ) GUCEF_SSS_READ_F( ssrReflectance )
    GUCEF_SSS_READ_F( ssrMaxDistance ) GUCEF_SSS_READ_F( ssrThickness ) GUCEF_SSS_READ_U( ssrStepCount ) GUCEF_SSS_READ_F( dofFocalLength )
    GUCEF_SSS_READ_F( dofFStop ) GUCEF_SSS_READ_F( dofFocusDistance ) GUCEF_SSS_READ_F( dofSensorWidth ) GUCEF_SSS_READ_F( dofMaxBlurRadius )
    GUCEF_SSS_READ_U( dofTapCount ) GUCEF_SSS_READ_F( motionBlurShutter ) GUCEF_SSS_READ_U( motionBlurSampleCount ) GUCEF_SSS_READ_F( motionBlurMaxPixels )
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

}; /* namespace OGRE */
}; /* namespace PLUGINGLUE */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
