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

#ifndef GUCEF_PHYSICS_CTSPLINEPATHJOINTDESC_H
#define GUCEF_PHYSICS_CTSPLINEPATHJOINTDESC_H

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
 *  Spline / path joint constraining body B's anchor onto a polyline/Catmull-Rom curve
 *  defined in body A's local frame (or world space when body A is static/invalid).
 *  Supports arc-length clamping, optional tangent alignment, linear motor, and friction.
 *  design §21.2.
 */
template < typename T >
class GUCEF_PHYSICS_TEMPLATE_PUBLIC CTSplinePathJointDesc : public CTJointDescBase< T >
{
    public:

    typedef MATH::CTNumericTraits< T > TMathTraits;
    typedef MATH::CTVector3D< T > TVector3;

    GUCEF::vector< TVector3 > m_controlPoints;
    UInt32 m_samplesPerSegment;
    bool m_closedLoop;
    bool m_followTangent;
    T m_minArcLength;
    T m_maxArcLength;
    CTJointMotor< T > m_motor;
    T m_friction;

    CTSplinePathJointDesc( void )
        : CTJointDescBase< T >( PHYSICSJOINT_SPLINE_PATH )
        , m_controlPoints()
        , m_samplesPerSegment( 8U )
        , m_closedLoop( false )
        , m_followTangent( false )
        , m_minArcLength( TMathTraits::Zero() )
        , m_maxArcLength( TMathTraits::FromInt32( 1000000 ) )
        , m_motor()
        , m_friction( TMathTraits::Zero() )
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

#endif /* GUCEF_PHYSICS_CTSPLINEPATHJOINTDESC_H ? */
