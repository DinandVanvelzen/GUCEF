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

#ifndef GUCEF_PHYSICS_CTPHYSICSBODYREPLICATIONSTATE_H
#define GUCEF_PHYSICS_CTPHYSICSBODYREPLICATIONSTATE_H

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

#ifndef GUCEF_PHYSICS_ETYPES_H
#include "gucefPHYSICS_ETypes.h"
#define GUCEF_PHYSICS_ETYPES_H
#endif /* GUCEF_PHYSICS_ETYPES_H ? */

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

/** Mode used by ApplyReplicationState to reconcile a rigid body with a replicated sample (design §14.5) */
enum EPhysicsReplicationApplyMode
{
    PHYSICSREPLICATIONAPPLY_SNAP    = 0 ,   /**< Immediate teleport of pose and velocities */
    PHYSICSREPLICATIONAPPLY_CORRECT     ,   /**< Blend position, rotation and velocities toward sample */
    PHYSICSREPLICATIONAPPLY_FOLLOW          /**< Switch body authority to REMOTE_PROXY and snap/follow sample */
};
typedef enum EPhysicsReplicationApplyMode TPhysicsReplicationApplyMode;

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  Per-body replication sample record (design §4.10, §14.5).
 *  Zero-cost hook for future gucefDRN replication glue; nothing in gucefPHYSICS depends on gucefDRN.
 */
template < typename T, typename TPosition = T >
class CTPhysicsBodyReplicationState
{
    public:

    typedef T TValue;
    typedef TPosition TPositionValue;
    typedef MATH::CTVector3D< T > TVector3;
    typedef MATH::CTVector3D< TPosition > TPosVector3;
    typedef MATH::CTQuaternion< T > TQuat;

    TPosVector3 m_position;
    TQuat m_rotation;
    TVector3 m_linearVelocity;
    TVector3 m_angularVelocity;
    bool m_sleeping;
    UInt64 m_stepCount;

    CTPhysicsBodyReplicationState( void )
        : m_position()
        , m_rotation( TQuat::Identity() )
        , m_linearVelocity()
        , m_angularVelocity()
        , m_sleeping( false )
        , m_stepCount( 0ULL )
    {
    }

    CTPhysicsBodyReplicationState( const CTPhysicsBodyReplicationState& src )
        : m_position( src.m_position )
        , m_rotation( src.m_rotation )
        , m_linearVelocity( src.m_linearVelocity )
        , m_angularVelocity( src.m_angularVelocity )
        , m_sleeping( src.m_sleeping )
        , m_stepCount( src.m_stepCount )
    {
    }

    ~CTPhysicsBodyReplicationState()
    {
    }

    CTPhysicsBodyReplicationState& operator=( const CTPhysicsBodyReplicationState& src )
    {
        if ( this != &src )
        {
            m_position = src.m_position;
            m_rotation = src.m_rotation;
            m_linearVelocity = src.m_linearVelocity;
            m_angularVelocity = src.m_angularVelocity;
            m_sleeping = src.m_sleeping;
            m_stepCount = src.m_stepCount;
        }
        return *this;
    }

    void Reset( void )
    {
        m_position = TPosVector3();
        m_rotation = TQuat::Identity();
        m_linearVelocity = TVector3();
        m_angularVelocity = TVector3();
        m_sleeping = false;
        m_stepCount = 0ULL;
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

#endif /* GUCEF_PHYSICS_CTPHYSICSBODYREPLICATIONSTATE_H ? */
