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

#ifndef GUCEF_PHYSICS_SPHYSICSTIREMODELPARAMS_H
#define GUCEF_PHYSICS_SPHYSICSTIREMODELPARAMS_H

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
//      TYPES                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

enum EPhysicsTireModel
{
    PHYSICSTIRE_PACEJKA = 0 ,
    PHYSICSTIRE_BRUSH
};
typedef enum EPhysicsTireModel TPhysicsTireModel;

// GUCEF_STRUCT_JUSTIFIED: value-type tire friction curve parameters (Pacejka & Brush; design §22.3)
template < typename T >
struct SPhysicsTireModelParams
{
    typedef CTPhysicsKindTraits< T > TKind;

    TPhysicsTireModel m_model;

    /* Pacejka Magic Formula coefficients */
    T m_longB;
    T m_longC;
    T m_longD;
    T m_longE;
    T m_latB;
    T m_latC;
    T m_latD;
    T m_latE;

    /* Brush tire model parameters */
    T m_longStiffness;       /**< C_kappa */
    T m_latStiffness;        /**< C_alpha */
    T m_staticFriction;
    T m_kineticFriction;
    T m_pneumaticTrail;

    /* Common */
    T m_rollingResistance;

    SPhysicsTireModelParams( void )
        : m_model( PHYSICSTIRE_PACEJKA )
        , m_longB( TKind::FromFloat64( 10.0 ) )
        , m_longC( TKind::FromFloat64( 1.9 ) )
        , m_longD( TKind::FromFloat64( 1.0 ) )
        , m_longE( TKind::FromFloat64( 0.97 ) )
        , m_latB( TKind::FromFloat64( 8.0 ) )
        , m_latC( TKind::FromFloat64( 1.3 ) )
        , m_latD( TKind::FromFloat64( 1.0 ) )
        , m_latE( TKind::FromFloat64( -1.0 ) )
        , m_longStiffness( TKind::FromFloat64( 12.0 ) )
        , m_latStiffness( TKind::FromFloat64( 8.0 ) )
        , m_staticFriction( TKind::FromFloat64( 1.1 ) )
        , m_kineticFriction( TKind::FromFloat64( 0.9 ) )
        , m_pneumaticTrail( TKind::FromFloat64( 0.04 ) )
        , m_rollingResistance( TKind::FromFloat64( 0.015 ) )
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

#endif /* GUCEF_PHYSICS_SPHYSICSTIREMODELPARAMS_H ? */
