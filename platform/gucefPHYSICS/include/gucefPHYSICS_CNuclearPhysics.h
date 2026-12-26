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

#ifndef GUCEF_PHYSICS_CNUCLEARPHYSICS_H
#define GUCEF_PHYSICS_CNUCLEARPHYSICS_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_STL_H
#include "gucef_stl.h"
#define GUCEF_STL_H
#endif /* GUCEF_STL_H ? */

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

enum EDecayMode
{
    DECAYMODE_STABLE              = 0 ,
    DECAYMODE_ALPHA                   ,
    DECAYMODE_BETA_MINUS              ,
    DECAYMODE_BETA_PLUS               ,
    DECAYMODE_ELECTRON_CAPTURE        ,
    DECAYMODE_GAMMA_IT                ,
    DECAYMODE_SPONTANEOUS_FISSION
};
typedef enum EDecayMode TDecayMode;

enum EIsotopeId
{
    ISOTOPE_H3    = 0 ,
    ISOTOPE_C14       ,
    ISOTOPE_K40       ,
    ISOTOPE_CO60      ,
    ISOTOPE_SR90      ,
    ISOTOPE_TC99M     ,
    ISOTOPE_I131      ,
    ISOTOPE_CS137     ,
    ISOTOPE_PO210     ,
    ISOTOPE_RN222     ,
    ISOTOPE_RA226     ,
    ISOTOPE_U235      ,
    ISOTOPE_U238      ,
    ISOTOPE_PU238     ,
    ISOTOPE_PU239     ,
    ISOTOPE_AM241
};
typedef enum EIsotopeId TIsotopeId;

// GUCEF_STRUCT_JUSTIFIED: POD catalog entry for a radioactive isotope
struct SIsotopeSpec
{
    TIsotopeId id;
    UInt32 atomicNumberZ;
    UInt32 massNumberA;
    Float64 atomicMassU;
    Float64 halfLifeS;
    Float64 decayEnergyMeV;
    TDecayMode primaryDecayMode;
};

// GUCEF_STRUCT_JUSTIFIED: POD node descriptor for a Bateman decay chain
struct SBatemanChainNode
{
    Float64 initialNuclei;
    Float64 halfLifeS;             /* <= 0 denotes stable end-member */
    Float64 branchingRatioToNext;

    SBatemanChainNode( void )
        : initialNuclei( 0.0 )
        , halfLifeS( -1.0 )
        , branchingRatioToNext( 1.0 )
    {
    }

    SBatemanChainNode( Float64 n0, Float64 tHalf, Float64 br = 1.0 )
        : initialNuclei( n0 )
        , halfLifeS( tHalf )
        , branchingRatioToNext( br )
    {
    }
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  Lookup catalog of common nuclear/radioactive isotopes (medical, dating, RTG, fission, natural).
 */
class GUCEF_PHYSICS_PUBLIC_CPP CIsotopeCatalog
{
    public:

    static SIsotopeSpec GetIsotope( TIsotopeId id );
};

/*-------------------------------------------------------------------------*/

/**
 *  Nuclear binding energy, Bethe-Weizsaecker SEMF, reaction Q-values, fusion Coulomb/Gamow,
 *  isotope decay, radiometric dating, exact Bateman chains (with confluent handling),
 *  radiation attenuation, and dosimetry.
 */
class GUCEF_PHYSICS_PUBLIC_CPP CNuclearPhysics
{
    public:

    /* Nuclear structure, binding & reactions */
    static Float64 ComputeNuclearRadiusM( UInt32 massNumberA );
    static Float64 ComputeMassDefectKg( UInt32 atomicNumberZ, UInt32 massNumberA, Float64 actualAtomicMassU );
    static Float64 ComputeBindingEnergyMeV( UInt32 atomicNumberZ, UInt32 massNumberA, Float64 actualAtomicMassU );
    static Float64 ComputeBindingEnergyPerNucleonMeV( UInt32 atomicNumberZ, UInt32 massNumberA, Float64 actualAtomicMassU );
    static Float64 ComputeSemiEmpiricalBindingEnergyMeV( UInt32 atomicNumberZ, UInt32 massNumberA );
    static Float64 ComputeReactionQValueMeV( Float64 reactantMassSumU, Float64 productMassSumU );
    static Float64 ComputeCoulombBarrierMeV( UInt32 z1, UInt32 a1, UInt32 z2, UInt32 a2 );
    static Float64 ComputeGamowEnergyMeV( UInt32 z1, UInt32 z2, Float64 reducedMassKg );
    static Float64 ComputeGamowPeakEnergyMeV( UInt32 z1, UInt32 z2, Float64 reducedMassKg, Float64 tempK );

    /* Radioactive decay & dating */
    static Float64 ComputeDecayConstant( Float64 halfLifeS );
    static Float64 ComputeHalfLifeFromDecayConstant( Float64 lambdaPerS );
    static Float64 ComputeMeanLifetime( Float64 halfLifeS );
    static Float64 ComputeRemainingQuantity( Float64 initialQty, Float64 halfLifeS, Float64 elapsedS );
    static Float64 ComputeActivityBq( Float64 nucleiCount, Float64 halfLifeS );
    static Float64 ComputeActivityCuries( Float64 nucleiCount, Float64 halfLifeS );
    static Float64 ComputeSpecificActivityBqPerKg( Float64 atomicMassU, Float64 halfLifeS );
    static Float64 ComputeDecayHeatPowerW( Float64 activityBq, Float64 decayEnergyMeV );
    static Float64 ComputeRadiometricAge( Float64 remainingFraction, Float64 halfLifeS );
    static Float64 ComputeDaughterParentAge( Float64 daughterToParentRatio, Float64 halfLifeS );
    static Float64 ComputeEffectiveHalfLife( Float64 physicalHalfLifeS, Float64 biologicalHalfLifeS );

    /* Exact Bateman decay chain solver (supports arbitrary initial populations & equal half-lives) */
    static bool    EvaluateBatemanChain( const GUCEF::vector< SBatemanChainNode >& chain, Float64 elapsedS, GUCEF::vector< Float64 >& outNuclei );

    /* Radiation attenuation & dosimetry */
    static Float64 ComputeLinearAttenuationIntensity( Float64 i0, Float64 linearCoeffM1, Float64 thicknessM );
    static Float64 ComputeHalfValueLayer( Float64 linearCoeffM1 );
    static Float64 ComputeTenthValueLayer( Float64 linearCoeffM1 );
    static Float64 ComputeMassAttenuationIntensity( Float64 i0, Float64 massCoeffM2Kg, Float64 densityKgM3, Float64 thicknessM );
    static Float64 ComputeAbsorbedDoseGy( Float64 energyDepositedJ, Float64 massKg );
    static Float64 ComputeEquivalentDoseSv( Float64 absorbedDoseGy, Float64 radiationWeightFactor );
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace PHYSICS */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_PHYSICS_CNUCLEARPHYSICS_H ? */
