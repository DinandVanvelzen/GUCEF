/*
 *  gucefDRN_TestApp: GUCEF test application for the DRN module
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

#include <algorithm>
#include <exception>

#ifndef GUCEF_DRN_H
#include "gucefDRN.h"
#define GUCEF_DRN_H
#endif /* GUCEF_DRN_H ? */

#ifndef GUCEF_TEST_FRAMEWORK_H
#include "gucef_test_framework.h"
#define GUCEF_TEST_FRAMEWORK_H
#endif /* GUCEF_TEST_FRAMEWORK_H ? */

#ifndef GUCEF_DRN_TESTAPP_TESTDRNALLOCATIONCOUNTER_H
#include "TestDRNAllocationCounter.h"
#define GUCEF_DRN_TESTAPP_TESTDRNALLOCATIONCOUNTER_H
#endif /* GUCEF_DRN_TESTAPP_TESTDRNALLOCATIONCOUNTER_H ? */

#ifndef GUCEF_DRN_TESTAPP_TESTDRNSIMULATEDRANDOM_H
#include "TestDRNSimulatedRandom.h"
#define GUCEF_DRN_TESTAPP_TESTDRNSIMULATEDRANDOM_H
#endif /* GUCEF_DRN_TESTAPP_TESTDRNSIMULATEDRANDOM_H ? */

#include "TestDRNGridStore.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

using namespace GUCEF;
using namespace DRNTEST;

#define ERRORHERE       GUCEF_TESTFW_ERRORHERE
#define ASSERT_TRUE(t)  GUCEF_TESTFW_ASSERT_TRUE(t)
#define REQUIRE_TRUE(t)  do { if ( !(t) ) { ::GUCEF::TESTFW::CTestContext::Instance().RecordFailure( #t, __FILE__, __LINE__ ); throw std::exception(); } } while ( 0 )

namespace {

typedef GUCEF::vector< UInt32 > TKeyVector;

static const UInt64 TickUs = 16000;

static const CORE::TDataTableLogicalType AllTypes[] =
{
    CORE::DATATABLE_TYPE_UNSUPPORTED, CORE::DATATABLE_TYPE_BOOL, CORE::DATATABLE_TYPE_INT8, CORE::DATATABLE_TYPE_UINT8, CORE::DATATABLE_TYPE_INT16,
    CORE::DATATABLE_TYPE_UINT16, CORE::DATATABLE_TYPE_INT32, CORE::DATATABLE_TYPE_UINT32, CORE::DATATABLE_TYPE_INT64, CORE::DATATABLE_TYPE_UINT64,
    CORE::DATATABLE_TYPE_FLOAT32, CORE::DATATABLE_TYPE_FLOAT64, CORE::DATATABLE_TYPE_DATE, CORE::DATATABLE_TYPE_TIMESTAMP, CORE::DATATABLE_TYPE_UTF8
};
static const UInt32 AllTypesCount = sizeof( AllTypes ) / sizeof( AllTypes[ 0 ] );

/*-------------------------------------------------------------------------*/

static DRN::CDRNGridPlan
MakePlan( CORE::TDataTableLogicalType type, UInt32 capacity, UInt32 subscribers )
{GUCEF_TRACE;

    DRN::CDRNGridPlan plan;
    plan.m_name = "values";
    plan.m_capacity = capacity;
    plan.m_maxSubscribers = subscribers;
    plan.m_valueType = type;
    return plan;
}

/*-------------------------------------------------------------------------*/

static DRN::CIDRNGridStorePtr
MakeStore( const DRN::CDRNGridPlan& plan, UInt32 keyCount )
{GUCEF_TRACE;

    DRN::CIDRNGridStorePtr store = DRN::CDRNGridStoreSelector::Create( plan, true );
    store->SetKeyCount( keyCount );
    return store;
}

/*-------------------------------------------------------------------------*/

static CORE::CString
MakeText( char letter, UInt32 length )
{GUCEF_TRACE;

    GUCEF::vector< char > letters( length + 1, letter );
    return CORE::CString( &letters[ 0 ], length );
}

/*-------------------------------------------------------------------------*/

/** A value of the type as a store of it returns it */
static CORE::CVariant
MakeValue( CORE::TDataTableLogicalType type, CSimulatedRandom& random )
{GUCEF_TRACE;

    UInt64 bits = ( (UInt64) random.GetNext() << 32 ) | random.GetNext();
    bits >>= random.GetNext() % 64;
    switch ( type )
    {
        case CORE::DATATABLE_TYPE_BOOL: return CORE::CVariant( 0 != ( bits & 1 ) );
        case CORE::DATATABLE_TYPE_INT8: return CORE::CVariant( (Int8) bits );
        case CORE::DATATABLE_TYPE_UINT8: return CORE::CVariant( (UInt8) bits );
        case CORE::DATATABLE_TYPE_INT16: return CORE::CVariant( (Int16) bits );
        case CORE::DATATABLE_TYPE_UINT16: return CORE::CVariant( (UInt16) bits );
        case CORE::DATATABLE_TYPE_DATE:
        case CORE::DATATABLE_TYPE_INT32: return CORE::CVariant( (Int32) bits );
        case CORE::DATATABLE_TYPE_UINT32: return CORE::CVariant( (UInt32) bits );
        case CORE::DATATABLE_TYPE_TIMESTAMP:
        case CORE::DATATABLE_TYPE_INT64: return CORE::CVariant( (Int64) bits );
        case CORE::DATATABLE_TYPE_UINT64: return CORE::CVariant( bits );
        // multiples of a quarter: two digits hold them exactly
        case CORE::DATATABLE_TYPE_FLOAT32: return CORE::CVariant( (Float32) (Int32) ( bits & 0xFFFFF ) * 0.25f - 1000.0f );
        case CORE::DATATABLE_TYPE_FLOAT64: return CORE::CVariant( (Float64) (Int32) ( bits & 0xFFFFFFF ) * 0.25 - 1000.0 );
        case CORE::DATATABLE_TYPE_UTF8: return CORE::CVariant( CORE::ToString( bits ) + MakeText( 'x', random.GetNext() % 40 ) );
        default: return MakeValue( AllTypes[ 1 + random.GetNext() % ( AllTypesCount - 1 ) ], random );
    }
}

/*-------------------------------------------------------------------------*/

/** The same type and the same bits */
static bool
IsSame( const CORE::CVariant& a, const CORE::CVariant& b )
{GUCEF_TRACE;

    if ( a.GetTypeId() != b.GetTypeId() )
        return false;
    if ( a.IsString() )
        return a.AsString() == b.AsString();
    if ( GUCEF_DATATYPE_FLOAT32 == a.GetTypeId() )
    {
        Float32 values[ 2 ] = { a.AsFloat32(), b.AsFloat32() };
        return 0 == memcmp( &values[ 0 ], &values[ 1 ], sizeof( Float32 ) );
    }
    if ( GUCEF_DATATYPE_FLOAT64 == a.GetTypeId() )
    {
        Float64 values[ 2 ] = { a.AsFloat64(), b.AsFloat64() };
        return 0 == memcmp( &values[ 0 ], &values[ 1 ], sizeof( Float64 ) );
    }
    return a.AsUInt64() == b.AsUInt64();
}

/*-------------------------------------------------------------------------*/

static bool
Read( DRN::CIDRNGridStorePtr replica, const CORE::CDynamicBuffer& body, UInt32 size, DRN::TDRNGridFormat format, UInt32 sequence, bool reliable, TKeyVector& changed )
{GUCEF_TRACE;

    DRN::CDRNWireReader reader( body.GetConstBufferPtr(), size );
    changed.clear();
    return replica->ReadChanges( reader, format, sequence, reliable, reliable ? DRN::DRN_GRIDREVISIONS_NAMED : DRN::DRN_GRIDREVISIONS_NONE, 9, changed ) && 0 == reader.GetRemaining();
}

/*-------------------------------------------------------------------------*/

static bool
ReadBytes( DRN::CIDRNGridStorePtr replica, const UInt8* bytes, UInt32 size, DRN::TDRNGridFormat format, UInt32 sequence, bool reliable, TKeyVector& changed )
{GUCEF_TRACE;

    DRN::CDRNWireReader reader( bytes, size );
    changed.clear();
    return replica->ReadChanges( reader, format, sequence, reliable, reliable ? DRN::DRN_GRIDREVISIONS_NAMED : DRN::DRN_GRIDREVISIONS_NONE, 9, changed );
}

/*-------------------------------------------------------------------------*/

/** Counts how often a value is encoded */
class CCountingGridStore : public DRN::CDRNVariantGridStore
{
    public:

    UInt32 encodedCount;

    explicit CCountingGridStore( const DRN::CDRNGridPlan& plan )
        : DRN::CDRNVariantGridStore( plan )
        , encodedCount( 0 )
    {GUCEF_TRACE;

    }

    protected:

    virtual void EncodeValue( UInt32 index, DRN::TDRNGridFormat format, DRN::CDRNWireWriter& writer ) GUCEF_VIRTUAL_OVERRIDE
    {GUCEF_TRACE;

        ++encodedCount;
        DRN::CDRNVariantGridStore::EncodeValue( index, format, writer );
    }
};

/*-------------------------------------------------------------------------*/

/**
 *  A publisher with several subscribers over a line that loses and reorders, next to a model that looks at every key every
 *  time: what each subscriber still needs, and what a delta may and has to carry
 */
class CGridModel
{
    public:

    enum TState { NEVER_WRITTEN, VALUE, REMOVED };

    class CKey
    {
        public:
        CORE::CVariant value;
        TState state;
        UInt32 version;             /**< of the content; changes with every write */
        UInt32 writer;
        DRN::CDRNGridKeySettings settings;

        CKey( void ) : value(), state( NEVER_WRITTEN ), version( 0 ), writer( 0 ), settings() {GUCEF_TRACE; }
    };

    /** What a subscriber was sent of a key */
    class CSent
    {
        public:
        bool needed;
        bool hidden;
        bool isSent;
        UInt32 sequence;            /**< the last delta with it */

        CSent( void ) : needed( false ), hidden( false ), isSent( false ), sequence( 0 ) {GUCEF_TRACE; }
    };

    class CDelta
    {
        public:
        UInt32 sequence;
        UInt32 size;
        CORE::CDynamicBuffer body;
        UInt32 arrivalTick;
        UInt32 settleTick;
        bool isLost;
        bool isAcknowledged;
        bool isDelivered;

        CDelta( void ) : sequence( 0 ), size( 0 ), body(), arrivalTick( 0 ), settleTick( 0 ), isLost( false ), isAcknowledged( false ), isDelivered( false ) {GUCEF_TRACE; }
    };

    class CMember
    {
        public:
        bool active;
        UInt32 subscriber;
        DRN::TDRNGridFormat format;
        DRN::CIDRNGridStorePtr replica;
        GUCEF::vector< CSent > sent;
        GUCEF::vector< CDelta > deltas;
        UInt32 sequence;

        CMember( void ) : active( false ), subscriber( 0 ), format( DRN::DRN_GRIDFORMAT_VALUES ), replica(), sent(), deltas(), sequence( 0xFFFFFFC0 ) {GUCEF_TRACE; }
    };

    DRN::CDRNGridPlan plan;
    DRN::CIDRNGridStorePtr store;
    GUCEF::vector< CKey > keys;
    GUCEF::vector< CMember > members;
    CSimulatedRandom random;
    UInt32 tick;
    UInt32 deltasLost;
    UInt32 deltasLate;
    CORE::CString error;

    CGridModel( const DRN::CDRNGridPlan& gridPlan, UInt32 keyCount, UInt32 seed )
        : plan( gridPlan )
        , store( MakeStore( gridPlan, keyCount ) )
        , keys( keyCount )
        , members( 4 )
        , random()
        , tick( 0 )
        , deltasLost( 0 )
        , deltasLate( 0 )
        , error()
    {GUCEF_TRACE;

        random.Seed( seed );
        for ( UInt32 i=0; i<keyCount; ++i )
        {
            DRN::CDRNGridKeySettings& settings = keys[ i ].settings;
            settings.m_quantisation = plan.m_quantisation;
            settings.m_reliable = 0 == i % 7;
            settings.m_group = i >= 20 && i < 50 ? 1 + i / 3 : 0;
            settings.m_weight = 0 == i % 5 ? 0.1f : 1.0f;
            if ( 0 != settings.m_group )
                settings.m_reliable = false;
            store->SetKeySettings( i, settings );
        }
    }

    void Fail( const CORE::CString& text )
    {GUCEF_TRACE;

        if ( error.IsNULLOrEmpty() )
            error = text + " in tick " + CORE::ToString( tick );
    }

    void Need( UInt32 key )
    {GUCEF_TRACE;

        for ( size_t m=0; m<members.size(); ++m )
            if ( members[ m ].active && !members[ m ].sent[ key ].hidden )
                members[ m ].sent[ key ].needed = true;
    }

