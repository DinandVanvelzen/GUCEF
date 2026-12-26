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

#ifndef GUCEF_PHYSICS_ASTROCONSTANTS_H
#define GUCEF_PHYSICS_ASTROCONSTANTS_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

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

enum ECelestialBodyId
{
    CELESTIALBODY_SUN     = 0 ,
    CELESTIALBODY_MERCURY     ,
    CELESTIALBODY_VENUS       ,
    CELESTIALBODY_EARTH       ,
    CELESTIALBODY_MOON        ,
    CELESTIALBODY_MARS        ,
    CELESTIALBODY_JUPITER     ,
    CELESTIALBODY_SATURN      ,
    CELESTIALBODY_URANUS      ,
    CELESTIALBODY_NEPTUNE
};
typedef enum ECelestialBodyId TCelestialBodyId;

// GUCEF_STRUCT_JUSTIFIED: POD catalog descriptor for a celestial body (SI units)
struct SCelestialBodyParams
{
    TCelestialBodyId id;
    Float64 massKg;
    Float64 mu;
    Float64 equatorialRadiusM;
    Float64 flattening;
    Float64 j2;
    Float64 rotationRateRadS;
    Float64 semiMajorAxisM;
    Float64 orbitalPeriodS;
    Float64 bondAlbedo;
    Float64 surfacePressurePa;
    Float64 atmosphereScaleHeightM;
    Float64 surfaceTempK;
    Float64 suttonGravesK;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  SI physical, astronomical, planetary, and mathematical constants.
 *  Static inline accessors ensure C++98 safety with zero ODR issues across DLL boundaries.
 */
class CAstroConstants
{
    public:

    /* Universal & mathematical constants */
    static GUCEF_PHYSICS_FORCE_INLINE Float64 Pi( void )                     { return 3.14159265358979323846; }
    static GUCEF_PHYSICS_FORCE_INLINE Float64 TwoPi( void )                  { return 6.28318530717958647692; }
    static GUCEF_PHYSICS_FORCE_INLINE Float64 DegToRad( void )               { return 3.14159265358979323846 / 180.0; }
    static GUCEF_PHYSICS_FORCE_INLINE Float64 RadToDeg( void )               { return 180.0 / 3.14159265358979323846; }

    static GUCEF_PHYSICS_FORCE_INLINE Float64 G( void )                      { return 6.67430e-11; }
    static GUCEF_PHYSICS_FORCE_INLINE Float64 SpeedOfLight( void )           { return 299792458.0; }
    static GUCEF_PHYSICS_FORCE_INLINE Float64 StandardGravity( void )        { return 9.80665; }
    static GUCEF_PHYSICS_FORCE_INLINE Float64 StefanBoltzmann( void )        { return 5.670374419e-8; }
    static GUCEF_PHYSICS_FORCE_INLINE Float64 WienDisplacement( void )       { return 2.897771955e-3; }
    static GUCEF_PHYSICS_FORCE_INLINE Float64 BoltzmannK( void )             { return 1.380649e-23; }
    static GUCEF_PHYSICS_FORCE_INLINE Float64 UniversalGasR( void )          { return 8.314462618; }
    static GUCEF_PHYSICS_FORCE_INLINE Float64 PlanckH( void )                { return 6.62607015e-34; }

    /* Astronomical distances & time */
    static GUCEF_PHYSICS_FORCE_INLINE Float64 AstronomicalUnit( void )       { return 149597870700.0; }
    static GUCEF_PHYSICS_FORCE_INLINE Float64 LightYear( void )              { return 9.4607304725808e15; }
    static GUCEF_PHYSICS_FORCE_INLINE Float64 Parsec( void )                 { return 3.0856775814913673e16; }
    static GUCEF_PHYSICS_FORCE_INLINE Float64 JulianDayJ2000( void )         { return 2451545.0; }
    static GUCEF_PHYSICS_FORCE_INLINE Float64 SecondsPerDay( void )          { return 86400.0; }
    static GUCEF_PHYSICS_FORCE_INLINE Float64 JulianYearSeconds( void )      { return 31557600.0; }
    static GUCEF_PHYSICS_FORCE_INLINE Float64 J2000ObliquityRad( void )      { return 23.43929111111111 * ( 3.14159265358979323846 / 180.0 ); }
    static GUCEF_PHYSICS_FORCE_INLINE Float64 HubbleConstantSI( void )       { return 2.2683e-18; } /* ~70 km/s/Mpc */

    /* Solar constants */
    static GUCEF_PHYSICS_FORCE_INLINE Float64 SolarMass( void )              { return 1.98847e30; }
    static GUCEF_PHYSICS_FORCE_INLINE Float64 SolarRadius( void )            { return 6.957e8; }
    static GUCEF_PHYSICS_FORCE_INLINE Float64 SolarLuminosity( void )        { return 3.828e26; }
    static GUCEF_PHYSICS_FORCE_INLINE Float64 SolarMu( void )                { return 1.32712440018e20; }
    static GUCEF_PHYSICS_FORCE_INLINE Float64 SolarConstant1AU( void )       { return 1361.0; }

