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

#include <string.h>

#ifndef GUCEF_PHYSICS_CTPHYSICSWORLD_H
#include "gucefPHYSICS_CTPhysicsWorld.h"
#define GUCEF_PHYSICS_CTPHYSICSWORLD_H
#endif /* GUCEF_PHYSICS_CTPHYSICSWORLD_H ? */

#ifndef GUCEF_PHYSICS_CTPHYSICSWORLD2D_H
#include "gucefPHYSICS_CTPhysicsWorld2D.h"
#define GUCEF_PHYSICS_CTPHYSICSWORLD2D_H
#endif /* GUCEF_PHYSICS_CTPHYSICSWORLD2D_H ? */

#include "gucefPHYSICS_CTPhysicsRewindBuffer.h"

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
CTPhysicsRewindBuffer< T, TPosition >::CTPhysicsRewindBuffer( void )
    : m_slots()
    , m_hasAnyTick( false )
    , m_oldestTick( 0ULL )
    , m_newestTick( 0ULL )
{
}

template < typename T, typename TPosition >
CTPhysicsRewindBuffer< T, TPosition >::~CTPhysicsRewindBuffer()
{
}

template < typename T, typename TPosition >
void
CTPhysicsRewindBuffer< T, TPosition >::Initialize( UInt32 capacityTicks, UInt32 preAllocSnapshotBytes )
{
    m_slots.clear();
    m_slots.resize( capacityTicks );
    for ( UInt32 i = 0U; i < capacityTicks; ++i )
    {
        if ( preAllocSnapshotBytes > 0U )
            m_slots[ i ].m_snapshot.SetBufferSize( preAllocSnapshotBytes, false );
        m_slots[ i ].m_snapshot.SetDataSize( 0U );
    }
    m_hasAnyTick = false;
    m_oldestTick = 0ULL;
    m_newestTick = 0ULL;
}

template < typename T, typename TPosition >
void
CTPhysicsRewindBuffer< T, TPosition >::Clear( void )
{
    for ( size_t i = 0; i < m_slots.size(); ++i )
    {
        m_slots[ i ].m_valid = false;
        m_slots[ i ].m_snapshot.SetDataSize( 0U );
        m_slots[ i ].m_poses.clear();
    }
    m_hasAnyTick = false;
    m_oldestTick = 0ULL;
    m_newestTick = 0ULL;
}

template < typename T, typename TPosition >
void
CTPhysicsRewindBuffer< T, TPosition >::UpdateTickBounds( UInt64 tick )
{
    if ( !m_hasAnyTick )
    {
        m_hasAnyTick = true;
        m_oldestTick = tick;
        m_newestTick = tick;
        return;
    }
    if ( tick > m_newestTick )
        m_newestTick = tick;
    const UInt64 cap = static_cast< UInt64 >( m_slots.size() );
    if ( m_newestTick >= cap && m_oldestTick <= m_newestTick - cap )
        m_oldestTick = m_newestTick - cap + 1ULL;
}

template < typename T, typename TPosition >
bool
CTPhysicsRewindBuffer< T, TPosition >::HasTick( UInt64 tick ) const
{
    if ( m_slots.empty() )
        return false;
    const SRewindSlot& slot = m_slots[ static_cast< size_t >( tick % m_slots.size() ) ];
    return slot.m_valid && slot.m_tick == tick;
}

