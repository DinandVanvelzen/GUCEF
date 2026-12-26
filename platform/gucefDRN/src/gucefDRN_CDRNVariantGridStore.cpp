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

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_DRN_DRNPROTOCOL_H
#include "gucefDRN_DRNProtocol.h"
#define GUCEF_DRN_DRNPROTOCOL_H
#endif /* GUCEF_DRN_DRNPROTOCOL_H ? */

#include "gucefDRN_CDRNVariantGridStore.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace DRN {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

enum
{
    BucketCount         = 1024      ,   /**< of the exponent and the first two bits of the fraction of a rank */
    MaxKeysPerBody      = 0xFFFF    ,   /**< in the format DRN_GRIDFORMAT_VALUES, whose count has 16 bits */
    MaxWrittenBodies    = 256       ,
    MinWrittenBodies    = 8         ,
    MostKeyBytes        = 40        ,   /**< of a value of a type of its own with everything that goes with it */
    MaxDeltasOnTheirWay = 4096      ,   /**< to one subscriber */
    MaxRunsPerKey       = 8         ,   /**< of the deltas on their way to one subscriber */
    MaxTimeouts         = 8             /**< a delta is on its way for that many timeouts at most */
};

/** The smallest weight: also a key that hardly counts comes at some time */
static const Float32 MinWeight = 0.000001f;

/** A key that was sent just now has an age as well, so that its weight counts */
static const Float32 MinAge = 1000.0f;

static const UInt64 NoLimit = GUCEF_UINT64MAX;

/*-------------------------------------------------------------------------*/

static inline UInt32
VarSize( UInt32 value )
{GUCEF_TRACE;

    return value < 0x80 ? 1 : ( value < 0x4000 ? 2 : ( value < 0x200000 ? 3 : ( value < 0x10000000 ? 4 : 5 ) ) );
}

/*-------------------------------------------------------------------------*/

static inline UInt8*
PutVar( UInt8* dest, UInt32 value )
{GUCEF_TRACE;

    while ( value >= 0x80 )
    {
        *dest++ = (UInt8) ( value | 0x80 );
        value >>= 7;
    }
    *dest++ = (UInt8) value;
    return dest;
}

/*-------------------------------------------------------------------------*/

CDRNVariantGridStore::CEncoded::CEncoded( void )
    : size( STATE_NONE )
{GUCEF_TRACE;

    memset( bytes, 0, sizeof( bytes ) );
}

/*-------------------------------------------------------------------------*/

CDRNVariantGridStore::CRun::CRun( UInt32 firstIndex, UInt32 runLength, TDRNGridRunKind runKind )
    : first( firstIndex )
    , length( runLength )
    , kind( runKind )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CDRNVariantGridStore::CRankedKeys::CRankedKeys( UInt32 firstIndex, UInt32 keyCount, UInt32 rankBucket, bool group )
    : first( firstIndex )
    , length( keyCount )
    , bucket( rankBucket )
    , isGroup( group )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CDRNVariantGridStore::CDeltaOnItsWay::CDeltaOnItsWay( void )
    : sequence( 0 )
    , ticket( 0 )
    , runCount( 0 )
    , time( 0 )
    , isSettled( false )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CDRNVariantGridStore::CWrittenBody::CWrittenBody( void )
    : format( DRN_GRIDFORMAT_VALUES )
    , reliable( false )
    , isAll( false )
    , maxBytes( 0 )
    , count( 0 )
    , size( 0 )
    , changes()
    , runs()
    , bytes()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CDRNVariantGridStore::CSubscriber::CSubscriber( void )
    : used( false )
    , started( false )
    , format( DRN_GRIDFORMAT_VALUES )
    , hidden()
    , relevance()
    , tickets()
    , ticket( 0 )
    , times( TimeCount, 0 )
    , deltas( 16 )
    , firstDelta( 0 )
    , deltaCount( 0 )
    , runs( 64 )
    , firstRun( 0 )
    , runCount( 0 )
    , budget( 0 )
    , progressTime( 0 )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

void
CDRNVariantGridStore::CSubscriber::Reset( TDRNGridFormat subscriberFormat )
{GUCEF_TRACE;

    used = true;
    started = false;
    format = subscriberFormat;
    changes[ 0 ].RemoveAll();
    changes[ 1 ].RemoveAll();
    hidden.RemoveAll();
    for ( size_t i=0; i<relevance.size(); ++i )
        relevance[ i ] = 1.0f;
    for ( size_t i=0; i<tickets.size(); ++i )
        tickets[ i ] = 0;
    ticket = 0;
    firstDelta = 0;
    deltaCount = 0;
    firstRun = 0;
    runCount = 0;
    budget = 0;
    progressTime = 0;
}

/*-------------------------------------------------------------------------*/

void
CDRNVariantGridStore::CSubscriber::Resize( UInt32 keyCount, UInt32 capacity, bool withRelevance )
{GUCEF_TRACE;

    for ( UInt32 i=0; i<2; ++i )
    {
        changes[ i ].Reserve( capacity );
        changes[ i ].Resize( keyCount );
    }
    tickets.reserve( capacity );
    tickets.resize( keyCount, 0 );
    if ( withRelevance )
    {
        hidden.Reserve( capacity );
        hidden.Resize( keyCount );
        relevance.reserve( capacity );
        relevance.resize( keyCount, 1.0f );
    }
}

/*-------------------------------------------------------------------------*/

Float32
CDRNVariantGridStore::CSubscriber::GetAge( UInt64 now, UInt32 sentTicket ) const
{GUCEF_TRACE;

    UInt32 distance = ticket - sentTicket;
    UInt32 known = distance < TimeCount ? distance : TimeCount - 1;
    UInt64 time = times[ ( ticket - known ) % TimeCount ];
    Float32 age = now > time ? (Float32) ( now - time ) : 0.0f;
    if ( known < distance )
        age = ( age + 1.0f ) * ( (Float32) distance / (Float32) known );
    return age + MinAge;
}

/*-------------------------------------------------------------------------*/

void
CDRNVariantGridStore::CSubscriber::AddDelta( UInt32 sequence, UInt64 now, const TRunVector& sentRuns )
{GUCEF_TRACE;

    if ( deltaCount == deltas.size() )
    {
        GUCEF::vector< CDeltaOnItsWay > larger( deltas.size() * 2 );
        for ( UInt32 i=0; i<deltaCount; ++i )
            larger[ i ] = deltas[ ( firstDelta + i ) % deltas.size() ];
        deltas.swap( larger );
        firstDelta = 0;
    }
    if ( runCount + sentRuns.size() > runs.size() )
    {
        size_t size = runs.size();
        while ( runCount + sentRuns.size() > size )
            size *= 2;
        TRunVector larger( size );
        for ( UInt32 i=0; i<runCount; ++i )
            larger[ i ] = runs[ ( firstRun + i ) % runs.size() ];
        runs.swap( larger );
        firstRun = 0;
    }

    CDeltaOnItsWay& delta = deltas[ ( firstDelta + deltaCount ) % deltas.size() ];
    delta.sequence = sequence;
    delta.ticket = ticket;
    delta.runCount = (UInt32) sentRuns.size();
    delta.time = now;
    delta.isSettled = false;
    ++deltaCount;
    size_t position = ( firstRun + runCount ) % runs.size();
    for ( size_t i=0; i<sentRuns.size(); ++i )
    {
        runs[ position ] = sentRuns[ i ];
        if ( ++position == runs.size() )
            position = 0;
    }
    runCount += (UInt32) sentRuns.size();
}

/*-------------------------------------------------------------------------*/

void
CDRNVariantGridStore::CSubscriber::DropSettled( void )
{GUCEF_TRACE;

    while ( deltaCount > 0 && deltas[ firstDelta ].isSettled )
    {
        UInt32 dropped = deltas[ firstDelta ].runCount;
        firstRun = ( firstRun + dropped ) % (UInt32) runs.size();
        runCount -= dropped;
        firstDelta = ( firstDelta + 1 ) % (UInt32) deltas.size();
        --deltaCount;
    }
}

/*-------------------------------------------------------------------------*/

