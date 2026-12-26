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

#ifndef GUCEF_PHYSICS_CTJOINTDESCBASE_H
#define GUCEF_PHYSICS_CTJOINTDESCBASE_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_MATH_CTVECTOR3D_H
#include "gucefMATH_CTVector3D.h"
#define GUCEF_MATH_CTVECTOR3D_H
#endif /* GUCEF_MATH_CTVECTOR3D_H ? */

#ifndef GUCEF_MATH_CTQUATERNION_H
#include "gucefMATH_CTQuaternion.h"
#define GUCEF_MATH_CTQUATERNION_H
#endif /* GUCEF_MATH_CTQUATERNION_H ? */

#ifndef GUCEF_PHYSICS_SPHYSICSOBJECTID_H
#include "gucefPHYSICS_SPhysicsObjectId.h"
#define GUCEF_PHYSICS_SPHYSICSOBJECTID_H
#endif /* GUCEF_PHYSICS_SPHYSICSOBJECTID_H ? */

#ifndef GUCEF_PHYSICS_CTJOINTLIMIT_H
#include "gucefPHYSICS_CTJointLimit.h"
#define GUCEF_PHYSICS_CTJOINTLIMIT_H
#endif /* GUCEF_PHYSICS_CTJOINTLIMIT_H ? */

#ifndef GUCEF_PHYSICS_CTJOINTMOTOR_H
#include "gucefPHYSICS_CTJointMotor.h"
#define GUCEF_PHYSICS_CTJOINTMOTOR_H
#endif /* GUCEF_PHYSICS_CTJOINTMOTOR_H ? */

#ifndef GUCEF_PHYSICS_CTJOINTSPRING_H
#include "gucefPHYSICS_CTJointSpring.h"
#define GUCEF_PHYSICS_CTJOINTSPRING_H
#endif /* GUCEF_PHYSICS_CTJOINTSPRING_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace PHYSICS {

/*-------------------------------------------------------------------------//
//                                                                         //
//      ENUMERATIONS                                                       //
//                                                                         //
//-------------------------------------------------------------------------*/

enum EPhysicsJointAxisMode
{
    PHYSICSJOINTAXIS_FREE = 0     ,
    PHYSICSJOINTAXIS_LIMITED      ,
    PHYSICSJOINTAXIS_LOCKED
};
typedef enum EPhysicsJointAxisMode TPhysicsJointAxisMode;

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/** Base description shared by all 10 rigid-body joint types (design §4.5, §10.2) */
template < typename T >
class GUCEF_PHYSICS_TEMPLATE_PUBLIC CTJointDescBase
{
    public:

    typedef MATH::CTNumericTraits< T > TMathTraits;
    typedef MATH::CTVector3D< T > TVector3;
    typedef MATH::CTQuaternion< T > TQuat;

    TPhysicsJointType m_jointType;
    SPhysicsObjectId m_bodyIdA;        /**< Invalid() means static world anchor at origin */
    SPhysicsObjectId m_bodyIdB;        /**< Required live body */
    TVector3 m_localAnchorA;
    TVector3 m_localAnchorB;
    TQuat m_localBasisA;
    TQuat m_localBasisB;
    bool m_collideConnected;
    T m_breakForce;                    /**< 0 means unbreakable */
    T m_breakTorque;                   /**< 0 means unbreakable */
    bool m_enabled;
    UInt64 m_userId;
    T m_hertz;                         /**< 0 means rigid equality constraint */
    T m_dampingRatio;

    explicit CTJointDescBase( TPhysicsJointType jointType = PHYSICSJOINT_UNKNOWN )
        : m_jointType( jointType )
        , m_bodyIdA( SPhysicsObjectId::Invalid() )
        , m_bodyIdB( SPhysicsObjectId::Invalid() )
        , m_localAnchorA()
        , m_localAnchorB()
        , m_localBasisA( TQuat::Identity() )
        , m_localBasisB( TQuat::Identity() )
        , m_collideConnected( false )
        , m_breakForce( TMathTraits::Zero() )
        , m_breakTorque( TMathTraits::Zero() )
        , m_enabled( true )
        , m_userId( 0ULL )
        , m_hertz( TMathTraits::Zero() )
        , m_dampingRatio( TMathTraits::Zero() )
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

#endif /* GUCEF_PHYSICS_CTJOINTDESCBASE_H ? */
