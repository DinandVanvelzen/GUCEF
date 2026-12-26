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

#ifndef GUCEF_PHYSICS_CTPHYSICSTRACKEDVEHICLE_H
#define GUCEF_PHYSICS_CTPHYSICSTRACKEDVEHICLE_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_PHYSICS_CTPHYSICSVEHICLE_H
#include "gucefPHYSICS_CTPhysicsVehicle.h"
#define GUCEF_PHYSICS_CTPHYSICSVEHICLE_H
#endif /* GUCEF_PHYSICS_CTPHYSICSVEHICLE_H ? */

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
 *  Tracked vehicle controller distributing left/right sprocket drive torque across
 *  coupled road wheels with differential skid-steer braking (design §22.3).
 */
template < typename T, typename TPosition = T >
class GUCEF_PHYSICS_TEMPLATE_PUBLIC CTPhysicsTrackedVehicle
{
    public:

    typedef MATH::CTNumericTraits< T > TMathTraits;
    typedef CTPhysicsKindTraits< T > TKind;
    typedef MATH::CTVector3D< T > TVector3;
    typedef SPhysicsWheelDesc< T > TWheelDesc;
    typedef SPhysicsWheelState< T > TWheelState;
    typedef CTPhysicsWorld< T, TPosition > TWorld;

    CTPhysicsTrackedVehicle( void );
    ~CTPhysicsTrackedVehicle();

    void Clear( void );
    void SetChassisBodyId( const SPhysicsObjectId& bodyId ) { m_chassisBodyId = bodyId; }
    const SPhysicsObjectId& GetChassisBodyId( void ) const { return m_chassisBodyId; }

    void SetMaxTrackDriveForce( const T& forceN ) { m_maxTrackForce = forceN; }
    void SetMaxTrackBrakeForce( const T& forceN ) { m_maxBrakeForce = forceN; }
    void SetLateralTrackFriction( const T& mu ) { m_lateralFriction = mu; }

    void AddLeftRoadWheel( const TWheelDesc& desc );
    void AddRightRoadWheel( const TWheelDesc& desc );

    void SetTrackControls( const T& leftThrottle, const T& rightThrottle, const T& leftBrake, const T& rightBrake );

    UInt32 GetLeftWheelCount( void ) const { return static_cast< UInt32 >( m_leftWheels.size() ); }
    UInt32 GetRightWheelCount( void ) const { return static_cast< UInt32 >( m_rightWheels.size() ); }

    void Step( TWorld& world, const T& dt );
    UInt64 ComputeStateHash( void ) const;

    private:

    void StepTrack( TWorld& world,
                    const MATH::CTTransform3D< T, TPosition >& xf,
                    const TVector3& linVel,
                    const TVector3& angVel,
                    const T& throttle,
                    const T& brake,
                    const T& dt,
                    GUCEF::vector< TWheelDesc >& wheels,
                    GUCEF::vector< TWheelState >& states,
                    TVector3& outForce,
                    TVector3& outTorque );

    static T ClampScalar( const T& v, const T& lo, const T& hi );

    SPhysicsObjectId m_chassisBodyId;
    T m_maxTrackForce;
    T m_maxBrakeForce;
    T m_lateralFriction;
    T m_leftThrottle;
    T m_rightThrottle;
    T m_leftBrake;
    T m_rightBrake;
    GUCEF::vector< TWheelDesc > m_leftWheels;
    GUCEF::vector< TWheelState > m_leftStates;
    GUCEF::vector< TWheelDesc > m_rightWheels;
    GUCEF::vector< TWheelState > m_rightStates;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      EXPORTED INSTANTIATIONS                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifdef GUCEF_PHYSICS_EXTERN_TEMPLATES_ENABLED
GUCEF_PHYSICS_EXTERN_TEMPLATE_CLASS_PREFIX CTPhysicsTrackedVehicle< Float32, Float32 >;
GUCEF_PHYSICS_EXTERN_TEMPLATE_CLASS_PREFIX CTPhysicsTrackedVehicle< Float32, Float64 >;
GUCEF_PHYSICS_EXTERN_TEMPLATE_CLASS_PREFIX CTPhysicsTrackedVehicle< Float64, Float64 >;
GUCEF_PHYSICS_EXTERN_TEMPLATE_CLASS_PREFIX CTPhysicsTrackedVehicle< MATH::TFixed32_32, MATH::TFixed32_32 >;
#endif /* GUCEF_PHYSICS_EXTERN_TEMPLATES_ENABLED ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace PHYSICS */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_PHYSICS_CTPHYSICSTRACKEDVEHICLE_H ? */