template < typename T, typename TPosition >
bool
CTPhysicsRewindBuffer< T, TPosition >::RecordTick3D( UInt64 tick,
                                                     const TWorld3D& world,
                                                     const GUCEF::vector< SPhysicsObjectId >& trackedBodies,
                                                     const GUCEF::vector< T >* boundingRadii,
                                                     const void* inputBytes,
                                                     UInt32 inputSize )
{
    if ( m_slots.empty() || inputSize > SPhysicsInputFrame::MaxInlineInputBytes )
        return false;

    SRewindSlot& slot = m_slots[ static_cast< size_t >( tick % m_slots.size() ) ];
    slot.m_tick = tick;
    slot.m_valid = true;
    slot.m_input.m_tick = tick;
    slot.m_input.m_byteCount = inputSize;
    if ( inputSize > 0U && inputBytes != GUCEF_NULL )
        memcpy( slot.m_input.m_bytes, inputBytes, inputSize );

    slot.m_snapshot.SetDataSize( 0U );
    if ( PHYSICSRESULT_SUCCESS != world.WriteState( slot.m_snapshot ) )
    {
        slot.m_valid = false;
        return false;
    }

    slot.m_poses.clear();
    slot.m_poses.reserve( trackedBodies.size() );
    for ( size_t i = 0; i < trackedBodies.size(); ++i )
    {
        TPoseEntry entry;
        entry.m_bodyId = trackedBodies[ i ];
        entry.m_transform = world.GetBodyTransform( trackedBodies[ i ] );
        entry.m_boundingRadius = ( boundingRadii != GUCEF_NULL && i < boundingRadii->size() )
                               ? ( *boundingRadii )[ i ]
                               : TMathTraits::One();
        slot.m_poses.push_back( entry );
    }

    UpdateTickBounds( tick );
    return true;
}

template < typename T, typename TPosition >
bool
CTPhysicsRewindBuffer< T, TPosition >::RollbackAndResimulate3D( UInt64 targetTick,
                                                                 UInt64 currentTick,
                                                                 TWorld3D& world,
                                                                 TApplyInput3DCallback applyInputCb,
                                                                 void* userData,
                                                                 const T& stepDt )
{
    if ( !HasTick( targetTick ) || currentTick < targetTick )
        return false;

    const SRewindSlot& startSlot = m_slots[ static_cast< size_t >( targetTick % m_slots.size() ) ];
    if ( PHYSICSRESULT_SUCCESS != world.ReadState( startSlot.m_snapshot ) )
        return false;

    for ( UInt64 t = targetTick; t < currentTick; ++t )
    {
        if ( !HasTick( t ) )
            return false;
        const SRewindSlot& s = m_slots[ static_cast< size_t >( t % m_slots.size() ) ];
        if ( applyInputCb != GUCEF_NULL )
            applyInputCb( t, s.m_input.m_bytes, s.m_input.m_byteCount, world, userData );
        if ( PHYSICSRESULT_SUCCESS != world.Step( stepDt ) )
            return false;
    }
    return true;
}

template < typename T, typename TPosition >
bool
CTPhysicsRewindBuffer< T, TPosition >::RecordTick2D( UInt64 tick,
                                                     const TWorld2D& world,
                                                     const void* inputBytes,
                                                     UInt32 inputSize )
{
    if ( m_slots.empty() || inputSize > SPhysicsInputFrame::MaxInlineInputBytes )
        return false;

    SRewindSlot& slot = m_slots[ static_cast< size_t >( tick % m_slots.size() ) ];
    slot.m_tick = tick;
    slot.m_valid = true;
    slot.m_input.m_tick = tick;
    slot.m_input.m_byteCount = inputSize;
    if ( inputSize > 0U && inputBytes != GUCEF_NULL )
        memcpy( slot.m_input.m_bytes, inputBytes, inputSize );

    slot.m_snapshot.SetDataSize( 0U );
    if ( !world.WriteState( slot.m_snapshot ) )
    {
        slot.m_valid = false;
        return false;
    }

    UpdateTickBounds( tick );
    return true;
}

template < typename T, typename TPosition >
bool
CTPhysicsRewindBuffer< T, TPosition >::RollbackAndResimulate2D( UInt64 targetTick,
                                                                 UInt64 currentTick,
                                                                 TWorld2D& world,
                                                                 TApplyInput2DCallback applyInputCb,
                                                                 void* userData,
                                                                 const T& stepDt )
{
    if ( !HasTick( targetTick ) || currentTick < targetTick )
        return false;

    const SRewindSlot& startSlot = m_slots[ static_cast< size_t >( targetTick % m_slots.size() ) ];
    if ( !world.ReadState( startSlot.m_snapshot ) )
        return false;

    for ( UInt64 t = targetTick; t < currentTick; ++t )
    {
        if ( !HasTick( t ) )
            return false;
        const SRewindSlot& s = m_slots[ static_cast< size_t >( t % m_slots.size() ) ];
        if ( applyInputCb != GUCEF_NULL )
            applyInputCb( t, s.m_input.m_bytes, s.m_input.m_byteCount, world, userData );
        world.Step( stepDt );
    }
    return true;
}

