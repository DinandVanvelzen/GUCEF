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

#ifndef GUCEF_PHYSICS_CORBITALMECHANICS_H
#define GUCEF_PHYSICS_CORBITALMECHANICS_H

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

// GUCEF_STRUCT_JUSTIFIED: POD classical Keplerian orbital elements (SI / radians)
struct SOrbitalElements
{
    Float64 semiMajorAxis;
    Float64 eccentricity;
    Float64 inclination;
    Float64 raan;
    Float64 argOfPeriapsis;
    Float64 trueAnomaly;
    Float64 mu;

    SOrbitalElements( void )
        : semiMajorAxis( 0.0 )
        , eccentricity( 0.0 )
        , inclination( 0.0 )
        , raan( 0.0 )
        , argOfPeriapsis( 0.0 )
        , trueAnomaly( 0.0 )
        , mu( 0.0 )
    {
    }
};

// GUCEF_STRUCT_JUSTIFIED: POD Cartesian orbital state vector (SI)
struct SOrbitalStateVector
{
    MATH::CTVector3D< Float64 > position;
    MATH::CTVector3D< Float64 > velocity;

    SOrbitalStateVector( void )
        : position( 0.0, 0.0, 0.0 )
        , velocity( 0.0, 0.0, 0.0 )
    {
    }

    SOrbitalStateVector( const MATH::CTVector3D< Float64 >& p, const MATH::CTVector3D< Float64 >& v )
        : position( p )
        , velocity( v )
    {
    }
};

// GUCEF_STRUCT_JUSTIFIED: POD result for a two-impulse Hohmann transfer
struct SHohmannTransferResult
{
    Float64 dv1;
    Float64 dv2;
    Float64 totalDv;
    Float64 transferSemiMajorAxis;
    Float64 transferTimeS;
    Float64 requiredPhaseAngleRad;
    bool valid;

    SHohmannTransferResult( void )
        : dv1( 0.0 )
        , dv2( 0.0 )
        , totalDv( 0.0 )
        , transferSemiMajorAxis( 0.0 )
        , transferTimeS( 0.0 )
        , requiredPhaseAngleRad( 0.0 )
        , valid( false )
    {
    }
};

// GUCEF_STRUCT_JUSTIFIED: POD result for a three-impulse bi-elliptic transfer
struct SBiEllipticTransferResult
{
    Float64 dv1;
    Float64 dv2;
    Float64 dv3;
    Float64 totalDv;
    Float64 transferTimeS;
    bool valid;

    SBiEllipticTransferResult( void )
        : dv1( 0.0 )
        , dv2( 0.0 )
        , dv3( 0.0 )
        , totalDv( 0.0 )
        , transferTimeS( 0.0 )
        , valid( false )
    {
    }
};

// GUCEF_STRUCT_JUSTIFIED: POD solution for Lambert's two-point boundary value problem
struct SLambertSolution
{
    MATH::CTVector3D< Float64 > v1;
    MATH::CTVector3D< Float64 > v2;
    UInt32 iterations;
    bool converged;

    SLambertSolution( void )
        : v1( 0.0, 0.0, 0.0 )
        , v2( 0.0, 0.0, 0.0 )
        , iterations( 0U )
        , converged( false )
    {
    }
};

// GUCEF_STRUCT_JUSTIFIED: POD secular J2 perturbation rates (rad/s)
struct SJ2SecularRates
{
    Float64 raanRateRadS;
    Float64 argPeriapsisRateRadS;
    Float64 meanAnomalyCorrectionRadS;

    SJ2SecularRates( void )
        : raanRateRadS( 0.0 )
        , argPeriapsisRateRadS( 0.0 )
        , meanAnomalyCorrectionRadS( 0.0 )
    {
    }
};

// GUCEF_STRUCT_JUSTIFIED: POD Lagrange points L1..L5 in the barycentric rotating frame
struct SLagrangePoints
{
    MATH::CTVector3D< Float64 > l1;
    MATH::CTVector3D< Float64 > l2;
    MATH::CTVector3D< Float64 > l3;
    MATH::CTVector3D< Float64 > l4;
    MATH::CTVector3D< Float64 > l5;

    SLagrangePoints( void )
        : l1( 0.0, 0.0, 0.0 )
        , l2( 0.0, 0.0, 0.0 )
        , l3( 0.0, 0.0, 0.0 )
        , l4( 0.0, 0.0, 0.0 )
        , l5( 0.0, 0.0, 0.0 )
    {
    }
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  Classical and universal-variable orbital mechanics:
 *  vis-viva, Kepler solvers (elliptic, hyperbolic, parabolic), universal propagator,
 *  elements <-> state vectors, Hohmann/bi-elliptic/phasing/plane-change/Oberth maneuvers,
 *  Lambert solver, J2 perturbations, sun-synchronous inclination, Hill/SOI/Roche/Lagrange,
 *  solar radiation pressure, and Clohessy-Wiltshire relative rendezvous propagation.
 */
class GUCEF_PHYSICS_PUBLIC_CPP COrbitalMechanics
{
    public:

    typedef MATH::CTVector3D< Float64 > TVec3;

