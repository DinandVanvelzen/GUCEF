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

#include "gucefPHYSICS_CTIslandManager.h"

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

CIslandManager::CIslandManager( void )
    : m_islands()
    , m_freeIslandIds()
    , m_bodyIslandId()
    , m_liveIslandCount( 0 )
{
}

/*-------------------------------------------------------------------------*/

CIslandManager::~CIslandManager()
{
}

/*-------------------------------------------------------------------------*/

void
CIslandManager::Clear( void )
{
    m_islands.clear();
    m_freeIslandIds.clear();
    m_bodyIslandId.clear();
    m_liveIslandCount = 0;
}

/*-------------------------------------------------------------------------*/

void
CIslandManager::EnsureBodyCapacity( UInt32 bodyCapacity )
{
    if ( static_cast< UInt32 >( m_bodyIslandId.size() ) < bodyCapacity )
        m_bodyIslandId.resize( static_cast< size_t >( bodyCapacity ), InvalidIslandId );
}

/*-------------------------------------------------------------------------*/

void
CIslandManager::SortUniqueUInt32( GUCEF::vector< UInt32 >& values )
{
    const size_t n = values.size();
    if ( n < 2U )
        return;

    /* Deterministic insertion sort (islands are typically small to moderate) */
    for ( size_t i = 1U; i < n; ++i )
    {
        const UInt32 key = values[ i ];
        size_t j = i;
        while ( j > 0U && key < values[ j - 1U ] )
        {
            values[ j ] = values[ j - 1U ];
            --j;
        }
        values[ j ] = key;
    }

    size_t write = 1U;
    for ( size_t read = 1U; read < n; ++read )
    {
        if ( values[ read ] != values[ write - 1U ] )
            values[ write++ ] = values[ read ];
    }
    values.resize( write );
}

/*-------------------------------------------------------------------------*/

UInt32
CIslandManager::FindRoot( GUCEF::vector< UInt32 >& parent, UInt32 x )
{
    UInt32 root = x;
    while ( parent[ root ] != root )
        root = parent[ root ];
    while ( parent[ x ] != root )
    {
        const UInt32 next = parent[ x ];
        parent[ x ] = root;
        x = next;
    }
    return root;
}

/*-------------------------------------------------------------------------*/

UInt32
CIslandManager::AllocateIsland( void )
{
    UInt32 id = 0;
    if ( !m_freeIslandIds.empty() )
    {
        id = m_freeIslandIds.back();
        m_freeIslandIds.pop_back();
    }
    else
    {
        id = static_cast< UInt32 >( m_islands.size() );
        m_islands.push_back( SIslandRecord() );
    }
    SIslandRecord& isl = m_islands[ id ];
    isl.islandId = id;
    isl.bodyIndices.clear();
    isl.asleep = false;
    isl.splitCandidate = false;
    isl.alive = true;
    ++m_liveIslandCount;
    return id;
}

/*-------------------------------------------------------------------------*/

UInt32
CIslandManager::AddDynamicBody( UInt32 bodyIndex, bool startAsleep )
{
    EnsureBodyCapacity( bodyIndex + 1U );
    if ( m_bodyIslandId[ bodyIndex ] != InvalidIslandId )
        RemoveBody( bodyIndex );

    const UInt32 id = AllocateIsland();
    SIslandRecord& isl = m_islands[ id ];
    isl.bodyIndices.push_back( bodyIndex );
    isl.asleep = startAsleep;
    m_bodyIslandId[ bodyIndex ] = id;
    return id;
}

/*-------------------------------------------------------------------------*/

