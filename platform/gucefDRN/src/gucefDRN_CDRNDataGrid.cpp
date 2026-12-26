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

#ifndef GUCEF_MT_CSCOPEMUTEX_H
#include "gucefMT_CScopeMutex.h"
#define GUCEF_MT_CSCOPEMUTEX_H
#endif /* GUCEF_MT_CSCOPEMUTEX_H ? */

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_CORE_CDATANODE_H
#include "CDataNode.h"
#define GUCEF_CORE_CDATANODE_H
#endif /* GUCEF_CORE_CDATANODE_H ? */

#ifndef GUCEF_DRN_CDRNCLOCK_H
#include "gucefDRN_CDRNClock.h"
#define GUCEF_DRN_CDRNCLOCK_H
#endif /* GUCEF_DRN_CDRNCLOCK_H ? */

#ifndef GUCEF_DRN_CIDRNACCESSPOLICY_H
#include "gucefDRN_CIDRNAccessPolicy.h"
#define GUCEF_DRN_CIDRNACCESSPOLICY_H
#endif /* GUCEF_DRN_CIDRNACCESSPOLICY_H ? */

#ifndef GUCEF_DRN_CDRNLEADERSHIPPROTOCOL_H
#include "gucefDRN_CDRNLeadershipProtocol.h"
#define GUCEF_DRN_CDRNLEADERSHIPPROTOCOL_H
#endif /* GUCEF_DRN_CDRNLEADERSHIPPROTOCOL_H ? */

#ifndef GUCEF_DRN_CDRNGLOBAL_H
#include "gucefDRN_CDRNGlobal.h"
#define GUCEF_DRN_CDRNGLOBAL_H
#endif /* GUCEF_DRN_CDRNGLOBAL_H ? */

#ifndef GUCEF_DRN_CDRNLINKRELIABILITY_H
#include "gucefDRN_CDRNLinkReliability.h"
#define GUCEF_DRN_CDRNLINKRELIABILITY_H
#endif /* GUCEF_DRN_CDRNLINKRELIABILITY_H ? */

#ifndef GUCEF_DRN_CDRNPLANBUILDER_H
#include "gucefDRN_CDRNPlanBuilder.h"
#define GUCEF_DRN_CDRNPLANBUILDER_H
#endif /* GUCEF_DRN_CDRNPLANBUILDER_H ? */

#ifndef GUCEF_DRN_CDRNGRIDSTORESELECTOR_H
#include "gucefDRN_CDRNGridStoreSelector.h"
#define GUCEF_DRN_CDRNGRIDSTORESELECTOR_H
#endif /* GUCEF_DRN_CDRNGRIDSTORESELECTOR_H ? */

#ifndef GUCEF_DRN_CDRNGRIDRUNCODEC_H
#include "gucefDRN_CDRNGridRunCodec.h"
#define GUCEF_DRN_CDRNGRIDRUNCODEC_H
#endif /* GUCEF_DRN_CDRNGRIDRUNCODEC_H ? */

#ifndef GUCEF_DRN_CDRNNODE_H
#include "gucefDRN_CDRNNode.h"
#define GUCEF_DRN_CDRNNODE_H
#endif /* GUCEF_DRN_CDRNNODE_H ? */

#ifndef GUCEF_DRN_CDRNSESSION_H
#include "gucefDRN_CDRNSession.h"
#define GUCEF_DRN_CDRNSESSION_H
#endif /* GUCEF_DRN_CDRNSESSION_H ? */

#ifndef GUCEF_DRN_CDRNREPLICATOR_H
#include "gucefDRN_CDRNReplicator.h"
#define GUCEF_DRN_CDRNREPLICATOR_H
#endif /* GUCEF_DRN_CDRNREPLICATOR_H ? */

#include "gucefDRN_CDRNDataGrid.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace DRN {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CONSTANTS                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

/** Flags of GRID_DELTA */
static const UInt8 DeltaFlagReliable    = 0x01;    /**< on lane 0, carries the sequence of the previous reliable delta */
static const UInt8 DeltaFlagSnapshot    = 0x02;    /**< part of a snapshot */
static const UInt8 DeltaFlagRevisions   = 0x04;    /**< every entry carries its revision and writer */
static const UInt8 DeltaFlagNoAck       = 0x08;    /**< the publisher does not track acknowledgements */
static const UInt8 DeltaFlagCommit      = 0x10;    /**< names the update it belongs to, DRN_FEATURE_COMMIT_NUMBERS */
static const UInt8 DeltaFlagRuns        = 0x20;    /**< the body is in the format DRN_GRIDFORMAT_RUNS, DRN_FEATURE_GRID_RUNS */

/** Flags of a KEY_DEFINE entry */
static const UInt8 KeyFlagReliable      = 0x01;

/** Flags of the grid settings in ITEM_ANNOUNCE */
static const UInt8 AnnounceFlagReliable         = 0x01;
static const UInt8 AnnounceFlagDeltaAgainstAck  = 0x02;
static const UInt8 AnnounceFlagSnapshot         = 0x04;
static const UInt8 AnnounceFlagPublic           = 0x08;     /**< a PUBLIC item; never set without allowPublicItems */

/** Flags of what follows them in a session with a leader election */
static const UInt8 AnnounceMoreKeepOnHostLoss   = 0x01;

/** Deltas a replica keeps while its snapshot is on the way */
static const UInt32 MaxBufferedDeltas   = 64;
static const UInt32 MaxBufferedBytes    = 0x100000;

/** Shortest time after which an unacknowledged delta counts as lost */
static const UInt64 MinResendTimeout    = 100000;

/** Deltas after which a replica acknowledges at once: an acknowledgement covers the last 33, so that one may get lost */
static const UInt32 AckEveryDeltas      = 16;

/** Time between two requests for the whole state when what arrives does not add up, in microseconds: doubles up to the longest */
static const UInt64 MinResyncDelay      = 100000;
static const UInt64 MaxResyncDelay      = 10000000;

/** Key indices are below this also when the security policy has no limit */
static const UInt32 MaxKeyIndexCount    = 0x1000000;

/** Sequences after which those of the keys are aged: a delta is less than three times that behind the newest, well below 2^31 */
static const UInt32 SequencesPerAge     = 0x20000000;

/** Of the bytes of a pass a kind of keys that got less than this part, although more waits, starts the next pass */
static const UInt32 LeastShareOfPass    = 8;

/** Room for what stands beside the value of one key in a message: item, header of the delta, index, revision, writer, type */
static const UInt32 MaxDeltaOverhead    = 128;

/** Time between two warnings about values that members proposed and that the grid does not hold, in microseconds */
static const UInt64 RefusalLogInterval  = 10000000;

/** Slots of a replica that gets its first key */
static const UInt32 MinReplicaSlots     = 16;

/** Open proposals and votes a member remembers: what is not answered beyond that ends without an event when the host changes */
static const UInt32 MaxOpenNumbers      = 4096;

/** Longest reason of an answer to a proposal, in bytes: an answer with a longer one has none */
static const UInt32 MaxReasonLength     = 1024;

/** A change that another member has from this long after the session time here is no change, in microseconds */
static const UInt64 MaxTimeAhead        = 5000000;

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

const UInt32 CDRNDataGrid::InvalidKeyIndex;
const UInt32 CDRNDataGrid::MaxOpenVotesPerMember;
const CORE::CEvent CDRNDataGrid::GridKeyChangedEvent = "GUCEF::DRN::CDRNDataGrid::GridKeyChangedEvent";
const CORE::CEvent CDRNDataGrid::GridUpdatedEvent = "GUCEF::DRN::CDRNDataGrid::GridUpdatedEvent";
const CORE::CEvent CDRNDataGrid::ProposeResultEvent = "GUCEF::DRN::CDRNDataGrid::ProposeResultEvent";
const CORE::CEvent CDRNDataGrid::VoteStartedEvent = "GUCEF::DRN::CDRNDataGrid::VoteStartedEvent";
const CORE::CEvent CDRNDataGrid::VoteEndedEvent = "GUCEF::DRN::CDRNDataGrid::VoteEndedEvent";

/*-------------------------------------------------------------------------*/

void
CDRNDataGrid::RegisterEvents( void )
{GUCEF_TRACE;

    GridKeyChangedEvent.Initialize();
    GridUpdatedEvent.Initialize();
    ProposeResultEvent.Initialize();
    VoteStartedEvent.Initialize();
    VoteEndedEvent.Initialize();
}

/*-------------------------------------------------------------------------*/

CDRNProposeResult::CDRNProposeResult( void )
    : m_proposalId( 0 )
    , m_accepted( false )
    , m_voteOutcome( CDRNVotePolicy::VOTEOUTCOME_PENDING )
    , m_reason()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CDRNVoteInfo::CDRNVoteInfo( void )
    : m_voteId( 0 )
    , m_proposerPeerId( 0 )
    , m_key()
    , m_value()
    , m_isRemoval( false )
    , m_timeoutMs( 0 )
    , m_outcome( CDRNVotePolicy::VOTEOUTCOME_PENDING )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CDRNDataGrid::CKeySlot::CKeySlot( void )
    : key()
    , frontValue()
    , quantisation()
    , changeSendTime( 0 )
    , frontRevision( 0 )
    , frontWriter( 0 )
    , frontSendTime( 0 )
    , updateTick( 0 )
    , used( false )
    , isDefined( false )
    , isRefused( false )
    , frontRemoved( false )
    , reliableKey( false )
    , frontPending( false )
    , isWritten( false )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CDRNDataGrid::CSubscriber::CSubscriber( void )
    : peerId( 0 )
    , storeIndex( DRN_INVALID_INDEX )
    , features( DRN_FEATURE_NONE )
    , format( DRN_GRIDFORMAT_VALUES )
    , needsSnapshot( true )
    , nextSeq( 1 )
    , lastReliableSeq( 0 )
    , unreliableFirst( false )
    , tokens()
    , defined()
    , writtenPosition( 0 )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CDRNDataGrid::CVote::CVote( void )
    : voteId( 0 )
    , proposerPeerId( 0 )
    , proposalId( 0 )
    , key()
    , value()
    , isRemoval( false )
    , deadline( 0 )
    , voters()
    , votes()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CDRNDataGrid::CDRNDataGrid( CDRNReplicator& replicator, const CDRNDataGridSettings& settings )
    : CDRNDataItem( replicator, ITEMKIND_GRID )
    , m_settings( settings )
    , m_validator( GUCEF_NULL )
    , m_defaultValidator()
    , m_store()
    , m_plan()
    , m_slots()
    , m_keyIndex()
    , m_keyCount( 0 )
    , m_subscribers()
    , m_nextSendTime( 0 )
    , m_sendPending( false )
    , m_defineIndices()
    , m_writtenKeys()
    , m_hasChanges( false )
    , m_commitNumber( 0 )
    , m_commitTime( 0 )
    , m_bytesSent( 0 )
    , m_deltasSent( 0 )
    , m_txValue()
    , m_hasLostPrecision( false )
    , m_hasRefusedSize( false )
    , m_hasLargeValue( false )
    , m_ackWindow()
    , m_ackDue( false )
    , m_deltasSinceAck( 0 )
    , m_startSeq( 1 )
    , m_highestSeqSeen( 0 )
    , m_anySeqSeen( false )
    , m_lastReliableSeq( 0 )
    , m_inSnapshot( false )
    , m_snapshotJustCompleted( false )
    , m_hasSnapshotBegun( false )
    , m_snapshotSeq( 0 )
    , m_ageSeq( 0 )
    , m_bufferedDeltas()
    , m_bufferedCount( 0 )
    , m_bufferedBytes( 0 )
    , m_frontCommitNumber( 0 )
    , m_frontCommitTime( 0 )
    , m_deltasReceived( 0 )
    , m_resyncCount( 0 )
    , m_resyncDue( false )
    , m_nextResyncTime( 0 )
    , m_resyncDelay( 0 )
    , m_refusesKeys( false )
    , m_hasState( false )
    , m_frontPending()
    , m_updateTick( 0 )
    , m_updatedEventData()
    , m_rxScratch()
    , m_rxChanged()
    , m_readType( CORE::DATATABLE_TYPE_UNSUPPORTED )
    , m_rxKey()
    , m_nextRefusalLogTime( 0 )
    , m_refusalCount( 0 )
    , m_nextProposalId( 0 )
    , m_nextVoteId( 0 )
    , m_votes()
    , m_openProposals()
    , m_openVotes()
{GUCEF_TRACE;

    RegisterEvents();
    m_name = settings.m_name;
}

/*-------------------------------------------------------------------------*/

