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

#ifndef GUCEF_PHYSICS_SPHYSICSWHEELDESC_H
#define GUCEF_PHYSICS_SPHYSICSWHEELDESC_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_MATH_CTVECTOR3D_H
#include "gucefMATH_CTVector3D.h"
#define GUCEF_MATH_CTVECTOR3D_H
#endif /* GUCEF_MATH_CTVECTOR3D_H ? */

#ifndef GUCEF_PHYSICS_SPHYSICSTIREMODELPARAMS_H
#include "gucefPHYSICS_SPhysicsTireModelParams.h"
#define GUCEF_PHYSICS_SPHYSICSTIREMODELPARAMS_H
#endif /* GUCEF_PHYSICS_SPHYSICSTIREMODELPARAMS_H ? */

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

// GUCEF_STRUCT_JUSTIFIED: value-type descriptor for one vehicle wheel & suspension strut (design §22.3)
template < typename T >
struct SPhysicsWheelDesc
{
    typedef CTPhysicsKindTraits< T > TKind;
    typedef MATH::CTNumericTraits< T > TMathTraits;
    typedef MATH::CTVector3D< T > TVector3;

    TVector3 m_localAttachment;
    TVector3 m_suspensionDir;
    T m_restLength;
    T m_maxTravel;
    T m_radius;
    T m_springStiffness;
    T m_bumpDamping;
    T m_reboundDamping;
    T m_bumpStopStiffness;
    T m_steerFactor;           /**< 1 for front steerable, 0 for rear */
    bool m_isDriven;
    bool m_isHandbrake;
    T m_maxBrakeTorque;
    Int32 m_antiRollPartnerIndex;
    T m_antiRollStiffness;
    bool m_useSweptCast;
    SPhysicsTireModelParams< T > m_tire;

    SPhysicsWheelDesc( void )
        : m_localAttachment()
        , m_suspensionDir( TMathTraits::Zero(), -TMathTraits::One(), TMathTraits::Zero() )
        , m_restLength( TKind::FromFloat64( 0.45 ) )
        , m_maxTravel( TKind::FromFloat64( 0.25 ) )
        , m_radius( TKind::FromFloat64( 0.35 ) )
        , m_springStiffness( TKind::FromFloat64( 35000.0 ) )
        , m_bumpDamping( TKind::FromFloat64( 3500.0 ) )
        , m_reboundDamping( TKind::FromFloat64( 4500.0 ) )
        , m_bumpStopStiffness( TKind::FromFloat64( 100000.0 ) )
        , m_steerFactor( TMathTraits::Zero() )
        , m_isDriven( true )
        , m_isHandbrake( false )
        , m_maxBrakeTorque( TKind::FromFloat64( 2500.0 ) )
        , m_antiRollPartnerIndex( -1 )
        , m_antiRollStiffness( TKind::FromFloat64( 5000.0 ) )
        , m_useSweptCast( false )
        , m_tire()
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

#endif /* GUCEF_PHYSICS_SPHYSICSWHEELDESC_H ? */