void
CIslandManager::RemoveBody( UInt32 bodyIndex )
{
    if ( bodyIndex >= static_cast< UInt32 >( m_bodyIslandId.size() ) )
        return;
    const UInt32 id = m_bodyIslandId[ bodyIndex ];
    m_bodyIslandId[ bodyIndex ] = InvalidIslandId;
    if ( id == InvalidIslandId || id >= static_cast< UInt32 >( m_islands.size() ) )
        return;

    SIslandRecord& isl = m_islands[ id ];
    if ( !isl.alive )
        return;

    for ( size_t i = 0; i < isl.bodyIndices.size(); ++i )
    {
        if ( isl.bodyIndices[ i ] == bodyIndex )
        {
            isl.bodyIndices.erase( isl.bodyIndices.begin() + static_cast< ptrdiff_t >( i ) );
            break;
        }
    }

    if ( isl.bodyIndices.empty() )
    {
        isl.alive = false;
        isl.asleep = false;
        isl.splitCandidate = false;
        m_freeIslandIds.push_back( id );
        if ( m_liveIslandCount > 0 )
            --m_liveIslandCount;
    }
    else
    {
        isl.splitCandidate = true;
    }
}

/*-------------------------------------------------------------------------*/

bool
CIslandManager::LinkBodies( UInt32 bodyIndexA, UInt32 bodyIndexB, GUCEF::vector< UInt32 >& outWokenBodies )
{
    if ( bodyIndexA == bodyIndexB )
        return false;
    if ( bodyIndexA >= static_cast< UInt32 >( m_bodyIslandId.size() )
      || bodyIndexB >= static_cast< UInt32 >( m_bodyIslandId.size() ) )
        return false;

    const UInt32 idA = m_bodyIslandId[ bodyIndexA ];
    const UInt32 idB = m_bodyIslandId[ bodyIndexB ];
    if ( idA == InvalidIslandId || idB == InvalidIslandId )
        return false;
    if ( idA == idB )
        return false;

    const UInt32 dstId = ( idA < idB ) ? idA : idB;
    const UInt32 srcId = ( idA < idB ) ? idB : idA;

    SIslandRecord& dst = m_islands[ dstId ];
    SIslandRecord& src = m_islands[ srcId ];
    if ( !dst.alive || !src.alive )
        return false;

    const bool anyAwake = ( !dst.asleep || !src.asleep );
    if ( anyAwake )
    {
        if ( dst.asleep )
        {
            for ( size_t i = 0; i < dst.bodyIndices.size(); ++i )
                outWokenBodies.push_back( dst.bodyIndices[ i ] );
        }
        if ( src.asleep )
        {
            for ( size_t i = 0; i < src.bodyIndices.size(); ++i )
                outWokenBodies.push_back( src.bodyIndices[ i ] );
        }
        dst.asleep = false;
    }

    for ( size_t i = 0; i < src.bodyIndices.size(); ++i )
    {
        const UInt32 b = src.bodyIndices[ i ];
        dst.bodyIndices.push_back( b );
        m_bodyIslandId[ b ] = dstId;
    }
    SortUniqueUInt32( dst.bodyIndices );
    dst.splitCandidate = dst.splitCandidate || src.splitCandidate;

    src.bodyIndices.clear();
    src.alive = false;
    src.asleep = false;
    src.splitCandidate = false;
    m_freeIslandIds.push_back( srcId );
    if ( m_liveIslandCount > 0 )
        --m_liveIslandCount;
    return true;
}

/*-------------------------------------------------------------------------*/

void
CIslandManager::MarkSplitCandidateForBody( UInt32 bodyIndex )
{
    if ( bodyIndex >= static_cast< UInt32 >( m_bodyIslandId.size() ) )
        return;
    const UInt32 id = m_bodyIslandId[ bodyIndex ];
    if ( id != InvalidIslandId && id < static_cast< UInt32 >( m_islands.size() ) && m_islands[ id ].alive )
    {
        if ( m_islands[ id ].bodyIndices.size() > 1U )
            m_islands[ id ].splitCandidate = true;
    }
}

/*-------------------------------------------------------------------------*/

void
CIslandManager::WakeIslandOfBody( UInt32 bodyIndex, GUCEF::vector< UInt32 >& outWokenBodies )
{
    if ( bodyIndex >= static_cast< UInt32 >( m_bodyIslandId.size() ) )
        return;
    const UInt32 id = m_bodyIslandId[ bodyIndex ];
    if ( id == InvalidIslandId || id >= static_cast< UInt32 >( m_islands.size() ) )
        return;

    SIslandRecord& isl = m_islands[ id ];
    if ( !isl.alive || !isl.asleep )
        return;

    isl.asleep = false;
    for ( size_t i = 0; i < isl.bodyIndices.size(); ++i )
        outWokenBodies.push_back( isl.bodyIndices[ i ] );
}

