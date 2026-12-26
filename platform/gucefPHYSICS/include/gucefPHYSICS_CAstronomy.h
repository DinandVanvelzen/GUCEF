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

#ifndef GUCEF_PHYSICS_CASTRONOMY_H
#define GUCEF_PHYSICS_CASTRONOMY_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_MATH_CTVECTOR3D_H
#include "gucefMATH_CTVector3D.h"
#define GUCEF_MATH_CTVECTOR3D_H
#endif /* GUCEF_MATH_CTVECTOR3D_H ? */

#ifndef GUCEF_PHYSICS_ASTROCONSTANTS_H
#include "gucefPHYSICS_AstroConstants.h"
#define GUCEF_PHYSICS_ASTROCONSTANTS_H
#endif /* GUCEF_PHYSICS_ASTROCONSTANTS_H ? */

#ifndef GUCEF_PHYSICS_MACROS_H
#include "gucefPHYSICS_macros.h"
#define GUCEF_PHYSICS_MACROS_H
#endif /* GUCEF_PHYSICS_MACROS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace PHYSICS {

/*-------------------------------------------------------------------------//
//                                                                         //
//      TYPES                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

// GUCEF_STRUCT_JUSTIFIED: POD UTC Gregorian calendar date/time
struct SCalendarDateTime
{
    Int32 year;
    Int32 month;
    Int32 day;
    Int32 hour;
    Int32 minute;
    Float64 second;

    SCalendarDateTime( void )
        : year( 2000 ), month( 1 ), day( 1 ), hour( 12 ), minute( 0 ), second( 0.0 ) {}

    SCalendarDateTime( Int32 y, Int32 mo, Int32 d, Int32 h, Int32 mi, Float64 s )
        : year( y ), month( mo ), day( d ), hour( h ), minute( mi ), second( s ) {}
};

// GUCEF_STRUCT_JUSTIFIED: POD equatorial sky coordinates (radians)
struct SEquatorialCoord
{
    Float64 raRad;
    Float64 decRad;

    SEquatorialCoord( void ) : raRad( 0.0 ), decRad( 0.0 ) {}
    SEquatorialCoord( Float64 ra, Float64 dec ) : raRad( ra ), decRad( dec ) {}
};

// GUCEF_STRUCT_JUSTIFIED: POD horizontal topocentric coordinates (radians, azimuth clockwise from North)
struct SHorizontalCoord
{
    Float64 altitudeRad;
    Float64 azimuthRad;

    SHorizontalCoord( void ) : altitudeRad( 0.0 ), azimuthRad( 0.0 ) {}
    SHorizontalCoord( Float64 alt, Float64 az ) : altitudeRad( alt ), azimuthRad( az ) {}
};

// GUCEF_STRUCT_JUSTIFIED: POD ecliptic coordinates (radians)
struct SEclipticCoord
{
    Float64 longitudeRad;
    Float64 latitudeRad;

    SEclipticCoord( void ) : longitudeRad( 0.0 ), latitudeRad( 0.0 ) {}
    SEclipticCoord( Float64 lon, Float64 lat ) : longitudeRad( lon ), latitudeRad( lat ) {}
};

// GUCEF_STRUCT_JUSTIFIED: POD galactic coordinates (radians)
struct SGalacticCoord
{
    Float64 longitudeRad;
    Float64 latitudeRad;

    SGalacticCoord( void ) : longitudeRad( 0.0 ), latitudeRad( 0.0 ) {}
    SGalacticCoord( Float64 l, Float64 b ) : longitudeRad( l ), latitudeRad( b ) {}
};

// GUCEF_STRUCT_JUSTIFIED: POD WGS-84 geodetic coordinates
struct SGeodeticCoord
{
    Float64 latitudeRad;
    Float64 longitudeRad;
    Float64 altitudeM;

    SGeodeticCoord( void ) : latitudeRad( 0.0 ), longitudeRad( 0.0 ), altitudeM( 0.0 ) {}
    SGeodeticCoord( Float64 lat, Float64 lon, Float64 alt ) : latitudeRad( lat ), longitudeRad( lon ), altitudeM( alt ) {}
};

// GUCEF_STRUCT_JUSTIFIED: POD low-precision apparent solar position result
struct SSolarPositionResult
{
    Float64 raRad;
    Float64 decRad;
    Float64 distanceAU;
    Float64 eclipticLongitudeRad;

    SSolarPositionResult( void )
        : raRad( 0.0 ), decRad( 0.0 ), distanceAU( 1.0 ), eclipticLongitudeRad( 0.0 ) {}
};

// GUCEF_STRUCT_JUSTIFIED: POD habitable zone bounds in AU
struct SHabitableZoneBounds
{
    Float64 innerEdgeAU;
    Float64 outerEdgeAU;

    SHabitableZoneBounds( void ) : innerEdgeAU( 0.0 ), outerEdgeAU( 0.0 ) {}
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  Astronomical timekeeping, coordinate transformations, WGS-84 geodesy,
 *  photometry/blackbody radiation, habitable zones, relativity, and compact objects.
 */
