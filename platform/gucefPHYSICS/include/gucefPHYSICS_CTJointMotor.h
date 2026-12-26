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

#ifndef GUCEF_PHYSICS_CTJOINTMOTOR_H
#define GUCEF_PHYSICS_CTJOINTMOTOR_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_PHYSICS_CTPHYSICSKINDTRAITS_H
#include "gucefPHYSICS_CTPhysicsKindTraits.h"
#define GUCEF_PHYSICS_CTPHYSICSKINDTRAITS_H
#endif /* GUCEF_PHYSICS_CTPHYSICSKINDTRAITS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace PHYSICS {

/*-------------------------------------------------------------------------//
//                                                                         //
//      ENUMERATIONS                                                       //
//                                                                         //
//-------------------------------------------------------------------------*/

enum EPhysicsJointMotorMode
{
    PHYSICSJOINTMOTOR_NONE = 0     ,
    PHYSICSJOINTMOTOR_VELOCITY     ,
    PHYSICSJOINTMOTOR_POSITION
};
typedef enum EPhysicsJointMotorMode TPhysicsJointMotorMode;

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/** Shared linear or angular motor configuration for physics joints (design §4.5, §10) */
template < typename T >
class GUCEF_PHYSICS_TEMPLATE_PUBLIC CTJointMotor
{
    public:

    typedef MATH::CTNumericTraits< T > TMathTraits;

    TPhysicsJointMotorMode m_mode;
    T m_targetVelocity;
    T m_targetPosition;
    T m_maxForce;
    T m_maxTorque;
    T m_stiffness;
    T m_damping;

    CTJointMotor( void )
        : m_mode( PHYSICSJOINTMOTOR_NONE )
        , m_targetVelocity( TMathTraits::Zero() )
        , m_targetPosition( TMathTraits::Zero() )
        , m_maxForce( TMathTraits::Zero() )
        , m_maxTorque( TMathTraits::Zero() )
        , m_stiffness( TMathTraits::Zero() )
        , m_damping( TMathTraits::Zero() )
    {
    }
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace PHYSICS */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_PHYSICS_CTJOINTMOTOR_H ? */
