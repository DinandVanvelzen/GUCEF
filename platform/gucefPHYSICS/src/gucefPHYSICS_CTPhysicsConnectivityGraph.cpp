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

#include <algorithm>

#ifndef GUCEF_PHYSICS_CPHYSICSSTATEHASHER_H
#include "gucefPHYSICS_CPhysicsStateHasher.h"
#define GUCEF_PHYSICS_CPHYSICSSTATEHASHER_H
#endif /* GUCEF_PHYSICS_CPHYSICSSTATEHASHER_H ? */

#include "gucefPHYSICS_CTPhysicsConnectivityGraph.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace PHYSICS {

/*-------------------------------------------------------------------------//
//                                                                         //
//      HELPERS                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

// GUCEF_STRUCT_JUSTIFIED: deterministic comparator sorting connected components by smallest chunk index
struct SComponentSort
{
    static bool Less( const GUCEF::vector< UInt32 >& a, const GUCEF::vector< UInt32 >& b )
    {
        if ( a.empty() || b.empty() )
            return a.size() < b.size();
        return a[ 0 ] < b[ 0 ];
    }
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

template < typename T >
CTPhysicsConnectivityGraph< T >::CTPhysicsConnectivityGraph( void )
    : m_chunkCount( 0U )
    , m_bonds()
    , m_adjacency()
    , m_pendingStrain()
    , m_visitGen()
    , m_bfsQueue()
    , m_compVisitGen()
    , m_compGenCounter( 1U )
    , m_genCounter( 1U )
    , m_adjacencyDirty( false )
    , m_lastPeakStrain( TMathTraits::Zero() )
{
}

template < typename T >
CTPhysicsConnectivityGraph< T >::~CTPhysicsConnectivityGraph()
{
}

template < typename T >
void
CTPhysicsConnectivityGraph< T >::Clear( void )
{
    m_chunkCount = 0U;
    m_bonds.clear();
    m_adjacency.clear();
    m_pendingStrain.clear();
    m_visitGen.clear();
    m_bfsQueue.clear();
    m_compVisitGen.clear();
    m_compGenCounter = 1U;
    m_genCounter = 1U;
    m_adjacencyDirty = false;
    m_lastPeakStrain = TMathTraits::Zero();
}

template < typename T >
void
CTPhysicsConnectivityGraph< T >::Initialize( UInt32 chunkCount )
{
    Clear();
    m_chunkCount = chunkCount;
    m_adjacency.resize( chunkCount );
    m_pendingStrain.resize( chunkCount, TMathTraits::Zero() );
    m_visitGen.resize( chunkCount, 0U );
    m_compVisitGen.resize( chunkCount, 0U );
}

template < typename T >
UInt32
CTPhysicsConnectivityGraph< T >::AddBond( UInt32 chunkA,
                                          UInt32 chunkB,
                                          const T& contactArea,
                                          const T& breakThreshold,
                                          UInt32 flags )
{
    if ( chunkA >= m_chunkCount || chunkB >= m_chunkCount || chunkA == chunkB )
        return GUCEF_UINT32MAX;

    const UInt32 lo = ( chunkA < chunkB ) ? chunkA : chunkB;
    const UInt32 hi = ( chunkA < chunkB ) ? chunkB : chunkA;

    for ( size_t i = 0; i < m_bonds.size(); ++i )
    {
        if ( m_bonds[ i ].m_chunkA == lo && m_bonds[ i ].m_chunkB == hi )
            return static_cast< UInt32 >( i );
    }

    TBondEdge edge;
    edge.m_chunkA = lo;
    edge.m_chunkB = hi;
    edge.m_contactArea = contactArea;
    edge.m_strainAccumulator = TMathTraits::Zero();
    edge.m_breakThreshold = breakThreshold;
    edge.m_flags = flags;
    edge.m_broken = false;

    const UInt32 idx = static_cast< UInt32 >( m_bonds.size() );
    m_bonds.push_back( edge );
    m_adjacencyDirty = true;
    return idx;
}

template < typename T >
void
CTPhysicsConnectivityGraph< T >::RebuildAdjacency( void )
{
    if ( !m_adjacencyDirty )
        return;
    for ( size_t i = 0; i < m_adjacency.size(); ++i )
        m_adjacency[ i ].clear();
    for ( size_t b = 0; b < m_bonds.size(); ++b )
    {
        m_adjacency[ m_bonds[ b ].m_chunkA ].push_back( static_cast< UInt32 >( b ) );
        m_adjacency[ m_bonds[ b ].m_chunkB ].push_back( static_cast< UInt32 >( b ) );
    }
    m_adjacencyDirty = false;
}

template < typename T >
void
CTPhysicsConnectivityGraph< T >::InjectExternalStrain( UInt32 chunkIndex, const T& strainAmount )
{
    if ( chunkIndex >= m_chunkCount || strainAmount <= TMathTraits::Zero() )
        return;
    m_pendingStrain[ chunkIndex ] += strainAmount;
}

template < typename T >
UInt32
CTPhysicsConnectivityGraph< T >::PropagateAndBreak( UInt32 maxHops, const T& attenuationPerHop )
{
    RebuildAdjacency();
    const T zero = TMathTraits::Zero();
    const T minStrain = TKind::FromFloat64( 1e-5 );
    m_lastPeakStrain = zero;

    for ( UInt32 c = 0U; c < m_chunkCount; ++c )
    {
        const T seedStrain = m_pendingStrain[ c ];
        if ( seedStrain <= zero )
            continue;
        m_pendingStrain[ c ] = zero;

        ++m_genCounter;
        if ( m_genCounter == 0U )
        {
            for ( size_t i = 0; i < m_visitGen.size(); ++i )
                m_visitGen[ i ] = 0U;
            m_genCounter = 1U;
        }

        m_bfsQueue.clear();
        SBfsNode root;
        root.chunkIdx = c;
        root.hop = 0U;
        root.strain = seedStrain;
        m_bfsQueue.push_back( root );
        m_visitGen[ c ] = m_genCounter;

        size_t head = 0;
        while ( head < m_bfsQueue.size() )
        {
            const SBfsNode cur = m_bfsQueue[ head ];
            ++head;
            if ( cur.hop >= maxHops || cur.strain <= minStrain )
                continue;

            const GUCEF::vector< UInt32 >& adj = m_adjacency[ cur.chunkIdx ];
            for ( size_t k = 0; k < adj.size(); ++k )
            {
                TBondEdge& edge = m_bonds[ adj[ k ] ];
                if ( edge.m_broken )
                    continue;
                edge.m_strainAccumulator += cur.strain;
                if ( edge.m_strainAccumulator > m_lastPeakStrain )
                    m_lastPeakStrain = edge.m_strainAccumulator;

                const UInt32 nb = ( edge.m_chunkA == cur.chunkIdx ) ? edge.m_chunkB : edge.m_chunkA;
                if ( m_visitGen[ nb ] != m_genCounter )
                {
                    m_visitGen[ nb ] = m_genCounter;
                    SBfsNode next;
                    next.chunkIdx = nb;
                    next.hop = cur.hop + 1U;
                    next.strain = cur.strain * attenuationPerHop;
                    m_bfsQueue.push_back( next );
                }
            }
        }
    }

    UInt32 brokenNow = 0U;
    for ( size_t b = 0; b < m_bonds.size(); ++b )
    {
        TBondEdge& edge = m_bonds[ b ];
        if ( !edge.m_broken && edge.m_strainAccumulator >= edge.m_breakThreshold )
        {
            edge.m_broken = true;
            ++brokenNow;
        }
    }
    return brokenNow;
}

template < typename T >
void
CTPhysicsConnectivityGraph< T >::ExtractConnectedComponentsForSubset( const GUCEF::vector< UInt32 >& subsetChunks,
                                                                      GUCEF::vector< GUCEF::vector< UInt32 > >& outComponents ) const
{
    outComponents.clear();
    if ( subsetChunks.empty() )
        return;

    /* Ensure adjacency is built via const_cast (safe cache rebuild) */
    const_cast< CTPhysicsConnectivityGraph< T >* >( this )->RebuildAdjacency();

    GUCEF::vector< UInt32 > sortedSubset = subsetChunks;
    std::sort( sortedSubset.begin(), sortedSubset.end() );

    /* Mark subset membership using genCounter + 1 for allowed, genCounter + 2 for visited */
    m_compGenCounter += 2U;
    if ( m_compGenCounter < 3U )
    {
        for ( size_t i = 0; i < m_compVisitGen.size(); ++i )
            m_compVisitGen[ i ] = 0U;
        m_compGenCounter = 3U;
    }
    const UInt32 allowedMark = m_compGenCounter - 1U;
    const UInt32 visitedMark = m_compGenCounter;

    for ( size_t i = 0; i < sortedSubset.size(); ++i )
    {
        const UInt32 c = sortedSubset[ i ];
        if ( c < m_chunkCount )
            m_compVisitGen[ c ] = allowedMark;
    }

    GUCEF::vector< UInt32 > queue;
    for ( size_t i = 0; i < sortedSubset.size(); ++i )
    {
        const UInt32 seed = sortedSubset[ i ];
        if ( seed >= m_chunkCount || m_compVisitGen[ seed ] != allowedMark )
            continue;

        GUCEF::vector< UInt32 > comp;
        queue.clear();
        queue.push_back( seed );
        m_compVisitGen[ seed ] = visitedMark;

        size_t head = 0;
        while ( head < queue.size() )
        {
            const UInt32 cur = queue[ head ];
            ++head;
            comp.push_back( cur );

            const GUCEF::vector< UInt32 >& adj = m_adjacency[ cur ];
            for ( size_t k = 0; k < adj.size(); ++k )
            {
                const TBondEdge& edge = m_bonds[ adj[ k ] ];
                if ( edge.m_broken )
                    continue;
                const UInt32 nb = ( edge.m_chunkA == cur ) ? edge.m_chunkB : edge.m_chunkA;
                if ( nb < m_chunkCount && m_compVisitGen[ nb ] == allowedMark )
                {
                    m_compVisitGen[ nb ] = visitedMark;
                    queue.push_back( nb );
                }
            }
        }

        std::sort( comp.begin(), comp.end() );
        outComponents.push_back( comp );
    }

    std::sort( outComponents.begin(), outComponents.end(), SComponentSort::Less );
}

