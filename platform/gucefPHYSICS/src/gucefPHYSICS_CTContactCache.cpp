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

#include "gucefPHYSICS_CTContactCache.h"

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

template < typename T >
CTContactCache< T >::CTContactCache( void )
    : m_contacts()
    , m_hashTable()
{
}

/*-------------------------------------------------------------------------*/

template < typename T >
CTContactCache< T >::~CTContactCache()
{
}

/*-------------------------------------------------------------------------*/

template < typename T >
void
CTContactCache< T >::Clear( void )
{
    m_contacts.clear();
    for ( size_t i = 0; i < m_hashTable.size(); ++i )
    {
        m_hashTable[ i ].occupied = false;
        m_hashTable[ i ].denseIndex = InvalidIndex;
        m_hashTable[ i ].key = 0;
    }
}

/*-------------------------------------------------------------------------*/

template < typename T >
void
CTContactCache< T >::Reserve( UInt32 contactCapacity )
{
    if ( 0 == contactCapacity )
        return;
    m_contacts.reserve( contactCapacity );
    EnsureHashCapacity( contactCapacity );
}

/*-------------------------------------------------------------------------*/

template < typename T >
UInt32
CTContactCache< T >::HashKey( UInt64 key )
{
    /* SplitMix64 finalizer folded to 32 bits */
    key = ( key ^ ( key >> 30 ) ) * 0xBF58476D1CE4E5B9ULL;
    key = ( key ^ ( key >> 27 ) ) * 0x94D049BB133111EBULL;
    key = key ^ ( key >> 31 );
    return static_cast< UInt32 >( key );
}

/*-------------------------------------------------------------------------*/

template < typename T >
UInt32
CTContactCache< T >::NextPowerOfTwo( UInt32 value )
{
    UInt32 p = 16U;
    while ( p < value && p < 0x40000000U )
        p <<= 1;
    return p;
}

/*-------------------------------------------------------------------------*/

template < typename T >
void
CTContactCache< T >::EnsureHashCapacity( UInt32 desiredCount )
{
    const UInt32 minBuckets = desiredCount * 2U + 16U;
    if ( static_cast< UInt32 >( m_hashTable.size() ) < minBuckets )
        Rehash( NextPowerOfTwo( minBuckets ) );
}

/*-------------------------------------------------------------------------*/

template < typename T >
void
CTContactCache< T >::Rehash( UInt32 newBucketCount )
{
    m_hashTable.clear();
    m_hashTable.resize( static_cast< size_t >( newBucketCount ) );
    for ( size_t i = 0; i < m_contacts.size(); ++i )
        InsertHashEntry( m_contacts[ i ].pairKey, static_cast< UInt32 >( i ) );
}

/*-------------------------------------------------------------------------*/

template < typename T >
void
CTContactCache< T >::InsertHashEntry( UInt64 key, UInt32 denseIndex )
{
    const UInt32 mask = static_cast< UInt32 >( m_hashTable.size() ) - 1U;
    UInt32 slot = HashKey( key ) & mask;
    while ( m_hashTable[ slot ].occupied )
    {
        if ( m_hashTable[ slot ].key == key )
        {
            m_hashTable[ slot ].denseIndex = denseIndex;
            return;
        }
        slot = ( slot + 1U ) & mask;
    }
    m_hashTable[ slot ].key = key;
    m_hashTable[ slot ].denseIndex = denseIndex;
    m_hashTable[ slot ].occupied = true;
}

/*-------------------------------------------------------------------------*/

template < typename T >
void
CTContactCache< T >::UpdateHashEntry( UInt64 key, UInt32 newDenseIndex )
{
    if ( m_hashTable.empty() )
        return;
    const UInt32 mask = static_cast< UInt32 >( m_hashTable.size() ) - 1U;
    UInt32 slot = HashKey( key ) & mask;
    while ( m_hashTable[ slot ].occupied )
    {
        if ( m_hashTable[ slot ].key == key )
        {
            m_hashTable[ slot ].denseIndex = newDenseIndex;
            return;
        }
        slot = ( slot + 1U ) & mask;
    }
}

/*-------------------------------------------------------------------------*/