CDRNVariantGridStore::CDRNVariantGridStore( const CDRNGridPlan& plan )
    : CIDRNGridStore()
    , m_plan( plan )
    , m_scratch()
    , m_readType( plan.m_valueType )
    , m_hasRefusedValue( false )
    , m_values()
    , m_revisions()
    , m_writers()
    , m_rxSequences()
    , m_rxSequenceValid()
    , m_rxSequenceNew()
    , m_written()
    , m_present()
    , m_notVisible()
    , m_reliable()
    , m_quantisations()
    , m_weights()
    , m_groups()
    , m_unknown()
    , m_refused()
    , m_keyLimit( DRN_INVALID_INDEX )
    , m_hasUpdates( false )
    , m_subscribers()
    , m_isTyped( CDRNGridRunCodec::IsTypeKnown( plan.m_valueType ) )
    , m_largeValues()
    , m_freeLargeValues()
    , m_encodeBuffer()
    , m_bodies()
    , m_bodyCount( 0 )
    , m_nextBody( 0 )
    , m_packed( GUCEF_NULL )
    , m_packedSize( 0 )
    , m_selected()
    , m_selectedEnd( 0 )
    , m_runs()
    , m_ranked()
    , m_order()
    , m_orderPosition( 0 )
    , m_orderIsByIndex( false )
    , m_orderSubscriber( DRN_INVALID_INDEX )
    , m_orderReliable( false )
    , m_orderTime( 0 )
    , m_bucketStarts( BucketCount, 0 )
{GUCEF_TRACE;

    m_revisions.reserve( plan.m_capacity );
    m_writers.reserve( plan.m_capacity );
    m_rxSequences.reserve( plan.m_capacity );
    m_quantisations.reserve( plan.m_capacity );
    m_bodyWriters[ 0 ] = DRN_INVALID_INDEX;
    m_bodyWriters[ 1 ] = DRN_INVALID_INDEX;
    m_bodiesOfWriter[ 0 ] = 0;
    m_bodiesOfWriter[ 1 ] = 0;
    m_subscribers.reserve( plan.m_maxSubscribers );
}

/*-------------------------------------------------------------------------*/

CDRNVariantGridStore::~CDRNVariantGridStore()
{GUCEF_TRACE;

    for ( size_t i=0; i<m_bodies.size(); ++i )
        GUCEF_DELETE m_bodies[ i ];
    m_bodies.clear();
}

/*-------------------------------------------------------------------------*/

const CDRNGridPlan&
CDRNVariantGridStore::GetPlan( void ) const
{GUCEF_TRACE;

    return m_plan;
}

/*-------------------------------------------------------------------------*/

void
CDRNVariantGridStore::SetKeyCount( UInt32 count )
{GUCEF_TRACE;

    UInt32 before = GetKeyCount();
    if ( count <= before )
        return;
    m_bodyCount = 0;
    m_revisions.resize( count, 0 );
    m_writers.resize( count, 0 );
    m_rxSequences.resize( count, 0 );
    m_quantisations.resize( count, m_plan.m_quantisation );
    if ( !m_weights.empty() )
        m_weights.resize( count, 1.0f );
    if ( !m_groups.empty() )
        m_groups.resize( count, 0 );
    m_rxSequenceValid.Resize( count );
    m_rxSequenceNew.Resize( count );
    m_written.Resize( count );
    m_present.Resize( count );
    m_notVisible.Resize( count );
    m_reliable.Resize( count );
    m_unknown.Resize( count );
    m_refused.Resize( count );
    if ( m_plan.m_reliable )
        m_reliable.AddRange( before, count - before );
    m_pending[ 0 ].Resize( count );
    m_pending[ 1 ].Resize( count );
    m_selected.Resize( count );
    for ( size_t i=0; i<m_subscribers.size(); ++i )
        m_subscribers[ i ].Resize( count, m_plan.m_capacity, m_plan.m_relevance );
    ResizeValues( count );
}

/*-------------------------------------------------------------------------*/

UInt32
CDRNVariantGridStore::GetKeyCount( void ) const
{GUCEF_TRACE;

    return (UInt32) m_revisions.size();
}

/*-------------------------------------------------------------------------*/

void
CDRNVariantGridStore::SetKeySettings( UInt32 index, const CDRNGridKeySettings& settings )
{GUCEF_TRACE;

    UInt32 keyCount = GetKeyCount();
    if ( index >= keyCount )
        return;

    if ( m_reliable.Contains( index ) != settings.m_reliable )
    {
        // what is due goes with the other deltas from here on
        UInt32 from = settings.m_reliable ? 0 : 1;
        if ( settings.m_reliable )
            m_reliable.Add( index );
        else
            m_reliable.Remove( index );
        if ( m_pending[ from ].Remove( index ) )
            m_pending[ 1 - from ].Add( index );
        for ( size_t i=0; i<m_subscribers.size(); ++i )
            if ( m_subscribers[ i ].changes[ from ].Remove( index ) )
                m_subscribers[ i ].changes[ 1 - from ].Add( index );
    }

    Float32 weight = settings.m_weight > MinWeight ? settings.m_weight : MinWeight;
    if ( m_weights.empty() && 1.0f != weight )
    {
        m_weights.reserve( m_plan.m_capacity );
        m_weights.resize( keyCount, 1.0f );
    }
    if ( !m_weights.empty() )
        m_weights[ index ] = weight;
    if ( m_groups.empty() && 0 != settings.m_group )
    {
        m_groups.reserve( m_plan.m_capacity );
        m_groups.resize( keyCount, 0 );
    }
    if ( !m_groups.empty() )
        m_groups[ index ] = settings.m_group;

    CDRNQuantisation before = m_quantisations[ index ];
    m_quantisations[ index ] = settings.m_quantisation;
    OnQuantisationSet( index, before );
    ForgetEncoded( index );
    m_orderSubscriber = DRN_INVALID_INDEX;
}

/*-------------------------------------------------------------------------*/

void
CDRNVariantGridStore::OnQuantisationSet( UInt32 /* index */, const CDRNQuantisation& /* before */ )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

void
CDRNVariantGridStore::ResizeValues( UInt32 count )
{GUCEF_TRACE;

    m_values.reserve( count > m_plan.m_capacity ? count : m_plan.m_capacity );
    m_values.resize( count );
}

/*-------------------------------------------------------------------------*/

