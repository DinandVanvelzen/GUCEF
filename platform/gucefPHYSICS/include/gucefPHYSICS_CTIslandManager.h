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

#ifndef GUCEF_PHYSICS_CTISLANDMANAGER_H
#define GUCEF_PHYSICS_CTISLANDMANAGER_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CDYNAMICBUFFER_H
#include "CDynamicBuffer.h"
#define GUCEF_CORE_CDYNAMICBUFFER_H
#endif /* GUCEF_CORE_CDYNAMICBUFFER_H ? */

#ifndef GUCEF_PHYSICS_CPHYSICSSTATEHASHER_H
#include "gucefPHYSICS_CPhysicsStateHasher.h"
#define GUCEF_PHYSICS_CPHYSICSSTATEHASHER_H
#endif /* GUCEF_PHYSICS_CPHYSICSSTATEHASHER_H ? */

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
 *  Persistent island manager for dynamic rigid bodies (design §6.7).
 *  Links islands when touching contacts begin or joints connect; removing a link
 *  marks the island as a split candidate. At most one candidate island is split
 *  per step using deterministic union-find in canonical edge order.
 */
class GUCEF_PHYSICS_PUBLIC_CPP CIslandManager
{
    public:

    enum { InvalidIslandId = 0xFFFFFFFFU };

    // GUCEF_STRUCT_JUSTIFIED: persistent island membership record aggregate
    struct SIslandRecord
    {
        UInt32 islandId;
        GUCEF::vector< UInt32 > bodyIndices;
        bool asleep;
        bool splitCandidate;
        bool alive;

        SIslandRecord( void )
            : islandId( InvalidIslandId )
            , bodyIndices()
            , asleep( false )
            , splitCandidate( false )
            , alive( false )
        {
        }
    };

    CIslandManager( void );
    ~CIslandManager();

    void Clear( void );
    void EnsureBodyCapacity( UInt32 bodyCapacity );

    UInt32 AddDynamicBody( UInt32 bodyIndex, bool startAsleep );
    void RemoveBody( UInt32 bodyIndex );

    /** Merges the islands of two dynamic bodies; wakes merged island if either was awake */
    bool LinkBodies( UInt32 bodyIndexA, UInt32 bodyIndexB, GUCEF::vector< UInt32 >& outWokenBodies );

    /** Marks the island containing bodyIndex as needing a split check */
    void MarkSplitCandidateForBody( UInt32 bodyIndex );

    /** Wakes the entire island containing bodyIndex; appends woken body indices to outWokenBodies */
    void WakeIslandOfBody( UInt32 bodyIndex, GUCEF::vector< UInt32 >& outWokenBodies );

    /** Marks island containing bodyIndex as asleep (caller moves bodies to sleeping set) */
    void SetIslandAsleep( UInt32 islandId, bool asleep );

    /**
     *  Splits at most ONE candidate island using the provided canonical dynamic body edges
     *  (packed (minIdx << 32) | maxIdx). Child islands are numbered by smallest body index.
     */
    bool TrySplitOneCandidate( const GUCEF::vector< UInt64 >& liveDynamicEdges );

    UInt32 GetBodyIslandId( UInt32 bodyIndex ) const;
    const SIslandRecord* GetIsland( UInt32 islandId ) const;
    const GUCEF::vector< SIslandRecord >& GetIslands( void ) const { return m_islands; }
    UInt32 GetLiveIslandCount( void ) const { return m_liveIslandCount; }

    void HashState( CPhysicsStateHasher& hasher ) const;
    void WriteState( CORE::CDynamicBuffer& out, UInt32& offset ) const;
    bool ReadState( const CORE::CDynamicBuffer& in, UInt32& offset, UInt32 endOffset );
    UInt32 ComputeSerializedByteSize( void ) const;

    private:

    static void SortUniqueUInt32( GUCEF::vector< UInt32 >& values );
    static UInt32 FindRoot( GUCEF::vector< UInt32 >& parent, UInt32 x );
    UInt32 AllocateIsland( void );

    GUCEF::vector< SIslandRecord > m_islands;
    GUCEF::vector< UInt32 > m_freeIslandIds;
    GUCEF::vector< UInt32 > m_bodyIslandId;
    UInt32 m_liveIslandCount;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace PHYSICS */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_PHYSICS_CTISLANDMANAGER_H ? */
