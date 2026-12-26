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

#ifndef GUCEF_PHYSICS_SPHYSICSROPEDESC_H
#define GUCEF_PHYSICS_SPHYSICSROPEDESC_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_MATH_CTVECTOR3D_H
#include "gucefMATH_CTVector3D.h"
#define GUCEF_MATH_CTVECTOR3D_H
#endif /* GUCEF_MATH_CTVECTOR3D_H ? */

#ifndef GUCEF_MATH_CTNUMERICTRAITS_H
#include "gucefMATH_CTNumericTraits.h"
#define GUCEF_MATH_CTNUMERICTRAITS_H
#endif /* GUCEF_MATH_CTNUMERICTRAITS_H ? */

#ifndef GUCEF_PHYSICS_MACROS_H
#include "gucefPHYSICS_macros.h"
#define GUCEF_PHYSICS_MACROS_H
#endif /* GUCEF_PHYSICS_MACROS_H ? */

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
//      TYPES                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

// GUCEF_STRUCT_JUSTIFIED: configuration parameters for Cosserat rod rope/cable simulation (design §23.3)
template < typename T >
struct SPhysicsRopeDesc
{
    typedef CTPhysicsKindTraits< T > TKind;
    typedef MATH::CTNumericTraits< T > TMathTraits;
    typedef MATH::CTVector3D< T > TVector3;

    UInt32 m_subSteps;
    UInt32 m_solverIterations;
    T m_stretchCompliance;
    T m_shearCompliance;
    T m_bendCompliance;
    T m_twistCompliance;
    T m_damping;
    T m_angularDamping;
    T m_radius;
    T m_friction;
    T m_breakForce;
    UInt64 m_layerMask;
    TVector3 m_gravity;

    SPhysicsRopeDesc( void )
        : m_subSteps( 6U )
        , m_solverIterations( 6U )
        , m_stretchCompliance( TKind::FromFloat64( 1e-6 ) )
        , m_shearCompliance( TKind::FromFloat64( 1e-5 ) )
        , m_bendCompliance( TKind::FromFloat64( 0.01 ) )
        , m_twistCompliance( TKind::FromFloat64( 0.01 ) )
        , m_damping( TKind::FromFloat64( 0.02 ) )
        , m_angularDamping( TKind::FromFloat64( 0.02 ) )
        , m_radius( TKind::FromFloat64( 0.02 ) )
        , m_friction( TKind::FromFloat64( 0.4 ) )
        , m_breakForce( TMathTraits::Zero() )
        , m_layerMask( 0xFFFFFFFFFFFFFFFFULL )
        , m_gravity( TMathTraits::Zero(), TKind::FromFloat64( -9.81 ), TMathTraits::Zero() )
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

#endif /* GUCEF_PHYSICS_SPHYSICSROPEDESC_H ? */
