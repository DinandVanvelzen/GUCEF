/*
 *  pluginglueOGRE: the atmosphere on the CPU: transmittance, the colour of the sun and the position of the sun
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

#ifndef GUCEF_PLUGINGLUE_OGRE_CATMOSPHEREMODEL_H
#include "pluginglueOGRE_CAtmosphereModel.h"
#define GUCEF_PLUGINGLUE_OGRE_CATMOSPHEREMODEL_H
#endif /* GUCEF_PLUGINGLUE_OGRE_CATMOSPHEREMODEL_H ? */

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
namespace PLUGINGLUE {
namespace OGRE {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

const Float64 Pi = MATH::CTMathConstants< Float64 >::Pi();
const UInt32 IntegrationSteps = 2048;

inline bool
IsFiniteValue( Float64 v )
{
    return v == v && v - v == 0.0;
}

/** Checks the parameters of the atmosphere that the integration divides by or takes the root of */
bool
ValidateSky( const CAtmosphereModel::TSky& sky, CORE::CString& problem )
{GUCEF_TRACE;

    if ( !( sky.planetRadius > 0.0f ) || !( sky.atmosphereHeight > 0.0f ) || !IsFiniteValue( sky.planetRadius ) || !IsFiniteValue( sky.atmosphereHeight ) )
    {
        problem = "the planet radius and the atmosphere height must be positive finite numbers";
        return false;
    }
    if ( !( sky.rayleighScaleHeight > 0.0f ) || !( sky.mieScaleHeight > 0.0f ) )
    {
        problem = "the scale heights of the Rayleigh and Mie layers must be positive";
        return false;
    }
    if ( !( sky.ozoneWidth > 0.0f ) )
    {
        problem = "the width of the ozone layer must be positive";
        return false;
    }
    for ( UInt32 i=0; i<3; ++i )
    {
        if ( !IsFiniteValue( sky.rayleighScattering[ i ] ) || !IsFiniteValue( sky.mieScattering[ i ] ) ||
             !IsFiniteValue( sky.mieAbsorption[ i ] ) || !IsFiniteValue( sky.ozoneAbsorption[ i ] ) )
        {
            problem = "a scattering or absorption coefficient is not a finite number";
            return false;
        }
    }
    return true;
}

}

/*-------------------------------------------------------------------------*/

bool
CAtmosphereModel::Transmittance( const TSky& sky, Float32 altitude, Float32 elevation, Float32 rgb[ 3 ], CORE::CString& problem )
{GUCEF_TRACE;

    if ( !ValidateSky( sky, problem ) )
        return false;
    if ( !IsFiniteValue( altitude ) || !IsFiniteValue( elevation ) )
    {
        problem = "the altitude and the elevation must be finite numbers";
        return false;
    }

    // the ray in the plane of the planet centre: position ( 0, R + altitude ), direction ( cos e, sin e )
    const Float64 planetRadius = sky.planetRadius;
    const Float64 topRadius = planetRadius + sky.atmosphereHeight;
    const Float64 startRadius = planetRadius + ( altitude > 0.0f ? (Float64) altitude : 0.0 );
    const Float64 dirX = ::cos( (Float64) elevation );
    const Float64 dirY = ::sin( (Float64) elevation );
    const Float64 px = 0.0;
    const Float64 py = startRadius;
    const Float64 b = px * dirX + py * dirY;

    rgb[ 0 ] = rgb[ 1 ] = rgb[ 2 ] = 1.0f;

    // a ray that goes towards the planet and hits it
    const Float64 groundDisc = b * b - ( startRadius * startRadius - planetRadius * planetRadius );
    if ( groundDisc >= 0.0 && b < 0.0 && ( -b - ::sqrt( groundDisc ) ) >= -1.0e-3 )
    {
        rgb[ 0 ] = rgb[ 1 ] = rgb[ 2 ] = 0.0f;
        return true;
    }

    // the part of the ray inside the atmosphere
    const Float64 topDisc = b * b - ( startRadius * startRadius - topRadius * topRadius );
    if ( topDisc < 0.0 )
        return true;
    const Float64 root = ::sqrt( topDisc );
    Float64 tEnter = 0.0;
    if ( startRadius > topRadius )
    {
        // the start is above the atmosphere: the ray enters it, or never does
        if ( b >= 0.0 )
            return true;
        tEnter = -b - root;
    }
    const Float64 tExit = -b + root;
    if ( tExit <= tEnter )
        return true;

    const Float64 step = ( tExit - tEnter ) / (Float64) IntegrationSteps;
    Float64 depth[ 3 ] = { 0.0, 0.0, 0.0 };
    for ( UInt32 i=0; i<IntegrationSteps; ++i )
    {
        const Float64 t = tEnter + ( (Float64) i + 0.5 ) * step;
        const Float64 x = px + dirX * t;
        const Float64 y = py + dirY * t;
        Float64 height = ::sqrt( x * x + y * y ) - planetRadius;
        if ( height < 0.0 )
            height = 0.0;
        const Float64 rayleigh = ::exp( -height / sky.rayleighScaleHeight );
        const Float64 mie = ::exp( -height / sky.mieScaleHeight );
        Float64 ozone = 1.0 - ::fabs( height - sky.ozoneTipAltitude ) / sky.ozoneWidth;
        if ( ozone < 0.0 )
            ozone = 0.0;
        for ( UInt32 c=0; c<3; ++c )
            depth[ c ] += ( sky.rayleighScattering[ c ] * rayleigh + ( sky.mieScattering[ c ] + sky.mieAbsorption[ c ] ) * mie + sky.ozoneAbsorption[ c ] * ozone ) * step;
    }
    for ( UInt32 c=0; c<3; ++c )
        rgb[ c ] = (Float32) ::exp( -depth[ c ] );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CAtmosphereModel::SunColour( const TSky& sky, Float32 altitude, Float32 sunElevation, const Float32 sourceColour[ 3 ], Float32 rgb[ 3 ], CORE::CString& problem )
{GUCEF_TRACE;

    Float32 transmittance[ 3 ];
    if ( !Transmittance( sky, altitude, sunElevation, transmittance, problem ) )
        return false;
    for ( UInt32 c=0; c<3; ++c )
        rgb[ c ] = sourceColour[ c ] * transmittance[ c ];
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CAtmosphereModel::SolarPosition( Float32 localSolarHours, Float32 latitudeDegrees, UInt32 dayOfYear, Float32& elevation, Float32& azimuth, CORE::CString& problem )
{GUCEF_TRACE;

    if ( !IsFiniteValue( localSolarHours ) || !IsFiniteValue( latitudeDegrees ) )
    {
        problem = "the time and the latitude must be finite numbers";
        return false;
    }
    if ( latitudeDegrees < -90.0f || latitudeDegrees > 90.0f )
    {
        problem = "the latitude must be between -90 and 90 degrees";
        return false;
    }
    if ( dayOfYear < 1 || dayOfYear > 366 )
    {
        problem = "the day of the year must be between 1 and 366";
        return false;
    }

    // NOAA solar calculator, the Fourier series of the declination
    const Float64 hours = localSolarHours;
    const Float64 gamma = 2.0 * Pi / 365.0 * ( (Float64) dayOfYear - 1.0 + ( hours - 12.0 ) / 24.0 );
    const Float64 declination = 0.006918 - 0.399912 * ::cos( gamma ) + 0.070257 * ::sin( gamma ) - 0.006758 * ::cos( 2.0 * gamma ) +
                                0.000907 * ::sin( 2.0 * gamma ) - 0.002697 * ::cos( 3.0 * gamma ) + 0.00148 * ::sin( 3.0 * gamma );
    const Float64 hourAngle = ( hours - 12.0 ) * 15.0 * Pi / 180.0;
    const Float64 latitude = (Float64) latitudeDegrees * Pi / 180.0;

    Float64 cosZenith = ::sin( latitude ) * ::sin( declination ) + ::cos( latitude ) * ::cos( declination ) * ::cos( hourAngle );
    if ( cosZenith > 1.0 ) cosZenith = 1.0;
    if ( cosZenith < -1.0 ) cosZenith = -1.0;
    elevation = (Float32) ::asin( cosZenith );

    // from north, clockwise
    Float64 az = ::atan2( ::sin( hourAngle ), ::cos( hourAngle ) * ::sin( latitude ) - ::tan( declination ) * ::cos( latitude ) ) + Pi;
    if ( az >= 2.0 * Pi )
        az -= 2.0 * Pi;
    azimuth = (Float32) az;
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
