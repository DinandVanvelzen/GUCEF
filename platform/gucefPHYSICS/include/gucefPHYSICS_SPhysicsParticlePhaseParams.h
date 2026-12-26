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

#ifndef GUCEF_PHYSICS_SPHYSICSPARTICLEPHASEPARAMS_H
#define GUCEF_PHYSICS_SPHYSICSPARTICLEPHASEPARAMS_H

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

// GUCEF_STRUCT_JUSTIFIED: physical parameters for one liquid or granular particle phase (design §25.1)
template < typename T >
struct SPhysicsParticlePhaseParams
{
    typedef CTPhysicsKindTraits< T > TKind;
    typedef MATH::CTNumericTraits< T > TMathTraits;

    bool m_isGranular;
    T m_restDensity;
    T m_particleMass;
    T m_particleRadius;
    T m_viscosity;
    T m_vorticityStrength;
    T m_surfaceTension;
    T m_staticFriction;
    T m_dynamicFriction;
    T m_cohesion;
    T m_restitution;

    SPhysicsParticlePhaseParams( void )
        : m_isGranular( false )
        , m_restDensity( TKind::FromFloat64( 1000.0 ) )
        , m_particleMass( TMathTraits::One() )
        , m_particleRadius( TKind::FromFloat64( 0.05 ) )
        , m_viscosity( TKind::FromFloat64( 0.02 ) )
        , m_vorticityStrength( TKind::FromFloat64( 0.05 ) )
        , m_surfaceTension( TMathTraits::Zero() )
        , m_staticFriction( TKind::FromFloat64( 0.7 ) )
        , m_dynamicFriction( TKind::FromFloat64( 0.5 ) )
        , m_cohesion( TKind::FromFloat64( 0.02 ) )
        , m_restitution( TKind::FromFloat64( 0.1 ) )
    {
    }

    static SPhysicsParticlePhaseParams Water( void )
    {
        SPhysicsParticlePhaseParams p;
        p.m_isGranular = false;
        p.m_restDensity = TKind::FromFloat64( 1000.0 );
        p.m_particleMass = TKind::FromFloat64( 1.0 );
        p.m_particleRadius = TKind::FromFloat64( 0.05 );
        p.m_viscosity = TKind::FromFloat64( 0.02 );
        p.m_vorticityStrength = TKind::FromFloat64( 0.05 );
        return p;
    }

    static SPhysicsParticlePhaseParams GranularSand( void )
    {
        SPhysicsParticlePhaseParams p;
        p.m_isGranular = true;
        p.m_restDensity = TKind::FromFloat64( 1600.0 );
        p.m_particleMass = TKind::FromFloat64( 1.2 );
        p.m_particleRadius = TKind::FromFloat64( 0.06 );
        p.m_viscosity = TMathTraits::Zero();
        p.m_vorticityStrength = TMathTraits::Zero();
        p.m_staticFriction = TKind::FromFloat64( 0.85 );
        p.m_dynamicFriction = TKind::FromFloat64( 0.65 );
        p.m_cohesion = TKind::FromFloat64( 0.05 );
        p.m_restitution = TKind::FromFloat64( 0.05 );
        return p;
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

#endif /* GUCEF_PHYSICS_SPHYSICSPARTICLEPHASEPARAMS_H ? */