    void Join( CMember& member )
    {GUCEF_TRACE;

        member.format = 0 == random.GetNext() % 3 ? DRN::DRN_GRIDFORMAT_VALUES : DRN::DRN_GRIDFORMAT_RUNS;
        member.subscriber = store->AddSubscriber( member.format );
        member.active = true;
        member.deltas.clear();
        member.sent.clear();
        member.sent.resize( keys.size() );
        member.replica = MakeStore( plan, (UInt32) keys.size() );
        for ( UInt32 i=0; i<keys.size(); ++i )
        {
            member.replica->SetKeySettings( i, keys[ i ].settings );
            member.sent[ i ].needed = NEVER_WRITTEN != keys[ i ].state;
        }
    }

    void Change( UInt32 count )
    {GUCEF_TRACE;

        for ( UInt32 n=0; n<count; ++n )
        {
            UInt32 key = random.GetNext() % (UInt32) keys.size();
            UInt32 length = 0 == random.GetNext() % 4 ? 1 + random.GetNext() % 20 : 1;
            bool remove = 0 == random.GetNext() % 10;
            for ( ; length>0 && key<keys.size(); ++key, --length )
            {
                CKey& entry = keys[ key ];
                entry.writer = 1 + random.GetNext() % 300;
                ++entry.version;
                if ( remove )
                {
                    entry.state = REMOVED;
                    if ( !store->RemoveValue( key, entry.writer ) )
                        Fail( "a value was not removed" );
                }
                else
                {
                    entry.state = VALUE;
                    entry.value = MakeValue( plan.m_valueType, random );
                    if ( !store->SetValue( key, entry.value, entry.writer ) )
                        Fail( "a value was not taken" );
                }
                Need( key );
            }
        }
    }

    void ChangeRelevance( CMember& member )
    {GUCEF_TRACE;

        TKeyVector asked;
        DRN::TDRNRelevanceVector relevance;
        for ( UInt32 n=0; n<10; ++n )
        {
            static const Float32 values[] = { 0.0f, 1.0f, 8.0f, -1.0f };
            asked.push_back( random.GetNext() % (UInt32) keys.size() );
            relevance.push_back( values[ random.GetNext() % 4 ] );
            CSent& sent = member.sent[ asked.back() ];
            bool hidden = relevance.back() <= 0.0f;
            if ( sent.hidden != hidden && NEVER_WRITTEN != keys[ asked.back() ].state )
                sent.needed = true;
            sent.hidden = hidden;
        }
        store->SetRelevance( member.subscriber, asked, relevance );
    }

    bool NeedsAny( const CMember& member, bool reliable ) const
    {GUCEF_TRACE;

        for ( size_t i=0; i<keys.size(); ++i )
            if ( member.sent[ i ].needed && keys[ i ].settings.m_reliable == reliable )
                return true;
        return false;
    }

    /** Whether the replica has of the key what the subscriber is to have */
    bool HasContent( const CMember& member, const DRN::CIDRNGridStorePtr& replica, UInt32 key ) const
    {GUCEF_TRACE;

        const CKey& entry = keys[ key ];
        CORE::CVariant value;
        if ( member.sent[ key ].hidden )
            return !replica->HasValue( key ) && ( DRN::DRN_GRIDFORMAT_RUNS == member.format ? replica->IsNotVisible( key ) : replica->IsRemoved( key ) );
        if ( VALUE != entry.state )
            return !replica->HasValue( key ) && replica->IsRemoved( key ) == ( REMOVED == entry.state );
        return replica->GetValue( key, value ) && IsSame( value, entry.value );
    }

    void Send( CMember& member, bool reliable, UInt32 maxBytes )
    {GUCEF_TRACE;

        if ( store->HasChanges( member.subscriber, reliable ) != NeedsAny( member, reliable ) )
            Fail( "the store and the model differ about whether there are changes" );
        CDelta delta;
        delta.sequence = ++member.sequence;
        CORE::CDynamicBuffer message;
        DRN::CDRNWireWriter writer( message );
        writer.WriteUInt32( 0x12345678 );        // the body does not start at the start of the buffer
        UInt32 count = store->WriteChanges( member.subscriber, tick * TickUs, delta.sequence, reliable, maxBytes, writer );
        delta.size = writer.GetOffset() - 4;
        if ( 0 == count )
        {
            if ( 0 != delta.size || NeedsAny( member, reliable ) )
                Fail( "no delta although there are changes" );
            return;
        }
        delta.body.CopyFrom( delta.size, static_cast< const UInt8* >( message.GetConstBufferPtr() ) + 4 );

        // an empty replica sees exactly what is in the delta
        DRN::CIDRNGridStorePtr probe( GUCEF_NEW DRN::CDRNVariantGridStore( store->GetPlan() ) );
        probe->SetKeyCount( (UInt32) keys.size() );
        for ( UInt32 i=0; i<keys.size(); ++i )
            probe->SetKeySettings( i, keys[ i ].settings );
        TKeyVector carried;
        if ( !Read( probe, delta.body, delta.size, member.format, delta.sequence, reliable, carried ) )
            Fail( "a delta that cannot be read" );
        if ( carried.size() != count )
            Fail( "the number of keys in a delta is wrong" );
        UInt32 group = carried.empty() ? 0 : keys[ carried[ 0 ] ].settings.m_group;
        for ( size_t i=0; i<carried.size(); ++i )
        {
            UInt32 key = carried[ i ];
            if ( i > 0 && key <= carried[ i - 1 ] )
                Fail( "keys are not in order" );
            if ( !member.sent[ key ].needed )
                Fail( "a key was sent that the subscriber has or that is on its way" );
            if ( keys[ key ].settings.m_reliable != reliable )
                Fail( "a key is in the wrong kind of delta" );
            if ( !HasContent( member, probe, key ) )
                Fail( "a delta has another content than the newest" );
            if ( reliable && VALUE == keys[ key ].state && !member.sent[ key ].hidden && ( probe->GetLastWriter( key ) != keys[ key ].writer || probe->GetRevision( key ) != keys[ key ].version ) )
                Fail( "revision or writer are wrong" );
            if ( 0 == group || keys[ key ].settings.m_group != group )
                group = 0;
            member.sent[ key ].needed = false;
            member.sent[ key ].isSent = true;
            member.sent[ key ].sequence = delta.sequence;
        }
        if ( delta.size > maxBytes && count > 1 && 0 == group )
            Fail( "a delta is too large" );
        for ( size_t i=0; i<carried.size(); ++i )
            for ( size_t k=0; 0 != keys[ carried[ i ] ].settings.m_group && k<keys.size(); ++k )
                if ( keys[ k ].settings.m_group == keys[ carried[ i ] ].settings.m_group && member.sent[ k ].needed )
                    Fail( "a group was split" );

        if ( reliable )
        {
            store->OnDelta( member.subscriber, delta.sequence, true );
            TKeyVector changed;
            if ( !Read( member.replica, delta.body, delta.size, member.format, delta.sequence, true, changed ) || changed.size() != count )
                Fail( "a reliable delta was not taken" );
            return;
        }
        delta.isLost = 0 == random.GetNext() % 5;
        delta.isAcknowledged = !delta.isLost && 0 != random.GetNext() % 10;
        delta.arrivalTick = tick + random.GetNext() % 4;
        delta.settleTick = delta.arrivalTick + 1 + random.GetNext() % 4;
        member.deltas.push_back( delta );
    }

    void Travel( CMember& member )
    {GUCEF_TRACE;

        TKeyVector changed;
        for ( size_t i=member.deltas.size(); i>0; --i )     // the last one first: they overtake each other
        {
            CDelta& delta = member.deltas[ i - 1 ];
            if ( !delta.isLost && !delta.isDelivered && tick >= delta.arrivalTick )
            {
                delta.isDelivered = true;
                for ( size_t k=i; k<member.deltas.size(); ++k )
                    deltasLate += member.deltas[ k ].isDelivered ? 1 : 0;
                if ( !Read( member.replica, delta.body, delta.size, member.format, delta.sequence, false, changed ) )
                    Fail( "a delta was not taken" );
            }
        }
        size_t kept = 0;
        for ( size_t i=0; i<member.deltas.size(); ++i )
        {
            if ( tick < member.deltas[ i ].settleTick )
            {
                if ( kept != i )
                    member.deltas[ kept ] = member.deltas[ i ];
                ++kept;
                continue;
            }
            store->OnDelta( member.subscriber, member.deltas[ i ].sequence, member.deltas[ i ].isAcknowledged );
            if ( member.deltas[ i ].isAcknowledged )
                continue;
            ++deltasLost;
            for ( size_t k=0; k<keys.size(); ++k )
                if ( member.sent[ k ].isSent && member.sent[ k ].sequence == member.deltas[ i ].sequence )
                    member.sent[ k ].needed = true;
        }
        member.deltas.resize( kept );
    }

    bool Run( UInt32 ticks )
    {GUCEF_TRACE;

        for ( size_t m=0; m+1<members.size(); ++m )
            Join( members[ m ] );
        UInt32 end = tick + ticks;
        bool quiet = false;
        for ( ; error.IsNULLOrEmpty() && ( tick < end || !quiet ); ++tick )
        {
            quiet = true;
            bool changing = tick < end;
            if ( changing )
                Change( 0 == tick % 11 ? 40 : random.GetNext() % 6 );
            for ( size_t m=0; m<members.size(); ++m )
            {
                CMember& member = members[ m ];
                if ( changing && 0 == random.GetNext() % 60 )
                {
                    if ( member.active )
                        store->RemoveSubscriber( member.subscriber );
                    member.active = !member.active;
                    if ( member.active )
                        Join( member );
                }
                if ( !member.active )
                    continue;
                if ( changing && plan.m_relevance && 0 == random.GetNext() % 4 )
                    ChangeRelevance( member );
                if ( changing && 0 == random.GetNext() % 50 )
                {
                    store->MarkAllChanged( member.subscriber );
                    for ( size_t i=0; i<keys.size(); ++i )
                        member.sent[ i ].needed = NEVER_WRITTEN != keys[ i ].state;
                }
                Travel( member );
                for ( UInt32 n=random.GetNext()%4; n>0; --n )
                {
                    Send( member, 0 == random.GetNext() % 3, 20 + random.GetNext() % 200 );
                    // the order of the keys that wait does not outlive a change at the same time
                    if ( changing && 0 == random.GetNext() % 4 )
                        Change( 1 );
                    if ( changing && plan.m_relevance && 0 == random.GetNext() % 8 )
                        ChangeRelevance( member );
                }
                quiet = quiet && member.deltas.empty() && !NeedsAny( member, false ) && !NeedsAny( member, true );
            }
            if ( tick > end + 5000 )
                Fail( "the subscribers never have everything" );
        }
        for ( size_t m=0; m<members.size() && error.IsNULLOrEmpty(); ++m )
            for ( UInt32 i=0; members[ m ].active && i<keys.size(); ++i )
            {
                // a subscriber does not hear of a key that was first written while it is not visible to it
                bool isUnknown = members[ m ].sent[ i ].hidden && !members[ m ].replica->IsNotVisible( i ) && !members[ m ].replica->HasValue( i );
                if ( !isUnknown && !HasContent( members[ m ], members[ m ].replica, i ) )
                    Fail( "a subscriber ends with another content, key " + CORE::ToString( i ) );
            }
        return error.IsNULLOrEmpty();
    }
};

/*-------------------------------------------------------------------------*/

/** What a run of the benchmark found */
class CGridCost
{
    public:
    Float64 nanoseconds;        /**< per changed key and subscriber, writing the values included */
    Float64 bytes;              /**< per changed key and subscriber */

