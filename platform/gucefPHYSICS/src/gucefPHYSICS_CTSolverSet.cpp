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

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#include "gucefPHYSICS_CTSolverSet.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace PHYSICS {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

template < typename T, typename TPosition >
CTSolverSet< T, TPosition >::CTSolverSet( void )
    : m_bodyIds()
    , m_bodyTypes()
    , m_positions()
    , m_rotations()
    , m_localCentreOfMass()
    , m_linearVelocities()
    , m_angularVelocities()
    , m_forces()
    , m_torques()
    , m_invMass()
    , m_localInvInertiaDiag()
    , m_principalRotations()
    , m_worldInvInertia()
    , m_linearDamping()
    , m_angularDamping()
    , m_gravityScale()
    , m_dofMasks()
    , m_flags()
    , m_sleepTimes()
    , m_worldBoundsMin()
    , m_worldBoundsMax()
    , m_movedThisStep()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

template < typename T, typename TPosition >
CTSolverSet< T, TPosition >::CTSolverSet( const CTSolverSet& src )
    : m_bodyIds( src.m_bodyIds )
    , m_bodyTypes( src.m_bodyTypes )
    , m_positions( src.m_positions )
    , m_rotations( src.m_rotations )
    , m_localCentreOfMass( src.m_localCentreOfMass )
    , m_linearVelocities( src.m_linearVelocities )
    , m_angularVelocities( src.m_angularVelocities )
    , m_forces( src.m_forces )
    , m_torques( src.m_torques )
    , m_invMass( src.m_invMass )
    , m_localInvInertiaDiag( src.m_localInvInertiaDiag )
    , m_principalRotations( src.m_principalRotations )
    , m_worldInvInertia( src.m_worldInvInertia )
    , m_linearDamping( src.m_linearDamping )
    , m_angularDamping( src.m_angularDamping )
    , m_gravityScale( src.m_gravityScale )
    , m_dofMasks( src.m_dofMasks )
    , m_flags( src.m_flags )
    , m_sleepTimes( src.m_sleepTimes )
    , m_worldBoundsMin( src.m_worldBoundsMin )
    , m_worldBoundsMax( src.m_worldBoundsMax )
    , m_movedThisStep( src.m_movedThisStep )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

template < typename T, typename TPosition >
CTSolverSet< T, TPosition >::~CTSolverSet()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

template < typename T, typename TPosition >
CTSolverSet< T, TPosition >&
CTSolverSet< T, TPosition >::operator=( const CTSolverSet& src )
{GUCEF_TRACE;

    if ( this != &src )
    {
        m_bodyIds = src.m_bodyIds;
        m_bodyTypes = src.m_bodyTypes;
        m_positions = src.m_positions;
        m_rotations = src.m_rotations;
        m_localCentreOfMass = src.m_localCentreOfMass;
        m_linearVelocities = src.m_linearVelocities;
        m_angularVelocities = src.m_angularVelocities;
        m_forces = src.m_forces;
        m_torques = src.m_torques;
        m_invMass = src.m_invMass;
        m_localInvInertiaDiag = src.m_localInvInertiaDiag;
        m_principalRotations = src.m_principalRotations;
        m_worldInvInertia = src.m_worldInvInertia;
        m_linearDamping = src.m_linearDamping;
        m_angularDamping = src.m_angularDamping;
        m_gravityScale = src.m_gravityScale;
        m_dofMasks = src.m_dofMasks;
        m_flags = src.m_flags;
        m_sleepTimes = src.m_sleepTimes;
        m_worldBoundsMin = src.m_worldBoundsMin;
        m_worldBoundsMax = src.m_worldBoundsMax;
        m_movedThisStep = src.m_movedThisStep;
    }
    return *this;
}

/*-------------------------------------------------------------------------*/

template < typename T, typename TPosition >
void
CTSolverSet< T, TPosition >::Reserve( UInt32 capacity )
{GUCEF_TRACE;

    const size_t cap = static_cast< size_t >( capacity );
    m_bodyIds.reserve( cap );
    m_bodyTypes.reserve( cap );
    m_positions.reserve( cap );
    m_rotations.reserve( cap );
    m_localCentreOfMass.reserve( cap );
    m_linearVelocities.reserve( cap );
    m_angularVelocities.reserve( cap );
    m_forces.reserve( cap );
    m_torques.reserve( cap );
    m_invMass.reserve( cap );
    m_localInvInertiaDiag.reserve( cap );
    m_principalRotations.reserve( cap );
    m_worldInvInertia.reserve( cap );
    m_linearDamping.reserve( cap );
    m_angularDamping.reserve( cap );
    m_gravityScale.reserve( cap );
    m_dofMasks.reserve( cap );
    m_flags.reserve( cap );
    m_sleepTimes.reserve( cap );
    m_worldBoundsMin.reserve( cap );
    m_worldBoundsMax.reserve( cap );
    m_movedThisStep.reserve( cap );
}