    /* Earth constants (WGS-84 / EGM2008) */
    static GUCEF_PHYSICS_FORCE_INLINE Float64 EarthMu( void )                { return 3.986004418e14; }
    static GUCEF_PHYSICS_FORCE_INLINE Float64 EarthMass( void )              { return 5.972168e24; }
    static GUCEF_PHYSICS_FORCE_INLINE Float64 EarthEquatorialRadius( void )  { return 6378137.0; }
    static GUCEF_PHYSICS_FORCE_INLINE Float64 EarthFlattening( void )        { return 1.0 / 298.257223563; }
    static GUCEF_PHYSICS_FORCE_INLINE Float64 EarthJ2( void )                { return 1.08262668e-3; }
    static GUCEF_PHYSICS_FORCE_INLINE Float64 EarthJ3( void )                { return -2.53265648e-6; }
    static GUCEF_PHYSICS_FORCE_INLINE Float64 EarthJ4( void )                { return -1.61962159e-6; }
    static GUCEF_PHYSICS_FORCE_INLINE Float64 EarthRotationRate( void )      { return 7.2921150e-5; }
    static GUCEF_PHYSICS_FORCE_INLINE Float64 EarthSiderealDay( void )       { return 86164.0905; }

    /* Moon & Mars constants */
    static GUCEF_PHYSICS_FORCE_INLINE Float64 MoonMu( void )                 { return 4.9048695e12; }
    static GUCEF_PHYSICS_FORCE_INLINE Float64 MoonRadius( void )             { return 1737400.0; }
    static GUCEF_PHYSICS_FORCE_INLINE Float64 MarsMu( void )                 { return 4.282837e13; }
    static GUCEF_PHYSICS_FORCE_INLINE Float64 MarsRadius( void )             { return 3396200.0; }
    static GUCEF_PHYSICS_FORCE_INLINE Float64 MarsJ2( void )                 { return 1.96045e-3; }
};

/*-------------------------------------------------------------------------*/

/**
 *  Lookup catalog of major Solar System bodies in SI units.
 */
class CCelestialBodyCatalog
{
    public:

