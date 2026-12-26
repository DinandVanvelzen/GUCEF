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

#ifndef GUCEF_PHYSICS_CTJOINTDESCS_H
#define GUCEF_PHYSICS_CTJOINTDESCS_H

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
//      JOINT DESCRIPTIONS (10 types; design §4.5, §10.1)                  //
//                                                                         //
//-------------------------------------------------------------------------*/

/** Fixed / weld joint (6 DOF constrained, optional soft linear/angular compliance) */
template < typename T >
class GUCEF_PHYSICS_TEMPLATE_PUBLIC CTFixedJointDesc : public CTJointDescBase< T >
{
    public:

    typedef MATH::CTNumericTraits< T > TMathTraits;

    T m_linearHertz;
    T m_linearDampingRatio;
    T m_angularHertz;
    T m_angularDampingRatio;

    CTFixedJointDesc( void )
        : CTJointDescBase< T >( PHYSICSJOINT_FIXED )
        , m_linearHertz( TMathTraits::Zero() )
        , m_linearDampingRatio( TMathTraits::Zero() )
        , m_angularHertz( TMathTraits::Zero() )
        , m_angularDampingRatio( TMathTraits::Zero() )
    {
    }
};

/*-------------------------------------------------------------------------*/

/** Hinge / revolute joint (local X of basis is the hinge rotation axis) */
template < typename T >
class GUCEF_PHYSICS_TEMPLATE_PUBLIC CTHingeJointDesc : public CTJointDescBase< T >
{
    public:

    CTJointLimit< T > m_limit;
    CTJointMotor< T > m_motor;
    CTJointSpring< T > m_spring;

    CTHingeJointDesc( void )
        : CTJointDescBase< T >( PHYSICSJOINT_HINGE )
        , m_limit()
        , m_motor()
        , m_spring()
    {
    }
};

/*-------------------------------------------------------------------------*/

/** Slider / prismatic joint (local X of basis is the translation axis) */
template < typename T >
class GUCEF_PHYSICS_TEMPLATE_PUBLIC CTSliderJointDesc : public CTJointDescBase< T >
{
    public:

    CTJointLimit< T > m_limit;
    CTJointMotor< T > m_motor;
    CTJointSpring< T > m_spring;

    CTSliderJointDesc( void )
        : CTJointDescBase< T >( PHYSICSJOINT_SLIDER )
        , m_limit()
        , m_motor()
        , m_spring()
    {
    }
};

/*-------------------------------------------------------------------------*/

/** Ball / spherical joint (3 DOF point-to-point lock) */
template < typename T >
class GUCEF_PHYSICS_TEMPLATE_PUBLIC CTBallJointDesc : public CTJointDescBase< T >
{
    public:

    CTBallJointDesc( void )
        : CTJointDescBase< T >( PHYSICSJOINT_BALL )
    {
    }
};

/*-------------------------------------------------------------------------*/

/** Distance joint (rod, rope when minLength == 0, or spring/motor along axis) */
template < typename T >
class GUCEF_PHYSICS_TEMPLATE_PUBLIC CTDistanceJointDesc : public CTJointDescBase< T >
{
    public:

    typedef MATH::CTNumericTraits< T > TMathTraits;

    T m_minLength;
    T m_maxLength;
    CTJointSpring< T > m_spring;
    CTJointMotor< T > m_motor;

    CTDistanceJointDesc( void )
        : CTJointDescBase< T >( PHYSICSJOINT_DISTANCE )
        , m_minLength( TMathTraits::One() )
        , m_maxLength( TMathTraits::One() )
        , m_spring()
        , m_motor()
    {
    }
};

/*-------------------------------------------------------------------------*/

/** Cone-twist ragdoll joint (local X of basis is twist axis; Y/Z are swing axes) */
template < typename T >
class GUCEF_PHYSICS_TEMPLATE_PUBLIC CTConeTwistJointDesc : public CTJointDescBase< T >
{
    public:

    typedef MATH::CTNumericTraits< T > TMathTraits;

    T m_swingLimitY;
    T m_swingLimitZ;
    T m_twistMin;
    T m_twistMax;
    T m_angularFriction;
    bool m_enableSwingLimit;
    bool m_enableTwistLimit;

    CTConeTwistJointDesc( void )
        : CTJointDescBase< T >( PHYSICSJOINT_CONE_TWIST )
        , m_swingLimitY( CTPhysicsKindTraits< T >::FromFloat64( 0.7853981633974483 ) )
        , m_swingLimitZ( CTPhysicsKindTraits< T >::FromFloat64( 0.7853981633974483 ) )
        , m_twistMin( CTPhysicsKindTraits< T >::FromFloat64( -0.5235987755982988 ) )
        , m_twistMax( CTPhysicsKindTraits< T >::FromFloat64( 0.5235987755982988 ) )
        , m_angularFriction( TMathTraits::Zero() )
        , m_enableSwingLimit( true )
        , m_enableTwistLimit( true )
    {
    }
};

/*-------------------------------------------------------------------------*/

/** General 6-DOF joint with independent free/limited/locked axes, limits, motors, springs */
template < typename T >
class GUCEF_PHYSICS_TEMPLATE_PUBLIC CTSixDofJointDesc : public CTJointDescBase< T >
{
    public:

