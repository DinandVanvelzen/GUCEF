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
#include <float.h>

#include "gucefPHYSICS_CRocketPropulsion.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace PHYSICS {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

Float64
CRocketPropulsion::ComputeEffectiveExhaustVelocity( Float64 ispSeconds, Float64 g0 )
{
    if ( ispSeconds <= 0.0 || g0 <= 0.0 )
        return 0.0;
    return ispSeconds * g0;
}

/*-------------------------------------------------------------------------*/

Float64
CRocketPropulsion::ComputeSpecificImpulse( Float64 exhaustVelocityMS, Float64 g0 )
{
    if ( exhaustVelocityMS <= 0.0 || g0 <= 0.0 )
        return 0.0;
    return exhaustVelocityMS / g0;
}

/*-------------------------------------------------------------------------*/

Float64
CRocketPropulsion::ComputeDeltaV( Float64 exhaustVelocityMS, Float64 initialMassKg, Float64 finalMassKg )
{
    if ( exhaustVelocityMS <= 0.0 || initialMassKg <= 0.0 || finalMassKg <= 0.0 || initialMassKg < finalMassKg )
        return 0.0;
    return exhaustVelocityMS * log( initialMassKg / finalMassKg );
}

/*-------------------------------------------------------------------------*/

Float64
CRocketPropulsion::ComputeDeltaVFromIsp( Float64 ispSeconds, Float64 initialMassKg, Float64 finalMassKg, Float64 g0 )
{
    return ComputeDeltaV( ComputeEffectiveExhaustVelocity( ispSeconds, g0 ), initialMassKg, finalMassKg );
}

/*-------------------------------------------------------------------------*/

Float64
CRocketPropulsion::ComputeMassRatio( Float64 deltaV, Float64 exhaustVelocityMS )
{
    if ( exhaustVelocityMS <= 0.0 )
        return 1.0;
    if ( deltaV <= 0.0 )
        return 1.0;
    return exp( deltaV / exhaustVelocityMS );
}

/*-------------------------------------------------------------------------*/

Float64
CRocketPropulsion::ComputePropellantMassRequired( Float64 deltaV, Float64 exhaustVelocityMS, Float64 dryMassKg )
{
    if ( deltaV <= 0.0 || exhaustVelocityMS <= 0.0 || dryMassKg <= 0.0 )
        return 0.0;
    return dryMassKg * ( exp( deltaV / exhaustVelocityMS ) - 1.0 );
}

/*-------------------------------------------------------------------------*/

Float64
CRocketPropulsion::ComputeInitialMassRequired( Float64 deltaV, Float64 exhaustVelocityMS, Float64 dryMassKg )
{
    if ( exhaustVelocityMS <= 0.0 || dryMassKg <= 0.0 )
        return 0.0;
    if ( deltaV <= 0.0 )
        return dryMassKg;
    return dryMassKg * exp( deltaV / exhaustVelocityMS );
}

/*-------------------------------------------------------------------------*/

Float64
CRocketPropulsion::ComputeFinalMass( Float64 deltaV, Float64 exhaustVelocityMS, Float64 initialMassKg )
{
    if ( exhaustVelocityMS <= 0.0 || initialMassKg <= 0.0 )
        return 0.0;
    if ( deltaV <= 0.0 )
        return initialMassKg;
    return initialMassKg * exp( -deltaV / exhaustVelocityMS );
}

/*-------------------------------------------------------------------------*/

Float64
CRocketPropulsion::ComputeRelativisticDeltaV( Float64 exhaustVelocityMS, Float64 initialMassKg, Float64 finalMassKg )
{
    if ( exhaustVelocityMS <= 0.0 || initialMassKg <= 0.0 || finalMassKg <= 0.0 || initialMassKg < finalMassKg )
        return 0.0;
    const Float64 c = CAstroConstants::SpeedOfLight();
    const Float64 ve = ( exhaustVelocityMS > c ) ? c : exhaustVelocityMS;
    const Float64 arg = ( ve / c ) * log( initialMassKg / finalMassKg );
    return c * tanh( arg );
}