template < typename T >
void
CTPhysicsConnectivityGraph< T >::ExtractConnectedComponents( GUCEF::vector< GUCEF::vector< UInt32 > >& outComponents ) const
{
    GUCEF::vector< UInt32 > all( m_chunkCount );
    for ( UInt32 i = 0U; i < m_chunkCount; ++i )
        all[ i ] = i;
    ExtractConnectedComponentsForSubset( all, outComponents );
}

template < typename T >
UInt32
CTPhysicsConnectivityGraph< T >::GetBrokenBondCount( void ) const
{
    UInt32 count = 0U;
    for ( size_t i = 0; i < m_bonds.size(); ++i )
    {
        if ( m_bonds[ i ].m_broken )
            ++count;
    }
    return count;
}

template < typename T >
const typename CTPhysicsConnectivityGraph< T >::TBondEdge&
CTPhysicsConnectivityGraph< T >::GetBond( UInt32 idx ) const
{
    return m_bonds[ idx ];
}

template < typename T >
UInt64
CTPhysicsConnectivityGraph< T >::ComputeStateHash( void ) const
{
    CPhysicsStateHasher hasher;
    hasher.UpdateUInt32( m_chunkCount );
    hasher.UpdateUInt32( static_cast< UInt32 >( m_bonds.size() ) );
    for ( size_t i = 0; i < m_bonds.size(); ++i )
    {
        const TBondEdge& b = m_bonds[ i ];
        hasher.UpdateUInt32( b.m_chunkA );
        hasher.UpdateUInt32( b.m_chunkB );
        hasher.UpdateBool( b.m_broken );
        hasher.UpdateScalar( b.m_strainAccumulator );
    }
    return hasher.GetHash();
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      EXPLICIT INSTANTIATIONS                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

GUCEF_PHYSICS_INSTANTIATE_TEMPLATE_CLASS( CTPhysicsConnectivityGraph< Float32 > )
GUCEF_PHYSICS_INSTANTIATE_TEMPLATE_CLASS( CTPhysicsConnectivityGraph< Float64 > )
GUCEF_PHYSICS_INSTANTIATE_TEMPLATE_CLASS( CTPhysicsConnectivityGraph< MATH::TFixed32_32 > )

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace PHYSICS */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