UInt8*
CDRNVariantGridStore::GetPackedValues( UInt32& valueSize )
{GUCEF_TRACE;

    valueSize = 0;
    return GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

void
CDRNVariantGridStore::EncodeValue( UInt32 index, TDRNGridFormat format, CDRNWireWriter& writer )
{GUCEF_TRACE;

    if ( DRN_GRIDFORMAT_RUNS == format )
        CDRNGridRunCodec::WriteValue( writer, m_plan.m_valueType, m_values[ index ], m_quantisations[ index ] );
    else
        CDRNGridRunCodec::WriteVariant( writer, m_values[ index ], m_quantisations[ index ] );
}

/*-------------------------------------------------------------------------*/

bool
CDRNVariantGridStore::DecodeValue( CDRNWireReader& reader, TDRNGridFormat format, UInt32 index, bool keep, bool& removed )
{GUCEF_TRACE;

    if ( DRN_GRIDFORMAT_RUNS == format )
    {
        if ( !CDRNGridRunCodec::ReadValue( reader, m_readType, m_scratch, m_quantisations[ index ] ) )
            return false;
    }
    else
    if ( !CDRNVariantCodec::Read( reader, m_scratch, &removed ) )
        return false;
    if ( removed )
        return true;
    if ( m_isTyped && ( !m_scratch.IsInitialized() || m_scratch.IsBinary() || m_scratch.IsString() ) )
    {
        m_hasRefusedValue = true;
        return false;
    }
    if ( keep )
        m_values[ index ] = m_scratch;
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CDRNVariantGridStore::SetValue( UInt32 index, const CORE::CVariant& value, UInt32 writer )
{GUCEF_TRACE;

    if ( index >= GetKeyCount() || ( m_isTyped && ( !value.IsInitialized() || value.IsBinary() || value.IsString() ) ) )
        return false;
    m_values[ index ] = value;
    OnValueSet( index, writer );
    return true;
}

/*-------------------------------------------------------------------------*/

CDRNVariantGridStore::TPutResult
CDRNVariantGridStore::PutValue( UInt32 index, const CORE::CVariant& value )
{GUCEF_TRACE;

    if ( !CDRNVariantGridStore::CanHold( value ) )
        return PUT_REFUSED;
    if ( m_present.Contains( index ) && CDRNVariantCodec::IsSame( m_values[ index ], value ) )
        return PUT_SAME;
    m_values[ index ] = value;
    return PUT_OTHER;
}

/*-------------------------------------------------------------------------*/

bool
CDRNVariantGridStore::SetOtherValue( UInt32 index, const CORE::CVariant& value, UInt32 writer, bool& isChange )
{GUCEF_TRACE;

    isChange = false;
    if ( index >= GetKeyCount() )
        return false;
    TPutResult result = PutValue( index, value );
    if ( PUT_REFUSED == result )
        return false;
    isChange = PUT_OTHER == result || !m_present.Contains( index );
    if ( isChange )
        OnValueSet( index, writer );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CDRNVariantGridStore::CanHold( const CORE::CVariant& value ) const
{GUCEF_TRACE;

    return !m_isTyped || ( value.IsInitialized() && !value.IsBinary() && !value.IsString() );
}

/*-------------------------------------------------------------------------*/

bool
CDRNVariantGridStore::TakeValue( UInt32 index, const CORE::CVariant& value, bool isRemoved, UInt32 revision, UInt32 writer )
{GUCEF_TRACE;

    if ( index >= GetKeyCount() || ( !isRemoved && PUT_REFUSED == PutValue( index, value ) ) )
        return false;
    SetState( index, isRemoved ? DRN_GRIDRUN_REMOVED : DRN_GRIDRUN_VALUES, revision, writer );
    return true;
}

/*-------------------------------------------------------------------------*/

void
CDRNVariantGridStore::ResetKey( UInt32 index )
{GUCEF_TRACE;

    if ( index >= GetKeyCount() )
        return;
    m_revisions[ index ] = 0;
    m_writers[ index ] = 0;
    m_rxSequenceValid.Remove( index );
    m_rxSequenceNew.Remove( index );
    m_written.Remove( index );
    m_present.Remove( index );
    m_notVisible.Remove( index );
    ForgetEncoded( index );
    for ( UInt32 list=0; list<2; ++list )
    {
        m_pending[ list ].Remove( index );
        for ( size_t i=0; i<m_subscribers.size(); ++i )
            m_subscribers[ i ].changes[ list ].Remove( index );
    }
    m_orderSubscriber = DRN_INVALID_INDEX;
}

/*-------------------------------------------------------------------------*/

bool
CDRNVariantGridStore::RemoveValue( UInt32 index, UInt32 writer )
{GUCEF_TRACE;

    if ( index >= GetKeyCount() )
        return false;
    OnValueSet( index, writer );
    m_present.Remove( index );
    if ( !m_values.empty() )
        m_values[ index ].Clear();
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CDRNVariantGridStore::GetValue( UInt32 index, CORE::CVariant& value ) const
{GUCEF_TRACE;

    if ( !HasValue( index ) )
        return false;
    value = m_values[ index ];
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CDRNVariantGridStore::HasValue( UInt32 index ) const
{GUCEF_TRACE;

    return index < m_present.GetSize() && m_present.Contains( index );
}

/*-------------------------------------------------------------------------*/

bool
CDRNVariantGridStore::IsWritten( UInt32 index ) const
{GUCEF_TRACE;

    return index < m_written.GetSize() && m_written.Contains( index );
}

/*-------------------------------------------------------------------------*/

bool
CDRNVariantGridStore::IsRemoved( UInt32 index ) const
{GUCEF_TRACE;

    return index < m_written.GetSize() && m_written.Contains( index ) && !m_present.Contains( index ) && !m_notVisible.Contains( index );
}

/*-------------------------------------------------------------------------*/

bool
CDRNVariantGridStore::IsNotVisible( UInt32 index ) const
{GUCEF_TRACE;

    return index < m_notVisible.GetSize() && m_notVisible.Contains( index );
}

/*-------------------------------------------------------------------------*/

UInt32
CDRNVariantGridStore::GetRevision( UInt32 index ) const
{GUCEF_TRACE;

    return index < m_revisions.size() ? m_revisions[ index ] : 0;
}

/*-------------------------------------------------------------------------*/

UInt32
CDRNVariantGridStore::GetLastWriter( UInt32 index ) const
{GUCEF_TRACE;

    return index < m_writers.size() ? m_writers[ index ] : 0;
}

/*-------------------------------------------------------------------------*/

UInt32
CDRNVariantGridStore::AddSubscriber( TDRNGridFormat format )
{GUCEF_TRACE;

    UInt32 index = 0;
    while ( index < m_subscribers.size() && m_subscribers[ index ].used )
        ++index;
    if ( index == m_subscribers.size() )
    {
        m_subscribers.push_back( CSubscriber() );
        m_subscribers[ index ].Resize( GetKeyCount(), m_plan.m_capacity, m_plan.m_relevance );
    }
    m_subscribers[ index ].Reset( format );
    MarkAllChanged( index );
    return index;
}

/*-------------------------------------------------------------------------*/

void
CDRNVariantGridStore::RemoveSubscriber( UInt32 subscriber )
{GUCEF_TRACE;

    if ( subscriber < m_subscribers.size() )
        m_subscribers[ subscriber ].used = false;
}

/*-------------------------------------------------------------------------*/

void
CDRNVariantGridStore::MarkAllChanged( UInt32 subscriber )
{GUCEF_TRACE;

    if ( !IsSubscriber( subscriber ) )
        return;
    CSubscriber& entry = m_subscribers[ subscriber ];
    entry.changes[ 0 ].AddList( m_written, &m_reliable );
    entry.changes[ 1 ].AddList( m_written, GUCEF_NULL );
    entry.changes[ 1 ].KeepList( m_reliable );
    m_orderSubscriber = DRN_INVALID_INDEX;
}

/*-------------------------------------------------------------------------*/

void
CDRNVariantGridStore::MarkAllSent( UInt32 subscriber )
{GUCEF_TRACE;

    if ( !IsSubscriber( subscriber ) )
        return;
    m_subscribers[ subscriber ].changes[ 0 ].RemoveAll();
    m_subscribers[ subscriber ].changes[ 1 ].RemoveAll();
    m_orderSubscriber = DRN_INVALID_INDEX;
}

/*-------------------------------------------------------------------------*/

void
CDRNVariantGridStore::BeginUpdate( void )
{GUCEF_TRACE;

    m_hasUpdates = true;
    TakePendingChanges();
}

/*-------------------------------------------------------------------------*/

void
CDRNVariantGridStore::TakePendingChanges( void )
{GUCEF_TRACE;

    for ( UInt32 list=0; list<2; ++list )
    {
        if ( 0 == m_pending[ list ].GetCount() )
            continue;
        for ( size_t i=0; i<m_subscribers.size(); ++i )
        {
            CSubscriber& subscriber = m_subscribers[ i ];
            if ( subscriber.used )
                subscriber.changes[ list ].AddList( m_pending[ list ], 0 != subscriber.hidden.GetCount() ? &subscriber.hidden : GUCEF_NULL );
        }
        m_pending[ list ].RemoveAll();
        m_orderSubscriber = DRN_INVALID_INDEX;
    }
}

/*-------------------------------------------------------------------------*/

void
CDRNVariantGridStore::SetBudget( UInt32 subscriber, UInt64 budget )
{GUCEF_TRACE;

    if ( IsSubscriber( subscriber ) )
        m_subscribers[ subscriber ].budget = budget;
}

/*-------------------------------------------------------------------------*/

bool
CDRNVariantGridStore::HasBudgetForAll( const CSubscriber& subscriber, const CDRNGridChangeList& changes ) const
{GUCEF_TRACE;

    return DRN_UNLIMITED == subscriber.budget || ( m_isTyped && (UInt64) changes.GetCount() * MostKeyBytes <= subscriber.budget );
}

/*-------------------------------------------------------------------------*/

const CDRNVariantGridStore::CWrittenBody*
CDRNVariantGridStore::FindBody( const CSubscriber& subscriber, const CDRNGridChangeList& changes, bool reliable, UInt32 maxBytes )
{GUCEF_TRACE;

    if ( 0 != subscriber.hidden.GetCount() )
        return GUCEF_NULL;
    for ( UInt32 i=0; i<m_bodyCount; ++i )
    {
        const UInt32 n = ( m_nextBody + i ) % m_bodyCount;
        const CWrittenBody& body = *m_bodies[ n ];
        if ( body.changes.GetCount() == changes.GetCount() && body.maxBytes == maxBytes && body.reliable == reliable &&
             body.format == subscriber.format && body.changes.IsSame( changes ) )
        {
            m_nextBody = n + 1;
            return &body;
        }
    }
    return GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

/** With room for any body of this size, so that nothing grows while the grid is in use */
void
CDRNVariantGridStore::MakeBodies( UInt32 count, UInt32 maxBytes )
{GUCEF_TRACE;

    const UInt32 keyCount = GetKeyCount();
    while ( m_bodies.size() < count )
    {
        CWrittenBody* body = GUCEF_NEW CWrittenBody();
        m_bodies.push_back( body );
        body->changes.Reserve( keyCount );
        body->runs.reserve( maxBytes / 2 < keyCount ? maxBytes / 2 + 1 : keyCount );
        CDRNWireWriter bodyWriter( body->bytes );
        bodyWriter.Reserve( maxBytes < MaxKeysPerBody ? maxBytes : MaxKeysPerBody );
    }
}

/*-------------------------------------------------------------------------*/

CDRNVariantGridStore::CWrittenBody*
CDRNVariantGridStore::AddBody( UInt32 subscriber, UInt32 maxBytes )
{GUCEF_TRACE;

    if ( m_subscribers.size() < 2 || m_bodyCount >= MaxWrittenBodies )
        return GUCEF_NULL;
    UInt32 writer = 0;
    while ( writer < 2 && DRN_INVALID_INDEX != m_bodyWriters[ writer ] && subscriber != m_bodyWriters[ writer ] )
        ++writer;
    if ( 2 == writer )
        return GUCEF_NULL;
    if ( DRN_INVALID_INDEX == m_bodyWriters[ writer ] )
    {
        m_bodyWriters[ writer ] = subscriber;
        m_bodiesOfWriter[ writer ] = 0;
    }
    ++m_bodiesOfWriter[ writer ];
    // as many for the other subscriber
    UInt32 room = MinWrittenBodies;
    while ( room < 2 * m_bodiesOfWriter[ writer ] )
        room *= 2;
    MakeBodies( room, maxBytes );
    m_nextBody = m_bodyCount + 1;
    return m_bodies[ m_bodyCount++ ];
}

/*-------------------------------------------------------------------------*/

bool
CDRNVariantGridStore::HasChanges( UInt32 subscriber, bool reliable ) const
{GUCEF_TRACE;

    if ( !IsSubscriber( subscriber ) )
        return false;
    const CSubscriber& entry = m_subscribers[ subscriber ];
    UInt32 list = reliable ? 1 : 0;
    if ( 0 != entry.changes[ list ].GetCount() )
        return true;
    if ( m_hasUpdates || 0 == m_pending[ list ].GetCount() )
        return false;
    return 0 == entry.hidden.GetCount() || m_pending[ list ].HasOther( entry.hidden );
}

/*-------------------------------------------------------------------------*/

TDRNGridRunKind
CDRNVariantGridStore::GetKind( const CSubscriber& subscriber, UInt32 index ) const
{GUCEF_TRACE;

    if ( 0 != subscriber.hidden.GetCount() && subscriber.hidden.Contains( index ) )
        return DRN_GRIDRUN_NOT_VISIBLE;
    if ( m_present.Contains( index ) )
        return DRN_GRIDRUN_VALUES;
    return m_notVisible.Contains( index ) ? DRN_GRIDRUN_NOT_VISIBLE : DRN_GRIDRUN_REMOVED;
}

/*-------------------------------------------------------------------------*/

const UInt8*
CDRNVariantGridStore::GetEncoded( TDRNGridFormat format, UInt32 index, UInt32& size )
{GUCEF_TRACE;

    TEncodedVector& values = m_encoded[ m_isTyped && DRN_GRIDFORMAT_RUNS == format ? DRN_GRIDFORMAT_RUNS : DRN_GRIDFORMAT_VALUES ];
    if ( index >= values.size() )
    {
        values.reserve( m_plan.m_capacity );
        values.resize( GetKeyCount() );
    }
    CEncoded& encoded = values[ index ];
    if ( encoded.size - 1u < CEncoded::MaxSize )
    {
        size = encoded.size;
        return encoded.bytes;
    }

    UInt32 large = 0;
    if ( CEncoded::STATE_NONE != encoded.size )
        memcpy( &large, encoded.bytes, sizeof( large ) );
    if ( CEncoded::STATE_LARGE != encoded.size )
    {
        CDRNWireWriter writer( m_encodeBuffer );
        EncodeValue( index, format, writer );
        size = writer.GetOffset();
        if ( size <= CEncoded::MaxSize )
        {
            if ( CEncoded::STATE_LARGE_OLD == encoded.size )
                m_freeLargeValues.push_back( large );
            memcpy( encoded.bytes, m_encodeBuffer.GetConstBufferPtr(), size );
            encoded.size = (UInt8) size;
            return encoded.bytes;
        }
        if ( CEncoded::STATE_NONE == encoded.size )
        {
            if ( m_freeLargeValues.empty() )
            {
                large = (UInt32) m_largeValues.size();
                m_largeValues.push_back( CORE::CDynamicBuffer() );
            }
            else
            {
                large = m_freeLargeValues.back();
                m_freeLargeValues.pop_back();
            }
            memcpy( encoded.bytes, &large, sizeof( large ) );
        }
        CDRNWireWriter largeWriter( m_largeValues[ large ] );
        m_largeValues[ large ].SetDataSize( 0 );
        largeWriter.WriteBytes( m_encodeBuffer.GetConstBufferPtr(), size );
        encoded.size = CEncoded::STATE_LARGE;
    }
    size = m_largeValues[ large ].GetDataSize();
    return static_cast< const UInt8* >( m_largeValues[ large ].GetConstBufferPtr() );
}

/*-------------------------------------------------------------------------*/

/** What a key takes in a delta, without the header of its run */
UInt32
CDRNVariantGridStore::GetKeySize( TDRNGridFormat format, UInt32 index, TDRNGridRunKind kind, bool reliable )
{GUCEF_TRACE;

    bool runs = DRN_GRIDFORMAT_RUNS == format;
    bool hasValue = DRN_GRIDRUN_VALUES == kind;
    if ( runs && !hasValue )
        return reliable && DRN_GRIDRUN_REMOVED == kind ? VarSize( m_revisions[ index ] ) + VarSize( m_writers[ index ] ) : 0;
    UInt32 size = runs ? 0 : VarSize( index );
    if ( reliable )
        size += VarSize( m_revisions[ index ] ) + VarSize( m_writers[ index ] );
    if ( !hasValue )
        return size + 1;
    if ( GUCEF_NULL != m_packed )
        return size + m_packedSize;
    UInt32 valueSize = 0;
    GetEncoded( format, index, valueSize );
    return size + valueSize;
}

/*-------------------------------------------------------------------------*/

/**
 *  The runs of a set of keys from an index on, all of which exist.
 *  @return false when they take more than maxBytes: the runs have the first keys then, as many as fit and at least one
 */
bool
CDRNVariantGridStore::CollectRuns( const CSubscriber& subscriber, const CDRNGridChangeList& keys, UInt32 firstIndex, bool reliable, UInt64 maxBytes, UInt64& bytes, UInt32& count )
{GUCEF_TRACE;

    bool runs = DRN_GRIDFORMAT_RUNS == subscriber.format;
    bool valuesOnly = m_present.GetCount() == m_written.GetCount() && 0 == subscriber.hidden.GetCount();
    m_runs.clear();
    bytes = runs ? 0 : 2;
    count = 0;
    UInt32 room = CDRNGridRunCodec::MaxKeysWithoutContent;
    UInt32 position = 0;
    UInt32 index = keys.GetNext( firstIndex );
    while ( DRN_INVALID_INDEX != index )
    {
        UInt32 end = keys.GetRunEnd( index );
        while ( index < end )
        {
            TDRNGridRunKind kind = DRN_GRIDRUN_VALUES;
            UInt32 runEnd = end;
            if ( !valuesOnly )
            {
                kind = GetKind( subscriber, index );
                runEnd = index + 1;
                while ( runEnd < end && GetKind( subscriber, runEnd ) == kind )
                    ++runEnd;
            }
            UInt32 length = runEnd - index;
            const bool isBare = runs && !HasContent( kind, reliable );
            const UInt32 allowed = isBare ? room : ( runs ? DRN_INVALID_INDEX : MaxKeysPerBody - count );
            UInt32 most = length < allowed ? length : allowed;
            UInt32 fitting = 0;
            UInt64 size = runs ? VarSize( index - position ) + VarSize( length << 2 ) : 0;
            if ( runs && !reliable && GUCEF_NULL != m_packed && DRN_GRIDRUN_VALUES == kind )
            {
                const UInt64 values = bytes + size < maxBytes ? ( maxBytes - bytes - size ) / m_packedSize : 0;
                fitting = values < most ? (UInt32) values : most;
                size += (UInt64) fitting * m_packedSize;
            }
            else
            {
                for ( ; fitting<most; ++fitting )
                {
                    UInt32 keySize = GetKeySize( subscriber.format, index + fitting, kind, reliable );
                    if ( bytes + size + keySize > maxBytes )
                        break;
                    size += keySize;
                }
            }
            if ( fitting < length )
            {
                if ( 0 == fitting && 0 != count )
                    return false;
                if ( 0 == fitting )
                {
                    fitting = 1;
                    size += GetKeySize( subscriber.format, index, kind, reliable );
                }
                if ( runs )
                    size -= VarSize( length << 2 ) - VarSize( fitting << 2 );
                bytes += size;
                count += fitting;
                m_runs.push_back( CRun( index, fitting, kind ) );
                return false;
            }
            if ( isBare )
                room -= length;
            bytes += size;
            count += length;
            m_runs.push_back( CRun( index, length, kind ) );
            index = runEnd;
            position = runEnd;
        }
        index = keys.GetNext( end );
    }
    return true;
}

/*-------------------------------------------------------------------------*/

UInt32
CDRNVariantGridStore::GetBucket( const CSubscriber& subscriber, UInt32 index, Float32 age ) const
{GUCEF_TRACE;

    Float32 rank = age;
    if ( !m_weights.empty() )
        rank *= m_weights[ index ];
    if ( !subscriber.relevance.empty() )
        rank *= subscriber.relevance[ index ];
    UInt32 bits = 0;
    memcpy( &bits, &rank, sizeof( bits ) );
    return ( bits >> 21 ) % BucketCount;
}

/*-------------------------------------------------------------------------*/

/** Whether the changed keys can go by index */
bool
CDRNVariantGridStore::IsRankEqual( const CSubscriber& subscriber, const CDRNGridChangeList& changes, UInt64 now ) const
{GUCEF_TRACE;

    if ( !m_groups.empty() )
        return false;
    bool ageOnly = m_weights.empty() && subscriber.relevance.empty();
    UInt32 index = changes.GetNext( 0 );
    UInt32 ticket = subscriber.tickets[ index ];
    Float32 age = subscriber.GetAge( now, ticket );
    UInt32 bucket = GetBucket( subscriber, index, age );
    while ( DRN_INVALID_INDEX != index )
    {
        UInt32 end = changes.GetRunEnd( index );
        for ( ; index<end; ++index )
        {
            if ( subscriber.tickets[ index ] != ticket )
            {
                ticket = subscriber.tickets[ index ];
                age = subscriber.GetAge( now, ticket );
            }
            else
            if ( ageOnly )
                continue;
            if ( GetBucket( subscriber, index, age ) != bucket )
                return false;
        }
        index = changes.GetNext( end );
    }
    return true;
}

/*-------------------------------------------------------------------------*/

/** Puts the changed keys into the order in which they go */
void
CDRNVariantGridStore::Rank( const CSubscriber& subscriber, const CDRNGridChangeList& changes, UInt64 now )
{GUCEF_TRACE;

    UInt32 keyCount = GetKeyCount();
    m_ranked.reserve( keyCount );
    m_ranked.clear();
    bool ageOnly = m_weights.empty() && subscriber.relevance.empty();
    bool valuesOnly = m_present.GetCount() == m_written.GetCount() && 0 == subscriber.hidden.GetCount();
    bool groups = !m_groups.empty();
    UInt32 ticket = 0;
    Float32 age = subscriber.GetAge( now, 0 );
    UInt32 lowest = BucketCount - 1;
    UInt32 highest = 0;

    UInt32 index = changes.GetNext( 0 );
    while ( DRN_INVALID_INDEX != index )
    {
        UInt32 end = changes.GetRunEnd( index );
        while ( index < end )
        {
            UInt32 first = index;
            UInt32 bucket = 0;
            bool isGroup = groups && 0 != m_groups[ index ];
            if ( isGroup )
            {
                // as important as the most important key of it
                while ( index < keyCount && m_groups[ index ] == m_groups[ first ] )
                {
                    if ( changes.Contains( index ) )
                    {
                        UInt32 other = GetBucket( subscriber, index, subscriber.GetAge( now, subscriber.tickets[ index ] ) );
                        bucket = other > bucket ? other : bucket;
                    }
                    ++index;
                }
            }
            else
            {
                if ( subscriber.tickets[ index ] != ticket )
                {
                    ticket = subscriber.tickets[ index ];
                    age = subscriber.GetAge( now, ticket );
                }
                bucket = GetBucket( subscriber, index, age );
                TDRNGridRunKind kind = valuesOnly ? DRN_GRIDRUN_VALUES : GetKind( subscriber, index );
                for ( ++index; index<end; ++index )
                {
                    if ( groups && 0 != m_groups[ index ] )
                        break;
                    if ( !valuesOnly && GetKind( subscriber, index ) != kind )
                        break;
                    if ( subscriber.tickets[ index ] != ticket )
                    {
                        ticket = subscriber.tickets[ index ];
                        age = subscriber.GetAge( now, ticket );
                    }
                    else
                    if ( ageOnly )
                        continue;
                    if ( GetBucket( subscriber, index, age ) != bucket )
                        break;
                }
            }
            m_ranked.push_back( CRankedKeys( first, index - first, bucket, isGroup ) );
            ++m_bucketStarts[ bucket ];
            lowest = bucket < lowest ? bucket : lowest;
            highest = bucket > highest ? bucket : highest;
        }
        index = changes.GetNext( index );
    }

    // the highest bucket first, within a bucket by index
    UInt32 position = 0;
    for ( UInt32 bucket=highest+1; bucket>lowest; --bucket )
    {
        UInt32 inBucket = m_bucketStarts[ bucket - 1 ];
        m_bucketStarts[ bucket - 1 ] = position;
        position += inBucket;
    }
    m_order.reserve( keyCount );
    m_order.resize( m_ranked.size() );
    for ( size_t i=0; i<m_ranked.size(); ++i )
        m_order[ m_bucketStarts[ m_ranked[ i ].bucket ]++ ] = m_ranked[ i ];
    for ( UInt32 bucket=lowest; bucket<=highest; ++bucket )
        m_bucketStarts[ bucket ] = 0;
    m_orderPosition = 0;
}

/*-------------------------------------------------------------------------*/

/** The most that a run adds to the headers of those that are selected already */
UInt32
CDRNVariantGridStore::GetHeaderCost( UInt32 firstIndex, UInt32 length ) const
{GUCEF_TRACE;

    if ( firstIndex >= m_selectedEnd )
        return VarSize( firstIndex - m_selectedEnd ) + VarSize( length << 2 );
    // the gap in front of the next run is divided, where depends on how many of the keys go
    UInt32 previous = m_selected.GetPrevious( firstIndex );
    UInt32 start = DRN_INVALID_INDEX != previous ? previous + 1 : 0;
    UInt32 next = m_selected.GetNext( firstIndex );
    return VarSize( firstIndex - start ) + VarSize( length << 2 ) + VarSize( next - firstIndex ) - VarSize( next - start );
}

/*-------------------------------------------------------------------------*/

/** Takes keys from the order into m_selected until the delta is full, at least one */
void
CDRNVariantGridStore::SelectKeys( const CSubscriber& subscriber, const CDRNGridChangeList& changes, bool reliable, UInt32 maxBytes )
{GUCEF_TRACE;

    bool runs = DRN_GRIDFORMAT_RUNS == subscriber.format;
    UInt64 bytes = runs ? 0 : 2;
    UInt32 bareRoom = CDRNGridRunCodec::MaxKeysWithoutContent;
    m_selectedEnd = 0;
    while ( m_orderPosition < m_order.size() )
    {
        CRankedKeys& next = m_order[ m_orderPosition ];
        UInt32 end = next.first + next.length;
        UInt32 allowed = runs ? DRN_INVALID_INDEX : MaxKeysPerBody - m_selected.GetCount();
        UInt64 size = 0;
        if ( next.isGroup )
        {
            bool isFirst = 0 == m_selected.GetCount();
            UInt32 endBefore = m_selectedEnd;
            UInt32 count = 0;
            UInt32 bareCount = 0;
            bool isWhole = true;
            for ( UInt32 i=next.first; i<end; ++i )
            {
                if ( changes.Contains( i ) )
                {
                    if ( runs && !HasContent( GetKind( subscriber, i ), reliable ) && ++bareCount > bareRoom )
                    {
                        isWhole = false;
                        break;
                    }
                    size += GetKeySize( subscriber.format, i, GetKind( subscriber, i ), reliable ) + ( runs ? GetHeaderCost( i, 1 ) : 0 );
                    m_selected.Add( i );
                    m_selectedEnd = i >= m_selectedEnd ? i + 1 : m_selectedEnd;
                    ++count;
                }
            }
            if ( !isFirst && ( !isWhole || bytes + size > maxBytes || count > allowed ) )
            {
                m_selected.RemoveRange( next.first, next.length );
                m_selectedEnd = endBefore;
                return;
            }
            if ( !isWhole )
                return;         // more than any delta may have: the others follow in the next ones
            bareRoom -= bareCount;
            bytes += size;
            ++m_orderPosition;
            continue;
        }

        TDRNGridRunKind kind = GetKind( subscriber, next.first );
        const bool isBare = runs && !HasContent( kind, reliable );
        if ( isBare )
            allowed = bareRoom;
        UInt32 most = next.length < allowed ? next.length : allowed;
        UInt32 fitting = 0;
        size = runs ? GetHeaderCost( next.first, next.length ) : 0;
        if ( runs && !reliable && GUCEF_NULL != m_packed && DRN_GRIDRUN_VALUES == kind )
        {
            UInt64 room = bytes + size < maxBytes ? ( maxBytes - bytes - size ) / m_packedSize : 0;
            fitting = room < most ? (UInt32) room : most;
            size += (UInt64) fitting * m_packedSize;
        }
        else
        {
            for ( ; fitting<most; ++fitting )
            {
                UInt32 keySize = GetKeySize( subscriber.format, next.first + fitting, kind, reliable );
                if ( bytes + size + keySize > maxBytes )
                    break;
                size += keySize;
            }
        }
        bool isFull = fitting < next.length;
        if ( 0 == fitting )
        {
            if ( 0 != m_selected.GetCount() )
                return;
            fitting = 1;        // too large for any delta: alone
        }
        if ( isBare )
            bareRoom -= fitting;
        m_selected.AddRange( next.first, fitting );
        m_selectedEnd = next.first + fitting > m_selectedEnd ? next.first + fitting : m_selectedEnd;
        bytes += size;
        next.first += fitting;
        next.length -= fitting;
        if ( 0 == next.length )
            ++m_orderPosition;
        if ( isFull )
            return;
    }
}

/*-------------------------------------------------------------------------*/

void
CDRNVariantGridStore::WriteRuns( const CSubscriber& subscriber, bool reliable, UInt32 bytes, UInt32 count, CDRNWireWriter& writer )
{GUCEF_TRACE;

    bool runs = DRN_GRIDFORMAT_RUNS == subscriber.format;
    UInt8* dest = writer.Reserve( bytes );
    const UInt8* end = dest + bytes;
    if ( !runs )
    {
        *dest++ = (UInt8) count;
        *dest++ = (UInt8) ( count >> 8 );
    }
    UInt32 position = 0;
    for ( size_t n=0; n<m_runs.size(); ++n )
    {
        const CRun& run = m_runs[ n ];
        bool hasValues = DRN_GRIDRUN_VALUES == run.kind;
        UInt32 runEnd = run.first + run.length;
        if ( runs )
        {
            dest = PutVar( dest, run.first - position );
            dest = PutVar( dest, ( run.length << 2 ) | (UInt32) run.kind );
            position = runEnd;
            if ( !HasContent( run.kind, reliable ) )
                continue;
            if ( GUCEF_NULL != m_packed && !reliable )
            {
                memcpy( dest, m_packed + (size_t) run.first * m_packedSize, (size_t) run.length * m_packedSize );
                dest += (size_t) run.length * m_packedSize;
                continue;
            }
        }
        for ( UInt32 i=run.first; i<runEnd; ++i )
        {
            if ( !runs )
                dest = PutVar( dest, i );
            if ( reliable )
            {
                dest = PutVar( dest, m_revisions[ i ] );
                dest = PutVar( dest, m_writers[ i ] );
            }
            if ( !hasValues )
            {
                if ( !runs )
                    *dest++ = CDRNVariantCodec::TagRemoved;     // this format cannot tell what is not visible from what was removed
                continue;
            }
            if ( GUCEF_NULL != m_packed )
            {
                memcpy( dest, m_packed + (size_t) i * m_packedSize, m_packedSize );
                dest += m_packedSize;
                continue;
            }
            UInt32 size = 0;
            const UInt8* encoded = GetEncoded( subscriber.format, i, size );
            if ( size <= CEncoded::MaxSize && end - dest >= CEncoded::MaxSize )
                memcpy( dest, encoded, CEncoded::MaxSize );     // a fixed number of bytes is copied faster than the right one
            else
                memcpy( dest, encoded, size );
            dest += size;
        }
    }
}

/*-------------------------------------------------------------------------*/

UInt32
CDRNVariantGridStore::WriteChanges( UInt32 subscriber, UInt64 now, UInt32 deltaSequence, bool reliable, UInt32 maxBytes, CDRNWireWriter& writer )
{GUCEF_TRACE;

    if ( !IsSubscriber( subscriber ) )
        return 0;
    if ( !m_hasUpdates )
        TakePendingChanges();
    CSubscriber& entry = m_subscribers[ subscriber ];
    CDRNGridChangeList& changes = entry.changes[ reliable ? 1 : 0 ];
    if ( 0 == changes.GetCount() )
        return 0;
    const bool hasOrder = m_orderSubscriber == subscriber && m_orderReliable == reliable && m_orderTime == now;
    const CWrittenBody* written = hasOrder && !m_orderIsByIndex ? GUCEF_NULL : FindBody( entry, changes, reliable, maxBytes );
    if ( GUCEF_NULL != written && ( written->isAll || hasOrder || HasBudgetForAll( entry, changes ) || IsRankEqual( entry, changes, now ) ) )
    {
        if ( !hasOrder )
        {
            m_orderIsByIndex = true;
            m_orderSubscriber = subscriber;
            m_orderReliable = reliable;
            m_orderTime = now;
        }
        writer.WriteBytes( written->bytes.GetConstBufferPtr(), written->size );
        OnWritten( subscriber, now, deltaSequence, reliable, written->isAll, true, written->runs );
        return written->count;
    }

    if ( m_bodies.empty() && m_subscribers.size() > 1 )
        MakeBodies( MinWrittenBodies, maxBytes );
    m_packed = DRN_GRIDFORMAT_RUNS == entry.format ? GetPackedValues( m_packedSize ) : GUCEF_NULL;
    UInt64 bytes = 0;
    UInt32 count = 0;
    bool isAll = false;
    // what cannot fit is not looked at first
    if ( !hasOrder || m_orderIsByIndex || changes.GetCount() <= maxBytes / ( GUCEF_NULL != m_packed && m_present.GetCount() == m_written.GetCount() ? m_packedSize : 1 ) )
        isAll = CollectRuns( entry, changes, 0, reliable, maxBytes, bytes, count );
    if ( !isAll && !hasOrder )
    {
        if ( !entry.started )
        {
            entry.times[ 0 ] = now;
            entry.started = true;
        }
        m_orderIsByIndex = HasBudgetForAll( entry, changes ) || IsRankEqual( entry, changes, now );
        if ( !m_orderIsByIndex )
            Rank( entry, changes, now );
        m_orderSubscriber = subscriber;
        m_orderReliable = reliable;
        m_orderTime = now;
    }
    const bool isByIndex = isAll || m_orderIsByIndex;
    if ( !isByIndex )
    {
        SelectKeys( entry, changes, reliable, maxBytes );
        CollectRuns( entry, m_selected, 0, reliable, NoLimit, bytes, count );
        m_selected.RemoveAll();
    }
    const UInt32 offset = writer.GetOffset();
    WriteRuns( entry, reliable, (UInt32) bytes, count, writer );

    CWrittenBody* body = isByIndex && 0 == entry.hidden.GetCount() ? AddBody( subscriber, maxBytes ) : GUCEF_NULL;
    if ( GUCEF_NULL != body )
    {
        body->format = entry.format;
        body->reliable = reliable;
        body->isAll = isAll;
        body->maxBytes = maxBytes;
        body->count = count;
        body->size = (UInt32) bytes;
        body->changes = changes;
        body->runs = m_runs;
        CDRNWireWriter bodyWriter( body->bytes );
        bodyWriter.WriteBytes( static_cast< const UInt8* >( writer.GetBuffer().GetConstBufferPtr() ) + offset, (UInt32) bytes );
    }
    OnWritten( subscriber, now, deltaSequence, reliable, isAll, isByIndex, m_runs );
    return count;
}

/*-------------------------------------------------------------------------*/

/** @param isByIndex every change up to the last run was written */
void
CDRNVariantGridStore::OnWritten( UInt32 subscriber, UInt64 now, UInt32 deltaSequence, bool reliable, bool isAll, bool isByIndex, const TRunVector& runs )
{GUCEF_TRACE;

    CSubscriber& entry = m_subscribers[ subscriber ];
    CDRNGridChangeList& changes = entry.changes[ reliable ? 1 : 0 ];
    StampRuns( entry, now, runs );
    if ( isAll )
    {
        changes.RemoveAll();
        if ( m_orderSubscriber == subscriber )
            m_orderSubscriber = DRN_INVALID_INDEX;
    }
    else
    if ( isByIndex )
    {
        changes.RemoveRange( 0, runs.back().first + runs.back().length );
    }
    else
    {
        for ( size_t n=0; n<runs.size(); ++n )
            changes.RemoveRange( runs[ n ].first, runs[ n ].length );
    }
    if ( !reliable )
    {
        entry.AddDelta( deltaSequence, now, runs );
        LimitDeltas( subscriber );
    }
}

/*-------------------------------------------------------------------------*/

void
CDRNVariantGridStore::StampRuns( CSubscriber& subscriber, UInt64 now, const TRunVector& runs )
{GUCEF_TRACE;

    if ( !subscriber.started )
    {
        subscriber.times[ 0 ] = now;
        subscriber.started = true;
    }
    if ( 0 == ++subscriber.ticket )
        subscriber.ticket = 1;      // 0 is for keys that were never sent
    subscriber.times[ subscriber.ticket % CSubscriber::TimeCount ] = now;
    for ( size_t n=0; n<runs.size(); ++n )
    {
        UInt32* tickets = &subscriber.tickets[ runs[ n ].first ];
        for ( UInt32 i=0; i<runs[ n ].length; ++i )
            tickets[ i ] = subscriber.ticket;
    }
}

/*-------------------------------------------------------------------------*/

UInt32
CDRNVariantGridStore::WriteState( UInt32 subscriber, UInt64 now, UInt32& position, UInt32 maxBytes, CDRNWireWriter& writer )
{GUCEF_TRACE;

    UInt32 first = position;
    position = DRN_INVALID_INDEX;
    if ( !IsSubscriber( subscriber ) || first >= GetKeyCount() || DRN_INVALID_INDEX == m_written.GetNext( first ) )
        return 0;
    CSubscriber& entry = m_subscribers[ subscriber ];
    m_packed = DRN_GRIDFORMAT_RUNS == entry.format ? GetPackedValues( m_packedSize ) : GUCEF_NULL;
    UInt64 bytes = 0;
    UInt32 count = 0;
    bool isAll = CollectRuns( entry, m_written, first, true, maxBytes, bytes, count );
    WriteRuns( entry, true, (UInt32) bytes, count, writer );
    StampRuns( entry, now, m_runs );
    for ( size_t n=0; n<m_runs.size(); ++n )
    {
        entry.changes[ 0 ].RemoveRange( m_runs[ n ].first, m_runs[ n ].length );
        entry.changes[ 1 ].RemoveRange( m_runs[ n ].first, m_runs[ n ].length );
    }
    m_orderSubscriber = DRN_INVALID_INDEX;
    if ( !isAll )
        position = m_runs.back().first + m_runs.back().length;
    return count;
}

/*-------------------------------------------------------------------------*/

/** The keys of a lost delta have to go again, unless a later delta has them. @return whether there are such keys */
bool
CDRNVariantGridStore::SendAgain( UInt32 subscriber, const CDeltaOnItsWay& delta, UInt32 runsBefore )
{GUCEF_TRACE;

    CSubscriber& entry = m_subscribers[ subscriber ];
    UInt32 runSlots = (UInt32) entry.runs.size();
    bool isAny = false;
    for ( UInt32 r=0; r<delta.runCount; ++r )
    {
        const CRun& run = entry.runs[ ( entry.firstRun + runsBefore + r ) % runSlots ];
        for ( UInt32 i=run.first; i<run.first+run.length; ++i )
        {
            if ( entry.tickets[ i ] == delta.ticket && m_written.Contains( i ) )
            {
                entry.changes[ m_reliable.Contains( i ) ? 1 : 0 ].Add( i );
                isAny = true;
            }
        }
    }
    if ( isAny && m_orderSubscriber == subscriber )
        m_orderSubscriber = DRN_INVALID_INDEX;
    return isAny;
}

/*-------------------------------------------------------------------------*/

void
CDRNVariantGridStore::LimitDeltas( UInt32 subscriber )
{GUCEF_TRACE;

    CSubscriber& entry = m_subscribers[ subscriber ];
    while ( entry.deltaCount > 1 && ( entry.deltaCount > MaxDeltasOnTheirWay || entry.runCount > MaxDeltasOnTheirWay + (UInt64) MaxRunsPerKey * GetKeyCount() ) )
    {
        CDeltaOnItsWay& delta = entry.deltas[ entry.firstDelta ];
        if ( !delta.isSettled )
            SendAgain( subscriber, delta, 0 );
        delta.isSettled = true;
        entry.DropSettled();
    }
}

/*-------------------------------------------------------------------------*/

bool
CDRNVariantGridStore::OnAck( UInt32 subscriber, UInt64 now, UInt32 ackSequence, UInt32 ackBits )
{GUCEF_TRACE;

    if ( !IsSubscriber( subscriber ) )
        return false;
    CSubscriber& entry = m_subscribers[ subscriber ];
    UInt32 deltaSlots = (UInt32) entry.deltas.size();
    if ( 0 == entry.deltaCount || DRNIsNewerSequence( ackSequence, entry.deltas[ ( entry.firstDelta + entry.deltaCount - 1 ) % deltaSlots ].sequence ) )
        return false;
    bool isAnyLost = false;
    UInt32 runsBefore = 0;
    for ( UInt32 n=0; n<entry.deltaCount; ++n )
    {
        CDeltaOnItsWay& delta = entry.deltas[ ( entry.firstDelta + n ) % deltaSlots ];
        UInt32 distance = ackSequence - delta.sequence;
        if ( (Int32) distance < 0 )
            break;
        if ( !delta.isSettled )
        {
            if ( 0 == distance || ( distance <= 32 && 0 != ( ( ackBits >> ( distance - 1 ) ) & 1 ) ) )
                entry.progressTime = now;
            else
            if ( SendAgain( subscriber, delta, runsBefore ) )
                isAnyLost = true;
            delta.isSettled = true;
        }
        runsBefore += delta.runCount;
    }
    entry.DropSettled();
    return isAnyLost;
}

/*-------------------------------------------------------------------------*/

bool
CDRNVariantGridStore::OnTime( UInt32 subscriber, UInt64 now, UInt64 timeout )
{GUCEF_TRACE;

    if ( !IsSubscriber( subscriber ) )
        return false;
    CSubscriber& entry = m_subscribers[ subscriber ];
    bool hasProgress = 0 != entry.progressTime && now < entry.progressTime + timeout;
    UInt64 longest = hasProgress ? MaxTimeouts * timeout : timeout;
    bool isAnyLost = false;
    while ( entry.deltaCount > 0 )
    {
        CDeltaOnItsWay& delta = entry.deltas[ entry.firstDelta ];
        if ( now <= delta.time + longest )
            break;
        if ( SendAgain( subscriber, delta, 0 ) )
            isAnyLost = true;
        delta.isSettled = true;
        entry.DropSettled();
    }
    return isAnyLost;
}

/*-------------------------------------------------------------------------*/

void
CDRNVariantGridStore::OnDelta( UInt32 subscriber, UInt32 deltaSequence, bool arrived )
{GUCEF_TRACE;

    if ( !IsSubscriber( subscriber ) )
        return;
    CSubscriber& entry = m_subscribers[ subscriber ];
    UInt32 runsBefore = entry.runCount;
    for ( UInt32 n=entry.deltaCount; n>0; --n )
    {
        CDeltaOnItsWay& delta = entry.deltas[ ( entry.firstDelta + n - 1 ) % (UInt32) entry.deltas.size() ];
        runsBefore -= delta.runCount;
        if ( delta.isSettled || delta.sequence != deltaSequence )
            continue;
        if ( !arrived )
            SendAgain( subscriber, delta, runsBefore );
        delta.isSettled = true;
        break;
    }
    entry.DropSettled();
}

/*-------------------------------------------------------------------------*/

void
CDRNVariantGridStore::SetRelevance( UInt32 subscriber, const GUCEF::vector< UInt32 >& keys, const TDRNRelevanceVector& relevance )
{GUCEF_TRACE;

    if ( !m_plan.m_relevance || !IsSubscriber( subscriber ) )
        return;
    TakePendingChanges();
    CSubscriber& entry = m_subscribers[ subscriber ];
    for ( size_t i=0; i<keys.size() && i<relevance.size(); ++i )
    {
        UInt32 index = keys[ i ];
        if ( index >= GetKeyCount() )
            continue;
        bool isHidden = !( relevance[ i ] > 0.0f );
        // that a key is not visible is told with the relevance of any other key
        entry.relevance[ index ] = isHidden ? 1.0f : ( relevance[ i ] > MinWeight ? relevance[ i ] : MinWeight );
        bool isOther = isHidden ? entry.hidden.Add( index ) : entry.hidden.Remove( index );
        if ( isOther && m_written.Contains( index ) )
            entry.changes[ m_reliable.Contains( index ) ? 1 : 0 ].Add( index );
    }
    m_orderSubscriber = DRN_INVALID_INDEX;
}

/*-------------------------------------------------------------------------*/

void
CDRNVariantGridStore::SetKeyState( UInt32 index, TDRNGridKeyState state )
{GUCEF_TRACE;

    if ( index >= GetKeyCount() )
        return;
    if ( DRN_GRIDKEY_UNKNOWN == state )
        m_unknown.Add( index );
    else
        m_unknown.Remove( index );
    if ( DRN_GRIDKEY_REFUSED == state )
        m_refused.Add( index );
    else
        m_refused.Remove( index );
}

/*-------------------------------------------------------------------------*/

void
CDRNVariantGridStore::SetKeyLimit( UInt32 limit )
{GUCEF_TRACE;

    m_keyLimit = limit;
}

/*-------------------------------------------------------------------------*/

void
CDRNVariantGridStore::SetReadType( CORE::TDataTableLogicalType type )
{GUCEF_TRACE;

    m_readType = type;
}

/*-------------------------------------------------------------------------*/

void
CDRNVariantGridStore::BeginState( void )
{GUCEF_TRACE;

    m_rxSequenceValid.RemoveAll();
    m_rxSequenceNew.RemoveAll();
}

/*-------------------------------------------------------------------------*/

bool
CDRNVariantGridStore::GetSequence( UInt32 index, UInt32& sequence ) const
{GUCEF_TRACE;

    if ( index >= GetKeyCount() || !m_rxSequenceValid.Contains( index ) )
        return false;
    sequence = m_rxSequences[ index ];
    return true;
}

/*-------------------------------------------------------------------------*/

void
CDRNVariantGridStore::SetSequence( UInt32 index, UInt32 sequence )
{GUCEF_TRACE;

    if ( index >= GetKeyCount() )
        return;
    m_rxSequences[ index ] = sequence;
    m_rxSequenceValid.Add( index );
    m_rxSequenceNew.Add( index );
}

/*-------------------------------------------------------------------------*/

void
CDRNVariantGridStore::AgeSequences( void )
{GUCEF_TRACE;

    m_rxSequenceValid.KeepList( m_rxSequenceNew );
    m_rxSequenceNew.RemoveAll();
}

/*-------------------------------------------------------------------------*/

bool
CDRNVariantGridStore::HasRefusedValue( void ) const
{GUCEF_TRACE;

    return m_hasRefusedValue;
}

/*-------------------------------------------------------------------------*/

bool
CDRNVariantGridStore::IsKeyTaken( UInt32 index, bool& isSkipped ) const
{GUCEF_TRACE;

    isSkipped = index >= m_keyLimit;
    if ( isSkipped || index >= GetKeyCount() )
        return false;
    if ( 0 != m_refused.GetCount() && m_refused.Contains( index ) )
    {
        isSkipped = true;
        return false;
    }
    return 0 == m_unknown.GetCount() || !m_unknown.Contains( index );
}

/*-------------------------------------------------------------------------*/

bool
CDRNVariantGridStore::IsFresh( UInt32 index, UInt32 deltaSequence, bool reliable ) const
{GUCEF_TRACE;

    return ( reliable || !m_reliable.Contains( index ) ) &&
           ( !m_rxSequenceValid.Contains( index ) || DRNIsNewerSequence( deltaSequence, m_rxSequences[ index ] ) );
}

/*-------------------------------------------------------------------------*/

/** All there is about a key, apart from the value */
void
CDRNVariantGridStore::SetState( UInt32 index, TDRNGridRunKind kind, UInt32 revision, UInt32 writer )
{GUCEF_TRACE;

    m_written.Add( index );
    if ( DRN_GRIDRUN_VALUES == kind )
    {
        m_present.Add( index );
    }
    else
    {
        m_present.Remove( index );
        if ( !m_values.empty() )
            m_values[ index ].Clear();
    }
    if ( DRN_GRIDRUN_NOT_VISIBLE == kind )
        m_notVisible.Add( index );
    else
    if ( 0 != m_notVisible.GetCount() )
        m_notVisible.Remove( index );
    m_revisions[ index ] = revision;
    m_writers[ index ] = writer;
    ForgetEncoded( index );
    m_pending[ m_reliable.Contains( index ) ? 1 : 0 ].Add( index );
}

/*-------------------------------------------------------------------------*/

void
CDRNVariantGridStore::TakeKey( UInt32 index, TDRNGridRunKind kind, UInt32 deltaSequence, bool named, UInt32 revision, UInt32 writer, GUCEF::vector< UInt32 >& changed )
{GUCEF_TRACE;

    SetState( index, kind, named ? revision : m_revisions[ index ] + 1, writer );
    m_rxSequences[ index ] = deltaSequence;
    m_rxSequenceValid.Add( index );
    m_rxSequenceNew.Add( index );
    changed.push_back( index );
}

/*-------------------------------------------------------------------------*/

/** The values of a run in the format DRN_GRIDFORMAT_RUNS */
bool
CDRNVariantGridStore::ReadRunValues( CDRNWireReader& reader, UInt32 firstIndex, UInt32 length, UInt32 deltaSequence, bool reliable, bool isNamed, UInt32 ownerPeerId, GUCEF::vector< UInt32 >& changed )
{GUCEF_TRACE;

    UInt32 valueSize = 0;
    UInt8* packed = m_readType == m_plan.m_valueType ? GetPackedValues( valueSize ) : GUCEF_NULL;
    bool isBool = CORE::DATATABLE_TYPE_BOOL == m_plan.m_valueType;
    UInt32 revision = 0;
    UInt32 writer = ownerPeerId;
    for ( UInt32 i=firstIndex; i<firstIndex+length; ++i )
    {
        bool isSkipped = false;
        bool isTaken = IsKeyTaken( i, isSkipped );
        if ( !isTaken && !isSkipped )
            return false;
        if ( isNamed && ( !reader.ReadVarUInt32( revision ) || !reader.ReadVarUInt32( writer ) ) )
            return false;
        bool isFresh = isTaken && IsFresh( i, deltaSequence, reliable );
        if ( GUCEF_NULL != packed )
        {
            const UInt8* value = reader.GetCurrentPtr();
            if ( !reader.SkipBytes( valueSize ) || ( isBool && *value > 1 ) )
                return false;
            if ( isFresh )
                memcpy( packed + (size_t) i * valueSize, value, valueSize );
        }
        else
        {
            bool removed = false;
            if ( !DecodeValue( reader, DRN_GRIDFORMAT_RUNS, i, isFresh, removed ) || removed )
                return false;
        }
        if ( isFresh )
            TakeKey( i, DRN_GRIDRUN_VALUES, deltaSequence, isNamed, revision, writer, changed );
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CDRNVariantGridStore::ReadChanges( CDRNWireReader& reader                ,
                                   TDRNGridFormat format                 ,
                                   UInt32 deltaSequence                  ,
                                   bool reliable                         ,
                                   TDRNGridRevisions revisions           ,
                                   UInt32 ownerPeerId                    ,
                                   GUCEF::vector< UInt32 >& changed      )
{GUCEF_TRACE;

    m_hasRefusedValue = false;
    const bool isNamed = DRN_GRIDREVISIONS_NAMED == revisions;
    UInt32 keyCount = GetKeyCount();
    if ( DRN_GRIDFORMAT_VALUES == format )
    {
        UInt16 count = 0;
        if ( !reader.ReadUInt16( count ) )
            return false;
        for ( UInt32 i=0; i<count; ++i )
        {
            UInt32 index = 0;
            UInt32 revision = 0;
            UInt32 writer = ownerPeerId;
            bool isSkipped = false;
            if ( !reader.ReadVarUInt32( index ) || ( !IsKeyTaken( index, isSkipped ) && !isSkipped ) )
                return false;
            if ( isNamed && ( !reader.ReadVarUInt32( revision ) || !reader.ReadVarUInt32( writer ) ) )
                return false;
            if ( isSkipped )
            {
                bool isGone = false;
                if ( !CDRNVariantCodec::Read( reader, m_scratch, &isGone ) )
                    return false;
                continue;
            }
            bool isFresh = IsFresh( index, deltaSequence, reliable );
            bool removed = false;
            if ( !DecodeValue( reader, format, index, isFresh, removed ) )
                return false;
            if ( isFresh )
                TakeKey( index, removed ? DRN_GRIDRUN_REMOVED : DRN_GRIDRUN_VALUES, deltaSequence, isNamed, revision, writer, changed );
        }
        return true;
    }

    UInt32 position = 0;
    UInt32 bareRoom = CDRNGridRunCodec::MaxKeysWithoutContent;
    while ( reader.GetRemaining() > 0 )
    {
        UInt32 firstIndex = 0;
        UInt32 length = 0;
        TDRNGridRunKind kind = DRN_GRIDRUN_VALUES;
        if ( !CDRNGridRunCodec::ReadRun( reader, position, firstIndex, length, kind ) )
            return false;
        if ( firstIndex >= m_keyLimit )
            return true;        // so are all that follow
        bool isBeyond = position > m_keyLimit;
        if ( isBeyond )
            length = m_keyLimit - firstIndex;
        if ( firstIndex + length > keyCount )
            return false;
        if ( DRN_GRIDRUN_VALUES == kind )
        {
            if ( !ReadRunValues( reader, firstIndex, length, deltaSequence, reliable, isNamed, ownerPeerId, changed ) )
                return false;
        }
        else
        {
            const bool isRunNamed = HasContent( kind, isNamed );
            if ( !isRunNamed )
            {
                if ( length > bareRoom )
                    return false;
                bareRoom -= length;
            }
            for ( UInt32 i=firstIndex; i<firstIndex+length; ++i )
            {
                bool isSkipped = false;
                UInt32 revision = 0;
                UInt32 writer = ownerPeerId;
                if ( isRunNamed && ( !reader.ReadVarUInt32( revision ) || !reader.ReadVarUInt32( writer ) ) )
                    return false;
                if ( IsKeyTaken( i, isSkipped ) )
                {
                    if ( IsFresh( i, deltaSequence, reliable ) )
                        TakeKey( i, kind, deltaSequence, isRunNamed, revision, writer, changed );
                }
                else
                if ( !isSkipped )
                    return false;
            }
        }
        if ( isBeyond )
            return true;
    }
    return !reader.HasFailed();
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace DRN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