/*-------------------------------------------------------------------------*/

Float64
CRocketPropulsion::ComputeRelativisticMassRatio( Float64 deltaV, Float64 exhaustVelocityMS )
{
    const Float64 c = CAstroConstants::SpeedOfLight();
    if ( exhaustVelocityMS <= 0.0 || deltaV <= 0.0 || deltaV >= c )
        return 0.0;
    const Float64 ve = ( exhaustVelocityMS > c ) ? c : exhaustVelocityMS;
    const Float64 beta = deltaV / c;
    const Float64 rapidity = 0.5 * log( ( 1.0 + beta ) / ( 1.0 - beta ) );
    return exp( ( c / ve ) * rapidity );
}

/*-------------------------------------------------------------------------*/

Float64
CRocketPropulsion::ComputeThrust( Float64 massFlowRateKgS, Float64 exhaustVelocityMS, Float64 exitPressurePa, Float64 ambientPressurePa, Float64 exitAreaM2 )
{
    if ( massFlowRateKgS <= 0.0 )
        return 0.0;
    return massFlowRateKgS * exhaustVelocityMS + ( exitPressurePa - ambientPressurePa ) * exitAreaM2;
}

/*-------------------------------------------------------------------------*/

Float64
CRocketPropulsion::ComputeMassFlowRate( Float64 thrustN, Float64 ispSeconds, Float64 g0 )
{
    const Float64 ve = ComputeEffectiveExhaustVelocity( ispSeconds, g0 );
    if ( thrustN <= 0.0 || ve <= 0.0 )
        return 0.0;
    return thrustN / ve;
}

/*-------------------------------------------------------------------------*/

Float64
CRocketPropulsion::ComputeBurnTime( Float64 propellantMassKg, Float64 massFlowRateKgS )
{
    if ( propellantMassKg <= 0.0 || massFlowRateKgS <= 0.0 )
        return 0.0;
    return propellantMassKg / massFlowRateKgS;
}

/*-------------------------------------------------------------------------*/

Float64
CRocketPropulsion::ComputeFiniteBurnDuration( Float64 initialMassKg, Float64 deltaV, Float64 thrustN, Float64 exhaustVelocityMS )
{
    if ( initialMassKg <= 0.0 || deltaV <= 0.0 || thrustN <= 0.0 || exhaustVelocityMS <= 0.0 )
        return 0.0;
    return ( initialMassKg * exhaustVelocityMS / thrustN ) * ( 1.0 - exp( -deltaV / exhaustVelocityMS ) );
}

/*-------------------------------------------------------------------------*/

Float64
CRocketPropulsion::ComputeThrustToWeightRatio( Float64 thrustN, Float64 massKg, Float64 localGravity )
{
    if ( massKg <= 0.0 || localGravity <= 0.0 )
        return 0.0;
    return thrustN / ( massKg * localGravity );
}

/*-------------------------------------------------------------------------*/

Float64
CRocketPropulsion::ComputeGravityLossEstimate( Float64 localGravity, Float64 burnTimeS, Float64 meanPitchFromHorizontalRad )
{
    if ( localGravity <= 0.0 || burnTimeS <= 0.0 )
        return 0.0;
    return localGravity * burnTimeS * sin( meanPitchFromHorizontalRad );
}

/*-------------------------------------------------------------------------*/

