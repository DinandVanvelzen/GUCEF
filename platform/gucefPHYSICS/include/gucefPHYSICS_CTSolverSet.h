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

#ifndef GUCEF_PHYSICS_CTSOLVERSET_H
#define GUCEF_PHYSICS_CTSOLVERSET_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_MATH_CTVECTOR3D_H
#include "gucefMATH_CTVector3D.h"
#define GUCEF_MATH_CTVECTOR3D_H
#endif /* GUCEF_MATH_CTVECTOR3D_H ? */

#ifndef GUCEF_MATH_CTPOINT3D_H
#include "gucefMATH_CTPoint3D.h"
#define GUCEF_MATH_CTPOINT3D_H
#endif /* GUCEF_MATH_CTPOINT3D_H ? */

#ifndef GUCEF_MATH_CTQUATERNION_H
#include "gucefMATH_CTQuaternion.h"
#define GUCEF_MATH_CTQUATERNION_H
#endif /* GUCEF_MATH_CTQUATERNION_H ? */

#ifndef GUCEF_MATH_CTMATRIX3D_H
#include "gucefMATH_CTMatrix3D.h"
#define GUCEF_MATH_CTMATRIX3D_H
#endif /* GUCEF_MATH_CTMATRIX3D_H ? */

#ifndef GUCEF_PHYSICS_SPHYSICSOBJECTID_H
#include "gucefPHYSICS_SPhysicsObjectId.h"
#define GUCEF_PHYSICS_SPHYSICSOBJECTID_H
#endif /* GUCEF_PHYSICS_SPHYSICSOBJECTID_H ? */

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
 *  Structure-of-arrays body state block (design §6.3).
 *  Set 0 holds static bodies, set 1 holds awake dynamic/kinematic bodies, and
 *  set 2+ holds sleeping islands. Iteration is always dense in slot order.
 */
template < typename T, typename TPosition = T >
class GUCEF_PHYSICS_TEMPLATE_PUBLIC CTSolverSet
{
    public:

    typedef T TValue;
    typedef TPosition TPositionValue;
    typedef MATH::CTNumericTraits< T > TMathTraits;
    typedef MATH::CTVector3D< T > TVector3;
    typedef MATH::CTVector3D< TPosition > TPosVector3;
    typedef MATH::CTQuaternion< T > TQuat;
    typedef MATH::CTMatrix3D< T > TMatrix3;

    GUCEF::vector< SPhysicsObjectId > m_bodyIds;
    GUCEF::vector< TPhysicsBodyType > m_bodyTypes;
    GUCEF::vector< TPosVector3 > m_positions;          /**< centre-of-mass position in simulation space */
    GUCEF::vector< TQuat > m_rotations;
    GUCEF::vector< TVector3 > m_localCentreOfMass;     /**< local COM offset from body node origin */
    GUCEF::vector< TVector3 > m_linearVelocities;
    GUCEF::vector< TVector3 > m_angularVelocities;
    GUCEF::vector< TVector3 > m_forces;
    GUCEF::vector< TVector3 > m_torques;
    GUCEF::vector< T > m_invMass;
    GUCEF::vector< TVector3 > m_localInvInertiaDiag;   /**< inverse inertia diagonal in principal frame */
    GUCEF::vector< TQuat > m_principalRotations;       /**< body-frame to principal-frame rotation */
    GUCEF::vector< TMatrix3 > m_worldInvInertia;       /**< world-space inverse inertia tensor */
    GUCEF::vector< T > m_linearDamping;
    GUCEF::vector< T > m_angularDamping;
    GUCEF::vector< T > m_gravityScale;
    GUCEF::vector< UInt32 > m_dofMasks;
    GUCEF::vector< UInt32 > m_flags;
    GUCEF::vector< T > m_sleepTimes;
    GUCEF::vector< TPosVector3 > m_worldBoundsMin;
    GUCEF::vector< TPosVector3 > m_worldBoundsMax;
    GUCEF::vector< UInt8 > m_movedThisStep;

    CTSolverSet( void );
    CTSolverSet( const CTSolverSet& src );
    ~CTSolverSet();

    CTSolverSet& operator=( const CTSolverSet& src );

    UInt32 GetCount( void ) const { return static_cast< UInt32 >( m_bodyIds.size() ); }
    UInt32 GetCapacity( void ) const { return static_cast< UInt32 >( m_bodyIds.capacity() ); }

    void Reserve( UInt32 capacity );
    void Clear( void );

    /** Appends a default-initialized slot for bodyId and returns its slot index */
    UInt32 AddSlot( const SPhysicsObjectId& bodyId, TPhysicsBodyType bodyType );

    /** Copies all fields from srcSet[srcSlot] into dstSlot (appended) of this set */
    UInt32 CopySlotFrom( const CTSolverSet& srcSet, UInt32 srcSlot );

    /**
     *  Removes slotIndex by swapping the last slot into it (O(1)).
     *  Returns the bodyId that moved into slotIndex, or Invalid() if the removed slot was the last slot.
     */
    SPhysicsObjectId SwapRemoveSlot( UInt32 slotIndex );

    /** Computes world-space inverse inertia tensor with rotation DOF locks applied */
    void RefreshWorldInvInertia( UInt32 slotIndex );

    /** Converts centre-of-mass position to body node origin position */
    TPosVector3 ComputeNodeOriginPosition( UInt32 slotIndex ) const;

    /** Converts body node origin position to centre-of-mass position */
    TPosVector3 ComputeComPosition( const TPosVector3& nodePos, const TQuat& rot, const TVector3& localCom ) const;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      EXPORTED INSTANTIATIONS                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifdef GUCEF_PHYSICS_EXTERN_TEMPLATES_ENABLED
GUCEF_PHYSICS_EXTERN_TEMPLATE_CLASS_PREFIX CTSolverSet< Float32, Float32 >;
GUCEF_PHYSICS_EXTERN_TEMPLATE_CLASS_PREFIX CTSolverSet< Float32, Float64 >;
GUCEF_PHYSICS_EXTERN_TEMPLATE_CLASS_PREFIX CTSolverSet< Float64, Float64 >;
GUCEF_PHYSICS_EXTERN_TEMPLATE_CLASS_PREFIX CTSolverSet< MATH::TFixed32_32, MATH::TFixed32_32 >;
#endif /* GUCEF_PHYSICS_EXTERN_TEMPLATES_ENABLED ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace PHYSICS */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_PHYSICS_CTSOLVERSET_H ? */
