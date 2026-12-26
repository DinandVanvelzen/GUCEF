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

#ifndef GUCEF_PHYSICS_CTPHYSICSJOINT_H
#define GUCEF_PHYSICS_CTPHYSICSJOINT_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_PHYSICS_SPHYSICSOBJECTID_H
#include "gucefPHYSICS_SPhysicsObjectId.h"
#define GUCEF_PHYSICS_SPHYSICSOBJECTID_H
#endif /* GUCEF_PHYSICS_SPHYSICSOBJECTID_H ? */

#ifndef GUCEF_PHYSICS_CTJOINTDESCS_H
#include "gucefPHYSICS_CTJointDescs.h"
#define GUCEF_PHYSICS_CTJOINTDESCS_H
#endif /* GUCEF_PHYSICS_CTJOINTDESCS_H ? */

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

template < typename T, typename TPosition > class GUCEF_PHYSICS_TEMPLATE_FORWARD CTPhysicsWorld;

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/** Lightweight generation-checked handle for a joint owned by CTPhysicsWorld (design §4.5, §10) */
template < typename T, typename TPosition = T >
class GUCEF_PHYSICS_TEMPLATE_PUBLIC CTPhysicsJoint
{
    public:

    typedef CTPhysicsWorld< T, TPosition > TWorld;
    typedef MATH::CTVector3D< T > TVector3;

    CTPhysicsJoint( void );
    CTPhysicsJoint( TWorld* world, const SPhysicsObjectId& jointId );
    CTPhysicsJoint( const CTPhysicsJoint& src );
    ~CTPhysicsJoint();

    CTPhysicsJoint& operator=( const CTPhysicsJoint& src );

    bool IsValid( void ) const;
    SPhysicsObjectId GetId( void ) const { return m_jointId; }
    TWorld* GetWorld( void ) const { return m_world; }

    TPhysicsJointType GetType( void ) const;
    SPhysicsObjectId GetBodyIdA( void ) const;
    SPhysicsObjectId GetBodyIdB( void ) const;

    bool IsBroken( void ) const;
    bool IsEnabled( void ) const;
    TPhysicsResult SetEnabled( bool enabled );

    TPhysicsResult SetBreakThresholds( const T& breakForce, const T& breakTorque );
    T GetReactionForce( const T& subStepDt ) const;
    T GetReactionTorque( const T& subStepDt ) const;

    TPhysicsResult SetTargetPosition( const TVector3& targetPosition );
    TPhysicsResult SetMotorTargetVelocity( UInt32 axisIndex, const T& velocity, bool angular = true );
    TPhysicsResult SetMotorTargetPosition( UInt32 axisIndex, const T& position, bool angular = true );
    TPhysicsResult SetLimits( UInt32 axisIndex, const CTJointLimit< T >& limit, bool angular = true );
    TPhysicsResult SetSpring( UInt32 axisIndex, const CTJointSpring< T >& spring, bool angular = true );

    private:

    TWorld* m_world;
    SPhysicsObjectId m_jointId;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      EXPORTED INSTANTIATIONS                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifdef GUCEF_PHYSICS_EXTERN_TEMPLATES_ENABLED
GUCEF_PHYSICS_EXTERN_TEMPLATE_CLASS_PREFIX CTPhysicsJoint< Float32, Float32 >;
GUCEF_PHYSICS_EXTERN_TEMPLATE_CLASS_PREFIX CTPhysicsJoint< Float32, Float64 >;
GUCEF_PHYSICS_EXTERN_TEMPLATE_CLASS_PREFIX CTPhysicsJoint< Float64, Float64 >;
GUCEF_PHYSICS_EXTERN_TEMPLATE_CLASS_PREFIX CTPhysicsJoint< MATH::TFixed32_32, MATH::TFixed32_32 >;
#endif /* GUCEF_PHYSICS_EXTERN_TEMPLATES_ENABLED ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace PHYSICS */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_PHYSICS_CTPHYSICSJOINT_H ? */
