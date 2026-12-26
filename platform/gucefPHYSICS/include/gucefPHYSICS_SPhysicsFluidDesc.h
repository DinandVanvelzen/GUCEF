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

#ifndef GUCEF_PHYSICS_SPHYSICSFLUIDDESC_H
#define GUCEF_PHYSICS_SPHYSICSFLUIDDESC_H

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

// GUCEF_STRUCT_JUSTIFIED: simulation parameters for PBF/SPH fluid and granular solver (design §25)
template < typename T >
struct SPhysicsFluidDesc
{
    typedef CTPhysicsKindTraits< T > TKind;
    typedef MATH::CTNumericTraits< T > TMathTraits;
    typedef MATH::CTVector3D< T > TVector3;

    UInt32 m_subSteps;
    UInt32 m_solverIterations;
    T m_smoothingRadius;
    T m_relaxationEpsilon;
    T m_tensileK;
    UInt32 m_tensileN;
    T m_tensileDqFraction;
    T m_maxVelocity;
    T m_boundaryFriction;
    bool m_useContainerBounds;
    TVector3 m_boundsMin;
    TVector3 m_boundsMax;
    TVector3 m_gravity;
    UInt32 m_maxFoamParticles;
    T m_foamVelocityThreshold;
    T m_foamVorticityThreshold;
    T m_foamLifetime;
    UInt64 m_layerMask;

    SPhysicsFluidDesc( void )
        : m_subSteps( 2U )
        , m_solverIterations( 4U )
        , m_smoothingRadius( TKind::FromFloat64( 0.2 ) )
        , m_relaxationEpsilon( TKind::FromFloat64( 5.0 ) )
        , m_tensileK( TKind::FromFloat64( 0.0001 ) )
        , m_tensileN( 4U )
        , m_tensileDqFraction( TKind::FromFloat64( 0.2 ) )
        , m_maxVelocity( TKind::FromFloat64( 25.0 ) )
        , m_boundaryFriction( TKind::FromFloat64( 0.3 ) )
        , m_useContainerBounds( true )
        , m_boundsMin( TKind::FromFloat64( -5.0 ), TMathTraits::Zero(), TKind::FromFloat64( -5.0 ) )
        , m_boundsMax( TKind::FromFloat64( 5.0 ), TKind::FromFloat64( 10.0 ), TKind::FromFloat64( 5.0 ) )
        , m_gravity( TMathTraits::Zero(), TKind::FromFloat64( -9.81 ), TMathTraits::Zero() )
        , m_maxFoamParticles( 256U )
        , m_foamVelocityThreshold( TKind::FromFloat64( 3.0 ) )
        , m_foamVorticityThreshold( TKind::FromFloat64( 5.0 ) )
        , m_foamLifetime( TKind::FromFloat64( 1.5 ) )
        , m_layerMask( 0xFFFFFFFFFFFFFFFFULL )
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

#endif /* GUCEF_PHYSICS_SPHYSICSFLUIDDESC_H ? */