SMultiStageRocketResult
CRocketPropulsion::EvaluateMultiStage( const GUCEF::vector< SRocketStageSpec >& stages, Float64 payloadMassKg, Float64 ambientPressurePa, Float64 localGravity )
{
    SMultiStageRocketResult result;
    if ( stages.empty() || payloadMassKg < 0.0 )
        return result;

    const UInt32 stageCount = static_cast< UInt32 >( stages.size() );
    result.stageResults.resize( stageCount );

    const Float64 g0 = CAstroConstants::StandardGravity();
    const Float64 seaLevelP = 101325.0;
    Float64 pRatio = ( seaLevelP > 0.0 ) ? ( ambientPressurePa / seaLevelP ) : 0.0;
    if ( pRatio < 0.0 ) pRatio = 0.0;
    if ( pRatio > 1.0 ) pRatio = 1.0;

    Float64 carriedMass = payloadMassKg;
    Float64 totalDeltaV = 0.0;
    Float64 totalProp = 0.0;
    Float64 totalBurn = 0.0;

    /* Walk from top stage (highest index) down to booster (index 0) */
    for ( Int32 idx = static_cast< Int32 >( stageCount ) - 1; idx >= 0; --idx )
    {
        const SRocketStageSpec& spec = stages[ static_cast< size_t >( idx ) ];
        const Float64 dry = ( spec.dryMassKg > 0.0 ) ? spec.dryMassKg : spec.structuralMassKg;
        if ( dry < 0.0 || spec.propellantMassKg < 0.0 || spec.ispVacuumS <= 0.0 )
            return result;

        const Float64 mFinal = carriedMass + dry;
        const Float64 mInit = mFinal + spec.propellantMassKg;
        if ( mFinal <= 0.0 || mInit <= 0.0 )
            return result;

        const Float64 ispEff = ( spec.ispSeaLevelS > 0.0 )
            ? ( spec.ispVacuumS + ( spec.ispSeaLevelS - spec.ispVacuumS ) * pRatio )
            : spec.ispVacuumS;
        const Float64 veVac = spec.ispVacuumS * g0;
        const Float64 veEff = ispEff * g0;

        Float64 mdot = 0.0;
        Float64 thrustEff = 0.0;
        if ( spec.thrustVacuumN > 0.0 && veVac > 0.0 )
        {
            mdot = spec.thrustVacuumN / veVac;
            if ( spec.nozzleExitAreaM2 > 0.0 )
                thrustEff = spec.thrustVacuumN - ambientPressurePa * spec.nozzleExitAreaM2;
            else
                thrustEff = mdot * veEff;
        }

        SRocketStageEvalResult& eval = result.stageResults[ static_cast< size_t >( idx ) ];
        eval.initialMassKg = mInit;
        eval.finalMassKg = mFinal;
        eval.massRatio = mInit / mFinal;
        eval.deltaV = ( mInit > mFinal ) ? ( veEff * log( eval.massRatio ) ) : 0.0;
        eval.massFlowRateKgS = mdot;
        eval.burnTimeS = ( mdot > 0.0 ) ? ( spec.propellantMassKg / mdot ) : 0.0;
        eval.initialTwr = ( localGravity > 0.0 ) ? ( thrustEff / ( mInit * localGravity ) ) : 0.0;
        eval.finalTwr = ( localGravity > 0.0 ) ? ( thrustEff / ( mFinal * localGravity ) ) : 0.0;

        totalDeltaV += eval.deltaV;
        totalProp += spec.propellantMassKg;
        totalBurn += eval.burnTimeS;
        carriedMass = mInit;
    }

    result.totalDeltaV = totalDeltaV;
    result.totalInitialMassKg = carriedMass;
    result.totalPropellantMassKg = totalProp;
    result.totalBurnTimeS = totalBurn;
    result.payloadFraction = ( carriedMass > 0.0 ) ? ( payloadMassKg / carriedMass ) : 0.0;
    result.valid = true;
    return result;
}

/*-------------------------------------------------------------------------*/

/* Internal helper class for two-stage optimization */
class CRocketStageOptimizerHelper
{
    public:

    static Float64 EvalInitialMass( Float64 dv1, Float64 totalDv, Float64 ve1, Float64 ve2, Float64 eps1, Float64 eps2, Float64 payloadMass )
    {
        const Float64 dv2 = totalDv - dv1;
        if ( dv1 <= 0.0 || dv2 <= 0.0 )
            return DBL_MAX;

        const Float64 e1 = exp( dv1 / ve1 );
        const Float64 e2 = exp( dv2 / ve2 );

        const Float64 denom2 = 1.0 - eps2 * e2;
        const Float64 denom1 = 1.0 - eps1 * e1;
        if ( denom2 <= 1e-12 || denom1 <= 1e-12 )
            return DBL_MAX;

        const Float64 m02 = payloadMass * ( 1.0 - eps2 ) * e2 / denom2;
        const Float64 m01 = m02 * ( 1.0 - eps1 ) * e1 / denom1;
        if ( m01 <= 0.0 || m02 <= 0.0 )
            return DBL_MAX;
        return m01;
    }
};

