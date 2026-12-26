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

#ifndef GUCEF_PHYSICS_SPHYSICSFOAMSPRAYPARTICLE_H
#define GUCEF_PHYSICS_SPHYSICSFOAMSPRAYPARTICLE_H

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

enum EPhysicsFoamParticleKind
{
    PHYSICSFOAM_FOAM = 0 ,
    PHYSICSFOAM_SPRAY    ,
    PHYSICSFOAM_BUBBLE
};
typedef enum EPhysicsFoamParticleKind TPhysicsFoamParticleKind;

// GUCEF_STRUCT_JUSTIFIED: read-only emitted foam/spray/bubble record for external renderers (design §25.4)
template < typename T >
struct SPhysicsFoamSprayParticle
{
    MATH::CTVector3D< T > m_position;
    MATH::CTVector3D< T > m_velocity;
    T m_lifeRemaining;
    TPhysicsFoamParticleKind m_kind;
    bool m_active;

    SPhysicsFoamSprayParticle( void )
        : m_position()
        , m_velocity()
        , m_lifeRemaining( MATH::CTNumericTraits< T >::Zero() )
        , m_kind( PHYSICSFOAM_FOAM )
        , m_active( false )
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

#endif /* GUCEF_PHYSICS_SPHYSICSFOAMSPRAYPARTICLE_H ? */
