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

#ifndef GUCEF_PHYSICS_CTRACKANDPINIONJOINTDESC_H
#define GUCEF_PHYSICS_CTRACKANDPINIONJOINTDESC_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_PHYSICS_CTJOINTDESCBASE_H
#include "gucefPHYSICS_CTJointDescBase.h"
#define GUCEF_PHYSICS_CTJOINTDESCBASE_H
#endif /* GUCEF_PHYSICS_CTJOINTDESCBASE_H ? */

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

/**
 *  Rack-and-pinion joint coupling body A rotation around pinionAxis to body B linear
 *  translation along rackAxis:
 *      theta_pinion - ratio * d_rack = const  (enforced as w_pinion - ratio * v_rack = 0).
 *  design §21.2.
 */
template < typename T >
class GUCEF_PHYSICS_TEMPLATE_PUBLIC CTRackAndPinionJointDesc : public CTJointDescBase< T >
{
    public:

    typedef MATH::CTNumericTraits< T > TMathTraits;
    typedef MATH::CTVector3D< T > TVector3;

    SPhysicsObjectId m_pinionJointId;
    SPhysicsObjectId m_rackJointId;
    T m_ratio;
    TVector3 m_pinionAxis;
    TVector3 m_rackAxis;
    T m_compliance;

    CTRackAndPinionJointDesc( void )
        : CTJointDescBase< T >( PHYSICSJOINT_RACK_AND_PINION )
        , m_pinionJointId( SPhysicsObjectId::Invalid() )
        , m_rackJointId( SPhysicsObjectId::Invalid() )
        , m_ratio( TMathTraits::One() )
        , m_pinionAxis( TMathTraits::Zero(), TMathTraits::Zero(), TMathTraits::One() )
        , m_rackAxis( TMathTraits::One(), TMathTraits::Zero(), TMathTraits::Zero() )
        , m_compliance( TMathTraits::Zero() )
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

#endif /* GUCEF_PHYSICS_CTRACKANDPINIONJOINTDESC_H ? */