/*-------------------------------------------------------------------------*/

bool
CRocketPropulsion::ComputeOptimalTwoStageDeltaVSplit(
    Float64 totalDeltaV,
    Float64 isp1,
    Float64 isp2,
    Float64 structuralRatio1,
    Float64 structuralRatio2,
    Float64 payloadMassKg,
    Float64& outDv1,
    Float64& outDv2,
    Float64& outTotalInitialMassKg )
{
    outDv1 = 0.0;
    outDv2 = 0.0;
    outTotalInitialMassKg = 0.0;

    if ( totalDeltaV <= 0.0 || isp1 <= 0.0 || isp2 <= 0.0 || payloadMassKg <= 0.0 )
        return false;
    if ( structuralRatio1 <= 0.0 || structuralRatio1 >= 1.0 || structuralRatio2 <= 0.0 || structuralRatio2 >= 1.0 )
        return false;

    const Float64 g0 = CAstroConstants::StandardGravity();
    const Float64 ve1 = isp1 * g0;
    const Float64 ve2 = isp2 * g0;

    const Float64 maxDv1 = -ve1 * log( structuralRatio1 );
    const Float64 maxDv2 = -ve2 * log( structuralRatio2 );
    Float64 low = totalDeltaV - maxDv2;
    if ( low < 0.0 ) low = 0.0;
    Float64 high = maxDv1;
    if ( high > totalDeltaV ) high = totalDeltaV;

    if ( low >= high )
        return false;

    const Float64 epsMargin = ( high - low ) * 1e-6;
    low += epsMargin;
    high -= epsMargin;
    if ( low >= high )
        return false;

    /* Golden-section minimization of unimodal total initial mass m0(dv1) */
    const Float64 invPhi = 0.6180339887498948482;
    Float64 c = high - invPhi * ( high - low );
    Float64 d = low + invPhi * ( high - low );
    Float64 fc = CRocketStageOptimizerHelper::EvalInitialMass( c, totalDeltaV, ve1, ve2, structuralRatio1, structuralRatio2, payloadMassKg );
    Float64 fd = CRocketStageOptimizerHelper::EvalInitialMass( d, totalDeltaV, ve1, ve2, structuralRatio1, structuralRatio2, payloadMassKg );

    for ( UInt32 iter = 0U; iter < 120U; ++iter )
    {
        if ( ( high - low ) < 1e-7 * ( totalDeltaV + 1.0 ) )
            break;
        if ( fc < fd )
        {
            high = d;
            d = c;
            fd = fc;
            c = high - invPhi * ( high - low );
            fc = CRocketStageOptimizerHelper::EvalInitialMass( c, totalDeltaV, ve1, ve2, structuralRatio1, structuralRatio2, payloadMassKg );
        }
        else
        {
            low = c;
            c = d;
            fc = fd;
            d = low + invPhi * ( high - low );
            fd = CRocketStageOptimizerHelper::EvalInitialMass( d, totalDeltaV, ve1, ve2, structuralRatio1, structuralRatio2, payloadMassKg );
        }
    }

    const Float64 bestDv1 = 0.5 * ( low + high );
    const Float64 bestMass = CRocketStageOptimizerHelper::EvalInitialMass( bestDv1, totalDeltaV, ve1, ve2, structuralRatio1, structuralRatio2, payloadMassKg );
    if ( bestMass >= DBL_MAX * 0.5 )
        return false;

    outDv1 = bestDv1;
    outDv2 = totalDeltaV - bestDv1;
    outTotalInitialMassKg = bestMass;
    return true;
}

/*-------------------------------------------------------------------------*/