template < typename T >
void
CTContactCache< T >::EraseHashEntry( UInt64 key )
{
    if ( m_hashTable.empty() )
        return;

    const UInt32 bucketCount = static_cast< UInt32 >( m_hashTable.size() );
    const UInt32 mask = bucketCount - 1U;
    UInt32 slot = HashKey( key ) & mask;
    while ( m_hashTable[ slot ].occupied && m_hashTable[ slot ].key != key )
        slot = ( slot + 1U ) & mask;

    if ( !m_hashTable[ slot ].occupied )
        return;

    /* Tombstone-free backward-shift deletion to preserve O(1) lookup without growth */
    UInt32 gap = slot;
    UInt32 curr = ( gap + 1U ) & mask;
    while ( m_hashTable[ curr ].occupied )
    {
        const UInt32 home = HashKey( m_hashTable[ curr ].key ) & mask;
        const bool canMove = ( curr >= gap )
            ? ( home <= gap || home > curr )
            : ( home <= gap && home > curr );
        if ( canMove )
        {
            m_hashTable[ gap ] = m_hashTable[ curr ];
            gap = curr;
        }
        curr = ( curr + 1U ) & mask;
    }
    m_hashTable[ gap ].occupied = false;
    m_hashTable[ gap ].denseIndex = InvalidIndex;
    m_hashTable[ gap ].key = 0;
}

/*-------------------------------------------------------------------------*/

template < typename T >
UInt32
CTContactCache< T >::FindContactIndex( UInt64 pairKey ) const
{
    if ( m_hashTable.empty() )
        return InvalidIndex;
    const UInt32 mask = static_cast< UInt32 >( m_hashTable.size() ) - 1U;
    UInt32 slot = HashKey( pairKey ) & mask;
    while ( m_hashTable[ slot ].occupied )
    {
        if ( m_hashTable[ slot ].key == pairKey )
            return m_hashTable[ slot ].denseIndex;
        slot = ( slot + 1U ) & mask;
    }
    return InvalidIndex;
}

/*-------------------------------------------------------------------------*/