/*-------------------------------------------------------------------------*/

void
CIslandManager::SetIslandAsleep( UInt32 islandId, bool asleep )
{
    if ( islandId < static_cast< UInt32 >( m_islands.size() ) && m_islands[ islandId ].alive )
        m_islands[ islandId ].asleep = asleep;
}

/*-------------------------------------------------------------------------*/

bool
CIslandManager::TrySplitOneCandidate( const GUCEF::vector< UInt64 >& liveDynamicEdges )
{
    UInt32 targetId = InvalidIslandId;
    for ( size_t i = 0; i < m_islands.size(); ++i )
    {
        if ( m_islands[ i ].alive && m_islands[ i ].splitCandidate )
        {
            targetId = static_cast< UInt32 >( i );
            break;
        }
    }
    if ( targetId == InvalidIslandId )
        return false;

    SIslandRecord& isl = m_islands[ targetId ];
    isl.splitCandidate = false;
    const size_t memberCount = isl.bodyIndices.size();
    if ( memberCount <= 1U )
        return false;

    /* Copy sorted member list and union-find over edges touching this island */
    GUCEF::vector< UInt32 > members = isl.bodyIndices;
    GUCEF::vector< UInt32 > parent( memberCount, 0U );
    for ( size_t i = 0; i < memberCount; ++i )
        parent[ i ] = static_cast< UInt32 >( i );

    for ( size_t e = 0; e < liveDynamicEdges.size(); ++e )
    {
        const UInt32 bA = static_cast< UInt32 >( liveDynamicEdges[ e ] >> 32 );
        const UInt32 bB = static_cast< UInt32 >( liveDynamicEdges[ e ] & 0xFFFFFFFFULL );
        if ( bA >= static_cast< UInt32 >( m_bodyIslandId.size() )
          || bB >= static_cast< UInt32 >( m_bodyIslandId.size() ) )
            continue;
        if ( m_bodyIslandId[ bA ] != targetId || m_bodyIslandId[ bB ] != targetId )
            continue;

        /* Binary search in sorted members */
        size_t loA = 0, hiA = memberCount;
        while ( loA < hiA )
        {
            const size_t mid = loA + ( hiA - loA ) / 2U;
            if ( members[ mid ] < bA ) loA = mid + 1U; else hiA = mid;
        }
        size_t loB = 0, hiB = memberCount;
        while ( loB < hiB )
        {
            const size_t mid = loB + ( hiB - loB ) / 2U;
            if ( members[ mid ] < bB ) loB = mid + 1U; else hiB = mid;
        }
        if ( loA < memberCount && loB < memberCount && members[ loA ] == bA && members[ loB ] == bB )
        {
            const UInt32 rA = FindRoot( parent, static_cast< UInt32 >( loA ) );
            const UInt32 rB = FindRoot( parent, static_cast< UInt32 >( loB ) );
            if ( rA != rB )
            {
                if ( rA < rB )
                    parent[ rB ] = rA;
                else
                    parent[ rA ] = rB;
            }
        }
    }

    /* Count distinct roots (each root is its smallest body's local index) */
    const UInt32 primaryRoot = FindRoot( parent, 0U );
    bool hasSplit = false;
    for ( size_t i = 1U; i < memberCount; ++i )
    {
        if ( FindRoot( parent, static_cast< UInt32 >( i ) ) != primaryRoot )
        {
            hasSplit = true;
            break;
        }
    }
    if ( !hasSplit )
        return false;

    const bool wasAsleep = isl.asleep;
    GUCEF::vector< UInt32 > rootToIsland( memberCount, InvalidIslandId );
    rootToIsland[ primaryRoot ] = targetId;
    m_islands[ targetId ].bodyIndices.clear();

    for ( size_t i = 0; i < memberCount; ++i )
    {
        const UInt32 root = FindRoot( parent, static_cast< UInt32 >( i ) );
        UInt32 dstId = rootToIsland[ root ];
        if ( dstId == InvalidIslandId )
        {
            dstId = AllocateIsland();
            m_islands[ dstId ].asleep = wasAsleep;
            rootToIsland[ root ] = dstId;
        }
        m_islands[ dstId ].bodyIndices.push_back( members[ i ] );
        m_bodyIslandId[ members[ i ] ] = dstId;
    }

    return true;
}

