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

#ifndef GUCEF_PHYSICS_CTJOINTLIMIT_H
#define GUCEF_PHYSICS_CTJOINTLIMIT_H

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
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/** Shared linear or angular limit configuration for physics joints (design §4.5, §10) */
template < typename T >
class GUCEF_PHYSICS_TEMPLATE_PUBLIC CTJointLimit
{
    public:

    typedef MATH::CTNumericTraits< T > TMathTraits;

    bool m_enabled;
    T m_lower;
    T m_upper;
    T m_stiffness;
    T m_damping;
    T m_restitution;

    CTJointLimit( void )
        : m_enabled( false )
        , m_lower( TMathTraits::Zero() )
        , m_upper( TMathTraits::Zero() )
        , m_stiffness( TMathTraits::Zero() )
        , m_damping( TMathTraits::Zero() )
        , m_restitution( TMathTraits::Zero() )
    {
    }

    CTJointLimit( const T& lower, const T& upper, bool enabled = true )
        : m_enabled( enabled )
        , m_lower( lower )
        , m_upper( upper )
        , m_stiffness( TMathTraits::Zero() )
        , m_damping( TMathTraits::Zero() )
        , m_restitution( TMathTraits::Zero() )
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

#endif /* GUCEF_PHYSICS_CTJOINTLIMIT_H ? */
