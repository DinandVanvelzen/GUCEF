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

#ifndef GUCEF_PHYSICS_SPHYSICSSOFTBODYDESC_H
#define GUCEF_PHYSICS_SPHYSICSSOFTBODYDESC_H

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

enum EPhysicsSoftBodyConstitutiveModel
{
    PHYSICSSOFTBODY_NEO_HOOKEAN = 0 ,
    PHYSICSSOFTBODY_STVK
};
typedef enum EPhysicsSoftBodyConstitutiveModel TPhysicsSoftBodyConstitutiveModel;

// GUCEF_STRUCT_JUSTIFIED: configuration parameters for tetrahedral FEM soft body simulation (design §23.4)
template < typename T >
struct SPhysicsSoftBodyDesc
{
    typedef CTPhysicsKindTraits< T > TKind;
    typedef MATH::CTNumericTraits< T > TMathTraits;
    typedef MATH::CTVector3D< T > TVector3;

    TPhysicsSoftBodyConstitutiveModel m_model;
    UInt32 m_subSteps;
    UInt32 m_solverIterations;
    T m_youngsModulus;
    T m_poissonsRatio;
    T m_damping;
    T m_friction;
    T m_thickness;
    bool m_enablePlasticity;
    T m_yieldThreshold;
    T m_creepRate;
    T m_maxPlasticity;
    UInt64 m_layerMask;
    TVector3 m_gravity;

    SPhysicsSoftBodyDesc( void )
        : m_model( PHYSICSSOFTBODY_NEO_HOOKEAN )
        , m_subSteps( 6U )
        , m_solverIterations( 6U )
        , m_youngsModulus( TKind::FromFloat64( 5000.0 ) )
        , m_poissonsRatio( TKind::FromFloat64( 0.35 ) )
        , m_damping( TKind::FromFloat64( 0.02 ) )
        , m_friction( TKind::FromFloat64( 0.4 ) )
        , m_thickness( TKind::FromFloat64( 0.01 ) )
        , m_enablePlasticity( false )
        , m_yieldThreshold( TKind::FromFloat64( 0.15 ) )
        , m_creepRate( TKind::FromFloat64( 0.3 ) )
        , m_maxPlasticity( TKind::FromFloat64( 0.5 ) )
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

#endif /* GUCEF_PHYSICS_SPHYSICSSOFTBODYDESC_H ? */
