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

#ifndef GUCEF_PHYSICS_CROCKETPROPULSION_H
#define GUCEF_PHYSICS_CROCKETPROPULSION_H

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

// GUCEF_STRUCT_JUSTIFIED: POD specification for one rocket stage
struct SRocketStageSpec
{
    Float64 dryMassKg;
    Float64 propellantMassKg;
    Float64 ispVacuumS;
    Float64 ispSeaLevelS;
    Float64 thrustVacuumN;
    Float64 nozzleExitAreaM2;
    Float64 structuralMassKg;

    SRocketStageSpec( void )
        : dryMassKg( 0.0 )
        , propellantMassKg( 0.0 )
        , ispVacuumS( 0.0 )
        , ispSeaLevelS( 0.0 )
        , thrustVacuumN( 0.0 )
        , nozzleExitAreaM2( 0.0 )
        , structuralMassKg( 0.0 )
    {
    }
};

// GUCEF_STRUCT_JUSTIFIED: POD result for one evaluated rocket stage
struct SRocketStageEvalResult
{
    Float64 initialMassKg;
    Float64 finalMassKg;
    Float64 massRatio;
    Float64 deltaV;
    Float64 burnTimeS;
    Float64 initialTwr;
    Float64 finalTwr;
    Float64 massFlowRateKgS;

    SRocketStageEvalResult( void )
        : initialMassKg( 0.0 )
        , finalMassKg( 0.0 )
        , massRatio( 1.0 )
        , deltaV( 0.0 )
        , burnTimeS( 0.0 )
        , initialTwr( 0.0 )
        , finalTwr( 0.0 )
        , massFlowRateKgS( 0.0 )
    {
    }
};

// GUCEF_STRUCT_JUSTIFIED: aggregate result of evaluating a multi-stage rocket
struct SMultiStageRocketResult
{
    GUCEF::vector< SRocketStageEvalResult > stageResults;
    Float64 totalDeltaV;
    Float64 totalInitialMassKg;
    Float64 totalPropellantMassKg;
    Float64 totalBurnTimeS;
    Float64 payloadFraction;
    bool valid;

    SMultiStageRocketResult( void )
        : stageResults()
        , totalDeltaV( 0.0 )
        , totalInitialMassKg( 0.0 )
        , totalPropellantMassKg( 0.0 )
        , totalBurnTimeS( 0.0 )
        , payloadFraction( 0.0 )
        , valid( false )
    {
    }
};

// GUCEF_STRUCT_JUSTIFIED: POD result of isentropic de Laval supersonic nozzle evaluation
struct SNozzleFlowResult
{
    Float64 exitMach;
    Float64 exitPressurePa;
    Float64 exitTempK;
    Float64 characteristicVelocityCStar;
    Float64 thrustCoeffCF;
    Float64 massFlowRateKgS;
    Float64 thrustN;
    Float64 ispS;
    Float64 effectiveExhaustVelocityMS;
    bool valid;

    SNozzleFlowResult( void )
        : exitMach( 0.0 )
        , exitPressurePa( 0.0 )
        , exitTempK( 0.0 )
        , characteristicVelocityCStar( 0.0 )
        , thrustCoeffCF( 0.0 )
        , massFlowRateKgS( 0.0 )
        , thrustN( 0.0 )
        , ispS( 0.0 )
        , effectiveExhaustVelocityMS( 0.0 )
        , valid( false )
    {
    }
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  Rocket propulsion, Tsiolkovsky & relativistic rocket equations, staging optimization,
 *  isentropic de Laval supersonic nozzle flow, aerothermodynamics, and gravity-gradient torque.
 */
class GUCEF_PHYSICS_PUBLIC_CPP CRocketPropulsion
{
    public:

    /* Tsiolkovsky & relativistic rocket equations */
    static Float64 ComputeEffectiveExhaustVelocity( Float64 ispSeconds, Float64 g0 = 9.80665 );
    static Float64 ComputeSpecificImpulse( Float64 exhaustVelocityMS, Float64 g0 = 9.80665 );
    static Float64 ComputeDeltaV( Float64 exhaustVelocityMS, Float64 initialMassKg, Float64 finalMassKg );
    static Float64 ComputeDeltaVFromIsp( Float64 ispSeconds, Float64 initialMassKg, Float64 finalMassKg, Float64 g0 = 9.80665 );
    static Float64 ComputeMassRatio( Float64 deltaV, Float64 exhaustVelocityMS );
    static Float64 ComputePropellantMassRequired( Float64 deltaV, Float64 exhaustVelocityMS, Float64 dryMassKg );
    static Float64 ComputeInitialMassRequired( Float64 deltaV, Float64 exhaustVelocityMS, Float64 dryMassKg );
    static Float64 ComputeFinalMass( Float64 deltaV, Float64 exhaustVelocityMS, Float64 initialMassKg );
    static Float64 ComputeRelativisticDeltaV( Float64 exhaustVelocityMS, Float64 initialMassKg, Float64 finalMassKg );
    static Float64 ComputeRelativisticMassRatio( Float64 deltaV, Float64 exhaustVelocityMS );

    /* Thrust, burn, staging & losses */
    static Float64 ComputeThrust( Float64 massFlowRateKgS, Float64 exhaustVelocityMS, Float64 exitPressurePa = 0.0, Float64 ambientPressurePa = 0.0, Float64 exitAreaM2 = 0.0 );
    static Float64 ComputeMassFlowRate( Float64 thrustN, Float64 ispSeconds, Float64 g0 = 9.80665 );
    static Float64 ComputeBurnTime( Float64 propellantMassKg, Float64 massFlowRateKgS );
    static Float64 ComputeFiniteBurnDuration( Float64 initialMassKg, Float64 deltaV, Float64 thrustN, Float64 exhaustVelocityMS );
    static Float64 ComputeThrustToWeightRatio( Float64 thrustN, Float64 massKg, Float64 localGravity = 9.80665 );
    static Float64 ComputeGravityLossEstimate( Float64 localGravity, Float64 burnTimeS, Float64 meanPitchFromHorizontalRad );
    static SMultiStageRocketResult EvaluateMultiStage( const GUCEF::vector< SRocketStageSpec >& stages, Float64 payloadMassKg, Float64 ambientPressurePa = 0.0, Float64 localGravity = 9.80665 );
    static bool ComputeOptimalTwoStageDeltaVSplit( Float64 totalDeltaV, Float64 isp1, Float64 isp2, Float64 structuralRatio1, Float64 structuralRatio2, Float64 payloadMassKg, Float64& outDv1, Float64& outDv2, Float64& outTotalInitialMassKg );

    /* De Laval supersonic nozzle flow */
    static Float64 ComputeAreaMachRatio( Float64 mach, Float64 gamma );
    static Float64 SolveSupersonicMachFromAreaRatio( Float64 expansionRatio, Float64 gamma );
    static SNozzleFlowResult ComputeNozzlePerformance( Float64 chamberPressurePa, Float64 chamberTempK, Float64 ambientPressurePa, Float64 throatAreaM2, Float64 expansionRatio, Float64 gamma, Float64 molarMassKgPerMol );

    /* Aerothermodynamics & attitude torque */
    static Float64 ComputeDynamicPressure( Float64 densityKgM3, Float64 speedMS );
    static Float64 ComputeBallisticCoefficient( Float64 massKg, Float64 dragCoeff, Float64 refAreaM2 );
    static Float64 ComputeSuttonGravesHeatFlux( Float64 densityKgM3, Float64 speedMS, Float64 noseRadiusM, Float64 planetK = 1.7415e-4 );
    static Float64 ComputeRadiativeEquilibriumTemp( Float64 heatFluxWM2, Float64 emissivity = 0.85 );
    static MATH::CTVector3D< Float64 > ComputeGravityGradientTorque( Float64 mu, const MATH::CTVector3D< Float64 >& bodyFrameRadiusVec, const MATH::CTVector3D< Float64 >& principalInertiaDiag );
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace PHYSICS */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_PHYSICS_CROCKETPROPULSION_H ? */