CDRNDataGrid::~CDRNDataGrid()
{GUCEF_TRACE;

    for ( UInt32 i=0; i<m_subscribers.size(); ++i )
        GUCEF_DELETE m_subscribers[ i ];
    m_subscribers.clear();
    for ( UInt32 i=0; i<m_bufferedDeltas.size(); ++i )
        GUCEF_DELETE m_bufferedDeltas[ i ];
    m_bufferedDeltas.clear();
    for ( UInt32 i=0; i<m_votes.size(); ++i )
        GUCEF_DELETE m_votes[ i ];
    m_votes.clear();
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CDRNDataGrid::GetClassTypeName( void ) const
{GUCEF_TRACE;

    static const CORE::CString classTypeName = "GUCEF::DRN::CDRNDataGrid";
    return classTypeName;
}

/*-------------------------------------------------------------------------*/

const CDRNDataGridSettings&
CDRNDataGrid::GetSettings( void ) const
{GUCEF_TRACE;

    return m_settings;
}

/*-------------------------------------------------------------------------*/

void
CDRNDataGrid::SetNotifyMode( TDRNNotifyMode mode )
{GUCEF_TRACE;

    MT::CScopeMutex lock( GetSession().GetNode().GetLock() );
    m_settings.m_notify = mode;
}

/*-------------------------------------------------------------------------*/

void
CDRNDataGrid::SetWriteValidator( CIDRNWriteValidator* validator )
{GUCEF_TRACE;

    MT::CScopeMutex lock( GetSession().GetNode().GetLock() );
    m_validator = validator;
}

/*-------------------------------------------------------------------------*/

UInt32
CDRNDataGrid::GetLinkFeatures( UInt32 peerId ) const
{GUCEF_TRACE;

    const CDRNPeerLink* link = GetReplicator().GetLinkToPeer( peerId );
    return GUCEF_NULL == link ? DRN_FEATURE_NONE : link->GetFeatures();
}

/*-------------------------------------------------------------------------*/

CORE::TDataTableLogicalType
CDRNDataGrid::GetStoreType( CORE::TDataTableLogicalType valueType )
{GUCEF_TRACE;

    // a date or a time would come back as the number it is kept as
    if ( CORE::DATATABLE_TYPE_DATE == valueType || CORE::DATATABLE_TYPE_TIMESTAMP == valueType || !CDRNGridRunCodec::IsTypeKnown( valueType ) )
        return CORE::DATATABLE_TYPE_UNSUPPORTED;
    return valueType;
}

/*-------------------------------------------------------------------------*/

CDRNGridKeySettings
CDRNDataGrid::GetKeySettings( const CKeySlot& slot ) const
{GUCEF_TRACE;

    CDRNGridKeySettings settings;
    settings.m_quantisation = slot.quantisation;
    settings.m_reliable = m_settings.m_reliable || slot.reliableKey;
    if ( !m_settings.m_keyRanks.empty() )
    {
        const CDRNDataGridSettings::CKeyRank& rank = m_settings.GetKeyRank( slot.key );
        settings.m_weight = rank.weight;
        settings.m_group = rank.group;
    }
    return settings;
}

/*-------------------------------------------------------------------------*/

bool
CDRNDataGrid::MakePlan( CORE::CString& refusal )
{GUCEF_TRACE;

    CDRNDataGridSettings settings( m_settings );
    settings.m_valueType = GetStoreType( m_settings.m_valueType );
    if ( !m_isOrigin && settings.m_capacity > MinReplicaSlots )
        settings.m_capacity = MinReplicaSlots;    // that of a replica is the word of another member

    TDRNLinkPlanVector links;
    const CDRNNodeSettings& node = GetSession().GetNode().GetSettings();
    if ( CDRNPlanBuilder::BuildLinks( GetSession().GetSettings(), node.m_plan, links, refusal, &node ) &&
         CDRNPlanBuilder::BuildGrid( settings, settings.m_plan, node.m_plan, links, m_plan, refusal ) )
        return true;

    m_plan = CDRNGridPlan();
    m_plan.m_name = m_name;
    m_plan.m_capacity = settings.m_capacity;
    m_plan.m_valueType = settings.m_valueType;
    m_plan.m_quantisation = settings.m_defaultQuantisation;
    m_plan.m_reliable = settings.m_reliable;
    m_plan.m_sendIntervalUs = 0 != settings.m_sendRateHz ? 1000000 / settings.m_sendRateHz : 0;
    m_plan.m_maxBytesPerTick = 0 != settings.m_maxBytesPerTick ? settings.m_maxBytesPerTick : DRN_UNLIMITED;
    m_plan.m_maxBytesPerSecond = 0 != settings.m_maxBytesPerSecond ? settings.m_maxBytesPerSecond : DRN_UNLIMITED;
    return false;
}

/*-------------------------------------------------------------------------*/

TDRNGridKeyState
CDRNDataGrid::GetKeyState( const CKeySlot& slot ) const
{GUCEF_TRACE;

    // the key that another publisher had at the index says nothing about the one that this publisher has there
    if ( slot.used )
        return m_isOrigin || slot.isDefined ? DRN_GRIDKEY_KNOWN : DRN_GRIDKEY_UNKNOWN;
    return slot.isRefused ? DRN_GRIDKEY_REFUSED : DRN_GRIDKEY_UNKNOWN;
}

/*-------------------------------------------------------------------------*/

void
CDRNDataGrid::MakeStore( CORE::TDataTableLogicalType valueType )
{GUCEF_TRACE;

    CIDRNGridStorePtr before = m_store;
    m_plan.m_valueType = valueType;
    CIDRNMachineryPtr machinery( CDRNGlobal::Instance()->GetMachineryFactory().Create( m_plan.m_machinery ) );
    m_store = machinery.IsNULL() ? CDRNGridStoreSelector::Create( m_plan, true ) : machinery->CreateGridStore( m_plan );
    m_store->SetKeyLimit( GetMaxKeyCount() );
    m_store->SetReadType( m_readType );
    if ( before.IsNULL() )
        return;

    m_store->SetKeyCount( (UInt32) m_slots.size() );
    CORE::CVariant value;
    for ( UInt32 i=0; i<m_slots.size(); ++i )
    {
        const CKeySlot& slot = m_slots[ i ];
        m_store->SetKeyState( i, GetKeyState( slot ) );
        if ( !slot.used )
            continue;
        m_store->SetKeySettings( i, GetKeySettings( slot ) );
        if ( !before->IsWritten( i ) )
            continue;
        const bool hasValue = before->GetValue( i, value );
        if ( !m_store->TakeValue( i, value, !hasValue, before->GetRevision( i ), before->GetLastWriter( i ) ) )
        {
            // of another type than the others
            m_store = before;
            if ( before->GetPlan().m_valueType != CORE::DATATABLE_TYPE_UNSUPPORTED )
                MakeStore( CORE::DATATABLE_TYPE_UNSUPPORTED );
            else
                m_plan.m_valueType = CORE::DATATABLE_TYPE_UNSUPPORTED;
            return;
        }
        UInt32 sequence = 0;
        if ( before->GetSequence( i, sequence ) && !DRNIsNewerSequence( m_snapshotSeq, sequence ) )
            m_store->SetSequence( i, sequence );
    }
    m_store->BeginUpdate();
    for ( UInt32 i=0; i<m_subscribers.size(); ++i )
    {
        CSubscriber& subscriber = *m_subscribers[ i ];
        if ( subscriber.needsSnapshot )
        {
            subscriber.storeIndex = DRN_INVALID_INDEX;
            continue;
        }
        // it was told the type of the store before: with the type of every value it can read them
        subscriber.format = DRN_GRIDFORMAT_VALUES;
        subscriber.storeIndex = m_store->AddSubscriber( subscriber.format );
        m_sendPending = true;
    }
}

/*-------------------------------------------------------------------------*/

void
CDRNDataGrid::TakeAnyValue( void )
{GUCEF_TRACE;

    GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "DRNDataGrid(" << m_name << "): A value is not of the type " << CORE::DataTableLogicalTypeToString( m_store->GetPlan().m_valueType ) << " the grid was declared with, it takes any type from here on" );
    MakeStore( CORE::DATATABLE_TYPE_UNSUPPORTED );
}

/*-------------------------------------------------------------------------*/

bool
CDRNDataGrid::TakesValueOf( UInt32 peerId, const CORE::CVariant& value, const CDRNQuantisation& quantisation )
{GUCEF_TRACE;

    EnsureSlotCount( 0 );
    m_txValue = value;
    if ( !quantisation.IsFull() )
        CDRNVariantCodec::Quantise( m_txValue, quantisation );
    if ( m_store->CanHold( m_txValue ) )
        return true;

    ++m_refusalCount;
    const UInt64 now = CDRNClock::NowInMicroseconds();
    if ( now >= m_nextRefusalLogTime )
    {
        GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "DRNDataGrid(" << m_name << "): The value of member " << peerId << " is refused: the grid has values of the type " <<
            CORE::DataTableLogicalTypeToString( m_store->GetPlan().m_valueType ) << ". Refused since the last warning: " << m_refusalCount );
        m_nextRefusalLogTime = now + RefusalLogInterval;
        m_refusalCount = 0;
    }
    return false;
}

/*-------------------------------------------------------------------------*/

bool
CDRNDataGrid::HasMessageRoom( const CORE::CVariant& value )
{GUCEF_TRACE;

    if ( !value.IsString() && !value.IsBinary() )
        return true;
    const UInt32 limit = CDRNLinkReliability::GetMessageSizeLimit( GetSession().GetNode().GetSettings().m_securityPolicy.m_limits.m_maxMessageSize );
    const UInt32 size = value.ByteSize( false );
    if ( limit > MaxDeltaOverhead && size <= limit - MaxDeltaOverhead )
        return true;
    if ( !m_hasRefusedSize )
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "DRNDataGrid(" << m_name << "): A value of " << size << " bytes is refused, and so are other ones that a message of " << limit <<
            " bytes does not hold, from here on without another line" );
    m_hasRefusedSize = true;
    return false;
}

/*-------------------------------------------------------------------------*/

void
CDRNDataGrid::CheckPrecision( UInt32 index, const CORE::CVariant& value )
{GUCEF_TRACE;

    const CORE::TDataTableLogicalType type = m_store->GetPlan().m_valueType;
    if ( m_hasLostPrecision || ( CORE::DATATABLE_TYPE_FLOAT32 != type && CORE::DATATABLE_TYPE_FLOAT64 != type ) || GUCEF_DATATYPE_FLOAT32 == value.GetTypeId() )
        return;
    if ( GUCEF_DATATYPE_FLOAT64 == value.GetTypeId() )
    {
        const Float64 number = value.AsFloat64();
        if ( CORE::DATATABLE_TYPE_FLOAT64 == type || (Float64) (Float32) number == number || number != number )
            return;
    }
    else
    {
        // whole numbers, fractions and decimals: by their exact values
        CORE::CVariant kept;
        if ( !m_store->GetValue( index, kept ) || !CDRNGridKeyOrder::IsUsable( value ) || CDRNGridKeyOrder::IsSameKey( kept, value ) )
            return;
    }
    m_hasLostPrecision = true;
    GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "DRNDataGrid(" << m_name << "): " << value.AsString() << " is rounded to the type " << CORE::DataTableLogicalTypeToString( type ) <<
        " the grid was declared with, and so are other values from here on without another warning" );
}

/*-------------------------------------------------------------------------*/

void
CDRNDataGrid::EnsureSlotCount( UInt32 count )
{GUCEF_TRACE;

    if ( m_store.IsNULL() )
    {
        // CreateGrid() does not make a grid whose plan is refused; the settings of a replica are the word of another member
        CORE::CString refusal;
        if ( !MakePlan( refusal ) )
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, "DRNDataGrid(" << m_name << "): The grid goes on with the default plan. " << refusal );
        MakeStore( m_plan.m_valueType );
    }
    const UInt32 before = (UInt32) m_slots.size();
    if ( count <= before )
        return;

    // grows outside the hot path: at least doubles, for a replica not beyond the keys it takes
    UInt32 newSize = before * 2;
    if ( !m_isOrigin && newSize > GetMaxKeyCount() )
        newSize = GetMaxKeyCount();
    const UInt32 least = m_isOrigin ? m_settings.m_capacity : MinReplicaSlots;
    if ( newSize < least )
        newSize = least;
    if ( newSize < count )
        newSize = count;
    m_slots.resize( newSize );
    m_store->SetKeyCount( newSize );
    for ( UInt32 i=before; i<newSize; ++i )
        m_store->SetKeyState( i, DRN_GRIDKEY_UNKNOWN );
    for ( UInt32 i=0; i<m_subscribers.size(); ++i )
        m_subscribers[ i ]->defined.Resize( newSize );
    m_frontPending.reserve( newSize );
    m_updatedEventData.GetData().reserve( newSize );
    m_defineIndices.reserve( newSize );
}

/*-------------------------------------------------------------------------*/

bool
CDRNDataGrid::IsHostItem( void ) const
{GUCEF_TRACE;

    return DRN_AUTHORITY_OWNER != m_settings.m_authority;
}

/*-------------------------------------------------------------------------*/

UInt32
CDRNDataGrid::GetMaxKeyCount( void ) const
{GUCEF_TRACE;

    const UInt32 limit = GetSession().GetNode().GetSettings().m_securityPolicy.m_limits.m_maxGridKeys;
    return 0 == limit || limit > MaxKeyIndexCount ? MaxKeyIndexCount : limit;
}

/*-------------------------------------------------------------------------*/

bool
CDRNDataGrid::HasRoomForKey( const CORE::CVariant& key ) const
{GUCEF_TRACE;

    return m_keyCount < GetMaxKeyCount() || m_keyIndex.find( key ) != m_keyIndex.end();
}

/*-------------------------------------------------------------------------*/

void
CDRNDataGrid::ForgetKey( UInt32 index )
{GUCEF_TRACE;

    CKeySlot& slot = m_slots[ index ];
    if ( slot.used )
        m_keyIndex.erase( slot.key );
    const bool isPending = slot.frontPending;
    slot = CKeySlot();
    slot.frontPending = isPending;
    m_store->ResetKey( index );
    m_store->SetKeyState( index, DRN_GRIDKEY_UNKNOWN );
    for ( UInt32 i=0; i<m_subscribers.size(); ++i )
        m_subscribers[ i ]->defined.Remove( index );
}

/*-------------------------------------------------------------------------*/

void
CDRNDataGrid::SwapKeys( UInt32 first, UInt32 second )
{GUCEF_TRACE;

    const UInt32 indices[ 2 ] = { first, second };
    CKeySlot slots[ 2 ];
    CORE::CVariant values[ 2 ];
    bool isWritten[ 2 ];
    bool hasValue[ 2 ];
    bool hasSequence[ 2 ];
    UInt32 sequences[ 2 ] = { 0, 0 };
    UInt32 revisions[ 2 ];
    UInt32 writers[ 2 ];
    for ( UInt32 i=0; i<2; ++i )
    {
        slots[ i ] = m_slots[ indices[ i ] ];
        isWritten[ i ] = m_store->IsWritten( indices[ i ] );
        hasValue[ i ] = m_store->GetValue( indices[ i ], values[ i ] );
        hasSequence[ i ] = m_store->GetSequence( indices[ i ], sequences[ i ] );
        revisions[ i ] = m_store->GetRevision( indices[ i ] );
        writers[ i ] = m_store->GetLastWriter( indices[ i ] );
        ForgetKey( indices[ i ] );
    }
    for ( UInt32 i=0; i<2; ++i )
    {
        const UInt32 index = indices[ 1 - i ];
        CKeySlot& slot = m_slots[ index ];
        const bool isPending = slot.frontPending;
        slot = slots[ i ];
        slot.frontPending = isPending;
        slot.isWritten = false;
        if ( !slot.used )
            continue;
        m_keyIndex[ slot.key ] = index;
        m_store->SetKeySettings( index, GetKeySettings( slot ) );
        m_store->SetKeyState( index, GetKeyState( slot ) );
        if ( !isWritten[ i ] )
            continue;
        m_store->TakeValue( index, values[ i ], !hasValue[ i ], revisions[ i ], writers[ i ] );
        if ( hasSequence[ i ] && !DRNIsNewerSequence( m_snapshotSeq, sequences[ i ] ) )
            m_store->SetSequence( index, sequences[ i ] );
        NoteWritten( index );
        MarkFrontPending( index );
    }
}

/*-------------------------------------------------------------------------*/

void
CDRNDataGrid::NoteWritten( UInt32 index )
{GUCEF_TRACE;

    CKeySlot& slot = m_slots[ index ];
    if ( slot.isWritten )
        return;
    slot.isWritten = true;
    if ( !m_subscribers.empty() )
        m_writtenKeys.push_back( index );
}

/*-------------------------------------------------------------------------*/

UInt32
CDRNDataGrid::AddKey( const CORE::CVariant& key, UInt32 index, bool reliableKey, const CDRNQuantisation& quantisation )
{GUCEF_TRACE;

    TKeyIndexMap::const_iterator i = m_keyIndex.find( key );
    const UInt32 known = i != m_keyIndex.end() ? (*i).second : InvalidKeyIndex;
    if ( InvalidKeyIndex == index )
    {
        if ( InvalidKeyIndex != known )
            return known;
        index = m_keyCount;
    }

    EnsureSlotCount( index + 1 );
    if ( index >= m_keyCount )
        m_keyCount = index + 1;
    if ( InvalidKeyIndex != known && known != index )
        SwapKeys( known, index );   // the publisher counts the keys in another way

    CKeySlot& slot = m_slots[ index ];
    if ( slot.used && slot.key.GetTypeId() == key.GetTypeId() && CDRNGridKeyOrder::IsSameKey( slot.key, key ) )
    {
        if ( slot.reliableKey == reliableKey && slot.quantisation.floatPrecision == quantisation.floatPrecision && slot.quantisation.intBits == quantisation.intBits )
        {
            slot.isDefined = true;
            m_store->SetKeyState( index, DRN_GRIDKEY_KNOWN );
            return index;
        }
    }
    else
    {
        ForgetKey( index );
    }
    slot.key = key;
    slot.used = true;
    slot.isDefined = true;
    slot.reliableKey = reliableKey;
    slot.quantisation = quantisation;
    m_keyIndex[ key ] = index;
    m_store->SetKeySettings( index, GetKeySettings( slot ) );
    m_store->SetKeyState( index, DRN_GRIDKEY_KNOWN );
    return index;
}

