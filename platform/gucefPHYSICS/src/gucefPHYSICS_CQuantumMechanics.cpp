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

#include "gucefPHYSICS_CQuantumMechanics.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace PHYSICS {

/*-------------------------------------------------------------------------//
//                                                                         //
//      INTERNAL COMPLEX HELPERS                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

class CQuantumComplexHelper
{
    public:

    // GUCEF_STRUCT_JUSTIFIED: local complex scalar for tridiagonal Thomas solver
    struct SComplex
    {
        Float64 re;
        Float64 im;
        SComplex( void ) : re( 0.0 ), im( 0.0 ) {}
        SComplex( Float64 r, Float64 i ) : re( r ), im( i ) {}
    };

    static SComplex Add( const SComplex& a, const SComplex& b ) { return SComplex( a.re + b.re, a.im + b.im ); }
    static SComplex Sub( const SComplex& a, const SComplex& b ) { return SComplex( a.re - b.re, a.im - b.im ); }
    static SComplex Mul( const SComplex& a, const SComplex& b ) { return SComplex( a.re * b.re - a.im * b.im, a.re * b.im + a.im * b.re ); }
    static SComplex Div( const SComplex& a, const SComplex& b )
    {
        const Float64 denom = b.re * b.re + b.im * b.im;
        if ( denom <= 0.0 ) return SComplex( 0.0, 0.0 );
        return SComplex( ( a.re * b.re + a.im * b.im ) / denom, ( a.im * b.re - a.re * b.im ) / denom );
    }
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      RELATIVISTIC KINEMATICS                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

Float64
CQuantumMechanics::ComputeRestEnergyJ( Float64 massKg )
{
    if ( massKg <= 0.0 ) return 0.0;
    const Float64 c = CAstroConstants::SpeedOfLight();
    return massKg * c * c;
}

/*-------------------------------------------------------------------------*/

Float64
CQuantumMechanics::ComputeTotalEnergyFromMomentum( Float64 massKg, Float64 momentumNs )
{
    const Float64 c = CAstroConstants::SpeedOfLight();
    const Float64 e0 = ( massKg > 0.0 ) ? ( massKg * c * c ) : 0.0;
    const Float64 pc = momentumNs * c;
    return sqrt( e0 * e0 + pc * pc );
}

/*-------------------------------------------------------------------------*/

Float64
CQuantumMechanics::ComputeKineticEnergy( Float64 massKg, Float64 speedMS )
{
    if ( massKg <= 0.0 ) return 0.0;
    const Float64 c = CAstroConstants::SpeedOfLight();
    const Float64 beta = fabs( speedMS ) / c;
    if ( beta >= 1.0 ) return 0.0;
    const Float64 gamma = 1.0 / sqrt( 1.0 - beta * beta );
    return ( gamma - 1.0 ) * massKg * c * c;
}

/*-------------------------------------------------------------------------*/

Float64
CQuantumMechanics::ComputeSpeedFromKineticEnergy( Float64 massKg, Float64 kineticEnergyJ )
{
    const Float64 c = CAstroConstants::SpeedOfLight();
    if ( kineticEnergyJ <= 0.0 ) return 0.0;
    if ( massKg <= 0.0 ) return c;
    const Float64 e0 = massKg * c * c;
    const Float64 gamma = 1.0 + kineticEnergyJ / e0;
    const Float64 invG2 = 1.0 / ( gamma * gamma );
    return c * sqrt( ( invG2 < 1.0 ) ? ( 1.0 - invG2 ) : 0.0 );
}

/*-------------------------------------------------------------------------*/

Float64
CQuantumMechanics::ComputeMomentumFromKineticEnergy( Float64 massKg, Float64 kineticEnergyJ )
{
    const Float64 c = CAstroConstants::SpeedOfLight();
    if ( kineticEnergyJ <= 0.0 ) return 0.0;
    if ( massKg <= 0.0 ) return kineticEnergyJ / c;
    const Float64 e0 = massKg * c * c;
    return sqrt( kineticEnergyJ * ( kineticEnergyJ + 2.0 * e0 ) ) / c;
}

/*-------------------------------------------------------------------------*/

SRelativisticKinematics
CQuantumMechanics::ComputeRelativisticKinematics( Float64 massKg, Float64 kineticEnergyJ )
{
    SRelativisticKinematics k;
    const Float64 c = CAstroConstants::SpeedOfLight();
    k.kineticEnergyJ = ( kineticEnergyJ > 0.0 ) ? kineticEnergyJ : 0.0;
    k.restEnergyJ = ComputeRestEnergyJ( massKg );
    k.totalEnergyJ = k.restEnergyJ + k.kineticEnergyJ;
    if ( k.restEnergyJ > 0.0 )
    {
        k.gamma = k.totalEnergyJ / k.restEnergyJ;
        const Float64 invG2 = 1.0 / ( k.gamma * k.gamma );
        k.beta = sqrt( ( invG2 < 1.0 ) ? ( 1.0 - invG2 ) : 0.0 );
    }
    else if ( k.kineticEnergyJ > 0.0 )
    {
        k.gamma = 0.0;
        k.beta = 1.0;
    }
    k.momentumNs = ComputeMomentumFromKineticEnergy( massKg, k.kineticEnergyJ );
    k.deBroglieWavelengthM = ComputeDeBroglieWavelength( k.momentumNs );
    return k;
}