    CGridCost( void ) : nanoseconds( 0.0 ), bytes( 0.0 ) {GUCEF_TRACE; }
};

/** The time of a server for a number of ticks: values written, deltas of at most 1200 bytes, all of them arrive */
static CGridCost
MeasureGrid( DRN::CIDRNGridStorePtr store, DRN::TDRNGridFormat format, UInt32 keyCount, UInt32 subscriberCount, UInt32 changedCount, UInt32 ticks )
{GUCEF_TRACE;

    store->SetKeyCount( keyCount );
    TKeyVector subscribers;
    for ( UInt32 s=0; s<subscriberCount; ++s )
        subscribers.push_back( store->AddSubscriber( format ) );
    CORE::CDynamicBuffer buffer;
    GUCEF::vector< UInt32 > sequences( subscriberCount, 0 );
    GUCEF::vector< UInt32 > arrived( subscriberCount, 0 );
    UInt64 bytes = 0;
    UInt64 start = 0;
    UInt32 step = keyCount / changedCount;
    static const UInt32 WarmUp = 3;
    for ( UInt32 tick=0; tick<ticks+WarmUp; ++tick )
    {
        if ( WarmUp == tick )
        {
            bytes = 0;
            start = DRN::CDRNClock::NowInMicroseconds();
        }
        bool isAll = 0 == tick;
        for ( UInt32 i=isAll ? 0 : tick % step; i<keyCount; i+=isAll ? 1 : step )
            store->SetValue( i, CORE::CVariant( (Float32) ( tick * 1000 + i ) * 0.25f ), 1 );
        for ( UInt32 s=0; s<subscriberCount; ++s )
        {
            UInt32 last = sequences[ s ];
            while ( store->HasChanges( subscribers[ s ], false ) )
            {
                DRN::CDRNWireWriter writer( buffer );
                store->WriteChanges( subscribers[ s ], tick * TickUs, ++sequences[ s ], false, 1200, writer );
                bytes += writer.GetOffset();
            }
            while ( arrived[ s ] != last )
                store->OnDelta( subscribers[ s ], ++arrived[ s ], true );      // the deltas of the tick before
        }
    }
    CGridCost cost;
    Float64 units = (Float64) ticks * changedCount * subscriberCount;
    cost.nanoseconds = (Float64) ( DRN::CDRNClock::NowInMicroseconds() - start ) * 1000.0 / units;
    cost.bytes = (Float64) bytes / units;
    return cost;
}

/*-------------------------------------------------------------------------*/

static Float64
GetMedian( GUCEF::vector< Float64 > values )
{GUCEF_TRACE;

    std::sort( values.begin(), values.end() );
    return values[ values.size() / 2 ];
}

}; /* anonymous namespace */

/*-------------------------------------------------------------------------*/

