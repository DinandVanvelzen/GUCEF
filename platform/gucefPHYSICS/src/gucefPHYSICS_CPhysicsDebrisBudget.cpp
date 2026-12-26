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

#ifndef GUCEF_PHYSICS_CPHYSICSSTATEHASHER_H
#include "gucefPHYSICS_CPhysicsStateHasher.h"
#define GUCEF_PHYSICS_CPHYSICSSTATEHASHER_H
#endif /* GUCEF_PHYSICS_CPHYSICSSTATEHASHER_H ? */

#include "gucefPHYSICS_CPhysicsDebrisBudget.h"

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

CPhysicsDebrisBudget::CPhysicsDebrisBudget( void )
    : m_maxActiveChunks( 0U )
    , m_activeCount( 0U )
    , m_ringCursor( 0U )
    , m_evictionCount( 0U )
    , m_maxAgeSeconds( 30.0f )
    , m_maxDistance( 100.0f )
    , m_acceleratedSleepTime( 0.5f )
    , m_slots()
{
}

CPhysicsDebrisBudget::~CPhysicsDebrisBudget()
{
}

void
CPhysicsDebrisBudget::Clear( void )
{
    m_maxActiveChunks = 0U;
    m_activeCount = 0U;
    m_ringCursor = 0U;
    m_evictionCount = 0U;
    m_slots.clear();
}

void
CPhysicsDebrisBudget::Initialize( UInt32 maxActiveChunks,
                                  Float32 maxAgeSeconds,
                                  Float32 maxDistance,
                                  Float32 acceleratedSleepTime )
{
    m_maxActiveChunks = maxActiveChunks;
    m_activeCount = 0U;
    m_ringCursor = 0U;
    m_evictionCount = 0U;
    m_maxAgeSeconds = maxAgeSeconds;
    m_maxDistance = maxDistance;
    m_acceleratedSleepTime = acceleratedSleepTime;
    m_slots.resize( maxActiveChunks );
    for ( UInt32 i = 0U; i < maxActiveChunks; ++i )
    {
        m_slots[ i ] = SPhysicsDebrisSlot();
        m_slots[ i ].m_slotIndex = i;
    }
}

UInt32
CPhysicsDebrisBudget::AcquireSlot( const SPhysicsObjectId& bodyId,
                                   UInt32 chunkIndex,
                                   SPhysicsObjectId* outEvictedBodyId )
{
    if ( outEvictedBodyId != GUCEF_NULL )
        *outEvictedBodyId = SPhysicsObjectId::Invalid();
    if ( m_maxActiveChunks == 0U )
        return GUCEF_UINT32MAX;

    UInt32 slotIdx = GUCEF_UINT32MAX;
    for ( UInt32 i = 0U; i < m_maxActiveChunks; ++i )
    {
        if ( !m_slots[ i ].m_active )
        {
            slotIdx = i;
            ++m_activeCount;
            break;
        }
    }

    if ( slotIdx == GUCEF_UINT32MAX )
    {
        slotIdx = m_ringCursor;
        m_ringCursor = ( m_ringCursor + 1U ) % m_maxActiveChunks;
        if ( outEvictedBodyId != GUCEF_NULL )
            *outEvictedBodyId = m_slots[ slotIdx ].m_bodyId;
        ++m_evictionCount;
    }

    SPhysicsDebrisSlot& slot = m_slots[ slotIdx ];
    slot.m_bodyId = bodyId;
    slot.m_chunkIndex = chunkIndex;
    slot.m_active = true;
    slot.m_ageSeconds = 0.0f;
    slot.m_sleepTimer = 0.0f;
    slot.m_culledByAge = false;
    slot.m_culledByDistance = false;
    return slotIdx;
}

bool
CPhysicsDebrisBudget::ReleaseSlot( UInt32 slotIndex )
{
    if ( slotIndex >= m_maxActiveChunks || !m_slots[ slotIndex ].m_active )
        return false;
    m_slots[ slotIndex ].m_active = false;
    m_slots[ slotIndex ].m_bodyId = SPhysicsObjectId::Invalid();
    if ( m_activeCount > 0U )
        --m_activeCount;
    return true;
}

void
CPhysicsDebrisBudget::Update( Float32 dt,
                              const MATH::CTVector3D< Float32 >& viewerPos,
                              const GUCEF::vector< MATH::CTVector3D< Float32 > >& slotPositions,
                              GUCEF::vector< UInt32 >& outCulledSlots )
{
    outCulledSlots.clear();
    const Float32 maxDistSq = m_maxDistance * m_maxDistance;
    for ( UInt32 i = 0U; i < m_maxActiveChunks; ++i )
    {
        SPhysicsDebrisSlot& slot = m_slots[ i ];
        if ( !slot.m_active )
            continue;
        slot.m_ageSeconds += dt;
        bool cull = false;
        if ( m_maxAgeSeconds > 0.0f && slot.m_ageSeconds >= m_maxAgeSeconds )
        {
            slot.m_culledByAge = true;
            cull = true;
        }
        if ( m_maxDistance > 0.0f && i < static_cast< UInt32 >( slotPositions.size() ) )
        {
            const Float32 dSq = ( slotPositions[ i ] - viewerPos ).GetSquaredLength();
            if ( dSq > maxDistSq )
            {
                slot.m_culledByDistance = true;
                cull = true;
            }
        }
        if ( cull )
            outCulledSlots.push_back( i );
    }
}

const SPhysicsDebrisSlot&
CPhysicsDebrisBudget::GetSlot( UInt32 idx ) const
{
    return m_slots[ idx ];
}

UInt64
CPhysicsDebrisBudget::ComputeStateHash( void ) const
{
    CPhysicsStateHasher hasher;
    hasher.UpdateUInt32( m_maxActiveChunks );
    hasher.UpdateUInt32( m_activeCount );
    hasher.UpdateUInt32( m_ringCursor );
    hasher.UpdateUInt32( m_evictionCount );
    for ( size_t i = 0; i < m_slots.size(); ++i )
    {
        hasher.UpdateBool( m_slots[ i ].m_active );
        hasher.UpdateUInt32( m_slots[ i ].m_chunkIndex );
        hasher.UpdateUInt32( m_slots[ i ].m_bodyId.index );
    }
    return hasher.GetHash();
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace PHYSICS */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
