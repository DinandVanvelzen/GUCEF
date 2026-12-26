/*
 *  gucefPHYSICS_TestApp: GUCEF test application for the Physics module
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
#include <string.h>

#ifndef GUCEF_MATH_CMATHGLOBAL_H
#include "gucefMATH_CMathGlobal.h"
#define GUCEF_MATH_CMATHGLOBAL_H
#endif /* GUCEF_MATH_CMATHGLOBAL_H ? */

#ifndef GUCEF_TEST_FRAMEWORK_H
#include "gucef_test_framework.h"
#define GUCEF_TEST_FRAMEWORK_H
#endif /* GUCEF_TEST_FRAMEWORK_H ? */

#ifndef GUCEF_PHYSICS_H
#include "gucefPHYSICS.h"
#define GUCEF_PHYSICS_H
#endif /* GUCEF_PHYSICS_H ? */

#include "TestQuantumNuclearAndBlackHoles.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

using namespace GUCEF;
using namespace GUCEF::PHYSICS;

/*-------------------------------------------------------------------------//
//                                                                         //
//      HELPERS                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

class CWaveP14TestHelper
{
    public:

    static bool NearRel( Float64 a, Float64 b, Float64 relTol )
    {
        const Float64 scale = fabs( a ) + fabs( b ) + 1.0;
        return fabs( a - b ) <= relTol * scale;
    }

    static bool NearAbs( Float64 a, Float64 b, Float64 absTol )
    {
        return fabs( a - b ) <= absTol;
    }

    static bool NearFrac( Float64 a, Float64 b, Float64 fracTol )
    {
        const Float64 scale = ( fabs( b ) > 0.0 ) ? fabs( b ) : 1.0;
        return fabs( a - b ) <= fracTol * scale;
    }
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      TESTS                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

void
PerformQuantumNuclearAndBlackHolesTests( void )
{
    GUCEF_TESTFW_SUITE_SCOPE( "gucefPHYSICS - QuantumNuclearAndBlackHoles" );

    GUCEF_TESTFW_TESTCASE( "QuantumKinematicsElectronEnergiesAndTunneling" )
        try
        {
            const SParticleSpec eSpec = CParticleCatalog::GetParticle( PARTICLE_ELECTRON );
            const SParticleSpec pSpec = CParticleCatalog::GetParticle( PARTICLE_PROTON );
            GUCEF_TESTFW_ASSERT_TRUE( CWaveP14TestHelper::NearAbs( eSpec.restEnergyMeV, 0.51099895, 1e-6 ) );
            GUCEF_TESTFW_ASSERT_TRUE( CWaveP14TestHelper::NearAbs( pSpec.restEnergyMeV, 938.272088, 1e-4 ) );

            /* Relativistic electron with KE = m_e c^2 => gamma = 2, beta = sqrt(3)/2 */
            const Float64 keEq = CQuantumConstants::MeVToJoule( eSpec.restEnergyMeV );
            const SRelativisticKinematics kin = CQuantumMechanics::ComputeRelativisticKinematics( eSpec.massKg, keEq );
            GUCEF_TESTFW_ASSERT_TRUE( CWaveP14TestHelper::NearAbs( kin.gamma, 2.0, 1e-6 ) );
            GUCEF_TESTFW_ASSERT_TRUE( CWaveP14TestHelper::NearAbs( kin.beta, sqrt( 0.75 ), 1e-6 ) );
            GUCEF_TESTFW_ASSERT_TRUE( CWaveP14TestHelper::NearFrac( kin.momentumNs, CQuantumMechanics::ComputeMomentumFromKineticEnergy( eSpec.massKg, keEq ), 1e-12 ) );
            GUCEF_TESTFW_ASSERT_TRUE( kin.deBroglieWavelengthM > 0.0 );

            /* Invariant mass of two opposing equal-energy photons = 2E / c^2 */
            const Float64 ePh = CQuantumConstants::MeVToJoule( 0.51099895 );
            const Float64 pPh = ePh / CAstroConstants::SpeedOfLight();
            const Float64 invM = CQuantumMechanics::ComputeInvariantMass( 2.0 * ePh, MATH::CTVector3D< Float64 >( 0.0, 0.0, 0.0 ) );
            GUCEF_TESTFW_ASSERT_TRUE( CWaveP14TestHelper::NearFrac( invM, 2.0 * eSpec.massKg, 1e-6 ) );
            const Float64 sMand = CQuantumMechanics::ComputeMandelstamS( ePh, MATH::CTVector3D< Float64 >( pPh, 0.0, 0.0 ), ePh, MATH::CTVector3D< Float64 >( -pPh, 0.0, 0.0 ) );
            GUCEF_TESTFW_ASSERT_TRUE( CWaveP14TestHelper::NearFrac( sqrt( sMand ), 2.0 * ePh, 1e-12 ) );

            /* Compton scattering at 90 degrees shifts by lambda_C */
            const Float64 lamC = CQuantumMechanics::ComputeComptonWavelength( eSpec.massKg );
            GUCEF_TESTFW_ASSERT_TRUE( CWaveP14TestHelper::NearFrac( lamC, CQuantumConstants::ElectronComptonWavelengthM(), 1e-6 ) );
            const Float64 lamShift = CQuantumMechanics::ComputeComptonScatteredWavelength( 1.0e-10, 0.5 * CAstroConstants::Pi() ) - 1.0e-10;
            GUCEF_TESTFW_ASSERT_TRUE( CWaveP14TestHelper::NearFrac( lamShift, lamC, 1e-9 ) );

            /* Low-energy Klein-Nishina at theta=0 equals r0^2 */
            const Float64 kn0 = CQuantumMechanics::ComputeKleinNishinaDiffCrossSection( 1e-6, 0.0 );
            const Float64 r0 = CQuantumConstants::ClassicalElectronRadiusM();
            GUCEF_TESTFW_ASSERT_TRUE( CWaveP14TestHelper::NearFrac( kn0, r0 * r0, 1e-4 ) );

            /* Atomic electron energy levels: Hydrogen ground state (-13.6057 eV) and Balmer H-alpha (~656.3 nm) */
            const Float64 eH1 = CQuantumMechanics::ComputeHydrogenicEnergyEV( 1U, 1U );
            GUCEF_TESTFW_ASSERT_TRUE( CWaveP14TestHelper::NearAbs( eH1, -13.605693, 1e-4 ) );
            const Float64 hAlphaNm = CQuantumMechanics::ComputeRydbergTransitionWavelengthM( 1U, 3U, 2U, pSpec.massKg ) * 1e9;
            GUCEF_TESTFW_ASSERT_TRUE( CWaveP14TestHelper::NearAbs( hAlphaNm, 656.47, 0.5 ) );
            const Float64 hLymanNm = CQuantumMechanics::ComputeRydbergTransitionWavelengthM( 1U, 2U, 1U, pSpec.massKg ) * 1e9;
            GUCEF_TESTFW_ASSERT_TRUE( CWaveP14TestHelper::NearAbs( hLymanNm, 121.57, 0.2 ) );
            GUCEF_TESTFW_ASSERT_TRUE( CWaveP14TestHelper::NearFrac( CQuantumMechanics::ComputeHydrogenicRadiusM( 1U, 1U ), CQuantumConstants::BohrRadiusM(), 1e-12 ) );

            /* Fine structure, Lande g-factor (electron spin-only g=2), Zeeman & Moseley */
            GUCEF_TESTFW_ASSERT_TRUE( CWaveP14TestHelper::NearAbs( CQuantumMechanics::ComputeLandeGFactor( 0.0, 0.5, 0.5 ), 2.0, 1e-12 ) );
            GUCEF_TESTFW_ASSERT_TRUE( fabs( CQuantumMechanics::ComputeFineStructureShiftEV( 1U, 2U, 1.5 ) - CQuantumMechanics::ComputeFineStructureShiftEV( 1U, 2U, 0.5 ) ) > 4e-5 );
            GUCEF_TESTFW_ASSERT_TRUE( CQuantumMechanics::ComputeZeemanSplittingEV( 1.0, 2.0, 1.0 ) > 1e-4 );
            GUCEF_TESTFW_ASSERT_TRUE( CQuantumMechanics::ComputeMoseleyKAlphaEnergyEV( 29U ) > 7500.0 && CQuantumMechanics::ComputeMoseleyKAlphaEnergyEV( 29U ) < 8500.0 );

            /* Barrier tunneling strictly between 0 and 1, decreases with barrier width */
            const Float64 ePart = CQuantumConstants::ElectronVoltToJoule( 5.0 );
            const Float64 v0 = CQuantumConstants::ElectronVoltToJoule( 10.0 );
            const Float64 tThin = CQuantumMechanics::ComputeRectangularBarrierTunnelingProb( eSpec.massKg, ePart, v0, 0.1e-9 );
            const Float64 tThick = CQuantumMechanics::ComputeRectangularBarrierTunnelingProb( eSpec.massKg, ePart, v0, 0.3e-9 );
            GUCEF_TESTFW_ASSERT_TRUE( tThin > tThick && tThick > 0.0 && tThin < 1.0 );

            /* Fermi energy of Copper (n ~ 8.47e28 m^-3 => ~7.0 eV) & BEC temperature */
            const Float64 efEv = CQuantumConstants::JouleToElectronVolt( CQuantumMechanics::ComputeFermiEnergyJ( 8.47e28 ) );
            GUCEF_TESTFW_ASSERT_TRUE( CWaveP14TestHelper::NearAbs( efEv, 7.0, 0.1 ) );
            GUCEF_TESTFW_ASSERT_TRUE( CQuantumMechanics::ComputeBoseEinsteinCondensationTempK( 1.0e20, 1.443e-25 ) > 1e-8 );

            /* Cyclotron frequency, Larmor radius, Bethe-Bloch stopping power */
            const Float64 wc = CQuantumMechanics::ComputeCyclotronFrequencyRadS( eSpec.chargeCoulombs, 1.0, eSpec.massKg );
            GUCEF_TESTFW_ASSERT_TRUE( wc > 1e11 );
            GUCEF_TESTFW_ASSERT_TRUE( CQuantumMechanics::ComputeLarmorRadiusM( kin.momentumNs, eSpec.chargeCoulombs, 1.0 ) > 0.0 );
            GUCEF_TESTFW_ASSERT_TRUE( CQuantumMechanics::ComputeSynchrotronPowerW( eSpec.chargeCoulombs, 1000.0, 0.9999995, 10.0 ) > 0.0 );
            const Float64 dEdx = CQuantumMechanics::ComputeBetheBlochStoppingPowerJPerM( 1.0, 0.5, 13.0, 26.98, 2700.0, 166.0 );
            GUCEF_TESTFW_ASSERT_TRUE( dEdx > 0.0 );
        }
        catch ( ... )
        {
            GUCEF_TESTFW_ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "QubitsBlochSphereAndSchrodinger1D" )
        try
        {
            SQubitState q; /* |0> */
            MATH::CTVector3D< Float64 > b = CQuantumMechanics::ComputeBlochVector( q );
            GUCEF_TESTFW_ASSERT_TRUE( CWaveP14TestHelper::NearAbs( b.z, 1.0, 1e-12 ) );

            CQuantumMechanics::ApplyQubitGate( q, QUBITGATE_HADAMARD ); /* |+> */
            b = CQuantumMechanics::ComputeBlochVector( q );
            GUCEF_TESTFW_ASSERT_TRUE( CWaveP14TestHelper::NearAbs( b.x, 1.0, 1e-12 ) );
            Float64 p0 = 0.0, p1 = 0.0;
            CQuantumMechanics::ComputeQubitProbabilities( q, p0, p1 );
            GUCEF_TESTFW_ASSERT_TRUE( CWaveP14TestHelper::NearAbs( p0, 0.5, 1e-12 ) && CWaveP14TestHelper::NearAbs( p1, 0.5, 1e-12 ) );

            /* H * H = I */
            CQuantumMechanics::ApplyQubitGate( q, QUBITGATE_HADAMARD );
            CQuantumMechanics::ComputeQubitProbabilities( q, p0, p1 );
            GUCEF_TESTFW_ASSERT_TRUE( CWaveP14TestHelper::NearAbs( p0, 1.0, 1e-12 ) );

            /* S gate maps |+> to |+i> */
            CQuantumMechanics::ApplyQubitGate( q, QUBITGATE_HADAMARD );
            CQuantumMechanics::ApplyQubitGate( q, QUBITGATE_PHASE_S );
            b = CQuantumMechanics::ComputeBlochVector( q );
            GUCEF_TESTFW_ASSERT_TRUE( CWaveP14TestHelper::NearAbs( b.y, 1.0, 1e-12 ) );

            /* Resonant Rabi pi-pulse flips |0> -> |1> */
            SQubitState rabiQ;
            const Float64 omega = 10.0;
            CQuantumMechanics::EvolveTwoLevelRabi( rabiQ, omega, 0.0, CAstroConstants::Pi() / omega );
            CQuantumMechanics::ComputeQubitProbabilities( rabiQ, p0, p1 );
            GUCEF_TESTFW_ASSERT_TRUE( CWaveP14TestHelper::NearAbs( p1, 1.0, 1e-12 ) );

            /* 1D Crank-Nicolson TDSE preserves probability norm to < 1e-10 over 50 steps */
            const size_t nGrid = 128U;
            const Float64 L = 2.0e-9;
            const Float64 dx = L / static_cast< Float64 >( nGrid - 1U );
            GUCEF::vector< Float64 > psiRe( nGrid, 0.0 );
            GUCEF::vector< Float64 > psiIm( nGrid, 0.0 );
            GUCEF::vector< Float64 > pot( nGrid, 0.0 );

            Float64 norm0 = 0.0;
            const Float64 x0 = 0.4 * L;
            const Float64 sigma = 0.08 * L;
            const Float64 k0 = 2.0 * CAstroConstants::Pi() / ( 0.2e-9 );
            for ( size_t i = 1U; i + 1U < nGrid; ++i )
            {
                const Float64 x = static_cast< Float64 >( i ) * dx;
                const Float64 env = exp( -( x - x0 ) * ( x - x0 ) / ( 2.0 * sigma * sigma ) );
                psiRe[ i ] = env * cos( k0 * x );
                psiIm[ i ] = env * sin( k0 * x );
                norm0 += ( psiRe[ i ] * psiRe[ i ] + psiIm[ i ] * psiIm[ i ] ) * dx;
                if ( x > 0.65 * L && x < 0.72 * L )
                    pot[ i ] = CQuantumConstants::ElectronVoltToJoule( 15.0 );
            }
            const Float64 invSqrt = 1.0 / sqrt( norm0 );
            for ( size_t i = 0U; i < nGrid; ++i ) { psiRe[ i ] *= invSqrt; psiIm[ i ] *= invSqrt; }

            for ( UInt32 s = 0U; s < 50U; ++s )
            {
                GUCEF_TESTFW_ASSERT_TRUE( CQuantumMechanics::StepSchrodinger1DCrankNicolson(
                    psiRe, psiIm, pot, dx, 1.0e-18, CQuantumConstants::ElectronMassKg() ) );
            }
            Float64 norm1 = 0.0;
            for ( size_t i = 0U; i < nGrid; ++i )
                norm1 += ( psiRe[ i ] * psiRe[ i ] + psiIm[ i ] * psiIm[ i ] ) * dx;
            GUCEF_TESTFW_ASSERT_TRUE( CWaveP14TestHelper::NearAbs( norm1, 1.0, 1e-10 ) );
        }
        catch ( ... )
        {
            GUCEF_TESTFW_ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "NuclearBindingReactionsAndBatemanChains" )
        try
        {
            /* He-4 binding energy per nucleon ~7.07 MeV */
            const Float64 beHe4 = CNuclearPhysics::ComputeBindingEnergyPerNucleonMeV( 2U, 4U, 4.002603254 );
            GUCEF_TESTFW_ASSERT_TRUE( CWaveP14TestHelper::NearAbs( beHe4, 7.0739, 0.01 ) );

            /* Fe-56 peak binding energy per nucleon ~8.79 MeV */
            const Float64 beFe56 = CNuclearPhysics::ComputeBindingEnergyPerNucleonMeV( 26U, 56U, 55.9349363 );
            GUCEF_TESTFW_ASSERT_TRUE( CWaveP14TestHelper::NearAbs( beFe56, 8.79, 0.02 ) );

            /* Bethe-Weizsaecker SEMF within ~1.5% for Fe-56 */
            const Float64 semfFe56 = CNuclearPhysics::ComputeSemiEmpiricalBindingEnergyMeV( 26U, 56U ) / 56.0;
            GUCEF_TESTFW_ASSERT_TRUE( CWaveP14TestHelper::NearAbs( semfFe56, 8.79, 0.15 ) );

            /* D-T fusion Q-value ~17.59 MeV */
            const Float64 qDT = CNuclearPhysics::ComputeReactionQValueMeV( 2.014101778 + 3.016049282, 4.002603254 + 1.008664916 );
            GUCEF_TESTFW_ASSERT_TRUE( CWaveP14TestHelper::NearAbs( qDT, 17.59, 0.05 ) );

            /* Coulomb barrier & Gamow peak for solar core p-p fusion (~15 MK) */
            GUCEF_TESTFW_ASSERT_TRUE( CNuclearPhysics::ComputeCoulombBarrierMeV( 1U, 2U, 1U, 3U ) > 0.3 );
            const Float64 muPP = 0.5 * CQuantumConstants::ProtonMassKg();
            const Float64 gamowPeakKeV = CNuclearPhysics::ComputeGamowPeakEnergyMeV( 1U, 1U, muPP, 1.5e7 ) * 1000.0;
            GUCEF_TESTFW_ASSERT_TRUE( gamowPeakKeV > 4.0 && gamowPeakKeV < 8.0 );

            /* Isotope catalog & C-14 dating */
            const SIsotopeSpec c14 = CIsotopeCatalog::GetIsotope( ISOTOPE_C14 );
            GUCEF_TESTFW_ASSERT_TRUE( CWaveP14TestHelper::NearFrac( CNuclearPhysics::ComputeRemainingQuantity( 100.0, c14.halfLifeS, c14.halfLifeS ), 50.0, 1e-12 ) );
            GUCEF_TESTFW_ASSERT_TRUE( CWaveP14TestHelper::NearFrac( CNuclearPhysics::ComputeRadiometricAge( 0.25, c14.halfLifeS ), 2.0 * c14.halfLifeS, 1e-12 ) );

            /* Pu-238 RTG specific heat power ~560 W/kg */
            const SIsotopeSpec pu238 = CIsotopeCatalog::GetIsotope( ISOTOPE_PU238 );
            const Float64 specAct = CNuclearPhysics::ComputeSpecificActivityBqPerKg( pu238.atomicMassU, pu238.halfLifeS );
            const Float64 wattsPerKg = CNuclearPhysics::ComputeDecayHeatPowerW( specAct, pu238.decayEnergyMeV );
            GUCEF_TESTFW_ASSERT_TRUE( wattsPerKg > 500.0 && wattsPerKg < 620.0 );

            /* Bateman 3-species chain A -> B -> C (stable): exact total nucleon conservation */
            GUCEF::vector< SBatemanChainNode > chain;
            chain.push_back( SBatemanChainNode( 1.0e6, 100.0, 1.0 ) );
            chain.push_back( SBatemanChainNode( 0.0, 250.0, 1.0 ) );
            chain.push_back( SBatemanChainNode( 0.0, -1.0, 0.0 ) );
            GUCEF::vector< Float64 > out;
            GUCEF_TESTFW_ASSERT_TRUE( CNuclearPhysics::EvaluateBatemanChain( chain, 200.0, out ) );
            GUCEF_TESTFW_ASSERT_TRUE( out.size() == 3U && out[ 0 ] > 0.0 && out[ 1 ] > 0.0 && out[ 2 ] > 0.0 );
            GUCEF_TESTFW_ASSERT_TRUE( CWaveP14TestHelper::NearFrac( out[ 0 ] + out[ 1 ] + out[ 2 ], 1.0e6, 1e-11 ) );

            /* Degenerate/confluent Bateman chain (lambda_A == lambda_B) -> B(t) = N0 * lam * t * exp(-lam * t) */
            GUCEF::vector< SBatemanChainNode > degChain;
            degChain.push_back( SBatemanChainNode( 1.0e6, 100.0, 1.0 ) );
            degChain.push_back( SBatemanChainNode( 0.0, 100.0, 1.0 ) );
            degChain.push_back( SBatemanChainNode( 0.0, -1.0, 0.0 ) );
            const Float64 lam = CNuclearPhysics::ComputeDecayConstant( 100.0 );
            GUCEF_TESTFW_ASSERT_TRUE( CNuclearPhysics::EvaluateBatemanChain( degChain, 100.0, out ) );
            const Float64 expectedB = 1.0e6 * lam * 100.0 * exp( -lam * 100.0 );
            GUCEF_TESTFW_ASSERT_TRUE( CWaveP14TestHelper::NearFrac( out[ 1 ], expectedB, 1e-6 ) );
            GUCEF_TESTFW_ASSERT_TRUE( CWaveP14TestHelper::NearFrac( out[ 0 ] + out[ 1 ] + out[ 2 ], 1.0e6, 1e-8 ) );

            /* Attenuation HVL/TVL & dosimetry */
            const Float64 hvl = CNuclearPhysics::ComputeHalfValueLayer( 10.0 );
            GUCEF_TESTFW_ASSERT_TRUE( CWaveP14TestHelper::NearAbs( CNuclearPhysics::ComputeLinearAttenuationIntensity( 100.0, 10.0, hvl ), 50.0, 1e-10 ) );
            const Float64 tvl = CNuclearPhysics::ComputeTenthValueLayer( 10.0 );
            GUCEF_TESTFW_ASSERT_TRUE( CWaveP14TestHelper::NearAbs( CNuclearPhysics::ComputeLinearAttenuationIntensity( 100.0, 10.0, tvl ), 10.0, 1e-10 ) );
            GUCEF_TESTFW_ASSERT_TRUE( CWaveP14TestHelper::NearAbs( CNuclearPhysics::ComputeEquivalentDoseSv( CNuclearPhysics::ComputeAbsorbedDoseGy( 10.0, 2.0 ), 20.0 ), 100.0, 1e-12 ) );
        }
        catch ( ... )
        {
            GUCEF_TESTFW_ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "BlackHolesKerrThermodynamicsAndSingularity" )
        try
        {
            const Float64 mSun = CAstroConstants::SolarMass();

            /* Schwarzschild 1 solar mass black hole */
            const SBlackHoleProperties bh1 = CBlackHolePhysics::ComputeBlackHoleProperties( SBlackHoleParams( mSun, 0.0, 0.0 ) );
            GUCEF_TESTFW_ASSERT_TRUE( !bh1.isNakedSingularity );
            GUCEF_TESTFW_ASSERT_TRUE( CWaveP14TestHelper::NearAbs( bh1.schwarzschildRadiusM, 2953.25, 2.0 ) );
            GUCEF_TESTFW_ASSERT_TRUE( CWaveP14TestHelper::NearFrac( bh1.outerEventHorizonM, bh1.schwarzschildRadiusM, 1e-9 ) );
            GUCEF_TESTFW_ASSERT_TRUE( CWaveP14TestHelper::NearFrac( bh1.progradeISCOM, 3.0 * bh1.schwarzschildRadiusM, 1e-9 ) );
            GUCEF_TESTFW_ASSERT_TRUE( CWaveP14TestHelper::NearAbs( bh1.progradeRadiativeEfficiency, 1.0 - sqrt( 8.0 / 9.0 ), 1e-9 ) );
            GUCEF_TESTFW_ASSERT_TRUE( CWaveP14TestHelper::NearFrac( bh1.hawkingTemperatureK, 6.17e-8, 0.02 ) );
            GUCEF_TESTFW_ASSERT_TRUE( bh1.evaporationTimeS > 1e70 );
            GUCEF_TESTFW_ASSERT_TRUE( bh1.bekensteinHawkingEntropyJK > 1e50 );
            GUCEF_TESTFW_ASSERT_TRUE( bh1.eddingtonLuminosityW > 1e31 );

            /* Extremal Kerr black hole (a* = 1): r+ = rg, r_ISCO = rg, efficiency ~42.3% */
            const SBlackHoleProperties kerrExt = CBlackHolePhysics::ComputeBlackHoleProperties( SBlackHoleParams( mSun, 1.0, 0.0 ) );
            GUCEF_TESTFW_ASSERT_TRUE( kerrExt.isExtremal );
            GUCEF_TESTFW_ASSERT_TRUE( CWaveP14TestHelper::NearFrac( kerrExt.outerEventHorizonM, kerrExt.gravitationalRadiusM, 1e-6 ) );
            GUCEF_TESTFW_ASSERT_TRUE( CWaveP14TestHelper::NearFrac( kerrExt.progradeISCOM, kerrExt.gravitationalRadiusM, 1e-4 ) );
            GUCEF_TESTFW_ASSERT_TRUE( CWaveP14TestHelper::NearAbs( kerrExt.progradeRadiativeEfficiency, 0.42265, 1e-3 ) );
            GUCEF_TESTFW_ASSERT_TRUE( kerrExt.equatorialErgosphereM > kerrExt.outerEventHorizonM );
            GUCEF_TESTFW_ASSERT_TRUE( CBlackHolePhysics::ComputeFrameDraggingOmegaRadS( mSun, 0.9, 5.0 * kerrExt.gravitationalRadiusM, 0.5 * CAstroConstants::Pi() ) > 0.0 );

            /* Naked singularity detection */
            const SBlackHoleProperties naked = CBlackHolePhysics::ComputeBlackHoleProperties( SBlackHoleParams( mSun, 1.5, 0.0 ) );
            GUCEF_TESTFW_ASSERT_TRUE( naked.isNakedSingularity );

            /* Singularity curvature (Kretschmann scalar rises as 1/r^6) & proper time */
            const Float64 kH = CBlackHolePhysics::ComputeKretschmannScalar( mSun, bh1.schwarzschildRadiusM );
            const Float64 kHalf = CBlackHolePhysics::ComputeKretschmannScalar( mSun, 0.5 * bh1.schwarzschildRadiusM );
            GUCEF_TESTFW_ASSERT_TRUE( CWaveP14TestHelper::NearFrac( kHalf / kH, 64.0, 1e-9 ) );
            const Float64 tauSing = CBlackHolePhysics::ComputeProperTimeToSingularityFromHorizon( mSun );
            GUCEF_TESTFW_ASSERT_TRUE( tauSing > 1e-5 && tauSing < 2e-5 );

            /* Mercury anomalous perihelion precession ~42.98 arcsec/century */
            const Float64 dPhiOrb = CBlackHolePhysics::ComputePerihelionPrecessionRadPerOrbit( mSun, 5.790905e10, 0.20563 );
            const Float64 arcsecPerCentury = dPhiOrb * CAstroConstants::RadToDeg() * 3600.0 * ( 36525.0 / 87.969 );
            GUCEF_TESTFW_ASSERT_TRUE( CWaveP14TestHelper::NearAbs( arcsecPerCentury, 42.98, 0.2 ) );

            /* Solar limb light deflection ~1.75 arcsec */
            const Float64 deflArcsec = CBlackHolePhysics::ComputeWeakGravitationalDeflectionRad( mSun, CAstroConstants::SolarRadius() ) * CAstroConstants::RadToDeg() * 3600.0;
            GUCEF_TESTFW_ASSERT_TRUE( CWaveP14TestHelper::NearAbs( deflArcsec, 1.75, 0.02 ) );

            /* Gravitational waves (GW150914-like 36 + 29 M_sun -> M_chirp ~28.3 M_sun) */
            const Float64 mChirp = CBlackHolePhysics::ComputeChirpMassKg( 36.0 * mSun, 29.0 * mSun ) / mSun;
            GUCEF_TESTFW_ASSERT_TRUE( CWaveP14TestHelper::NearAbs( mChirp, 28.09, 0.2 ) );
            GUCEF_TESTFW_ASSERT_TRUE( CBlackHolePhysics::ComputeGravitationalWavePowerW( 36.0 * mSun, 29.0 * mSun, 350000.0 ) > 1e48 );
            GUCEF_TESTFW_ASSERT_TRUE( CBlackHolePhysics::ComputeBinaryInspiralCoalescenceTimeS( 36.0 * mSun, 29.0 * mSun, 1e6 ) > 0.0 );
            GUCEF_TESTFW_ASSERT_TRUE( CBlackHolePhysics::ComputeGravitationalWaveStrainAmplitude( mChirp * mSun, 100.0, 410.0 * 3.08567758e22 ) > 1e-23 );

            /* Schwarzschild geodesic capture for radially plunging photon */
            SSchwarzschildGeodesicState plunge;
            plunge.r = 5.0 * bh1.schwarzschildRadiusM;
            plunge.phi = 0.0;
            plunge.pr = -CAstroConstants::SpeedOfLight();
            plunge.angularMomentumL = 0.0;
            plunge.isNull = true;
            CBlackHolePhysics::PropagateSchwarzschildGeodesic( plunge, mSun, 1.0e-6, 100U );
            GUCEF_TESTFW_ASSERT_TRUE( plunge.captured );
        }
        catch ( ... )
        {
            GUCEF_TESTFW_ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "ThermodynamicsPlasmaElectromagnetismAndOptics" )
        try
        {
            /* Ideal gas 1 mol at STP ~101325 Pa */
            GUCEF_TESTFW_ASSERT_TRUE( CWaveP14TestHelper::NearAbs( CThermodynamicsAndEM::ComputeIdealGasPressure( 1.0, 273.15, 0.022414 ), 101325.0, 50.0 ) );
            GUCEF_TESTFW_ASSERT_TRUE( CWaveP14TestHelper::NearAbs( CThermodynamicsAndEM::ComputeCarnotEfficiency( 600.0, 300.0 ), 0.5, 1e-12 ) );

            /* Maxwell-Boltzmann speed ordering: v_p < v_mean < v_rms */
            const Float64 mN2 = 28.014e-3 / CQuantumConstants::AvogadroNA();
            const Float64 vp = CThermodynamicsAndEM::ComputeMaxwellBoltzmannMostProbableSpeed( mN2, 300.0 );
            const Float64 vm = CThermodynamicsAndEM::ComputeMaxwellBoltzmannMeanSpeed( mN2, 300.0 );
            const Float64 vr = CThermodynamicsAndEM::ComputeMaxwellBoltzmannRmsSpeed( mN2, 300.0 );
            GUCEF_TESTFW_ASSERT_TRUE( vp < vm && vm < vr && vr > 500.0 && vr < 530.0 );

            /* Fermi-Dirac at E == mu is exactly 0.5; Debye high-T limit -> 3R */
            GUCEF_TESTFW_ASSERT_TRUE( CWaveP14TestHelper::NearAbs( CThermodynamicsAndEM::ComputeFermiDiracOccupancy( 1.0e-19, 1.0e-19, 300.0 ), 0.5, 1e-12 ) );
            GUCEF_TESTFW_ASSERT_TRUE( CThermodynamicsAndEM::ComputeBoseEinsteinOccupancy( 2.0e-19, 1.0e-19, 10000.0 ) > 0.0 );
            GUCEF_TESTFW_ASSERT_TRUE( CWaveP14TestHelper::NearFrac( CThermodynamicsAndEM::ComputeDebyeHeatCapacityPerMol( 5000.0, 100.0 ), 3.0 * CAstroConstants::UniversalGasR(), 0.01 ) );

            /* Plasma & EM */
            GUCEF_TESTFW_ASSERT_TRUE( CThermodynamicsAndEM::ComputePlasmaFrequencyRadS( 1e20 ) > 1e11 );
            GUCEF_TESTFW_ASSERT_TRUE( CThermodynamicsAndEM::ComputeDebyeLengthM( 1e20, 1e7 ) > 0.0 );
            GUCEF_TESTFW_ASSERT_TRUE( CThermodynamicsAndEM::ComputeAlfvenSpeedMS( 5.0, 1e-6 ) > 1e3 );
            GUCEF_TESTFW_ASSERT_TRUE( CThermodynamicsAndEM::ComputePlasmaBeta( 1e5, 5.0 ) > 0.0 );

            /* Optics & fluid regimes */
            bool tir = false;
            const Float64 t2 = CThermodynamicsAndEM::ComputeSnellRefractedAngleRad( 1.0, 1.5, 0.5, tir );
            GUCEF_TESTFW_ASSERT_TRUE( !tir && t2 < 0.5 );
            CThermodynamicsAndEM::ComputeSnellRefractedAngleRad( 1.5, 1.0, 1.0, tir );
            GUCEF_TESTFW_ASSERT_TRUE( tir );
            GUCEF_TESTFW_ASSERT_TRUE( CThermodynamicsAndEM::ComputeBrewsterAngleRad( 1.0, 1.5 ) > 0.9 );
            GUCEF_TESTFW_ASSERT_TRUE( CThermodynamicsAndEM::ComputeReynoldsNumber( 1000.0, 2.0, 0.1, 1e-3 ) > 100000.0 );
            GUCEF_TESTFW_ASSERT_TRUE( CThermodynamicsAndEM::ComputePoiseuilleFlowRate( 1000.0, 0.01, 1.0, 1e-3 ) > 0.0 );
        }
        catch ( ... )
        {
            GUCEF_TESTFW_ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "QuantumAndNuclearComputeBatchKernelsBitExact" )
        try
        {
            MATH::CMathBatchDispatcher& dispatcher = MATH::CMathGlobal::Instance()->GetBatchDispatcher();
            Int32 ownerToken = 0;
            CPhysicsBatchKernels::RegisterBuiltInKernels( dispatcher, &ownerToken );

            /* 1) ChargedParticleBoris.F64 bit-exact & kinetic energy conservation in pure B field */
            const UInt32 n = 32U;
            const SParticleSpec eSpec = CParticleCatalog::GetParticle( PARTICLE_ELECTRON );
            GUCEF::vector< Float64 > posRef( n * 3U, 0.0 );
            GUCEF::vector< Float64 > velRef( n * 3U, 0.0 );
            GUCEF::vector< Float64 > q( n, eSpec.chargeCoulombs );
            GUCEF::vector< Float64 > m( n, eSpec.massKg );
            for ( UInt32 i = 0U; i < n; ++i )
                velRef[ i * 3U ] = 1.0e7 + static_cast< Float64 >( i ) * 1.0e5;

            GUCEF::vector< Float64 > posDisp = posRef;
            GUCEF::vector< Float64 > velDisp = velRef;
            const Float64 speed0 = velRef[ 0 ];

            SPhysicsChargedParticleBorisF64Args bRef;
            bRef.pos = &posRef[ 0 ];
            bRef.vel = &velRef[ 0 ];
            bRef.chargeC = &q[ 0 ];
            bRef.massKg = &m[ 0 ];
            bRef.ex = 0.0; bRef.ey = 0.0; bRef.ez = 0.0;
            bRef.bx = 0.0; bRef.by = 0.0; bRef.bz = 1.0;
            bRef.dt = 1.0e-12;
            bRef.count = n;
            GUCEF_TESTFW_ASSERT_TRUE( MATH::MATHSTATUS_OK == CPhysicsBatchKernels::ChargedParticleBorisF64Scalar( GUCEF_NULL, bRef ) );

            const Float64 speed1 = sqrt( velRef[ 0 ] * velRef[ 0 ] + velRef[ 1 ] * velRef[ 1 ] + velRef[ 2 ] * velRef[ 2 ] );
            GUCEF_TESTFW_ASSERT_TRUE( CWaveP14TestHelper::NearFrac( speed1, speed0, 1e-12 ) );

            SPhysicsChargedParticleBorisF64Args bDisp = bRef;
            bDisp.pos = &posDisp[ 0 ];
            bDisp.vel = &velDisp[ 0 ];
            GUCEF_TESTFW_ASSERT_TRUE( MATH::MATHSTATUS_OK == dispatcher.Execute(
                static_cast< MATH::TMathBatchKernel >( PHYSICSBATCHKERNEL_CHARGED_PARTICLE_BORIS_F64 ),
                bDisp, n, 0U, bDisp.pos, bDisp.pos ) );
            GUCEF_TESTFW_ASSERT_TRUE( 0 == memcmp( &posRef[ 0 ], &posDisp[ 0 ], n * 3U * sizeof( Float64 ) ) );
            GUCEF_TESTFW_ASSERT_TRUE( 0 == memcmp( &velRef[ 0 ], &velDisp[ 0 ], n * 3U * sizeof( Float64 ) ) );

            /* 2) CoulombNBody.F64 bit-exact */
            GUCEF::vector< Float64 > cPos( n * 3U, 0.0 );
            for ( UInt32 i = 0U; i < n; ++i ) cPos[ i * 3U ] = static_cast< Float64 >( i ) * 1.0e-9;
            GUCEF::vector< Float64 > cAccRef( n * 3U, 0.0 ), cAccDisp( n * 3U, 0.0 );
            SPhysicsCoulombNBodyF64Args cArgs;
            cArgs.pos = &cPos[ 0 ];
            cArgs.chargeC = &q[ 0 ];
            cArgs.massKg = &m[ 0 ];
            cArgs.outAcc = &cAccRef[ 0 ];
            cArgs.coulombK = CQuantumConstants::CoulombConstantK();
            cArgs.softeningSq = 1.0e-22;
            cArgs.bodyCount = n;
            cArgs.targetBegin = 0U;
            cArgs.targetCount = n;
            GUCEF_TESTFW_ASSERT_TRUE( MATH::MATHSTATUS_OK == CPhysicsBatchKernels::CoulombNBodyF64Scalar( GUCEF_NULL, cArgs ) );
            cArgs.outAcc = &cAccDisp[ 0 ];
            GUCEF_TESTFW_ASSERT_TRUE( MATH::MATHSTATUS_OK == dispatcher.Execute(
                static_cast< MATH::TMathBatchKernel >( PHYSICSBATCHKERNEL_COULOMB_NBODY_F64 ),
                cArgs, n, 0U, cArgs.pos, cArgs.outAcc ) );
            GUCEF_TESTFW_ASSERT_TRUE( 0 == memcmp( &cAccRef[ 0 ], &cAccDisp[ 0 ], n * 3U * sizeof( Float64 ) ) );

            /* 3) IsotopeDecayBatch.F64 bit-exact */
            GUCEF::vector< Float64 > nRef( n, 1.0e18 ), nDisp( n, 1.0e18 );
            GUCEF::vector< Float64 > tHalf( n, 100.0 ), eMeV( n, 1.0 );
            GUCEF::vector< Float64 > actRef( n, 0.0 ), actDisp( n, 0.0 ), heatRef( n, 0.0 ), heatDisp( n, 0.0 );
            SPhysicsIsotopeDecayBatchF64Args dArgs;
            dArgs.nucleiCount = &nRef[ 0 ];
            dArgs.halfLifeS = &tHalf[ 0 ];
            dArgs.decayEnergyMeV = &eMeV[ 0 ];
            dArgs.outActivityBq = &actRef[ 0 ];
            dArgs.outDecayHeatW = &heatRef[ 0 ];
            dArgs.dt = 100.0;
            dArgs.count = n;
            GUCEF_TESTFW_ASSERT_TRUE( MATH::MATHSTATUS_OK == CPhysicsBatchKernels::IsotopeDecayBatchF64Scalar( GUCEF_NULL, dArgs ) );
            GUCEF_TESTFW_ASSERT_TRUE( CWaveP14TestHelper::NearFrac( nRef[ 0 ], 0.5e18, 1e-12 ) );
            dArgs.nucleiCount = &nDisp[ 0 ];
            dArgs.outActivityBq = &actDisp[ 0 ];
            dArgs.outDecayHeatW = &heatDisp[ 0 ];
            GUCEF_TESTFW_ASSERT_TRUE( MATH::MATHSTATUS_OK == dispatcher.Execute(
                static_cast< MATH::TMathBatchKernel >( PHYSICSBATCHKERNEL_ISOTOPE_DECAY_BATCH_F64 ),
                dArgs, n, 0U, dArgs.nucleiCount, dArgs.outActivityBq ) );
            GUCEF_TESTFW_ASSERT_TRUE( 0 == memcmp( &nRef[ 0 ], &nDisp[ 0 ], n * sizeof( Float64 ) ) );
            GUCEF_TESTFW_ASSERT_TRUE( 0 == memcmp( &actRef[ 0 ], &actDisp[ 0 ], n * sizeof( Float64 ) ) );
            GUCEF_TESTFW_ASSERT_TRUE( 0 == memcmp( &heatRef[ 0 ], &heatDisp[ 0 ], n * sizeof( Float64 ) ) );

            /* 4) SchwarzschildGeodesicBatch.F64 bit-exact */
            const Float64 mSun = CAstroConstants::SolarMass();
            const Float64 rs = 2.0 * CBlackHolePhysics::ComputeGravitationalRadiusM( mSun );
            GUCEF::vector< Float64 > rRef( n, 5.0 * rs ), phiRef( n, 0.0 ), prRef( n, -CAstroConstants::SpeedOfLight() );
            GUCEF::vector< Float64 > rDisp = rRef, phiDisp = phiRef, prDisp = prRef;
            GUCEF::vector< Float64 > L( n, 0.0 );
            GUCEF::vector< UInt8 > isNull( n, 1U ), capRef( n, 0U ), capDisp( n, 0U );
            SPhysicsSchwarzschildGeodesicBatchF64Args gArgs;
            gArgs.r = &rRef[ 0 ];
            gArgs.phi = &phiRef[ 0 ];
            gArgs.pr = &prRef[ 0 ];
            gArgs.angularMomentumL = &L[ 0 ];
            gArgs.energyE = GUCEF_NULL;
            gArgs.isNull = &isNull[ 0 ];
            gArgs.captured = &capRef[ 0 ];
            gArgs.massKg = mSun;
            gArgs.dLambda = 1.0e-6;
            gArgs.subSteps = 100U;
            gArgs.count = n;
            GUCEF_TESTFW_ASSERT_TRUE( MATH::MATHSTATUS_OK == CPhysicsBatchKernels::SchwarzschildGeodesicBatchF64Scalar( GUCEF_NULL, gArgs ) );
            GUCEF_TESTFW_ASSERT_TRUE( capRef[ 0 ] == 1U );
            gArgs.r = &rDisp[ 0 ];
            gArgs.phi = &phiDisp[ 0 ];
            gArgs.pr = &prDisp[ 0 ];
            gArgs.captured = &capDisp[ 0 ];
            GUCEF_TESTFW_ASSERT_TRUE( MATH::MATHSTATUS_OK == dispatcher.Execute(
                static_cast< MATH::TMathBatchKernel >( PHYSICSBATCHKERNEL_SCHWARZSCHILD_GEODESIC_BATCH_F64 ),
                gArgs, n, 0U, gArgs.r, gArgs.r ) );
            GUCEF_TESTFW_ASSERT_TRUE( 0 == memcmp( &rRef[ 0 ], &rDisp[ 0 ], n * sizeof( Float64 ) ) );
            GUCEF_TESTFW_ASSERT_TRUE( 0 == memcmp( &capRef[ 0 ], &capDisp[ 0 ], n * sizeof( UInt8 ) ) );

            CPhysicsBatchKernels::UnregisterBuiltInKernels( dispatcher, &ownerToken );
        }
        catch ( ... )
        {
            GUCEF_TESTFW_ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/
