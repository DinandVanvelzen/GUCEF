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

#ifndef GUCEF_PHYSICS_CTCONTACTCACHE_H
#define GUCEF_PHYSICS_CTCONTACTCACHE_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CDYNAMICBUFFER_H
#include "CDynamicBuffer.h"
#define GUCEF_CORE_CDYNAMICBUFFER_H
#endif /* GUCEF_CORE_CDYNAMICBUFFER_H ? */

#ifndef GUCEF_PHYSICS_SPHYSICSOBJECTID_H
#include "gucefPHYSICS_SPhysicsObjectId.h"
#define GUCEF_PHYSICS_SPHYSICSOBJECTID_H
#endif /* GUCEF_PHYSICS_SPHYSICSOBJECTID_H ? */

#ifndef GUCEF_PHYSICS_CTPERSISTENTMANIFOLD_H
#include "gucefPHYSICS_CTPersistentManifold.h"
#define GUCEF_PHYSICS_CTPERSISTENTMANIFOLD_H
#endif /* GUCEF_PHYSICS_CTPERSISTENTMANIFOLD_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace PHYSICS {

/*-------------------------------------------------------------------------//
//                                                                         //
//      TYPES                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

/** Deterministic contact begin/end transition emitted after narrowphase */
// GUCEF_STRUCT_JUSTIFIED: plain transition event record POD
struct SContactTransition
{
    UInt64 pairKey;
    SPhysicsObjectId bodyIdA;
    SPhysicsObjectId bodyIdB;
    SPhysicsObjectId colliderIdA;
    SPhysicsObjectId colliderIdB;
    bool beginTouching;
};

/** Deterministic sensor overlap begin/end transition emitted after narrowphase */
// GUCEF_STRUCT_JUSTIFIED: plain sensor overlap event record POD
struct SSensorOverlapTransition
{
    UInt64 pairKey;
    SPhysicsObjectId sensorBodyId;
    SPhysicsObjectId sensorColliderId;
    SPhysicsObjectId otherBodyId;
    SPhysicsObjectId otherColliderId;
    bool beginOverlap;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  Dense contact array with an open-addressing pairKey -> denseIndex lookup table
 *  (design §4.3, §6.6, §14.2). Supports O(1) lookup, swap-remove, canonical hashing,
 *  and exact binary state serialization.
 */
template < typename T >
class GUCEF_PHYSICS_TEMPLATE_PUBLIC CTContactCache
{
    public:

    typedef T TValue;
    typedef CTPersistentManifold< T > TManifold;

    enum { InvalidIndex = 0xFFFFFFFFU };

    // GUCEF_STRUCT_JUSTIFIED: dense contact record aggregate stored contiguously in cache array
    struct SContactRecord
    {
        UInt64 pairKey;
        UInt32 proxyKeyA;
        UInt32 proxyKeyB;
        SPhysicsObjectId bodyIdA;
        SPhysicsObjectId bodyIdB;
        SPhysicsObjectId colliderIdA;
        SPhysicsObjectId colliderIdB;
        bool isSensorPair;
        bool isSensorA;
        bool isSensorB;
        bool wasTouching;
        bool isTouching;
        bool beginTouching;
        bool endTouching;
        bool activeThisStep;
        UInt8 colorIndex;
        TManifold manifold;

        SContactRecord( void )
            : pairKey( 0 )
            , proxyKeyA( 0xFFFFFFFFU )
            , proxyKeyB( 0xFFFFFFFFU )
            , bodyIdA( SPhysicsObjectId::Invalid() )
            , bodyIdB( SPhysicsObjectId::Invalid() )
            , colliderIdA( SPhysicsObjectId::Invalid() )
            , colliderIdB( SPhysicsObjectId::Invalid() )
            , isSensorPair( false )
            , isSensorA( false )
            , isSensorB( false )
            , wasTouching( false )
            , isTouching( false )
            , beginTouching( false )
            , endTouching( false )
            , activeThisStep( false )
            , colorIndex( 0xFFU )
            , manifold()
        {
        }
    };