/*-------------------------------------------------------------------------*/

void
CDRNDataGrid::MarkFrontPending( UInt32 index )
{GUCEF_TRACE;

    CKeySlot& slot = m_slots[ index ];
    if ( !slot.frontPending )
    {
        slot.frontPending = true;
        m_frontPending.push_back( index );
    }
}

/*-------------------------------------------------------------------------*/

void
CDRNDataGrid::TakeFrontValue( UInt32 index )
{GUCEF_TRACE;

    CKeySlot& slot = m_slots[ index ];
    slot.frontRemoved = !m_store->GetValue( index, slot.frontValue );
    slot.frontRevision = m_store->GetRevision( index );
    slot.frontWriter = m_store->GetLastWriter( index );
    slot.frontSendTime = slot.changeSendTime;
}

/*-------------------------------------------------------------------------*/

bool
CDRNDataGrid::ApplyWrite( UInt32 index, const CORE::CVariant& value, bool remove, UInt32 writerPeerId )
{GUCEF_TRACE;

    CKeySlot& slot = m_slots[ index ];
    if ( remove )
    {
        if ( !m_store->HasValue( index ) )
            return true;
        m_store->RemoveValue( index, writerPeerId );
    }
    else
    {
        if ( !HasMessageRoom( value ) )
            return false;
        const CORE::CVariant* written = &value;
        if ( !slot.quantisation.IsFull() )
        {
            m_txValue = value;
            CDRNVariantCodec::Quantise( m_txValue, slot.quantisation );
            written = &m_txValue;
        }
        bool isChange = false;
        if ( !m_store->SetOtherValue( index, *written, writerPeerId, isChange ) )
        {
            TakeAnyValue();
            if ( !m_store->SetOtherValue( index, *written, writerPeerId, isChange ) )
                return false;
        }
        if ( !isChange )
            return true;
        if ( slot.quantisation.IsFull() )
            CheckPrecision( index, value );
    }
    slot.changeSendTime = GetReplicator().GetTickSessionTime();
    m_hasChanges = true;
    NoteWritten( index );
    MarkFrontPending( index );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CDRNDataGrid::SetValue( const CORE::CVariant& key, const CORE::CVariant& value )
{GUCEF_TRACE;

    MT::CScopeMutex lock( GetSession().GetNode().GetLock() );
    if ( m_removed )
        return false;
    if ( !CDRNGridKeyOrder::IsUsable( key ) )
        return false;
    if ( !m_isOrigin )
        return Propose( key, value, false );
    if ( IsHostItem() && GetReplicator().IsSuspended() )
        return false;

    UInt32 index = AddKey( key, InvalidKeyIndex, m_settings.IsReliableKey( key ), m_settings.GetQuantisation( key ) );
    return ApplyWrite( index, value, false, GetReplicator().GetLocalPeerId() );
}

/*-------------------------------------------------------------------------*/

bool
CDRNDataGrid::SetValueByIndex( UInt32 index, const CORE::CVariant& value )
{GUCEF_TRACE;

    MT::CScopeMutex lock( GetSession().GetNode().GetLock() );
    if ( index >= m_keyCount || !m_slots[ index ].used || m_removed )
        return false;
    if ( !m_isOrigin )
        return Propose( m_slots[ index ].key, value, false );
    if ( IsHostItem() && GetReplicator().IsSuspended() )
        return false;
    return ApplyWrite( index, value, false, GetReplicator().GetLocalPeerId() );
}

/*-------------------------------------------------------------------------*/

bool
CDRNDataGrid::RemoveKey( const CORE::CVariant& key )
{GUCEF_TRACE;

    MT::CScopeMutex lock( GetSession().GetNode().GetLock() );
    if ( m_removed )
        return false;
    if ( !CDRNGridKeyOrder::IsUsable( key ) )
        return false;
    if ( !m_isOrigin )
        return Propose( key, CORE::CVariant::Empty, true );
    if ( IsHostItem() && GetReplicator().IsSuspended() )
        return false;

    TKeyIndexMap::const_iterator i = m_keyIndex.find( key );
    if ( i == m_keyIndex.end() )
        return false;
    return ApplyWrite( (*i).second, CORE::CVariant::Empty, true, GetReplicator().GetLocalPeerId() );
}

/*-------------------------------------------------------------------------*/

bool
CDRNDataGrid::GetValue( const CORE::CVariant& key, CORE::CVariant& value ) const
{GUCEF_TRACE;

    if ( !CDRNGridKeyOrder::IsUsable( key ) )
        return false;

    MT::CScopeMutex lock( GetSession().GetNode().GetLock() );
    TKeyIndexMap::const_iterator i = m_keyIndex.find( key );
    if ( i == m_keyIndex.end() )
        return false;
    return GetValueByIndex( (*i).second, value );
}

/*-------------------------------------------------------------------------*/

bool
CDRNDataGrid::GetValueByIndex( UInt32 index, CORE::CVariant& value ) const
{GUCEF_TRACE;

    MT::CScopeMutex lock( GetSession().GetNode().GetLock() );
    if ( index >= m_keyCount )
        return false;
    const CKeySlot& slot = m_slots[ index ];
    if ( !slot.used )
        return false;
    if ( m_isOrigin )
        return m_store->GetValue( index, value );
    if ( slot.frontRemoved || 0 == slot.updateTick )
        return false;
    value = slot.frontValue;
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CDRNDataGrid::HasKey( const CORE::CVariant& key ) const
{GUCEF_TRACE;

    if ( !CDRNGridKeyOrder::IsUsable( key ) )
        return false;

    MT::CScopeMutex lock( GetSession().GetNode().GetLock() );
    TKeyIndexMap::const_iterator i = m_keyIndex.find( key );
    if ( i == m_keyIndex.end() )
        return false;
    const CKeySlot& slot = m_slots[ (*i).second ];
    if ( m_isOrigin )
        return m_store->HasValue( (*i).second );
    return !slot.frontRemoved && 0 != slot.updateTick;
}

/*-------------------------------------------------------------------------*/

UInt32
CDRNDataGrid::GetKeyIndex( const CORE::CVariant& key ) const
{GUCEF_TRACE;

    if ( !CDRNGridKeyOrder::IsUsable( key ) )
        return InvalidKeyIndex;

    MT::CScopeMutex lock( GetSession().GetNode().GetLock() );
    TKeyIndexMap::const_iterator i = m_keyIndex.find( key );
    if ( i == m_keyIndex.end() )
        return InvalidKeyIndex;
    return (*i).second;
}

/*-------------------------------------------------------------------------*/

UInt32
CDRNDataGrid::GetOrAddKeyIndex( const CORE::CVariant& key )
{GUCEF_TRACE;

    if ( !CDRNGridKeyOrder::IsUsable( key ) )
        return InvalidKeyIndex;

    MT::CScopeMutex lock( GetSession().GetNode().GetLock() );
    if ( !m_isOrigin )
    {
        TKeyIndexMap::const_iterator i = m_keyIndex.find( key );
        if ( i == m_keyIndex.end() )
            return InvalidKeyIndex;
        return (*i).second;
    }
    return AddKey( key, InvalidKeyIndex, m_settings.IsReliableKey( key ), m_settings.GetQuantisation( key ) );
}

/*-------------------------------------------------------------------------*/

CORE::CVariant
CDRNDataGrid::GetKeyByIndex( UInt32 index ) const
{GUCEF_TRACE;

    MT::CScopeMutex lock( GetSession().GetNode().GetLock() );
    if ( index >= m_keyCount || !m_slots[ index ].used )
        return CORE::CVariant::Empty;
    return m_slots[ index ].key;
}

/*-------------------------------------------------------------------------*/

UInt32
CDRNDataGrid::GetKeyCount( void ) const
{GUCEF_TRACE;

    MT::CScopeMutex lock( GetSession().GetNode().GetLock() );
    UInt32 count = 0;
    for ( UInt32 i=0; i<m_keyCount; ++i )
    {
        const CKeySlot& slot = m_slots[ i ];
        if ( !slot.used )
            continue;
        if ( m_isOrigin ? m_store->HasValue( i ) : ( !slot.frontRemoved && 0 != slot.updateTick ) )
            ++count;
    }
    return count;
}

/*-------------------------------------------------------------------------*/

void
CDRNDataGrid::GetKeys( GUCEF::vector< CORE::CVariant >& keys ) const
{GUCEF_TRACE;

    MT::CScopeMutex lock( GetSession().GetNode().GetLock() );
    keys.clear();
    for ( UInt32 i=0; i<m_keyCount; ++i )
    {
        const CKeySlot& slot = m_slots[ i ];
        if ( !slot.used )
            continue;
        if ( m_isOrigin ? m_store->HasValue( i ) : ( !slot.frontRemoved && 0 != slot.updateTick ) )
            keys.push_back( slot.key );
    }
}

/*-------------------------------------------------------------------------*/

UInt32
CDRNDataGrid::GetKeyIndexCount( void ) const
{GUCEF_TRACE;

    MT::CScopeMutex lock( GetSession().GetNode().GetLock() );
    return m_keyCount;
}

/*-------------------------------------------------------------------------*/

bool
CDRNDataGrid::CopyRow( UInt32 index, bool includeRemoved, CDRNDataGridRow& row ) const
{
    const CKeySlot& slot = m_slots[ index ];
    if ( !slot.used )
        return false;
    const UInt32 revision = m_isOrigin ? m_store->GetRevision( index ) : slot.frontRevision;
    if ( 0 == revision )
        return false;
    const bool hasValue = m_isOrigin ? m_store->HasValue( index ) : ( !slot.frontRemoved && 0 != slot.updateTick );
    if ( !hasValue && !includeRemoved )
        return false;
    row.SetKey( slot.key );
    if ( hasValue )
    {
        if ( m_isOrigin )
        {
            CORE::CVariant value;
            m_store->GetValue( index, value );
            row.SetValue( value );
        }
        else
        {
            row.SetValue( slot.frontValue );
        }
    }
    row.SetHasValue( hasValue );
    row.SetRevision( revision );
    row.SetLastWriter( m_isOrigin ? m_store->GetLastWriter( index ) : slot.frontWriter );
    row.SetLastChangeSendTime( m_isOrigin ? slot.changeSendTime : slot.frontSendTime );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CDRNDataGrid::GetRows( UInt32 firstIndex, UInt32 indexCount, bool includeRemoved, TDRNDataGridRowVector& rows, UInt32& rowCount, UInt32& updateTick ) const
{GUCEF_TRACE;

    rowCount = 0;
    MT::CScopeMutex lock( GetSession().GetNode().GetLock() );
    updateTick = m_updateTick;
    if ( firstIndex >= m_keyCount )
        return false;
    const UInt32 endIndex = indexCount < m_keyCount - firstIndex ? firstIndex + indexCount : m_keyCount;
    for ( UInt32 i=firstIndex; i<endIndex; ++i )
    {
        if ( rowCount == (UInt32) rows.size() )
            rows.push_back( CDRNDataGridRow() );
        if ( CopyRow( i, includeRemoved, rows[ rowCount ] ) )
            ++rowCount;
    }
    return endIndex < m_keyCount;
}

/*-------------------------------------------------------------------------*/

UInt32
CDRNDataGrid::GetRowsOfKeys( const GUCEF::vector< CORE::CVariant >& keys, UInt32 firstKey, UInt32 maxRowCount, bool includeRemoved, TDRNDataGridRowVector& rows, UInt32& rowCount, UInt32& updateTick ) const
{GUCEF_TRACE;

    rowCount = 0;
    MT::CScopeMutex lock( GetSession().GetNode().GetLock() );
    updateTick = m_updateTick;
    UInt32 next = firstKey;
    for ( ; next<(UInt32) keys.size() && rowCount<maxRowCount; ++next )
    {
        if ( !CDRNGridKeyOrder::IsUsable( keys[ next ] ) )
            continue;
        TKeyIndexMap::const_iterator i = m_keyIndex.find( keys[ next ] );
        if ( i == m_keyIndex.end() )
            continue;
        if ( rowCount == (UInt32) rows.size() )
            rows.push_back( CDRNDataGridRow() );
        if ( CopyRow( (*i).second, includeRemoved, rows[ rowCount ] ) )
            ++rowCount;
    }
    return next;
}

/*-------------------------------------------------------------------------*/

UInt32
CDRNDataGrid::GetRevision( UInt32 index ) const
{GUCEF_TRACE;

    MT::CScopeMutex lock( GetSession().GetNode().GetLock() );
    if ( index >= m_keyCount )
        return 0;
    return m_isOrigin ? m_store->GetRevision( index ) : m_slots[ index ].frontRevision;
}

/*-------------------------------------------------------------------------*/

UInt32
CDRNDataGrid::GetLastChangeTick( UInt32 index ) const
{GUCEF_TRACE;

    MT::CScopeMutex lock( GetSession().GetNode().GetLock() );
    if ( index >= m_keyCount )
        return 0;
    return m_slots[ index ].updateTick;
}

/*-------------------------------------------------------------------------*/

UInt64
CDRNDataGrid::GetLastChangeSendTime( UInt32 index ) const
{GUCEF_TRACE;

    MT::CScopeMutex lock( GetSession().GetNode().GetLock() );
    if ( index >= m_keyCount )
        return 0;
    return m_isOrigin ? m_slots[ index ].changeSendTime : m_slots[ index ].frontSendTime;
}

/*-------------------------------------------------------------------------*/

UInt32
CDRNDataGrid::GetLastWriter( UInt32 index ) const
{GUCEF_TRACE;

    MT::CScopeMutex lock( GetSession().GetNode().GetLock() );
    if ( index >= m_keyCount )
        return 0;
    return m_isOrigin ? m_store->GetLastWriter( index ) : m_slots[ index ].frontWriter;
}

/*-------------------------------------------------------------------------*/

UInt32
CDRNDataGrid::GetUpdateTick( void ) const
{GUCEF_TRACE;

    MT::CScopeMutex lock( GetSession().GetNode().GetLock() );
    return m_updateTick;
}

/*-------------------------------------------------------------------------*/

void
CDRNDataGrid::GetChangedSince( UInt32 updateTick, TDRNKeyIndexVector& indices ) const
{GUCEF_TRACE;

    MT::CScopeMutex lock( GetSession().GetNode().GetLock() );
    indices.clear();
    for ( UInt32 i=0; i<m_keyCount; ++i )
    {
        const CKeySlot& slot = m_slots[ i ];
        if ( slot.used && 0 != slot.updateTick && DRNIsNewerSequence( slot.updateTick, updateTick ) )
            indices.push_back( i );
    }
}

/*-------------------------------------------------------------------------*/

UInt64
CDRNDataGrid::GetBytesSent( void ) const
{GUCEF_TRACE;

    MT::CScopeMutex lock( GetSession().GetNode().GetLock() );
    return m_bytesSent;
}

/*-------------------------------------------------------------------------*/

UInt64
CDRNDataGrid::GetDeltasSent( void ) const
{GUCEF_TRACE;

    MT::CScopeMutex lock( GetSession().GetNode().GetLock() );
    return m_deltasSent;
}

/*-------------------------------------------------------------------------*/

UInt64
CDRNDataGrid::GetDeltasReceived( void ) const
{GUCEF_TRACE;

    MT::CScopeMutex lock( GetSession().GetNode().GetLock() );
    return m_deltasReceived;
}

/*-------------------------------------------------------------------------*/

UInt32
CDRNDataGrid::GetResyncCount( void ) const
{GUCEF_TRACE;

    MT::CScopeMutex lock( GetSession().GetNode().GetLock() );
    return m_resyncCount;
}

/*-------------------------------------------------------------------------*/

UInt32
CDRNDataGrid::GetCommitNumber( void ) const
{GUCEF_TRACE;

    MT::CScopeMutex lock( GetSession().GetNode().GetLock() );
    return m_isOrigin ? m_commitNumber : m_frontCommitNumber;
}

/*-------------------------------------------------------------------------*/

UInt64
CDRNDataGrid::GetCommitTime( void ) const
{GUCEF_TRACE;

    MT::CScopeMutex lock( GetSession().GetNode().GetLock() );
    return m_isOrigin ? m_commitTime : m_frontCommitTime;
}

/*-------------------------------------------------------------------------*/

void
CDRNDataGrid::RequestResync( void )
{GUCEF_TRACE;

    MT::CScopeMutex lock( GetSession().GetNode().GetLock() );
    if ( m_isOrigin || m_removed || !m_subscribeSent )
        return;
    ++m_resyncCount;
    GetReplicator().Resubscribe( *this );
}

/*-------------------------------------------------------------------------*/

void
CDRNDataGrid::ClearBufferedDeltas( void )
{GUCEF_TRACE;

    for ( UInt32 i=0; i<m_bufferedCount; ++i )
        m_bufferedDeltas[ i ]->SetDataSize( 0 );
    m_bufferedCount = 0;
    m_bufferedBytes = 0;
}

/*-------------------------------------------------------------------------*/

bool
CDRNDataGrid::IsAnswered( void ) const
{GUCEF_TRACE;

    return m_snapshotComplete || m_inSnapshot;
}

/*-------------------------------------------------------------------------*/

void
CDRNDataGrid::OnResubscribe( void )
{GUCEF_TRACE;

    CDRNDataItem::OnResubscribe();
    m_resyncDue = false;
    m_inSnapshot = false;
    m_snapshotJustCompleted = false;
    m_ackDue = false;
    m_deltasSinceAck = 0;
    m_ackWindow.Reset();
    ClearBufferedDeltas();
}

/*-------------------------------------------------------------------------*/

void
CDRNDataGrid::WriteSubscribeParams( CDRNWireWriter& writer )
{GUCEF_TRACE;

    // the publisher numbers its deltas from here on: older ones still on the way are recognised as stale
    if ( m_anySeqSeen )
        m_startSeq = m_highestSeqSeen + 0x10000;
    else
        m_startSeq = (UInt32) ( CDRNClock::NowInMicroseconds() & 0x3FFFFFFF ) + 1;
    m_anySeqSeen = true;
    m_highestSeqSeen = m_startSeq;
    m_snapshotSeq = m_startSeq;
    m_ageSeq = m_startSeq;
    m_hasSnapshotBegun = false;
    writer.WriteUInt32( m_startSeq );
}

/*-------------------------------------------------------------------------*/

bool
CDRNDataGrid::IsExpectedPublicData( UInt8 lane, UInt8 msgClass, UInt32 opcode, const CDRNWireReader& body ) const
{GUCEF_TRACE;

    // what SendBoundary, SendKeyDefines and SendDeltaMessages send: boundaries and key definitions on lane 0; deltas
    // reliable on lane 0, unreliable (neither reliable nor part of a snapshot) on lane 3 of a grid that is not reliable
    if ( DRN_MSGCLASS_REPL != msgClass )
        return false;
    switch ( opcode )
    {
        case DRN_REPL_SNAPSHOT_BEGIN:
        case DRN_REPL_SNAPSHOT_END:
        case DRN_REPL_KEY_DEFINE:
            return DRN_LANE_RELIABLE_ORDERED == lane;
        case DRN_REPL_GRID_DELTA:
        {
            CDRNWireReader reader( body );
            UInt32 seq = 0;
            UInt8 flags = 0;
            if ( !reader.ReadVarUInt32( seq ) || !reader.ReadUInt8( flags ) )
                return false;
            bool reliable = 0 != ( flags & DeltaFlagReliable );
            bool snapshot = 0 != ( flags & DeltaFlagSnapshot );
            if ( DRN_LANE_RELIABLE_ORDERED == lane )
                return reliable;
            if ( DRN_LANE_UNRELIABLE == lane )
                return !m_settings.m_reliable && !reliable && !snapshot;
            return false;
        }
        default:
            return false;
    }
}

/*-------------------------------------------------------------------------*/

void
CDRNDataGrid::OnRemoved( void )
{GUCEF_TRACE;

    CDRNDataItem::OnRemoved();
    while ( !m_votes.empty() )
        EvaluateVote( 0, false, true );
}

/*-------------------------------------------------------------------------*/

void
CDRNDataGrid::WriteAnnounceSettings( CDRNWireWriter& writer, bool isExtended ) const
{GUCEF_TRACE;

    UInt8 flags = 0;
    if ( m_settings.m_reliable )
        flags |= AnnounceFlagReliable;
    if ( m_settings.m_deltaAgainstAck )
        flags |= AnnounceFlagDeltaAgainstAck;
    if ( m_settings.m_snapshotOnSubscribe )
        flags |= AnnounceFlagSnapshot;
    if ( DRN_PROTECTION_PUBLIC == m_protectionClass )
        flags |= AnnounceFlagPublic;
    writer.WriteUInt8( (UInt8) m_settings.m_authority );
    writer.WriteUInt8( flags );
    writer.WriteVarUInt32( m_settings.m_sendRateHz );
    writer.WriteVarUInt32( m_settings.m_maxBytesPerTick );
    writer.WriteVarUInt32( m_settings.m_capacity );
    writer.WriteFloat32( m_settings.m_priority );
    if ( !isExtended )
        return;

    // what a member needs to go on with the grid as the host
    writer.WriteUInt8( m_settings.m_keepOnHostLoss ? AnnounceMoreKeepOnHostLoss : 0 );
    writer.WriteVarInt32( m_settings.m_defaultQuantisation.floatPrecision );
    writer.WriteVarUInt32( m_settings.m_defaultQuantisation.intBits );
    writer.WriteVarUInt32( (UInt32) m_settings.m_quantisation.size() );
    for ( UInt32 i=0; i<m_settings.m_quantisation.size(); ++i )
    {
        CDRNVariantCodec::Write( writer, m_settings.m_quantisation[ i ].key );
        writer.WriteVarInt32( m_settings.m_quantisation[ i ].quantisation.floatPrecision );
        writer.WriteVarUInt32( m_settings.m_quantisation[ i ].quantisation.intBits );
    }
    writer.WriteVarUInt32( (UInt32) m_settings.m_reliableKeys.size() );
    for ( UInt32 i=0; i<m_settings.m_reliableKeys.size(); ++i )
        CDRNVariantCodec::Write( writer, m_settings.m_reliableKeys[ i ] );
    writer.WriteUInt8( (UInt8) m_settings.m_votePolicy.rule );
    writer.WriteFloat32( m_settings.m_votePolicy.quorumFraction );
    writer.WriteVarUInt32( m_settings.m_votePolicy.timeoutMs );
    writer.WriteBool( m_settings.m_votePolicy.proposerVoteCounts );
    const UInt8 typeTag = CDRNGridRunCodec::TypeToTag( m_store.IsNULL() ? m_settings.m_valueType : m_store->GetPlan().m_valueType );
    if ( m_settings.m_keyRanks.empty() && 0 == typeTag )
        return;
    writer.WriteVarUInt32( (UInt32) m_settings.m_keyRanks.size() );
    for ( UInt32 i=0; i<m_settings.m_keyRanks.size(); ++i )
    {
        CDRNVariantCodec::Write( writer, m_settings.m_keyRanks[ i ].key );
        writer.WriteFloat32( m_settings.m_keyRanks[ i ].weight );
        writer.WriteVarUInt32( m_settings.m_keyRanks[ i ].group );
    }
    writer.WriteUInt8( typeTag );
}

/*-------------------------------------------------------------------------*/

bool
CDRNDataGrid::ReadAnnounceSettings( CDRNWireReader& reader, bool isExtended )
{GUCEF_TRACE;

    UInt8 authority = 0;
    UInt8 flags = 0;
    UInt32 sendRateHz = m_settings.m_sendRateHz;
    UInt32 maxBytesPerTick = m_settings.m_maxBytesPerTick;
    UInt32 capacity = m_settings.m_capacity;
    Float32 priority = m_settings.m_priority;
    if ( !reader.ReadUInt8( authority ) || !reader.ReadUInt8( flags ) || !reader.ReadVarUInt32( sendRateHz ) ||
         !reader.ReadVarUInt32( maxBytesPerTick ) || !reader.ReadVarUInt32( capacity ) || !reader.ReadFloat32( priority ) )
        return false;
    if ( !TakePriority( priority, m_settings.m_priority ) )
        return false;

    const UInt32 maxKeyCount = GetMaxKeyCount();
    if ( isExtended )
    {
        UInt8 more = 0;
        UInt32 count = 0;
        CDRNDataGridSettings::CKeyQuantisation entry;
        if ( !reader.ReadUInt8( more ) || !reader.ReadVarInt32( m_settings.m_defaultQuantisation.floatPrecision ) ||
             !reader.ReadVarUInt32( m_settings.m_defaultQuantisation.intBits ) || !reader.ReadVarUInt32( count ) || count > maxKeyCount )
            return false;
        m_settings.m_keepOnHostLoss = 0 != ( more & AnnounceMoreKeepOnHostLoss );
        for ( UInt32 i=0; i<count; ++i )
        {
            if ( !CDRNVariantCodec::Read( reader, entry.key ) || !reader.ReadVarInt32( entry.quantisation.floatPrecision ) || !reader.ReadVarUInt32( entry.quantisation.intBits ) )
                return false;
            m_settings.m_quantisation.push_back( entry );
        }
        if ( !reader.ReadVarUInt32( count ) || count > maxKeyCount )
            return false;
        for ( UInt32 i=0; i<count; ++i )
        {
            if ( !CDRNVariantCodec::Read( reader, entry.key ) )
                return false;
            m_settings.m_reliableKeys.push_back( entry.key );
        }
        UInt8 rule = 0;
        CDRNVotePolicy& policy = m_settings.m_votePolicy;
        if ( !reader.ReadUInt8( rule ) || rule > CDRNVotePolicy::VOTERULE_QUORUM || !reader.ReadFloat32( policy.quorumFraction ) ||
             policy.quorumFraction != policy.quorumFraction || !reader.ReadVarUInt32( policy.timeoutMs ) || !reader.ReadBool( policy.proposerVoteCounts ) )
            return false;
        policy.rule = (CDRNVotePolicy::TVoteRule) rule;

        if ( reader.GetRemaining() > 0 )
        {
            CDRNDataGridSettings::CKeyRank rank;
            if ( !reader.ReadVarUInt32( count ) || count > maxKeyCount )
                return false;
            for ( UInt32 i=0; i<count; ++i )
            {
                if ( !CDRNVariantCodec::Read( reader, rank.key ) || !reader.ReadFloat32( rank.weight ) || 0.0f != rank.weight - rank.weight || !reader.ReadVarUInt32( rank.group ) )
                    return false;
                m_settings.m_keyRanks.push_back( rank );
            }
            UInt8 typeTag = 0;
            if ( reader.GetRemaining() > 0 && reader.ReadUInt8( typeTag ) )
                m_settings.m_valueType = CDRNGridRunCodec::TagToType( typeTag );
        }
    }

    m_settings.m_name = m_name;
    m_settings.m_authority = authority <= DRN_AUTHORITY_PROPOSAL_VOTE ? (TDRNAuthority) authority : DRN_AUTHORITY_HOST;
    m_settings.m_reliable = 0 != ( flags & AnnounceFlagReliable );
    m_settings.m_deltaAgainstAck = 0 != ( flags & AnnounceFlagDeltaAgainstAck );
    m_settings.m_snapshotOnSubscribe = 0 != ( flags & AnnounceFlagSnapshot );
    SetProtectionClass( 0 != ( flags & AnnounceFlagPublic ) ? DRN_PROTECTION_PUBLIC : DRN_PROTECTION_CONFIDENTIAL );
    m_settings.m_protection = m_protectionClass;
    m_settings.m_sendRateHz = sendRateHz;
    m_settings.m_maxBytesPerTick = maxBytesPerTick;
    m_settings.m_capacity = capacity > maxKeyCount ? maxKeyCount : capacity;
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CDRNDataGrid::IsDue( UInt64 nodeNow ) const
{GUCEF_TRACE;

    return !m_subscribers.empty() && ( m_sendPending || nodeNow >= m_nextSendTime );
}

/*-------------------------------------------------------------------------*/

Float32
CDRNDataGrid::GetPriority( void ) const
{GUCEF_TRACE;
    return m_settings.m_priority;
}

/*-------------------------------------------------------------------------*/

CDRNDataGrid::CSubscriber*
CDRNDataGrid::FindSubscriber( UInt32 peerId ) const
{GUCEF_TRACE;
    for ( UInt32 i=0; i<m_subscribers.size(); ++i )
        if ( m_subscribers[ i ]->peerId == peerId )
            return m_subscribers[ i ];
    return GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

UInt32
CDRNDataGrid::GetSubscriberPeerId( UInt32 index ) const
{GUCEF_TRACE;
    return index < m_subscribers.size() ? m_subscribers[ index ]->peerId : 0;
}

/*-------------------------------------------------------------------------*/

bool
CDRNDataGrid::OnSubscriberAdded( UInt32 peerId, UInt32 /* flags */, CDRNWireReader& params )
{GUCEF_TRACE;

    UInt32 startSeq = 1;
    if ( !params.ReadUInt32( startSeq ) )
        return false;

    CSubscriber* subscriber = FindSubscriber( peerId );
    if ( GUCEF_NULL == subscriber )
    {
        subscriber = GUCEF_NEW CSubscriber();
        subscriber->peerId = peerId;
        m_subscribers.push_back( subscriber );
    }
    EnsureSlotCount( 1 );
    subscriber->defined.Resize( (UInt32) m_slots.size() );
    subscriber->nextSeq = startSeq;
    subscriber->lastReliableSeq = startSeq;
    subscriber->needsSnapshot = true;
    subscriber->unreliableFirst = false;
    m_subscriberCount = (UInt32) m_subscribers.size();
    m_sendPending = true;
    return true;
}

/*-------------------------------------------------------------------------*/

void
CDRNDataGrid::OnSubscriberRemoved( UInt32 peerId )
{GUCEF_TRACE;

    for ( UInt32 i=0; i<m_subscribers.size(); ++i )
    {
        if ( m_subscribers[ i ]->peerId == peerId )
        {
            if ( DRN_INVALID_INDEX != m_subscribers[ i ]->storeIndex )
                m_store->RemoveSubscriber( m_subscribers[ i ]->storeIndex );
            GUCEF_DELETE m_subscribers[ i ];
            m_subscribers.erase( m_subscribers.begin() + i );
            break;
        }
    }
    m_subscriberCount = (UInt32) m_subscribers.size();

    // the member no longer votes
    for ( UInt32 v=0; v<m_votes.size(); )
    {
        CVote* vote = m_votes[ v ];
        for ( UInt32 n=0; n<vote->voters.size(); ++n )
        {
            if ( vote->voters[ n ] == peerId )
            {
                vote->voters.erase( vote->voters.begin() + n );
                vote->votes.erase( vote->votes.begin() + n );
                break;
            }
        }
        if ( !EvaluateVote( v, false, false ) )
            ++v;
    }
}

/*-------------------------------------------------------------------------*/

UInt64
CDRNDataGrid::GetResendTimeout( UInt32 peerId ) const
{GUCEF_TRACE;
    CDRNPeerLink* link = GetReplicator().GetLinkToPeer( peerId );
    if ( GUCEF_NULL == link )
        return MinResendTimeout;
    CDRNLatencyInfo info;
    link->GetLatencyInfo( info );
    UInt64 timeout = 2 * (UInt64) info.smoothedRtt + 4 * (UInt64) info.rttVariance;
    timeout += 2 * m_plan.m_sendIntervalUs;
    return timeout < MinResendTimeout ? MinResendTimeout : timeout;
}

/*-------------------------------------------------------------------------*/

bool
CDRNDataGrid::OnSendTick( UInt64 nodeNow )
{GUCEF_TRACE;
    bool allSent = true;
    if ( !m_isOrigin && !m_snapshotComplete )
    {
        // a replica serves its subscribers once it has the whole state itself
        m_sendPending = !m_subscribers.empty();
    }
    else
    if ( !m_subscribers.empty() && ( m_sendPending || nodeNow >= m_nextSendTime ) )
    {
        // a pass for what stayed behind or was lost belongs to the update before: the next one comes at its own time
        bool isNewUpdate = nodeNow >= m_nextSendTime;
        if ( isNewUpdate && m_plan.m_sendIntervalUs > 0 )
        {
            m_nextSendTime += m_plan.m_sendIntervalUs;
            if ( m_nextSendTime <= nodeNow )
                m_nextSendTime = nodeNow + m_plan.m_sendIntervalUs;
        }
        m_sendPending = false;

        UInt64 sessionTime = GetReplicator().GetTickSessionTime();

        // a new subscriber gets the newest state, and so do the others then
        for ( UInt32 i=0; i<m_subscribers.size() && !isNewUpdate; ++i )
            isNewUpdate = m_subscribers[ i ]->needsSnapshot;
        if ( isNewUpdate )
        {
            m_store->BeginUpdate();
            if ( m_hasChanges && m_isOrigin )
            {
                if ( 0 == ++m_commitNumber )
                    m_commitNumber = 1;
                m_commitTime = sessionTime;
            }
            m_hasChanges = false;
        }
        for ( UInt32 i=0; i<m_subscribers.size(); ++i )
        {
            CSubscriber& subscriber = *m_subscribers[ i ];
            if ( subscriber.needsSnapshot )
                SendSnapshot( subscriber, nodeNow, sessionTime );
            else
            if ( !SendDeltas( subscriber, nodeNow, sessionTime ) )
                allSent = false;
        }
        m_sendPending = !allSent;

        bool isDefined = true;
        for ( UInt32 i=0; i<m_subscribers.size() && isDefined; ++i )
            isDefined = m_subscribers[ i ]->writtenPosition == m_writtenKeys.size();
        if ( isDefined && !m_writtenKeys.empty() )
        {
            for ( UInt32 i=0; i<m_subscribers.size(); ++i )
                m_subscribers[ i ]->writtenPosition = 0;
            m_writtenKeys.clear();
        }
    }

    return allSent;
}

/*-------------------------------------------------------------------------*/

void
CDRNDataGrid::SendBoundary( UInt32 peerId, UInt32 opcode, UInt32 seq )
{GUCEF_TRACE;
    CDRNWireWriter& writer = BeginMessage();
    writer.WriteVarUInt32( seq );
    SendMessage( peerId, DRN_LANE_RELIABLE_ORDERED, DRN_MSGCLASS_REPL, opcode );
}

/*-------------------------------------------------------------------------*/

void
CDRNDataGrid::SendSnapshot( CSubscriber& subscriber, UInt64 nodeNow, UInt64 sessionTime )
{GUCEF_TRACE;

    subscriber.features = GetLinkFeatures( subscriber.peerId );
    subscriber.format = 0 != ( subscriber.features & DRN_FEATURE_GRID_RUNS ) ? DRN_GRIDFORMAT_RUNS : DRN_GRIDFORMAT_VALUES;
    UInt32 seq = subscriber.nextSeq++;
    CDRNWireWriter& beginWriter = BeginMessage();
    beginWriter.WriteVarUInt32( seq );
    if ( DRN_GRIDFORMAT_RUNS == subscriber.format )
        beginWriter.WriteUInt8( CDRNGridRunCodec::TypeToTag( m_store->GetPlan().m_valueType ) );
    SendMessage( subscriber.peerId, DRN_LANE_RELIABLE_ORDERED, DRN_MSGCLASS_REPL, DRN_REPL_SNAPSHOT_BEGIN );

    m_defineIndices.clear();
    for ( UInt32 i=0; i<m_keyCount; ++i )
        if ( m_slots[ i ].used )
            m_defineIndices.push_back( i );
    subscriber.defined.RemoveAll();
    SendKeyDefines( subscriber, m_defineIndices );
    subscriber.writtenPosition = (UInt32) m_writtenKeys.size();

    if ( DRN_INVALID_INDEX != subscriber.storeIndex )
        m_store->RemoveSubscriber( subscriber.storeIndex );
    subscriber.storeIndex = m_store->AddSubscriber( subscriber.format );
    if ( m_settings.m_snapshotOnSubscribe )
    {
        const UInt32 messageBudget = GetReplicator().GetMessageBudget( subscriber.peerId );
        const UInt8 flags = DeltaFlagReliable | DeltaFlagRevisions | DeltaFlagSnapshot;
        UInt32 budget = 0xFFFFFFFF;
        UInt32 position = 0;
        while ( DRN_INVALID_INDEX != position )
        {
            CDRNWireWriter& writer = BeginDelta( subscriber, seq, flags, sessionTime );
            const UInt32 header = writer.GetOffset();
            if ( 0 == m_store->WriteState( subscriber.storeIndex, nodeNow, position, messageBudget > header ? messageBudget - header : 1, writer ) )
                break;
            SendDelta( subscriber, DRN_LANE_RELIABLE_ORDERED, budget );
        }
    }
    else
    {
        // only what changes from now on
        m_store->MarkAllSent( subscriber.storeIndex );
    }

    SendBoundary( subscriber.peerId, DRN_REPL_SNAPSHOT_END, seq );
    subscriber.lastReliableSeq = seq;
    subscriber.needsSnapshot = false;
}

/*-------------------------------------------------------------------------*/

void
CDRNDataGrid::SendKeyDefines( CSubscriber& subscriber, const TDRNKeyIndexVector& indices )
{GUCEF_TRACE;

    UInt32 messageBudget = GetReplicator().GetMessageBudget( subscriber.peerId );
    UInt32 pos = 0;
    while ( pos < indices.size() )
    {
        CDRNWireWriter& writer = BeginMessage();
        UInt32 countOffset = writer.GetOffset();
        writer.WriteUInt16( 0 );
        UInt32 count = 0;
        while ( pos < indices.size() && count < 0xFFFF )
        {
            UInt32 index = indices[ pos ];
            const CKeySlot& slot = m_slots[ index ];
            UInt32 before = writer.GetOffset();
            writer.WriteVarUInt32( index );
            writer.WriteUInt8( slot.reliableKey ? KeyFlagReliable : 0 );
            writer.WriteVarInt32( slot.quantisation.floatPrecision );
            writer.WriteVarUInt32( slot.quantisation.intBits );
            CDRNVariantCodec::Write( writer, slot.key );
            if ( count > 0 && writer.GetOffset() > messageBudget )
            {
                writer.SetOffset( before );
                break;
            }
            subscriber.defined.Add( index );
            ++count;
            ++pos;
        }
        UInt8* countPtr = static_cast< UInt8* >( m_txBuffer.GetBufferPtr() ) + countOffset;
        #if ( GUCEF_BYTEORDER_ENDIAN_COMPILE_TIME == GUCEF_BYTEORDER_LITTLE_ENDIAN )
        memcpy( countPtr, &count, 2 );
        #else
        countPtr[ 0 ] = (UInt8) count;
        countPtr[ 1 ] = (UInt8) ( count >> 8 );
        #endif
        SendMessage( subscriber.peerId, DRN_LANE_RELIABLE_ORDERED, DRN_MSGCLASS_REPL, DRN_REPL_KEY_DEFINE );
    }
}

/*-------------------------------------------------------------------------*/

CDRNWireWriter&
CDRNDataGrid::BeginDelta( const CSubscriber& subscriber, UInt32 seq, UInt8 flags, UInt64 sessionTime )
{GUCEF_TRACE;

    if ( DRN_GRIDFORMAT_RUNS == subscriber.format )
        flags |= DeltaFlagRuns;
    const bool hasCommit = 0 != ( subscriber.features & DRN_FEATURE_COMMIT_NUMBERS );
    if ( hasCommit )
        flags |= DeltaFlagCommit;
    CDRNWireWriter& writer = BeginMessage();
    writer.WriteVarUInt32( seq );
    writer.WriteUInt8( flags );
    if ( 0 != ( flags & DeltaFlagReliable ) && 0 == ( flags & DeltaFlagSnapshot ) )
        writer.WriteVarUInt32( subscriber.lastReliableSeq );
    writer.WriteVarUInt64( sessionTime );
    if ( hasCommit )
    {
        writer.WriteVarUInt32( m_commitNumber );
        writer.WriteVarUInt64( sessionTime > m_commitTime ? sessionTime - m_commitTime : 0 );
    }
    return writer;
}

/*-------------------------------------------------------------------------*/

bool
CDRNDataGrid::SendDelta( CSubscriber& subscriber, UInt8 lane, UInt32& budget )
{GUCEF_TRACE;

    const UInt32 bytes = m_txWriter.GetOffset();
    const bool isSent = SendMessage( subscriber.peerId, lane, DRN_MSGCLASS_REPL, DRN_REPL_GRID_DELTA );
    budget = bytes >= budget ? 0 : budget - bytes;
    GetReplicator().ConsumeLinkBudget( subscriber.peerId, bytes );
    subscriber.tokens.Take( bytes );
    m_bytesSent += bytes;
    ++m_deltasSent;
    return isSent;
}

/*-------------------------------------------------------------------------*/

bool
CDRNDataGrid::SendLargeDelta( CSubscriber& subscriber, UInt32& budget )
{GUCEF_TRACE;

    if ( !m_hasLargeValue )
        GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "DRNDataGrid(" << m_name << "): A value makes a message of " << m_txWriter.GetOffset() <<
            " bytes, more than a datagram has: it is sent reliably, and so are other large ones from here on without another warning" );
    m_hasLargeValue = true;

    // the delta says of itself that it is not reliable, so it does not count in the row of the reliable ones. A subscriber
    // does not take such a one from the reliable lane as public data, so it goes in the protected kind of packet
    const UInt8 kind = m_laneKinds[ DRN_LANE_RELIABLE_ORDERED ];
    m_laneKinds[ DRN_LANE_RELIABLE_ORDERED ] = DRN_PACKETKIND_AEAD;
    const bool isSent = SendDelta( subscriber, DRN_LANE_RELIABLE_ORDERED, budget );
    m_laneKinds[ DRN_LANE_RELIABLE_ORDERED ] = kind;
    return isSent;
}

/*-------------------------------------------------------------------------*/

bool
CDRNDataGrid::SendChangedKeys( CSubscriber& subscriber, bool reliable, UInt64 nodeNow, UInt64 sessionTime, UInt32& budget )
{GUCEF_TRACE;

    const UInt32 messageBudget = GetReplicator().GetMessageBudget( subscriber.peerId );
    const bool noAck = !reliable && !m_settings.m_deltaAgainstAck;
    const UInt8 flags = (UInt8) ( reliable ? DeltaFlagReliable | DeltaFlagRevisions : ( noAck ? DeltaFlagNoAck : 0 ) );
    m_store->SetBudget( subscriber.storeIndex, GUCEF_UINT32MAX == budget ? DRN_UNLIMITED : budget );
    while ( m_store->HasChanges( subscriber.storeIndex, reliable ) )
    {
        // no tiny message for the rest of a budget: its keys go first in the next pass
        if ( 0 == budget )
            return false;
        const UInt32 seq = subscriber.nextSeq++;
        const bool isShort = budget < messageBudget;
        const UInt32 most = isShort ? budget : messageBudget;
        CDRNWireWriter& writer = BeginDelta( subscriber, seq, flags, sessionTime );
        const UInt32 header = writer.GetOffset();
        if ( 0 == m_store->WriteChanges( subscriber.storeIndex, nodeNow, seq, reliable, most > header ? most - header : 1, writer ) )
            return true;
        // one key by itself can be larger than a datagram, and an unreliable message is not split
        const bool isLarge = !reliable && writer.GetOffset() > messageBudget;
        const bool isSent = isLarge ? SendLargeDelta( subscriber, budget )
                                    : SendDelta( subscriber, reliable ? (UInt8) DRN_LANE_RELIABLE_ORDERED : (UInt8) DRN_LANE_UNRELIABLE, budget );
        if ( reliable )
            subscriber.lastReliableSeq = seq;
        else
        if ( noAck || ( isLarge && isSent ) )
            m_store->OnDelta( subscriber.storeIndex, seq, true );
        if ( isShort || budget < messageBudget / 4 )
            break;
    }
    return !m_store->HasChanges( subscriber.storeIndex, reliable );
}

/*-------------------------------------------------------------------------*/

bool
CDRNDataGrid::SendDeltas( CSubscriber& subscriber, UInt64 nodeNow, UInt64 sessionTime )
{GUCEF_TRACE;

    // deltas that were neither acknowledged nor reported lost in time count as lost
    m_store->OnTime( subscriber.storeIndex, nodeNow, GetResendTimeout( subscriber.peerId ) );
    if ( !m_store->HasChanges( subscriber.storeIndex, true ) && !m_store->HasChanges( subscriber.storeIndex, false ) )
        return true;

    m_defineIndices.clear();
    for ( ; subscriber.writtenPosition<m_writtenKeys.size(); ++subscriber.writtenPosition )
    {
        const UInt32 index = m_writtenKeys[ subscriber.writtenPosition ];
        if ( m_slots[ index ].used && !subscriber.defined.Contains( index ) )
        {
            subscriber.defined.Add( index );
            m_defineIndices.push_back( index );
        }
    }
    if ( !m_defineIndices.empty() )
        SendKeyDefines( subscriber, m_defineIndices );

    UInt32 budget = GetReplicator().GetLinkBudget( subscriber.peerId );
    if ( m_plan.m_maxBytesPerTick < budget )
        budget = (UInt32) m_plan.m_maxBytesPerTick;
    if ( DRN_UNLIMITED != m_plan.m_maxBytesPerSecond )
    {
        const UInt32 bytesPerSecond = m_plan.m_maxBytesPerSecond < GUCEF_UINT32MAX ? (UInt32) m_plan.m_maxBytesPerSecond : GUCEF_UINT32MAX;
        const UInt32 sendRateHz = m_plan.m_sendIntervalUs > 0 ? (UInt32) ( 1000000 / m_plan.m_sendIntervalUs ) : 0;
        UInt32 allowed = subscriber.tokens.Refill( nodeNow, bytesPerSecond, GetReplicator().GetMessageBudget( subscriber.peerId ), sendRateHz );
        if ( allowed < budget )
            budget = allowed;
    }

    // the reliable keys go first. What does not fit does not hold up the other kind: that one starts the next pass, and so
    // does the one that got little of what was left, so that both always go on
    const UInt32 passBudget = budget;
    const bool unreliableFirst = subscriber.unreliableFirst;
    UInt32 noBudget = 0;
    const bool firstSent = SendChangedKeys( subscriber, !unreliableFirst, nodeNow, sessionTime, budget );
    UInt32& rest = firstSent ? budget : noBudget;
    const UInt32 restBefore = rest;
    const bool secondSent = SendChangedKeys( subscriber, unreliableFirst, nodeNow, sessionTime, rest );
    if ( passBudget > 0 )
        subscriber.unreliableFirst = !unreliableFirst && !secondSent && restBefore - rest <= passBudget / LeastShareOfPass;
    return firstSent && secondSent;
}

/*-------------------------------------------------------------------------*/

void
CDRNDataGrid::OnItemMessage( UInt32 fromPeerId, UInt8 /* msgClass */, UInt32 opcode, CDRNWireReader& reader )
{GUCEF_TRACE;
    // what the publisher sends comes from upstream only
    bool fromUpstream = !m_isOrigin && fromPeerId == m_upstreamPeerId && m_subscribeSent;
    switch ( opcode )
    {
        case DRN_REPL_GRID_DELTA:
        {
            if ( fromUpstream )
                OnDelta( reader, false );
            break;
        }
        case DRN_REPL_GRID_ACK:
        {
            UInt32 ackSeq = 0;
            UInt32 ackBits = 0;
            CSubscriber* subscriber = FindSubscriber( fromPeerId );
            if ( GUCEF_NULL != subscriber && !subscriber->needsSnapshot && reader.ReadVarUInt32( ackSeq ) && reader.ReadUInt32( ackBits ) &&
                 m_store->OnAck( subscriber->storeIndex, CDRNClock::NowInMicroseconds(), ackSeq, ackBits ) )
                m_sendPending = true;
            break;
        }
        case DRN_REPL_KEY_DEFINE:
        {
            if ( fromUpstream )
                OnKeyDefine( reader );
            break;
        }
        case DRN_REPL_SNAPSHOT_BEGIN:
        case DRN_REPL_SNAPSHOT_END:
        {
            UInt32 seq = 0;
            if ( fromUpstream && reader.ReadVarUInt32( seq ) )
            {
                if ( DRN_REPL_SNAPSHOT_BEGIN == opcode )
                    OnSnapshotBegin( seq, reader );
                else
                    OnSnapshotEnd( seq );
            }
            break;
        }
        case DRN_REPL_GRID_PROPOSE:     OnPropose( fromPeerId, reader ); break;
        case DRN_REPL_PROPOSE_RESULT:   if ( fromPeerId == GetAuthorityPeerId() || fromUpstream ) OnProposeResult( reader ); break;
        case DRN_REPL_VOTE_START:       if ( !m_isOrigin && fromPeerId == GetAuthorityPeerId() ) OnVoteStart( reader ); break;
        case DRN_REPL_VOTE_CAST:        OnVoteCast( fromPeerId, reader ); break;
        case DRN_REPL_VOTE_END:         if ( !m_isOrigin && fromPeerId == GetAuthorityPeerId() ) OnVoteEnd( reader ); break;
        default: break;
    }
}

/*-------------------------------------------------------------------------*/

void
CDRNDataGrid::OnKeyDefine( CDRNWireReader& reader )
{GUCEF_TRACE;

    UInt16 count = 0;
    if ( !reader.ReadUInt16( count ) )
        return;
    const UInt32 maxKeyCount = GetMaxKeyCount();
    for ( UInt32 n=0; n<count; ++n )
    {
        UInt32 index = 0;
        UInt8 flags = 0;
        Int32 precision = -1;
        UInt32 intBits = 0;
        if ( !reader.ReadVarUInt32( index ) || !reader.ReadUInt8( flags ) || !reader.ReadVarInt32( precision ) ||
             !reader.ReadVarUInt32( intBits ) || !CDRNVariantCodec::Read( reader, m_rxKey ) )
        {
            // the deltas that follow name keys that are not known here
            AskForWholeState();
            return;
        }
        if ( index >= maxKeyCount || !CDRNGridKeyOrder::IsUsable( m_rxKey ) )
        {
            // the grid goes on without this key. Beyond the limit the index tells it, there is nothing to remember
            if ( !m_refusesKeys )
                GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "DRNDataGrid(" << m_name << "): Key " << index << " is not taken: the security policy allows " << maxKeyCount << " keys, and a key has to be a number when it is a floating point one" );
            m_refusesKeys = true;
            if ( index < maxKeyCount )
            {
                EnsureSlotCount( index + 1 );
                ForgetKey( index );
                CKeySlot& slot = m_slots[ index ];
                slot.isRefused = true;
                slot.quantisation = CDRNQuantisation( precision, intBits );
                m_store->SetKeySettings( index, GetKeySettings( slot ) );   // tells the size of the values that are left out
                m_store->SetKeyState( index, DRN_GRIDKEY_REFUSED );
            }
            continue;
        }
        AddKey( m_rxKey, index, 0 != ( flags & KeyFlagReliable ), CDRNQuantisation( precision, intBits ) );
    }
}

/*-------------------------------------------------------------------------*/

void
CDRNDataGrid::OnSnapshotBegin( UInt32 seq, CDRNWireReader& reader )
{GUCEF_TRACE;

    // the snapshot of this subscription carries the sequence the subscription asked to start at. There is one: what another
    // one would cost, a store for another type, is not in proportion to its size
    if ( seq != m_startSeq || m_snapshotComplete || m_hasSnapshotBegun )
        return;
    m_hasSnapshotBegun = true;
    m_inSnapshot = true;
    m_snapshotSeq = seq;
    m_lastReliableSeq = seq;
    m_ackWindow.Reset();
    m_ackDue = false;
    m_deltasSinceAck = 0;
    EnsureSlotCount( 1 );
    UInt8 typeTag = 0;
    if ( 0 != ( GetLinkFeatures( m_upstreamPeerId ) & DRN_FEATURE_GRID_RUNS ) && reader.ReadUInt8( typeTag ) )
    {
        m_readType = CDRNGridRunCodec::TagToType( typeTag );
        if ( m_store->GetPlan().m_valueType != m_readType )
            MakeStore( m_readType );
        m_store->SetReadType( m_readType );
    }
    m_store->BeginState();
    for ( UInt32 i=0; i<m_slots.size(); ++i )
    {
        m_slots[ i ].isDefined = false;
        m_slots[ i ].isRefused = false;
        m_store->SetKeyState( i, DRN_GRIDKEY_UNKNOWN );
    }
    if ( DRNIsNewerSequence( seq, m_highestSeqSeen ) )
        m_highestSeqSeen = seq;
}

/*-------------------------------------------------------------------------*/

void
CDRNDataGrid::OnSnapshotEnd( UInt32 seq )
{GUCEF_TRACE;

    if ( !m_inSnapshot || seq != m_snapshotSeq )
        return;
    m_inSnapshot = false;
    m_snapshotComplete = true;
    m_snapshotJustCompleted = true;
    m_hasState = true;
    if ( m_settings.m_snapshotOnSubscribe )
        DropKeysNotInSnapshot();

    // what came in during the snapshot and is newer than it
    for ( UInt32 i=0; i<m_bufferedCount; ++i )
    {
        CORE::CDynamicBuffer* buffered = m_bufferedDeltas[ i ];
        CDRNWireReader reader( buffered->GetConstBufferPtr(), buffered->GetDataSize() );
        OnDelta( reader, true );
    }
    ClearBufferedDeltas();
}

/*-------------------------------------------------------------------------*/

void
CDRNDataGrid::DropKeysNotInSnapshot( void )
{GUCEF_TRACE;

    const UInt64 now = GetReplicator().GetTickSessionTime();
    UInt32 sequence = 0;
    for ( UInt32 i=0; i<m_keyCount; ++i )
    {
        if ( !m_slots[ i ].used || !m_store->HasValue( i ) || m_store->GetSequence( i, sequence ) )
            continue;
        m_store->TakeValue( i, CORE::CVariant::Empty, true, m_store->GetRevision( i ) + 1, GetAuthorityPeerId() );
        TakeChange( i, now );
    }
}

/*-------------------------------------------------------------------------*/

void
CDRNDataGrid::AskForWholeState( void )
{GUCEF_TRACE;

    // what is on the way does not count until the whole state is there
    const UInt64 now = CDRNClock::NowInMicroseconds();
    m_inSnapshot = false;
    if ( now < m_nextResyncTime )
    {
        m_resyncDue = true;
        return;
    }
    // a publisher whose state never adds up is asked less and less often
    m_resyncDelay = 0 == m_resyncDelay || now - m_nextResyncTime > MaxResyncDelay ? MinResyncDelay : 2 * m_resyncDelay;
    if ( m_resyncDelay > MaxResyncDelay )
        m_resyncDelay = MaxResyncDelay;
    m_nextResyncTime = now + m_resyncDelay;
    GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "DRNDataGrid(" << m_name << "): A reliable delta is missing or broken, asking for the whole state again" );
    ++m_resyncCount;
    GetReplicator().Resubscribe( *this );
}

/*-------------------------------------------------------------------------*/

void
CDRNDataGrid::TakeChange( UInt32 index, UInt64 sendTime )
{GUCEF_TRACE;

    m_slots[ index ].changeSendTime = sendTime;
    m_hasChanges = true;
    NoteWritten( index );
    MarkFrontPending( index );
}

/*-------------------------------------------------------------------------*/

void
CDRNDataGrid::OnDelta( CDRNWireReader& reader, bool replay )
{GUCEF_TRACE;
    const UInt8* deltaStart = reader.GetCurrentPtr();
    UInt32 deltaSize = reader.GetRemaining();

    UInt32 seq = 0;
    UInt8 flags = 0;
    UInt32 baseSeq = 0;
    UInt64 sendTime = 0;
    UInt32 commitNumber = 0;
    UInt64 commitAge = 0;
    if ( !reader.ReadVarUInt32( seq ) || !reader.ReadUInt8( flags ) )
        return;
    bool reliable = 0 != ( flags & DeltaFlagReliable );
    bool snapshot = 0 != ( flags & DeltaFlagSnapshot );
    if ( reliable && !snapshot && !reader.ReadVarUInt32( baseSeq ) )
        return;
    if ( !reader.ReadVarUInt64( sendTime ) )
        return;
    const UInt32 features = GetLinkFeatures( m_upstreamPeerId );
    const bool isRuns = 0 != ( flags & DeltaFlagRuns );
    const bool hasCommit = 0 != ( flags & DeltaFlagCommit );
    if ( ( isRuns && 0 == ( features & DRN_FEATURE_GRID_RUNS ) ) || ( hasCommit && 0 == ( features & DRN_FEATURE_COMMIT_NUMBERS ) ) )
        return;
    if ( hasCommit && ( !reader.ReadVarUInt32( commitNumber ) || !reader.ReadVarUInt64( commitAge ) || commitAge > sendTime ) )
        return;
    if ( !replay )
        ++m_deltasReceived;

    if ( snapshot )
    {
        if ( !m_inSnapshot || seq != m_snapshotSeq )
            return;
    }
    else
    {
        if ( !m_snapshotComplete )
        {
            // the snapshot is on the way: keep what is newer than where the subscription starts
            if ( DRNIsNewerSequence( m_startSeq, seq ) || m_bufferedCount >= MaxBufferedDeltas || deltaSize > MaxBufferedBytes - m_bufferedBytes )
                return;
            if ( m_bufferedCount >= m_bufferedDeltas.size() )
                m_bufferedDeltas.push_back( GUCEF_NEW CORE::CDynamicBuffer() );
            m_bufferedBytes += deltaSize;
            m_bufferedDeltas[ m_bufferedCount++ ]->CopyFrom( deltaSize, deltaStart );
            return;
        }
        if ( !DRNIsNewerSequence( seq, m_snapshotSeq ) )
            return;     // from before the snapshot
        if ( reliable )
        {
            if ( m_resyncDue )
                return;
            if ( baseSeq != m_lastReliableSeq )
            {
                AskForWholeState();
                return;
            }
        }
    }
    if ( DRNIsNewerSequence( seq, m_highestSeqSeen ) )
    {
        m_highestSeqSeen = seq;
        if ( !snapshot )
            AgeSequences();
    }

    // an unreliable delta that breaks off, or names a key whose KEY_DEFINE has not arrived yet, is not acknowledged: the
    // publisher sends its keys again. It does not do so for a reliable one, which nothing can overtake or cut off
    const TDRNGridRevisions revisions = 0 != ( flags & DeltaFlagRevisions ) ? DRN_GRIDREVISIONS_NAMED : DRN_GRIDREVISIONS_NONE;
    const TDRNGridFormat format = isRuns ? DRN_GRIDFORMAT_RUNS : DRN_GRIDFORMAT_VALUES;
    const CDRNWireReader body( reader );
    m_rxChanged.clear();
    bool isTaken = m_store->ReadChanges( reader, format, seq, reliable, revisions, GetAuthorityPeerId(), m_rxChanged );
    if ( !isTaken && m_store->HasRefusedValue() && CORE::DATATABLE_TYPE_UNSUPPORTED != m_store->GetPlan().m_valueType )
    {
        // what was read of it stays, the rest follows
        TakeAnyValue();
        CDRNWireReader again( body );
        isTaken = m_store->ReadChanges( again, format, seq, reliable, revisions, GetAuthorityPeerId(), m_rxChanged );
    }
    for ( UInt32 i=0; i<m_rxChanged.size(); ++i )
        TakeChange( m_rxChanged[ i ], sendTime );
    if ( hasCommit && isTaken && ( 0 == m_commitNumber || snapshot || DRNIsNewerSequence( commitNumber, m_commitNumber ) ) )
    {
        m_commitNumber = commitNumber;
        m_commitTime = sendTime - commitAge;
    }
    if ( !isTaken )
    {
        if ( reliable )
            AskForWholeState();
        return;
    }
    if ( reliable && !snapshot )
        m_lastReliableSeq = seq;

    if ( !reliable && 0 == ( flags & DeltaFlagNoAck ) )
    {
        UInt32 gap = 0;
        m_ackWindow.Accept( seq, gap );
        m_ackDue = true;
        ++m_deltasSinceAck;
        if ( m_deltasSinceAck >= AckEveryDeltas )
            SendAck();
    }
}

/*-------------------------------------------------------------------------*/

void
CDRNDataGrid::AgeSequences( void )
{GUCEF_TRACE;

    if ( m_highestSeqSeen - m_ageSeq < SequencesPerAge )
        return;
    // a key that no delta set since the last time has a sequence from before it, and so have the deltas that are left out here
    m_store->AgeSequences();
    m_snapshotSeq = m_ageSeq;
    m_ageSeq = m_highestSeqSeen;
}

/*-------------------------------------------------------------------------*/

void
CDRNDataGrid::SendAck( void )
{GUCEF_TRACE;
    m_ackDue = false;
    m_deltasSinceAck = 0;
    CDRNWireWriter& writer = BeginMessage();
    writer.WriteVarUInt32( m_ackWindow.GetHighest() );
    writer.WriteUInt32( m_ackWindow.GetAckBits() );
    SendMessage( m_upstreamPeerId, DRN_LANE_UNRELIABLE, DRN_MSGCLASS_REPL, DRN_REPL_GRID_ACK );
}

/*-------------------------------------------------------------------------*/

void
CDRNDataGrid::OnEndOfTick( UInt64 nodeNow )
{GUCEF_TRACE;
    // a replica that is only kept for a change of host is no news for the application
    const bool isNews = m_isOrigin || m_appSubscribed || !m_isKept;
    if ( !m_frontPending.empty() )
    {
        ++m_updateTick;
        if ( 0 == m_updateTick )
            m_updateTick = 1;

        // the changed indices move to the event data, so that writes from event handlers start a new list
        TDRNKeyIndexVector& changed = m_updatedEventData.GetData();
        changed.clear();
        changed.swap( m_frontPending );
        for ( UInt32 i=0; i<changed.size(); ++i )
        {
            CKeySlot& slot = m_slots[ changed[ i ] ];
            slot.frontPending = false;
            slot.updateTick = m_updateTick;
            if ( !m_isOrigin )
            {
                TakeFrontValue( changed[ i ] );
            }
        }

        if ( isNews && DRN_NOTIFY_PER_PACKET == m_settings.m_notify )
        {
            Emit( GridUpdatedEvent, &m_updatedEventData );
        }
        else
        if ( isNews && DRN_NOTIFY_PER_CHANGE == m_settings.m_notify )
        {
            for ( UInt32 i=0; i<changed.size(); ++i )
            {
                CORE::TCloneableUInt32 eventData( changed[ i ] );
                Emit( GridKeyChangedEvent, &eventData );
            }
        }
    }

    m_frontCommitNumber = m_commitNumber;
    m_frontCommitTime = m_commitTime;

    if ( m_snapshotJustCompleted )
    {
        m_snapshotJustCompleted = false;
        if ( isNews )
            Emit( SnapshotCompleteEvent );
    }

    if ( m_ackDue && !m_isOrigin && m_ackWindow.HasAny() )
        SendAck();
    if ( m_resyncDue && !m_isOrigin && m_subscribeSent && nodeNow >= m_nextResyncTime )
        AskForWholeState();

    if ( m_isOrigin )
    {
        for ( UInt32 v=0; v<m_votes.size(); )
        {
            if ( nodeNow >= m_votes[ v ]->deadline && EvaluateVote( v, true, false ) )
                continue;
            ++v;
        }
    }
}

/*-------------------------------------------------------------------------*/

bool
CDRNDataGrid::Propose( const CORE::CVariant& key, const CORE::CVariant& value, bool remove )
{GUCEF_TRACE;

    if ( DRN_AUTHORITY_OWNER == m_settings.m_authority )
    {
        GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "DRNDataGrid(" << m_name << "): Only the owner writes this grid" );
        return false;
    }
    if ( GetReplicator().IsSuspended() )
        return false;
    CDRNWireWriter& writer = BeginMessage();
    writer.WriteVarUInt32( ++m_nextProposalId );
    CDRNVariantCodec::Write( writer, key );
    if ( remove )
        CDRNVariantCodec::WriteRemoved( writer );
    else
        CDRNVariantCodec::Write( writer, value );
    if ( !SendMessage( GetAuthorityPeerId(), DRN_LANE_RELIABLE_ORDERED, DRN_MSGCLASS_REPL, DRN_REPL_GRID_PROPOSE ) )
        return false;
    if ( GetReplicator().CanHostChange() && m_openProposals.size() < MaxOpenNumbers )
        m_openProposals.insert( m_nextProposalId );
    return true;
}

/*-------------------------------------------------------------------------*/

void
CDRNDataGrid::SendProposeResult( UInt32 proposerPeerId, UInt32 proposalId, bool accepted, UInt32 voteOutcome, const CORE::CString& reason )
{GUCEF_TRACE;

    CDRNWireWriter& writer = BeginMessage();
    writer.WriteVarUInt32( proposalId );
    writer.WriteUInt8( accepted ? 1 : 0 );
    writer.WriteVarUInt32( voteOutcome );
    writer.WriteString( reason );
    SendMessage( proposerPeerId, DRN_LANE_RELIABLE_ORDERED, DRN_MSGCLASS_REPL, DRN_REPL_PROPOSE_RESULT );
}

/*-------------------------------------------------------------------------*/

void
CDRNDataGrid::OnPropose( UInt32 fromPeerId, CDRNWireReader& reader )
{GUCEF_TRACE;

    UInt32 proposalId = 0;
    if ( !reader.ReadVarUInt32( proposalId ) )
        return;

    // what the member may do comes before what it sent: key and value are read when they can count
    if ( !m_isOrigin || m_removed )
    {
        SendProposeResult( fromPeerId, proposalId, false, CDRNVotePolicy::VOTEOUTCOME_PENDING, "not the publisher of the grid" );
        return;
    }
    if ( IsHostItem() && GetReplicator().IsSuspended() )
    {
        SendProposeResult( fromPeerId, proposalId, false, CDRNVotePolicy::VOTEOUTCOME_CANCELLED, "the host is changing" );
        return;
    }
    if ( DRN_AUTHORITY_OWNER == m_settings.m_authority )
    {
        SendProposeResult( fromPeerId, proposalId, false, CDRNVotePolicy::VOTEOUTCOME_PENDING, "only the owner writes the grid" );
        return;
    }
    if ( !CDRNVariantCodec::Read( reader, m_rxKey ) )
        return;
    if ( !CDRNGridKeyOrder::IsUsable( m_rxKey ) )
    {
        SendProposeResult( fromPeerId, proposalId, false, CDRNVotePolicy::VOTEOUTCOME_PENDING, "the key is not a number" );
        return;
    }

    TKeyIndexMap::const_iterator i = m_keyIndex.find( m_rxKey );
    UInt32 index = i == m_keyIndex.end() ? InvalidKeyIndex : (*i).second;
    if ( !GetSession().GetNode().GetAccessPolicy().MayWriteAs( fromPeerId, GetSession().GetMemberAuthResult( fromPeerId ), m_name, index ) )
    {
        SendProposeResult( fromPeerId, proposalId, false, CDRNVotePolicy::VOTEOUTCOME_PENDING, "not allowed to write" );
        return;
    }
    bool remove = false;
    if ( !CDRNVariantCodec::Read( reader, m_rxScratch, &remove ) )
        return;
    if ( !remove && !HasMessageRoom( m_rxScratch ) )
    {
        SendProposeResult( fromPeerId, proposalId, false, CDRNVotePolicy::VOTEOUTCOME_PENDING, "the value is too large" );
        return;
    }
    if ( !remove && !TakesValueOf( fromPeerId, m_rxScratch, InvalidKeyIndex != index ? m_slots[ index ].quantisation : m_settings.GetQuantisation( m_rxKey ) ) )
    {
        SendProposeResult( fromPeerId, proposalId, false, CDRNVotePolicy::VOTEOUTCOME_PENDING, "the value is not of the type of the grid" );
        return;
    }
    CORE::CString reason;
    CIDRNWriteValidator* validator = GUCEF_NULL != m_validator ? m_validator : &m_defaultValidator;
    if ( !validator->ValidateWrite( fromPeerId, *this, m_rxKey, m_rxScratch, reason ) )
    {
        SendProposeResult( fromPeerId, proposalId, false, CDRNVotePolicy::VOTEOUTCOME_PENDING, reason.IsNULLOrEmpty() ? CORE::CString( "refused" ) : reason );
        return;
    }

    if ( !remove && !HasRoomForKey( m_rxKey ) )
    {
        SendProposeResult( fromPeerId, proposalId, false, CDRNVotePolicy::VOTEOUTCOME_PENDING, "the grid has no room for another key" );
        return;
    }

    if ( DRN_AUTHORITY_PROPOSAL_VOTE == m_settings.m_authority )
    {
        UInt32 openVotes = 0;
        for ( UInt32 v=0; v<m_votes.size(); ++v )
            if ( m_votes[ v ]->proposerPeerId == fromPeerId )
                ++openVotes;
        if ( openVotes >= MaxOpenVotesPerMember )
        {
            SendProposeResult( fromPeerId, proposalId, false, CDRNVotePolicy::VOTEOUTCOME_PENDING, "too many of the member's proposals are being voted on" );
            return;
        }
        StartVote( fromPeerId, proposalId, m_rxKey, m_rxScratch, remove );
        return;
    }

    if ( InvalidKeyIndex == index )
    {
        if ( remove )
        {
            SendProposeResult( fromPeerId, proposalId, false, CDRNVotePolicy::VOTEOUTCOME_PENDING, "no such key" );
            return;
        }
        index = AddKey( m_rxKey, InvalidKeyIndex, m_settings.IsReliableKey( m_rxKey ), m_settings.GetQuantisation( m_rxKey ) );
    }
    ApplyWrite( index, m_rxScratch, remove, fromPeerId );
    SendProposeResult( fromPeerId, proposalId, true, CDRNVotePolicy::VOTEOUTCOME_PENDING, CORE::CString::Empty );
}

/*-------------------------------------------------------------------------*/

void
CDRNDataGrid::OnProposeResult( CDRNWireReader& reader )
{GUCEF_TRACE;

    CDRNProposeResultEventData eventData;
    CDRNProposeResult& result = eventData.GetData();
    UInt8 accepted = 0;
    if ( !reader.ReadVarUInt32( result.m_proposalId ) || !reader.ReadUInt8( accepted ) || !reader.ReadVarUInt32( result.m_voteOutcome ) )
        return;
    // the outcome counts, also without its reason
    CDRNLeadershipProtocol::ReadBoundedString( reader, result.m_reason, MaxReasonLength );
    m_openProposals.erase( result.m_proposalId );
    result.m_accepted = 0 != accepted;
    Emit( ProposeResultEvent, &eventData );
}

/*-------------------------------------------------------------------------*/

void
CDRNDataGrid::StartVote( UInt32 proposerPeerId, UInt32 proposalId, const CORE::CVariant& key, const CORE::CVariant& value, bool remove )
{GUCEF_TRACE;

    const CDRNVotePolicy& policy = m_settings.m_votePolicy;
    CVote* vote = GUCEF_NEW CVote();
    vote->voteId = ++m_nextVoteId;
    vote->proposerPeerId = proposerPeerId;
    vote->proposalId = proposalId;
    vote->key = key;
    vote->value = value;
    vote->isRemoval = remove;
    vote->deadline = CDRNClock::NowInMicroseconds() + (UInt64) policy.timeoutMs * 1000;

    // the members that have the grid vote, the sequencer does not
    UInt32 localPeerId = GetReplicator().GetLocalPeerId();
    for ( UInt32 i=0; i<m_subscribers.size(); ++i )
    {
        UInt32 peerId = m_subscribers[ i ]->peerId;
        if ( peerId == localPeerId )
            continue;
        if ( peerId == proposerPeerId )
        {
            if ( !policy.proposerVoteCounts )
                continue;
            vote->voters.push_back( peerId );
            vote->votes.push_back( 1 );
            continue;
        }
        vote->voters.push_back( peerId );
        vote->votes.push_back( 0 );
    }
    m_votes.push_back( vote );

    for ( UInt32 i=0; i<vote->voters.size(); ++i )
    {
        if ( 0 != vote->votes[ i ] )
            continue;
        CDRNWireWriter& writer = BeginMessage();
        writer.WriteVarUInt32( vote->voteId );
        writer.WriteVarUInt32( proposerPeerId );
        CDRNVariantCodec::Write( writer, key );
        if ( remove )
            CDRNVariantCodec::WriteRemoved( writer );
        else
            CDRNVariantCodec::Write( writer, value );
        writer.WriteVarUInt32( policy.timeoutMs );
        SendMessage( vote->voters[ i ], DRN_LANE_RELIABLE_ORDERED, DRN_MSGCLASS_REPL, DRN_REPL_VOTE_START );
    }

    CDRNVoteEventData eventData;
    CDRNVoteInfo& info = eventData.GetData();
    info.m_voteId = vote->voteId;
    info.m_proposerPeerId = proposerPeerId;
    info.m_key = key;
    info.m_value = value;
    info.m_isRemoval = remove;
    info.m_timeoutMs = policy.timeoutMs;
    Emit( VoteStartedEvent, &eventData );

    EvaluateVote( (UInt32) m_votes.size() - 1, false, false );
}

/*-------------------------------------------------------------------------*/

bool
CDRNDataGrid::EvaluateVote( UInt32 voteSlot, bool timedOut, bool cancel )
{GUCEF_TRACE;

    if ( voteSlot >= m_votes.size() )
        return false;
    CVote* vote = m_votes[ voteSlot ];
    UInt32 yes = 0;
    UInt32 no = 0;
    for ( UInt32 i=0; i<vote->votes.size(); ++i )
    {
        if ( 1 == vote->votes[ i ] )
            ++yes;
        else
        if ( 2 == vote->votes[ i ] )
            ++no;
    }
    CDRNVotePolicy::TVoteOutcome outcome = cancel ? CDRNVotePolicy::VOTEOUTCOME_CANCELLED
                                                  : m_settings.m_votePolicy.Evaluate( (UInt32) vote->voters.size(), yes, no, timedOut );
    if ( CDRNVotePolicy::VOTEOUTCOME_PENDING == outcome )
        return false;

    m_votes.erase( m_votes.begin() + voteSlot );
    const bool isWritable = vote->isRemoval ? m_keyIndex.find( vote->key ) != m_keyIndex.end() : HasRoomForKey( vote->key );
    if ( CDRNVotePolicy::VOTEOUTCOME_PASSED == outcome && !isWritable && !vote->isRemoval )
        outcome = CDRNVotePolicy::VOTEOUTCOME_FAILED;
    bool passed = CDRNVotePolicy::VOTEOUTCOME_PASSED == outcome;
    if ( passed && isWritable && !m_removed )
    {
        UInt32 index = AddKey( vote->key, InvalidKeyIndex, m_settings.IsReliableKey( vote->key ), m_settings.GetQuantisation( vote->key ) );
        ApplyWrite( index, vote->value, vote->isRemoval, vote->proposerPeerId );
    }

    for ( UInt32 i=0; i<vote->voters.size(); ++i )
    {
        CDRNWireWriter& writer = BeginMessage();
        writer.WriteVarUInt32( vote->voteId );
        writer.WriteVarUInt32( (UInt32) outcome );
        SendMessage( vote->voters[ i ], DRN_LANE_RELIABLE_ORDERED, DRN_MSGCLASS_REPL, DRN_REPL_VOTE_END );
    }

    CORE::CString reason;
    switch ( outcome )
    {
        case CDRNVotePolicy::VOTEOUTCOME_FAILED:    reason = isWritable || vote->isRemoval ? "the vote failed" : "the grid has no room for another key"; break;
        case CDRNVotePolicy::VOTEOUTCOME_CANCELLED: reason = "the vote was cancelled"; break;
        case CDRNVotePolicy::VOTEOUTCOME_TIMEOUT:   reason = "the vote timed out"; break;
        default: break;
    }
    SendProposeResult( vote->proposerPeerId, vote->proposalId, passed, (UInt32) outcome, reason );

    CDRNVoteEventData eventData;
    CDRNVoteInfo& info = eventData.GetData();
    info.m_voteId = vote->voteId;
    info.m_proposerPeerId = vote->proposerPeerId;
    info.m_key = vote->key;
    info.m_value = vote->value;
    info.m_isRemoval = vote->isRemoval;
    info.m_outcome = (UInt32) outcome;
    GUCEF_DELETE vote;
    Emit( VoteEndedEvent, &eventData );
    return true;
}

/*-------------------------------------------------------------------------*/

void
CDRNDataGrid::OnVoteStart( CDRNWireReader& reader )
{GUCEF_TRACE;

    CDRNVoteEventData eventData;
    CDRNVoteInfo& info = eventData.GetData();
    if ( !reader.ReadVarUInt32( info.m_voteId ) || !reader.ReadVarUInt32( info.m_proposerPeerId ) ||
         !CDRNVariantCodec::Read( reader, info.m_key ) || !CDRNVariantCodec::Read( reader, info.m_value, &info.m_isRemoval ) ||
         !reader.ReadVarUInt32( info.m_timeoutMs ) || !CDRNGridKeyOrder::IsUsable( info.m_key ) )
        return;
    // as the host this member goes on above the numbers that are known
    if ( info.m_voteId > m_nextVoteId )
        m_nextVoteId = info.m_voteId;
    if ( GetReplicator().CanHostChange() && m_openVotes.size() < MaxOpenNumbers )
        m_openVotes.insert( info.m_voteId );
    Emit( VoteStartedEvent, &eventData );
}

/*-------------------------------------------------------------------------*/

void
CDRNDataGrid::OnVoteEnd( CDRNWireReader& reader )
{GUCEF_TRACE;

    CDRNVoteEventData eventData;
    CDRNVoteInfo& info = eventData.GetData();
    if ( !reader.ReadVarUInt32( info.m_voteId ) || !reader.ReadVarUInt32( info.m_outcome ) )
        return;
    m_openVotes.erase( info.m_voteId );
    Emit( VoteEndedEvent, &eventData );
}

/*-------------------------------------------------------------------------*/

void
CDRNDataGrid::OnVoteCast( UInt32 fromPeerId, CDRNWireReader& reader )
{GUCEF_TRACE;

    UInt32 voteId = 0;
    UInt8 yes = 0;
    if ( !m_isOrigin || !reader.ReadVarUInt32( voteId ) || !reader.ReadUInt8( yes ) )
        return;
    for ( UInt32 v=0; v<m_votes.size(); ++v )
    {
        CVote* vote = m_votes[ v ];
        if ( vote->voteId != voteId )
            continue;
        for ( UInt32 n=0; n<vote->voters.size(); ++n )
        {
            if ( vote->voters[ n ] == fromPeerId && 0 == vote->votes[ n ] )
            {
                vote->votes[ n ] = 0 != yes ? 1 : 2;
                EvaluateVote( v, false, false );
                return;
            }
        }
        return;
    }
}

/*-------------------------------------------------------------------------*/

bool
CDRNDataGrid::CastVote( UInt32 voteId, bool yes )
{GUCEF_TRACE;

    MT::CScopeMutex lock( GetSession().GetNode().GetLock() );
    if ( m_isOrigin || m_removed || GetReplicator().IsSuspended() )
        return false;
    CDRNWireWriter& writer = BeginMessage();
    writer.WriteVarUInt32( voteId );
    writer.WriteUInt8( yes ? 1 : 0 );
    return SendMessage( GetAuthorityPeerId(), DRN_LANE_RELIABLE_ORDERED, DRN_MSGCLASS_REPL, DRN_REPL_VOTE_CAST );
}

/*-------------------------------------------------------------------------*/

bool
CDRNDataGrid::HasState( void ) const
{GUCEF_TRACE;

    return m_isOrigin || m_hasState;
}

/*-------------------------------------------------------------------------*/

UInt64
CDRNDataGrid::GetLastChangeTime( void ) const
{GUCEF_TRACE;

    UInt64 last = 0;
    for ( UInt32 i=0; i<m_keyCount; ++i )
    {
        const CKeySlot& slot = m_slots[ i ];
        if ( slot.used && m_store->IsWritten( i ) && slot.changeSendTime > last )
            last = slot.changeSendTime;
    }
    return last;
}

/*-------------------------------------------------------------------------*/

void
CDRNDataGrid::GetKeysChangedSince( UInt64 sessionTime, TKeyTimeVector& keys ) const
{GUCEF_TRACE;

    keys.clear();
    for ( UInt32 i=0; i<m_keyCount; ++i )
    {
        const CKeySlot& slot = m_slots[ i ];
        if ( slot.used && m_store->IsWritten( i ) && slot.changeSendTime >= sessionTime )
            keys.push_back( std::pair< UInt64, UInt32 >( slot.changeSendTime, i ) );
    }
}

/*-------------------------------------------------------------------------*/

void
CDRNDataGrid::WriteHeldKey( CDRNWireWriter& writer, UInt32 index ) const
{GUCEF_TRACE;

    const CKeySlot& slot = m_slots[ index ];
    CDRNVariantCodec::Write( writer, slot.key );
    writer.WriteVarUInt32( m_store->GetRevision( index ) );
    writer.WriteVarUInt32( m_store->GetLastWriter( index ) );
    writer.WriteVarUInt64( slot.changeSendTime );
    CORE::CVariant value;
    if ( m_store->GetValue( index, value ) )
        CDRNVariantCodec::Write( writer, value );
    else
        CDRNVariantCodec::WriteRemoved( writer );
}

/*-------------------------------------------------------------------------*/

bool
CDRNDataGrid::ReadHeldKey( CDRNWireReader& reader, CDRNDataGrid* grid, UInt64 now, bool isWritten )
{GUCEF_TRACE;

    CORE::CVariant key;
    CORE::CVariant value;
    UInt32 revision = 0;
    UInt32 writerPeerId = 0;
    UInt64 sendTime = 0;
    bool removed = false;
    if ( !CDRNVariantCodec::Read( reader, key ) || !reader.ReadVarUInt32( revision ) || !reader.ReadVarUInt32( writerPeerId ) ||
         !reader.ReadVarUInt64( sendTime ) || !CDRNVariantCodec::Read( reader, value, &removed ) )
        return false;
    if ( GUCEF_NULL == grid || grid->m_isOrigin || !CDRNGridKeyOrder::IsUsable( key ) || !grid->HasRoomForKey( key ) )
        return true;
    if ( sendTime > now && sendTime - now > MaxTimeAhead )
        return true;

    TKeyIndexMap::const_iterator i = grid->m_keyIndex.find( key );
    if ( i != grid->m_keyIndex.end() )
    {
        // the value a delta carries is the one of its send time, so of two members the one with the later time is right
        const UInt32 known = (*i).second;
        if ( grid->m_store->IsWritten( known ) )
        {
            const UInt64 knownTime = grid->m_slots[ known ].changeSendTime;
            if ( !isWritten && ( sendTime < knownTime || ( sendTime == knownTime && revision <= grid->m_store->GetRevision( known ) ) ) )
                return true;
            CORE::CVariant knownValue;
            const bool isRemoved = !grid->m_store->GetValue( known, knownValue );
            if ( isRemoved == removed && ( removed || CDRNVariantCodec::IsSame( knownValue, value ) ) )
                return true;
        }
    }
    if ( !isWritten && !removed && !grid->TakesValueOf( writerPeerId, value, grid->m_settings.GetQuantisation( key ) ) )
        return true;
    const UInt32 index = grid->AddKey( key, InvalidKeyIndex, grid->m_settings.IsReliableKey( key ), grid->m_settings.GetQuantisation( key ) );
    const UInt32 knownRevision = grid->m_store->GetRevision( index );
    const UInt32 newRevision = revision > knownRevision ? revision : knownRevision + 1;
    if ( !grid->m_store->TakeValue( index, value, removed, newRevision, writerPeerId ) )
    {
        grid->TakeAnyValue();
        grid->m_store->TakeValue( index, value, removed, newRevision, writerPeerId );
    }
    grid->TakeChange( index, sendTime );
    return true;
}

/*-------------------------------------------------------------------------*/

void
CDRNDataGrid::OnHostSuspended( void )
{GUCEF_TRACE;

    while ( m_isOrigin && !m_votes.empty() )
        EvaluateVote( 0, false, true );
}

/*-------------------------------------------------------------------------*/

void
CDRNDataGrid::OnHostResumed( bool isHost )
{GUCEF_TRACE;

    // the host that could have answered is not the host any more
    TNumberSet ended;
    ended.swap( m_openVotes );
    for ( TNumberSet::const_iterator i=ended.begin(); i!=ended.end(); ++i )
    {
        CDRNVoteEventData eventData;
        eventData.GetData().m_voteId = (*i);
        eventData.GetData().m_outcome = CDRNVotePolicy::VOTEOUTCOME_CANCELLED;
        Emit( VoteEndedEvent, &eventData );
    }
    ended.clear();
    ended.swap( m_openProposals );
    for ( TNumberSet::const_iterator i=ended.begin(); i!=ended.end(); ++i )
    {
        CDRNProposeResultEventData eventData;
        eventData.GetData().m_proposalId = (*i);
        eventData.GetData().m_voteOutcome = CDRNVotePolicy::VOTEOUTCOME_CANCELLED;
        eventData.GetData().m_reason = "the host changed, whether it was written is unknown";
        Emit( ProposeResultEvent, &eventData );
    }

    if ( isHost == m_isOrigin )
        return;
    m_inSnapshot = false;
    m_ackDue = false;
    m_resyncDue = false;
    ClearBufferedDeltas();
    if ( isHost )
    {
        // the replica is the grid from here on: its newest values are what the application reads and the others get
        m_isOrigin = true;
        m_snapshotComplete = true;
        m_refusesKeys = false;
        for ( UInt32 i=0; i<m_slots.size(); ++i )
            if ( m_slots[ i ].isRefused )
                ForgetKey( i );
        m_nextSendTime = 0;
        return;
    }

    // the grid is a replica from here on, and the application goes on reading what it read
    if ( 0 == m_updateTick )
        m_updateTick = 1;
    for ( UInt32 i=0; i<m_keyCount; ++i )
    {
        CKeySlot& slot = m_slots[ i ];
        if ( !slot.used || !m_store->IsWritten( i ) )
            continue;
        TakeFrontValue( i );
        if ( 0 == slot.updateTick )
            slot.updateTick = m_updateTick;
    }
    m_isOrigin = false;
    m_snapshotComplete = false;
    m_subscribeSent = false;
    m_hasState = true;
}

/*-------------------------------------------------------------------------*/

bool
CDRNDataGrid::Serialize( CORE::CDataNode& domRootNode, const CORE::CDataNodeSerializableSettings& /* settings */ ) const
{GUCEF_TRACE;

    MT::CScopeMutex lock( GetSession().GetNode().GetLock() );

    domRootNode.SetName( "DRNDataGrid" );
    domRootNode.SetAttribute( "name", m_name );
    domRootNode.SetAttribute( "ownerPeerId", m_ownerPeerId );
    domRootNode.SetAttribute( "itemId", m_itemId );
    domRootNode.SetAttribute( "isOrigin", m_isOrigin );
    domRootNode.SetAttribute( "updateTick", m_updateTick );

    CORE::CDataNode* settingsNode = domRootNode.AddChild( "settings" );
    m_settings.SaveConfig( *settingsNode );

    CORE::CDataNode* keysNode = domRootNode.AddChild( "keys" );
    for ( UInt32 i=0; i<m_keyCount; ++i )
    {
        const CKeySlot& slot = m_slots[ i ];
        if ( !slot.used )
            continue;
        bool removed = m_isOrigin ? !m_store->HasValue( i ) : slot.frontRemoved;
        bool hasValue = m_isOrigin ? m_store->IsWritten( i ) : 0 != slot.updateTick;
        CORE::CDataNode* keyNode = keysNode->AddChild( "entry" );
        keyNode->SetAttribute( "index", i );
        keyNode->SetAttribute( "revision", m_isOrigin ? m_store->GetRevision( i ) : slot.frontRevision );
        keyNode->SetAttribute( "lastWriter", m_isOrigin ? m_store->GetLastWriter( i ) : slot.frontWriter );
        keyNode->SetAttribute( "removed", removed || !hasValue );
        keyNode->AddChildWithValue( "key", slot.key );
        if ( !removed && hasValue )
        {
            CORE::CVariant value;
            if ( m_isOrigin )
                m_store->GetValue( i, value );
            keyNode->AddChildWithValue( "value", m_isOrigin ? value : slot.frontValue );
        }
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CDRNDataGrid::Deserialize( const CORE::CDataNode& domRootNode, const CORE::CDataNodeSerializableSettings& /* settings */ )
{GUCEF_TRACE;

    MT::CScopeMutex lock( GetSession().GetNode().GetLock() );
    if ( !m_isOrigin || ( IsHostItem() && GetReplicator().IsSuspended() ) )
        return false;

    const CORE::CDataNode* keysNode = domRootNode.FindChild( "keys" );
    if ( GUCEF_NULL == keysNode )
        return false;

    UInt32 localPeerId = GetReplicator().GetLocalPeerId();
    CORE::CDataNode::const_iterator i = keysNode->ConstBegin();
    while ( i != keysNode->ConstEnd() )
    {
        const CORE::CDataNode* keyNode = (*i);
        ++i;
        const CORE::CDataNode* keyValueNode = keyNode->FindChild( "key" );
        if ( GUCEF_NULL == keyValueNode )
            continue;
        const CORE::CVariant& key = keyValueNode->GetValue();
        if ( !CDRNGridKeyOrder::IsUsable( key ) )
            continue;
        const CORE::CDataNode* valueNode = keyNode->FindChild( "value" );
        bool removed = keyNode->GetAttributeValue( "removed" ).AsBool( false, true ) || GUCEF_NULL == valueNode;
        UInt32 index = AddKey( key, InvalidKeyIndex, m_settings.IsReliableKey( key ), m_settings.GetQuantisation( key ) );
        ApplyWrite( index, removed ? CORE::CVariant::Empty : valueNode->GetValue(), removed, localPeerId );
    }
    return true;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace DRN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
