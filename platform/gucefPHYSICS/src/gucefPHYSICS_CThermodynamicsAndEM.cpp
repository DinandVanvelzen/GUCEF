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

#include "gucefPHYSICS_CThermodynamicsAndEM.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace PHYSICS {

/*-------------------------------------------------------------------------//
//                                                                         //
//      THERMODYNAMICS & STATISTICAL MECHANICS                             //
//                                                                         //
//-------------------------------------------------------------------------*/

Float64
CThermodynamicsAndEM::ComputeIdealGasPressure( Float64 moles, Float64 tempK, Float64 volumeM3 )
{
    if ( volumeM3 <= 0.0 || tempK < 0.0 || moles < 0.0 ) return 0.0;
    return ( moles * CAstroConstants::UniversalGasR() * tempK ) / volumeM3;
}

/*-------------------------------------------------------------------------*/

Float64
CThermodynamicsAndEM::ComputeVanDerWaalsPressure( Float64 moles, Float64 tempK, Float64 volumeM3, Float64 a, Float64 b )
{
    const Float64 vEff = volumeM3 - moles * b;
    if ( vEff <= 0.0 || volumeM3 <= 0.0 ) return 0.0;
    return ( moles * CAstroConstants::UniversalGasR() * tempK ) / vEff - a * ( moles * moles ) / ( volumeM3 * volumeM3 );
}

/*-------------------------------------------------------------------------*/

Float64
CThermodynamicsAndEM::ComputeCarnotEfficiency( Float64 hotTempK, Float64 coldTempK )
{
    if ( hotTempK <= 0.0 || coldTempK < 0.0 || coldTempK >= hotTempK ) return 0.0;
    return 1.0 - ( coldTempK / hotTempK );
}

/*-------------------------------------------------------------------------*/

Float64
CThermodynamicsAndEM::ComputeAdiabaticFinalTemp( Float64 t1K, Float64 v1M3, Float64 v2M3, Float64 gamma )
{
    if ( t1K <= 0.0 || v1M3 <= 0.0 || v2M3 <= 0.0 || gamma <= 1.0 ) return 0.0;
    return t1K * pow( v1M3 / v2M3, gamma - 1.0 );
}

/*-------------------------------------------------------------------------*/

Float64
CThermodynamicsAndEM::ComputeAdiabaticFinalPressure( Float64 p1Pa, Float64 v1M3, Float64 v2M3, Float64 gamma )
{
    if ( p1Pa <= 0.0 || v1M3 <= 0.0 || v2M3 <= 0.0 || gamma <= 1.0 ) return 0.0;
    return p1Pa * pow( v1M3 / v2M3, gamma );
}

/*-------------------------------------------------------------------------*/

Float64
CThermodynamicsAndEM::ComputeMaxwellBoltzmannMostProbableSpeed( Float64 particleMassKg, Float64 tempK )
{
    if ( particleMassKg <= 0.0 || tempK <= 0.0 ) return 0.0;
    return sqrt( 2.0 * CAstroConstants::BoltzmannK() * tempK / particleMassKg );
}

/*-------------------------------------------------------------------------*/

Float64
CThermodynamicsAndEM::ComputeMaxwellBoltzmannMeanSpeed( Float64 particleMassKg, Float64 tempK )
{
    if ( particleMassKg <= 0.0 || tempK <= 0.0 ) return 0.0;
    return sqrt( 8.0 * CAstroConstants::BoltzmannK() * tempK / ( CAstroConstants::Pi() * particleMassKg ) );
}

/*-------------------------------------------------------------------------*/

Float64
CThermodynamicsAndEM::ComputeMaxwellBoltzmannRmsSpeed( Float64 particleMassKg, Float64 tempK )
{
    if ( particleMassKg <= 0.0 || tempK <= 0.0 ) return 0.0;
    return sqrt( 3.0 * CAstroConstants::BoltzmannK() * tempK / particleMassKg );
}

/*-------------------------------------------------------------------------*/

Float64
CThermodynamicsAndEM::ComputeMaxwellBoltzmannPDF( Float64 speedMS, Float64 particleMassKg, Float64 tempK )
{
    if ( speedMS < 0.0 || particleMassKg <= 0.0 || tempK <= 0.0 ) return 0.0;
    const Float64 mOver2KT = particleMassKg / ( 2.0 * CAstroConstants::BoltzmannK() * tempK );
    const Float64 pref = 4.0 * CAstroConstants::Pi() * pow( mOver2KT / CAstroConstants::Pi(), 1.5 );
    return pref * speedMS * speedMS * exp( -mOver2KT * speedMS * speedMS );
}

/*-------------------------------------------------------------------------*/

Float64
CThermodynamicsAndEM::ComputeFermiDiracOccupancy( Float64 energyJ, Float64 chemicalPotentialJ, Float64 tempK )
{
    if ( tempK <= 0.0 )
    {
        if ( energyJ < chemicalPotentialJ ) return 1.0;
        if ( energyJ > chemicalPotentialJ ) return 0.0;
        return 0.5;
    }
    const Float64 x = ( energyJ - chemicalPotentialJ ) / ( CAstroConstants::BoltzmannK() * tempK );
    if ( x > 700.0 ) return 0.0;
    if ( x < -700.0 ) return 1.0;
    return 1.0 / ( exp( x ) + 1.0 );
}

