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

#ifndef GUCEF_PHYSICS_CBLACKHOLEPHYSICS_H
#define GUCEF_PHYSICS_CBLACKHOLEPHYSICS_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_PHYSICS_QUANTUMCONSTANTS_H
#include "gucefPHYSICS_QuantumConstants.h"
#define GUCEF_PHYSICS_QUANTUMCONSTANTS_H
#endif /* GUCEF_PHYSICS_QUANTUMCONSTANTS_H ? */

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

// GUCEF_STRUCT_JUSTIFIED: POD parameter bundle for Schwarzschild/Kerr/Reissner-Nordstroem/Kerr-Newman black holes
struct SBlackHoleParams
{
    Float64 massKg;
    Float64 dimensionlessSpinAStar;   /* a* = c J / (G M^2), in [0, 1] */
    Float64 chargeC;                  /* electric charge in Coulombs */

    SBlackHoleParams( void )
        : massKg( 0.0 )
        , dimensionlessSpinAStar( 0.0 )
        , chargeC( 0.0 )
    {
    }

    SBlackHoleParams( Float64 mKg, Float64 aStar = 0.0, Float64 qC = 0.0 )
        : massKg( mKg )
        , dimensionlessSpinAStar( aStar )
        , chargeC( qC )
    {
    }
};

// GUCEF_STRUCT_JUSTIFIED: POD derived geometric, thermodynamic & radiative properties of a black hole
struct SBlackHoleProperties
{
    Float64 schwarzschildRadiusM;
    Float64 gravitationalRadiusM;
    Float64 outerEventHorizonM;
    Float64 innerCauchyHorizonM;
    Float64 equatorialErgosphereM;
    Float64 progradePhotonSphereM;
    Float64 retrogradePhotonSphereM;
    Float64 progradeISCOM;
    Float64 retrogradeISCOM;
    Float64 progradeRadiativeEfficiency;
    Float64 horizonAreaM2;
    Float64 surfaceGravityMS2;
    Float64 hawkingTemperatureK;
    Float64 hawkingLuminosityW;
    Float64 evaporationTimeS;
    Float64 bekensteinHawkingEntropyJK;
    Float64 horizonAngularVelocityRadS;
    Float64 eddingtonLuminosityW;
    bool isExtremal;
    bool isNakedSingularity;

    SBlackHoleProperties( void )
        : schwarzschildRadiusM( 0.0 )
        , gravitationalRadiusM( 0.0 )
        , outerEventHorizonM( 0.0 )
        , innerCauchyHorizonM( 0.0 )
        , equatorialErgosphereM( 0.0 )
        , progradePhotonSphereM( 0.0 )
        , retrogradePhotonSphereM( 0.0 )
        , progradeISCOM( 0.0 )
        , retrogradeISCOM( 0.0 )
        , progradeRadiativeEfficiency( 0.0 )
        , horizonAreaM2( 0.0 )
        , surfaceGravityMS2( 0.0 )
        , hawkingTemperatureK( 0.0 )
        , hawkingLuminosityW( 0.0 )
        , evaporationTimeS( 0.0 )
        , bekensteinHawkingEntropyJK( 0.0 )
        , horizonAngularVelocityRadS( 0.0 )
        , eddingtonLuminosityW( 0.0 )
        , isExtremal( false )
        , isNakedSingularity( false )
    {
    }
};

// GUCEF_STRUCT_JUSTIFIED: POD equatorial Schwarzschild geodesic state for massive or null rays
struct SSchwarzschildGeodesicState
{
    Float64 r;
    Float64 phi;
    Float64 pr;
    Float64 angularMomentumL;
    Float64 energyE;
    bool isNull;
    bool captured;

    SSchwarzschildGeodesicState( void )
        : r( 0.0 )
        , phi( 0.0 )
        , pr( 0.0 )
        , angularMomentumL( 0.0 )
        , energyE( 1.0 )
        , isNull( false )
        , captured( false )
    {
    }
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  Black hole horizons, Kerr/Kerr-Newman geometry, frame dragging, ISCO & radiative efficiency,
 *  Hawking radiation & Bekenstein-Hawking entropy, singularities (Kretschmann scalar & free-fall
 *  proper time), gravitational lensing/precession, binary gravitational waves, and equatorial
 *  Schwarzschild geodesic integration.
 */
class GUCEF_PHYSICS_PUBLIC_CPP CBlackHolePhysics
{
    public:

