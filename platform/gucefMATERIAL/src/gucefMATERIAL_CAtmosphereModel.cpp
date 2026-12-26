/*
 *  gucefMATERIAL: the atmosphere on the CPU: transmittance, the colour of the sun and the position of the sun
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

#ifndef GUCEF_MATERIAL_CATMOSPHEREMODEL_H
#include "gucefMATERIAL_CAtmosphereModel.h"
#define GUCEF_MATERIAL_CATMOSPHEREMODEL_H
#endif /* GUCEF_MATERIAL_CATMOSPHEREMODEL_H ? */

#ifndef GUCEF_MATH_CTMATHCONSTANTS_H
#include "gucefMATH_CTMathConstants.h"
#define GUCEF_MATH_CTMATHCONSTANTS_H
#endif /* GUCEF_MATH_CTMATHCONSTANTS_H ? */

#ifndef GUCEF_MATH_VECTORS_H
#include "gucefMATH_vectors.h"
#define GUCEF_MATH_VECTORS_H
#endif /* GUCEF_MATH_VECTORS_H ? */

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

namespace {

const Float64 Pi = MATH::CTMathConstants< Float64 >::Pi();
const UInt32 IntegrationSteps = 2048;

/** Checks the parameters of the atmosphere that the integration divides by or takes the root of */
bool
ValidateSky( const CAtmosphereModel::TSky& sky, CORE::CString& problem )
{GUCEF_TRACE;

    if ( !( sky.groundSphereRadius > 0.0f ) || !( sky.atmosphereHeight > 0.0f ) || !MATH::IsFinite( sky.groundSphereRadius ) || !MATH::IsFinite( sky.atmosphereHeight ) )
    {
        problem = "the ground sphere radius and the atmosphere height must be positive finite numbers";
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
        if ( !MATH::IsFinite( sky.rayleighScattering[ i ] ) || !MATH::IsFinite( sky.mieScattering[ i ] ) ||
             !MATH::IsFinite( sky.mieAbsorption[ i ] ) || !MATH::IsFinite( sky.ozoneAbsorption[ i ] ) )
        {
            problem = "a scattering or absorption coefficient is not a finite number";
            return false;
        }
    }
    return true;
}

/*-------------------------------------------------------------------------*/

/** The distance from a point along a unit direction to a sphere about the origin, the nearest hit in front; -1 without one */
Float64
RaySphere( const MATH::TFloat64Vector3D& origin, const MATH::TFloat64Vector3D& direction, Float64 radius )
{GUCEF_TRACE;

    const Float64 b = origin.Dot( direction );
    const Float64 c = origin.Dot( origin ) - radius * radius;
    const Float64 discriminant = b * b - c;
    if ( discriminant < 0.0 )
        return -1.0;
    const Float64 root = ::sqrt( discriminant );
    if ( -b - root >= 0.0 )
        return -b - root;
    if ( -b + root >= 0.0 )
        return -b + root;
    return -1.0;
}

/*-------------------------------------------------------------------------*/

/** The scattering of the Rayleigh and Mie layers and the extinction of all layers per metre at a height */
void
Medium( const CAtmosphereModel::TSky& sky, Float64 height, Float64 rayleigh[ 3 ], Float64 mie[ 3 ], Float64 extinction[ 3 ] )
{GUCEF_TRACE;

    const Float64 rayleighDensity = ::exp( -height / sky.rayleighScaleHeight );
    const Float64 mieDensity = ::exp( -height / sky.mieScaleHeight );
    Float64 ozone = 1.0 - ::fabs( height - sky.ozoneTipAltitude ) / sky.ozoneWidth;
    if ( ozone < 0.0 )
        ozone = 0.0;
    for ( UInt32 c=0; c<3; ++c )
    {
        rayleigh[ c ] = sky.rayleighScattering[ c ] * rayleighDensity;
        mie[ c ] = sky.mieScattering[ c ] * mieDensity;
        extinction[ c ] = rayleigh[ c ] + ( sky.mieScattering[ c ] + sky.mieAbsorption[ c ] ) * mieDensity + sky.ozoneAbsorption[ c ] * ozone;
    }
}

/*-------------------------------------------------------------------------*/

/** The transmittance from a point (relative to the ground sphere centre) towards a unit direction to the top of the atmosphere, 0 when it hits the ground sphere; 'steps' midpoint steps */
void
TransmittanceAlong( const CAtmosphereModel::TSky& sky, const MATH::TFloat64Vector3D& origin, const MATH::TFloat64Vector3D& direction,
                    UInt32 steps, Float64 transmittance[ 3 ] )
{GUCEF_TRACE;

    transmittance[ 0 ] = transmittance[ 1 ] = transmittance[ 2 ] = 0.0;
    const Float64 groundSphereRadius = sky.groundSphereRadius;
    if ( RaySphere( origin, direction, groundSphereRadius ) > 0.0 && origin.GetLength() >= groundSphereRadius - 1.0e-3 )
        return;
    const Float64 length = RaySphere( origin, direction, groundSphereRadius + sky.atmosphereHeight );
    Float64 depth[ 3 ] = { 0.0, 0.0, 0.0 };
    if ( length > 0.0 )
    {
        const Float64 dt = length / (Float64) steps;
        for ( UInt32 i=0; i<steps; ++i )
        {
            const MATH::TFloat64Vector3D position = origin + direction * ( ( (Float64) i + 0.5 ) * dt );
            Float64 height = position.GetLength() - groundSphereRadius;
            if ( height < 0.0 )
                height = 0.0;
            Float64 rayleigh[ 3 ], mie[ 3 ], extinction[ 3 ];
            Medium( sky, height, rayleigh, mie, extinction );
            for ( UInt32 c=0; c<3; ++c )
                depth[ c ] += extinction[ c ] * dt;
        }
    }
    for ( UInt32 c=0; c<3; ++c )
        transmittance[ c ] = ::exp( -depth[ c ] );
}

/*-------------------------------------------------------------------------*/

/** A unit direction at 'cosZenith' from +Y in the x y plane */
MATH::TFloat64Vector3D
DirectionAtZenith( Float64 cosZenith )
{GUCEF_TRACE;

    const Float64 c = cosZenith < -1.0 ? -1.0 : ( cosZenith > 1.0 ? 1.0 : cosZenith );
    return MATH::TFloat64Vector3D( ::sqrt( 1.0 - c * c ), c, 0.0 );
}

/*-------------------------------------------------------------------------*/

/** The phase of Henyey and Greenstein */
Float64
MiePhase( Float64 g, Float64 cosAngle )
{GUCEF_TRACE;

    const Float64 denominator = 1.0 + g * g - 2.0 * g * cosAngle;
    return ( 1.0 - g * g ) / ( 4.0 * Pi * denominator * ::sqrt( denominator > 1.0e-12 ? denominator : 1.0e-12 ) );
}

/*-------------------------------------------------------------------------*/

/**
 *  The single scattering towards 'origin' along 'direction' per unit of sun illuminance, with the phase functions or
 *  isotropic, plus the multiple scattering ('withMultiple'); the transmittance along the ray and the scattered share
 *  of an isotropic medium (the transfer of the multiple scattering) on the side. The ray ends at the top, the ground or
 *  'maxLength' metres. The source is integrated over each step with the transmittance falling inside it, as the shaders do.
 */
void
IntegrateScattering( const CAtmosphereModel::TSky& sky, const MATH::TFloat64Vector3D& origin, const MATH::TFloat64Vector3D& direction,
                     const MATH::TFloat64Vector3D& sun, Float64 maxLength, UInt32 steps, UInt32 transmittanceSteps, bool isotropic,
                     bool withMultiple, Float64 luminance[ 3 ], Float64 throughput[ 3 ], Float64 transfer[ 3 ] )
{GUCEF_TRACE;

    for ( UInt32 c=0; c<3; ++c )
    {
        luminance[ c ] = 0.0;
        throughput[ c ] = 1.0;
        transfer[ c ] = 0.0;
    }
    const Float64 groundSphereRadius = sky.groundSphereRadius;
    const Float64 tTop = RaySphere( origin, direction, groundSphereRadius + sky.atmosphereHeight );
    if ( tTop < 0.0 )
        return;
    const Float64 tGround = RaySphere( origin, direction, groundSphereRadius );
    Float64 tMax = tTop;
    if ( tGround > 0.0 && tGround < tMax )
        tMax = tGround;
    if ( maxLength > 0.0 && maxLength < tMax )
        tMax = maxLength;

    const Float64 cosAngle = direction.Dot( sun );
    const Float64 phaseR = isotropic ? 1.0 / ( 4.0 * Pi ) : 3.0 / ( 16.0 * Pi ) * ( 1.0 + cosAngle * cosAngle );
    const Float64 phaseM = isotropic ? 1.0 / ( 4.0 * Pi ) : MiePhase( sky.mieAnisotropy, cosAngle );
    const Float64 dt = tMax / (Float64) steps;
    CORE::CString ignored;
    for ( UInt32 i=0; i<steps; ++i )
    {
        const MATH::TFloat64Vector3D position = origin + direction * ( ( (Float64) i + 0.5 ) * dt );
        const Float64 r = position.GetLength();
        const Float64 height = r - groundSphereRadius > 0.0 ? r - groundSphereRadius : 0.0;
        const MATH::TFloat64Vector3D up = position * ( 1.0 / r );
        const Float64 cosSunZenith = up.Dot( sun );

        Float64 rayleigh[ 3 ], mie[ 3 ], extinction[ 3 ];
        Medium( sky, height, rayleigh, mie, extinction );
        Float64 sunTransmittance[ 3 ];
        TransmittanceAlong( sky, MATH::TFloat64Vector3D( 0.0, r, 0.0 ), DirectionAtZenith( cosSunZenith ), transmittanceSteps, sunTransmittance );
        Float32 multiple[ 3 ] = { 0.0f, 0.0f, 0.0f };
        if ( withMultiple )
            CAtmosphereModel::MultipleScattering( sky, (Float32) height, (Float32) cosSunZenith, multiple, ignored );
        for ( UInt32 c=0; c<3; ++c )
        {
            const Float64 scattering = rayleigh[ c ] + mie[ c ];
            const Float64 source = sunTransmittance[ c ] * ( rayleigh[ c ] * phaseR + mie[ c ] * phaseM ) + scattering * multiple[ c ];
            const Float64 stepTransmittance = ::exp( -extinction[ c ] * dt );
            const Float64 safeExtinction = extinction[ c ] > 1.0e-15 ? extinction[ c ] : 1.0e-15;
            luminance[ c ] += throughput[ c ] * source * ( 1.0 - stepTransmittance ) / safeExtinction;
            transfer[ c ] += throughput[ c ] * scattering * ( 1.0 - stepTransmittance ) / safeExtinction;
            throughput[ c ] *= stepTransmittance;
        }
    }
}

}

