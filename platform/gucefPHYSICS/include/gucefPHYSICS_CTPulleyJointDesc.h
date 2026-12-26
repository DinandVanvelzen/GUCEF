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

#ifndef GUCEF_PHYSICS_CTPULLEYJOINTDESC_H
#define GUCEF_PHYSICS_CTPULLEYJOINTDESC_H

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
 *  Pulley joint connecting two body attachments to fixed world ground anchors:
 *      lengthA + ratio * lengthB <= maxLength  (unilateral if slack allowed, else bilateral).
 *  design §21.2.
 */
template < typename T >
class GUCEF_PHYSICS_TEMPLATE_PUBLIC CTPulleyJointDesc : public CTJointDescBase< T >
{
    public:

    typedef MATH::CTNumericTraits< T > TMathTraits;
    typedef MATH::CTVector3D< T > TVector3;

    TVector3 m_groundAnchorA;
    TVector3 m_groundAnchorB;
    T m_ratio;
    T m_maxLength;
    T m_minLength;
    bool m_isSlackAllowed;

    CTPulleyJointDesc( void )
        : CTJointDescBase< T >( PHYSICSJOINT_PULLEY )
        , m_groundAnchorA()
        , m_groundAnchorB()
        , m_ratio( TMathTraits::One() )
        , m_maxLength( TMathTraits::FromInt32( 4 ) )
        , m_minLength( TMathTraits::Zero() )
        , m_isSlackAllowed( true )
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

#endif /* GUCEF_PHYSICS_CTPULLEYJOINTDESC_H ? */