template < typename T, typename TPosition >
bool
CTPhysicsRewindBuffer< T, TPosition >::QueryPoseAtTick( UInt64 targetTick,
                                                        const SPhysicsObjectId& bodyId,
                                                        TTransform3& outTransform ) const
{
    if ( !HasTick( targetTick ) )
        return false;
    const SRewindSlot& slot = m_slots[ static_cast< size_t >( targetTick % m_slots.size() ) ];
    for ( size_t i = 0; i < slot.m_poses.size(); ++i )
    {
        if ( slot.m_poses[ i ].m_bodyId == bodyId )
        {
            outTransform = slot.m_poses[ i ].m_transform;
            return true;
        }
    }
    return false;
}

template < typename T, typename TPosition >
bool
CTPhysicsRewindBuffer< T, TPosition >::RayCastAtTick( UInt64 targetTick,
                                                      const TVector3& rayOrigin,
                                                      const TVector3& rayDir,
                                                      const T& maxDist,
                                                      SPhysicsObjectId& outHitBodyId,
                                                      T& outHitDist ) const
{
    outHitBodyId = SPhysicsObjectId::Invalid();
    outHitDist = maxDist;
    if ( !HasTick( targetTick ) )
        return false;

    const T zero = TMathTraits::Zero();
    const T eps = TKind::FromFloat64( 1e-6 );
    const T dLen = rayDir.GetLength();
    if ( dLen <= eps )
        return false;
    const TVector3 dNorm = rayDir / dLen;

    const SRewindSlot& slot = m_slots[ static_cast< size_t >( targetTick % m_slots.size() ) ];
    T bestDist = maxDist;
    bool found = false;
    for ( size_t i = 0; i < slot.m_poses.size(); ++i )
    {
        const TPoseEntry& entry = slot.m_poses[ i ];
        const TVector3 c( static_cast< T >( entry.m_transform.position.x ) - rayOrigin.x,
                          static_cast< T >( entry.m_transform.position.y ) - rayOrigin.y,
                          static_cast< T >( entry.m_transform.position.z ) - rayOrigin.z );
        const T proj = c.Dot( dNorm );
        if ( proj < zero )
            continue;
        const T perpSq = c.GetSquaredLength() - proj * proj;
        const T rSq = entry.m_boundingRadius * entry.m_boundingRadius;
        if ( perpSq > rSq )
            continue;
        T hitT = proj - TMathTraits::Sqrt( rSq - perpSq );
        if ( hitT < zero )
            hitT = zero;
        if ( hitT < bestDist )
        {
            bestDist = hitT;
            outHitBodyId = entry.m_bodyId;
            outHitDist = hitT;
            found = true;
        }
    }
    return found;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      EXPLICIT INSTANTIATIONS                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

GUCEF_PHYSICS_INSTANTIATE_TEMPLATE_CLASS_PREFIX CTPhysicsRewindBuffer< Float32, Float32 >;
GUCEF_PHYSICS_INSTANTIATE_TEMPLATE_CLASS_PREFIX CTPhysicsRewindBuffer< Float32, Float64 >;
GUCEF_PHYSICS_INSTANTIATE_TEMPLATE_CLASS_PREFIX CTPhysicsRewindBuffer< Float64, Float64 >;
GUCEF_PHYSICS_INSTANTIATE_TEMPLATE_CLASS_PREFIX CTPhysicsRewindBuffer< MATH::TFixed32_32, MATH::TFixed32_32 >;

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace PHYSICS */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