/*-------------------------------------------------------------------------*/

template < typename T, typename TPosition >
void
CTSolverSet< T, TPosition >::Clear( void )
{GUCEF_TRACE;

    m_bodyIds.clear();
    m_bodyTypes.clear();
    m_positions.clear();
    m_rotations.clear();
    m_localCentreOfMass.clear();
    m_linearVelocities.clear();
    m_angularVelocities.clear();
    m_forces.clear();
    m_torques.clear();
    m_invMass.clear();
    m_localInvInertiaDiag.clear();
    m_principalRotations.clear();
    m_worldInvInertia.clear();
    m_linearDamping.clear();
    m_angularDamping.clear();
    m_gravityScale.clear();
    m_dofMasks.clear();
    m_flags.clear();
    m_sleepTimes.clear();
    m_worldBoundsMin.clear();
    m_worldBoundsMax.clear();
    m_movedThisStep.clear();
}

/*-------------------------------------------------------------------------*/

template < typename T, typename TPosition >
UInt32
CTSolverSet< T, TPosition >::AddSlot( const SPhysicsObjectId& bodyId, TPhysicsBodyType bodyType )
{GUCEF_TRACE;

    const UInt32 slot = static_cast< UInt32 >( m_bodyIds.size() );
    const T zero = TMathTraits::Zero();
    const T one = TMathTraits::One();

    m_bodyIds.push_back( bodyId );
    m_bodyTypes.push_back( bodyType );
    m_positions.push_back( TPosVector3() );
    m_rotations.push_back( TQuat() );
    m_localCentreOfMass.push_back( TVector3() );
    m_linearVelocities.push_back( TVector3() );
    m_angularVelocities.push_back( TVector3() );
    m_forces.push_back( TVector3() );
    m_torques.push_back( TVector3() );
    m_invMass.push_back( zero );
    m_localInvInertiaDiag.push_back( TVector3() );
    m_principalRotations.push_back( TQuat() );
    m_worldInvInertia.push_back( TMatrix3::Zero() );
    m_linearDamping.push_back( zero );
    m_angularDamping.push_back( zero );
    m_gravityScale.push_back( one );
    m_dofMasks.push_back( PHYSICSDOF_ALL );
    m_flags.push_back( PHYSICSBODY_ENABLE_SLEEP );
    m_sleepTimes.push_back( zero );
    m_worldBoundsMin.push_back( TPosVector3() );
    m_worldBoundsMax.push_back( TPosVector3() );
    m_movedThisStep.push_back( 0 );
    return slot;
}

/*-------------------------------------------------------------------------*/

template < typename T, typename TPosition >
UInt32
CTSolverSet< T, TPosition >::CopySlotFrom( const CTSolverSet& srcSet, UInt32 srcSlot )
{GUCEF_TRACE;

    const UInt32 dstSlot = static_cast< UInt32 >( m_bodyIds.size() );
    m_bodyIds.push_back( srcSet.m_bodyIds[ srcSlot ] );
    m_bodyTypes.push_back( srcSet.m_bodyTypes[ srcSlot ] );
    m_positions.push_back( srcSet.m_positions[ srcSlot ] );
    m_rotations.push_back( srcSet.m_rotations[ srcSlot ] );
    m_localCentreOfMass.push_back( srcSet.m_localCentreOfMass[ srcSlot ] );
    m_linearVelocities.push_back( srcSet.m_linearVelocities[ srcSlot ] );
    m_angularVelocities.push_back( srcSet.m_angularVelocities[ srcSlot ] );
    m_forces.push_back( srcSet.m_forces[ srcSlot ] );
    m_torques.push_back( srcSet.m_torques[ srcSlot ] );
    m_invMass.push_back( srcSet.m_invMass[ srcSlot ] );
    m_localInvInertiaDiag.push_back( srcSet.m_localInvInertiaDiag[ srcSlot ] );
    m_principalRotations.push_back( srcSet.m_principalRotations[ srcSlot ] );
    m_worldInvInertia.push_back( srcSet.m_worldInvInertia[ srcSlot ] );
    m_linearDamping.push_back( srcSet.m_linearDamping[ srcSlot ] );
    m_angularDamping.push_back( srcSet.m_angularDamping[ srcSlot ] );
    m_gravityScale.push_back( srcSet.m_gravityScale[ srcSlot ] );
    m_dofMasks.push_back( srcSet.m_dofMasks[ srcSlot ] );
    m_flags.push_back( srcSet.m_flags[ srcSlot ] );
    m_sleepTimes.push_back( srcSet.m_sleepTimes[ srcSlot ] );
    m_worldBoundsMin.push_back( srcSet.m_worldBoundsMin[ srcSlot ] );
    m_worldBoundsMax.push_back( srcSet.m_worldBoundsMax[ srcSlot ] );
    m_movedThisStep.push_back( srcSet.m_movedThisStep[ srcSlot ] );
    return dstSlot;
}