/*-------------------------------------------------------------------------*/

UInt32
CIslandManager::GetBodyIslandId( UInt32 bodyIndex ) const
{
    if ( bodyIndex >= static_cast< UInt32 >( m_bodyIslandId.size() ) )
        return InvalidIslandId;
    return m_bodyIslandId[ bodyIndex ];
}

/*-------------------------------------------------------------------------*/

const CIslandManager::SIslandRecord*
CIslandManager::GetIsland( UInt32 islandId ) const
{
    if ( islandId >= static_cast< UInt32 >( m_islands.size() ) )
        return GUCEF_NULL;
    return m_islands[ islandId ].alive ? &m_islands[ islandId ] : GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

void
CIslandManager::HashState( CPhysicsStateHasher& hasher ) const
{
    hasher.UpdateUInt32( static_cast< UInt32 >( m_bodyIslandId.size() ) );
    for ( size_t i = 0; i < m_bodyIslandId.size(); ++i )
        hasher.UpdateUInt32( m_bodyIslandId[ i ] );

    hasher.UpdateUInt32( m_liveIslandCount );
    for ( size_t i = 0; i < m_islands.size(); ++i )
    {
        const SIslandRecord& isl = m_islands[ i ];
        if ( !isl.alive )
            continue;
        hasher.UpdateUInt32( isl.islandId );
        hasher.UpdateBool( isl.asleep );
        hasher.UpdateBool( isl.splitCandidate );
        hasher.UpdateUInt32( static_cast< UInt32 >( isl.bodyIndices.size() ) );
        for ( size_t k = 0; k < isl.bodyIndices.size(); ++k )
            hasher.UpdateUInt32( isl.bodyIndices[ k ] );
    }
}

/*-------------------------------------------------------------------------*/

UInt32
CIslandManager::ComputeSerializedByteSize( void ) const
{
    UInt32 bytes = static_cast< UInt32 >( sizeof( UInt32 ) ) * 2U; /* islandCount + bodyMapSize */
    bytes += static_cast< UInt32 >( m_bodyIslandId.size() ) * static_cast< UInt32 >( sizeof( UInt32 ) );
    for ( size_t i = 0; i < m_islands.size(); ++i )
    {
        if ( !m_islands[ i ].alive )
            continue;
        bytes += static_cast< UInt32 >( sizeof( UInt32 ) ) * 2U + 2U;
        bytes += static_cast< UInt32 >( m_islands[ i ].bodyIndices.size() ) * static_cast< UInt32 >( sizeof( UInt32 ) );
    }
    return bytes;
}

/*-------------------------------------------------------------------------*/

void
CIslandManager::WriteState( CORE::CDynamicBuffer& out, UInt32& offset ) const
{
    const UInt32 bodyMapSize = static_cast< UInt32 >( m_bodyIslandId.size() );
    out.CopyFrom( offset, sizeof( UInt32 ), &bodyMapSize ); offset += sizeof( UInt32 );
    for ( UInt32 i = 0; i < bodyMapSize; ++i )
    {
        out.CopyFrom( offset, sizeof( UInt32 ), &m_bodyIslandId[ i ] );
        offset += sizeof( UInt32 );
    }

    out.CopyFrom( offset, sizeof( UInt32 ), &m_liveIslandCount ); offset += sizeof( UInt32 );
    for ( size_t i = 0; i < m_islands.size(); ++i )
    {
        const SIslandRecord& isl = m_islands[ i ];
        if ( !isl.alive )
            continue;
        out.CopyFrom( offset, sizeof( UInt32 ), &isl.islandId ); offset += sizeof( UInt32 );
        const UInt8 flags[ 2 ] = { isl.asleep ? 1U : 0U, isl.splitCandidate ? 1U : 0U };
        out.CopyFrom( offset, 2U, flags ); offset += 2U;
        const UInt32 memberCount = static_cast< UInt32 >( isl.bodyIndices.size() );
        out.CopyFrom( offset, sizeof( UInt32 ), &memberCount ); offset += sizeof( UInt32 );
        for ( UInt32 k = 0; k < memberCount; ++k )
        {
            out.CopyFrom( offset, sizeof( UInt32 ), &isl.bodyIndices[ k ] );
            offset += sizeof( UInt32 );
        }
    }
}

/*-------------------------------------------------------------------------*/

bool
CIslandManager::ReadState( const CORE::CDynamicBuffer& in, UInt32& offset, UInt32 endOffset )
{
    if ( static_cast< UInt64 >( offset ) + static_cast< UInt64 >( sizeof( UInt32 ) ) > static_cast< UInt64 >( endOffset ) )
        return false;

    UInt32 bodyMapSize = 0;
    in.CopyTo( offset, sizeof( UInt32 ), &bodyMapSize ); offset += sizeof( UInt32 );
    if ( static_cast< UInt64 >( offset ) + static_cast< UInt64 >( bodyMapSize ) * static_cast< UInt64 >( sizeof( UInt32 ) ) + sizeof( UInt32 ) > static_cast< UInt64 >( endOffset ) )
        return false;

    Clear();
    m_bodyIslandId.resize( static_cast< size_t >( bodyMapSize ), InvalidIslandId );
    for ( UInt32 i = 0; i < bodyMapSize; ++i )
    {
        in.CopyTo( offset, sizeof( UInt32 ), &m_bodyIslandId[ i ] );
        offset += sizeof( UInt32 );
    }

    UInt32 liveCount = 0;
    in.CopyTo( offset, sizeof( UInt32 ), &liveCount ); offset += sizeof( UInt32 );

    UInt32 maxIslandId = 0;
    bool hasAny = false;
    GUCEF::vector< SIslandRecord > parsed;
    parsed.reserve( liveCount );

    for ( UInt32 i = 0; i < liveCount; ++i )
    {
        if ( static_cast< UInt64 >( offset ) + static_cast< UInt64 >( sizeof( UInt32 ) ) * 2U + 2U > static_cast< UInt64 >( endOffset ) )
            return false;
        SIslandRecord isl;
        in.CopyTo( offset, sizeof( UInt32 ), &isl.islandId ); offset += sizeof( UInt32 );
        UInt8 flags[ 2 ] = { 0 };
        in.CopyTo( offset, 2U, flags ); offset += 2U;
        isl.asleep = ( 0 != flags[ 0 ] );
        isl.splitCandidate = ( 0 != flags[ 1 ] );
        isl.alive = true;

        UInt32 memberCount = 0;
        in.CopyTo( offset, sizeof( UInt32 ), &memberCount ); offset += sizeof( UInt32 );
        if ( static_cast< UInt64 >( offset ) + static_cast< UInt64 >( memberCount ) * static_cast< UInt64 >( sizeof( UInt32 ) ) > static_cast< UInt64 >( endOffset ) )
            return false;

        isl.bodyIndices.resize( static_cast< size_t >( memberCount ), 0U );
        for ( UInt32 k = 0; k < memberCount; ++k )
        {
            in.CopyTo( offset, sizeof( UInt32 ), &isl.bodyIndices[ k ] );
            offset += sizeof( UInt32 );
        }
        if ( !hasAny || isl.islandId > maxIslandId )
        {
            maxIslandId = isl.islandId;
            hasAny = true;
        }
        parsed.push_back( isl );
    }

    if ( hasAny )
    {
        m_islands.resize( static_cast< size_t >( maxIslandId ) + 1U );
        for ( size_t i = 0; i < parsed.size(); ++i )
            m_islands[ parsed[ i ].islandId ] = parsed[ i ];
        for ( UInt32 id = 0; id <= maxIslandId; ++id )
        {
            if ( !m_islands[ id ].alive )
                m_freeIslandIds.push_back( id );
        }
    }
    m_liveIslandCount = liveCount;
    return true;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace PHYSICS */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
