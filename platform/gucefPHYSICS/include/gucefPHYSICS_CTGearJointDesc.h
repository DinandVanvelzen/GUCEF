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

#ifndef GUCEF_PHYSICS_CTGEARJOINTDESC_H
#define GUCEF_PHYSICS_CTGEARJOINTDESC_H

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
 *  Gear joint coupling two revolute (hinge) or prismatic (slider) motions:
 *      qA + ratio * qB = const  (enforced as vA + ratio * vB = 0 with soft compliance).
 *  design §21.2.
 */
template < typename T >
class GUCEF_PHYSICS_TEMPLATE_PUBLIC CTGearJointDesc : public CTJointDescBase< T >
{
    public:

    typedef MATH::CTNumericTraits< T > TMathTraits;
    typedef MATH::CTVector3D< T > TVector3;

    SPhysicsObjectId m_jointIdA;
    SPhysicsObjectId m_jointIdB;
    T m_ratio;
    bool m_isPrismaticA;
    bool m_isPrismaticB;
    TVector3 m_axisA;
    TVector3 m_axisB;
    T m_compliance;

    CTGearJointDesc( void )
        : CTJointDescBase< T >( PHYSICSJOINT_GEAR )
        , m_jointIdA( SPhysicsObjectId::Invalid() )
        , m_jointIdB( SPhysicsObjectId::Invalid() )
        , m_ratio( TMathTraits::One() )
        , m_isPrismaticA( false )
        , m_isPrismaticB( false )
        , m_axisA( TMathTraits::One(), TMathTraits::Zero(), TMathTraits::Zero() )
        , m_axisB( TMathTraits::One(), TMathTraits::Zero(), TMathTraits::Zero() )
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

#endif /* GUCEF_PHYSICS_CTGEARJOINTDESC_H ? */
