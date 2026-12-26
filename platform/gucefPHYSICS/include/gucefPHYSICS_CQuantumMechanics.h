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

#ifndef GUCEF_PHYSICS_CQUANTUMMECHANICS_H
#define GUCEF_PHYSICS_CQUANTUMMECHANICS_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_STL_H
#include "gucef_stl.h"
#define GUCEF_STL_H
#endif /* GUCEF_STL_H ? */

#ifndef GUCEF_MATH_CTVECTOR3D_H
#include "gucefMATH_CTVector3D.h"
#define GUCEF_MATH_CTVECTOR3D_H
#endif /* GUCEF_MATH_CTVECTOR3D_H ? */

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

// GUCEF_STRUCT_JUSTIFIED: POD relativistic particle kinematics bundle (SI units)
struct SRelativisticKinematics
{
    Float64 gamma;
    Float64 beta;
    Float64 restEnergyJ;
    Float64 kineticEnergyJ;
    Float64 totalEnergyJ;
    Float64 momentumNs;
    Float64 deBroglieWavelengthM;

    SRelativisticKinematics( void )
        : gamma( 1.0 )
        , beta( 0.0 )
        , restEnergyJ( 0.0 )
        , kineticEnergyJ( 0.0 )
        , totalEnergyJ( 0.0 )
        , momentumNs( 0.0 )
        , deBroglieWavelengthM( 0.0 )
    {
    }
};

// GUCEF_STRUCT_JUSTIFIED: POD single-qubit pure state alpha|0> + beta|1>
struct SQubitState
{
    Float64 alphaRe;
    Float64 alphaIm;
    Float64 betaRe;
    Float64 betaIm;

    SQubitState( void )
        : alphaRe( 1.0 ), alphaIm( 0.0 ), betaRe( 0.0 ), betaIm( 0.0 ) {}

    SQubitState( Float64 aRe, Float64 aIm, Float64 bRe, Float64 bIm )
        : alphaRe( aRe ), alphaIm( aIm ), betaRe( bRe ), betaIm( bIm ) {}
};

enum EQubitGate
{
    QUBITGATE_HADAMARD = 0 ,
    QUBITGATE_PAULI_X      ,
    QUBITGATE_PAULI_Y      ,
    QUBITGATE_PAULI_Z      ,
    QUBITGATE_PHASE_S      ,
    QUBITGATE_T_GATE
};
typedef enum EQubitGate TQubitGate;

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  Quantum mechanics, relativistic particle kinematics, atomic electron energies,
 *  wavefunctions, barrier tunneling, quantum statistics, qubits/Bloch sphere,
 *  unitary 1D Crank-Nicolson TDSE evolution, and charged-particle EM/stopping power.
 */
class GUCEF_PHYSICS_PUBLIC_CPP CQuantumMechanics
{
    public:

    typedef MATH::CTVector3D< Float64 > TVec3;

    /* Relativistic kinematics */
    static Float64 ComputeRestEnergyJ( Float64 massKg );
    static Float64 ComputeTotalEnergyFromMomentum( Float64 massKg, Float64 momentumNs );
    static Float64 ComputeKineticEnergy( Float64 massKg, Float64 speedMS );
    static Float64 ComputeSpeedFromKineticEnergy( Float64 massKg, Float64 kineticEnergyJ );
    static Float64 ComputeMomentumFromKineticEnergy( Float64 massKg, Float64 kineticEnergyJ );
    static SRelativisticKinematics ComputeRelativisticKinematics( Float64 massKg, Float64 kineticEnergyJ );
    static Float64 ComputeInvariantMass( Float64 totalEnergyJ, const TVec3& totalMomentumNs );
    static Float64 ComputeMandelstamS( Float64 e1J, const TVec3& p1Ns, Float64 e2J, const TVec3& p2Ns );

    /* Wave-particle duality & scattering */
    static Float64 ComputeDeBroglieWavelength( Float64 momentumNs );
    static Float64 ComputeDeBroglieWavelengthFromKE( Float64 massKg, Float64 kineticEnergyJ );
    static Float64 ComputePhotonEnergyJ( Float64 wavelengthM );
    static Float64 ComputePhotonWavelengthFromEnergyJ( Float64 energyJ );
    static Float64 ComputePhotonMomentum( Float64 wavelengthM );
    static Float64 ComputePhotoelectricMaxKE( Float64 photonWavelengthM, Float64 workFunctionJ );
    static Float64 ComputeComptonWavelength( Float64 massKg );
    static Float64 ComputeComptonScatteredWavelength( Float64 incidentWavelengthM, Float64 scatterAngleRad, Float64 targetMassKg = CQuantumConstants::ElectronMassKg() );
    static Float64 ComputeKleinNishinaDiffCrossSection( Float64 incidentPhotonEnergyMeV, Float64 scatterAngleRad );
    static Float64 ComputeHeisenbergMinMomentumUncertainty( Float64 deltaXM );
    static Float64 ComputeHeisenbergMinEnergyUncertainty( Float64 deltaTS );

