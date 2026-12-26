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

#include "gucefPHYSICS_CNuclearPhysics.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace PHYSICS {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CIsotopeCatalog                                                    //
//                                                                         //
//-------------------------------------------------------------------------*/

SIsotopeSpec
CIsotopeCatalog::GetIsotope( TIsotopeId id )
{
    static const Float64 secPerYear = 31557600.0;
    SIsotopeSpec s;
    s.id = id;
    s.atomicNumberZ = 0U;
    s.massNumberA = 0U;
    s.atomicMassU = 0.0;
    s.halfLifeS = -1.0;
    s.decayEnergyMeV = 0.0;
    s.primaryDecayMode = DECAYMODE_STABLE;

    switch ( id )
    {
        case ISOTOPE_H3:    s.atomicNumberZ = 1U;  s.massNumberA = 3U;   s.atomicMassU = 3.01604928;   s.halfLifeS = 12.32 * secPerYear;   s.decayEnergyMeV = 0.01859; s.primaryDecayMode = DECAYMODE_BETA_MINUS; break;
        case ISOTOPE_C14:   s.atomicNumberZ = 6U;  s.massNumberA = 14U;  s.atomicMassU = 14.00324199;  s.halfLifeS = 5730.0 * secPerYear;  s.decayEnergyMeV = 0.15648; s.primaryDecayMode = DECAYMODE_BETA_MINUS; break;
        case ISOTOPE_K40:   s.atomicNumberZ = 19U; s.massNumberA = 40U;  s.atomicMassU = 39.96399817;  s.halfLifeS = 1.248e9 * secPerYear; s.decayEnergyMeV = 1.311;   s.primaryDecayMode = DECAYMODE_BETA_MINUS; break;
        case ISOTOPE_CO60:  s.atomicNumberZ = 27U; s.massNumberA = 60U;  s.atomicMassU = 59.9338171;   s.halfLifeS = 5.2714 * secPerYear;  s.decayEnergyMeV = 2.824;   s.primaryDecayMode = DECAYMODE_BETA_MINUS; break;
        case ISOTOPE_SR90:  s.atomicNumberZ = 38U; s.massNumberA = 90U;  s.atomicMassU = 89.907738;    s.halfLifeS = 28.8 * secPerYear;    s.decayEnergyMeV = 0.546;   s.primaryDecayMode = DECAYMODE_BETA_MINUS; break;
        case ISOTOPE_TC99M: s.atomicNumberZ = 43U; s.massNumberA = 99U;  s.atomicMassU = 98.9062547;   s.halfLifeS = 6.0067 * 3600.0;      s.decayEnergyMeV = 0.1405;  s.primaryDecayMode = DECAYMODE_GAMMA_IT;   break;
        case ISOTOPE_I131:  s.atomicNumberZ = 53U; s.massNumberA = 131U; s.atomicMassU = 130.9061246;  s.halfLifeS = 8.0207 * 86400.0;     s.decayEnergyMeV = 0.971;   s.primaryDecayMode = DECAYMODE_BETA_MINUS; break;
        case ISOTOPE_CS137: s.atomicNumberZ = 55U; s.massNumberA = 137U; s.atomicMassU = 136.9070895;  s.halfLifeS = 30.17 * secPerYear;   s.decayEnergyMeV = 1.176;   s.primaryDecayMode = DECAYMODE_BETA_MINUS; break;
        case ISOTOPE_PO210: s.atomicNumberZ = 84U; s.massNumberA = 210U; s.atomicMassU = 209.9828737;  s.halfLifeS = 138.376 * 86400.0;    s.decayEnergyMeV = 5.407;   s.primaryDecayMode = DECAYMODE_ALPHA;      break;
        case ISOTOPE_RN222: s.atomicNumberZ = 86U; s.massNumberA = 222U; s.atomicMassU = 222.0175777;  s.halfLifeS = 3.8235 * 86400.0;     s.decayEnergyMeV = 5.590;   s.primaryDecayMode = DECAYMODE_ALPHA;      break;
        case ISOTOPE_RA226: s.atomicNumberZ = 88U; s.massNumberA = 226U; s.atomicMassU = 226.0254098;  s.halfLifeS = 1600.0 * secPerYear;  s.decayEnergyMeV = 4.871;   s.primaryDecayMode = DECAYMODE_ALPHA;      break;
        case ISOTOPE_U235:  s.atomicNumberZ = 92U; s.massNumberA = 235U; s.atomicMassU = 235.0439299;  s.halfLifeS = 7.038e8 * secPerYear; s.decayEnergyMeV = 4.679;   s.primaryDecayMode = DECAYMODE_ALPHA;      break;
        case ISOTOPE_U238:  s.atomicNumberZ = 92U; s.massNumberA = 238U; s.atomicMassU = 238.0507882;  s.halfLifeS = 4.468e9 * secPerYear; s.decayEnergyMeV = 4.270;   s.primaryDecayMode = DECAYMODE_ALPHA;      break;
        case ISOTOPE_PU238: s.atomicNumberZ = 94U; s.massNumberA = 238U; s.atomicMassU = 238.0495599;  s.halfLifeS = 87.7 * secPerYear;    s.decayEnergyMeV = 5.593;   s.primaryDecayMode = DECAYMODE_ALPHA;      break;
        case ISOTOPE_PU239: s.atomicNumberZ = 94U; s.massNumberA = 239U; s.atomicMassU = 239.0521634;  s.halfLifeS = 24110.0 * secPerYear; s.decayEnergyMeV = 5.245;   s.primaryDecayMode = DECAYMODE_ALPHA;      break;
        case ISOTOPE_AM241: s.atomicNumberZ = 95U; s.massNumberA = 241U; s.atomicMassU = 241.0568291;  s.halfLifeS = 432.2 * secPerYear;   s.decayEnergyMeV = 5.638;   s.primaryDecayMode = DECAYMODE_ALPHA;      break;
        default: break;
    }
    return s;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NUCLEAR STRUCTURE, BINDING & REACTIONS                             //
//                                                                         //
//-------------------------------------------------------------------------*/

Float64
CNuclearPhysics::ComputeNuclearRadiusM( UInt32 massNumberA )
{
    if ( massNumberA == 0U ) return 0.0;
    return 1.25e-15 * pow( static_cast< Float64 >( massNumberA ), 1.0 / 3.0 );
}

/*-------------------------------------------------------------------------*/

Float64
CNuclearPhysics::ComputeMassDefectKg( UInt32 atomicNumberZ, UInt32 massNumberA, Float64 actualAtomicMassU )
{
    if ( massNumberA < atomicNumberZ || actualAtomicMassU <= 0.0 ) return 0.0;
    const Float64 mH1U = 1.00782503223;
    const Float64 mNeutronU = 1.00866491595;
    const UInt32 n = massNumberA - atomicNumberZ;
    const Float64 expectedU = static_cast< Float64 >( atomicNumberZ ) * mH1U + static_cast< Float64 >( n ) * mNeutronU;
    return ( expectedU - actualAtomicMassU ) * CQuantumConstants::AtomicMassUnitKg();
}

/*-------------------------------------------------------------------------*/

Float64
CNuclearPhysics::ComputeBindingEnergyMeV( UInt32 atomicNumberZ, UInt32 massNumberA, Float64 actualAtomicMassU )
{
    if ( massNumberA < atomicNumberZ || actualAtomicMassU <= 0.0 ) return 0.0;
    const Float64 mH1U = 1.00782503223;
    const Float64 mNeutronU = 1.00866491595;
    const UInt32 n = massNumberA - atomicNumberZ;
    const Float64 expectedU = static_cast< Float64 >( atomicNumberZ ) * mH1U + static_cast< Float64 >( n ) * mNeutronU;
    return ( expectedU - actualAtomicMassU ) * CQuantumConstants::AtomicMassUnitMeV();
}

/*-------------------------------------------------------------------------*/

Float64
CNuclearPhysics::ComputeBindingEnergyPerNucleonMeV( UInt32 atomicNumberZ, UInt32 massNumberA, Float64 actualAtomicMassU )
{
    if ( massNumberA == 0U ) return 0.0;
    return ComputeBindingEnergyMeV( atomicNumberZ, massNumberA, actualAtomicMassU ) / static_cast< Float64 >( massNumberA );
}

/*-------------------------------------------------------------------------*/

Float64
CNuclearPhysics::ComputeSemiEmpiricalBindingEnergyMeV( UInt32 atomicNumberZ, UInt32 massNumberA )
{
    if ( massNumberA == 0U || atomicNumberZ > massNumberA ) return 0.0;
    /* Bethe-Weizsaecker SEMF standard coefficients (MeV) */
    const Float64 aV = 15.75;
    const Float64 aS = 17.8;
    const Float64 aC = 0.711;
    const Float64 aA = 23.7;
    const Float64 aP = 11.18;

    const Float64 A = static_cast< Float64 >( massNumberA );
    const Float64 Z = static_cast< Float64 >( atomicNumberZ );
    const UInt32 N = massNumberA - atomicNumberZ;
    const Float64 A13 = pow( A, 1.0 / 3.0 );

    Float64 delta = 0.0;
    if ( ( massNumberA & 1U ) == 0U )
    {
        if ( ( atomicNumberZ & 1U ) == 0U && ( N & 1U ) == 0U )
            delta = aP / sqrt( A );
        else
            delta = -aP / sqrt( A );
    }

    return aV * A
         - aS * A13 * A13
         - aC * ( Z * ( Z - 1.0 ) ) / A13
         - aA * ( ( A - 2.0 * Z ) * ( A - 2.0 * Z ) ) / A
         + delta;
}

/*-------------------------------------------------------------------------*/

Float64
CNuclearPhysics::ComputeReactionQValueMeV( Float64 reactantMassSumU, Float64 productMassSumU )
{
    return ( reactantMassSumU - productMassSumU ) * CQuantumConstants::AtomicMassUnitMeV();
}

/*-------------------------------------------------------------------------*/

Float64
CNuclearPhysics::ComputeCoulombBarrierMeV( UInt32 z1, UInt32 a1, UInt32 z2, UInt32 a2 )
{
    if ( z1 == 0U || z2 == 0U || a1 == 0U || a2 == 0U ) return 0.0;
    const Float64 r = ComputeNuclearRadiusM( a1 ) + ComputeNuclearRadiusM( a2 );
    const Float64 e = CQuantumConstants::ElementaryCharge();
    const Float64 joules = CQuantumConstants::CoulombConstantK() * static_cast< Float64 >( z1 ) * static_cast< Float64 >( z2 ) * e * e / r;
    return CQuantumConstants::JouleToMeV( joules );
}

/*-------------------------------------------------------------------------*/

Float64
CNuclearPhysics::ComputeGamowEnergyMeV( UInt32 z1, UInt32 z2, Float64 reducedMassKg )
{
    if ( z1 == 0U || z2 == 0U || reducedMassKg <= 0.0 ) return 0.0;
    const Float64 c = CAstroConstants::SpeedOfLight();
    const Float64 piAlphaZ1Z2 = CAstroConstants::Pi() * CQuantumConstants::FineStructureAlpha() * static_cast< Float64 >( z1 ) * static_cast< Float64 >( z2 );
    const Float64 joules = 2.0 * reducedMassKg * c * c * piAlphaZ1Z2 * piAlphaZ1Z2;
    return CQuantumConstants::JouleToMeV( joules );
}

/*-------------------------------------------------------------------------*/

Float64
CNuclearPhysics::ComputeGamowPeakEnergyMeV( UInt32 z1, UInt32 z2, Float64 reducedMassKg, Float64 tempK )
{
    if ( tempK <= 0.0 ) return 0.0;
    const Float64 egMeV = ComputeGamowEnergyMeV( z1, z2, reducedMassKg );
    const Float64 ktMeV = CQuantumConstants::JouleToMeV( CAstroConstants::BoltzmannK() * tempK );
    return pow( 0.25 * egMeV * ktMeV * ktMeV, 1.0 / 3.0 );
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      RADIOACTIVE DECAY & DATING                                         //
//                                                                         //
//-------------------------------------------------------------------------*/

Float64
CNuclearPhysics::ComputeDecayConstant( Float64 halfLifeS )
{
    if ( halfLifeS <= 0.0 ) return 0.0;
    return 0.69314718055994530942 / halfLifeS;
}

/*-------------------------------------------------------------------------*/

Float64
CNuclearPhysics::ComputeHalfLifeFromDecayConstant( Float64 lambdaPerS )
{
    if ( lambdaPerS <= 0.0 ) return 0.0;
    return 0.69314718055994530942 / lambdaPerS;
}

/*-------------------------------------------------------------------------*/

Float64
CNuclearPhysics::ComputeMeanLifetime( Float64 halfLifeS )
{
    if ( halfLifeS <= 0.0 ) return 0.0;
    return halfLifeS / 0.69314718055994530942;
}

/*-------------------------------------------------------------------------*/

Float64
CNuclearPhysics::ComputeRemainingQuantity( Float64 initialQty, Float64 halfLifeS, Float64 elapsedS )
{
    if ( initialQty <= 0.0 ) return 0.0;
    if ( halfLifeS <= 0.0 || elapsedS <= 0.0 ) return initialQty;
    return initialQty * exp( -ComputeDecayConstant( halfLifeS ) * elapsedS );
}

/*-------------------------------------------------------------------------*/

Float64
CNuclearPhysics::ComputeActivityBq( Float64 nucleiCount, Float64 halfLifeS )
{
    if ( nucleiCount <= 0.0 || halfLifeS <= 0.0 ) return 0.0;
    return ComputeDecayConstant( halfLifeS ) * nucleiCount;
}

/*-------------------------------------------------------------------------*/

Float64
CNuclearPhysics::ComputeActivityCuries( Float64 nucleiCount, Float64 halfLifeS )
{
    return ComputeActivityBq( nucleiCount, halfLifeS ) / CQuantumConstants::BecquerelPerCurie();
}

/*-------------------------------------------------------------------------*/

Float64
CNuclearPhysics::ComputeSpecificActivityBqPerKg( Float64 atomicMassU, Float64 halfLifeS )
{
    if ( atomicMassU <= 0.0 || halfLifeS <= 0.0 ) return 0.0;
    const Float64 nucleiPerKg = 1.0 / ( atomicMassU * CQuantumConstants::AtomicMassUnitKg() );
    return ComputeDecayConstant( halfLifeS ) * nucleiPerKg;
}

/*-------------------------------------------------------------------------*/

Float64
CNuclearPhysics::ComputeDecayHeatPowerW( Float64 activityBq, Float64 decayEnergyMeV )
{
    if ( activityBq <= 0.0 || decayEnergyMeV <= 0.0 ) return 0.0;
    return activityBq * CQuantumConstants::MeVToJoule( decayEnergyMeV );
}

/*-------------------------------------------------------------------------*/

Float64
CNuclearPhysics::ComputeRadiometricAge( Float64 remainingFraction, Float64 halfLifeS )
{
    if ( remainingFraction <= 0.0 || remainingFraction >= 1.0 || halfLifeS <= 0.0 ) return 0.0;
    return -log( remainingFraction ) / ComputeDecayConstant( halfLifeS );
}

/*-------------------------------------------------------------------------*/

Float64
CNuclearPhysics::ComputeDaughterParentAge( Float64 daughterToParentRatio, Float64 halfLifeS )
{
    if ( daughterToParentRatio <= 0.0 || halfLifeS <= 0.0 ) return 0.0;
    return log( 1.0 + daughterToParentRatio ) / ComputeDecayConstant( halfLifeS );
}

/*-------------------------------------------------------------------------*/

Float64
CNuclearPhysics::ComputeEffectiveHalfLife( Float64 physicalHalfLifeS, Float64 biologicalHalfLifeS )
{
    if ( physicalHalfLifeS <= 0.0 && biologicalHalfLifeS <= 0.0 ) return 0.0;
    if ( physicalHalfLifeS <= 0.0 ) return biologicalHalfLifeS;
    if ( biologicalHalfLifeS <= 0.0 ) return physicalHalfLifeS;
    return ( physicalHalfLifeS * biologicalHalfLifeS ) / ( physicalHalfLifeS + biologicalHalfLifeS );
}

/*-------------------------------------------------------------------------*/

bool
CNuclearPhysics::EvaluateBatemanChain( const GUCEF::vector< SBatemanChainNode >& chain, Float64 elapsedS, GUCEF::vector< Float64 >& outNuclei )
{
    const size_t n = chain.size();
    outNuclei.assign( n, 0.0 );
    if ( n == 0U ) return false;
    if ( elapsedS <= 0.0 )
    {
        for ( size_t i = 0U; i < n; ++i )
            outNuclei[ i ] = chain[ i ].initialNuclei;
        return true;
    }

    GUCEF::vector< Float64 > lambda( n, 0.0 );
    for ( size_t i = 0U; i < n; ++i )
        lambda[ i ] = ( chain[ i ].halfLifeS > 0.0 ) ? ComputeDecayConstant( chain[ i ].halfLifeS ) : 0.0;

    /* Check if any pair in the chain has nearly equal decay constants (confluent case) */
    bool hasDegeneracy = false;
    for ( size_t i = 0U; i < n && !hasDegeneracy; ++i )
    {
        for ( size_t j = i + 1U; j < n; ++j )
        {
            if ( lambda[ i ] > 0.0 && lambda[ j ] > 0.0 )
            {
                const Float64 diff = fabs( lambda[ i ] - lambda[ j ] );
                const Float64 scale = ( lambda[ i ] + lambda[ j ] ) * 0.5;
                if ( diff < 1e-6 * scale )
                {
                    hasDegeneracy = true;
                    break;
                }
            }
        }
    }

    if ( !hasDegeneracy )
    {
        /* Exact analytical Bateman superposition over every initial ancestor p <= i */
        for ( size_t p = 0U; p < n; ++p )
        {
            const Float64 np0 = chain[ p ].initialNuclei;
            if ( np0 == 0.0 ) continue;

            Float64 brProd = 1.0;
            Float64 lamProd = 1.0;
            for ( size_t i = p; i < n; ++i )
            {
                if ( i == p )
                {
                    outNuclei[ i ] += np0 * exp( -lambda[ p ] * elapsedS );
                }
                else
                {
                    brProd *= chain[ i - 1U ].branchingRatioToNext;
                    lamProd *= lambda[ i - 1U ];
                    Float64 sum = 0.0;
                    for ( size_t j = p; j <= i; ++j )
                    {
                        Float64 denom = 1.0;
                        for ( size_t k = p; k <= i; ++k )
                        {
                            if ( k != j )
                                denom *= ( lambda[ k ] - lambda[ j ] );
                        }
                        sum += exp( -lambda[ j ] * elapsedS ) / denom;
                    }
                    outNuclei[ i ] += np0 * brProd * lamProd * sum;
                }
            }
        }
        return true;
    }

    /* Degenerate/confluent case: exact scaling-and-squaring matrix exponential via RK4 sub-stepping */
    Float64 maxLam = 0.0;
    for ( size_t i = 0U; i < n; ++i )
    {
        if ( lambda[ i ] > maxLam )
            maxLam = lambda[ i ];
    }
    UInt32 steps = static_cast< UInt32 >( ceil( maxLam * elapsedS * 40.0 ) );
    if ( steps < 64U ) steps = 64U;
    if ( steps > 200000U ) steps = 200000U;
    const Float64 h = elapsedS / static_cast< Float64 >( steps );

    for ( size_t i = 0U; i < n; ++i )
        outNuclei[ i ] = chain[ i ].initialNuclei;

    GUCEF::vector< Float64 > k1( n ), k2( n ), k3( n ), k4( n ), tmp( n );
    for ( UInt32 s = 0U; s < steps; ++s )
    {
        for ( size_t i = 0U; i < n; ++i )
            k1[ i ] = -lambda[ i ] * outNuclei[ i ] + ( ( i > 0U ) ? ( chain[ i - 1U ].branchingRatioToNext * lambda[ i - 1U ] * outNuclei[ i - 1U ] ) : 0.0 );
        for ( size_t i = 0U; i < n; ++i )
            tmp[ i ] = outNuclei[ i ] + 0.5 * h * k1[ i ];
        for ( size_t i = 0U; i < n; ++i )
            k2[ i ] = -lambda[ i ] * tmp[ i ] + ( ( i > 0U ) ? ( chain[ i - 1U ].branchingRatioToNext * lambda[ i - 1U ] * tmp[ i - 1U ] ) : 0.0 );
        for ( size_t i = 0U; i < n; ++i )
            tmp[ i ] = outNuclei[ i ] + 0.5 * h * k2[ i ];
        for ( size_t i = 0U; i < n; ++i )
            k3[ i ] = -lambda[ i ] * tmp[ i ] + ( ( i > 0U ) ? ( chain[ i - 1U ].branchingRatioToNext * lambda[ i - 1U ] * tmp[ i - 1U ] ) : 0.0 );
        for ( size_t i = 0U; i < n; ++i )
            tmp[ i ] = outNuclei[ i ] + h * k3[ i ];
        for ( size_t i = 0U; i < n; ++i )
            k4[ i ] = -lambda[ i ] * tmp[ i ] + ( ( i > 0U ) ? ( chain[ i - 1U ].branchingRatioToNext * lambda[ i - 1U ] * tmp[ i - 1U ] ) : 0.0 );
        for ( size_t i = 0U; i < n; ++i )
            outNuclei[ i ] += ( h / 6.0 ) * ( k1[ i ] + 2.0 * k2[ i ] + 2.0 * k3[ i ] + k4[ i ] );
    }
    return true;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      RADIATION ATTENUATION & DOSIMETRY                                  //
//                                                                         //
//-------------------------------------------------------------------------*/

Float64
CNuclearPhysics::ComputeLinearAttenuationIntensity( Float64 i0, Float64 linearCoeffM1, Float64 thicknessM )
{
    if ( i0 <= 0.0 ) return 0.0;
    if ( linearCoeffM1 <= 0.0 || thicknessM <= 0.0 ) return i0;
    return i0 * exp( -linearCoeffM1 * thicknessM );
}

/*-------------------------------------------------------------------------*/

Float64
CNuclearPhysics::ComputeHalfValueLayer( Float64 linearCoeffM1 )
{
    if ( linearCoeffM1 <= 0.0 ) return 0.0;
    return 0.69314718055994530942 / linearCoeffM1;
}

/*-------------------------------------------------------------------------*/

Float64
CNuclearPhysics::ComputeTenthValueLayer( Float64 linearCoeffM1 )
{
    if ( linearCoeffM1 <= 0.0 ) return 0.0;
    return 2.30258509299404568402 / linearCoeffM1;
}

/*-------------------------------------------------------------------------*/

Float64
CNuclearPhysics::ComputeMassAttenuationIntensity( Float64 i0, Float64 massCoeffM2Kg, Float64 densityKgM3, Float64 thicknessM )
{
    return ComputeLinearAttenuationIntensity( i0, massCoeffM2Kg * densityKgM3, thicknessM );
}

/*-------------------------------------------------------------------------*/

Float64
CNuclearPhysics::ComputeAbsorbedDoseGy( Float64 energyDepositedJ, Float64 massKg )
{
    if ( energyDepositedJ <= 0.0 || massKg <= 0.0 ) return 0.0;
    return energyDepositedJ / massKg;
}

/*-------------------------------------------------------------------------*/

Float64
CNuclearPhysics::ComputeEquivalentDoseSv( Float64 absorbedDoseGy, Float64 radiationWeightFactor )
{
    if ( absorbedDoseGy <= 0.0 || radiationWeightFactor <= 0.0 ) return 0.0;
    return absorbedDoseGy * radiationWeightFactor;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace PHYSICS */
}  /* namespace GUCEF */
