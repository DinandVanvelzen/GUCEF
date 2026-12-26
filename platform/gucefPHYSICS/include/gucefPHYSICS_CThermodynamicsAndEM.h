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

#ifndef GUCEF_PHYSICS_CTHERMODYNAMICSANDEM_H
#define GUCEF_PHYSICS_CTHERMODYNAMICSANDEM_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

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
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  Thermodynamics, statistical mechanics (Maxwell-Boltzmann, Fermi-Dirac, Bose-Einstein, Debye),
 *  classical electromagnetism, plasma physics, geometric optics, and continuum fluid regimes.
 */
class GUCEF_PHYSICS_PUBLIC_CPP CThermodynamicsAndEM
{
    public:

    typedef MATH::CTVector3D< Float64 > TVec3;

    /* Thermodynamics & statistical mechanics */
    static Float64 ComputeIdealGasPressure( Float64 moles, Float64 tempK, Float64 volumeM3 );
    static Float64 ComputeVanDerWaalsPressure( Float64 moles, Float64 tempK, Float64 volumeM3, Float64 a, Float64 b );
    static Float64 ComputeCarnotEfficiency( Float64 hotTempK, Float64 coldTempK );
    static Float64 ComputeAdiabaticFinalTemp( Float64 t1K, Float64 v1M3, Float64 v2M3, Float64 gamma );
    static Float64 ComputeAdiabaticFinalPressure( Float64 p1Pa, Float64 v1M3, Float64 v2M3, Float64 gamma );
    static Float64 ComputeMaxwellBoltzmannMostProbableSpeed( Float64 particleMassKg, Float64 tempK );
    static Float64 ComputeMaxwellBoltzmannMeanSpeed( Float64 particleMassKg, Float64 tempK );
    static Float64 ComputeMaxwellBoltzmannRmsSpeed( Float64 particleMassKg, Float64 tempK );
    static Float64 ComputeMaxwellBoltzmannPDF( Float64 speedMS, Float64 particleMassKg, Float64 tempK );
    static Float64 ComputeFermiDiracOccupancy( Float64 energyJ, Float64 chemicalPotentialJ, Float64 tempK );
    static Float64 ComputeBoseEinsteinOccupancy( Float64 energyJ, Float64 chemicalPotentialJ, Float64 tempK );
    static Float64 ComputeDebyeHeatCapacityPerMol( Float64 tempK, Float64 debyeTempK );

    /* Electromagnetism & plasma physics */
    static TVec3   ComputeCoulombForce( Float64 q1C, const TVec3& pos1M, Float64 q2C, const TVec3& pos2M );
    static Float64 ComputeElectricPotential( Float64 chargeC, Float64 distanceM );
    static TVec3   ComputeDipoleElectricField( const TVec3& dipoleMomentCm, const TVec3& posM );
    static Float64 ComputeMagneticFieldInfiniteWire( Float64 currentA, Float64 distanceM );
    static Float64 ComputePlasmaFrequencyRadS( Float64 electronDensityM3 );
    static Float64 ComputeDebyeLengthM( Float64 electronDensityM3, Float64 electronTempK );
    static Float64 ComputeAlfvenSpeedMS( Float64 magneticFieldT, Float64 massDensityKgM3 );
    static Float64 ComputeMagneticPressurePa( Float64 magneticFieldT );
    static Float64 ComputePlasmaBeta( Float64 thermalPressurePa, Float64 magneticFieldT );

    /* Optics & fluid regimes */
    static Float64 ComputeSnellRefractedAngleRad( Float64 n1, Float64 n2, Float64 incidentAngleRad, bool& outTotalInternalReflection );
    static Float64 ComputeBrewsterAngleRad( Float64 n1, Float64 n2 );
    static Float64 ComputeCriticalAngleRad( Float64 n1, Float64 n2 );
    static Float64 ComputeReynoldsNumber( Float64 densityKgM3, Float64 speedMS, Float64 charLengthM, Float64 dynamicViscosityPaS );
    static Float64 ComputeBernoulliPressure( Float64 staticPressurePa, Float64 densityKgM3, Float64 speedMS, Float64 heightM, Float64 gravityMS2 = 9.80665 );
    static Float64 ComputePoiseuilleFlowRate( Float64 pressureDropPa, Float64 pipeRadiusM, Float64 pipeLengthM, Float64 dynamicViscosityPaS );
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace PHYSICS */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_PHYSICS_CTHERMODYNAMICSANDEM_H ? */