Float64
CRocketPropulsion::ComputeAreaMachRatio( Float64 mach, Float64 gamma )
{
    if ( mach <= 0.0 || gamma <= 1.0 )
        return 0.0;
    const Float64 gp1 = gamma + 1.0;
    const Float64 gm1 = gamma - 1.0;
    const Float64 term = ( 2.0 / gp1 ) * ( 1.0 + 0.5 * gm1 * mach * mach );
    const Float64 exponent = gp1 / ( 2.0 * gm1 );
    return ( 1.0 / mach ) * pow( term, exponent );
}

/*-------------------------------------------------------------------------*/

Float64
CRocketPropulsion::SolveSupersonicMachFromAreaRatio( Float64 expansionRatio, Float64 gamma )
{
    if ( expansionRatio < 1.0 || gamma <= 1.0 )
        return 1.0;
    if ( expansionRatio == 1.0 )
        return 1.0;

    /* Bracket strictly on supersonic branch M > 1 */
    Float64 lo = 1.0 + 1e-6;
    Float64 hi = 2.0;
    while ( ComputeAreaMachRatio( hi, gamma ) < expansionRatio && hi < 200.0 )
    {
        hi *= 2.0;
    }

    Float64 m = 0.5 * ( lo + hi );
    if ( expansionRatio > 1.5 )
        m = 1.5 + 0.5 * log( expansionRatio );
    if ( m <= lo || m >= hi )
        m = 0.5 * ( lo + hi );

    const Float64 gp1 = gamma + 1.0;
    const Float64 gm1 = gamma - 1.0;

    for ( UInt32 iter = 0U; iter < 60U; ++iter )
    {
        const Float64 f = ComputeAreaMachRatio( m, gamma ) - expansionRatio;
        if ( fabs( f ) < 1e-12 * expansionRatio )
            break;

        if ( f < 0.0 ) lo = m; else hi = m;

        const Float64 m2 = m * m;
        const Float64 ar = f + expansionRatio;
        /* d(A/A*)/dM = (A/A*) * (M^2 - 1) / (M * (1 + (gamma-1)/2 * M^2)) */
        const Float64 df = ar * ( m2 - 1.0 ) / ( m * ( 1.0 + 0.5 * gm1 * m2 ) );
        Float64 mNext = ( fabs( df ) > 1e-15 ) ? ( m - f / df ) : ( 0.5 * ( lo + hi ) );
        if ( mNext <= lo || mNext >= hi )
            mNext = 0.5 * ( lo + hi );
        m = mNext;
        (void) gp1;
    }

    return m;
}

/*-------------------------------------------------------------------------*/

SNozzleFlowResult
CRocketPropulsion::ComputeNozzlePerformance(
    Float64 chamberPressurePa,
    Float64 chamberTempK,
    Float64 ambientPressurePa,
    Float64 throatAreaM2,
    Float64 expansionRatio,
    Float64 gamma,
    Float64 molarMassKgPerMol )
{
    SNozzleFlowResult res;
    if ( chamberPressurePa <= 0.0 || chamberTempK <= 0.0 || throatAreaM2 <= 0.0 ||
         expansionRatio < 1.0 || gamma <= 1.0 || molarMassKgPerMol <= 0.0 )
        return res;

    const Float64 R = CAstroConstants::UniversalGasR() / molarMassKgPerMol;
    const Float64 gp1 = gamma + 1.0;
    const Float64 gm1 = gamma - 1.0;

    const Float64 me = SolveSupersonicMachFromAreaRatio( expansionRatio, gamma );
    const Float64 tempFactor = 1.0 + 0.5 * gm1 * me * me;
    const Float64 pe = chamberPressurePa * pow( tempFactor, -gamma / gm1 );
    const Float64 te = chamberTempK / tempFactor;

    const Float64 gammaFunc = sqrt( gamma ) * pow( 2.0 / gp1, gp1 / ( 2.0 * gm1 ) );
    const Float64 cStar = sqrt( R * chamberTempK ) / gammaFunc;
    const Float64 mdot = ( chamberPressurePa * throatAreaM2 ) / cStar;

    const Float64 pressureRatio = pe / chamberPressurePa;
    const Float64 cfMomentum = sqrt( ( 2.0 * gamma * gamma / gm1 ) *
                                     pow( 2.0 / gp1, gp1 / gm1 ) *
                                     ( 1.0 - pow( pressureRatio, gm1 / gamma ) ) );
    const Float64 cfPressure = ( ( pe - ambientPressurePa ) / chamberPressurePa ) * expansionRatio;
    const Float64 cf = cfMomentum + cfPressure;

    const Float64 thrust = cf * chamberPressurePa * throatAreaM2;
    const Float64 veEff = ( mdot > 0.0 ) ? ( thrust / mdot ) : 0.0;
    const Float64 isp = veEff / CAstroConstants::StandardGravity();

    res.exitMach = me;
    res.exitPressurePa = pe;
    res.exitTempK = te;
    res.characteristicVelocityCStar = cStar;
    res.thrustCoeffCF = cf;
    res.massFlowRateKgS = mdot;
    res.thrustN = thrust;
    res.ispS = isp;
    res.effectiveExhaustVelocityMS = veEff;
    res.valid = true;
    return res;
}

