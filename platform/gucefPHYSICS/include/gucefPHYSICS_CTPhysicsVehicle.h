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

#ifndef GUCEF_PHYSICS_CTPHYSICSVEHICLE_H
#define GUCEF_PHYSICS_CTPHYSICSVEHICLE_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_PHYSICS_SPHYSICSOBJECTID_H
#include "gucefPHYSICS_SPhysicsObjectId.h"
#define GUCEF_PHYSICS_SPHYSICSOBJECTID_H
#endif /* GUCEF_PHYSICS_SPHYSICSOBJECTID_H ? */

#ifndef GUCEF_PHYSICS_SPHYSICSWHEELDESC_H
#include "gucefPHYSICS_SPhysicsWheelDesc.h"
#define GUCEF_PHYSICS_SPHYSICSWHEELDESC_H
#endif /* GUCEF_PHYSICS_SPHYSICSWHEELDESC_H ? */

#ifndef GUCEF_PHYSICS_SPHYSICSDRIVETRAINDESC_H
#include "gucefPHYSICS_SPhysicsDrivetrainDesc.h"
#define GUCEF_PHYSICS_SPHYSICSDRIVETRAINDESC_H
#endif /* GUCEF_PHYSICS_SPHYSICSDRIVETRAINDESC_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace PHYSICS {

/*-------------------------------------------------------------------------//
//                                                                         //
//      FORWARD DECLARATIONS                                               //
//                                                                         //
//-------------------------------------------------------------------------*/

template < typename T, typename TPosition > class CTPhysicsWorld;

/*-------------------------------------------------------------------------//
//                                                                         //
//      TYPES                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

// GUCEF_STRUCT_JUSTIFIED: runtime wheel telemetry and suspension state
template < typename T >
struct SPhysicsWheelState
{
    typedef MATH::CTNumericTraits< T > TMathTraits;
    typedef MATH::CTVector3D< T > TVector3;

    bool inContact;
    T compression;
    T prevCompression;
    T suspensionForce;
    T spinAngleRad;
    T angularVelocity;
    T steerAngleRad;
    T slipRatio;
    T slipAngleRad;
    T longitudinalForce;
    T lateralForce;
    TVector3 contactPoint;
    TVector3 contactNormal;

    SPhysicsWheelState( void )
        : inContact( false )
        , compression( TMathTraits::Zero() )
        , prevCompression( TMathTraits::Zero() )
        , suspensionForce( TMathTraits::Zero() )
        , spinAngleRad( TMathTraits::Zero() )
        , angularVelocity( TMathTraits::Zero() )
        , steerAngleRad( TMathTraits::Zero() )
        , slipRatio( TMathTraits::Zero() )
        , slipAngleRad( TMathTraits::Zero() )
        , longitudinalForce( TMathTraits::Zero() )
        , lateralForce( TMathTraits::Zero() )
        , contactPoint()
        , contactNormal( TMathTraits::Zero(), TMathTraits::One(), TMathTraits::Zero() )
    {
    }
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  Wheeled vehicle controller with raycast/swept suspension, asymmetric bump/rebound
 *  damping, anti-roll bars, Ackermann steering, Pacejka & Brush tire curves,
 *  engine/gearbox/differential drivetrain, and chassis aerodynamics (design §22.3).
 */
template < typename T, typename TPosition = T >
class GUCEF_PHYSICS_TEMPLATE_PUBLIC CTPhysicsVehicle
{
    public:

    typedef MATH::CTNumericTraits< T > TMathTraits;
    typedef CTPhysicsKindTraits< T > TKind;
    typedef MATH::CTVector3D< T > TVector3;
    typedef SPhysicsWheelDesc< T > TWheelDesc;
    typedef SPhysicsWheelState< T > TWheelState;
    typedef SPhysicsDrivetrainDesc< T > TDrivetrainDesc;
    typedef CTPhysicsWorld< T, TPosition > TWorld;