template < typename T >
const typename CTContactCache< T >::SContactRecord*
CTContactCache< T >::FindContact( UInt64 pairKey ) const
{
    const UInt32 idx = FindContactIndex( pairKey );
    return ( idx != InvalidIndex && idx < static_cast< UInt32 >( m_contacts.size() ) )
        ? &m_contacts[ idx ]
        : GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

template < typename T >
typename CTContactCache< T >::SContactRecord*
CTContactCache< T >::FindContactMutable( UInt64 pairKey )
{
    const UInt32 idx = FindContactIndex( pairKey );
    return ( idx != InvalidIndex && idx < static_cast< UInt32 >( m_contacts.size() ) )
        ? &m_contacts[ idx ]
        : GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

template < typename T >
UInt32
CTContactCache< T >::AddPair( UInt32 proxyKeyA,
                              UInt32 proxyKeyB,
                              const SPhysicsObjectId& bodyIdA,
                              const SPhysicsObjectId& bodyIdB,
                              const SPhysicsObjectId& colliderIdA,
                              const SPhysicsObjectId& colliderIdB,
                              bool isSensorA,
                              bool isSensorB,
                              bool fixedCapacity,
                              UInt32 maxContacts,
                              bool* outInserted )
{
    if ( GUCEF_NULL != outInserted )
        *outInserted = false;

    const bool swap = ( proxyKeyB < proxyKeyA );
    const UInt32 kA = swap ? proxyKeyB : proxyKeyA;
    const UInt32 kB = swap ? proxyKeyA : proxyKeyB;
    const UInt64 pairKey = MakePairKey( kA, kB );

    const UInt32 existing = FindContactIndex( pairKey );
    if ( existing != InvalidIndex )
        return existing;

    if ( fixedCapacity && static_cast< UInt32 >( m_contacts.size() ) >= maxContacts )
        return InvalidIndex;

    EnsureHashCapacity( static_cast< UInt32 >( m_contacts.size() ) + 1U );

    SContactRecord rec;
    rec.pairKey = pairKey;
    rec.proxyKeyA = kA;
    rec.proxyKeyB = kB;
    rec.bodyIdA = swap ? bodyIdB : bodyIdA;
    rec.bodyIdB = swap ? bodyIdA : bodyIdB;
    rec.colliderIdA = swap ? colliderIdB : colliderIdA;
    rec.colliderIdB = swap ? colliderIdA : colliderIdB;
    rec.isSensorA = swap ? isSensorB : isSensorA;
    rec.isSensorB = swap ? isSensorA : isSensorB;
    rec.isSensorPair = rec.isSensorA || rec.isSensorB;
    rec.activeThisStep = true;

    const UInt32 denseIdx = static_cast< UInt32 >( m_contacts.size() );
    m_contacts.push_back( rec );
    InsertHashEntry( pairKey, denseIdx );

    if ( GUCEF_NULL != outInserted )
        *outInserted = true;
    return denseIdx;
}

/*-------------------------------------------------------------------------*/

template < typename T >
void
CTContactCache< T >::RemoveContactAt( UInt32 denseIndex )
{
    const UInt32 count = static_cast< UInt32 >( m_contacts.size() );
    if ( denseIndex >= count )
        return;

    const UInt64 removedKey = m_contacts[ denseIndex ].pairKey;
    EraseHashEntry( removedKey );

    const UInt32 lastIndex = count - 1U;
    if ( denseIndex < lastIndex )
    {
        m_contacts[ denseIndex ] = m_contacts[ lastIndex ];
        UpdateHashEntry( m_contacts[ denseIndex ].pairKey, denseIndex );
    }
    m_contacts.pop_back();
}

/*-------------------------------------------------------------------------*/

template < typename T >
UInt32
CTContactCache< T >::RemovePairsForProxy( UInt32 proxyKey )
{
    UInt32 removed = 0;
    UInt32 i = 0;
    while ( i < static_cast< UInt32 >( m_contacts.size() ) )
    {
        if ( m_contacts[ i ].proxyKeyA == proxyKey || m_contacts[ i ].proxyKeyB == proxyKey )
        {
            RemoveContactAt( i );
            ++removed;
        }
        else
        {
            ++i;
        }
    }
    return removed;
}

/*-------------------------------------------------------------------------*/

template < typename T >
UInt32
CTContactCache< T >::GetTouchingCount( void ) const
{
    UInt32 count = 0;
    for ( size_t i = 0; i < m_contacts.size(); ++i )
    {
        if ( !m_contacts[ i ].isSensorPair && m_contacts[ i ].isTouching )
            ++count;
    }
    return count;
}

/*-------------------------------------------------------------------------*/

template < typename T >
UInt32
CTContactCache< T >::GetSensorOverlapCount( void ) const
{
    UInt32 count = 0;
    for ( size_t i = 0; i < m_contacts.size(); ++i )
    {
        if ( m_contacts[ i ].isSensorPair && m_contacts[ i ].isTouching )
            ++count;
    }
    return count;
}

/*-------------------------------------------------------------------------*/

template < typename T >
void
CTContactCache< T >::BuildSortedIndices( GUCEF::vector< UInt32 >& outIndices ) const
{
    const size_t n = m_contacts.size();
    outIndices.resize( n );
    for ( size_t i = 0; i < n; ++i )
        outIndices[ i ] = static_cast< UInt32 >( i );

    if ( n < 2U )
        return;

    /* Deterministic iterative heapsort ordered by pairKey */
    for ( size_t start = n / 2U; start > 0; --start )
    {
        size_t root = start - 1U;
        while ( root * 2U + 1U < n )
        {
            size_t child = root * 2U + 1U;
            if ( child + 1U < n && m_contacts[ outIndices[ child ] ].pairKey < m_contacts[ outIndices[ child + 1U ] ].pairKey )
                ++child;
            if ( m_contacts[ outIndices[ root ] ].pairKey < m_contacts[ outIndices[ child ] ].pairKey )
            {
                const UInt32 tmp = outIndices[ root ];
                outIndices[ root ] = outIndices[ child ];
                outIndices[ child ] = tmp;
                root = child;
            }
            else
            {
                break;
            }
        }
    }

    for ( size_t end = n; end > 1U; --end )
    {
        const size_t last = end - 1U;
        const UInt32 tmp = outIndices[ 0 ];
        outIndices[ 0 ] = outIndices[ last ];
        outIndices[ last ] = tmp;

        size_t root = 0;
        while ( root * 2U + 1U < last )
        {
            size_t child = root * 2U + 1U;
            if ( child + 1U < last && m_contacts[ outIndices[ child ] ].pairKey < m_contacts[ outIndices[ child + 1U ] ].pairKey )
                ++child;
            if ( m_contacts[ outIndices[ root ] ].pairKey < m_contacts[ outIndices[ child ] ].pairKey )
            {
                const UInt32 swapTmp = outIndices[ root ];
                outIndices[ root ] = outIndices[ child ];
                outIndices[ child ] = swapTmp;
                root = child;
            }
            else
            {
                break;
            }
        }
    }
}

/*-------------------------------------------------------------------------*/

template < typename T >
void
CTContactCache< T >::HashState( CPhysicsStateHasher& hasher ) const
{
    GUCEF::vector< UInt32 > sorted;
    BuildSortedIndices( sorted );
    hasher.UpdateUInt32( static_cast< UInt32 >( sorted.size() ) );

    for ( size_t i = 0; i < sorted.size(); ++i )
    {
        const SContactRecord& c = m_contacts[ sorted[ i ] ];
        hasher.UpdateUInt64( c.pairKey );
        hasher.UpdateUInt32( c.proxyKeyA );
        hasher.UpdateUInt32( c.proxyKeyB );
        hasher.UpdateUInt32( c.bodyIdA.index );
        hasher.UpdateUInt32( c.bodyIdA.generation );
        hasher.UpdateUInt32( c.bodyIdB.index );
        hasher.UpdateUInt32( c.bodyIdB.generation );
        hasher.UpdateUInt32( c.colliderIdA.index );
        hasher.UpdateUInt32( c.colliderIdA.generation );
        hasher.UpdateUInt32( c.colliderIdB.index );
        hasher.UpdateUInt32( c.colliderIdB.generation );
        hasher.UpdateBool( c.isSensorPair );
        hasher.UpdateBool( c.isSensorA );
        hasher.UpdateBool( c.isSensorB );
        hasher.UpdateBool( c.wasTouching );
        hasher.UpdateBool( c.isTouching );
        hasher.UpdateBool( c.beginTouching );
        hasher.UpdateBool( c.endTouching );
        hasher.UpdateUInt8( c.colorIndex );
        c.manifold.HashState( hasher );
    }
}

/*-------------------------------------------------------------------------*/

template < typename T >
UInt32
CTContactCache< T >::GetSerializedRecordByteSize( void )
{
    return static_cast< UInt32 >( sizeof( UInt64 ) )
         + 10U * static_cast< UInt32 >( sizeof( UInt32 ) )
         + 8U /* flags + colorIndex */
         + TManifold::GetSerializedByteSize();
}

/*-------------------------------------------------------------------------*/

template < typename T >
void
CTContactCache< T >::WriteState( CORE::CDynamicBuffer& out, UInt32& offset ) const
{
    GUCEF::vector< UInt32 > sorted;
    BuildSortedIndices( sorted );

    const UInt32 count = static_cast< UInt32 >( sorted.size() );
    out.CopyFrom( offset, sizeof( UInt32 ), &count ); offset += sizeof( UInt32 );

    for ( size_t i = 0; i < sorted.size(); ++i )
    {
        const SContactRecord& c = m_contacts[ sorted[ i ] ];
        out.CopyFrom( offset, sizeof( UInt64 ), &c.pairKey ); offset += sizeof( UInt64 );
        out.CopyFrom( offset, sizeof( UInt32 ), &c.proxyKeyA ); offset += sizeof( UInt32 );
        out.CopyFrom( offset, sizeof( UInt32 ), &c.proxyKeyB ); offset += sizeof( UInt32 );
        out.CopyFrom( offset, sizeof( UInt32 ), &c.bodyIdA.index ); offset += sizeof( UInt32 );
        out.CopyFrom( offset, sizeof( UInt32 ), &c.bodyIdA.generation ); offset += sizeof( UInt32 );
        out.CopyFrom( offset, sizeof( UInt32 ), &c.bodyIdB.index ); offset += sizeof( UInt32 );
        out.CopyFrom( offset, sizeof( UInt32 ), &c.bodyIdB.generation ); offset += sizeof( UInt32 );
        out.CopyFrom( offset, sizeof( UInt32 ), &c.colliderIdA.index ); offset += sizeof( UInt32 );
        out.CopyFrom( offset, sizeof( UInt32 ), &c.colliderIdA.generation ); offset += sizeof( UInt32 );
        out.CopyFrom( offset, sizeof( UInt32 ), &c.colliderIdB.index ); offset += sizeof( UInt32 );
        out.CopyFrom( offset, sizeof( UInt32 ), &c.colliderIdB.generation ); offset += sizeof( UInt32 );

        const UInt8 flags[ 8 ] = {
            c.isSensorPair ? 1U : 0U,
            c.isSensorA ? 1U : 0U,
            c.isSensorB ? 1U : 0U,
            c.wasTouching ? 1U : 0U,
            c.isTouching ? 1U : 0U,
            c.beginTouching ? 1U : 0U,
            c.endTouching ? 1U : 0U,
            c.colorIndex
        };
        out.CopyFrom( offset, 8U, flags ); offset += 8U;
        c.manifold.WriteState( out, offset );
    }
}

/*-------------------------------------------------------------------------*/

template < typename T >
bool
CTContactCache< T >::ReadState( const CORE::CDynamicBuffer& in, UInt32& offset, UInt32 endOffset )
{
    if ( static_cast< UInt64 >( offset ) + static_cast< UInt64 >( sizeof( UInt32 ) ) > static_cast< UInt64 >( endOffset ) )
        return false;

    UInt32 count = 0;
    in.CopyTo( offset, sizeof( UInt32 ), &count ); offset += sizeof( UInt32 );

    const UInt32 recBytes = GetSerializedRecordByteSize();
    if ( static_cast< UInt64 >( offset ) + static_cast< UInt64 >( count ) * static_cast< UInt64 >( recBytes ) > static_cast< UInt64 >( endOffset ) )
        return false;

    Clear();
    if ( count > 0 )
        Reserve( count );

    for ( UInt32 i = 0; i < count; ++i )
    {
        SContactRecord c;
        in.CopyTo( offset, sizeof( UInt64 ), &c.pairKey ); offset += sizeof( UInt64 );
        in.CopyTo( offset, sizeof( UInt32 ), &c.proxyKeyA ); offset += sizeof( UInt32 );
        in.CopyTo( offset, sizeof( UInt32 ), &c.proxyKeyB ); offset += sizeof( UInt32 );
        in.CopyTo( offset, sizeof( UInt32 ), &c.bodyIdA.index ); offset += sizeof( UInt32 );
        in.CopyTo( offset, sizeof( UInt32 ), &c.bodyIdA.generation ); offset += sizeof( UInt32 );
        in.CopyTo( offset, sizeof( UInt32 ), &c.bodyIdB.index ); offset += sizeof( UInt32 );
        in.CopyTo( offset, sizeof( UInt32 ), &c.bodyIdB.generation ); offset += sizeof( UInt32 );
        in.CopyTo( offset, sizeof( UInt32 ), &c.colliderIdA.index ); offset += sizeof( UInt32 );
        in.CopyTo( offset, sizeof( UInt32 ), &c.colliderIdA.generation ); offset += sizeof( UInt32 );
        in.CopyTo( offset, sizeof( UInt32 ), &c.colliderIdB.index ); offset += sizeof( UInt32 );
        in.CopyTo( offset, sizeof( UInt32 ), &c.colliderIdB.generation ); offset += sizeof( UInt32 );

        UInt8 flags[ 8 ] = { 0 };
        in.CopyTo( offset, 8U, flags ); offset += 8U;
        c.isSensorPair = ( 0 != flags[ 0 ] );
        c.isSensorA = ( 0 != flags[ 1 ] );
        c.isSensorB = ( 0 != flags[ 2 ] );
        c.wasTouching = ( 0 != flags[ 3 ] );
        c.isTouching = ( 0 != flags[ 4 ] );
        c.beginTouching = ( 0 != flags[ 5 ] );
        c.endTouching = ( 0 != flags[ 6 ] );
        c.colorIndex = flags[ 7 ];
        c.activeThisStep = true;

        if ( !c.manifold.ReadState( in, offset, endOffset ) )
            return false;

        const UInt32 denseIdx = static_cast< UInt32 >( m_contacts.size() );
        m_contacts.push_back( c );
        InsertHashEntry( c.pairKey, denseIdx );
    }

    return true;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      EXPLICIT INSTANTIATIONS                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

GUCEF_PHYSICS_INSTANTIATE_TEMPLATE_CLASS( CTContactCache< Float32 > )
GUCEF_PHYSICS_INSTANTIATE_TEMPLATE_CLASS( CTContactCache< Float64 > )
GUCEF_PHYSICS_INSTANTIATE_TEMPLATE_CLASS( CTContactCache< MATH::TFixed32_32 > )

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace PHYSICS */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