/*-------------------------------------------------------------------------*/

template < typename T, typename TPosition >
SPhysicsObjectId
CTSolverSet< T, TPosition >::SwapRemoveSlot( UInt32 slotIndex )
{GUCEF_TRACE;

    GUCEF_PHYSICS_ASSERT( slotIndex < GetCount() );
    const UInt32 lastIndex = GetCount() - 1;
    SPhysicsObjectId swappedId = SPhysicsObjectId::Invalid();

    if ( slotIndex != lastIndex )
    {
        swappedId = m_bodyIds[ lastIndex ];
        m_bodyIds[ slotIndex ] = m_bodyIds[ lastIndex ];
        m_bodyTypes[ slotIndex ] = m_bodyTypes[ lastIndex ];
        m_positions[ slotIndex ] = m_positions[ lastIndex ];
        m_rotations[ slotIndex ] = m_rotations[ lastIndex ];
        m_localCentreOfMass[ slotIndex ] = m_localCentreOfMass[ lastIndex ];
        m_linearVelocities[ slotIndex ] = m_linearVelocities[ lastIndex ];
        m_angularVelocities[ slotIndex ] = m_angularVelocities[ lastIndex ];
        m_forces[ slotIndex ] = m_forces[ lastIndex ];
        m_torques[ slotIndex ] = m_torques[ lastIndex ];
        m_invMass[ slotIndex ] = m_invMass[ lastIndex ];
        m_localInvInertiaDiag[ slotIndex ] = m_localInvInertiaDiag[ lastIndex ];
        m_principalRotations[ slotIndex ] = m_principalRotations[ lastIndex ];
        m_worldInvInertia[ slotIndex ] = m_worldInvInertia[ lastIndex ];
        m_linearDamping[ slotIndex ] = m_linearDamping[ lastIndex ];
        m_angularDamping[ slotIndex ] = m_angularDamping[ lastIndex ];
        m_gravityScale[ slotIndex ] = m_gravityScale[ lastIndex ];
        m_dofMasks[ slotIndex ] = m_dofMasks[ lastIndex ];
        m_flags[ slotIndex ] = m_flags[ lastIndex ];
        m_sleepTimes[ slotIndex ] = m_sleepTimes[ lastIndex ];
        m_worldBoundsMin[ slotIndex ] = m_worldBoundsMin[ lastIndex ];
        m_worldBoundsMax[ slotIndex ] = m_worldBoundsMax[ lastIndex ];
        m_movedThisStep[ slotIndex ] = m_movedThisStep[ lastIndex ];
    }

    m_bodyIds.pop_back();
    m_bodyTypes.pop_back();
    m_positions.pop_back();
    m_rotations.pop_back();
    m_localCentreOfMass.pop_back();
    m_linearVelocities.pop_back();
    m_angularVelocities.pop_back();
    m_forces.pop_back();
    m_torques.pop_back();
    m_invMass.pop_back();
    m_localInvInertiaDiag.pop_back();
    m_principalRotations.pop_back();
    m_worldInvInertia.pop_back();
    m_linearDamping.pop_back();
    m_angularDamping.pop_back();
    m_gravityScale.pop_back();
    m_dofMasks.pop_back();
    m_flags.pop_back();
    m_sleepTimes.pop_back();
    m_worldBoundsMin.pop_back();
    m_worldBoundsMax.pop_back();
    m_movedThisStep.pop_back();

    return swappedId;
}

/*-------------------------------------------------------------------------*/