class GUCEF_PHYSICS_PUBLIC_CPP CAstronomy
{
    public:

    typedef MATH::CTVector3D< Float64 > TVec3;

    /* Time */
    static Float64 CalendarToJulianDate( const SCalendarDateTime& dt );
    static SCalendarDateTime JulianDateToCalendar( Float64 julianDate );
    static Float64 JulianDateToMJD( Float64 julianDate );
    static Float64 JulianDateToJ2000Centuries( Float64 julianDate );
    static Float64 ComputeGMST( Float64 julianDate );
    static Float64 ComputeLST( Float64 julianDate, Float64 observerLongitudeRad );

    /* Coordinates & WGS-84 */
    static SHorizontalCoord EquatorialToHorizontal( const SEquatorialCoord& eq, Float64 observerLatRad, Float64 lstRad );
    static SEquatorialCoord HorizontalToEquatorial( const SHorizontalCoord& hor, Float64 observerLatRad, Float64 lstRad );
    static SEclipticCoord EquatorialToEcliptic( const SEquatorialCoord& eq, Float64 obliquityRad = CAstroConstants::J2000ObliquityRad() );
    static SEquatorialCoord EclipticToEquatorial( const SEclipticCoord& ecl, Float64 obliquityRad = CAstroConstants::J2000ObliquityRad() );
    static SGalacticCoord EquatorialToGalactic( const SEquatorialCoord& eq );
    static TVec3 GeodeticToECEF( const SGeodeticCoord& geo );
    static SGeodeticCoord ECEFToGeodetic( const TVec3& ecefM );
    static TVec3 ECEFToECI( const TVec3& ecefM, Float64 gmstRad );
    static TVec3 ECIToECEF( const TVec3& eciM, Float64 gmstRad );
    static SSolarPositionResult ComputeSolarPositionApprox( Float64 julianDate );
    static Float64 ComputeAngularSeparation( Float64 ra1Rad, Float64 dec1Rad, Float64 ra2Rad, Float64 dec2Rad );

    /* Photometry & blackbody */
    static Float64 ComputeDistanceModulus( Float64 apparentMag, Float64 absoluteMag );
    static Float64 ComputeLuminosityDistanceParsecs( Float64 apparentMag, Float64 absoluteMag );
    static Float64 ComputeParallaxDistanceParsecs( Float64 parallaxArcsec );
    static Float64 ComputeFluxRatioFromMagnitudes( Float64 mag1, Float64 mag2 );
    static Float64 ComputeApparentMagnitude( Float64 absoluteMag, Float64 distanceParsecs );
    static Float64 ComputeAbsoluteMagnitudeFromLuminosity( Float64 luminosityW );
    static Float64 ComputeStefanBoltzmannLuminosity( Float64 radiusM, Float64 tempK );
    static Float64 ComputeWienPeakWavelength( Float64 tempK );
    static Float64 ComputePlanckSpectralRadiance( Float64 wavelengthM, Float64 tempK );
    static Float64 ComputePlanetaryEquilibriumTemp( Float64 stellarLuminosityW, Float64 orbitalDistanceM, Float64 bondAlbedo );
    static SHabitableZoneBounds ComputeHabitableZone( Float64 stellarLuminosityW );

    /* Relativity & compact objects */
    static Float64 ComputeLorentzFactor( Float64 speedMS );
    static Float64 ComputeSpecialTimeDilation( Float64 properTimeS, Float64 speedMS );
    static Float64 ComputeGravitationalTimeDilation( Float64 coordinateTimeS, Float64 massKg, Float64 radiusM );
    static Float64 ComputeRelativisticDopplerZ( Float64 radialVelocityMS );
    static Float64 ComputeHubbleDistanceM( Float64 recessionSpeedMS, Float64 h0SI = CAstroConstants::HubbleConstantSI() );
    static Float64 ComputeSchwarzschildRadius( Float64 massKg );
    static Float64 ComputePhotonSphereRadius( Float64 massKg );
    static Float64 ComputeISCORadius( Float64 massKg );
    static Float64 ComputeTidalAcceleration( Float64 massKg, Float64 distanceM, Float64 separationM );
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace PHYSICS */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_PHYSICS_CASTRONOMY_H ? */