    static GUCEF_PHYSICS_FORCE_INLINE UInt64 MakePairKey( UInt32 proxyKeyA, UInt32 proxyKeyB )
    {
        const UInt32 lo = ( proxyKeyA < proxyKeyB ) ? proxyKeyA : proxyKeyB;
        const UInt32 hi = ( proxyKeyA < proxyKeyB ) ? proxyKeyB : proxyKeyA;
        return ( static_cast< UInt64 >( lo ) << 32 ) | static_cast< UInt64 >( hi );
    }

    CTContactCache( void );
    ~CTContactCache();

    void Clear( void );
    void Reserve( UInt32 contactCapacity );

    UInt32 FindContactIndex( UInt64 pairKey ) const;
    const SContactRecord* FindContact( UInt64 pairKey ) const;
    SContactRecord* FindContactMutable( UInt64 pairKey );

    /**
     *  Inserts a new contact pair if not already present. Returns the dense index,
     *  or InvalidIndex if fixedCapacity would be exceeded. Sets outInserted if provided.
     */
    UInt32 AddPair( UInt32 proxyKeyA,
                    UInt32 proxyKeyB,
                    const SPhysicsObjectId& bodyIdA,
                    const SPhysicsObjectId& bodyIdB,
                    const SPhysicsObjectId& colliderIdA,
                    const SPhysicsObjectId& colliderIdB,
                    bool isSensorA,
                    bool isSensorB,
                    bool fixedCapacity,
                    UInt32 maxContacts,
                    bool* outInserted = GUCEF_NULL );

    void RemoveContactAt( UInt32 denseIndex );
    UInt32 RemovePairsForProxy( UInt32 proxyKey );

    UInt32 GetContactCount( void ) const { return static_cast< UInt32 >( m_contacts.size() ); }
    UInt32 GetTouchingCount( void ) const;
    UInt32 GetSensorOverlapCount( void ) const;

    GUCEF::vector< SContactRecord >& GetContacts( void ) { return m_contacts; }
    const GUCEF::vector< SContactRecord >& GetContacts( void ) const { return m_contacts; }

    /** Collects canonical pairKey-sorted indices for deterministic hashing and serialization */
    void BuildSortedIndices( GUCEF::vector< UInt32 >& outIndices ) const;

    void HashState( CPhysicsStateHasher& hasher ) const;
    void WriteState( CORE::CDynamicBuffer& out, UInt32& offset ) const;
    bool ReadState( const CORE::CDynamicBuffer& in, UInt32& offset, UInt32 endOffset );
    static UInt32 GetSerializedRecordByteSize( void );

    private:

    // GUCEF_STRUCT_JUSTIFIED: open-addressing hash slot POD
    struct SHashSlot
    {
        UInt64 key;
        UInt32 denseIndex;
        bool occupied;

        SHashSlot( void ) : key( 0 ), denseIndex( InvalidIndex ), occupied( false ) {}
    };

    static UInt32 HashKey( UInt64 key );
    static UInt32 NextPowerOfTwo( UInt32 value );

    void EnsureHashCapacity( UInt32 desiredCount );
    void Rehash( UInt32 newBucketCount );
    void InsertHashEntry( UInt64 key, UInt32 denseIndex );
    void EraseHashEntry( UInt64 key );
    void UpdateHashEntry( UInt64 key, UInt32 newDenseIndex );

    CTContactCache( const CTContactCache& src );
    CTContactCache& operator=( const CTContactCache& src );

    GUCEF::vector< SContactRecord > m_contacts;
    GUCEF::vector< SHashSlot > m_hashTable;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      EXPORTED INSTANTIATIONS                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

GUCEF_PHYSICS_EXTERN_TEMPLATE_CLASS( CTContactCache< Float32 > )
GUCEF_PHYSICS_EXTERN_TEMPLATE_CLASS( CTContactCache< Float64 > )
GUCEF_PHYSICS_EXTERN_TEMPLATE_CLASS( CTContactCache< MATH::TFixed32_32 > )

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace PHYSICS */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_PHYSICS_CTCONTACTCACHE_H ? */
