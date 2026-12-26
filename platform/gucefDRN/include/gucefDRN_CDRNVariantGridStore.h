/*
 *  gucefDRN: GUCEF module providing RAD networking trough data replication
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

#ifndef GUCEF_DRN_CDRNVARIANTGRIDSTORE_H
#define GUCEF_DRN_CDRNVARIANTGRIDSTORE_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_DRN_MACROS_H
#include "gucefDRN_macros.h"
#define GUCEF_DRN_MACROS_H
#endif /* GUCEF_DRN_MACROS_H ? */

#ifndef GUCEF_DRN_CIDRNGRIDSTORE_H
#include "gucefDRN_CIDRNGridStore.h"
#define GUCEF_DRN_CIDRNGRIDSTORE_H
#endif /* GUCEF_DRN_CIDRNGRIDSTORE_H ? */

#ifndef GUCEF_DRN_CDRNGRIDCHANGELIST_H
#include "gucefDRN_CDRNGridChangeList.h"
#define GUCEF_DRN_CDRNGRIDCHANGELIST_H
#endif /* GUCEF_DRN_CDRNGRIDCHANGELIST_H ? */

#ifndef GUCEF_DRN_CDRNGRIDRUNCODEC_H
#include "gucefDRN_CDRNGridRunCodec.h"
#define GUCEF_DRN_CDRNGRIDRUNCODEC_H
#endif /* GUCEF_DRN_CDRNGRIDRUNCODEC_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace DRN {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  The grid store for values of any type: a CVariant per key. It is the general case, and holds what does not depend on
 *  how the values are kept: what each subscriber has, which key goes first and how a delta is written and read.
 *  CTDRNTypedGridStore keeps the values in another way.
 *
 *  A change goes into one list for all subscribers. The list of a subscriber takes it over, 64 keys at a time, when a
 *  delta is written. A delta visits the keys that changed, and the keys of a delta are looked at again when it was lost
 *  only. A value is encoded once per change, when the first delta with it is written, and copied for every subscriber
 *  from then on: that is as new as encoding it for each one.
 *
 *  When not everything fits, the keys go in the order of weight x relevance x time since they were sent to the subscriber,
 *  in buckets of which four double the rank. The rank grows as long as a key waits, so that every key gets its turn.
 */
class GUCEF_DRN_EXPORT_CPP CDRNVariantGridStore : public CIDRNGridStore
{
    public:

    explicit CDRNVariantGridStore( const CDRNGridPlan& plan );

    virtual ~CDRNVariantGridStore();

