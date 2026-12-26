/*
 *  gucefPHYSICS: GUCEF module providing rigid-body physics simulation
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

#include "gucefPHYSICS_CAstronomy.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace PHYSICS {

/*-------------------------------------------------------------------------//
//                                                                         //
//      INTERNAL HELPERS                                                   //
//                                                                         //
//-------------------------------------------------------------------------*/

class CAstronomyHelpers
{
    public:

    static Float64 WrapTwoPi( Float64 angle )
    {
        const Float64 twoPi = CAstroConstants::TwoPi();
        angle = fmod( angle, twoPi );
        if ( angle < 0.0 )
            angle += twoPi;
        return angle;
    }

    static Float64 ClampUnit( Float64 x )
    {
        if ( x > 1.0 ) return 1.0;
        if ( x < -1.0 ) return -1.0;
        return x;
    }
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      TIME                                                               //
//                                                                         //
//-------------------------------------------------------------------------*/

Float64
CAstronomy::CalendarToJulianDate( const SCalendarDateTime& dt )
{
    Int32 y = dt.year;
    Int32 m = dt.month;
    if ( m <= 2 )
    {
        y -= 1;
        m += 12;
    }
    const Int32 A = y / 100;
    const Int32 B = 2 - A + ( A / 4 );
    const Float64 dayFrac = ( static_cast< Float64 >( dt.hour ) +
                              static_cast< Float64 >( dt.minute ) / 60.0 +
                              dt.second / 3600.0 ) / 24.0;
    return floor( 365.25 * ( y + 4716 ) ) +
           floor( 30.6001 * ( m + 1 ) ) +
           static_cast< Float64 >( dt.day ) +
           dayFrac +
           static_cast< Float64 >( B ) - 1524.5;
}

/*-------------------------------------------------------------------------*/

SCalendarDateTime
CAstronomy::JulianDateToCalendar( Float64 julianDate )
{
    const Float64 jdPlus = julianDate + 0.5;
    const Float64 Z = floor( jdPlus );
    const Float64 F = jdPlus - Z;

    Float64 A = Z;
    if ( Z >= 2299161.0 )
    {
        const Float64 alpha = floor( ( Z - 1867216.25 ) / 36524.25 );
        A = Z + 1.0 + alpha - floor( alpha / 4.0 );
    }

    const Float64 B = A + 1524.0;
    const Float64 C = floor( ( B - 122.1 ) / 365.25 );
    const Float64 D = floor( 365.25 * C );
    const Float64 E = floor( ( B - D ) / 30.6001 );

    const Float64 dayWithFrac = B - D - floor( 30.6001 * E ) + F;
    const Int32 day = static_cast< Int32 >( floor( dayWithFrac ) );
    const Float64 frac = dayWithFrac - static_cast< Float64 >( day );

    const Int32 month = ( E < 14.0 ) ? static_cast< Int32 >( E - 1.0 ) : static_cast< Int32 >( E - 13.0 );
    const Int32 year = ( month > 2 ) ? static_cast< Int32 >( C - 4716.0 ) : static_cast< Int32 >( C - 4715.0 );

    const Float64 totalHours = frac * 24.0;
    const Int32 hour = static_cast< Int32 >( floor( totalHours ) );
    const Float64 totalMin = ( totalHours - static_cast< Float64 >( hour ) ) * 60.0;
    const Int32 minute = static_cast< Int32 >( floor( totalMin ) );
    const Float64 second = ( totalMin - static_cast< Float64 >( minute ) ) * 60.0;

    return SCalendarDateTime( year, month, day, hour, minute, second );
}

/*-------------------------------------------------------------------------*/

Float64
CAstronomy::JulianDateToMJD( Float64 julianDate )
{
    return julianDate - 2400000.5;
}

/*-------------------------------------------------------------------------*/

Float64
CAstronomy::JulianDateToJ2000Centuries( Float64 julianDate )
{
    return ( julianDate - CAstroConstants::JulianDayJ2000() ) / 36525.0;
}

/*-------------------------------------------------------------------------*/

Float64
CAstronomy::ComputeGMST( Float64 julianDate )
{
    /* Meeus Eq. 12.4 */
    const Float64 d = julianDate - CAstroConstants::JulianDayJ2000();
    const Float64 T = d / 36525.0;
    const Float64 thetaDeg = 280.46061837 +
                             360.98564736629 * d +
                             0.000387933 * T * T -
                             ( T * T * T ) / 38710000.0;
    return CAstronomyHelpers::WrapTwoPi( thetaDeg * CAstroConstants::DegToRad() );
}

/*-------------------------------------------------------------------------*/

Float64
CAstronomy::ComputeLST( Float64 julianDate, Float64 observerLongitudeRad )
{
    return CAstronomyHelpers::WrapTwoPi( ComputeGMST( julianDate ) + observerLongitudeRad );
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      COORDINATES & WGS-84                                               //
//                                                                         //
//-------------------------------------------------------------------------*/

SHorizontalCoord
CAstronomy::EquatorialToHorizontal( const SEquatorialCoord& eq, Float64 observerLatRad, Float64 lstRad )
{
    const Float64 ha = lstRad - eq.raRad;
    const Float64 sinDec = sin( eq.decRad );
    const Float64 cosDec = cos( eq.decRad );
    const Float64 sinLat = sin( observerLatRad );
    const Float64 cosLat = cos( observerLatRad );
    const Float64 cosHa = cos( ha );
    const Float64 sinHa = sin( ha );

    const Float64 sinAlt = sinDec * sinLat + cosDec * cosLat * cosHa;
    const Float64 alt = asin( CAstronomyHelpers::ClampUnit( sinAlt ) );
    const Float64 az = CAstronomyHelpers::WrapTwoPi( atan2( -sinHa * cosDec, sinDec * cosLat - cosDec * sinLat * cosHa ) );
    return SHorizontalCoord( alt, az );
}

/*-------------------------------------------------------------------------*/

SEquatorialCoord
CAstronomy::HorizontalToEquatorial( const SHorizontalCoord& hor, Float64 observerLatRad, Float64 lstRad )
{
    const Float64 sinAlt = sin( hor.altitudeRad );
    const Float64 cosAlt = cos( hor.altitudeRad );
    const Float64 sinLat = sin( observerLatRad );
    const Float64 cosLat = cos( observerLatRad );
    const Float64 cosAz = cos( hor.azimuthRad );
    const Float64 sinAz = sin( hor.azimuthRad );

    const Float64 sinDec = sinAlt * sinLat + cosAlt * cosLat * cosAz;
    const Float64 dec = asin( CAstronomyHelpers::ClampUnit( sinDec ) );
    const Float64 ha = atan2( -sinAz * cosAlt, sinAlt * cosLat - cosAlt * sinLat * cosAz );
    return SEquatorialCoord( CAstronomyHelpers::WrapTwoPi( lstRad - ha ), dec );
}

/*-------------------------------------------------------------------------*/

SEclipticCoord
CAstronomy::EquatorialToEcliptic( const SEquatorialCoord& eq, Float64 obliquityRad )
{
    const Float64 sinEps = sin( obliquityRad );
    const Float64 cosEps = cos( obliquityRad );
    const Float64 sinRa = sin( eq.raRad );
    const Float64 cosRa = cos( eq.raRad );
    const Float64 sinDec = sin( eq.decRad );
    const Float64 cosDec = cos( eq.decRad );

    const Float64 lon = CAstronomyHelpers::WrapTwoPi( atan2( sinRa * cosEps + ( sinDec / cosDec ) * sinEps, cosRa ) );
    const Float64 lat = asin( CAstronomyHelpers::ClampUnit( sinDec * cosEps - cosDec * sinEps * sinRa ) );
    return SEclipticCoord( lon, lat );
}

/*-------------------------------------------------------------------------*/

SEquatorialCoord
CAstronomy::EclipticToEquatorial( const SEclipticCoord& ecl, Float64 obliquityRad )
{
    const Float64 sinEps = sin( obliquityRad );
    const Float64 cosEps = cos( obliquityRad );
    const Float64 sinLon = sin( ecl.longitudeRad );
    const Float64 cosLon = cos( ecl.longitudeRad );
    const Float64 sinLat = sin( ecl.latitudeRad );
    const Float64 cosLat = cos( ecl.latitudeRad );

    const Float64 ra = CAstronomyHelpers::WrapTwoPi( atan2( sinLon * cosEps - ( sinLat / cosLat ) * sinEps, cosLon ) );
    const Float64 dec = asin( CAstronomyHelpers::ClampUnit( sinLat * cosEps + cosLat * sinEps * sinLon ) );
    return SEquatorialCoord( ra, dec );
}

/*-------------------------------------------------------------------------*/

SGalacticCoord
CAstronomy::EquatorialToGalactic( const SEquatorialCoord& eq )
{
    /* J2000 Galactic North Pole and ascending node */
    const Float64 raNGP = 192.85948 * CAstroConstants::DegToRad();
    const Float64 decNGP = 27.12825 * CAstroConstants::DegToRad();
    const Float64 lNCP = 122.93192 * CAstroConstants::DegToRad();

    const Float64 sinDec = sin( eq.decRad );
    const Float64 cosDec = cos( eq.decRad );
    const Float64 sinDecG = sin( decNGP );
    const Float64 cosDecG = cos( decNGP );
    const Float64 dRa = eq.raRad - raNGP;

    const Float64 sinB = sinDec * sinDecG + cosDec * cosDecG * cos( dRa );
    const Float64 b = asin( CAstronomyHelpers::ClampUnit( sinB ) );
    const Float64 y = cosDec * sin( dRa );
    const Float64 x = sinDec * cosDecG - cosDec * sinDecG * cos( dRa );
    const Float64 l = CAstronomyHelpers::WrapTwoPi( lNCP - atan2( y, x ) );
    return SGalacticCoord( l, b );
}

/*-------------------------------------------------------------------------*/

CAstronomy::TVec3
CAstronomy::GeodeticToECEF( const SGeodeticCoord& geo )
{
    const Float64 a = CAstroConstants::EarthEquatorialRadius();
    const Float64 f = CAstroConstants::EarthFlattening();
    const Float64 e2 = f * ( 2.0 - f );
    const Float64 sinLat = sin( geo.latitudeRad );
    const Float64 cosLat = cos( geo.latitudeRad );
    const Float64 sinLon = sin( geo.longitudeRad );
    const Float64 cosLon = cos( geo.longitudeRad );
    const Float64 N = a / sqrt( 1.0 - e2 * sinLat * sinLat );

    return TVec3(
        ( N + geo.altitudeM ) * cosLat * cosLon,
        ( N + geo.altitudeM ) * cosLat * sinLon,
        ( N * ( 1.0 - e2 ) + geo.altitudeM ) * sinLat );
}

/*-------------------------------------------------------------------------*/

SGeodeticCoord
CAstronomy::ECEFToGeodetic( const TVec3& ecefM )
{
    const Float64 a = CAstroConstants::EarthEquatorialRadius();
    const Float64 f = CAstroConstants::EarthFlattening();
    const Float64 e2 = f * ( 2.0 - f );
    const Float64 p = sqrt( ecefM.x * ecefM.x + ecefM.y * ecefM.y );
    const Float64 lon = atan2( ecefM.y, ecefM.x );

    if ( p < 1e-9 )
    {
        const Float64 lat = ( ecefM.z >= 0.0 ) ? ( 0.5 * CAstroConstants::Pi() ) : ( -0.5 * CAstroConstants::Pi() );
        const Float64 b = a * ( 1.0 - f );
        return SGeodeticCoord( lat, lon, fabs( ecefM.z ) - b );
    }

    Float64 lat = atan2( ecefM.z, p * ( 1.0 - e2 ) );
    Float64 alt = 0.0;
    for ( UInt32 iter = 0U; iter < 10U; ++iter )
    {
        const Float64 sinLat = sin( lat );
        const Float64 cosLat = cos( lat );
        const Float64 N = a / sqrt( 1.0 - e2 * sinLat * sinLat );
        alt = ( fabs( cosLat ) > 1e-9 ) ? ( p / cosLat - N ) : ( fabs( ecefM.z ) / fabs( sinLat ) - N * ( 1.0 - e2 ) );
        const Float64 newLat = atan2( ecefM.z, p * ( 1.0 - e2 * ( N / ( N + alt ) ) ) );
        if ( fabs( newLat - lat ) < 1e-13 )
        {
            lat = newLat;
            break;
        }
        lat = newLat;
    }
    return SGeodeticCoord( lat, lon, alt );
}

/*-------------------------------------------------------------------------*/

CAstronomy::TVec3
CAstronomy::ECEFToECI( const TVec3& ecefM, Float64 gmstRad )
{
    const Float64 c = cos( gmstRad );
    const Float64 s = sin( gmstRad );
    return TVec3( c * ecefM.x - s * ecefM.y, s * ecefM.x + c * ecefM.y, ecefM.z );
}

/*-------------------------------------------------------------------------*/

CAstronomy::TVec3
CAstronomy::ECIToECEF( const TVec3& eciM, Float64 gmstRad )
{
    const Float64 c = cos( gmstRad );
    const Float64 s = sin( gmstRad );
    return TVec3( c * eciM.x + s * eciM.y, -s * eciM.x + c * eciM.y, eciM.z );
}

/*-------------------------------------------------------------------------*/

SSolarPositionResult
CAstronomy::ComputeSolarPositionApprox( Float64 julianDate )
{
    /* Astronomical Almanac low-precision solar position (~0.01 deg) */
    const Float64 n = julianDate - CAstroConstants::JulianDayJ2000();
    const Float64 deg2Rad = CAstroConstants::DegToRad();
    const Float64 L = CAstronomyHelpers::WrapTwoPi( ( 280.460 + 0.9856474 * n ) * deg2Rad );
    const Float64 g = CAstronomyHelpers::WrapTwoPi( ( 357.528 + 0.9856003 * n ) * deg2Rad );
    const Float64 lambda = CAstronomyHelpers::WrapTwoPi( L + ( 1.915 * sin( g ) + 0.020 * sin( 2.0 * g ) ) * deg2Rad );
    const Float64 eps = ( 23.439 - 0.0000004 * n ) * deg2Rad;

    const SEquatorialCoord eq = EclipticToEquatorial( SEclipticCoord( lambda, 0.0 ), eps );
    SSolarPositionResult res;
    res.raRad = eq.raRad;
    res.decRad = eq.decRad;
    res.eclipticLongitudeRad = lambda;
    res.distanceAU = 1.00014 - 0.01671 * cos( g ) - 0.00014 * cos( 2.0 * g );
    return res;
}

/*-------------------------------------------------------------------------*/

Float64
CAstronomy::ComputeAngularSeparation( Float64 ra1Rad, Float64 dec1Rad, Float64 ra2Rad, Float64 dec2Rad )
{
    /* Vincenty great-circle formula for numerical stability at small angles */
    const Float64 dRa = ra2Rad - ra1Rad;
    const Float64 sinDRa = sin( dRa );
    const Float64 cosDRa = cos( dRa );
    const Float64 sinD1 = sin( dec1Rad );
    const Float64 cosD1 = cos( dec1Rad );
    const Float64 sinD2 = sin( dec2Rad );
    const Float64 cosD2 = cos( dec2Rad );

    const Float64 a = cosD2 * sinDRa;
    const Float64 b = cosD1 * sinD2 - sinD1 * cosD2 * cosDRa;
    const Float64 num = sqrt( a * a + b * b );
    const Float64 den = sinD1 * sinD2 + cosD1 * cosD2 * cosDRa;
    return atan2( num, den );
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      PHOTOMETRY & BLACKBODY                                             //
//                                                                         //
//-------------------------------------------------------------------------*/

Float64
CAstronomy::ComputeDistanceModulus( Float64 apparentMag, Float64 absoluteMag )
{
    return apparentMag - absoluteMag;
}

/*-------------------------------------------------------------------------*/

Float64
CAstronomy::ComputeLuminosityDistanceParsecs( Float64 apparentMag, Float64 absoluteMag )
{
    return pow( 10.0, 0.2 * ( apparentMag - absoluteMag ) + 1.0 );
}

/*-------------------------------------------------------------------------*/

Float64
CAstronomy::ComputeParallaxDistanceParsecs( Float64 parallaxArcsec )
{
    if ( parallaxArcsec <= 0.0 )
        return 0.0;
    return 1.0 / parallaxArcsec;
}

/*-------------------------------------------------------------------------*/

Float64
CAstronomy::ComputeFluxRatioFromMagnitudes( Float64 mag1, Float64 mag2 )
{
    return pow( 10.0, -0.4 * ( mag1 - mag2 ) );
}

/*-------------------------------------------------------------------------*/

Float64
CAstronomy::ComputeApparentMagnitude( Float64 absoluteMag, Float64 distanceParsecs )
{
    if ( distanceParsecs <= 0.0 )
        return 0.0;
    return absoluteMag + 5.0 * ( log10( distanceParsecs ) - 1.0 );
}

/*-------------------------------------------------------------------------*/

Float64
CAstronomy::ComputeAbsoluteMagnitudeFromLuminosity( Float64 luminosityW )
{
    if ( luminosityW <= 0.0 )
        return 0.0;
    return 4.74 - 2.5 * log10( luminosityW / CAstroConstants::SolarLuminosity() );
}

/*-------------------------------------------------------------------------*/

Float64
CAstronomy::ComputeStefanBoltzmannLuminosity( Float64 radiusM, Float64 tempK )
{
    if ( radiusM <= 0.0 || tempK <= 0.0 )
        return 0.0;
    const Float64 t2 = tempK * tempK;
    return 4.0 * CAstroConstants::Pi() * radiusM * radiusM * CAstroConstants::StefanBoltzmann() * t2 * t2;
}

/*-------------------------------------------------------------------------*/

Float64
CAstronomy::ComputeWienPeakWavelength( Float64 tempK )
{
    if ( tempK <= 0.0 )
        return 0.0;
    return CAstroConstants::WienDisplacement() / tempK;
}

/*-------------------------------------------------------------------------*/

Float64
CAstronomy::ComputePlanckSpectralRadiance( Float64 wavelengthM, Float64 tempK )
{
    if ( wavelengthM <= 0.0 || tempK <= 0.0 )
        return 0.0;
    const Float64 h = CAstroConstants::PlanckH();
    const Float64 c = CAstroConstants::SpeedOfLight();
    const Float64 k = CAstroConstants::BoltzmannK();
    const Float64 x = ( h * c ) / ( wavelengthM * k * tempK );
    if ( x > 700.0 )
        return 0.0;
    const Float64 l5 = wavelengthM * wavelengthM * wavelengthM * wavelengthM * wavelengthM;
    return ( 2.0 * h * c * c ) / ( l5 * ( exp( x ) - 1.0 ) );
}

/*-------------------------------------------------------------------------*/

Float64
CAstronomy::ComputePlanetaryEquilibriumTemp( Float64 stellarLuminosityW, Float64 orbitalDistanceM, Float64 bondAlbedo )
{
    if ( stellarLuminosityW <= 0.0 || orbitalDistanceM <= 0.0 || bondAlbedo >= 1.0 )
        return 0.0;
    const Float64 denom = 16.0 * CAstroConstants::Pi() * CAstroConstants::StefanBoltzmann() * orbitalDistanceM * orbitalDistanceM;
    return pow( stellarLuminosityW * ( 1.0 - bondAlbedo ) / denom, 0.25 );
}

/*-------------------------------------------------------------------------*/

SHabitableZoneBounds
CAstronomy::ComputeHabitableZone( Float64 stellarLuminosityW )
{
    SHabitableZoneBounds bounds;
    if ( stellarLuminosityW <= 0.0 )
        return bounds;
    const Float64 lRatio = sqrt( stellarLuminosityW / CAstroConstants::SolarLuminosity() );
    bounds.innerEdgeAU = 0.95 * lRatio;
    bounds.outerEdgeAU = 1.37 * lRatio;
    return bounds;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      RELATIVITY & COMPACT OBJECTS                                       //
//                                                                         //
//-------------------------------------------------------------------------*/

Float64
CAstronomy::ComputeLorentzFactor( Float64 speedMS )
{
    const Float64 c = CAstroConstants::SpeedOfLight();
    const Float64 beta = fabs( speedMS ) / c;
    if ( beta >= 1.0 )
        return 0.0;
    return 1.0 / sqrt( 1.0 - beta * beta );
}

/*-------------------------------------------------------------------------*/

Float64
CAstronomy::ComputeSpecialTimeDilation( Float64 properTimeS, Float64 speedMS )
{
    const Float64 gamma = ComputeLorentzFactor( speedMS );
    if ( gamma <= 0.0 )
        return 0.0;
    return properTimeS * gamma;
}

/*-------------------------------------------------------------------------*/

Float64
CAstronomy::ComputeGravitationalTimeDilation( Float64 coordinateTimeS, Float64 massKg, Float64 radiusM )
{
    const Float64 rs = ComputeSchwarzschildRadius( massKg );
    if ( radiusM <= rs )
        return 0.0;
    return coordinateTimeS * sqrt( 1.0 - rs / radiusM );
}

/*-------------------------------------------------------------------------*/

Float64
CAstronomy::ComputeRelativisticDopplerZ( Float64 radialVelocityMS )
{
    const Float64 c = CAstroConstants::SpeedOfLight();
    const Float64 beta = radialVelocityMS / c;
    if ( beta <= -1.0 || beta >= 1.0 )
        return 0.0;
    return sqrt( ( 1.0 + beta ) / ( 1.0 - beta ) ) - 1.0;
}

/*-------------------------------------------------------------------------*/

Float64
CAstronomy::ComputeHubbleDistanceM( Float64 recessionSpeedMS, Float64 h0SI )
{
    if ( h0SI <= 0.0 )
        return 0.0;
    return recessionSpeedMS / h0SI;
}

/*-------------------------------------------------------------------------*/

Float64
CAstronomy::ComputeSchwarzschildRadius( Float64 massKg )
{
    if ( massKg <= 0.0 )
        return 0.0;
    const Float64 c = CAstroConstants::SpeedOfLight();
    return ( 2.0 * CAstroConstants::G() * massKg ) / ( c * c );
}

/*-------------------------------------------------------------------------*/

Float64
CAstronomy::ComputePhotonSphereRadius( Float64 massKg )
{
    return 1.5 * ComputeSchwarzschildRadius( massKg );
}

/*-------------------------------------------------------------------------*/

Float64
CAstronomy::ComputeISCORadius( Float64 massKg )
{
    return 3.0 * ComputeSchwarzschildRadius( massKg );
}

/*-------------------------------------------------------------------------*/

Float64
CAstronomy::ComputeTidalAcceleration( Float64 massKg, Float64 distanceM, Float64 separationM )
{
    if ( massKg <= 0.0 || distanceM <= 0.0 )
        return 0.0;
    return ( 2.0 * CAstroConstants::G() * massKg * separationM ) / ( distanceM * distanceM * distanceM );
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace PHYSICS */
}  /* namespace GUCEF */