    /* Atomic electron energies & spectroscopy */
    static Float64 ComputeReducedMass( Float64 m1Kg, Float64 m2Kg );
    static Float64 ComputeHydrogenicEnergyEV( UInt32 atomicNumberZ, UInt32 principalN, Float64 nuclearMassKg = 0.0 );
    static Float64 ComputeHydrogenicRadiusM( UInt32 atomicNumberZ, UInt32 principalN );
    static Float64 ComputeRydbergTransitionEnergyEV( UInt32 atomicNumberZ, UInt32 nInitial, UInt32 nFinal, Float64 nuclearMassKg = 0.0 );
    static Float64 ComputeRydbergTransitionWavelengthM( UInt32 atomicNumberZ, UInt32 nInitial, UInt32 nFinal, Float64 nuclearMassKg = 0.0 );
    static Float64 ComputeFineStructureShiftEV( UInt32 atomicNumberZ, UInt32 principalN, Float64 totalJ );
    static Float64 ComputeLandeGFactor( Float64 orbitalL, Float64 spinS, Float64 totalJ );
    static Float64 ComputeZeemanSplittingEV( Float64 magneticFieldT, Float64 landeG, Float64 deltaMj );
    static Float64 ComputeMoseleyKAlphaEnergyEV( UInt32 atomicNumberZ );

    /* Wavefunctions, tunneling & condensed matter */
    static Float64 ComputeParticleInBoxEnergyJ( Float64 massKg, Float64 boxLengthM, UInt32 n );
    static Float64 ComputeParticleInBoxWavefunction( Float64 xM, Float64 boxLengthM, UInt32 n );
    static Float64 ComputeHarmonicOscillatorEnergyJ( Float64 angularFreqRadS, UInt32 n );
    static Float64 ComputeHydrogen1SProbabilityDensity( Float64 rM, UInt32 atomicNumberZ = 1U );
    static Float64 ComputeHydrogen1SRadialProbabilityDensity( Float64 rM, UInt32 atomicNumberZ = 1U );
    static Float64 ComputeRectangularBarrierTunnelingProb( Float64 massKg, Float64 particleEnergyJ, Float64 barrierHeightJ, Float64 barrierWidthM );
    static Float64 ComputeFermiEnergyJ( Float64 numberDensityM3, Float64 massKg = CQuantumConstants::ElectronMassKg() );
    static Float64 ComputeFermiVelocityMS( Float64 fermiEnergyJ, Float64 massKg = CQuantumConstants::ElectronMassKg() );
    static Float64 ComputeFermiTemperatureK( Float64 fermiEnergyJ );
    static Float64 ComputeBoseEinsteinCondensationTempK( Float64 numberDensityM3, Float64 massKg );

    /* Qubits, Bloch sphere, Rabi oscillations & 1D Crank-Nicolson TDSE */
    static void    NormalizeQubit( SQubitState& state );
    static void    ComputeQubitProbabilities( const SQubitState& state, Float64& outP0, Float64& outP1 );
    static TVec3   ComputeBlochVector( const SQubitState& state );
    static void    ApplyQubitGate( SQubitState& state, TQubitGate gate );
    static void    ApplyQubitRotationX( SQubitState& state, Float64 thetaRad );
    static void    ApplyQubitRotationY( SQubitState& state, Float64 thetaRad );
    static void    ApplyQubitRotationZ( SQubitState& state, Float64 thetaRad );
    static void    EvolveTwoLevelRabi( SQubitState& state, Float64 rabiFreqRadS, Float64 detuningRadS, Float64 dtSeconds );
    static bool    StepSchrodinger1DCrankNicolson( GUCEF::vector< Float64 >& psiRe, GUCEF::vector< Float64 >& psiIm, const GUCEF::vector< Float64 >& potentialJ, Float64 dxM, Float64 dtS, Float64 massKg );

    /* Charged-particle EM motion & stopping power */
    static TVec3   ComputeLorentzForce( Float64 chargeC, const TVec3& electricFieldVm, const TVec3& velocityMS, const TVec3& magneticFieldT );
    static Float64 ComputeCyclotronFrequencyRadS( Float64 chargeC, Float64 magneticFieldT, Float64 massKg, Float64 gamma = 1.0 );
    static Float64 ComputeLarmorRadiusM( Float64 momentumPerpNs, Float64 chargeC, Float64 magneticFieldT );
    static Float64 ComputeMagneticRigidityTm( Float64 momentumNs, Float64 chargeC );
    static Float64 ComputeLarmorRadiatedPowerW( Float64 chargeC, Float64 accelMS2 );
    static Float64 ComputeSynchrotronPowerW( Float64 chargeC, Float64 gamma, Float64 beta, Float64 bendRadiusM );
    static Float64 ComputeBetheBlochStoppingPowerJPerM( Float64 projChargeInE, Float64 beta, Float64 targetZ, Float64 targetA, Float64 targetDensityKgM3, Float64 meanExcitationEnergyEV );
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace PHYSICS */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_PHYSICS_CQUANTUMMECHANICS_H ? */