    /* Conic / vis-viva / hyperbolic flyby */
    static Float64 ComputeVisVivaSpeed( Float64 mu, Float64 radius, Float64 semiMajorAxis );
    static Float64 ComputeCircularSpeed( Float64 mu, Float64 radius );
    static Float64 ComputeEscapeSpeed( Float64 mu, Float64 radius );
    static Float64 ComputeOrbitalPeriod( Float64 mu, Float64 semiMajorAxis );
    static Float64 ComputeMeanMotion( Float64 mu, Float64 semiMajorAxis );
    static Float64 ComputeSpecificEnergy( Float64 mu, Float64 radius, Float64 speed );
    static TVec3   ComputeSpecificAngularMomentum( const TVec3& pos, const TVec3& vel );
    static TVec3   ComputeEccentricityVector( const TVec3& pos, const TVec3& vel, Float64 mu );
    static Float64 ComputePeriapsisRadius( Float64 a, Float64 e );
    static Float64 ComputeApoapsisRadius( Float64 a, Float64 e );
    static Float64 ComputeSemiLatusRectum( Float64 a, Float64 e );
    static Float64 ComputeFlightPathAngle( Float64 e, Float64 trueAnomalyRad );
    static Float64 ComputeHyperbolicExcessSpeed( Float64 mu, Float64 semiMajorAxis );
    static Float64 ComputeHyperbolicTurnAngle( Float64 e );

    /* Kepler solvers & universal variable propagator */
    static Float64 StumpffC( Float64 z );
    static Float64 StumpffS( Float64 z );
    static Float64 SolveKeplerElliptic( Float64 meanAnomalyRad, Float64 eccentricity );
    static Float64 SolveKeplerHyperbolic( Float64 meanAnomaly, Float64 eccentricity );
    static Float64 SolveKeplerParabolic( Float64 meanAnomaly );
    static Float64 TrueToEccentricAnomaly( Float64 trueAnomalyRad, Float64 eccentricity );
    static Float64 EccentricToTrueAnomaly( Float64 eccentricAnomalyRad, Float64 eccentricity );
    static Float64 EccentricToMeanAnomaly( Float64 eccentricAnomalyRad, Float64 eccentricity );
    static Float64 TrueToMeanAnomaly( Float64 trueAnomalyRad, Float64 eccentricity );
    static Float64 MeanToTrueAnomaly( Float64 meanAnomalyRad, Float64 eccentricity );
    static SOrbitalStateVector PropagateKeplerUniversal( const SOrbitalStateVector& state, Float64 mu, Float64 dtSeconds );

    /* Elements <-> state vector */
    static SOrbitalElements StateVectorToElements( const SOrbitalStateVector& state, Float64 mu );
    static SOrbitalStateVector ElementsToStateVector( const SOrbitalElements& elements );

    /* Transfers & maneuvers */
    static SHohmannTransferResult ComputeHohmannTransfer( Float64 mu, Float64 r1, Float64 r2 );
    static SBiEllipticTransferResult ComputeBiEllipticTransfer( Float64 mu, Float64 r1, Float64 r2, Float64 rIntermediate );
    static Float64 ComputePlaneChangeDeltaV( Float64 speed, Float64 deltaInclinationRad );
    static Float64 ComputeCombinedBurnDeltaV( Float64 v1, Float64 v2, Float64 deltaInclinationRad );
    static Float64 ComputePhasingDeltaV( Float64 mu, Float64 radius, Float64 phaseAngleRad, UInt32 revolutions = 1U );
    static Float64 ComputeSynodicPeriod( Float64 period1, Float64 period2 );
    static Float64 ComputeOberthFinalVInfinity( Float64 mu, Float64 periapsisRadius, Float64 approachVInfinity, Float64 burnDeltaV );
    static SLambertSolution SolveLambert( const TVec3& r1, const TVec3& r2, Float64 dtSeconds, Float64 mu, bool prograde = true );

    /* Perturbations, three-body & rendezvous */
    static TVec3   ComputeJ2Acceleration( const TVec3& position, Float64 mu, Float64 equatorialRadius, Float64 j2 );
    static SJ2SecularRates ComputeJ2SecularRates( Float64 mu, Float64 semiMajorAxis, Float64 eccentricity, Float64 inclinationRad, Float64 equatorialRadius, Float64 j2 );
    static Float64 ComputeSunSynchronousInclination( Float64 mu, Float64 semiMajorAxis, Float64 eccentricity, Float64 equatorialRadius, Float64 j2 );
    static Float64 ComputeHillSphereRadius( Float64 semiMajorAxis, Float64 eccentricity, Float64 bodyMass, Float64 primaryMass );
    static Float64 ComputeSphereOfInfluenceRadius( Float64 semiMajorAxis, Float64 bodyMass, Float64 primaryMass );
    static Float64 ComputeRocheLimitRigid( Float64 primaryRadius, Float64 primaryDensity, Float64 secondaryDensity );
    static Float64 ComputeRocheLimitFluid( Float64 primaryRadius, Float64 primaryDensity, Float64 secondaryDensity );
    static SLagrangePoints ComputeLagrangePoints( Float64 separationDistance, Float64 primaryMass, Float64 secondaryMass );
    static TVec3   ComputeSolarRadiationPressureAccel( const TVec3& posFromSunM, Float64 reflectivityCr, Float64 areaToMassM2PerKg, Float64 solarIrradiance1AU = 1361.0 );
    static SOrbitalStateVector PropagateClohessyWiltshire( const SOrbitalStateVector& relLvlhState, Float64 meanMotionRadS, Float64 dtSeconds );
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace PHYSICS */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_PHYSICS_CORBITALMECHANICS_H ? */