void
PerformDRNGridStoreTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( "gucefDRN.GridStore" );

    GUCEF_TESTFW_TESTCASE( "A change list does what a plain array of flags does" )
    try
    {
        CSimulatedRandom random;
        random.Seed( 3 );
        static const UInt32 sizes[] = { 1, 63, 64, 65, 4096, 9000 };
        for ( UInt32 s=0; s<6; ++s )
        {
            UInt32 size = sizes[ s ];
            DRN::CDRNGridChangeList lists[ 2 ];
            GUCEF::vector< UInt8 > flags[ 2 ];
            for ( UInt32 i=0; i<2; ++i )
            {
                lists[ i ].Resize( size );
                flags[ i ].resize( size, 0 );
            }
            for ( UInt32 n=0; n<3000; ++n )
            {
                UInt32 which = random.GetNext() % 2;
                DRN::CDRNGridChangeList& list = lists[ which ];
                GUCEF::vector< UInt8 >& flag = flags[ which ];
                const GUCEF::vector< UInt8 >& other = flags[ 1 - which ];
                UInt32 index = random.GetNext() % size;
                UInt32 length = random.GetNext() % ( size - index + 1 );
                length = 0 == n % 2 && length > 70 ? length % 70 : length;
                bool good = true;
                UInt32 action = random.GetNext() % 40;
                if ( action < 15 )
                    good = list.Add( index ) == ( 0 == flag[ index ] );
                else
                if ( action < 28 )
                    good = list.Remove( index ) == ( 0 != flag[ index ] );
                switch ( action )
                {
                    case 28: case 29: list.AddRange( index, length ); break;
                    case 30: case 31: case 32: list.RemoveRange( index, length ); break;
                    case 33: list.AddList( lists[ 1 - which ], GUCEF_NULL ); break;
                    case 35: list.KeepList( lists[ 1 - which ] ); break;
                    case 36: list.RemoveAll(); break;
                    case 37: list.AddAll(); break;
                    default: break;
                }
                bool hasOther = false;
                UInt32 count = 0;
                for ( UInt32 i=0; i<size; ++i )
                {
                    bool inRange = i >= index && i < index + length;
                    if ( ( action < 15 && i == index ) || ( action >= 28 && action < 30 && inRange ) || ( 33 == action && 0 != other[ i ] ) || 37 == action )
                        flag[ i ] = 1;
                    if ( ( action >= 15 && action < 28 && i == index ) || ( action >= 30 && action < 33 && inRange ) || ( 35 == action && 0 == other[ i ] ) || 36 == action )
                        flag[ i ] = 0;
                    count += flag[ i ];
                    hasOther = hasOther || ( 0 != flag[ i ] && 0 == other[ i ] );
                    good = good && list.Contains( i ) == ( 0 != flag[ i ] );
                }
                UInt32 next = index;
                while ( next < size && 0 == flag[ next ] )
                    ++next;
                UInt32 end = index;
                while ( end < size && 0 != flag[ end ] )
                    ++end;
                UInt32 previous = index;
                while ( previous > 0 && 0 == flag[ previous - 1 ] )
                    --previous;
                good = good && list.GetPrevious( index ) == ( previous > 0 ? previous - 1 : DRN::DRN_INVALID_INDEX );
                good = good && list.GetNext( index ) == ( next < size ? next : DRN::DRN_INVALID_INDEX ) && list.GetRunEnd( index ) == end;
                good = good && list.GetCount() == count && list.HasOther( lists[ 1 - which ] ) == hasOther;
                if ( !good )
                {
                    ASSERT_TRUE( good );
                    break;
                }
            }
            lists[ 0 ].AddAll();
            lists[ 0 ].Resize( size / 2 );
            ASSERT_TRUE( size / 2 == lists[ 0 ].GetCount() );
            lists[ 0 ].Resize( size );
            ASSERT_TRUE( size / 2 == lists[ 0 ].GetCount() && DRN::DRN_INVALID_INDEX == lists[ 0 ].GetNext( size / 2 ) && DRN::DRN_INVALID_INDEX == lists[ 0 ].GetNext( size ) );
        }
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Values of every type arrive as they are, the extreme ones too, in both formats" )
    try
    {
        UInt32 nanBits = 0x7FC12345;
        Float32 nan32 = 0.0f;
        memcpy( &nan32, &nanBits, 4 );
        UInt64 nanBits64 = 0x7FF8123456789ABCULL;
        Float64 nan64 = 0.0;
        memcpy( &nan64, &nanBits64, 8 );
        Float64 infinite = (Float64) GUCEF_FLOAT32MAX * 1.0e300;

        for ( UInt32 t=0; t<AllTypesCount; ++t )
        {
            GUCEF::vector< CORE::CVariant > values;
            CORE::TDataTableLogicalType type = AllTypes[ t ];
            bool any = CORE::DATATABLE_TYPE_UNSUPPORTED == type;
            if ( any || CORE::DATATABLE_TYPE_BOOL == type ) { values.push_back( CORE::CVariant( true ) ); values.push_back( CORE::CVariant( false ) ); }
            if ( any || CORE::DATATABLE_TYPE_INT8 == type ) { values.push_back( CORE::CVariant( (Int8) -128 ) ); values.push_back( CORE::CVariant( (Int8) 127 ) ); }
            if ( any || CORE::DATATABLE_TYPE_UINT8 == type ) values.push_back( CORE::CVariant( (UInt8) 255 ) );
            if ( any || CORE::DATATABLE_TYPE_INT16 == type ) { values.push_back( CORE::CVariant( (Int16) -32768 ) ); values.push_back( CORE::CVariant( (Int16) 0x1234 ) ); }
            if ( any || CORE::DATATABLE_TYPE_UINT16 == type ) values.push_back( CORE::CVariant( (UInt16) 65535 ) );
            if ( any || CORE::DATATABLE_TYPE_INT32 == type || CORE::DATATABLE_TYPE_DATE == type ) { values.push_back( CORE::CVariant( GUCEF_INT32MIN ) ); values.push_back( CORE::CVariant( GUCEF_INT32MAX ) ); }
            if ( any || CORE::DATATABLE_TYPE_UINT32 == type ) values.push_back( CORE::CVariant( GUCEF_UINT32MAX ) );
            if ( any || CORE::DATATABLE_TYPE_INT64 == type || CORE::DATATABLE_TYPE_TIMESTAMP == type ) { values.push_back( CORE::CVariant( GUCEF_INT64MIN ) ); values.push_back( CORE::CVariant( GUCEF_INT64MAX ) ); }
            if ( any || CORE::DATATABLE_TYPE_UINT64 == type ) values.push_back( CORE::CVariant( GUCEF_UINT64MAX ) );
            if ( any || CORE::DATATABLE_TYPE_FLOAT32 == type )
            {
                values.push_back( CORE::CVariant( nan32 ) );
                values.push_back( CORE::CVariant( (Float32) infinite ) );
                values.push_back( CORE::CVariant( -(Float32) infinite ) );
                values.push_back( CORE::CVariant( GUCEF_FLOAT32MAX ) );
                values.push_back( CORE::CVariant( -GUCEF_FLOAT32MAX ) );
                values.push_back( CORE::CVariant( (Float32) 1.0e-45 ) );
                values.push_back( CORE::CVariant( (Float32) -0.0 ) );
            }
            if ( any || CORE::DATATABLE_TYPE_FLOAT64 == type )
            {
                values.push_back( CORE::CVariant( nan64 ) );
                values.push_back( CORE::CVariant( infinite ) );
                values.push_back( CORE::CVariant( -infinite ) );
                values.push_back( CORE::CVariant( 1.7976931348623157e308 ) );
                values.push_back( CORE::CVariant( 4.9e-324 ) );
            }
            if ( any || CORE::DATATABLE_TYPE_UTF8 == type ) { values.push_back( CORE::CVariant( CORE::CString( "x" ) ) ); values.push_back( CORE::CVariant( MakeText( 'y', 5000 ) ) ); }

            for ( UInt32 f=0; f<2; ++f )
            {
                DRN::TDRNGridFormat format = 0 == f ? DRN::DRN_GRIDFORMAT_VALUES : DRN::DRN_GRIDFORMAT_RUNS;
                UInt32 count = (UInt32) values.size();
                DRN::CDRNGridPlan plan = MakePlan( type, count, 1 );
                DRN::CIDRNGridStorePtr store = MakeStore( plan, count );
                DRN::CIDRNGridStorePtr replica = MakeStore( plan, count );
                UInt32 subscriber = store->AddSubscriber( format );
                for ( UInt32 i=0; i<count; ++i )
                    ASSERT_TRUE( store->SetValue( i, values[ i ], 1 ) );
                CORE::CDynamicBuffer body;
                DRN::CDRNWireWriter writer( body );
                ASSERT_TRUE( count == store->WriteChanges( subscriber, 0, 1, false, 100000, writer ) );
                TKeyVector changed;
                ASSERT_TRUE( Read( replica, body, writer.GetOffset(), format, 1, false, changed ) && changed.size() == count );
                for ( UInt32 i=0; i<count; ++i )
                {
                    CORE::CVariant value;
                    ASSERT_TRUE( store->GetValue( i, value ) && IsSame( value, values[ i ] ) );
                    ASSERT_TRUE( replica->GetValue( i, value ) && IsSame( value, values[ i ] ) );
                }
            }
        }
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Quantised values are close, and what cannot be quantised arrives in full" )
    try
    {
        for ( UInt32 n=0; n<12; ++n )
        {
            CORE::TDataTableLogicalType type = 0 == n % 3 ? CORE::DATATABLE_TYPE_FLOAT32 : ( 1 == n % 3 ? CORE::DATATABLE_TYPE_FLOAT64 : CORE::DATATABLE_TYPE_UNSUPPORTED );
            DRN::TDRNGridFormat format = 0 == ( n / 3 ) % 2 ? DRN::DRN_GRIDFORMAT_VALUES : DRN::DRN_GRIDFORMAT_RUNS;
            DRN::CDRNGridPlan plan = MakePlan( type, 6, 1 );
            plan.m_quantisation.floatPrecision = 2;
            DRN::CIDRNGridStorePtr store = MakeStore( plan, 6 );
            DRN::CIDRNGridStorePtr replica = MakeStore( plan, 6 );
            DRN::CDRNGridKeySettings full;      // one key has the full value in between
            store->SetKeySettings( 3, full );
            replica->SetKeySettings( 3, full );
            UInt32 subscriber = store->AddSubscriber( format );
            Float32 huge = GUCEF_FLOAT32MAX;
            Float32 infinite = huge * 2.0f;
            Float32 values[ 6 ] = { 1.2345f, -7.891f, infinite - infinite, 1.2345f, huge, -infinite };
            if ( n >= 6 )
                values[ 2 ] = values[ 4 ] = values[ 5 ] = 0.004f;
            for ( UInt32 i=0; i<6; ++i )
                store->SetValue( i, CORE::CVariant( values[ i ] ), 1 );
            CORE::CDynamicBuffer body;
            DRN::CDRNWireWriter writer( body );
            TKeyVector changed;
            ASSERT_TRUE( 6 == store->WriteChanges( subscriber, 0, 1, false, 1000, writer ) );
            ASSERT_TRUE( Read( replica, body, writer.GetOffset(), format, 1, false, changed ) );
            Float64 received[ 6 ];
            for ( UInt32 i=0; i<6; ++i )
            {
                CORE::CVariant value;
                ASSERT_TRUE( replica->GetValue( i, value ) );
                received[ i ] = value.AsFloat64();
            }
            ASSERT_TRUE( received[ 0 ] > 1.2299 && received[ 0 ] < 1.2301 && received[ 1 ] > -7.8901 && received[ 1 ] < -7.8899 );
            ASSERT_TRUE( (Float64) 1.2345f == received[ 3 ] );
            if ( n < 6 )
                ASSERT_TRUE( received[ 2 ] != received[ 2 ] && (Float64) huge == received[ 4 ] && (Float64) -infinite == received[ 5 ] );
            // run header 2, three times 1 byte for zero, 2 bytes for 123 and -789, 4 or 8 bytes for the full one
            if ( n >= 6 && DRN::DRN_GRIDFORMAT_RUNS == format && CORE::DATATABLE_TYPE_UNSUPPORTED != type )
                ASSERT_TRUE( ( CORE::DATATABLE_TYPE_FLOAT32 == type ? 13u : 17u ) == writer.GetOffset() );
        }
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "A store of a type refuses what the type does not hold, and keeps the value it has" )
    try
    {
        Float64 huge = 1.0e300;
        CORE::CVariant noNumber( huge * huge - huge * huge );
        DRN::CTDRNTypedGridStore< Int8 > small( MakePlan( CORE::DATATABLE_TYPE_INT8, 1, 1 ) );
        small.SetKeyCount( 1 );
        ASSERT_TRUE( small.SetValue( 0, CORE::CVariant( (Int32) -128 ), 1 ) && !small.SetValue( 0, CORE::CVariant( (Int32) -129 ), 1 ) );
        ASSERT_TRUE( !small.SetValue( 0, CORE::CVariant( (UInt32) 128 ), 1 ) && !small.SetValue( 0, CORE::CVariant( (Float32) 128.0f ), 1 ) );
        ASSERT_TRUE( !small.SetValue( 0, noNumber, 1 ) && !small.SetValue( 0, CORE::CVariant(), 1 ) && !small.SetValue( 0, CORE::CVariant( CORE::CString( "1" ) ), 1 ) );
        ASSERT_TRUE( !small.SetValue( 1, CORE::CVariant( (Int8) 1 ), 1 ) && !small.SetTypedValue( 1, 1, 1 ) );
        Int8 value = 0;
        ASSERT_TRUE( small.GetTypedValue( 0, value ) && -128 == value && 1 == small.GetRevision( 0 ) );

        DRN::CTDRNTypedGridStore< UInt64 > large( MakePlan( CORE::DATATABLE_TYPE_UINT64, 1, 1 ) );
        large.SetKeyCount( 1 );
        ASSERT_TRUE( !large.SetValue( 0, CORE::CVariant( (Int32) -1 ), 1 ) && !large.SetValue( 0, CORE::CVariant( 1.9e19 ), 1 ) && large.SetValue( 0, CORE::CVariant( 1.8e19 ), 1 ) );
        DRN::CTDRNTypedGridStore< Int64 > withSign( MakePlan( CORE::DATATABLE_TYPE_INT64, 1, 1 ) );
        withSign.SetKeyCount( 1 );
        ASSERT_TRUE( !withSign.SetValue( 0, CORE::CVariant( GUCEF_UINT64MAX ), 1 ) && withSign.SetValue( 0, CORE::CVariant( -9223372036854775808.0 ), 1 ) );
        DRN::CTDRNTypedGridStore< Float32 > floats( MakePlan( CORE::DATATABLE_TYPE_FLOAT32, 1, 1 ) );
        floats.SetKeyCount( 1 );
        ASSERT_TRUE( !floats.SetValue( 0, CORE::CVariant( huge ), 1 ) && floats.SetValue( 0, noNumber, 1 ) && floats.SetValue( 0, CORE::CVariant( huge * huge ), 1 ) );
        DRN::CTDRNTypedGridStore< bool > flags( MakePlan( CORE::DATATABLE_TYPE_BOOL, 1, 1 ) );
        flags.SetKeyCount( 1 );
        bool flag = false;
        ASSERT_TRUE( flags.SetValue( 0, CORE::CVariant( (UInt32) 256 ), 1 ) && flags.GetTypedValue( 0, flag ) && flag );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "The bytes of both formats are the documented ones" )
    try
    {
        DRN::CDRNGridPlan plan = MakePlan( CORE::DATATABLE_TYPE_UINT16, 400, 2 );
        plan.m_relevance = true;
        DRN::CIDRNGridStorePtr store = MakeStore( plan, 400 );
        DRN::CDRNGridKeySettings reliableKey;
        reliableKey.m_reliable = true;
        store->SetKeySettings( 5, reliableKey );
        for ( UInt32 i=300; i<303; ++i )
            store->SetValue( i, CORE::CVariant( (UInt16) ( 0x0102 + i - 300 ) ), 7 );
        store->SetValue( 303, CORE::CVariant( (UInt16) 5 ), 7 );
        store->RemoveValue( 303, 7 );
        store->SetValue( 2, CORE::CVariant( (UInt16) 9 ), 7 );
        store->SetValue( 5, CORE::CVariant( (UInt16) 0x0A0B ), 7 );
        TKeyVector hidden( 1, 2 );
        DRN::TDRNRelevanceVector relevance( 1, 0.0f );

        static const UInt8 oldBody[] = { 5, 0, 2, DRN::CDRNVariantCodec::TagRemoved, 0xAC, 0x02, GUCEF_DATATYPE_UINT16, 0x82, 0x02, 0xAD, 0x02, GUCEF_DATATYPE_UINT16, 0x83, 0x02,
                                         0xAE, 0x02, GUCEF_DATATYPE_UINT16, 0x84, 0x02, 0xAF, 0x02, DRN::CDRNVariantCodec::TagRemoved };
        static const UInt8 oldReliableBody[] = { 1, 0, 5, 1, 7, GUCEF_DATATYPE_UINT16, 0x8B, 0x14 };
        static const UInt8 runBody[] = { 2, 1 << 2 | 2, 0xA9, 0x02, 3 << 2, 2, 1, 3, 1, 4, 1, 0, 1 << 2 | 1 };
        static const UInt8 runReliableBody[] = { 5, 1 << 2, 1, 7, 0x0B, 0x0A };
        for ( UInt32 n=0; n<4; ++n )
        {
            bool reliable = 1 == n % 2;
            UInt32 subscriber = store->AddSubscriber( n < 2 ? DRN::DRN_GRIDFORMAT_VALUES : DRN::DRN_GRIDFORMAT_RUNS );
            store->SetRelevance( subscriber, hidden, relevance );
            CORE::CDynamicBuffer body;
            DRN::CDRNWireWriter writer( body );
            ASSERT_TRUE( ( reliable ? 1u : 5u ) == store->WriteChanges( subscriber, 0, 1, reliable, 1000, writer ) );
            const UInt8* expected = 0 == n ? oldBody : ( 1 == n ? oldReliableBody : ( 2 == n ? runBody : runReliableBody ) );
            UInt32 size = (UInt32) ( 0 == n ? sizeof( oldBody ) : ( 1 == n ? sizeof( oldReliableBody ) : ( 2 == n ? sizeof( runBody ) : sizeof( runReliableBody ) ) ) );
            ASSERT_TRUE( writer.GetOffset() == size && 0 == memcmp( expected, body.GetConstBufferPtr(), size ) );
        }
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Random changes over a line that loses and reorders: a delta has what the slow model says, and all end equal" )
    try
    {
        UInt32 lost = 0;
        UInt32 late = 0;
        for ( UInt32 n=0; n<AllTypesCount*3; ++n )
        {
            DRN::CDRNGridPlan plan = MakePlan( AllTypes[ n % AllTypesCount ], 0 == n % 2 ? 300 : 10, 0 == n % 2 ? 4 : 1 );
            plan.m_relevance = 0 == ( n / 2 ) % 2;
            if ( n >= AllTypesCount * 2 )
                plan.m_quantisation.floatPrecision = 2;
            CGridModel model( plan, 150 + n * 7, 1000 + n );
            bool success = model.Run( 300 );
            if ( !success )
                GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "Grid model, run " << n << ": " << model.error );
            ASSERT_TRUE( success );
            lost += model.deltasLost;
            late += model.deltasLate;
        }
        GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "Grid model: " << lost << " deltas lost, " << late << " overtaken" );
        ASSERT_TRUE( lost > 1000 && late > 1000 );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Under a byte limit no key waits longer than one and a half rounds, whatever changes again" )
    try
    {
        for ( UInt32 n=0; n<4; ++n )
        {
            static const UInt32 Keys = 2000;
            DRN::TDRNGridFormat format = 0 == n % 2 ? DRN::DRN_GRIDFORMAT_VALUES : DRN::DRN_GRIDFORMAT_RUNS;
            DRN::CIDRNGridStorePtr store = MakeStore( MakePlan( n < 2 ? CORE::DATATABLE_TYPE_FLOAT32 : CORE::DATATABLE_TYPE_UNSUPPORTED, Keys, 1 ), Keys );
            DRN::CIDRNGridStorePtr replica = MakeStore( store->GetPlan(), Keys );
            UInt32 subscriber = store->AddSubscriber( format );
            GUCEF::vector< UInt32 > lastTick( Keys, 0 );
            CORE::CDynamicBuffer body;
            TKeyVector changed;
            UInt32 longest = 0;
            UInt64 sent = 0;
            UInt32 fullest = 0;
            static const UInt32 Ticks = 1500;       // more deltas than those whose time is kept
            for ( UInt32 tick=1; tick<=Ticks; ++tick )
            {
                for ( UInt32 i=0; i<Keys; ++i )
                    store->SetValue( i, CORE::CVariant( (Float32) ( tick + i ) ), 1 );
                DRN::CDRNWireWriter writer( body );
                sent += store->WriteChanges( subscriber, tick * TickUs, tick, false, 400, writer );
                fullest = writer.GetOffset() > fullest ? writer.GetOffset() : fullest;
                ASSERT_TRUE( Read( replica, body, writer.GetOffset(), format, tick, false, changed ) );
                store->OnDelta( subscriber, tick, true );
                for ( size_t i=0; i<changed.size(); ++i )
                {
                    UInt32 wait = tick - lastTick[ changed[ i ] ];
                    longest = wait > longest ? wait : longest;
                    lastTick[ changed[ i ] ] = tick;
                }
            }
            for ( UInt32 i=0; i<Keys; ++i )
                longest = Ticks - lastTick[ i ] > longest ? Ticks - lastTick[ i ] : longest;
            Float64 round = (Float64) Keys * Ticks / (Float64) sent;
            GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "Grid of 2000 keys, 400 bytes per tick: a round takes " << round << " ticks, the longest wait of a key " << longest );
            ASSERT_TRUE( longest <= 1.5 * round && fullest <= 400 && fullest > 380 );
            // with 4 bytes per value and few runs a delta has almost 100 keys
            if ( 1 == n )
                ASSERT_TRUE( round < 21.0 );
        }
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Weight and relevance bring a key forward, and the least important one comes as well" )
    try
    {
        static const UInt32 Keys = 500;
        DRN::CDRNGridPlan plan = MakePlan( CORE::DATATABLE_TYPE_INT32, Keys, 1 );
        plan.m_relevance = true;
        DRN::CIDRNGridStorePtr store = MakeStore( plan, Keys );
        DRN::CIDRNGridStorePtr replica = MakeStore( plan, Keys );
        UInt32 subscriber = store->AddSubscriber( DRN::DRN_GRIDFORMAT_RUNS );
        DRN::CDRNGridKeySettings settings;
        settings.m_weight = 1000.0f;
        store->SetKeySettings( 490, settings );
        settings.m_weight = 0.01f;
        store->SetKeySettings( 0, settings );
        settings.m_weight = 0.0f;
        store->SetKeySettings( 1, settings );
        TKeyVector asked( 1, 495 );
        DRN::TDRNRelevanceVector relevance( 1, 1000.0f );
        store->SetRelevance( subscriber, asked, relevance );
        GUCEF::vector< UInt32 > updates( Keys, 0 );
        CORE::CDynamicBuffer body;
        TKeyVector changed;
        bool isToldHidden = false;
        for ( UInt32 tick=1; tick<=4000; ++tick )
        {
            for ( UInt32 i=0; i<Keys; ++i )
                store->SetValue( i, CORE::CVariant( (Int32) tick ), 1 );
            if ( 200 == tick )
            {
                asked[ 0 ] = 480;
                relevance[ 0 ] = 0.0f;
                store->SetRelevance( subscriber, asked, relevance );
            }
            DRN::CDRNWireWriter writer( body );
            store->WriteChanges( subscriber, tick * TickUs, tick, false, 200, writer );
            ASSERT_TRUE( Read( replica, body, writer.GetOffset(), DRN::DRN_GRIDFORMAT_RUNS, tick, false, changed ) );
            store->OnDelta( subscriber, tick, true );
            for ( size_t i=0; i<changed.size(); ++i )
                ++updates[ changed[ i ] ];
            isToldHidden = isToldHidden || ( tick < 260 && replica->IsNotVisible( 480 ) );
        }
        ASSERT_TRUE( 4000 == updates[ 490 ] && 4000 == updates[ 495 ] );
        ASSERT_TRUE( isToldHidden );
        ASSERT_TRUE( updates[ 0 ] > 0 && updates[ 0 ] < updates[ 2 ] / 5 && updates[ 1 ] <= updates[ 0 ] );
        // the key with the least weight goes when nothing else is left
        store->OnDelta( subscriber, 4000, true );
        for ( UInt32 tick=4001; store->HasChanges( subscriber, false ) && tick<5000; ++tick )
        {
            DRN::CDRNWireWriter writer( body );
            store->WriteChanges( subscriber, tick * TickUs, tick, false, 200, writer );
            ASSERT_TRUE( Read( replica, body, writer.GetOffset(), DRN::DRN_GRIDFORMAT_RUNS, tick, false, changed ) );
        }
        CORE::CVariant value;
        ASSERT_TRUE( replica->GetValue( 1, value ) && 4000 == value.AsInt32() );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "A value is encoded once for all subscribers, and a run has no byte too many" )
    try
    {
        CCountingGridStore* counting = GUCEF_NEW CCountingGridStore( MakePlan( CORE::DATATABLE_TYPE_UNSUPPORTED, 100, 20 ) );
        DRN::CIDRNGridStorePtr store( counting );
        store->SetKeyCount( 100 );
        TKeyVector subscribers;
        for ( UInt32 s=0; s<20; ++s )
            subscribers.push_back( store->AddSubscriber( 0 == s % 2 ? DRN::DRN_GRIDFORMAT_VALUES : DRN::DRN_GRIDFORMAT_RUNS ) );
        CORE::CDynamicBuffer body;
        for ( UInt32 round=0; round<3; ++round )
        {
            for ( UInt32 i=0; i<100; ++i )
                store->SetValue( i, 0 == i % 10 ? CORE::CVariant( MakeText( 'z', 100 + round ) ) : CORE::CVariant( (Int32) ( i + round ) ), 1 );
            for ( UInt32 s=0; s<20; ++s )
            {
                DRN::CDRNWireWriter writer( body );
                ASSERT_TRUE( 100 == store->WriteChanges( subscribers[ s ], round * TickUs, round + 1, false, 10000, writer ) );
            }
            ASSERT_TRUE( ( round + 1 ) * 100 == counting->encodedCount );
        }

        static const UInt32 valueSizes[] = { 0, 1, 1, 1, 2, 2, 4, 4, 8, 8, 4, 8, 4, 8, 0 };
        CSimulatedRandom random;
        random.Seed( 9 );
        for ( UInt32 t=1; t+1<AllTypesCount; ++t )
        {
            DRN::CIDRNGridStorePtr typed = MakeStore( MakePlan( AllTypes[ t ], 1000, 1 ), 1000 );
            UInt32 subscriber = typed->AddSubscriber( DRN::DRN_GRIDFORMAT_RUNS );
            for ( UInt32 i=0; i<1000; ++i )
                typed->SetValue( i, MakeValue( AllTypes[ t ], random ), 1 );
            DRN::CDRNWireWriter writer( body );
            ASSERT_TRUE( 1000 == typed->WriteChanges( subscriber, 0, 1, false, 10000, writer ) );
            ASSERT_TRUE( 3 + 1000 * valueSizes[ t ] == writer.GetOffset() );
        }
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Hostile bodies are refused, and change nothing that is not theirs" )
    try
    {
        DRN::CDRNGridPlan plan = MakePlan( CORE::DATATABLE_TYPE_BOOL, 10, 1 );
        DRN::CIDRNGridStorePtr replica = MakeStore( plan, 10 );
        DRN::CDRNGridKeySettings reliableKey;
        reliableKey.m_reliable = true;
        replica->SetKeySettings( 9, reliableKey );
        TKeyVector changed;
        static const UInt8 good[] = { 0, 2 << 2, 1, 0 };
        static const UInt8 badKind[] = { 0, 1 << 2 | 3, 1 };
        static const UInt8 empty[] = { 0, 0 };
        static const UInt8 cut[] = { 0, 3 << 2, 1, 0 };
        static const UInt8 noBool[] = { 0, 1 << 2, 2 };
        static const UInt8 tooLong[] = { 0, 11 << 2 | 1 };
        static const UInt8 tooFar[] = { 10, 1 << 2 | 1 };
        static const UInt8 wrapping[] = { 0, 1 << 2 | 1, 0xFF, 0xFF, 0xFF, 0xFF, 0x0F, 1 << 2 | 1 };
        static const UInt8 hugeLength[] = { 1, 0xFD, 0xFF, 0xFF, 0xFF, 0x0F };
        static const UInt8 otherLane[] = { 9, 1 << 2, 1 };
        ASSERT_TRUE( ReadBytes( replica, good, sizeof( good ), DRN::DRN_GRIDFORMAT_RUNS, 1, false, changed ) && 2 == changed.size() );
        ASSERT_TRUE( !ReadBytes( replica, badKind, sizeof( badKind ), DRN::DRN_GRIDFORMAT_RUNS, 2, false, changed ) && changed.empty() );
        ASSERT_TRUE( !ReadBytes( replica, empty, sizeof( empty ), DRN::DRN_GRIDFORMAT_RUNS, 2, false, changed ) && changed.empty() );
        ASSERT_TRUE( !ReadBytes( replica, cut, sizeof( cut ), DRN::DRN_GRIDFORMAT_RUNS, 2, false, changed ) );
        ASSERT_TRUE( !ReadBytes( replica, noBool, sizeof( noBool ), DRN::DRN_GRIDFORMAT_RUNS, 3, false, changed ) && changed.empty() );
        ASSERT_TRUE( !ReadBytes( replica, tooLong, sizeof( tooLong ), DRN::DRN_GRIDFORMAT_RUNS, 4, false, changed ) && changed.empty() );
        ASSERT_TRUE( !ReadBytes( replica, tooFar, sizeof( tooFar ), DRN::DRN_GRIDFORMAT_RUNS, 4, false, changed ) && changed.empty() );
        ASSERT_TRUE( !ReadBytes( replica, wrapping, sizeof( wrapping ), DRN::DRN_GRIDFORMAT_RUNS, 4, false, changed ) && 1 == changed.size() );
        ASSERT_TRUE( !ReadBytes( replica, hugeLength, sizeof( hugeLength ), DRN::DRN_GRIDFORMAT_RUNS, 5, false, changed ) && changed.empty() );
        ASSERT_TRUE( ReadBytes( replica, otherLane, sizeof( otherLane ), DRN::DRN_GRIDFORMAT_RUNS, 5, false, changed ) && changed.empty() && !replica->HasValue( 9 ) );

        // a value that says it was removed is no value of a run
        DRN::CIDRNGridStorePtr variants = MakeStore( MakePlan( CORE::DATATABLE_TYPE_UNSUPPORTED, 10, 1 ), 10 );
        static const UInt8 removedValue[] = { 0, 1 << 2, DRN::CDRNVariantCodec::TagRemoved };
        ASSERT_TRUE( !ReadBytes( variants, removedValue, sizeof( removedValue ), DRN::DRN_GRIDFORMAT_RUNS, 1, false, changed ) && changed.empty() );
        // a value of another type than that of the grid
        DRN::CIDRNGridStorePtr numbers = MakeStore( MakePlan( CORE::DATATABLE_TYPE_UINT8, 10, 1 ), 10 );
        static const UInt8 tooLarge[] = { 0, 1, 0, GUCEF_DATATYPE_UINT16, 0x80, 0x02 };
        static const UInt8 text[] = { 0, 1, 0, GUCEF_DATATYPE_UTF8_STRING, 1, 'a' };
        static const UInt8 badIndex[] = { 0, 1, 10, GUCEF_DATATYPE_UINT8, 1 };
        ASSERT_TRUE( !ReadBytes( numbers, tooLarge, sizeof( tooLarge ), DRN::DRN_GRIDFORMAT_VALUES, 1, false, changed ) && changed.empty() );
        ASSERT_TRUE( !ReadBytes( numbers, text, sizeof( text ), DRN::DRN_GRIDFORMAT_VALUES, 1, false, changed ) && changed.empty() );
        ASSERT_TRUE( !ReadBytes( numbers, badIndex, sizeof( badIndex ), DRN::DRN_GRIDFORMAT_VALUES, 1, false, changed ) && changed.empty() );

        // bodies of every type, cut off and damaged at random places
        CSimulatedRandom random;
        random.Seed( 5 );
        for ( UInt32 n=0; n<AllTypesCount*4; ++n )
        {
            static const UInt32 Keys = 100;
            DRN::TDRNGridFormat format = 0 == n % 2 ? DRN::DRN_GRIDFORMAT_VALUES : DRN::DRN_GRIDFORMAT_RUNS;
            CORE::TDataTableLogicalType type = AllTypes[ ( n / 4 ) % AllTypesCount ];
            bool reliable = 0 != ( n / 2 ) % 2;
            DRN::CDRNGridPlan grid = MakePlan( type, Keys, 1 );
            if ( reliable )
                grid.m_quantisation.floatPrecision = 3;
            DRN::CIDRNGridStorePtr store = MakeStore( grid, Keys );
            DRN::CIDRNGridStorePtr target = MakeStore( grid, Keys );
            DRN::CDRNGridKeySettings fifthKey;
            fifthKey.m_reliable = true;
            fifthKey.m_quantisation = grid.m_quantisation;
            for ( UInt32 i=0; i<Keys; ++i )
            {
                if ( 0 == i % 5 )
                {
                    store->SetKeySettings( i, fifthKey );
                    target->SetKeySettings( i, fifthKey );
                }
                store->SetValue( i, MakeValue( type, random ), 1 );
                if ( 0 == i % 7 )
                    store->RemoveValue( i, 1 );
            }
            UInt32 subscriber = store->AddSubscriber( format );
            CORE::CDynamicBuffer body;
            DRN::CDRNWireWriter writer( body );
            ASSERT_TRUE( 0 != store->WriteChanges( subscriber, 0, 1, reliable, 300, writer ) );
            UInt32 size = writer.GetOffset();
            UInt32 refused = 0;
            for ( UInt32 round=0; round<3000; ++round )
            {
                GUCEF::vector< UInt8 > damaged( static_cast< const UInt8* >( body.GetConstBufferPtr() ), static_cast< const UInt8* >( body.GetConstBufferPtr() ) + size );
                if ( 0 == round % 3 )
                    damaged.resize( 1 + random.GetNext() % size );      // its own memory: a sanitizer sees a read behind it
                for ( UInt32 i=round%4; i>0; --i )
                    damaged[ random.GetNext() % damaged.size() ] = (UInt8) random.GetNext();
                if ( !ReadBytes( target, &damaged[ 0 ], (UInt32) damaged.size(), format, round + 1, reliable, changed ) )
                    ++refused;
                for ( size_t i=0; i<changed.size(); ++i )
                    if ( changed[ i ] >= Keys || ( !reliable && 0 == changed[ i ] % 5 ) )
                        throw std::exception();
            }
            ASSERT_TRUE( refused > 100 );
        }
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "A snapshot counts whatever came before, and a replica that becomes the publisher goes on with what it has" )
    try
    {
        DRN::CDRNGridPlan plan = MakePlan( CORE::DATATABLE_TYPE_INT32, 20, 2 );
        DRN::CIDRNGridStorePtr first = MakeStore( plan, 10 );
        DRN::CIDRNGridStorePtr second = MakeStore( plan, 10 );
        DRN::CIDRNGridStorePtr third = MakeStore( plan, 20 );
        UInt32 subscriber = first->AddSubscriber( DRN::DRN_GRIDFORMAT_RUNS );
        first->SetValue( 3, CORE::CVariant( (Int32) 33 ), 1 );
        first->SetValue( 4, CORE::CVariant( (Int32) 44 ), 1 );
        first->RemoveValue( 4, 1 );
        CORE::CDynamicBuffer body;
        TKeyVector changed;
        DRN::CDRNWireWriter writer( body );
        first->WriteChanges( subscriber, 0, 1000, false, 1000, writer );
        ASSERT_TRUE( Read( second, body, writer.GetOffset(), DRN::DRN_GRIDFORMAT_RUNS, 1000, false, changed ) && 2 == changed.size() );
        ASSERT_TRUE( 9 == second->GetLastWriter( 3 ) );

        // more keys after the subscriber was added
        subscriber = second->AddSubscriber( DRN::DRN_GRIDFORMAT_RUNS );
        second->SetKeyCount( 20 );
        second->SetValue( 15, CORE::CVariant( (Int32) 15 ), 2 );
        writer.SetOffset( 0 );
        ASSERT_TRUE( 3 == second->WriteChanges( subscriber, 0, 1, true, 1000, writer ) + second->WriteChanges( subscriber, 0, 1, false, 1000, writer ) );
        ASSERT_TRUE( Read( third, body, writer.GetOffset(), DRN::DRN_GRIDFORMAT_RUNS, 500, false, changed ) && 3 == changed.size() );
        // an older sequence of another publisher: it counts in a new state only
        ASSERT_TRUE( Read( third, body, writer.GetOffset(), DRN::DRN_GRIDFORMAT_RUNS, 1, false, changed ) && changed.empty() );
        DRN::CDRNWireReader reader( body.GetConstBufferPtr(), writer.GetOffset() );
        third->BeginState();
        ASSERT_TRUE( third->ReadChanges( reader, DRN::DRN_GRIDFORMAT_RUNS, 1, false, DRN::DRN_GRIDREVISIONS_NONE, 9, changed ) && 3 == changed.size() );
        CORE::CVariant value;
        ASSERT_TRUE( third->GetValue( 3, value ) && 33 == value.AsInt32() && third->IsRemoved( 4 ) && third->HasValue( 15 ) );
        // calls for what is not there do nothing
        CORE::CVariant other( (Int32) 1 );
        ASSERT_TRUE( !third->HasChanges( 5, false ) && !third->SetValue( 20, other, 1 ) && !third->RemoveValue( 20, 1 ) && !third->HasValue( 20 ) && 0 == third->GetRevision( 20 ) );
        third->OnDelta( 5, 1, false );
        third->MarkAllChanged( 5 );
        third->RemoveSubscriber( 5 );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "The state does not put back a value that a newer delta brought" )
    try
    {
        DRN::CDRNGridPlan plan = MakePlan( CORE::DATATABLE_TYPE_INT32, 10, 1 );
        DRN::CIDRNGridStorePtr store = MakeStore( plan, 10 );
        DRN::CIDRNGridStorePtr replica = MakeStore( plan, 10 );
        for ( UInt32 i=0; i<10; ++i )
            store->SetValue( i, CORE::CVariant( (Int32) i ), 1 );
        const UInt32 subscriber = store->AddSubscriber( DRN::DRN_GRIDFORMAT_RUNS );
        CORE::CDynamicBuffer state;
        DRN::CDRNWireWriter stateWriter( state );
        UInt32 position = 0;
        store->BeginUpdate();
        ASSERT_TRUE( 10 == store->WriteState( subscriber, 0, position, 1000, stateWriter ) && DRN::DRN_INVALID_INDEX == position );
        ASSERT_TRUE( !store->HasChanges( subscriber, false ) );
        store->SetValue( 3, CORE::CVariant( (Int32) 33 ), 1 );
        store->BeginUpdate();
        CORE::CDynamicBuffer delta;
        DRN::CDRNWireWriter deltaWriter( delta );
        ASSERT_TRUE( 1 == store->WriteChanges( subscriber, 0, 1, false, 1000, deltaWriter ) );
        TKeyVector changed;
        CORE::CVariant value;
        replica->BeginState();
        DRN::CDRNWireReader deltaReader( delta.GetConstBufferPtr(), deltaWriter.GetOffset() );
        ASSERT_TRUE( replica->ReadChanges( deltaReader, DRN::DRN_GRIDFORMAT_RUNS, 1, false, DRN::DRN_GRIDREVISIONS_NONE, 1, changed ) );
        DRN::CDRNWireReader stateReader( state.GetConstBufferPtr(), stateWriter.GetOffset() );
        ASSERT_TRUE( replica->ReadChanges( stateReader, DRN::DRN_GRIDFORMAT_RUNS, GUCEF_UINT32MAX, true, DRN::DRN_GRIDREVISIONS_NAMED, 1, changed ) );
        ASSERT_TRUE( 10 == changed.size() && replica->GetValue( 3, value ) && 33 == value.AsInt32() && replica->GetValue( 4, value ) && 4 == value.AsInt32() );
        // the next state counts for every key again
        replica->BeginState();
        DRN::CDRNWireReader againReader( state.GetConstBufferPtr(), stateWriter.GetOffset() );
        ASSERT_TRUE( replica->ReadChanges( againReader, DRN::DRN_GRIDFORMAT_RUNS, GUCEF_UINT32MAX - 5, true, DRN::DRN_GRIDREVISIONS_NAMED, 1, changed ) && 20 == changed.size() );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "A state tells the revision and the writer of a removed key as well" )
    try
    {
        static const DRN::TDRNGridFormat formats[] = { DRN::DRN_GRIDFORMAT_VALUES, DRN::DRN_GRIDFORMAT_RUNS };
        for ( UInt32 n=0; n<4; ++n )
        {
            DRN::CDRNGridPlan plan = MakePlan( n < 2 ? CORE::DATATABLE_TYPE_INT32 : CORE::DATATABLE_TYPE_UNSUPPORTED, 10, 1 );
            DRN::CIDRNGridStorePtr store = MakeStore( plan, 10 );
            DRN::CIDRNGridStorePtr replica = MakeStore( plan, 10 );
            for ( UInt32 i=0; i<10; ++i )
                store->SetValue( i, CORE::CVariant( (Int32) i ), 1 );
            store->RemoveValue( 3, 300 );
            store->RemoveValue( 4, 1 );
            const UInt32 subscriber = store->AddSubscriber( formats[ n % 2 ] );
            UInt32 position = 0;
            TKeyVector changed;
            CORE::CDynamicBuffer body;
            replica->BeginState();
            for ( UInt32 parts=0; DRN::DRN_INVALID_INDEX != position; ++parts )
            {
                ASSERT_TRUE( parts < 10 );
                DRN::CDRNWireWriter writer( body );
                ASSERT_TRUE( 0 != store->WriteState( subscriber, 0, position, 12, writer ) && writer.GetOffset() <= 12 );
                DRN::CDRNWireReader reader( body.GetConstBufferPtr(), writer.GetOffset() );
                ASSERT_TRUE( replica->ReadChanges( reader, formats[ n % 2 ], 5, true, DRN::DRN_GRIDREVISIONS_NAMED, 1, changed ) && 0 == reader.GetRemaining() );
            }
            ASSERT_TRUE( 10 == changed.size() && !replica->HasValue( 3 ) && replica->HasValue( 5 ) );
            for ( UInt32 i=0; i<10; ++i )
                ASSERT_TRUE( store->GetRevision( i ) == replica->GetRevision( i ) && store->GetLastWriter( i ) == replica->GetLastWriter( i ) );
            ASSERT_TRUE( 2 == replica->GetRevision( 3 ) && 300 == replica->GetLastWriter( 3 ) );
        }
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Deltas nobody reports: they are lost after a time, and not more than a number of them are remembered" )
    try
    {
        static const UInt32 Keys = 6000;
        DRN::CDRNGridPlan plan = MakePlan( CORE::DATATABLE_TYPE_INT32, Keys, 1 );
        DRN::CIDRNGridStorePtr store = MakeStore( plan, Keys );
        const UInt32 subscriber = store->AddSubscriber( DRN::DRN_GRIDFORMAT_RUNS );
        CORE::CDynamicBuffer body;
        UInt32 again = 0;
        UInt32 firstAgain = 0;
        for ( UInt32 i=0; i<Keys; ++i )
        {
            store->SetValue( i, CORE::CVariant( (Int32) i ), 1 );
            DRN::CDRNWireWriter writer( body );
            const UInt32 count = store->WriteChanges( subscriber, i, i + 1, false, 1000, writer );
            ASSERT_TRUE( count > 0 );
            if ( count > 1 && 0 == again++ )
                firstAgain = i;
        }
        ASSERT_TRUE( firstAgain > 4000 && firstAgain < 4200 );

        // an acknowledgement for a delta that was never sent, then one of the last delta
        ASSERT_TRUE( !store->OnAck( subscriber, Keys, Keys + 500, GUCEF_UINT32MAX ) );
        store->OnTime( subscriber, Keys, 2 * Keys );
        ASSERT_TRUE( store->OnAck( subscriber, Keys, Keys, 1 ) );
        DRN::CDRNWireWriter lostWriter( body );
        const UInt32 lostCount = store->WriteChanges( subscriber, Keys, Keys + 1, false, 100000, lostWriter );
        ASSERT_TRUE( lostCount > 3000 && lostCount <= Keys );
        ASSERT_TRUE( !store->HasChanges( subscriber, false ) );

        // without a word it is lost after the timeout; while acknowledgements of older ones come in, after 8 times that
        for ( UInt32 n=0; n<2; ++n )
        {
            DRN::CIDRNGridStorePtr other = MakeStore( plan, Keys );
            const UInt32 reader = other->AddSubscriber( DRN::DRN_GRIDFORMAT_RUNS );
            const UInt64 start = 1000000;
            const UInt32 deltaCount = 0 == n ? 1 : 100;
            for ( UInt32 i=0; i<deltaCount; ++i )
            {
                other->SetValue( i, CORE::CVariant( (Int32) i ), 1 );
                DRN::CDRNWireWriter writer( body );
                ASSERT_TRUE( 1 == other->WriteChanges( reader, start, 1 + i, false, 1000, writer ) );
            }
            UInt32 lostAt = 0;
            for ( UInt32 t=100; t<=10000 && 0 == lostAt; t+=100 )
            {
                if ( 1 == n )
                    other->OnAck( reader, start + t, t / 100, 0 );
                if ( other->OnTime( reader, start + t, 1000 ) )
                    lostAt = t;
            }
            ASSERT_TRUE( ( 0 == n ? 1100 : 8100 ) == lostAt );
            ASSERT_TRUE( other->HasChanges( reader, false ) );
        }
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "The keys of a grid have one order, whatever their types" )
    try
    {
        static const char* const texts[] = { "0", "1", "-1", "2", "0.5", "-0.5", "1/2", "2/4", "-2/4", "1/3", "3/1", "0/7", "0.123456789012345678", "0.123456789012345679", "9007199254740993", "9007199254740992", "9007199254740994", "9223372036854775807",
                                             "-9223372036854775807", "1.5", "3/2", "x", "", "9223372036854775807/3", "9223372036854775806/3", "1/9223372036854775807", "1/9223372036854775806", "2024-01-01T00:00:00Z" };
        static const Float64 numbers[] = { 0.0, 0.5, 0.1, 1.0, 1.5, 3.0, 9007199254740992.0, 9007199254740994.0, 9223372036854775808.0, 18446744073709549568.0, 18446744073709551616.0, 1.0e300, 1.0e-19, 1.0e-300, 1.0842021724855044e-19, 0.3333333333333333 };
        static const UInt8 bigEndianTypes[] = { GUCEF_DATATYPE_BE_INT32, GUCEF_DATATYPE_BE_UINT64, GUCEF_DATATYPE_BE_FLOAT64 };
        CSimulatedRandom random;
        random.Seed( 5 );
        for ( UInt32 round=0; round<4; ++round )
        {
            GUCEF::vector< CORE::CVariant > keys;
            while ( keys.size() < 200 )
            {
                const UInt32 way = random.GetBelow( 8 );
                CORE::CVariant key;
                if ( way < 5 )
                {
                    // whatever a type makes of a text, most often the types of numbers
                    const UInt8 type = (UInt8) ( way < 4 ? 50 + random.GetBelow( 34 ) : random.GetBelow( 90 ) );
                    if ( !key.SetFromString( type, CORE::CString( texts[ random.GetBelow( sizeof( texts ) / sizeof( texts[ 0 ] ) ) ] ) ) )
                        continue;
                }
                else
                if ( 5 == way )
                {
                    const Float64 number = numbers[ random.GetBelow( sizeof( numbers ) / sizeof( numbers[ 0 ] ) ) ];
                    key = 0 == random.GetBelow( 2 ) ? CORE::CVariant( number ) : ( number < 1.0e30 ? CORE::CVariant( (Float32) number ) : CORE::CVariant( -number ) );
                }
                else
                if ( 6 == way )
                {
                    const Int64 number = (Int64) ( ( (UInt64) random.GetNext() << 32 | random.GetNext() ) >> random.GetBelow( 64 ) );
                    key = 0 == random.GetBelow( 2 ) ? CORE::CVariant( number ) : CORE::CVariant( (UInt64) number );
                }
                else
                {
                    UInt8 bytes[ 8 ];
                    for ( UInt32 i=0; i<8; ++i )
                        bytes[ i ] = (UInt8) ( i < 6 ? 0 : random.GetBelow( 3 ) );
                    const UInt8 type = bigEndianTypes[ random.GetBelow( 3 ) ];
                    REQUIRE_TRUE( key.Set( GUCEF_DATATYPE_BE_INT32 == type ? &bytes[ 4 ] : bytes, GUCEF_DATATYPE_BE_INT32 == type ? 4 : 8, type ) );
                }
                if ( DRN::CDRNGridKeyOrder::IsUsable( key ) )
                    keys.push_back( key );
            }
            const DRN::CDRNGridKeyOrder isBefore = DRN::CDRNGridKeyOrder();
            const size_t count = keys.size();
            GUCEF::vector< UInt8 > before( count * count );
            for ( size_t a=0; a<count; ++a )
                for ( size_t b=0; b<count; ++b )
                    before[ a * count + b ] = isBefore( keys[ a ], keys[ b ] ) ? 1 : 0;
            UInt32 wrong = 0;
            for ( size_t a=0; a<count; ++a )
            {
                wrong += before[ a * count + a ];
                for ( size_t b=0; b<count; ++b )
                {
                    const bool isAB = 0 != before[ a * count + b ];
                    const bool isSameAB = !isAB && 0 == before[ b * count + a ];
                    if ( isAB && 0 != before[ b * count + a ] )
                        ++wrong;
                    // text and numbers, booleans and numbers are never the same, and neither are two texts
                    if ( isSameAB && ( keys[ a ].IsBoolean() != keys[ b ].IsBoolean() || ( keys[ a ].IsString() && !keys[ a ].IsBoolean() && !( keys[ a ].AsString() == keys[ b ].AsString() ) ) ) )
                        ++wrong;
                    for ( size_t c=0; c<count && ( isAB || isSameAB ); ++c )
                    {
                        const bool isBC = 0 != before[ b * count + c ];
                        const bool isSameBC = !isBC && 0 == before[ c * count + b ];
                        if ( ( isAB && ( isBC || isSameBC ) && 0 == before[ a * count + c ] ) || ( isSameAB && isBC && 0 == before[ a * count + c ] ) ||
                             ( isSameAB && isSameBC && ( 0 != before[ a * count + c ] || 0 != before[ c * count + a ] ) ) )
                            ++wrong;
                    }
                }
            }
            ASSERT_TRUE( 0 == wrong );
        }

        // in this order; those of one line are one key
        static const char* const lines[][ 3 ] = { { "-3/2", "f-1.5", "d-1.50" }, { "f-0.5", "-2/4", "d-0.5" }, { "0", "0/7", "d0.00" }, { "f1.0e-300", "f1.0e-300", "f1.0e-300" }, { "f1.0842021724855044e-19", "f1.0842021724855044e-19", "f1.0842021724855044e-19" },
                                                  { "1/9223372036854775807", "1/9223372036854775807", "1/9223372036854775807" }, { "d0.1", "1/10", "d0.10" }, { "f0.1", "f0.1", "f0.1" }, { "f0.5", "1/2", "d0.500" }, { "5", "f5", "t5" }, { "9007199254740992", "f9007199254740992", "t9007199254740992" },
                                                  { "9007199254740993", "9007199254740993/1", "d9007199254740993" }, { "9223372036854775807", "t9223372036854775807", "9223372036854775807/1" }, { "f9223372036854775808", "f9223372036854775808", "f9223372036854775808" } };
        GUCEF::vector< CORE::CVariant > ordered;
        for ( UInt32 line=0; line<sizeof( lines ) / sizeof( lines[ 0 ] ); ++line )
        {
            for ( UInt32 i=0; i<3; ++i )
            {
                const CORE::CString text( lines[ line ][ i ] );
                const char kind = text[ 0 ];
                const CORE::CString number = 'f' == kind || 'd' == kind || 't' == kind ? CORE::CString( lines[ line ][ i ] + 1 ) : text;
                CORE::CVariant key;
                if ( 'f' == kind )
                    key = CORE::CVariant( CORE::StringToDouble( number ) );
                else
                    REQUIRE_TRUE( key.SetFromString( 'd' == kind ? GUCEF_DATATYPE_INT64_UINT8_DECIMAL : ( 't' == kind ? GUCEF_DATATYPE_TIMESTAMP_IN_MS_SINCE_UNIX_EPOCH : ( number.HasSubstr( "/", true ) >= 0 ? GUCEF_DATATYPE_INT64T2_FRACTION : GUCEF_DATATYPE_INT64 ) ), number ) );
                ordered.push_back( key );
            }
        }
        const DRN::CDRNGridKeyOrder isBefore = DRN::CDRNGridKeyOrder();
        for ( UInt32 a=0; a<ordered.size(); ++a )
            for ( UInt32 b=0; b<ordered.size(); ++b )
                if ( isBefore( ordered[ a ], ordered[ b ] ) != ( a / 3 < b / 3 ) )
                {
                    GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "Key order: " << lines[ a / 3 ][ a % 3 ] << " and " << lines[ b / 3 ][ b % 3 ] );
                    ASSERT_TRUE( false );
                }

        // what has no value has no place in it
        const Float64 infinite = GUCEF_FLOAT64MAX * 10.0;
        ASSERT_TRUE( DRN::CDRNGridKeyOrder::IsUsable( CORE::CVariant( infinite ) ) && !DRN::CDRNGridKeyOrder::IsUsable( CORE::CVariant( infinite - infinite ) ) );
        const Int64 noValue[ 2 ] = { 1, 0 };
        CORE::CVariant fraction;
        REQUIRE_TRUE( fraction.Set( noValue, sizeof( noValue ), GUCEF_DATATYPE_INT64T2_FRACTION ) );
        ASSERT_TRUE( fraction.IsFraction() && !DRN::CDRNGridKeyOrder::IsUsable( fraction ) );
        // as a value it is one like any other in a grid of any type, and none of a number
        DRN::CIDRNGridStorePtr anyStore = MakeStore( MakePlan( CORE::DATATABLE_TYPE_UNSUPPORTED, 4, 1 ), 4 );
        bool isChange = false;
        ASSERT_TRUE( anyStore->SetOtherValue( 1, fraction, 1, isChange ) && isChange && anyStore->SetOtherValue( 1, fraction, 1, isChange ) && !isChange );
        ASSERT_TRUE( anyStore->SetOtherValue( 1, CORE::CVariant( CORE::TInt64Fraction( 1, 1000000000000000000LL ) ), 1, isChange ) && isChange );
        ASSERT_TRUE( anyStore->SetOtherValue( 1, CORE::CVariant( CORE::TInt64Fraction( 1, 1000000000000000001LL ) ), 1, isChange ) && isChange );
        ASSERT_TRUE( !MakeStore( MakePlan( CORE::DATATABLE_TYPE_FLOAT64, 4, 1 ), 4 )->SetOtherValue( 1, fraction, 1, isChange ) );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "A store says beforehand which values it takes" )
    try
    {
        CSimulatedRandom random;
        random.Seed( 11 );
        for ( UInt32 t=0; t<AllTypesCount; ++t )
        {
            DRN::CIDRNGridStorePtr store = MakeStore( MakePlan( AllTypes[ t ], 4, 1 ), 4 );
            UInt32 counts[ 2 ] = { 0, 0 };
            for ( UInt32 n=0; n<2000; ++n )
            {
                const CORE::CVariant value = MakeValue( AllTypes[ random.GetBelow( AllTypesCount ) ], random );
                const UInt32 revision = store->GetRevision( 1 );
                const bool isHeld = store->CanHold( value );
                ASSERT_TRUE( revision == store->GetRevision( 1 ) );
                bool isChange = false;
                ASSERT_TRUE( isHeld == store->SetOtherValue( 1, value, 1, isChange ) );
                ++counts[ isHeld ? 1 : 0 ];
            }
            ASSERT_TRUE( counts[ 1 ] > 0 && ( counts[ 0 ] > 0 || 0 == t || CORE::DATATABLE_TYPE_UTF8 == AllTypes[ t ] ) );
        }
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Removed and hidden keys: a delta names no more than a number of them, and all arrive" )
    try
    {
        static const UInt32 Keys = 3000;
        for ( UInt32 n=0; n<12; ++n )
        {
            const bool isRanked = 0 != n % 2;       // by weight and in a group of more keys than a delta names
            const bool isHidden = 0 != ( n / 2 ) % 2;
            const UInt32 way = n / 4;               // unreliable deltas, reliable ones, the whole state
            DRN::CDRNGridPlan plan = MakePlan( CORE::DATATABLE_TYPE_INT32, Keys, 1 );
            plan.m_relevance = isHidden;
            DRN::CIDRNGridStorePtr store = MakeStore( plan, Keys );
            DRN::CIDRNGridStorePtr replica = MakeStore( plan, Keys );
            for ( UInt32 i=0; i<Keys; ++i )
            {
                DRN::CDRNGridKeySettings settings;
                settings.m_reliable = 1 == way;
                if ( isRanked )
                {
                    settings.m_weight = (Float32) ( 1 + i % 3 );
                    settings.m_group = i >= 1000 && i < 2000 ? 5 : 0;
                }
                store->SetKeySettings( i, settings );
                replica->SetKeySettings( i, settings );
                store->SetValue( i, CORE::CVariant( (Int32) i ), 1 );
                replica->SetValue( i, CORE::CVariant( (Int32) i ), 1 );
            }
            const UInt32 subscriber = store->AddSubscriber( DRN::DRN_GRIDFORMAT_RUNS );
            store->MarkAllSent( subscriber );
            TKeyVector gone;
            for ( UInt32 i=0; i<Keys; ++i )
                if ( 0 != i % 700 )
                    gone.push_back( i );
            if ( isHidden )
                store->SetRelevance( subscriber, gone, DRN::TDRNRelevanceVector( gone.size(), 0.0f ) );
            else
                for ( UInt32 i=0; i<gone.size(); ++i )
                    store->RemoveValue( gone[ i ], 1 );
            store->BeginUpdate();
            store->SetBudget( subscriber, 100000 );
            const bool isBare = isHidden || 0 == way;
            CORE::CDynamicBuffer body;
            TKeyVector changed;
            UInt32 sequence = 1;
            UInt32 position = 0;
            UInt32 deltas = 0;
            while ( 2 == way ? DRN::DRN_INVALID_INDEX != position : store->HasChanges( subscriber, 1 == way ) )
            {
                REQUIRE_TRUE( ++deltas < 40 );
                DRN::CDRNWireWriter writer( body );
                const UInt32 count = 2 == way ? store->WriteState( subscriber, 1000, position, 1000, writer ) : store->WriteChanges( subscriber, 1000, sequence, 1 == way, 1000, writer );
                ASSERT_TRUE( count > 0 && ( !isBare || 2 == way || count <= DRN::CDRNGridRunCodec::MaxKeysWithoutContent + Keys - gone.size() ) );
                REQUIRE_TRUE( Read( replica, body, writer.GetOffset(), DRN::DRN_GRIDFORMAT_RUNS, sequence, 0 != way, changed ) );
                sequence += 2 == way ? 0 : 1;
            }
            ASSERT_TRUE( !isBare || deltas >= gone.size() / DRN::CDRNGridRunCodec::MaxKeysWithoutContent );
            for ( UInt32 i=0; i<Keys; ++i )
                ASSERT_TRUE( ( 0 == i % 700 ) == replica->HasValue( i ) && ( isHidden && 0 != i % 700 ) == replica->IsNotVisible( i ) );

            // one key more than a delta may name
            for ( UInt32 more=0; more<2; ++more )
            {
                DRN::CDRNWireWriter writer( body );
                UInt32 end = 0;
                DRN::CDRNGridRunCodec::WriteRun( writer, end, 0, 100, DRN::DRN_GRIDRUN_NOT_VISIBLE );
                DRN::CDRNGridRunCodec::WriteRun( writer, end, 200, DRN::CDRNGridRunCodec::MaxKeysWithoutContent - 100 + more, isBare ? DRN::DRN_GRIDRUN_REMOVED : DRN::DRN_GRIDRUN_NOT_VISIBLE );
                ASSERT_TRUE( ( 0 == more ) == Read( replica, body, writer.GetOffset(), DRN::DRN_GRIDFORMAT_RUNS, 1000 + more, false, changed ) );
                ASSERT_TRUE( changed.size() <= DRN::CDRNGridRunCodec::MaxKeysWithoutContent );
            }
        }
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Sequences that are aged: those of the keys that no delta set in between are forgotten" )
    try
    {
        DRN::CIDRNGridStorePtr replica = MakeStore( MakePlan( CORE::DATATABLE_TYPE_INT32, 4, 1 ), 4 );
        for ( UInt32 i=0; i<3; ++i )
            replica->SetSequence( i, 10 + i );
        replica->AgeSequences();
        UInt32 sequence = 0;
        for ( UInt32 i=0; i<3; ++i )
            ASSERT_TRUE( replica->GetSequence( i, sequence ) && 10 + i == sequence );
        replica->SetSequence( 1, 20 );
        replica->AgeSequences();
        ASSERT_TRUE( !replica->GetSequence( 0, sequence ) && !replica->GetSequence( 2, sequence ) && replica->GetSequence( 1, sequence ) && 20 == sequence );
        replica->BeginState();
        ASSERT_TRUE( !replica->GetSequence( 1, sequence ) );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Subscribers with the same changes get the bytes each would get alone" )
    try
    {
        for ( UInt32 n=0; n<12; ++n )
        {
            static const UInt32 Keys = 700;
            CSimulatedRandom random;
            random.Seed( 31 + n );
            const DRN::TDRNGridFormat format = 0 == n % 2 ? DRN::DRN_GRIDFORMAT_VALUES : DRN::DRN_GRIDFORMAT_RUNS;
            DRN::CDRNGridPlan plan = MakePlan( n < 6 ? CORE::DATATABLE_TYPE_UNSUPPORTED : CORE::DATATABLE_TYPE_FLOAT32, Keys, 3 );
            DRN::CIDRNGridStorePtr shared = MakeStore( plan, Keys );
            DRN::CIDRNGridStorePtr alone[ 3 ];
            UInt32 subscribers[ 3 ];
            for ( UInt32 s=0; s<3; ++s )
            {
                alone[ s ] = MakeStore( plan, Keys );
                alone[ s ]->AddSubscriber( format );
                subscribers[ s ] = shared->AddSubscriber( format );
            }
            CORE::CDynamicBuffer body;
            CORE::CDynamicBuffer other;
            UInt32 sequence = 0;
            for ( UInt32 tick=0; tick<150; ++tick )
            {
                const UInt32 writes = random.GetNext() % 400;
                for ( UInt32 i=0; i<writes; ++i )
                {
                    const UInt32 key = random.GetNext() % Keys;
                    const bool isRemoval = 0 == random.GetNext() % 30;
                    const CORE::CVariant value( (Float32) random.GetNext() );
                    for ( UInt32 s=0; s<4; ++s )
                    {
                        DRN::CIDRNGridStorePtr& store = s < 3 ? alone[ s ] : shared;
                        if ( isRemoval )
                            store->RemoveValue( key, 1 );
                        else
                            store->SetValue( key, value, 1 );
                    }
                }
                const UInt64 budget = 0 == n % 3 ? DRN::DRN_UNLIMITED : 2000;
                for ( UInt32 s=0; s<3; ++s )
                {
                    shared->SetBudget( subscribers[ s ], budget );
                    alone[ s ]->SetBudget( 0, budget );
                    for ( UInt32 d=0; d<3; ++d )
                    {
                        const bool reliable = false;
                        const UInt64 now = ( tick + 1 ) * TickUs;
                        DRN::CDRNWireWriter writer( body );
                        DRN::CDRNWireWriter otherWriter( other );
                        const UInt32 count = shared->WriteChanges( subscribers[ s ], now, ++sequence, reliable, 1000, writer );
                        const UInt32 otherCount = alone[ s ]->WriteChanges( 0, now, sequence, reliable, 1000, otherWriter );
                        REQUIRE_TRUE( count == otherCount && writer.GetOffset() == otherWriter.GetOffset() );
                        REQUIRE_TRUE( 0 == writer.GetOffset() || 0 == memcmp( body.GetConstBufferPtr(), other.GetConstBufferPtr(), writer.GetOffset() ) );
                        const bool arrived = 0 != random.GetNext() % 40;
                        shared->OnDelta( subscribers[ s ], sequence, arrived );
                        alone[ s ]->OnDelta( 0, sequence, arrived );
                    }
                }
            }
            // each of them lost another key: as many keys, not the same ones
            for ( UInt32 round=0; round<50; ++round )
                for ( UInt32 s=0; s<3; ++s )
                {
                    shared->SetBudget( subscribers[ s ], DRN::DRN_UNLIMITED );
                    alone[ s ]->SetBudget( 0, DRN::DRN_UNLIMITED );
                    DRN::CDRNWireWriter writer( body );
                    DRN::CDRNWireWriter otherWriter( other );
                    ++sequence;
                    shared->WriteChanges( subscribers[ s ], 1000 * TickUs, sequence, false, 1000, writer );
                    alone[ s ]->WriteChanges( 0, 1000 * TickUs, sequence, false, 1000, otherWriter );
                    shared->OnDelta( subscribers[ s ], sequence, true );
                    alone[ s ]->OnDelta( 0, sequence, true );
                }
            const UInt32 firstSequence = sequence + 1;
            for ( UInt32 key=0; key<3; ++key )
            {
                shared->SetValue( key, CORE::CVariant( (Float32) ( key + 0.5f ) ), 1 );
                for ( UInt32 s=0; s<3; ++s )
                {
                    alone[ s ]->SetValue( key, CORE::CVariant( (Float32) ( key + 0.5f ) ), 1 );
                    DRN::CDRNWireWriter writer( body );
                    ++sequence;
                    REQUIRE_TRUE( 1 == shared->WriteChanges( subscribers[ s ], 1001 * TickUs, sequence, false, 1000, writer ) );
                    DRN::CDRNWireWriter otherWriter( other );
                    REQUIRE_TRUE( 1 == alone[ s ]->WriteChanges( 0, 1001 * TickUs, sequence, false, 1000, otherWriter ) );
                }
            }
            for ( UInt32 i=0; i<9; ++i )
            {
                shared->OnDelta( subscribers[ i % 3 ], firstSequence + i, i / 3 != i % 3 );
                alone[ i % 3 ]->OnDelta( 0, firstSequence + i, i / 3 != i % 3 );
            }
            for ( UInt32 s=0; s<3; ++s )
            {
                DRN::CDRNWireWriter writer( body );
                DRN::CDRNWireWriter otherWriter( other );
                ++sequence;
                REQUIRE_TRUE( 1 == shared->WriteChanges( subscribers[ s ], 1002 * TickUs, sequence, false, 1000, writer ) );
                REQUIRE_TRUE( 1 == alone[ s ]->WriteChanges( 0, 1002 * TickUs, sequence, false, 1000, otherWriter ) );
                REQUIRE_TRUE( writer.GetOffset() == otherWriter.GetOffset() && 0 == memcmp( body.GetConstBufferPtr(), other.GetConstBufferPtr(), writer.GetOffset() ) );
            }
        }
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Writing, encoding, losing and reading numbers does not allocate once warm" )
    try
    {
        UInt32 allocations = 0;
        for ( UInt32 n=0; n<12; ++n )
        {
            static const UInt32 Keys = 1000;
            static const UInt32 Subscribers = 4;
            DRN::TDRNGridFormat format = 0 == n % 2 ? DRN::DRN_GRIDFORMAT_VALUES : DRN::DRN_GRIDFORMAT_RUNS;
            DRN::CDRNGridPlan plan = MakePlan( n < 4 ? CORE::DATATABLE_TYPE_UNSUPPORTED : CORE::DATATABLE_TYPE_FLOAT32, Keys, Subscribers );
            plan.m_relevance = 0 != ( n / 2 ) % 2;
            if ( n >= 8 )
                plan.m_quantisation.floatPrecision = 2;
            DRN::CIDRNGridStorePtr store = MakeStore( plan, Keys );
            DRN::CIDRNGridStorePtr replica = MakeStore( plan, Keys );
            for ( UInt32 s=0; s<Subscribers; ++s )
                store->AddSubscriber( format );
            CORE::CDynamicBuffer body;
            TKeyVector changed;
            TKeyVector asked( 1, 0 );
            DRN::TDRNRelevanceVector relevance( 1, 0.0f );
            UInt32 sequence = 0;
            for ( UInt32 round=0; round<2; ++round )
            {
                if ( 1 == round )
                    StartAllocationCounting();
                for ( UInt32 tick=0; tick<300; ++tick )
                {
                    UInt32 step = 1 + ( tick / 3 ) % 5;
                    for ( UInt32 i=tick%step; i<Keys; i+=step )
                        store->SetValue( i, CORE::CVariant( (Float32) ( tick + i ) ), 1 );
                    if ( 100 == tick )
                        store->RemoveSubscriber( 2 );
                    if ( 101 == tick )
                        store->AddSubscriber( format );
                    asked[ 0 ] = tick;
                    relevance[ 0 ] = (Float32) ( tick % 3 );
                    for ( UInt32 s=0; s<Subscribers; ++s )
                    {
                        store->SetRelevance( s, asked, relevance );
                        for ( UInt32 d=0; d<4; ++d )
                        {
                            DRN::CDRNWireWriter writer( body );
                            if ( 0 == store->WriteChanges( s, ( round * 300 + tick ) * TickUs, ++sequence, false, 1200, writer ) )
                                continue;
                            changed.clear();
                            DRN::CDRNWireReader reader( body.GetConstBufferPtr(), writer.GetOffset() );
                            replica->ReadChanges( reader, format, sequence, false, DRN::DRN_GRIDREVISIONS_NONE, 1, changed );
                            store->OnDelta( s, sequence, 0 != sequence % 7 );
                        }
                    }
                }
            }
            allocations += StopAllocationCounting();
        }
        if ( IsAllocationCountingAvailable() )
        {
            ASSERT_TRUE( 0 == allocations );
            if ( 0 != allocations )
                GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "Grid stores: " << allocations << " allocations\n" << GetCountedAllocationStacks() );
        }
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_SKIP_IF( !IsAllocationCountingAvailable(), GetAllocationCountingUnavailableReason() );
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_PERF_TESTCASE( "Performance: nanoseconds and bytes per changed key and subscriber of the grid stores" )
    try
    {
        static const char* const names[] = { "variant, format values", "variant, format runs", "typed, format values", "typed, format runs", "typed and quantised, runs" };
        static const UInt32 keyCounts[] = { 1000, 10000 };
        static const UInt32 subscriberCounts[] = { 1, 16, 100 };
        static const UInt32 percents[] = { 1, 10, 100 };
        static const UInt32 Rounds = 5;
        for ( UInt32 n=0; n<18; ++n )
        {
            UInt32 keys = keyCounts[ n / 9 ];
            UInt32 subscribers = subscriberCounts[ ( n / 3 ) % 3 ];
            UInt32 changedCount = keys * percents[ n % 3 ] / 100;
            UInt32 ticks = 2000000 / ( changedCount * subscribers + 2000 ) + 5;
            GUCEF::vector< Float64 > times[ 5 ];
            Float64 bytes[ 5 ] = { 0.0, 0.0, 0.0, 0.0, 0.0 };
            for ( UInt32 round=0; round<Rounds; ++round )
            {
                for ( UInt32 v=0; v<5; ++v )
                {
                    DRN::CDRNGridPlan plan = MakePlan( v < 2 ? CORE::DATATABLE_TYPE_UNSUPPORTED : CORE::DATATABLE_TYPE_FLOAT32, keys, subscribers );
                    if ( 4 == v )
                        plan.m_quantisation.floatPrecision = 2;
                    DRN::TDRNGridFormat format = 0 == v || 2 == v ? DRN::DRN_GRIDFORMAT_VALUES : DRN::DRN_GRIDFORMAT_RUNS;
                    CGridCost cost = MeasureGrid( MakeStore( plan, keys ), format, keys, subscribers, changedCount, ticks );
                    times[ v ].push_back( cost.nanoseconds );
                    bytes[ v ] = cost.bytes;
                }
            }
            for ( UInt32 v=0; v<5; ++v )
                GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "Grid store, " << keys << " keys, " << subscribers << " subscribers, " << percents[ n % 3 ] << " % changed, " << names[ v ] << ": "
                                                  << GetMedian( times[ v ] ) << " ns, " << bytes[ v ] << " bytes" );
            // runs next to each other cost what their values cost
            if ( 2 == n % 3 )
                ASSERT_TRUE( bytes[ 3 ] < 4.05 );
            // for many subscribers they are copied and not encoded
            if ( 8 == n % 9 && !IsSanitizerBuild() )
                ASSERT_TRUE( GetMedian( times[ 3 ] ) * 2.0 < GetMedian( times[ 1 ] ) );
        }

        // with one change the time does not follow the number of keys
        Float64 small = MeasureGrid( MakeStore( MakePlan( CORE::DATATABLE_TYPE_FLOAT32, 1000, 100 ), 1000 ), DRN::DRN_GRIDFORMAT_RUNS, 1000, 100, 1, 5000 ).nanoseconds;
        Float64 large = MeasureGrid( MakeStore( MakePlan( CORE::DATATABLE_TYPE_FLOAT32, 100000, 100 ), 100000 ), DRN::DRN_GRIDFORMAT_RUNS, 100000, 100, 1, 5000 ).nanoseconds;
        GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "Grid store, one change per tick for 100 subscribers: " << small << " ns per subscriber with 1000 keys, " << large << " ns with 100000 keys" );
        ASSERT_TRUE( IsSanitizerBuild() || large < small * 8.0 );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/