    virtual const CDRNGridPlan& GetPlan( void ) const GUCEF_VIRTUAL_OVERRIDE;
    virtual void SetKeyCount( UInt32 count ) GUCEF_VIRTUAL_OVERRIDE;
    virtual UInt32 GetKeyCount( void ) const GUCEF_VIRTUAL_OVERRIDE;
    virtual void SetKeySettings( UInt32 index, const CDRNGridKeySettings& settings ) GUCEF_VIRTUAL_OVERRIDE;
    virtual bool SetValue( UInt32 index, const CORE::CVariant& value, UInt32 writer ) GUCEF_VIRTUAL_OVERRIDE;
    virtual bool RemoveValue( UInt32 index, UInt32 writer ) GUCEF_VIRTUAL_OVERRIDE;
    virtual bool GetValue( UInt32 index, CORE::CVariant& value ) const GUCEF_VIRTUAL_OVERRIDE;
    virtual bool HasValue( UInt32 index ) const GUCEF_VIRTUAL_OVERRIDE;
    virtual bool IsRemoved( UInt32 index ) const GUCEF_VIRTUAL_OVERRIDE;
    virtual bool IsNotVisible( UInt32 index ) const GUCEF_VIRTUAL_OVERRIDE;
    virtual UInt32 GetRevision( UInt32 index ) const GUCEF_VIRTUAL_OVERRIDE;
    virtual UInt32 GetLastWriter( UInt32 index ) const GUCEF_VIRTUAL_OVERRIDE;
    virtual UInt32 AddSubscriber( TDRNGridFormat format ) GUCEF_VIRTUAL_OVERRIDE;
    virtual void RemoveSubscriber( UInt32 subscriber ) GUCEF_VIRTUAL_OVERRIDE;
    virtual void MarkAllChanged( UInt32 subscriber ) GUCEF_VIRTUAL_OVERRIDE;
    virtual bool HasChanges( UInt32 subscriber, bool reliable ) const GUCEF_VIRTUAL_OVERRIDE;
    virtual UInt32 WriteChanges( UInt32 subscriber, UInt64 now, UInt32 deltaSequence, bool reliable, UInt32 maxBytes, CDRNWireWriter& writer ) GUCEF_VIRTUAL_OVERRIDE;
    virtual void OnDelta( UInt32 subscriber, UInt32 deltaSequence, bool arrived ) GUCEF_VIRTUAL_OVERRIDE;
    virtual void SetRelevance( UInt32 subscriber, const GUCEF::vector< UInt32 >& keys, const TDRNRelevanceVector& relevance ) GUCEF_VIRTUAL_OVERRIDE;
    virtual bool ReadChanges( CDRNWireReader& reader                ,
                              TDRNGridFormat format                 ,
                              UInt32 deltaSequence                  ,
                              bool reliable                         ,
                              bool snapshot                         ,
                              UInt32 ownerPeerId                    ,
                              GUCEF::vector< UInt32 >& changed      ) GUCEF_VIRTUAL_OVERRIDE;

    protected:

    // how the values are kept

    /** Makes room for the values of that many keys */
    virtual void ResizeValues( UInt32 count );

    /**
     *  All values one after the other as the format DRN_GRIDFORMAT_RUNS has them, for a store that keeps them so. Asked
     *  once per delta.
     *
     *  @param valueSize bytes per value
     *  @return GUCEF_NULL when the values do not have the same size: they are encoded with EncodeValue()
     */
    virtual UInt8* GetPackedValues( UInt32& valueSize );

    /** The value as the format has it. Called once per change of the key */
    virtual void EncodeValue( UInt32 index, TDRNGridFormat format, CDRNWireWriter& writer );

    /**
     *  @param keep whether the value becomes that of the key; else it is read and left
     *  @param removed set when the key was removed instead, which only the format DRN_GRIDFORMAT_VALUES says here
     *  @return false when there is no value that fits the type of the plan
     */
    virtual bool DecodeValue( CDRNWireReader& reader, TDRNGridFormat format, UInt32 index, bool keep, bool& removed );

    /** The quantisation of a key was set; it had the one of the plan before */
    virtual void OnQuantisationSet( UInt32 index, const CDRNQuantisation& before );

    /** Of a key */
    const CDRNQuantisation& GetQuantisation( UInt32 index ) const { return m_quantisations[ index ]; }

    /** The value of the key is another one, for every subscriber */
    void OnValueSet( UInt32 index, UInt32 writer )
    {
        ++m_revisions[ index ];
        m_writers[ index ] = writer;
        m_present.Add( index );
        m_written.Add( index );
        if ( 0 != m_notVisible.GetCount() )
            m_notVisible.Remove( index );
        ForgetEncoded( index );
        m_pending[ m_reliable.Contains( index ) ? 1 : 0 ].Add( index );
    }

    CDRNGridPlan m_plan;
    CORE::CVariant m_scratch;

    private:

    /** An encoded value, in place when it is small: every number is */
    class CEncoded
    {
        public:

        enum TState
        {
            STATE_NONE          = 0,        /**< not encoded since the last change; 1 to MaxSize: bytes in place */
            STATE_LARGE_OLD     = 254,      /**< not encoded since the last change, has a buffer */
            STATE_LARGE         = 255       /**< in a buffer, whose index is in bytes */
        };
        enum { MaxSize = 15 };

