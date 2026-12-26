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

#ifndef GUCEF_PHYSICS_CNBODYSPACESIMULATOR_H
#define GUCEF_PHYSICS_CNBODYSPACESIMULATOR_H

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

#ifndef GUCEF_PHYSICS_CROCKETPROPULSION_H
#include "gucefPHYSICS_CRocketPropulsion.h"
#define GUCEF_PHYSICS_CROCKETPROPULSION_H
#endif /* GUCEF_PHYSICS_CROCKETPROPULSION_H ? */

#ifndef GUCEF_PHYSICS_CPLANETARYATMOSPHERE_H
#include "gucefPHYSICS_CPlanetaryAtmosphere.h"
#define GUCEF_PHYSICS_CPLANETARYATMOSPHERE_H
#endif /* GUCEF_PHYSICS_CPLANETARYATMOSPHERE_H ? */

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

enum ENBodyIntegrator
{
    NBODYINTEGRATOR_VELOCITY_VERLET = 0 ,
    NBODYINTEGRATOR_YOSHIDA4            ,
    NBODYINTEGRATOR_RK4
};
typedef enum ENBodyIntegrator TNBodyIntegrator;

// GUCEF_STRUCT_JUSTIFIED: POD descriptor for one gravitational N-body particle/body
struct SNBodyDesc
{
    MATH::CTVector3D< Float64 > position;
    MATH::CTVector3D< Float64 > velocity;
    Float64 massKg;
    Float64 radiusM;
    Float64 dragCoeff;
    Float64 refAreaM2;
    bool fixed;

    SNBodyDesc( void )
        : position( 0.0, 0.0, 0.0 )
        , velocity( 0.0, 0.0, 0.0 )
        , massKg( 0.0 )
        , radiusM( 0.0 )
        , dragCoeff( 0.0 )
        , refAreaM2( 0.0 )
        , fixed( false )
    {
    }
};

// GUCEF_STRUCT_JUSTIFIED: POD energy and momentum diagnostics for an N-body system
struct SNBodyEnergyMetrics
{
    Float64 kineticEnergy;
    Float64 potentialEnergy;
    Float64 totalEnergy;
    MATH::CTVector3D< Float64 > totalAngularMomentum;
    MATH::CTVector3D< Float64 > centerOfMass;

    SNBodyEnergyMetrics( void )
        : kineticEnergy( 0.0 )
        , potentialEnergy( 0.0 )
        , totalEnergy( 0.0 )
        , totalAngularMomentum( 0.0, 0.0, 0.0 )
        , centerOfMass( 0.0, 0.0, 0.0 )
    {
    }
};

// GUCEF_STRUCT_JUSTIFIED: POD descriptor for a multi-stage rocket trajectory simulation
struct SRocketFlightVehicleDesc
{
    SCelestialBodyParams planet;
    GUCEF::vector< SRocketStageSpec > stages;
    Float64 payloadMassKg;
    Float64 dragCoeff;
    Float64 refAreaM2;
    bool useUS76Atmosphere;
    bool useExponentialAtmosphere;
    bool enableJ2;
    Float64 gravityTurnStartAltitudeM;
    Float64 gravityTurnEndAltitudeM;
    Float64 targetPitchAtEndRad;       /* pitch from horizontal at end of gravity turn */
    MATH::CTVector3D< Float64 > azimuthUnitDir; /* horizontal downrange unit direction */

    SRocketFlightVehicleDesc( void )
        : planet( CCelestialBodyCatalog::GetBody( CELESTIALBODY_EARTH ) )
        , stages()
        , payloadMassKg( 1000.0 )
        , dragCoeff( 0.35 )
        , refAreaM2( 10.0 )
        , useUS76Atmosphere( true )
        , useExponentialAtmosphere( false )
        , enableJ2( false )
        , gravityTurnStartAltitudeM( 1500.0 )
        , gravityTurnEndAltitudeM( 80000.0 )
        , targetPitchAtEndRad( 0.0 )
        , azimuthUnitDir( 0.0, 1.0, 0.0 )
    {
    }
};

// GUCEF_STRUCT_JUSTIFIED: POD instantaneous rocket flight state
struct SRocketFlightState
{
    MATH::CTVector3D< Float64 > position;
    MATH::CTVector3D< Float64 > velocity;
    Float64 timeS;
    Float64 currentMassKg;
    Float64 propellantRemainingKg;
    UInt32 currentStageIndex;
    bool burnoutReached;

    SRocketFlightState( void )
        : position( 0.0, 0.0, 0.0 )
        , velocity( 0.0, 0.0, 0.0 )
        , timeS( 0.0 )
        , currentMassKg( 0.0 )
        , propellantRemainingKg( 0.0 )
        , currentStageIndex( 0U )
        , burnoutReached( false )
    {
    }
};

// GUCEF_STRUCT_JUSTIFIED: POD cumulative flight telemetry for a rocket trajectory simulation
struct SRocketFlightTelemetry
{
    Float64 altitudeM;
    Float64 speedMS;
    Float64 machNumber;
    Float64 dynamicPressurePa;
    Float64 maxQPa;
    Float64 peakGLoad;
    Float64 gravityLossMS;
    Float64 dragLossMS;
    Float64 totalDeltaVAppliedMS;
    Float64 apoapsisAltitudeM;
    Float64 periapsisAltitudeM;
    UInt32 currentStageIndex;
    Float64 propellantRemainingKg;
    bool burnoutReached;