/*-------------------------------------------------------------------------*/

Float64
CThermodynamicsAndEM::ComputeBoseEinsteinOccupancy( Float64 energyJ, Float64 chemicalPotentialJ, Float64 tempK )
{
    if ( tempK <= 0.0 || energyJ <= chemicalPotentialJ ) return 0.0;
    const Float64 x = ( energyJ - chemicalPotentialJ ) / ( CAstroConstants::BoltzmannK() * tempK );
    if ( x > 700.0 ) return 0.0;
    return 1.0 / ( exp( x ) - 1.0 );
}

/*-------------------------------------------------------------------------*/

Float64
CThermodynamicsAndEM::ComputeDebyeHeatCapacityPerMol( Float64 tempK, Float64 debyeTempK )
{
    if ( tempK <= 0.0 || debyeTempK <= 0.0 ) return 0.0;
    const Float64 R = CAstroConstants::UniversalGasR();
    const Float64 upper = debyeTempK / tempK;
    if ( upper < 1e-4 )
        return 3.0 * R;

    /* High-accuracy Simpson quadrature for int_0^{theta_D/T} x^4 e^x / (e^x - 1)^2 dx */
    const Float64 lim = ( upper > 50.0 ) ? 50.0 : upper;
    const UInt32 nSeg = 100U;
    const Float64 h = lim / static_cast< Float64 >( nSeg );
    Float64 sum = 0.0;
    for ( UInt32 i = 1U; i <= nSeg; ++i )
    {
        const Float64 x = static_cast< Float64 >( i ) * h;
        const Float64 ex = exp( x );
        const Float64 denom = ex - 1.0;
        const Float64 val = ( denom > 0.0 ) ? ( x * x * x * x * ex / ( denom * denom ) ) : 0.0;
        Float64 w = ( i == nSeg ) ? 1.0 : ( ( i & 1U ) ? 4.0 : 2.0 );
        sum += w * val;
    }
    const Float64 integral = ( h / 3.0 ) * sum;
    return 9.0 * R * pow( tempK / debyeTempK, 3.0 ) * integral;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      ELECTROMAGNETISM & PLASMA PHYSICS                                  //
//                                                                         //
//-------------------------------------------------------------------------*/

CThermodynamicsAndEM::TVec3
CThermodynamicsAndEM::ComputeCoulombForce( Float64 q1C, const TVec3& pos1M, Float64 q2C, const TVec3& pos2M )
{
    const Float64 dx = pos2M.x - pos1M.x;
    const Float64 dy = pos2M.y - pos1M.y;
    const Float64 dz = pos2M.z - pos1M.z;
    const Float64 rSq = dx * dx + dy * dy + dz * dz;
    if ( rSq <= 1e-36 ) return TVec3( 0.0, 0.0, 0.0 );
    const Float64 r = sqrt( rSq );
    const Float64 coeff = ( CQuantumConstants::CoulombConstantK() * q1C * q2C ) / ( rSq * r );
    return TVec3( coeff * dx, coeff * dy, coeff * dz );
}

/*-------------------------------------------------------------------------*/

Float64
CThermodynamicsAndEM::ComputeElectricPotential( Float64 chargeC, Float64 distanceM )
{
    if ( distanceM <= 0.0 ) return 0.0;
    return ( CQuantumConstants::CoulombConstantK() * chargeC ) / distanceM;
}

/*-------------------------------------------------------------------------*/

CThermodynamicsAndEM::TVec3
CThermodynamicsAndEM::ComputeDipoleElectricField( const TVec3& dipoleMomentCm, const TVec3& posM )
{
    const Float64 rSq = posM.x * posM.x + posM.y * posM.y + posM.z * posM.z;
    if ( rSq <= 1e-36 ) return TVec3( 0.0, 0.0, 0.0 );
    const Float64 r = sqrt( rSq );
    const Float64 rHatX = posM.x / r;
    const Float64 rHatY = posM.y / r;
    const Float64 rHatZ = posM.z / r;
    const Float64 pDotR = dipoleMomentCm.x * rHatX + dipoleMomentCm.y * rHatY + dipoleMomentCm.z * rHatZ;
    const Float64 pref = CQuantumConstants::CoulombConstantK() / ( rSq * r );
    return TVec3(
        pref * ( 3.0 * pDotR * rHatX - dipoleMomentCm.x ),
        pref * ( 3.0 * pDotR * rHatY - dipoleMomentCm.y ),
        pref * ( 3.0 * pDotR * rHatZ - dipoleMomentCm.z ) );
}

/*-------------------------------------------------------------------------*/

Float64
CThermodynamicsAndEM::ComputeMagneticFieldInfiniteWire( Float64 currentA, Float64 distanceM )
{
    if ( distanceM <= 0.0 ) return 0.0;
    return ( CQuantumConstants::VacuumPermeability() * currentA ) / ( CAstroConstants::TwoPi() * distanceM );
}

/*-------------------------------------------------------------------------*/

Float64
CThermodynamicsAndEM::ComputePlasmaFrequencyRadS( Float64 electronDensityM3 )
{
    if ( electronDensityM3 <= 0.0 ) return 0.0;
    const Float64 e = CQuantumConstants::ElementaryCharge();
    return sqrt( ( electronDensityM3 * e * e ) / ( CQuantumConstants::VacuumPermittivity() * CQuantumConstants::ElectronMassKg() ) );
}

/*-------------------------------------------------------------------------*/

Float64
CThermodynamicsAndEM::ComputeDebyeLengthM( Float64 electronDensityM3, Float64 electronTempK )
{
    if ( electronDensityM3 <= 0.0 || electronTempK <= 0.0 ) return 0.0;
    const Float64 e = CQuantumConstants::ElementaryCharge();
    return sqrt( ( CQuantumConstants::VacuumPermittivity() * CAstroConstants::BoltzmannK() * electronTempK ) /
                 ( electronDensityM3 * e * e ) );
}

/*-------------------------------------------------------------------------*/

Float64
CThermodynamicsAndEM::ComputeAlfvenSpeedMS( Float64 magneticFieldT, Float64 massDensityKgM3 )
{
    if ( massDensityKgM3 <= 0.0 ) return 0.0;
    return fabs( magneticFieldT ) / sqrt( CQuantumConstants::VacuumPermeability() * massDensityKgM3 );
}

/*-------------------------------------------------------------------------*/

Float64
CThermodynamicsAndEM::ComputeMagneticPressurePa( Float64 magneticFieldT )
{
    return ( magneticFieldT * magneticFieldT ) / ( 2.0 * CQuantumConstants::VacuumPermeability() );
}

/*-------------------------------------------------------------------------*/

Float64
CThermodynamicsAndEM::ComputePlasmaBeta( Float64 thermalPressurePa, Float64 magneticFieldT )
{
    const Float64 pMag = ComputeMagneticPressurePa( magneticFieldT );
    if ( pMag <= 0.0 ) return 0.0;
    return thermalPressurePa / pMag;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      OPTICS & FLUID REGIMES                                             //
//                                                                         //
//-------------------------------------------------------------------------*/

Float64
CThermodynamicsAndEM::ComputeSnellRefractedAngleRad( Float64 n1, Float64 n2, Float64 incidentAngleRad, bool& outTotalInternalReflection )
{
    outTotalInternalReflection = false;
    if ( n1 <= 0.0 || n2 <= 0.0 ) return 0.0;
    const Float64 sinT2 = ( n1 / n2 ) * sin( incidentAngleRad );
    if ( fabs( sinT2 ) > 1.0 )
    {
        outTotalInternalReflection = true;
        return 0.0;
    }
    return asin( sinT2 );
}

/*-------------------------------------------------------------------------*/

Float64
CThermodynamicsAndEM::ComputeBrewsterAngleRad( Float64 n1, Float64 n2 )
{
    if ( n1 <= 0.0 || n2 <= 0.0 ) return 0.0;
    return atan( n2 / n1 );
}

/*-------------------------------------------------------------------------*/

Float64
CThermodynamicsAndEM::ComputeCriticalAngleRad( Float64 n1, Float64 n2 )
{
    if ( n1 <= 0.0 || n2 <= 0.0 || n2 >= n1 ) return 0.0;
    return asin( n2 / n1 );
}

/*-------------------------------------------------------------------------*/

Float64
CThermodynamicsAndEM::ComputeReynoldsNumber( Float64 densityKgM3, Float64 speedMS, Float64 charLengthM, Float64 dynamicViscosityPaS )
{
    if ( dynamicViscosityPaS <= 0.0 ) return 0.0;
    return ( densityKgM3 * fabs( speedMS ) * charLengthM ) / dynamicViscosityPaS;
}

/*-------------------------------------------------------------------------*/

Float64
CThermodynamicsAndEM::ComputeBernoulliPressure( Float64 staticPressurePa, Float64 densityKgM3, Float64 speedMS, Float64 heightM, Float64 gravityMS2 )
{
    return staticPressurePa + 0.5 * densityKgM3 * speedMS * speedMS + densityKgM3 * gravityMS2 * heightM;
}

/*-------------------------------------------------------------------------*/

Float64
CThermodynamicsAndEM::ComputePoiseuilleFlowRate( Float64 pressureDropPa, Float64 pipeRadiusM, Float64 pipeLengthM, Float64 dynamicViscosityPaS )
{
    if ( pipeLengthM <= 0.0 || dynamicViscosityPaS <= 0.0 || pipeRadiusM <= 0.0 ) return 0.0;
    const Float64 r4 = pipeRadiusM * pipeRadiusM * pipeRadiusM * pipeRadiusM;
    return ( CAstroConstants::Pi() * pressureDropPa * r4 ) / ( 8.0 * dynamicViscosityPaS * pipeLengthM );
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace PHYSICS */
}  /* namespace GUCEF */