        UInt8 size;
        UInt8 bytes[ MaxSize ];

        CEncoded( void );
    };

    /** Neighbouring keys of a delta that are written in one go */
    class CRun
    {
        public:
        UInt32 first;
        UInt32 length;
        TDRNGridRunKind kind;

        CRun( UInt32 firstIndex = 0, UInt32 runLength = 0, TDRNGridRunKind runKind = DRN_GRIDRUN_VALUES );
    };

    /** Neighbouring keys of the same rank that wait for their turn */
    class CRankedKeys
    {
        public:
        UInt32 first;
        UInt32 length;
        UInt32 bucket;
        bool isGroup;           /**< goes at once or not at all; some of its keys may have no change */

        CRankedKeys( UInt32 firstIndex = 0, UInt32 keyCount = 0, UInt32 rankBucket = 0, bool group = false );
    };

    /** A delta whose fate is not known yet */
    class CDeltaOnItsWay
    {
        public:
        UInt32 sequence;
        UInt32 ticket;
        UInt32 runCount;
        bool isSettled;

        CDeltaOnItsWay( void );
    };

    typedef GUCEF::vector< CRun > TRunVector;
    typedef GUCEF::vector< CRankedKeys > TRankedKeysVector;

    class CSubscriber
    {
        public:

        enum { TimeCount = 256 };

        bool used;
        bool started;                               /**< a delta was written since it was added */
        TDRNGridFormat format;
        CDRNGridChangeList changes[ 2 ];            /**< by whether the key is reliable: what has to be sent */
        CDRNGridChangeList hidden;                  /**< relevance 0; empty when the plan has no relevance */
        TDRNRelevanceVector relevance;              /**< same */
        GUCEF::vector< UInt32 > tickets;            /**< per key the number of the last delta with it, 0 = none */
        UInt32 ticket;                              /**< number of the last delta */
        GUCEF::vector< UInt64 > times;              /**< of the last TimeCount deltas, a ring */
        GUCEF::vector< CDeltaOnItsWay > deltas;     /**< a ring, the oldest first */
        UInt32 firstDelta;
        UInt32 deltaCount;
        TRunVector runs;                            /**< a ring, those of the deltas in the same order */
        UInt32 firstRun;
        UInt32 runCount;

        CSubscriber( void );

        /** As new, with the memory it has */
        void Reset( TDRNGridFormat subscriberFormat );

        void Resize( UInt32 keyCount, UInt32 capacity, bool withRelevance );

        /** Microseconds since a delta was sent, estimated for one that is older than those whose time is known */
        Float32 GetAge( UInt64 now, UInt32 sentTicket ) const;

        void AddDelta( UInt32 sequence, const TRunVector& sentRuns );
    };

    typedef GUCEF::vector< CSubscriber > TSubscriberVector;
    typedef GUCEF::vector< CEncoded > TEncodedVector;

    void ForgetEncoded( UInt32 index )
    {
        for ( UInt32 i=0; i<2; ++i )
        {
            if ( index < m_encoded[ i ].size() )
            {
                UInt8& size = m_encoded[ i ][ index ].size;
                size = (UInt8) ( size < CEncoded::STATE_LARGE_OLD ? CEncoded::STATE_NONE : CEncoded::STATE_LARGE_OLD );
            }
        }
    }

    bool IsSubscriber( UInt32 subscriber ) const { return subscriber < m_subscribers.size() && m_subscribers[ subscriber ].used; }