    TPhysicsJointAxisMode m_linearModes[ 3 ];
    TPhysicsJointAxisMode m_angularModes[ 3 ];
    CTJointLimit< T > m_linearLimits[ 3 ];
    CTJointLimit< T > m_angularLimits[ 3 ];
    CTJointMotor< T > m_linearMotors[ 3 ];
    CTJointMotor< T > m_angularMotors[ 3 ];
    CTJointSpring< T > m_linearSprings[ 3 ];
    CTJointSpring< T > m_angularSprings[ 3 ];

    CTSixDofJointDesc( void )
        : CTJointDescBase< T >( PHYSICSJOINT_SIX_DOF )
    {
        for ( UInt32 i = 0; i < 3U; ++i )
        {
            m_linearModes[ i ] = PHYSICSJOINTAXIS_LOCKED;
            m_angularModes[ i ] = PHYSICSJOINTAXIS_FREE;
        }
    }
};

/*-------------------------------------------------------------------------*/

/** Motor joint driving body B towards a pose relative to body A */
template < typename T >
class GUCEF_PHYSICS_TEMPLATE_PUBLIC CTMotorJointDesc : public CTJointDescBase< T >
{
    public:

    typedef MATH::CTNumericTraits< T > TMathTraits;
    typedef MATH::CTVector3D< T > TVector3;
    typedef MATH::CTQuaternion< T > TQuat;

    TVector3 m_linearOffset;
    TQuat m_angularOffset;
    T m_maxForce;
    T m_maxTorque;
    T m_correctionFactor;

    CTMotorJointDesc( void )
        : CTJointDescBase< T >( PHYSICSJOINT_MOTOR )
        , m_linearOffset()
        , m_angularOffset( TQuat::Identity() )
        , m_maxForce( CTPhysicsKindTraits< T >::FromFloat64( 100.0 ) )
        , m_maxTorque( CTPhysicsKindTraits< T >::FromFloat64( 100.0 ) )
        , m_correctionFactor( CTPhysicsKindTraits< T >::FromFloat64( 0.3 ) )
    {
    }
};

/*-------------------------------------------------------------------------*/

/** Wheel joint: local Y suspension slide/spring, local Z spin motor, optional Y steering */
template < typename T >
class GUCEF_PHYSICS_TEMPLATE_PUBLIC CTWheelJointDesc : public CTJointDescBase< T >
{
    public:

    typedef MATH::CTNumericTraits< T > TMathTraits;

    CTJointLimit< T > m_suspensionLimit;
    CTJointSpring< T > m_suspensionSpring;
    CTJointMotor< T > m_spinMotor;
    T m_steeringAngle;
    bool m_enableSteering;

    CTWheelJointDesc( void )
        : CTJointDescBase< T >( PHYSICSJOINT_WHEEL )
        , m_suspensionLimit()
        , m_suspensionSpring( CTPhysicsKindTraits< T >::FromFloat64( 5.0 ), CTPhysicsKindTraits< T >::FromFloat64( 0.7 ), true )
        , m_spinMotor()
        , m_steeringAngle( TMathTraits::Zero() )
        , m_enableSteering( false )
    {
    }
};

/*-------------------------------------------------------------------------*/

/** Target / grabber joint pulling an anchor point on body B toward a target world position */
template < typename T >
class GUCEF_PHYSICS_TEMPLATE_PUBLIC CTTargetJointDesc : public CTJointDescBase< T >
{
    public:

    typedef MATH::CTVector3D< T > TVector3;

    TVector3 m_targetPosition;
    T m_maxForce;
    CTJointSpring< T > m_spring;

    CTTargetJointDesc( void )
        : CTJointDescBase< T >( PHYSICSJOINT_TARGET )
        , m_targetPosition()
        , m_maxForce( CTPhysicsKindTraits< T >::FromFloat64( 1000.0 ) )
        , m_spring( CTPhysicsKindTraits< T >::FromFloat64( 5.0 ), CTPhysicsKindTraits< T >::FromFloat64( 0.7 ), true )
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

/* Extended mechanical joint descriptions (Wave P7a; design §21.2) */
#ifndef GUCEF_PHYSICS_CTGEARJOINTDESC_H
#include "gucefPHYSICS_CTGearJointDesc.h"
#define GUCEF_PHYSICS_CTGEARJOINTDESC_H
#endif /* GUCEF_PHYSICS_CTGEARJOINTDESC_H ? */

#ifndef GUCEF_PHYSICS_CTPULLEYJOINTDESC_H
#include "gucefPHYSICS_CTPulleyJointDesc.h"
#define GUCEF_PHYSICS_CTPULLEYJOINTDESC_H
#endif /* GUCEF_PHYSICS_CTPULLEYJOINTDESC_H ? */

#ifndef GUCEF_PHYSICS_CTRACKANDPINIONJOINTDESC_H
#include "gucefPHYSICS_CTRackAndPinionJointDesc.h"
#define GUCEF_PHYSICS_CTRACKANDPINIONJOINTDESC_H
#endif /* GUCEF_PHYSICS_CTRACKANDPINIONJOINTDESC_H ? */

#ifndef GUCEF_PHYSICS_CTSPLINEPATHJOINTDESC_H
#include "gucefPHYSICS_CTSplinePathJointDesc.h"
#define GUCEF_PHYSICS_CTSPLINEPATHJOINTDESC_H
#endif /* GUCEF_PHYSICS_CTSPLINEPATHJOINTDESC_H ? */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_PHYSICS_CTJOINTDESCS_H ? */
