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

#ifndef GUCEF_PHYSICS_SPHYSICSJOINTDRIVEPARAMS_H
#define GUCEF_PHYSICS_SPHYSICSJOINTDRIVEPARAMS_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_MATH_CTNUMERICTRAITS_H
#include "gucefMATH_CTNumericTraits.h"
#define GUCEF_MATH_CTNUMERICTRAITS_H
#endif /* GUCEF_MATH_CTNUMERICTRAITS_H ? */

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

// GUCEF_STRUCT_JUSTIFIED: value-type PD drive parameter block for active ragdolls & articulation joints
template < typename T >
struct SPhysicsJointDriveParams
{
    typedef MATH::CTNumericTraits< T > TMathTraits;

    T m_linearStiffness;
    T m_linearDamping;
    T m_angularStiffness;
    T m_angularDamping;
    T m_maxForce;
    T m_maxTorque;
    T m_gravityCompensation;
    T m_positionStrength;
    T m_velocityStrength;

    SPhysicsJointDriveParams( void )
        : m_linearStiffness( TMathTraits::Zero() )
        , m_linearDamping( TMathTraits::Zero() )
        , m_angularStiffness( TMathTraits::FromInt32( 100 ) )
        , m_angularDamping( TMathTraits::FromInt32( 15 ) )
        , m_maxForce( TMathTraits::FromInt32( 1000 ) )
        , m_maxTorque( TMathTraits::FromInt32( 1000 ) )
        , m_gravityCompensation( TMathTraits::Zero() )
        , m_positionStrength( TMathTraits::One() )
        , m_velocityStrength( TMathTraits::One() )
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

#endif /* GUCEF_PHYSICS_SPHYSICSJOINTDRIVEPARAMS_H ? */