    TDRNGridRunKind GetKind( const CSubscriber& subscriber, UInt32 index ) const;
    const UInt8* GetEncoded( TDRNGridFormat format, UInt32 index, UInt32& size );
    UInt32 GetKeySize( TDRNGridFormat format, UInt32 index, TDRNGridRunKind kind, bool reliable );
    void TakePendingChanges( void );
    UInt32 GetBucket( const CSubscriber& subscriber, UInt32 index, Float32 age ) const;
    bool IsRankEqual( const CSubscriber& subscriber, const CDRNGridChangeList& changes, UInt64 now ) const;
    void Rank( const CSubscriber& subscriber, const CDRNGridChangeList& changes, UInt64 now );
    void SelectKeys( const CSubscriber& subscriber, const CDRNGridChangeList& changes, bool reliable, UInt32 maxBytes );
    UInt32 GetHeaderCost( UInt32 firstIndex, UInt32 length ) const;
    bool CollectRuns( const CSubscriber& subscriber, const CDRNGridChangeList& keys, bool reliable, UInt64 maxBytes, UInt64& bytes, UInt32& count );
    void WriteRuns( const CSubscriber& subscriber, bool reliable, UInt32 bytes, UInt32 count, CDRNWireWriter& writer );
    void TakeKey( UInt32 index, TDRNGridRunKind kind, UInt32 deltaSequence, bool named, UInt32 revision, UInt32 writer, GUCEF::vector< UInt32 >& changed );
    bool IsFresh( UInt32 index, UInt32 deltaSequence, bool reliable, bool snapshot ) const;
    bool ReadRunValues( CDRNWireReader& reader, UInt32 firstIndex, UInt32 length, UInt32 deltaSequence, bool reliable, bool snapshot, UInt32 ownerPeerId, GUCEF::vector< UInt32 >& changed );

    GUCEF::vector< CORE::CVariant > m_values;       /**< empty in a store that keeps the values in another way */

    // per key
    GUCEF::vector< UInt32 > m_revisions;
    GUCEF::vector< UInt32 > m_writers;
    GUCEF::vector< UInt32 > m_rxSequences;          /**< replica: the delta that brought the value */
    CDRNGridChangeList m_rxSequenceValid;
    CDRNGridChangeList m_written;                   /**< the key exists: it has or had a value */
    CDRNGridChangeList m_present;                   /**< it has a value */
    CDRNGridChangeList m_notVisible;                /**< replica: its value is not shown to this member */
    CDRNGridChangeList m_reliable;
    GUCEF::vector< CDRNQuantisation > m_quantisations;
    GUCEF::vector< Float32 > m_weights;             /**< empty as long as every weight is 1 */
    GUCEF::vector< UInt32 > m_groups;               /**< empty as long as there is no group */

    CDRNGridChangeList m_pending[ 2 ];              /**< by whether the key is reliable: changes the subscribers did not take over yet */
    TSubscriberVector m_subscribers;

    TEncodedVector m_encoded[ 2 ];                  /**< by format, empty when no subscriber needs it */
    bool m_isTyped;                                 /**< the formats write a value differently */
    GUCEF::vector< CORE::CDynamicBuffer > m_largeValues;
    GUCEF::vector< UInt32 > m_freeLargeValues;
    CORE::CDynamicBuffer m_encodeBuffer;

    // the delta being written
    const UInt8* m_packed;                          /**< GUCEF_NULL = the values of this delta do not have the same size */
    UInt32 m_packedSize;
    CDRNGridChangeList m_selected;
    UInt32 m_selectedEnd;                           /**< behind the last key of m_selected */
    TRunVector m_runs;

    // the order of the keys that wait, kept for the next delta to the same subscriber at the same time
    TRankedKeysVector m_ranked;
    TRankedKeysVector m_order;
    UInt32 m_orderPosition;
    bool m_orderIsByIndex;                          /**< all keys have the same rank, m_order is not used */
    UInt32 m_orderSubscriber;                       /**< DRN_INVALID_INDEX = there is none */
    bool m_orderReliable;
    UInt64 m_orderTime;
    GUCEF::vector< UInt32 > m_bucketStarts;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace DRN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_DRN_CDRNVARIANTGRIDSTORE_H ? */
