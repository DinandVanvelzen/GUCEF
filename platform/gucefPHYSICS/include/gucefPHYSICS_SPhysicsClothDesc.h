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

#ifndef GUCEF_PHYSICS_SPHYSICSCLOTHDESC_H
#define GUCEF_PHYSICS_SPHYSICSCLOTHDESC_H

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

// GUCEF_STRUCT_JUSTIFIED: configuration parameters for XPBD cloth simulation (design §23.2)
template < typename T >
struct SPhysicsClothDesc
{
    typedef CTPhysicsKindTraits< T > TKind;
    typedef MATH::CTNumericTraits< T > TMathTraits;
    typedef MATH::CTVector3D< T > TVector3;

    UInt32 m_subSteps;
    UInt32 m_solverIterations;
    T m_stretchCompliance;
    T m_shearCompliance;
    T m_bendCompliance;
    T m_tetherCompliance;
    T m_tetherMaxScale;
    T m_damping;
    T m_thickness;
    T m_friction;
    T m_dragCoeff;
    T m_liftCoeff;
    T m_airDensity;
    bool m_enableSelfCollision;
    T m_selfCollisionStiffness;
    UInt64 m_layerMask;
    TVector3 m_gravity;

    SPhysicsClothDesc( void )
        : m_subSteps( 4U )
        , m_solverIterations( 4U )
        , m_stretchCompliance( TMathTraits::Zero() )
        , m_shearCompliance( TKind::FromFloat64( 1e-4 ) )
        , m_bendCompliance( TKind::FromFloat64( 0.02 ) )
        , m_tetherCompliance( TMathTraits::Zero() )
        , m_tetherMaxScale( TKind::FromFloat64( 1.05 ) )
        , m_damping( TKind::FromFloat64( 0.02 ) )
        , m_thickness( TKind::FromFloat64( 0.02 ) )
        , m_friction( TKind::FromFloat64( 0.3 ) )
        , m_dragCoeff( TKind::FromFloat64( 0.6 ) )
        , m_liftCoeff( TKind::FromFloat64( 0.2 ) )
        , m_airDensity( TKind::FromFloat64( 1.225 ) )
        , m_enableSelfCollision( false )
        , m_selfCollisionStiffness( TKind::FromFloat64( 0.5 ) )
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

#endif /* GUCEF_PHYSICS_SPHYSICSCLOTHDESC_H ? */