    SRocketFlightTelemetry( void )
        : altitudeM( 0.0 )
        , speedMS( 0.0 )
        , machNumber( 0.0 )
        , dynamicPressurePa( 0.0 )
        , maxQPa( 0.0 )
        , peakGLoad( 0.0 )
        , gravityLossMS( 0.0 )
        , dragLossMS( 0.0 )
        , totalDeltaVAppliedMS( 0.0 )
        , apoapsisAltitudeM( 0.0 )
        , periapsisAltitudeM( 0.0 )
        , currentStageIndex( 0U )
        , propellantRemainingKg( 0.0 )
        , burnoutReached( false )
    {
    }
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  Symplectic (Velocity Verlet, Yoshida 4th-order) and RK4 gravitational N-body simulator.
 *  Dispatches PHYSICS.NBodyGravity.F64 via MATH::CMathBatchDispatcher when enabled.
 */
class GUCEF_PHYSICS_PUBLIC_CPP CNBodySpaceSimulator
{
    public:

    typedef MATH::CTVector3D< Float64 > TVec3;

    CNBodySpaceSimulator( void );
    ~CNBodySpaceSimulator();

    void SetGravitationalConstant( Float64 g );
    Float64 GetGravitationalConstant( void ) const { return m_gravitationalConstant; }

    void SetSofteningLength( Float64 softeningM );
    Float64 GetSofteningLength( void ) const { return m_softeningLength; }

    void SetIntegrator( TNBodyIntegrator integrator ) { m_integrator = integrator; }
    TNBodyIntegrator GetIntegrator( void ) const { return m_integrator; }

    void SetUseBatchDispatcher( bool enabled ) { m_useBatchDispatcher = enabled; }
    bool GetUseBatchDispatcher( void ) const { return m_useBatchDispatcher; }

    void Clear( void );
    UInt32 AddBody( const SNBodyDesc& desc );
    UInt32 GetBodyCount( void ) const { return static_cast< UInt32 >( m_mass.size() ); }

    TVec3 GetBodyPosition( UInt32 index ) const;
    TVec3 GetBodyVelocity( UInt32 index ) const;
    TVec3 GetBodyAcceleration( UInt32 index ) const;
    Float64 GetBodyMass( UInt32 index ) const;

    void ComputeAccelerations( GUCEF::vector< Float64 >& outAcc ) const;
    void Step( Float64 dtSeconds, UInt32 subSteps = 1U );
    SNBodyEnergyMetrics ComputeEnergyAndMomentum( void ) const;

    private:

    void StepVelocityVerlet( Float64 dt );
    void StepYoshida4( Float64 dt );
    void StepRK4( Float64 dt );
    void ComputeAccelerationsForState( const GUCEF::vector< Float64 >& pos, GUCEF::vector< Float64 >& outAcc ) const;

    Float64 m_gravitationalConstant;
    Float64 m_softeningLength;
    TNBodyIntegrator m_integrator;
    bool m_useBatchDispatcher;

    GUCEF::vector< Float64 > m_pos;
    GUCEF::vector< Float64 > m_vel;
    GUCEF::vector< Float64 > m_acc;
    GUCEF::vector< Float64 > m_mass;
    GUCEF::vector< Float64 > m_radius;
    GUCEF::vector< Float64 > m_dragCoeff;
    GUCEF::vector< Float64 > m_refArea;
    GUCEF::vector< UInt8 >   m_fixed;
};

/*-------------------------------------------------------------------------*/

/**
 *  3D multi-stage rocket trajectory simulator with RK4 integration,
 *  atmospheric drag (US76 or exponential), ambient-pressure thrust/Isp interpolation,
 *  automatic stage separation, optional J2 perturbation, and gravity-turn guidance.
 */
class GUCEF_PHYSICS_PUBLIC_CPP CRocketTrajectorySimulator
{
    public:

    typedef MATH::CTVector3D< Float64 > TVec3;

    CRocketTrajectorySimulator( void );
    ~CRocketTrajectorySimulator();

    void Initialize( const SRocketFlightVehicleDesc& desc, const TVec3& initialPos, const TVec3& initialVel );
    void Step( Float64 dtSeconds, UInt32 subSteps = 1U );

    const SRocketFlightState& GetState( void ) const { return m_state; }
    const SRocketFlightTelemetry& GetTelemetry( void ) const { return m_telemetry; }
    const SRocketFlightVehicleDesc& GetVehicleDesc( void ) const { return m_desc; }

    private:

    Float64 ComputeCarriedMassAboveStage( UInt32 stageIdx ) const;
    void EvaluateDerivatives( const TVec3& pos, const TVec3& vel, Float64 massKg, UInt32 stageIdx, bool burning, TVec3& outDPos, TVec3& outDVel, Float64& outDMass, Float64& outThrustAccelMag, Float64& outDragAccelMag, Float64& outGravLossRate ) const;
    SAtmosphereSample SampleAtmosphere( Float64 altitudeM ) const;
    TVec3 ComputeThrustDirection( const TVec3& pos, const TVec3& vel, Float64 altitudeM ) const;
    void UpdateTelemetry( Float64 lastDragAccel, Float64 lastGravLossRate, Float64 lastThrustAccel, Float64 dt );

    SRocketFlightVehicleDesc m_desc;
    SRocketFlightState m_state;
    SRocketFlightTelemetry m_telemetry;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace PHYSICS */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_PHYSICS_CNBODYSPACESIMULATOR_H ? */