/*-------------------------------------------------------------------------*/

Float64
CRocketPropulsion::ComputeDynamicPressure( Float64 densityKgM3, Float64 speedMS )
{
    if ( densityKgM3 <= 0.0 )
        return 0.0;
    return 0.5 * densityKgM3 * speedMS * speedMS;
}

/*-------------------------------------------------------------------------*/

Float64
CRocketPropulsion::ComputeBallisticCoefficient( Float64 massKg, Float64 dragCoeff, Float64 refAreaM2 )
{
    const Float64 denom = dragCoeff * refAreaM2;
    if ( massKg <= 0.0 || denom <= 0.0 )
        return 0.0;
    return massKg / denom;
}

/*-------------------------------------------------------------------------*/

Float64
CRocketPropulsion::ComputeSuttonGravesHeatFlux( Float64 densityKgM3, Float64 speedMS, Float64 noseRadiusM, Float64 planetK )
{
    if ( densityKgM3 <= 0.0 || speedMS <= 0.0 || noseRadiusM <= 0.0 || planetK <= 0.0 )
        return 0.0;
    return planetK * sqrt( densityKgM3 / noseRadiusM ) * ( speedMS * speedMS * speedMS );
}

/*-------------------------------------------------------------------------*/

Float64
CRocketPropulsion::ComputeRadiativeEquilibriumTemp( Float64 heatFluxWM2, Float64 emissivity )
{
    if ( heatFluxWM2 <= 0.0 || emissivity <= 0.0 )
        return 0.0;
    return pow( heatFluxWM2 / ( emissivity * CAstroConstants::StefanBoltzmann() ), 0.25 );
}

/*-------------------------------------------------------------------------*/

MATH::CTVector3D< Float64 >
CRocketPropulsion::ComputeGravityGradientTorque(
    Float64 mu,
    const MATH::CTVector3D< Float64 >& bodyFrameRadiusVec,
    const MATH::CTVector3D< Float64 >& principalInertiaDiag )
{
    const Float64 rSq = bodyFrameRadiusVec.x * bodyFrameRadiusVec.x +
                        bodyFrameRadiusVec.y * bodyFrameRadiusVec.y +
                        bodyFrameRadiusVec.z * bodyFrameRadiusVec.z;
    if ( mu <= 0.0 || rSq <= 1e-12 )
        return MATH::CTVector3D< Float64 >( 0.0, 0.0, 0.0 );

    const Float64 r = sqrt( rSq );
    const Float64 coeff = ( 3.0 * mu ) / ( rSq * rSq * r );
    const MATH::CTVector3D< Float64 > ir(
        principalInertiaDiag.x * bodyFrameRadiusVec.x,
        principalInertiaDiag.y * bodyFrameRadiusVec.y,
        principalInertiaDiag.z * bodyFrameRadiusVec.z );
    const MATH::CTVector3D< Float64 > crossVec = bodyFrameRadiusVec.Cross( ir );
    return MATH::CTVector3D< Float64 >( coeff * crossVec.x, coeff * crossVec.y, coeff * crossVec.z );
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace PHYSICS */
}  /* namespace GUCEF */