    static GUCEF_PHYSICS_FORCE_INLINE SCelestialBodyParams GetBody( TCelestialBodyId id )
    {
        SCelestialBodyParams p;
        p.id = id;
        p.massKg = 0.0;
        p.mu = 0.0;
        p.equatorialRadiusM = 0.0;
        p.flattening = 0.0;
        p.j2 = 0.0;
        p.rotationRateRadS = 0.0;
        p.semiMajorAxisM = 0.0;
        p.orbitalPeriodS = 0.0;
        p.bondAlbedo = 0.0;
        p.surfacePressurePa = 0.0;
        p.atmosphereScaleHeightM = 0.0;
        p.surfaceTempK = 0.0;
        p.suttonGravesK = 0.0;

        switch ( id )
        {
            case CELESTIALBODY_SUN:
                p.massKg = CAstroConstants::SolarMass();
                p.mu = CAstroConstants::SolarMu();
                p.equatorialRadiusM = CAstroConstants::SolarRadius();
                p.flattening = 9.0e-6;
                p.j2 = 2.0e-7;
                p.rotationRateRadS = 2.865e-6;
                p.surfaceTempK = 5772.0;
                break;

            case CELESTIALBODY_MERCURY:
                p.massKg = 3.3011e23;
                p.mu = 2.2032e13;
                p.equatorialRadiusM = 2439700.0;
                p.j2 = 5.03e-5;
                p.rotationRateRadS = 1.24001e-6;
                p.semiMajorAxisM = 5.790905e10;
                p.orbitalPeriodS = 7.6005e6;
                p.bondAlbedo = 0.068;
                p.surfaceTempK = 440.0;
                break;

            case CELESTIALBODY_VENUS:
                p.massKg = 4.8675e24;
                p.mu = 3.24859e14;
                p.equatorialRadiusM = 6051800.0;
                p.j2 = 4.458e-6;
                p.rotationRateRadS = -2.9924e-7;
                p.semiMajorAxisM = 1.08208e11;
                p.orbitalPeriodS = 1.9414e7;
                p.bondAlbedo = 0.76;
                p.surfacePressurePa = 9.2e6;
                p.atmosphereScaleHeightM = 15900.0;
                p.surfaceTempK = 737.0;
                p.suttonGravesK = 1.896e-4;
                break;

            case CELESTIALBODY_EARTH:
                p.massKg = CAstroConstants::EarthMass();
                p.mu = CAstroConstants::EarthMu();
                p.equatorialRadiusM = CAstroConstants::EarthEquatorialRadius();
                p.flattening = CAstroConstants::EarthFlattening();
                p.j2 = CAstroConstants::EarthJ2();
                p.rotationRateRadS = CAstroConstants::EarthRotationRate();
                p.semiMajorAxisM = CAstroConstants::AstronomicalUnit();
                p.orbitalPeriodS = 3.155814976e7;
                p.bondAlbedo = 0.306;
                p.surfacePressurePa = 101325.0;
                p.atmosphereScaleHeightM = 8500.0;
                p.surfaceTempK = 288.15;
                p.suttonGravesK = 1.7415e-4;
                break;

            case CELESTIALBODY_MOON:
                p.massKg = 7.342e22;
                p.mu = CAstroConstants::MoonMu();
                p.equatorialRadiusM = CAstroConstants::MoonRadius();
                p.flattening = 0.0012;
                p.j2 = 2.027e-4;
                p.rotationRateRadS = 2.6617e-6;
                p.semiMajorAxisM = 3.844e8;
                p.orbitalPeriodS = 2.360591e6;
                p.bondAlbedo = 0.11;
                p.surfaceTempK = 220.0;
                break;

            case CELESTIALBODY_MARS:
                p.massKg = 6.4171e23;
                p.mu = CAstroConstants::MarsMu();
                p.equatorialRadiusM = CAstroConstants::MarsRadius();
                p.flattening = 0.00589;
                p.j2 = CAstroConstants::MarsJ2();
                p.rotationRateRadS = 7.088218e-5;
                p.semiMajorAxisM = 2.279392e11;
                p.orbitalPeriodS = 5.9355e7;
                p.bondAlbedo = 0.250;
                p.surfacePressurePa = 610.0;
                p.atmosphereScaleHeightM = 11100.0;
                p.surfaceTempK = 210.0;
                p.suttonGravesK = 1.896e-4;
                break;

            case CELESTIALBODY_JUPITER:
                p.massKg = 1.8982e27;
                p.mu = 1.26686534e17;
                p.equatorialRadiusM = 71492000.0;
                p.flattening = 0.06487;
                p.j2 = 1.46966e-2;
                p.rotationRateRadS = 1.7585e-4;
                p.semiMajorAxisM = 7.7857e11;
                p.orbitalPeriodS = 3.7436e8;
                p.bondAlbedo = 0.503;
                p.surfacePressurePa = 101325.0;
                p.atmosphereScaleHeightM = 27000.0;
                p.surfaceTempK = 165.0;
                p.suttonGravesK = 6.556e-5;
                break;

            case CELESTIALBODY_SATURN:
                p.massKg = 5.6834e26;
                p.mu = 3.7931187e16;
                p.equatorialRadiusM = 60268000.0;
                p.flattening = 0.09796;
                p.j2 = 1.62907e-2;
                p.rotationRateRadS = 1.6379e-4;
                p.semiMajorAxisM = 1.43353e12;
                p.orbitalPeriodS = 9.2929e8;
                p.bondAlbedo = 0.342;
                p.surfacePressurePa = 101325.0;
                p.atmosphereScaleHeightM = 59500.0;
                p.surfaceTempK = 134.0;
                p.suttonGravesK = 6.356e-5;
                break;

            case CELESTIALBODY_URANUS:
                p.massKg = 8.6810e25;
                p.mu = 5.793939e15;
                p.equatorialRadiusM = 25559000.0;
                p.flattening = 0.02293;
                p.j2 = 3.5107e-3;
                p.rotationRateRadS = -1.0124e-4;
                p.semiMajorAxisM = 2.87246e12;
                p.orbitalPeriodS = 2.6514e9;
                p.bondAlbedo = 0.300;
                p.surfacePressurePa = 101325.0;
                p.atmosphereScaleHeightM = 27700.0;
                p.surfaceTempK = 76.0;
                p.suttonGravesK = 6.356e-5;
                break;

            case CELESTIALBODY_NEPTUNE:
                p.massKg = 1.02413e26;
                p.mu = 6.836529e15;
                p.equatorialRadiusM = 24764000.0;
                p.flattening = 0.01708;
                p.j2 = 3.411e-3;
                p.rotationRateRadS = 1.0834e-4;
                p.semiMajorAxisM = 4.49506e12;
                p.orbitalPeriodS = 5.2004e9;
                p.bondAlbedo = 0.290;
                p.surfacePressurePa = 101325.0;
                p.atmosphereScaleHeightM = 19700.0;
                p.surfaceTempK = 72.0;
                p.suttonGravesK = 6.356e-5;
                break;

            default:
                break;
        }
        return p;
    }
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace PHYSICS */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_PHYSICS_ASTROCONSTANTS_H ? */