    /* Full horizon / Kerr-Newman summary */
    static SBlackHoleProperties ComputeBlackHoleProperties( const SBlackHoleParams& params );

    /* Geometry & frame dragging */
    static Float64 ComputeGravitationalRadiusM( Float64 massKg );
    static Float64 ComputeKerrErgosphereRadiusM( Float64 massKg, Float64 spinAStar, Float64 polarAngleThetaRad );
    static Float64 ComputeKerrISCORadiusM( Float64 massKg, Float64 spinAStar, bool prograde = true );
    static Float64 ComputeKerrPhotonOrbitRadiusM( Float64 massKg, Float64 spinAStar, bool prograde = true );
    static Float64 ComputeKerrRadiativeEfficiency( Float64 spinAStar, bool prograde = true );
    static Float64 ComputeFrameDraggingOmegaRadS( Float64 massKg, Float64 spinAStar, Float64 radiusM, Float64 polarAngleThetaRad );

    /* Thermodynamics & radiation */
    static Float64 ComputeSurfaceGravity( Float64 massKg, Float64 spinAStar = 0.0, Float64 chargeC = 0.0 );
    static Float64 ComputeHawkingTemperatureK( Float64 massKg, Float64 spinAStar = 0.0, Float64 chargeC = 0.0 );
    static Float64 ComputeHawkingLuminosityW( Float64 massKg );
    static Float64 ComputeEvaporationTimeS( Float64 massKg );
    static Float64 ComputeBekensteinHawkingEntropyJK( Float64 horizonAreaM2 );
    static Float64 ComputeEddingtonLuminosityW( Float64 massKg );

    /* Singularity, proper time, curvature & redshift */
    static Float64 ComputeProperTimeToSingularityFromHorizon( Float64 massKg );
    static Float64 ComputeRadialFreeFallProperTime( Float64 massKg, Float64 rStartM, Float64 rEndM );
    static Float64 ComputeKretschmannScalar( Float64 massKg, Float64 radiusM );
    static Float64 ComputeGravitationalRedshiftZ( Float64 massKg, Float64 emitterRadiusM );

    /* Effective potential, lensing & perihelion precession */
    static Float64 ComputeSchwarzschildEffectivePotential( Float64 massKg, Float64 radiusM, Float64 specificAngularMomentumL, bool isNull = false );
    static Float64 ComputeBlackHoleShadowRadiusM( Float64 massKg );
    static Float64 ComputeWeakGravitationalDeflectionRad( Float64 massKg, Float64 impactParamM );
    static Float64 ComputeEinsteinRingAngleRad( Float64 lensMassKg, Float64 dLensM, Float64 dSourceM, Float64 dLensSourceM );
    static Float64 ComputePerihelionPrecessionRadPerOrbit( Float64 massKg, Float64 semiMajorAxisM, Float64 eccentricity );

    /* Gravitational waves (quadrupole formula) */
    static Float64 ComputeChirpMassKg( Float64 m1Kg, Float64 m2Kg );
    static Float64 ComputeGravitationalWavePowerW( Float64 m1Kg, Float64 m2Kg, Float64 separationM );
    static Float64 ComputeBinaryInspiralCoalescenceTimeS( Float64 m1Kg, Float64 m2Kg, Float64 initialSeparationM );
    static Float64 ComputeGravitationalWaveStrainAmplitude( Float64 chirpMassKg, Float64 gwFreqHz, Float64 distanceM );

    /* Equatorial Schwarzschild geodesic propagator (RK4) */
    static void    PropagateSchwarzschildGeodesic( SSchwarzschildGeodesicState& state, Float64 massKg, Float64 dLambda, UInt32 steps );
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace PHYSICS */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_PHYSICS_CBLACKHOLEPHYSICS_H ? */