    CTPhysicsVehicle( void );
    ~CTPhysicsVehicle();

    void Clear( void );
    void SetChassisBodyId( const SPhysicsObjectId& bodyId ) { m_chassisBodyId = bodyId; }
    const SPhysicsObjectId& GetChassisBodyId( void ) const { return m_chassisBodyId; }

    void SetDrivetrain( const TDrivetrainDesc& desc ) { m_drivetrain = desc; }
    const TDrivetrainDesc& GetDrivetrain( void ) const { return m_drivetrain; }

    UInt32 AddWheel( const TWheelDesc& desc );
    UInt32 GetWheelCount( void ) const { return static_cast< UInt32 >( m_wheels.size() ); }
    const TWheelState& GetWheelState( UInt32 wheelIndex ) const { return m_wheelStates[ wheelIndex ]; }

    void SetControls( const T& throttle, const T& brake, const T& handbrake, const T& steerInput );
    void SetGear( Int32 gear ) { m_currentGear = gear; }
    Int32 GetGear( void ) const { return m_currentGear; }
    void SetAutomaticTransmission( bool autoTrans ) { m_autoTransmission = autoTrans; }
    const T& GetEngineRpm( void ) const { return m_engineRpm; }

    /** Exact Ackermann inner/outer steering angles from center steer angle, wheelbase, and track width */
    static void ComputeAckermannAngles( const T& steerAngleRad,
                                        const T& wheelbase,
                                        const T& trackWidth,
                                        T& outInnerRad,
                                        T& outOuterRad );

    /** Evaluates longitudinal force, lateral force, and self-aligning torque using Pacejka or Brush model */
    static void EvaluateTireForce( const SPhysicsTireModelParams< T >& tire,
                                   const T& slipRatio,
                                   const T& slipAngleRad,
                                   const T& normalLoad,
                                   const T& surfaceFriction,
                                   T& outLongForce,
                                   T& outLatForce,
                                   T& outAligningTorque );

    /** Steps suspension queries, drivetrain, tire forces, anti-roll bars, and chassis aero */
    void Step( TWorld& world, const T& dt );

    /** Deterministic state hash over drivetrain & wheel states */
    UInt64 ComputeStateHash( void ) const;

    private:

    T SampleEngineTorque( const T& rpm ) const;
    T GetCurrentGearRatio( void ) const;
    static T ClampScalar( const T& v, const T& lo, const T& hi );
    static T PacejkaFormula( const T& B, const T& C, const T& D, const T& E, const T& x );

    SPhysicsObjectId m_chassisBodyId;
    TDrivetrainDesc m_drivetrain;
    GUCEF::vector< TWheelDesc > m_wheels;
    GUCEF::vector< TWheelState > m_wheelStates;

    T m_throttle;
    T m_brake;
    T m_handbrake;
    T m_steerInput;
    T m_engineRpm;
    Int32 m_currentGear;   /**< -1 reverse, 0 neutral, 1..N forward */
    bool m_autoTransmission;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      EXPORTED INSTANTIATIONS                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifdef GUCEF_PHYSICS_EXTERN_TEMPLATES_ENABLED
GUCEF_PHYSICS_EXTERN_TEMPLATE_CLASS_PREFIX CTPhysicsVehicle< Float32, Float32 >;
GUCEF_PHYSICS_EXTERN_TEMPLATE_CLASS_PREFIX CTPhysicsVehicle< Float32, Float64 >;
GUCEF_PHYSICS_EXTERN_TEMPLATE_CLASS_PREFIX CTPhysicsVehicle< Float64, Float64 >;
GUCEF_PHYSICS_EXTERN_TEMPLATE_CLASS_PREFIX CTPhysicsVehicle< MATH::TFixed32_32, MATH::TFixed32_32 >;
#endif /* GUCEF_PHYSICS_EXTERN_TEMPLATES_ENABLED ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace PHYSICS */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_PHYSICS_CTPHYSICSVEHICLE_H ? */