template < typename T, typename TPosition >
void
CTSolverSet< T, TPosition >::RefreshWorldInvInertia( UInt32 slotIndex )
{
    if ( PHYSICSBODYTYPE_DYNAMIC != m_bodyTypes[ slotIndex ] )
    {
        m_worldInvInertia[ slotIndex ] = TMatrix3::Zero();
        return;
    }

    const T zero = TMathTraits::Zero();
    const TQuat qWorld = ( m_rotations[ slotIndex ] * m_principalRotations[ slotIndex ] ).Normalized();
    const TMatrix3 rotMat = TMatrix3::FromQuaternion( qWorld );
    const TVector3& d = m_localInvInertiaDiag[ slotIndex ];

    /* R * diag(d) * R^T */
    TMatrix3 worldInv = TMatrix3::Zero();
    for ( UInt32 r = 0; r < 3; ++r )
    {
        for ( UInt32 c = 0; c < 3; ++c )
        {
            worldInv( r, c ) = rotMat( r, 0 ) * d.x * rotMat( c, 0 ) +
                               rotMat( r, 1 ) * d.y * rotMat( c, 1 ) +
                               rotMat( r, 2 ) * d.z * rotMat( c, 2 );
        }
    }

    /* Apply world-axis rotation degree-of-freedom locks (design §6.12) */
    const UInt32 dofMask = m_dofMasks[ slotIndex ];
    if ( 0 == ( dofMask & PHYSICSDOF_ROTATION_X ) )
    {
        worldInv( 0, 0 ) = zero; worldInv( 0, 1 ) = zero; worldInv( 0, 2 ) = zero;
        worldInv( 1, 0 ) = zero; worldInv( 2, 0 ) = zero;
    }
    if ( 0 == ( dofMask & PHYSICSDOF_ROTATION_Y ) )
    {
        worldInv( 1, 0 ) = zero; worldInv( 1, 1 ) = zero; worldInv( 1, 2 ) = zero;
        worldInv( 0, 1 ) = zero; worldInv( 2, 1 ) = zero;
    }
    if ( 0 == ( dofMask & PHYSICSDOF_ROTATION_Z ) )
    {
        worldInv( 2, 0 ) = zero; worldInv( 2, 1 ) = zero; worldInv( 2, 2 ) = zero;
        worldInv( 0, 2 ) = zero; worldInv( 1, 2 ) = zero;
    }

    m_worldInvInertia[ slotIndex ] = worldInv;
}

/*-------------------------------------------------------------------------*/

template < typename T, typename TPosition >
typename CTSolverSet< T, TPosition >::TPosVector3
CTSolverSet< T, TPosition >::ComputeNodeOriginPosition( UInt32 slotIndex ) const
{
    const TVector3 rotatedCom = m_rotations[ slotIndex ].Rotate( m_localCentreOfMass[ slotIndex ] );
    return m_positions[ slotIndex ] - TPosVector3(
        static_cast< TPosition >( rotatedCom.x ),
        static_cast< TPosition >( rotatedCom.y ),
        static_cast< TPosition >( rotatedCom.z ) );
}

/*-------------------------------------------------------------------------*/

template < typename T, typename TPosition >
typename CTSolverSet< T, TPosition >::TPosVector3
CTSolverSet< T, TPosition >::ComputeComPosition( const TPosVector3& nodePos,
                                                 const TQuat& rot,
                                                 const TVector3& localCom ) const
{
    const TVector3 rotatedCom = rot.Rotate( localCom );
    return nodePos + TPosVector3(
        static_cast< TPosition >( rotatedCom.x ),
        static_cast< TPosition >( rotatedCom.y ),
        static_cast< TPosition >( rotatedCom.z ) );
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      EXPLICIT INSTANTIATIONS                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

GUCEF_PHYSICS_INSTANTIATE_TEMPLATE_CLASS_PREFIX CTSolverSet< Float32, Float32 >;
GUCEF_PHYSICS_INSTANTIATE_TEMPLATE_CLASS_PREFIX CTSolverSet< Float32, Float64 >;
GUCEF_PHYSICS_INSTANTIATE_TEMPLATE_CLASS_PREFIX CTSolverSet< Float64, Float64 >;
GUCEF_PHYSICS_INSTANTIATE_TEMPLATE_CLASS_PREFIX CTSolverSet< MATH::TFixed32_32, MATH::TFixed32_32 >;

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace PHYSICS */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
