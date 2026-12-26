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

#ifndef GUCEF_PHYSICS_CAERODYNAMICSANDFLIGHT_H
#define GUCEF_PHYSICS_CAERODYNAMICSANDFLIGHT_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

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

// GUCEF_STRUCT_JUSTIFIED: POD result for a normal shock wave jump
struct SNormalShockResult
{
    Float64 m2;
    Float64 pressureRatio;
    Float64 densityRatio;
    Float64 tempRatio;
    Float64 stagnationPressureRatio;
    bool valid;

    SNormalShockResult( void )
        : m2( 0.0 ), pressureRatio( 1.0 ), densityRatio( 1.0 ), tempRatio( 1.0 ), stagnationPressureRatio( 1.0 ), valid( false ) {}
};

// GUCEF_STRUCT_JUSTIFIED: POD result for a weak oblique shock wave jump
struct SObliqueShockResult
{
    Float64 shockAngleBetaRad;
    Float64 m2;
    Float64 pressureRatio;
    Float64 densityRatio;
    Float64 tempRatio;
    bool valid;

    SObliqueShockResult( void )
        : shockAngleBetaRad( 0.0 ), m2( 0.0 ), pressureRatio( 1.0 ), densityRatio( 1.0 ), tempRatio( 1.0 ), valid( false ) {}
};

// GUCEF_STRUCT_JUSTIFIED: POD 3D ballistic projectile state
struct SBallisticState3D
{
    MATH::CTVector3D< Float64 > position;
    MATH::CTVector3D< Float64 > velocity;
    MATH::CTVector3D< Float64 > angularVelocity;

    SBallisticState3D( void )
        : position( 0.0, 0.0, 0.0 ), velocity( 0.0, 0.0, 0.0 ), angularVelocity( 0.0, 0.0, 0.0 ) {}
};

// GUCEF_STRUCT_JUSTIFIED: POD physical parameters for external ballistics integration
struct SBallisticParams
{
    Float64 massKg;
    Float64 dragCoeff;
    Float64 magnusLiftCoeff;
    Float64 refAreaM2;
    Float64 radiusM;
    Float64 gravityY;
    Float64 airDensityKgM3;
    MATH::CTVector3D< Float64 > windVelocity;
    MATH::CTVector3D< Float64 > earthOmegaVec;

    SBallisticParams( void )
        : massKg( 1.0 )
        , dragCoeff( 0.47 )
        , magnusLiftCoeff( 0.0 )
        , refAreaM2( 0.01 )
        , radiusM( 0.05 )
        , gravityY( -9.80665 )
        , airDensityKgM3( 1.225 )
        , windVelocity( 0.0, 0.0, 0.0 )
        , earthOmegaVec( 0.0, 0.0, 0.0 )
    {
    }
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  Subsonic/supersonic aerodynamics, wing theory, Breguet range equations,
 *  normal/oblique shocks, Prandtl-Meyer expansion, rotorcraft hover, and external ballistics.
 */
class GUCEF_PHYSICS_PUBLIC_CPP CAerodynamicsAndFlight
{
    public:

    typedef MATH::CTVector3D< Float64 > TVec3;

    /* Subsonic & wing theory */
    static Float64 ComputeLiftForceN( Float64 densityKgM3, Float64 speedMS, Float64 wingAreaM2, Float64 liftCoeff );
    static Float64 ComputeDragForceN( Float64 densityKgM3, Float64 speedMS, Float64 refAreaM2, Float64 dragCoeff );
    static Float64 ComputeThinAirfoilCL( Float64 alphaRad );
    static Float64 ComputeInducedDragCoeff( Float64 liftCoeff, Float64 aspectRatio, Float64 oswaldEfficiency );
    static Float64 ComputeFiniteWingLiftSlope( Float64 a0PerRad, Float64 aspectRatio, Float64 oswaldEfficiency = 0.85 );
    static Float64 ComputeMaxLiftToDrag( Float64 cd0, Float64 aspectRatio, Float64 oswaldEfficiency );
    static Float64 ComputeStallSpeedMS( Float64 weightN, Float64 densityKgM3, Float64 wingAreaM2, Float64 clMax );
    static Float64 ComputeBreguetJetRangeM( Float64 cruiseSpeedMS, Float64 tsfcPerS, Float64 liftToDrag, Float64 initialMassKg, Float64 finalMassKg );
    static Float64 ComputeBreguetPropRangeM( Float64 propEfficiency, Float64 sfcKgPerJ, Float64 liftToDrag, Float64 initialMassKg, Float64 finalMassKg );
    static Float64 ComputePrandtlGlauertFactor( Float64 mach );

    /* Supersonic & compressible flow */
    static Float64 ComputeMachConeAngleRad( Float64 mach );
    static SNormalShockResult ComputeNormalShock( Float64 m1, Float64 gamma = 1.4 );
    static Float64 ComputeObliqueShockDeflectionRad( Float64 m1, Float64 shockBetaRad, Float64 gamma = 1.4 );
    static SObliqueShockResult SolveWeakObliqueShock( Float64 m1, Float64 deflectionThetaRad, Float64 gamma = 1.4 );
    static Float64 ComputePrandtlMeyerAngleRad( Float64 mach, Float64 gamma = 1.4 );
    static Float64 InvertPrandtlMeyerMach( Float64 nuRad, Float64 gamma = 1.4 );

    /* Rotorcraft */
    static Float64 ComputeActuatorDiskInducedVelocityMS( Float64 thrustN, Float64 densityKgM3, Float64 diskAreaM2 );
    static Float64 ComputeIdealHoverPowerW( Float64 thrustN, Float64 densityKgM3, Float64 diskAreaM2 );

    /* External ballistics */
    static TVec3   ComputeMagnusForce( Float64 densityKgM3, Float64 refAreaM2, Float64 radiusM, Float64 magnusCoeff, const TVec3& angularVelRadS, const TVec3& relVelMS );
    static TVec3   ComputeCoriolisAcceleration( const TVec3& earthOmegaRadS, const TVec3& velocityMS );
    static void    StepBallisticTrajectoryRK4( SBallisticState3D& state, const SBallisticParams& params, Float64 dtS, UInt32 subSteps = 1U );
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace PHYSICS */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_PHYSICS_CAERODYNAMICSANDFLIGHT_H ? */