/*-------------------------------------------------------------------------*/

Float64
CQuantumMechanics::ComputeInvariantMass( Float64 totalEnergyJ, const TVec3& totalMomentumNs )
{
    const Float64 c = CAstroConstants::SpeedOfLight();
    const Float64 pSq = totalMomentumNs.x * totalMomentumNs.x +
                        totalMomentumNs.y * totalMomentumNs.y +
                        totalMomentumNs.z * totalMomentumNs.z;
    const Float64 m2c4 = totalEnergyJ * totalEnergyJ - pSq * c * c;
    if ( m2c4 <= 0.0 ) return 0.0;
    return sqrt( m2c4 ) / ( c * c );
}

/*-------------------------------------------------------------------------*/

Float64
CQuantumMechanics::ComputeMandelstamS( Float64 e1J, const TVec3& p1Ns, Float64 e2J, const TVec3& p2Ns )
{
    const Float64 c = CAstroConstants::SpeedOfLight();
    const Float64 eSum = e1J + e2J;
    const Float64 px = p1Ns.x + p2Ns.x;
    const Float64 py = p1Ns.y + p2Ns.y;
    const Float64 pz = p1Ns.z + p2Ns.z;
    return eSum * eSum - ( px * px + py * py + pz * pz ) * c * c;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      WAVE-PARTICLE DUALITY & SCATTERING                                 //
//                                                                         //
//-------------------------------------------------------------------------*/

Float64
CQuantumMechanics::ComputeDeBroglieWavelength( Float64 momentumNs )
{
    if ( momentumNs <= 0.0 ) return 0.0;
    return CAstroConstants::PlanckH() / momentumNs;
}

/*-------------------------------------------------------------------------*/

Float64
CQuantumMechanics::ComputeDeBroglieWavelengthFromKE( Float64 massKg, Float64 kineticEnergyJ )
{
    return ComputeDeBroglieWavelength( ComputeMomentumFromKineticEnergy( massKg, kineticEnergyJ ) );
}

/*-------------------------------------------------------------------------*/

Float64
CQuantumMechanics::ComputePhotonEnergyJ( Float64 wavelengthM )
{
    if ( wavelengthM <= 0.0 ) return 0.0;
    return ( CAstroConstants::PlanckH() * CAstroConstants::SpeedOfLight() ) / wavelengthM;
}

/*-------------------------------------------------------------------------*/

Float64
CQuantumMechanics::ComputePhotonWavelengthFromEnergyJ( Float64 energyJ )
{
    if ( energyJ <= 0.0 ) return 0.0;
    return ( CAstroConstants::PlanckH() * CAstroConstants::SpeedOfLight() ) / energyJ;
}

/*-------------------------------------------------------------------------*/

Float64
CQuantumMechanics::ComputePhotonMomentum( Float64 wavelengthM )
{
    if ( wavelengthM <= 0.0 ) return 0.0;
    return CAstroConstants::PlanckH() / wavelengthM;
}

/*-------------------------------------------------------------------------*/

Float64
CQuantumMechanics::ComputePhotoelectricMaxKE( Float64 photonWavelengthM, Float64 workFunctionJ )
{
    const Float64 ePhoton = ComputePhotonEnergyJ( photonWavelengthM );
    return ( ePhoton > workFunctionJ ) ? ( ePhoton - workFunctionJ ) : 0.0;
}

/*-------------------------------------------------------------------------*/

Float64
CQuantumMechanics::ComputeComptonWavelength( Float64 massKg )
{
    if ( massKg <= 0.0 ) return 0.0;
    return CAstroConstants::PlanckH() / ( massKg * CAstroConstants::SpeedOfLight() );
}

/*-------------------------------------------------------------------------*/

Float64
CQuantumMechanics::ComputeComptonScatteredWavelength( Float64 incidentWavelengthM, Float64 scatterAngleRad, Float64 targetMassKg )
{
    if ( incidentWavelengthM <= 0.0 || targetMassKg <= 0.0 ) return 0.0;
    return incidentWavelengthM + ComputeComptonWavelength( targetMassKg ) * ( 1.0 - cos( scatterAngleRad ) );
}

/*-------------------------------------------------------------------------*/

Float64
CQuantumMechanics::ComputeKleinNishinaDiffCrossSection( Float64 incidentPhotonEnergyMeV, Float64 scatterAngleRad )
{
    if ( incidentPhotonEnergyMeV <= 0.0 ) return 0.0;
    const Float64 r0 = CQuantumConstants::ClassicalElectronRadiusM();
    const Float64 alpha = incidentPhotonEnergyMeV / CQuantumConstants::ElectronRestEnergyMeV();
    const Float64 cosT = cos( scatterAngleRad );
    const Float64 sinT = sin( scatterAngleRad );
    const Float64 ratio = 1.0 / ( 1.0 + alpha * ( 1.0 - cosT ) );
    return 0.5 * r0 * r0 * ratio * ratio * ( ratio + 1.0 / ratio - sinT * sinT );
}

/*-------------------------------------------------------------------------*/

Float64
CQuantumMechanics::ComputeHeisenbergMinMomentumUncertainty( Float64 deltaXM )
{
    if ( deltaXM <= 0.0 ) return 0.0;
    return 0.5 * CQuantumConstants::ReducedPlanckHBar() / deltaXM;
}

/*-------------------------------------------------------------------------*/

Float64
CQuantumMechanics::ComputeHeisenbergMinEnergyUncertainty( Float64 deltaTS )
{
    if ( deltaTS <= 0.0 ) return 0.0;
    return 0.5 * CQuantumConstants::ReducedPlanckHBar() / deltaTS;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      ATOMIC ELECTRON ENERGIES & SPECTROSCOPY                            //
//                                                                         //
//-------------------------------------------------------------------------*/

Float64
CQuantumMechanics::ComputeReducedMass( Float64 m1Kg, Float64 m2Kg )
{
    if ( m1Kg <= 0.0 || m2Kg <= 0.0 ) return 0.0;
    return ( m1Kg * m2Kg ) / ( m1Kg + m2Kg );
}

/*-------------------------------------------------------------------------*/

Float64
CQuantumMechanics::ComputeHydrogenicEnergyEV( UInt32 atomicNumberZ, UInt32 principalN, Float64 nuclearMassKg )
{
    if ( atomicNumberZ == 0U || principalN == 0U ) return 0.0;
    const Float64 z = static_cast< Float64 >( atomicNumberZ );
    const Float64 n = static_cast< Float64 >( principalN );
    Float64 massFactor = 1.0;
    if ( nuclearMassKg > 0.0 )
    {
        massFactor = ComputeReducedMass( CQuantumConstants::ElectronMassKg(), nuclearMassKg ) / CQuantumConstants::ElectronMassKg();
    }
    return -CQuantumConstants::RydbergEnergyEV() * massFactor * ( z * z ) / ( n * n );
}

/*-------------------------------------------------------------------------*/

Float64
CQuantumMechanics::ComputeHydrogenicRadiusM( UInt32 atomicNumberZ, UInt32 principalN )
{
    if ( atomicNumberZ == 0U || principalN == 0U ) return 0.0;
    const Float64 z = static_cast< Float64 >( atomicNumberZ );
    const Float64 n = static_cast< Float64 >( principalN );
    return CQuantumConstants::BohrRadiusM() * ( n * n ) / z;
}

/*-------------------------------------------------------------------------*/

Float64
CQuantumMechanics::ComputeRydbergTransitionEnergyEV( UInt32 atomicNumberZ, UInt32 nInitial, UInt32 nFinal, Float64 nuclearMassKg )
{
    return ComputeHydrogenicEnergyEV( atomicNumberZ, nFinal, nuclearMassKg ) -
           ComputeHydrogenicEnergyEV( atomicNumberZ, nInitial, nuclearMassKg );
}

/*-------------------------------------------------------------------------*/

Float64
CQuantumMechanics::ComputeRydbergTransitionWavelengthM( UInt32 atomicNumberZ, UInt32 nInitial, UInt32 nFinal, Float64 nuclearMassKg )
{
    const Float64 dE = fabs( ComputeRydbergTransitionEnergyEV( atomicNumberZ, nInitial, nFinal, nuclearMassKg ) );
    if ( dE <= 0.0 ) return 0.0;
    return ComputePhotonWavelengthFromEnergyJ( CQuantumConstants::ElectronVoltToJoule( dE ) );
}

/*-------------------------------------------------------------------------*/

Float64
CQuantumMechanics::ComputeFineStructureShiftEV( UInt32 atomicNumberZ, UInt32 principalN, Float64 totalJ )
{
    if ( atomicNumberZ == 0U || principalN == 0U ) return 0.0;
    const Float64 eN = ComputeHydrogenicEnergyEV( atomicNumberZ, principalN );
    const Float64 zAlpha = static_cast< Float64 >( atomicNumberZ ) * CQuantumConstants::FineStructureAlpha();
    const Float64 n = static_cast< Float64 >( principalN );
    return ( -eN ) * ( zAlpha * zAlpha ) / ( n * n ) * ( 0.75 - n / ( totalJ + 0.5 ) );
}

/*-------------------------------------------------------------------------*/

Float64
CQuantumMechanics::ComputeLandeGFactor( Float64 orbitalL, Float64 spinS, Float64 totalJ )
{
    if ( totalJ <= 0.0 ) return 0.0;
    const Float64 jj = totalJ * ( totalJ + 1.0 );
    const Float64 ss = spinS * ( spinS + 1.0 );
    const Float64 ll = orbitalL * ( orbitalL + 1.0 );
    return 1.0 + ( jj + ss - ll ) / ( 2.0 * jj );
}

/*-------------------------------------------------------------------------*/

Float64
CQuantumMechanics::ComputeZeemanSplittingEV( Float64 magneticFieldT, Float64 landeG, Float64 deltaMj )
{
    return CQuantumConstants::JouleToElectronVolt( CQuantumConstants::BohrMagnetonJT() * magneticFieldT * landeG * deltaMj );
}

/*-------------------------------------------------------------------------*/

Float64
CQuantumMechanics::ComputeMoseleyKAlphaEnergyEV( UInt32 atomicNumberZ )
{
    if ( atomicNumberZ <= 1U ) return 0.0;
    const Float64 zEff = static_cast< Float64 >( atomicNumberZ ) - 1.0;
    return 0.75 * CQuantumConstants::RydbergEnergyEV() * zEff * zEff;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      WAVEFUNCTIONS, TUNNELING & CONDENSED MATTER                        //
//                                                                         //
//-------------------------------------------------------------------------*/

Float64
CQuantumMechanics::ComputeParticleInBoxEnergyJ( Float64 massKg, Float64 boxLengthM, UInt32 n )
{
    if ( massKg <= 0.0 || boxLengthM <= 0.0 || n == 0U ) return 0.0;
    const Float64 h = CAstroConstants::PlanckH();
    const Float64 nf = static_cast< Float64 >( n );
    return ( nf * nf * h * h ) / ( 8.0 * massKg * boxLengthM * boxLengthM );
}

/*-------------------------------------------------------------------------*/

Float64
CQuantumMechanics::ComputeParticleInBoxWavefunction( Float64 xM, Float64 boxLengthM, UInt32 n )
{
    if ( boxLengthM <= 0.0 || n == 0U || xM < 0.0 || xM > boxLengthM ) return 0.0;
    return sqrt( 2.0 / boxLengthM ) * sin( static_cast< Float64 >( n ) * CAstroConstants::Pi() * xM / boxLengthM );
}

/*-------------------------------------------------------------------------*/

Float64
CQuantumMechanics::ComputeHarmonicOscillatorEnergyJ( Float64 angularFreqRadS, UInt32 n )
{
    if ( angularFreqRadS <= 0.0 ) return 0.0;
    return CQuantumConstants::ReducedPlanckHBar() * angularFreqRadS * ( static_cast< Float64 >( n ) + 0.5 );
}

/*-------------------------------------------------------------------------*/

Float64
CQuantumMechanics::ComputeHydrogen1SProbabilityDensity( Float64 rM, UInt32 atomicNumberZ )
{
    if ( rM < 0.0 || atomicNumberZ == 0U ) return 0.0;
    const Float64 a = CQuantumConstants::BohrRadiusM() / static_cast< Float64 >( atomicNumberZ );
    const Float64 pref = 1.0 / ( CAstroConstants::Pi() * a * a * a );
    return pref * exp( -2.0 * rM / a );
}

/*-------------------------------------------------------------------------*/

Float64
CQuantumMechanics::ComputeHydrogen1SRadialProbabilityDensity( Float64 rM, UInt32 atomicNumberZ )
{
    if ( rM < 0.0 || atomicNumberZ == 0U ) return 0.0;
    return 4.0 * CAstroConstants::Pi() * rM * rM * ComputeHydrogen1SProbabilityDensity( rM, atomicNumberZ );
}

/*-------------------------------------------------------------------------*/

Float64
CQuantumMechanics::ComputeRectangularBarrierTunnelingProb( Float64 massKg, Float64 particleEnergyJ, Float64 barrierHeightJ, Float64 barrierWidthM )
{
    if ( massKg <= 0.0 || particleEnergyJ <= 0.0 || barrierHeightJ <= 0.0 || barrierWidthM <= 0.0 )
        return 0.0;

    const Float64 hbar = CQuantumConstants::ReducedPlanckHBar();
    if ( particleEnergyJ < barrierHeightJ )
    {
        /* Exact rectangular barrier transmission T = 1 / (1 + V0^2 * sinh^2(kappa*L) / (4*E*(V0-E))) */
        const Float64 kappa = sqrt( 2.0 * massKg * ( barrierHeightJ - particleEnergyJ ) ) / hbar;
        const Float64 kL = kappa * barrierWidthM;
        if ( kL > 350.0 )
            return 0.0;
        const Float64 sh = sinh( kL );
        const Float64 term = ( barrierHeightJ * barrierHeightJ * sh * sh ) / ( 4.0 * particleEnergyJ * ( barrierHeightJ - particleEnergyJ ) );
        return 1.0 / ( 1.0 + term );
    }
    if ( particleEnergyJ > barrierHeightJ )
    {
        const Float64 k2 = sqrt( 2.0 * massKg * ( particleEnergyJ - barrierHeightJ ) ) / hbar;
        const Float64 s = sin( k2 * barrierWidthM );
        const Float64 term = ( barrierHeightJ * barrierHeightJ * s * s ) / ( 4.0 * particleEnergyJ * ( particleEnergyJ - barrierHeightJ ) );
        return 1.0 / ( 1.0 + term );
    }
    /* E == V0 limit */
    const Float64 term = ( massKg * barrierHeightJ * barrierWidthM * barrierWidthM ) / ( 2.0 * hbar * hbar );
    return 1.0 / ( 1.0 + term );
}

/*-------------------------------------------------------------------------*/

Float64
CQuantumMechanics::ComputeFermiEnergyJ( Float64 numberDensityM3, Float64 massKg )
{
    if ( numberDensityM3 <= 0.0 || massKg <= 0.0 ) return 0.0;
    const Float64 hbar = CQuantumConstants::ReducedPlanckHBar();
    const Float64 kF3 = 3.0 * CAstroConstants::Pi() * CAstroConstants::Pi() * numberDensityM3;
    const Float64 kF2 = pow( kF3, 2.0 / 3.0 );
    return ( hbar * hbar * kF2 ) / ( 2.0 * massKg );
}

/*-------------------------------------------------------------------------*/

Float64
CQuantumMechanics::ComputeFermiVelocityMS( Float64 fermiEnergyJ, Float64 massKg )
{
    if ( fermiEnergyJ <= 0.0 || massKg <= 0.0 ) return 0.0;
    return sqrt( 2.0 * fermiEnergyJ / massKg );
}

/*-------------------------------------------------------------------------*/

Float64
CQuantumMechanics::ComputeFermiTemperatureK( Float64 fermiEnergyJ )
{
    if ( fermiEnergyJ <= 0.0 ) return 0.0;
    return fermiEnergyJ / CAstroConstants::BoltzmannK();
}

/*-------------------------------------------------------------------------*/

Float64
CQuantumMechanics::ComputeBoseEinsteinCondensationTempK( Float64 numberDensityM3, Float64 massKg )
{
    if ( numberDensityM3 <= 0.0 || massKg <= 0.0 ) return 0.0;
    const Float64 zeta32 = 2.612375348685488;
    const Float64 h = CAstroConstants::PlanckH();
    const Float64 kB = CAstroConstants::BoltzmannK();
    const Float64 pref = ( h * h ) / ( 2.0 * CAstroConstants::Pi() * massKg * kB );
    return pref * pow( numberDensityM3 / zeta32, 2.0 / 3.0 );
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      QUBITS, BLOCH SPHERE, RABI & 1D CRANK-NICOLSON TDSE                //
//                                                                         //
//-------------------------------------------------------------------------*/

void
CQuantumMechanics::NormalizeQubit( SQubitState& state )
{
    const Float64 normSq = state.alphaRe * state.alphaRe + state.alphaIm * state.alphaIm +
                           state.betaRe * state.betaRe + state.betaIm * state.betaIm;
    if ( normSq <= 0.0 )
    {
        state = SQubitState();
        return;
    }
    const Float64 invNorm = 1.0 / sqrt( normSq );
    state.alphaRe *= invNorm;
    state.alphaIm *= invNorm;
    state.betaRe *= invNorm;
    state.betaIm *= invNorm;
}

/*-------------------------------------------------------------------------*/

void
CQuantumMechanics::ComputeQubitProbabilities( const SQubitState& state, Float64& outP0, Float64& outP1 )
{
    outP0 = state.alphaRe * state.alphaRe + state.alphaIm * state.alphaIm;
    outP1 = state.betaRe * state.betaRe + state.betaIm * state.betaIm;
}

/*-------------------------------------------------------------------------*/

CQuantumMechanics::TVec3
CQuantumMechanics::ComputeBlochVector( const SQubitState& state )
{
    /* x = 2 Re(a* b), y = 2 Im(a* b), z = |a|^2 - |b|^2 */
    const Float64 x = 2.0 * ( state.alphaRe * state.betaRe + state.alphaIm * state.betaIm );
    const Float64 y = 2.0 * ( state.alphaRe * state.betaIm - state.alphaIm * state.betaRe );
    const Float64 z = ( state.alphaRe * state.alphaRe + state.alphaIm * state.alphaIm ) -
                      ( state.betaRe * state.betaRe + state.betaIm * state.betaIm );
    return TVec3( x, y, z );
}

/*-------------------------------------------------------------------------*/

void
CQuantumMechanics::ApplyQubitGate( SQubitState& s, TQubitGate gate )
{
    const Float64 aRe = s.alphaRe;
    const Float64 aIm = s.alphaIm;
    const Float64 bRe = s.betaRe;
    const Float64 bIm = s.betaIm;

    switch ( gate )
    {
        case QUBITGATE_HADAMARD:
        {
            const Float64 invSqrt2 = 0.70710678118654752440;
            s.alphaRe = invSqrt2 * ( aRe + bRe );
            s.alphaIm = invSqrt2 * ( aIm + bIm );
            s.betaRe  = invSqrt2 * ( aRe - bRe );
            s.betaIm  = invSqrt2 * ( aIm - bIm );
            break;
        }
        case QUBITGATE_PAULI_X:
            s.alphaRe = bRe; s.alphaIm = bIm;
            s.betaRe  = aRe; s.betaIm  = aIm;
            break;
        case QUBITGATE_PAULI_Y:
            /* [0, -i; i, 0] */
            s.alphaRe = bIm;  s.alphaIm = -bRe;
            s.betaRe  = -aIm; s.betaIm  = aRe;
            break;
        case QUBITGATE_PAULI_Z:
            s.betaRe = -bRe; s.betaIm = -bIm;
            break;
        case QUBITGATE_PHASE_S:
            /* diag(1, i) */
            s.betaRe = -bIm; s.betaIm = bRe;
            break;
        case QUBITGATE_T_GATE:
        {
            /* diag(1, e^(i pi/4)) */
            const Float64 invSqrt2 = 0.70710678118654752440;
            s.betaRe = invSqrt2 * ( bRe - bIm );
            s.betaIm = invSqrt2 * ( bRe + bIm );
            break;
        }
        default:
            break;
    }
}

/*-------------------------------------------------------------------------*/

void
CQuantumMechanics::ApplyQubitRotationX( SQubitState& s, Float64 thetaRad )
{
    const Float64 c = cos( 0.5 * thetaRad );
    const Float64 sn = sin( 0.5 * thetaRad );
    const Float64 aRe = s.alphaRe, aIm = s.alphaIm, bRe = s.betaRe, bIm = s.betaIm;
    s.alphaRe = c * aRe + sn * bIm;
    s.alphaIm = c * aIm - sn * bRe;
    s.betaRe  = c * bRe + sn * aIm;
    s.betaIm  = c * bIm - sn * aRe;
}

/*-------------------------------------------------------------------------*/

void
CQuantumMechanics::ApplyQubitRotationY( SQubitState& s, Float64 thetaRad )
{
    const Float64 c = cos( 0.5 * thetaRad );
    const Float64 sn = sin( 0.5 * thetaRad );
    const Float64 aRe = s.alphaRe, aIm = s.alphaIm, bRe = s.betaRe, bIm = s.betaIm;
    s.alphaRe = c * aRe - sn * bRe;
    s.alphaIm = c * aIm - sn * bIm;
    s.betaRe  = sn * aRe + c * bRe;
    s.betaIm  = sn * aIm + c * bIm;
}

/*-------------------------------------------------------------------------*/

void
CQuantumMechanics::ApplyQubitRotationZ( SQubitState& s, Float64 thetaRad )
{
    const Float64 c = cos( 0.5 * thetaRad );
    const Float64 sn = sin( 0.5 * thetaRad );
    const Float64 aRe = s.alphaRe, aIm = s.alphaIm, bRe = s.betaRe, bIm = s.betaIm;
    s.alphaRe = c * aRe + sn * aIm;
    s.alphaIm = c * aIm - sn * aRe;
    s.betaRe  = c * bRe - sn * bIm;
    s.betaIm  = c * bIm + sn * bRe;
}

/*-------------------------------------------------------------------------*/

void
CQuantumMechanics::EvolveTwoLevelRabi( SQubitState& s, Float64 rabiFreqRadS, Float64 detuningRadS, Float64 dtSeconds )
{
    /* U = exp(-i * (delta * Z + Omega * X) * dt / 2) */
    const Float64 omegaEff = sqrt( rabiFreqRadS * rabiFreqRadS + detuningRadS * detuningRadS );
    if ( omegaEff <= 1e-18 || fabs( dtSeconds ) <= 0.0 )
        return;

    const Float64 halfArg = 0.5 * omegaEff * dtSeconds;
    const Float64 c = cos( halfArg );
    const Float64 sn = sin( halfArg ) / omegaEff;

    const Float64 aRe = s.alphaRe, aIm = s.alphaIm, bRe = s.betaRe, bIm = s.betaIm;
    /* U = [ c - i*sn*delta, -i*sn*Omega ; -i*sn*Omega, c + i*sn*delta ] */
    s.alphaRe = c * aRe + sn * detuningRadS * aIm + sn * rabiFreqRadS * bIm;
    s.alphaIm = c * aIm - sn * detuningRadS * aRe - sn * rabiFreqRadS * bRe;
    s.betaRe  = c * bRe - sn * detuningRadS * bIm + sn * rabiFreqRadS * aIm;
    s.betaIm  = c * bIm + sn * detuningRadS * bRe - sn * rabiFreqRadS * aRe;
}

/*-------------------------------------------------------------------------*/

bool
CQuantumMechanics::StepSchrodinger1DCrankNicolson(
    GUCEF::vector< Float64 >& psiRe,
    GUCEF::vector< Float64 >& psiIm,
    const GUCEF::vector< Float64 >& potentialJ,
    Float64 dxM,
    Float64 dtS,
    Float64 massKg )
{
    const size_t n = psiRe.size();
    if ( n < 3U || psiIm.size() != n || potentialJ.size() != n || dxM <= 0.0 || massKg <= 0.0 )
        return false;

    typedef CQuantumComplexHelper::SComplex C;
    const Float64 hbar = CQuantumConstants::ReducedPlanckHBar();
    const Float64 r = ( hbar * dtS ) / ( 4.0 * massKg * dxM * dxM ); /* off-diag imaginary coeff */
    const Float64 vScale = dtS / ( 2.0 * hbar );

    /* Interior points 1..n-2 with Dirichlet zero walls at 0 and n-1 */
    const size_t m = n - 2U;
    GUCEF::vector< C > rhs( m );
    GUCEF::vector< C > cPrime( m );
    GUCEF::vector< C > dPrime( m );

    const C offA( 0.0, -r );      /* left-hand side off-diagonal: -i*r */
    const C offB( 0.0, r );       /* right-hand side off-diagonal: +i*r */

    for ( size_t k = 0U; k < m; ++k )
    {
        const size_t idx = k + 1U;
        const Float64 diagIm = 2.0 * r + vScale * potentialJ[ idx ];
        const C rhsDiag( 1.0, -diagIm );
        const C pC( psiRe[ idx ], psiIm[ idx ] );
        const C pL( psiRe[ idx - 1U ], psiIm[ idx - 1U ] );
        const C pR( psiRe[ idx + 1U ], psiIm[ idx + 1U ] );
        rhs[ k ] = CQuantumComplexHelper::Add(
            CQuantumComplexHelper::Mul( rhsDiag, pC ),
            CQuantumComplexHelper::Mul( offB, CQuantumComplexHelper::Add( pL, pR ) ) );
    }

    /* Forward Thomas sweep */
    for ( size_t k = 0U; k < m; ++k )
    {
        const size_t idx = k + 1U;
        const C diag( 1.0, 2.0 * r + vScale * potentialJ[ idx ] );
        if ( k == 0U )
        {
            cPrime[ k ] = CQuantumComplexHelper::Div( offA, diag );
            dPrime[ k ] = CQuantumComplexHelper::Div( rhs[ k ], diag );
        }
        else
        {
            const C denom = CQuantumComplexHelper::Sub( diag, CQuantumComplexHelper::Mul( offA, cPrime[ k - 1U ] ) );
            cPrime[ k ] = CQuantumComplexHelper::Div( offA, denom );
            const C num = CQuantumComplexHelper::Sub( rhs[ k ], CQuantumComplexHelper::Mul( offA, dPrime[ k - 1U ] ) );
            dPrime[ k ] = CQuantumComplexHelper::Div( num, denom );
        }
    }

    /* Back substitution */
    GUCEF::vector< C > sol( m );
    sol[ m - 1U ] = dPrime[ m - 1U ];
    for ( Int32 k = static_cast< Int32 >( m ) - 2; k >= 0; --k )
    {
        const size_t ku = static_cast< size_t >( k );
        sol[ ku ] = CQuantumComplexHelper::Sub( dPrime[ ku ], CQuantumComplexHelper::Mul( cPrime[ ku ], sol[ ku + 1U ] ) );
    }

    psiRe[ 0 ] = 0.0; psiIm[ 0 ] = 0.0;
    psiRe[ n - 1U ] = 0.0; psiIm[ n - 1U ] = 0.0;
    for ( size_t k = 0U; k < m; ++k )
    {
        psiRe[ k + 1U ] = sol[ k ].re;
        psiIm[ k + 1U ] = sol[ k ].im;
    }
    return true;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      CHARGED-PARTICLE EM & STOPPING POWER                               //
//                                                                         //
//-------------------------------------------------------------------------*/

CQuantumMechanics::TVec3
CQuantumMechanics::ComputeLorentzForce( Float64 chargeC, const TVec3& electricFieldVm, const TVec3& velocityMS, const TVec3& magneticFieldT )
{
    const TVec3 vxb = velocityMS.Cross( magneticFieldT );
    return TVec3(
        chargeC * ( electricFieldVm.x + vxb.x ),
        chargeC * ( electricFieldVm.y + vxb.y ),
        chargeC * ( electricFieldVm.z + vxb.z ) );
}

/*-------------------------------------------------------------------------*/

Float64
CQuantumMechanics::ComputeCyclotronFrequencyRadS( Float64 chargeC, Float64 magneticFieldT, Float64 massKg, Float64 gamma )
{
    if ( massKg <= 0.0 || gamma <= 0.0 ) return 0.0;
    return fabs( chargeC * magneticFieldT ) / ( gamma * massKg );
}

/*-------------------------------------------------------------------------*/

Float64
CQuantumMechanics::ComputeLarmorRadiusM( Float64 momentumPerpNs, Float64 chargeC, Float64 magneticFieldT )
{
    const Float64 denom = fabs( chargeC * magneticFieldT );
    if ( denom <= 0.0 ) return 0.0;
    return fabs( momentumPerpNs ) / denom;
}

/*-------------------------------------------------------------------------*/

Float64
CQuantumMechanics::ComputeMagneticRigidityTm( Float64 momentumNs, Float64 chargeC )
{
    if ( fabs( chargeC ) <= 0.0 ) return 0.0;
    return fabs( momentumNs / chargeC );
}

/*-------------------------------------------------------------------------*/

Float64
CQuantumMechanics::ComputeLarmorRadiatedPowerW( Float64 chargeC, Float64 accelMS2 )
{
    const Float64 c = CAstroConstants::SpeedOfLight();
    const Float64 eps0 = CQuantumConstants::VacuumPermittivity();
    return ( chargeC * chargeC * accelMS2 * accelMS2 ) / ( 6.0 * CAstroConstants::Pi() * eps0 * c * c * c );
}

/*-------------------------------------------------------------------------*/

Float64
CQuantumMechanics::ComputeSynchrotronPowerW( Float64 chargeC, Float64 gamma, Float64 beta, Float64 bendRadiusM )
{
    if ( bendRadiusM <= 0.0 || gamma <= 0.0 ) return 0.0;
    const Float64 c = CAstroConstants::SpeedOfLight();
    const Float64 eps0 = CQuantumConstants::VacuumPermittivity();
    const Float64 g4 = gamma * gamma * gamma * gamma;
    const Float64 b4 = beta * beta * beta * beta;
    return ( chargeC * chargeC * c * b4 * g4 ) / ( 6.0 * CAstroConstants::Pi() * eps0 * bendRadiusM * bendRadiusM );
}

/*-------------------------------------------------------------------------*/

Float64
CQuantumMechanics::ComputeBetheBlochStoppingPowerJPerM(
    Float64 projChargeInE,
    Float64 beta,
    Float64 targetZ,
    Float64 targetA,
    Float64 targetDensityKgM3,
    Float64 meanExcitationEnergyEV )
{
    if ( beta <= 0.0 || beta >= 1.0 || targetZ <= 0.0 || targetA <= 0.0 || targetDensityKgM3 <= 0.0 || meanExcitationEnergyEV <= 0.0 )
        return 0.0;

    const Float64 e = CQuantumConstants::ElementaryCharge();
    const Float64 me = CQuantumConstants::ElectronMassKg();
    const Float64 c = CAstroConstants::SpeedOfLight();
    const Float64 eps0 = CQuantumConstants::VacuumPermittivity();
    const Float64 nA = CQuantumConstants::AvogadroNA();

    /* Electron number density (m^-3), targetA in g/mol => convert to kg/mol via 1e-3 */
    const Float64 nE = ( nA * targetZ * targetDensityKgM3 ) / ( targetA * 1.0e-3 );
    const Float64 beta2 = beta * beta;
    const Float64 meC2 = me * c * c;
    const Float64 iJ = CQuantumConstants::ElectronVoltToJoule( meanExcitationEnergyEV );
    const Float64 arg = ( 2.0 * meC2 * beta2 ) / ( iJ * ( 1.0 - beta2 ) );
    if ( arg <= 1.0 ) return 0.0;

    const Float64 kPref = ( 4.0 * CAstroConstants::Pi() * nE * projChargeInE * projChargeInE * e * e * e * e ) /
                          ( 4.0 * CAstroConstants::Pi() * eps0 * 4.0 * CAstroConstants::Pi() * eps0 * me * c * c * beta2 );
    const Float64 val = kPref * ( log( arg ) - beta2 );
    return ( val > 0.0 ) ? val : 0.0;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace PHYSICS */
}  /* namespace GUCEF */