/*-------------------------------------------------------------------------*/

bool
CAtmosphereModel::Transmittance( const TSky& sky, Float32 altitude, Float32 elevation, Float32 rgb[ 3 ], CORE::CString& problem )
{GUCEF_TRACE;

    if ( !ValidateSky( sky, problem ) )
        return false;
    if ( !MATH::IsFinite( altitude ) || !MATH::IsFinite( elevation ) )
    {
        problem = "the altitude and the elevation must be finite numbers";
        return false;
    }

    // the ray in the plane of the ground sphere centre: position ( 0, R + altitude ), direction ( cos e, sin e )
    const Float64 groundSphereRadius = sky.groundSphereRadius;
    const Float64 topRadius = groundSphereRadius + sky.atmosphereHeight;
    const Float64 startRadius = groundSphereRadius + ( altitude > 0.0f ? (Float64) altitude : 0.0 );
    const Float64 dirX = ::cos( (Float64) elevation );
    const Float64 dirY = ::sin( (Float64) elevation );
    const Float64 px = 0.0;
    const Float64 py = startRadius;
    const Float64 b = px * dirX + py * dirY;

    rgb[ 0 ] = rgb[ 1 ] = rgb[ 2 ] = 1.0f;

    // a ray that goes towards the ground sphere and hits it
    const Float64 groundDisc = b * b - ( startRadius * startRadius - groundSphereRadius * groundSphereRadius );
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
        Float64 height = ::sqrt( x * x + y * y ) - groundSphereRadius;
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

    if ( !MATH::IsFinite( localSolarHours ) || !MATH::IsFinite( latitudeDegrees ) )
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

bool
CAtmosphereModel::MultipleScattering( const TSky& sky, Float32 altitude, Float32 cosSunZenith, Float32 rgb[ 3 ], CORE::CString& problem )
{GUCEF_TRACE;

    if ( !ValidateSky( sky, problem ) )
        return false;
    if ( !MATH::IsFinite( altitude ) || !MATH::IsFinite( cosSunZenith ) )
    {
        problem = "the altitude and the sun angle must be finite numbers";
        return false;
    }
    const Float64 groundSphereRadius = sky.groundSphereRadius;
    const Float64 height = altitude > 1.0e-1f ? (Float64) altitude : 1.0e-1;
    const MATH::TFloat64Vector3D origin( 0.0, groundSphereRadius + height, 0.0 );
    const MATH::TFloat64Vector3D sun = DirectionAtZenith( cosSunZenith );
    Float64 secondOrder[ 3 ] = { 0.0, 0.0, 0.0 };
    Float64 transferSum[ 3 ] = { 0.0, 0.0, 0.0 };
    for ( UInt32 i=0; i<8; ++i )
    {
        for ( UInt32 j=0; j<8; ++j )
        {
            const Float64 cosTheta = 1.0 - 2.0 * ( (Float64) i + 0.5 ) / 8.0;
            const Float64 phi = 2.0 * Pi * ( (Float64) j + 0.5 ) / 8.0;
            const Float64 sinTheta = ::sqrt( 1.0 - cosTheta * cosTheta > 0.0 ? 1.0 - cosTheta * cosTheta : 0.0 );
            const MATH::TFloat64Vector3D direction( sinTheta * ::cos( phi ), cosTheta, sinTheta * ::sin( phi ) );
            Float64 luminance[ 3 ], throughput[ 3 ], transfer[ 3 ];
            IntegrateScattering( sky, origin, direction, sun, 0.0, 20, 64, true, false, luminance, throughput, transfer );
            const Float64 tGround = RaySphere( origin, direction, groundSphereRadius );
            if ( tGround > 0.0 )
            {
                const MATH::TFloat64Vector3D ground = origin + direction * tGround;
                const MATH::TFloat64Vector3D normal = ground * ( 1.0 / ground.GetLength() );
                const Float64 cosSun = normal.Dot( sun );
                Float64 sunAtGround[ 3 ];
                TransmittanceAlong( sky, MATH::TFloat64Vector3D( 0.0, groundSphereRadius, 0.0 ), DirectionAtZenith( cosSun ), 64, sunAtGround );
                if ( cosSun > 0.0 )
                {
                    for ( UInt32 c=0; c<3; ++c )
                        luminance[ c ] += throughput[ c ] * sunAtGround[ c ] * cosSun * sky.groundAlbedo[ c ] / Pi;
                }
            }
            for ( UInt32 c=0; c<3; ++c )
            {
                secondOrder[ c ] += luminance[ c ];
                transferSum[ c ] += transfer[ c ];
            }
        }
    }
    for ( UInt32 c=0; c<3; ++c )
    {
        const Float64 f = transferSum[ c ] / 64.0;
        const Float64 denominator = 1.0 - f > 1.0e-3 ? 1.0 - f : 1.0e-3;
        rgb[ c ] = (Float32) ( secondOrder[ c ] / 64.0 / denominator * sky.multiScattering );
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CAtmosphereModel::SkyLuminance( const TSky& sky, Float32 altitude, const Float32 view[ 3 ], const Float32 sun[ 3 ], Float32 maxDistance,
                                UInt32 steps, Float32 rgb[ 3 ], Float32* transmittance, CORE::CString& problem )
{GUCEF_TRACE;

    if ( !ValidateSky( sky, problem ) )
        return false;
    MATH::TFloat64Vector3D viewDirection;
    MATH::TFloat64Vector3D sunDirection;
    if ( !MATH::TFloat64Vector3D( view[ 0 ], view[ 1 ], view[ 2 ] ).TryNormalize( viewDirection, 0.0 ) ||
         !MATH::TFloat64Vector3D( sun[ 0 ], sun[ 1 ], sun[ 2 ] ).TryNormalize( sunDirection, 0.0 ) || !MATH::IsFinite( altitude ) )
    {
        problem = "the view and sun directions must be finite vectors that are not zero, the altitude a finite number";
        return false;
    }
    if ( 0 == steps )
    {
        problem = "the number of steps must be positive";
        return false;
    }
    const Float64 height = altitude > 1.0e-1f ? (Float64) altitude : 1.0e-1;
    const MATH::TFloat64Vector3D origin( 0.0, sky.groundSphereRadius + height, 0.0 );
    Float64 luminance[ 3 ], throughput[ 3 ], transfer[ 3 ];
    IntegrateScattering( sky, origin, viewDirection, sunDirection, maxDistance > 0.0f ? (Float64) maxDistance : 0.0, steps, 256, false, true,
                         luminance, throughput, transfer );
    for ( UInt32 c=0; c<3; ++c )
    {
        rgb[ c ] = (Float32) luminance[ c ];
        if ( GUCEF_NULL != transmittance )
            transmittance[ c ] = (Float32) throughput[ c ];
    }
    return true;
}

/*-------------------------------------------------------------------------*/

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace MATERIAL */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
