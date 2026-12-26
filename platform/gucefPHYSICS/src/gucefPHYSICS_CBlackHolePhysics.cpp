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

#include "gucefPHYSICS_CBlackHolePhysics.h"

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

class CBlackHoleHelpers
{
    public:

    static Float64 ClampSpin( Float64 aStar )
    {
        if ( aStar < 0.0 ) aStar = fabs( aStar );
        if ( aStar > 1.0 ) aStar = 1.0;
        return aStar;
    }

    static Float64 ChargeRadiusM( Float64 chargeC )
    {
        /* r_Q^2 = G * Q^2 / (4 * pi * eps0 * c^4) */
        const Float64 c = CAstroConstants::SpeedOfLight();
        const Float64 k = CQuantumConstants::CoulombConstantK();
        const Float64 c2 = c * c;
        return sqrt( CAstroConstants::G() * k * chargeC * chargeC / ( c2 * c2 ) );
    }

    static void GeodesicDeriv( Float64 r, Float64 pr, Float64 L, Float64 rs, bool isNull, Float64& outDr, Float64& outDphi, Float64& outDpr )
    {
        const Float64 r2 = r * r;
        const Float64 r3 = r2 * r;
        const Float64 r4 = r2 * r2;
        outDr = pr;
        outDphi = L / r2;
        if ( isNull )
        {
            /* d^2 r / dlambda^2 = L^2 / r^3 * (1 - 1.5 * rs / r) */
            outDpr = ( L * L / r3 ) * ( 1.0 - 1.5 * rs / r );
        }
        else
        {
            /* d^2 r / dtau^2 = -rs*c^2/(2*r^2) + L^2/r^3 - 1.5*rs*L^2/r^4 */
            const Float64 c = CAstroConstants::SpeedOfLight();
            outDpr = -0.5 * rs * c * c / r2 + L * L / r3 - 1.5 * rs * L * L / r4;
        }
    }
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      GEOMETRY & FULL SUMMARY                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

Float64
CBlackHolePhysics::ComputeGravitationalRadiusM( Float64 massKg )
{
    if ( massKg <= 0.0 ) return 0.0;
    const Float64 c = CAstroConstants::SpeedOfLight();
    return ( CAstroConstants::G() * massKg ) / ( c * c );
}

/*-------------------------------------------------------------------------*/

Float64
CBlackHolePhysics::ComputeKerrErgosphereRadiusM( Float64 massKg, Float64 spinAStar, Float64 polarAngleThetaRad )
{
    if ( massKg <= 0.0 ) return 0.0;
    const Float64 rg = ComputeGravitationalRadiusM( massKg );
    const Float64 a = CBlackHoleHelpers::ClampSpin( spinAStar );
    const Float64 ct = cos( polarAngleThetaRad );
    const Float64 disc = 1.0 - a * a * ct * ct;
    return rg * ( 1.0 + ( ( disc > 0.0 ) ? sqrt( disc ) : 0.0 ) );
}

/*-------------------------------------------------------------------------*/

Float64
CBlackHolePhysics::ComputeKerrISCORadiusM( Float64 massKg, Float64 spinAStar, bool prograde )
{
    if ( massKg <= 0.0 ) return 0.0;
    const Float64 rg = ComputeGravitationalRadiusM( massKg );
    const Float64 a = CBlackHoleHelpers::ClampSpin( spinAStar );
    const Float64 a2 = a * a;
    const Float64 cbrt1mA2 = pow( 1.0 - a2, 1.0 / 3.0 );
    const Float64 z1 = 1.0 + cbrt1mA2 * ( pow( 1.0 + a, 1.0 / 3.0 ) + pow( 1.0 - a, 1.0 / 3.0 ) );
    const Float64 z2 = sqrt( 3.0 * a2 + z1 * z1 );
    const Float64 root = sqrt( ( 3.0 - z1 ) * ( 3.0 + z1 + 2.0 * z2 ) );
    const Float64 sign = prograde ? -1.0 : 1.0;
    return rg * ( 3.0 + z2 + sign * root );
}

/*-------------------------------------------------------------------------*/

Float64
CBlackHolePhysics::ComputeKerrPhotonOrbitRadiusM( Float64 massKg, Float64 spinAStar, bool prograde )
{
    if ( massKg <= 0.0 ) return 0.0;
    const Float64 rg = ComputeGravitationalRadiusM( massKg );
    const Float64 a = CBlackHoleHelpers::ClampSpin( spinAStar );
    const Float64 arg = prograde ? -a : a;
    return 2.0 * rg * ( 1.0 + cos( ( 2.0 / 3.0 ) * acos( arg ) ) );
}

/*-------------------------------------------------------------------------*/

Float64
CBlackHolePhysics::ComputeKerrRadiativeEfficiency( Float64 spinAStar, bool prograde )
{
    const Float64 rIscoOverRg = ComputeKerrISCORadiusM( 1.0, spinAStar, prograde ) / ComputeGravitationalRadiusM( 1.0 );
    if ( rIscoOverRg <= 0.0 ) return 0.0;
    return 1.0 - sqrt( 1.0 - 2.0 / ( 3.0 * rIscoOverRg ) );
}

/*-------------------------------------------------------------------------*/

Float64
CBlackHolePhysics::ComputeFrameDraggingOmegaRadS( Float64 massKg, Float64 spinAStar, Float64 radiusM, Float64 polarAngleThetaRad )
{
    if ( massKg <= 0.0 || radiusM <= 0.0 ) return 0.0;
    const Float64 rg = ComputeGravitationalRadiusM( massKg );
    const Float64 aM = CBlackHoleHelpers::ClampSpin( spinAStar ) * rg;
    const Float64 c = CAstroConstants::SpeedOfLight();
    const Float64 r2 = radiusM * radiusM;
    const Float64 a2 = aM * aM;
    const Float64 st = sin( polarAngleThetaRad );
    const Float64 ct = cos( polarAngleThetaRad );
    const Float64 delta = r2 - 2.0 * rg * radiusM + a2;
    const Float64 bigA = ( r2 + a2 ) * ( r2 + a2 ) - delta * a2 * st * st;
    if ( bigA <= 0.0 ) return 0.0;
    (void) ct;
    return ( 2.0 * rg * radiusM * aM * c ) / bigA;
}

/*-------------------------------------------------------------------------*/

SBlackHoleProperties
CBlackHolePhysics::ComputeBlackHoleProperties( const SBlackHoleParams& params )
{
    SBlackHoleProperties out;
    if ( params.massKg <= 0.0 ) return out;

    const Float64 c = CAstroConstants::SpeedOfLight();
    const Float64 rg = ComputeGravitationalRadiusM( params.massKg );
    const Float64 rs = 2.0 * rg;
    const Float64 aStar = fabs( params.dimensionlessSpinAStar );
    const Float64 aM = aStar * rg;
    const Float64 rq = CBlackHoleHelpers::ChargeRadiusM( params.chargeC );

    out.gravitationalRadiusM = rg;
    out.schwarzschildRadiusM = rs;
    out.equatorialErgosphereM = ComputeKerrErgosphereRadiusM( params.massKg, aStar, 0.5 * CAstroConstants::Pi() );
    out.progradePhotonSphereM = ComputeKerrPhotonOrbitRadiusM( params.massKg, aStar, true );
    out.retrogradePhotonSphereM = ComputeKerrPhotonOrbitRadiusM( params.massKg, aStar, false );
    out.progradeISCOM = ComputeKerrISCORadiusM( params.massKg, aStar, true );
    out.retrogradeISCOM = ComputeKerrISCORadiusM( params.massKg, aStar, false );
    out.progradeRadiativeEfficiency = ComputeKerrRadiativeEfficiency( aStar, true );
    out.eddingtonLuminosityW = ComputeEddingtonLuminosityW( params.massKg );
    out.hawkingLuminosityW = ComputeHawkingLuminosityW( params.massKg );
    out.evaporationTimeS = ComputeEvaporationTimeS( params.massKg );

    const Float64 disc = rg * rg - aM * aM - rq * rq;
    if ( disc < -1e-12 * rg * rg )
    {
        out.isNakedSingularity = true;
        return out;
    }

    const Float64 sqrtDisc = ( disc > 0.0 ) ? sqrt( disc ) : 0.0;
    out.isExtremal = ( sqrtDisc <= 1e-6 * rg );
    out.outerEventHorizonM = rg + sqrtDisc;
    out.innerCauchyHorizonM = rg - sqrtDisc;
    out.horizonAreaM2 = 4.0 * CAstroConstants::Pi() * ( out.outerEventHorizonM * out.outerEventHorizonM + aM * aM );
    out.surfaceGravityMS2 = ( c * c * sqrtDisc ) / ( out.outerEventHorizonM * out.outerEventHorizonM + aM * aM );
    out.hawkingTemperatureK = ( CQuantumConstants::ReducedPlanckHBar() * out.surfaceGravityMS2 ) /
                              ( CAstroConstants::TwoPi() * c * CAstroConstants::BoltzmannK() );
    out.bekensteinHawkingEntropyJK = ComputeBekensteinHawkingEntropyJK( out.horizonAreaM2 );
    out.horizonAngularVelocityRadS = ( aM * c ) / ( out.outerEventHorizonM * out.outerEventHorizonM + aM * aM );
    return out;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      THERMODYNAMICS & RADIATION                                         //
//                                                                         //
//-------------------------------------------------------------------------*/

Float64
CBlackHolePhysics::ComputeSurfaceGravity( Float64 massKg, Float64 spinAStar, Float64 chargeC )
{
    return ComputeBlackHoleProperties( SBlackHoleParams( massKg, spinAStar, chargeC ) ).surfaceGravityMS2;
}

/*-------------------------------------------------------------------------*/

Float64
CBlackHolePhysics::ComputeHawkingTemperatureK( Float64 massKg, Float64 spinAStar, Float64 chargeC )
{
    return ComputeBlackHoleProperties( SBlackHoleParams( massKg, spinAStar, chargeC ) ).hawkingTemperatureK;
}

/*-------------------------------------------------------------------------*/

Float64
CBlackHolePhysics::ComputeHawkingLuminosityW( Float64 massKg )
{
    if ( massKg <= 0.0 ) return 0.0;
    const Float64 hbar = CQuantumConstants::ReducedPlanckHBar();
    const Float64 c = CAstroConstants::SpeedOfLight();
    const Float64 G = CAstroConstants::G();
    const Float64 c6 = c * c * c * c * c * c;
    return ( hbar * c6 ) / ( 15360.0 * CAstroConstants::Pi() * G * G * massKg * massKg );
}

/*-------------------------------------------------------------------------*/

Float64
CBlackHolePhysics::ComputeEvaporationTimeS( Float64 massKg )
{
    if ( massKg <= 0.0 ) return 0.0;
    const Float64 hbar = CQuantumConstants::ReducedPlanckHBar();
    const Float64 c = CAstroConstants::SpeedOfLight();
    const Float64 G = CAstroConstants::G();
    const Float64 c4 = c * c * c * c;
    return ( 5120.0 * CAstroConstants::Pi() * G * G * massKg * massKg * massKg ) / ( hbar * c4 );
}

/*-------------------------------------------------------------------------*/

Float64
CBlackHolePhysics::ComputeBekensteinHawkingEntropyJK( Float64 horizonAreaM2 )
{
    if ( horizonAreaM2 <= 0.0 ) return 0.0;
    const Float64 lp = CQuantumConstants::PlanckLengthM();
    return 0.25 * CAstroConstants::BoltzmannK() * horizonAreaM2 / ( lp * lp );
}

/*-------------------------------------------------------------------------*/

Float64
CBlackHolePhysics::ComputeEddingtonLuminosityW( Float64 massKg )
{
    if ( massKg <= 0.0 ) return 0.0;
    const Float64 G = CAstroConstants::G();
    const Float64 mp = CQuantumConstants::ProtonMassKg();
    const Float64 c = CAstroConstants::SpeedOfLight();
    const Float64 sigmaT = CQuantumConstants::ThomsonCrossSectionM2();
    return ( 4.0 * CAstroConstants::Pi() * G * massKg * mp * c ) / sigmaT;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      SINGULARITY, PROPER TIME, CURVATURE & REDSHIFT                     //
//                                                                         //
//-------------------------------------------------------------------------*/

Float64
CBlackHolePhysics::ComputeProperTimeToSingularityFromHorizon( Float64 massKg )
{
    if ( massKg <= 0.0 ) return 0.0;
    const Float64 c = CAstroConstants::SpeedOfLight();
    return ( CAstroConstants::Pi() * CAstroConstants::G() * massKg ) / ( c * c * c );
}

/*-------------------------------------------------------------------------*/

Float64
CBlackHolePhysics::ComputeRadialFreeFallProperTime( Float64 massKg, Float64 rStartM, Float64 rEndM )
{
    if ( massKg <= 0.0 || rStartM <= rEndM || rStartM <= 0.0 ) return 0.0;
    if ( rEndM < 0.0 ) rEndM = 0.0;
    const Float64 rs = 2.0 * ComputeGravitationalRadiusM( massKg );
    const Float64 c = CAstroConstants::SpeedOfLight();
    const Float64 x = rEndM / rStartM;
    /* Dropped from rest at rStartM: tau = sqrt(r0^3 / (rs * c^2)) * (acos(sqrt(x)) + sqrt(x*(1-x))) */
    const Float64 pref = sqrt( ( rStartM * rStartM * rStartM ) / ( rs * c * c ) );
    const Float64 sx = sqrt( x );
    return pref * ( acos( sx ) + sqrt( x * ( 1.0 - x ) ) );
}

/*-------------------------------------------------------------------------*/

Float64
CBlackHolePhysics::ComputeKretschmannScalar( Float64 massKg, Float64 radiusM )
{
    if ( massKg <= 0.0 || radiusM <= 0.0 ) return 0.0;
    const Float64 rs = 2.0 * ComputeGravitationalRadiusM( massKg );
    const Float64 r3 = radiusM * radiusM * radiusM;
    return ( 12.0 * rs * rs ) / ( r3 * r3 );
}

/*-------------------------------------------------------------------------*/

Float64
CBlackHolePhysics::ComputeGravitationalRedshiftZ( Float64 massKg, Float64 emitterRadiusM )
{
    const Float64 rs = 2.0 * ComputeGravitationalRadiusM( massKg );
    if ( emitterRadiusM <= rs ) return 0.0;
    return ( 1.0 / sqrt( 1.0 - rs / emitterRadiusM ) ) - 1.0;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      EFFECTIVE POTENTIAL, LENSING & PRECESSION                          //
//                                                                         //
//-------------------------------------------------------------------------*/

Float64
CBlackHolePhysics::ComputeSchwarzschildEffectivePotential( Float64 massKg, Float64 radiusM, Float64 specificAngularMomentumL, bool isNull )
{
    if ( massKg <= 0.0 || radiusM <= 0.0 ) return 0.0;
    const Float64 rs = 2.0 * ComputeGravitationalRadiusM( massKg );
    const Float64 c = CAstroConstants::SpeedOfLight();
    const Float64 metric = 1.0 - rs / radiusM;
    const Float64 angTerm = ( specificAngularMomentumL * specificAngularMomentumL ) / ( radiusM * radiusM );
    if ( isNull )
        return metric * angTerm;
    return metric * ( c * c + angTerm );
}

/*-------------------------------------------------------------------------*/

Float64
CBlackHolePhysics::ComputeBlackHoleShadowRadiusM( Float64 massKg )
{
    if ( massKg <= 0.0 ) return 0.0;
    return 1.5 * sqrt( 3.0 ) * ( 2.0 * ComputeGravitationalRadiusM( massKg ) );
}

/*-------------------------------------------------------------------------*/

Float64
CBlackHolePhysics::ComputeWeakGravitationalDeflectionRad( Float64 massKg, Float64 impactParamM )
{
    if ( massKg <= 0.0 || impactParamM <= 0.0 ) return 0.0;
    return ( 4.0 * ComputeGravitationalRadiusM( massKg ) ) / impactParamM;
}

/*-------------------------------------------------------------------------*/

Float64
CBlackHolePhysics::ComputeEinsteinRingAngleRad( Float64 lensMassKg, Float64 dLensM, Float64 dSourceM, Float64 dLensSourceM )
{
    if ( lensMassKg <= 0.0 || dLensM <= 0.0 || dSourceM <= 0.0 || dLensSourceM <= 0.0 ) return 0.0;
    return sqrt( 4.0 * ComputeGravitationalRadiusM( lensMassKg ) * dLensSourceM / ( dLensM * dSourceM ) );
}

/*-------------------------------------------------------------------------*/

Float64
CBlackHolePhysics::ComputePerihelionPrecessionRadPerOrbit( Float64 massKg, Float64 semiMajorAxisM, Float64 eccentricity )
{
    if ( massKg <= 0.0 || semiMajorAxisM <= 0.0 || eccentricity < 0.0 || eccentricity >= 1.0 ) return 0.0;
    return ( 6.0 * CAstroConstants::Pi() * ComputeGravitationalRadiusM( massKg ) ) / ( semiMajorAxisM * ( 1.0 - eccentricity * eccentricity ) );
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      GRAVITATIONAL WAVES                                                //
//                                                                         //
//-------------------------------------------------------------------------*/

Float64
CBlackHolePhysics::ComputeChirpMassKg( Float64 m1Kg, Float64 m2Kg )
{
    if ( m1Kg <= 0.0 || m2Kg <= 0.0 ) return 0.0;
    const Float64 num = pow( m1Kg * m2Kg, 0.6 );
    const Float64 den = pow( m1Kg + m2Kg, 0.2 );
    return num / den;
}

/*-------------------------------------------------------------------------*/

Float64
CBlackHolePhysics::ComputeGravitationalWavePowerW( Float64 m1Kg, Float64 m2Kg, Float64 separationM )
{
    if ( m1Kg <= 0.0 || m2Kg <= 0.0 || separationM <= 0.0 ) return 0.0;
    const Float64 G = CAstroConstants::G();
    const Float64 c = CAstroConstants::SpeedOfLight();
    const Float64 g4 = G * G * G * G;
    const Float64 c5 = c * c * c * c * c;
    const Float64 r5 = separationM * separationM * separationM * separationM * separationM;
    return ( 32.0 / 5.0 ) * ( g4 / c5 ) * ( m1Kg * m1Kg * m2Kg * m2Kg * ( m1Kg + m2Kg ) ) / r5;
}

/*-------------------------------------------------------------------------*/

Float64
CBlackHolePhysics::ComputeBinaryInspiralCoalescenceTimeS( Float64 m1Kg, Float64 m2Kg, Float64 initialSeparationM )
{
    if ( m1Kg <= 0.0 || m2Kg <= 0.0 || initialSeparationM <= 0.0 ) return 0.0;
    const Float64 G = CAstroConstants::G();
    const Float64 c = CAstroConstants::SpeedOfLight();
    const Float64 g3 = G * G * G;
    const Float64 c5 = c * c * c * c * c;
    const Float64 r4 = initialSeparationM * initialSeparationM * initialSeparationM * initialSeparationM;
    return ( 5.0 / 256.0 ) * ( c5 * r4 ) / ( g3 * m1Kg * m2Kg * ( m1Kg + m2Kg ) );
}

/*-------------------------------------------------------------------------*/

Float64
CBlackHolePhysics::ComputeGravitationalWaveStrainAmplitude( Float64 chirpMassKg, Float64 gwFreqHz, Float64 distanceM )
{
    if ( chirpMassKg <= 0.0 || gwFreqHz <= 0.0 || distanceM <= 0.0 ) return 0.0;
    const Float64 G = CAstroConstants::G();
    const Float64 c = CAstroConstants::SpeedOfLight();
    const Float64 gmOverC3 = ( G * chirpMassKg ) / ( c * c * c );
    return ( 4.0 * G * chirpMassKg / ( c * c * distanceM ) ) * pow( CAstroConstants::Pi() * gwFreqHz * gmOverC3, 2.0 / 3.0 );
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      EQUATORIAL SCHWARZSCHILD GEODESIC PROPAGATOR                       //
//                                                                         //
//-------------------------------------------------------------------------*/

void
CBlackHolePhysics::PropagateSchwarzschildGeodesic( SSchwarzschildGeodesicState& state, Float64 massKg, Float64 dLambda, UInt32 steps )
{
    if ( massKg <= 0.0 || steps == 0U || state.captured )
        return;

    const Float64 rs = 2.0 * ComputeGravitationalRadiusM( massKg );
    const Float64 rCap = rs * 1.0001;

    for ( UInt32 s = 0U; s < steps; ++s )
    {
        if ( state.r <= rCap )
        {
            state.captured = true;
            return;
        }

        Float64 k1r, k1p, k1pr;
        Float64 k2r, k2p, k2pr;
        Float64 k3r, k3p, k3pr;
        Float64 k4r, k4p, k4pr;

        CBlackHoleHelpers::GeodesicDeriv( state.r, state.pr, state.angularMomentumL, rs, state.isNull, k1r, k1p, k1pr );
        CBlackHoleHelpers::GeodesicDeriv( state.r + 0.5 * dLambda * k1r, state.pr + 0.5 * dLambda * k1pr, state.angularMomentumL, rs, state.isNull, k2r, k2p, k2pr );
        CBlackHoleHelpers::GeodesicDeriv( state.r + 0.5 * dLambda * k2r, state.pr + 0.5 * dLambda * k2pr, state.angularMomentumL, rs, state.isNull, k3r, k3p, k3pr );
        CBlackHoleHelpers::GeodesicDeriv( state.r + dLambda * k3r, state.pr + dLambda * k3pr, state.angularMomentumL, rs, state.isNull, k4r, k4p, k4pr );

        state.r   += ( dLambda / 6.0 ) * ( k1r  + 2.0 * k2r  + 2.0 * k3r  + k4r );
        state.phi += ( dLambda / 6.0 ) * ( k1p  + 2.0 * k2p  + 2.0 * k3p  + k4p );
        state.pr  += ( dLambda / 6.0 ) * ( k1pr + 2.0 * k2pr + 2.0 * k3pr + k4pr );

        if ( state.r <= rCap )
        {
            state.captured = true;
            return;
        }
    }
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace PHYSICS */
}  /* namespace GUCEF */
