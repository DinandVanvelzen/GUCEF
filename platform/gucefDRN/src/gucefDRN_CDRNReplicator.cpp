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

#include <algorithm>

#ifndef GUCEF_MT_CSCOPEMUTEX_H
#include "gucefMT_CScopeMutex.h"
#define GUCEF_MT_CSCOPEMUTEX_H
#endif /* GUCEF_MT_CSCOPEMUTEX_H ? */

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_DRN_CIDRNACCESSPOLICY_H
#include "gucefDRN_CIDRNAccessPolicy.h"
#define GUCEF_DRN_CIDRNACCESSPOLICY_H
#endif /* GUCEF_DRN_CIDRNACCESSPOLICY_H ? */

#ifndef GUCEF_DRN_CDRNCLOCK_H
#include "gucefDRN_CDRNClock.h"
#define GUCEF_DRN_CDRNCLOCK_H
#endif /* GUCEF_DRN_CDRNCLOCK_H ? */

#ifndef GUCEF_DRN_CDRNITEMSLOSTINFO_H
#include "gucefDRN_CDRNItemsLostInfo.h"
#define GUCEF_DRN_CDRNITEMSLOSTINFO_H
#endif /* GUCEF_DRN_CDRNITEMSLOSTINFO_H ? */

#ifndef GUCEF_DRN_CDRNLEADERSHIPPROTOCOL_H
#include "gucefDRN_CDRNLeadershipProtocol.h"
#define GUCEF_DRN_CDRNLEADERSHIPPROTOCOL_H
#endif /* GUCEF_DRN_CDRNLEADERSHIPPROTOCOL_H ? */

#ifndef GUCEF_DRN_CDRNNODE_H
#include "gucefDRN_CDRNNode.h"
#define GUCEF_DRN_CDRNNODE_H
#endif /* GUCEF_DRN_CDRNNODE_H ? */

#ifndef GUCEF_DRN_CDRNSESSION_H
#include "gucefDRN_CDRNSession.h"
#define GUCEF_DRN_CDRNSESSION_H
#endif /* GUCEF_DRN_CDRNSESSION_H ? */

#include "gucefDRN_CDRNReplicator.h"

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

/** Messages are kept this small on stream channels too, so that one item does not hold up the others */
static const UInt32 MaxMessageBudget = 16 * 1024;

static const UInt32 NoBudgetLimit = 0xFFFFFFFF;

/** Objects of all owners together, in addition to the limit of each */
static const UInt32 MaxItemObjects = 4 * CDRNReplicator::MaxItemObjectsPerOwner;

/** Items in one message of DRN_REPL_ITEM_LIST */
static const UInt32 MaxItemsPerListPart = 1024;

/** An unanswered subscription at the host is repeated after this long, in microseconds: doubles up to the longest */
static const UInt64 MinSubscribeRetry = 1000000;
static const UInt64 MaxSubscribeRetry = 30000000;

/** The block of a contribution: this, then parts until PartEnd */
static const UInt8 ContributionVersion = 1;
static const UInt8 PartEnd      = 0;
static const UInt8 PartItem     = 1;    /**< a grid of the host: owner peer id, item id, whether this member writes it */
static const UInt8 PartKey      = 2;    /**< a key that changed lately: number of its PartItem, the key */

/** What changed longer ago than this reached every member that is there, in microseconds of session time */
static const UInt64 RecentChange = 10000000;

/** A new host waits this long for its members to tell what they have and want, in microseconds */
static const UInt64 MaxAwaitTime = 10000000;

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

const UInt32 CDRNReplicator::MaxItemNameLength;
const UInt32 CDRNReplicator::MaxItemsPerMember;
const UInt32 CDRNReplicator::MaxItemsOfHost;
const UInt32 CDRNReplicator::MaxItemObjectsPerOwner;

/*-------------------------------------------------------------------------*/

UInt8
CDRNReplicator::CStreamComponent::GetMessageClass( void ) const
{GUCEF_TRACE;

    return DRN_MSGCLASS_STREAM;
}

/*-------------------------------------------------------------------------*/

void
CDRNReplicator::CStreamComponent::OnSessionMessage( CDRNSession& /* session */, CDRNPeerLink& link, UInt32 fromPeerId, const CDRNLinkMessage& message )
{GUCEF_TRACE;

    m_replicator->OnComponentMessage( link, fromPeerId, message );
}

/*-------------------------------------------------------------------------*/

bool
CDRNReplicator::CStreamComponent::MayAcceptPacketKind( const CDRNLinkMessage& /* message */ ) const
{GUCEF_TRACE;

    return true;    // judged per item
}

/*-------------------------------------------------------------------------*/

void
CDRNReplicator::CStreamComponent::OnSessionTick( CDRNSession& /* session */, UInt64 /* nodeNow */ )
{GUCEF_TRACE;

    // the replicator ticks the streams with the grids
}

/*-------------------------------------------------------------------------*/

CDRNReplicator::CDRNReplicator( CDRNSession& session )
    : CIDRNSessionComponent()
    , m_session( &session )
    , m_streamComponent()
    , m_items()
    , m_itemList()
    , m_retired()
    , m_dueItems()
    , m_appSubscriptions()
    , m_linkBudgets()
    , m_linkTokens()
    , m_nextItemId( 1 )
    , m_tickSessionTime( 0 )
    , m_txBuffer()
    , m_hasUnusedReplicas( false )
    , m_isSuspended( false )
    , m_lastHostPeerId( 0 )
    , m_toldLinks()
    , m_membersToList()
    , m_membersAwaited()
    , m_listedLinks()
    , m_awaitedUntil( 0 )
{GUCEF_TRACE;

    m_streamComponent.m_replicator = this;
}

/*-------------------------------------------------------------------------*/

CDRNReplicator::~CDRNReplicator()
{GUCEF_TRACE;

    RetireAll();
    for ( UInt32 i=0; i<m_retired.size(); ++i )
        GUCEF_DELETE m_retired[ i ];
    m_retired.clear();
}

/*-------------------------------------------------------------------------*/

void
CDRNReplicator::RetireAll( void )
{GUCEF_TRACE;

    for ( UInt32 i=0; i<m_itemList.size(); ++i )
    {
        CDRNDataItem* item = m_itemList[ i ];
        if ( !item->m_removed )
            item->OnRemoved();
        item->m_subscribeSent = false;
        m_retired.push_back( item );
    }
    m_itemList.clear();
    m_items.clear();
    m_dueItems.clear();
}

/*-------------------------------------------------------------------------*/

void
CDRNReplicator::Reset( void )
{GUCEF_TRACE;

    RetireAll();
    m_appSubscriptions.clear();
    m_nextItemId = 1;
    m_isSuspended = false;
    m_lastHostPeerId = 0;
    m_toldLinks.clear();
    m_membersToList.clear();
    m_membersAwaited.clear();
    m_listedLinks.clear();
}

/*-------------------------------------------------------------------------*/

CDRNSession&
CDRNReplicator::GetSession( void ) const
{GUCEF_TRACE;

    return *m_session;
}

/*-------------------------------------------------------------------------*/

CIDRNSessionComponent*
CDRNReplicator::GetStreamComponent( void )
{GUCEF_TRACE;

    return &m_streamComponent;
}

/*-------------------------------------------------------------------------*/

UInt8
CDRNReplicator::GetMessageClass( void ) const
{GUCEF_TRACE;

    return DRN_MSGCLASS_REPL;
}

/*-------------------------------------------------------------------------*/

CDRNPeerLink*
CDRNReplicator::GetLinkToPeer( UInt32 peerId ) const
{GUCEF_TRACE;
    CDRNSession::CMember* member = m_session->GetMember( peerId );
    if ( GUCEF_NULL == member || member->link.IsNULL() )
        return GUCEF_NULL;
    return member->link.GetPointerAlways();
}

/*-------------------------------------------------------------------------*/

UInt32
CDRNReplicator::GetLocalPeerId( void ) const
{GUCEF_TRACE;
    return m_session->m_localPeerId;
}

/*-------------------------------------------------------------------------*/

bool
CDRNReplicator::IsSequencer( void ) const
{GUCEF_TRACE;
    return CDRNSession::SESSIONSTATE_HOSTING == m_session->m_state;
}

/*-------------------------------------------------------------------------*/

UInt32
CDRNReplicator::GetSequencerPeerId( void ) const
{GUCEF_TRACE;
    return m_session->m_sequencerPeerId;
}

/*-------------------------------------------------------------------------*/

bool
CDRNReplicator::CanHostChange( void ) const
{GUCEF_TRACE;
    return m_session->IsElectionOn();
}

/*-------------------------------------------------------------------------*/

bool
CDRNReplicator::IsSuspended( void ) const
{GUCEF_TRACE;
    return m_isSuspended;
}

/*-------------------------------------------------------------------------*/

bool
CDRNReplicator::HasHost( void ) const
{GUCEF_TRACE;
    return !m_isSuspended && ( IsSequencer() || GUCEF_NULL != GetLinkToPeer( m_session->m_sequencerPeerId ) );
}

/*-------------------------------------------------------------------------*/

bool
CDRNReplicator::AreMembersAwaited( void ) const
{GUCEF_TRACE;
    return !m_membersAwaited.empty();
}

/*-------------------------------------------------------------------------*/

UInt64
CDRNReplicator::GetTickSessionTime( void ) const
{GUCEF_TRACE;
    return m_tickSessionTime;
}

/*-------------------------------------------------------------------------*/

UInt32
CDRNReplicator::GetMessageBudget( UInt32 peerId ) const
{GUCEF_TRACE;
    CDRNPeerLink* link = GetLinkToPeer( peerId );
    if ( GUCEF_NULL == link )
        return 1024;
    UInt32 budget = link->GetMaxUnfragmentedPayload();
    if ( budget > MaxMessageBudget )
        budget = MaxMessageBudget;
    if ( budget < 256 )
        budget = 256;
    return budget;
}

/*-------------------------------------------------------------------------*/

UInt32
CDRNReplicator::GetLinkBudget( UInt32 peerId ) const
{GUCEF_TRACE;
    if ( peerId < m_linkBudgets.size() )
        return m_linkBudgets[ peerId ];
    return NoBudgetLimit;
}

/*-------------------------------------------------------------------------*/

void
CDRNReplicator::ConsumeLinkBudget( UInt32 peerId, UInt32 bytes )
{GUCEF_TRACE;
    if ( peerId >= m_linkBudgets.size() || NoBudgetLimit == m_linkBudgets[ peerId ] )
        return;
    UInt32& budget = m_linkBudgets[ peerId ];
    budget = bytes >= budget ? 0 : budget - bytes;
    if ( peerId < m_linkTokens.size() )
        m_linkTokens[ peerId ].Take( bytes );
}

/*-------------------------------------------------------------------------*/

CDRNDataItem*
CDRNReplicator::LookUp( UInt32 ownerPeerId, UInt32 itemId ) const
{GUCEF_TRACE;
    TItemTable::const_iterator owner = m_items.find( ownerPeerId );
    if ( owner == m_items.end() )
        return GUCEF_NULL;
    const TOwnerItemMap& ownerItems = (*owner).second.items;
    TOwnerItemMap::const_iterator i = ownerItems.find( itemId );
    return i != ownerItems.end() ? (*i).second : GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

CDRNDataItem*
CDRNReplicator::GetItem( UInt32 ownerPeerId, UInt32 itemId ) const
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_session->GetNode().GetLock() );
    CDRNDataItem* item = LookUp( ownerPeerId, itemId );
    if ( GUCEF_NULL != item )
        item->m_isHandedOut = true;
    return item;
}

/*-------------------------------------------------------------------------*/

bool
CDRNReplicator::HasRoomForItem( UInt32 ownerPeerId, bool isOfHost ) const
{GUCEF_TRACE;

    if ( ownerPeerId != m_session->m_localPeerId && m_itemList.size() + m_retired.size() >= MaxItemObjects )
        return false;
    TItemTable::const_iterator owner = m_items.find( ownerPeerId );
    if ( owner == m_items.end() )
        return true;
    const COwnerItems& ownerItems = (*owner).second;
    return ownerItems.liveCount < ( isOfHost ? MaxItemsOfHost : MaxItemsPerMember ) &&
           ( ownerPeerId == m_session->m_localPeerId || ownerItems.items.size() + ownerItems.retiredCount < MaxItemObjectsPerOwner );
}

/*-------------------------------------------------------------------------*/

bool
CDRNReplicator::AddItem( CDRNDataItem* item )
{GUCEF_TRACE;

    // the item ids of an owner are sparse: a service that publishes and destroys items for as long as it runs gives out
    // ids past any table size, and an id destroyed leaves nothing behind
    if ( 0 == item->m_ownerPeerId || 0 == item->m_itemId || item->m_ownerPeerId > DRN_MAX_PEER_ID )
        return false;
    COwnerItems& ownerItems = m_items[ item->m_ownerPeerId ];
    if ( ownerItems.items.find( item->m_itemId ) != ownerItems.items.end() )
        return false;
    ownerItems.items[ item->m_itemId ] = item;
    ++ownerItems.liveCount;
    m_itemList.push_back( item );
    m_dueItems.reserve( m_itemList.size() );
    return true;
}

/*-------------------------------------------------------------------------*/

void
CDRNReplicator::SetRemoved( CDRNDataItem& item )
{GUCEF_TRACE;

    if ( item.m_removed )
        return;
    item.OnRemoved();
    item.m_subscribeSent = false;
    --m_items[ item.m_ownerPeerId ].liveCount;
    if ( !item.m_isOrigin && !item.m_isHandedOut )
        m_hasUnusedReplicas = true;
}

/*-------------------------------------------------------------------------*/

void
CDRNReplicator::Forget( size_t listIndex )
{GUCEF_TRACE;

    // nothing of the replicator refers to the item any more: its entry goes (its publisher does not give out the id
    // again, a late message for it finds no item), it leaves the list of the ticks and the items due this tick
    CDRNDataItem* item = m_itemList[ listIndex ];
    COwnerItems& ownerItems = m_items[ item->m_ownerPeerId ];
    ownerItems.items.erase( item->m_itemId );
    if ( !item->m_removed )
        --ownerItems.liveCount;
    m_itemList.erase( m_itemList.begin() + listIndex );
    for ( UInt32 i=0; i<m_dueItems.size(); )
    {
        if ( m_dueItems[ i ] == item )
            m_dueItems.erase( m_dueItems.begin() + i );
        else
            ++i;
    }
}

/*-------------------------------------------------------------------------*/

void
CDRNReplicator::DeleteUnusedReplicas( void )
{GUCEF_TRACE;

    // the application never got these, so that nothing observes them and no mail of them is under way
    if ( !m_hasUnusedReplicas )
        return;
    m_hasUnusedReplicas = false;
    size_t kept = 0;
    for ( size_t i=0; i<m_itemList.size(); ++i )
    {
        CDRNDataItem* item = m_itemList[ i ];
        if ( item->m_isOrigin || !item->m_removed || item->m_isHandedOut )
        {
            m_itemList[ kept++ ] = item;
            continue;
        }
        m_items[ item->m_ownerPeerId ].items.erase( item->m_itemId );
        GUCEF_DELETE item;
    }
    m_itemList.resize( kept );
    m_dueItems.clear();
}

/*-------------------------------------------------------------------------*/

CDRNDataItem*
CDRNReplicator::LookUpByName( const CORE::CString& itemName, UInt32 ownerPeerId, UInt32 kind ) const
{GUCEF_TRACE;

    for ( UInt32 i=0; i<m_itemList.size(); ++i )
    {
        CDRNDataItem* item = m_itemList[ i ];
        if ( !item->m_removed && ( 0 == kind || (UInt32) item->m_kind == kind ) && item->m_name == itemName && ( 0 == ownerPeerId || item->m_ownerPeerId == ownerPeerId ) )
            return item;
    }
    return GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

CDRNDataItem*
CDRNReplicator::FindItem( const CORE::CString& itemName, UInt32 ownerPeerId ) const
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_session->GetNode().GetLock() );
    CDRNDataItem* item = LookUpByName( itemName, ownerPeerId, 0 );
    if ( GUCEF_NULL != item )
        item->m_isHandedOut = true;
    return item;
}

/*-------------------------------------------------------------------------*/

CDRNDataGrid*
CDRNReplicator::FindGrid( const CORE::CString& itemName, UInt32 ownerPeerId ) const
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_session->GetNode().GetLock() );
    CDRNDataItem* item = LookUpByName( itemName, ownerPeerId, CDRNDataItem::ITEMKIND_GRID );
    if ( GUCEF_NULL != item )
        item->m_isHandedOut = true;
    return static_cast< CDRNDataGrid* >( item );
}

/*-------------------------------------------------------------------------*/

CDRNDataStream*
CDRNReplicator::FindStream( const CORE::CString& itemName, UInt32 ownerPeerId ) const
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_session->GetNode().GetLock() );
    CDRNDataItem* item = LookUpByName( itemName, ownerPeerId, CDRNDataItem::ITEMKIND_STREAM );
    if ( GUCEF_NULL != item )
        item->m_isHandedOut = true;
    return static_cast< CDRNDataStream* >( item );
}

/*-------------------------------------------------------------------------*/

CORE::CString
CDRNReplicator::GetLeadershipUserName( void ) const
{GUCEF_TRACE;

    return "drn.replicator";
}

/*-------------------------------------------------------------------------*/

void
CDRNReplicator::OnLeadershipSuspended( CDRNSession& /* session */ )
{GUCEF_TRACE;

    m_isSuspended = true;
    m_lastHostPeerId = m_session->m_sequencerPeerId;
    for ( UInt32 i=0; i<m_itemList.size(); ++i )
    {
        CDRNDataItem* item = m_itemList[ i ];
        if ( item->m_removed )
            continue;
        if ( item->IsHostItem() )
            static_cast< CDRNDataGrid* >( item )->OnHostSuspended();
        else
        if ( CDRNDataItem::ITEMKIND_STREAM == item->m_kind )
            static_cast< CDRNDataStream* >( item )->OnHostSuspended( m_lastHostPeerId );
    }
}

/*-------------------------------------------------------------------------*/

CDRNReplicator::CHeldKey::CHeldKey( void )
    : sendTime( 0 )
    , itemNumber( 0 )
    , keyIndex( 0 )
    , grid( GUCEF_NULL )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

bool
CDRNReplicator::CHeldKey::operator<( const CHeldKey& other ) const
{GUCEF_TRACE;

    // the newest first
    if ( sendTime != other.sendTime )
        return sendTime > other.sendTime;
    return itemNumber != other.itemNumber ? itemNumber < other.itemNumber : keyIndex < other.keyIndex;
}

/*-------------------------------------------------------------------------*/

void
CDRNReplicator::WriteContribution( CDRNSession& /* session */, CDRNWireWriter& writer )
{GUCEF_TRACE;

    // the end takes one byte
    const UInt32 limit = m_session->m_settings.m_leaderElection.m_maxContributionBytes;
    writer.WriteUInt8( ContributionVersion );

    // lately is before the last change that arrived: until a host counts as gone, no change arrives for a while
    UInt64 lastChange = 0;
    for ( UInt32 i=0; i<m_itemList.size(); ++i )
    {
        const CDRNDataItem* item = m_itemList[ i ];
        const UInt64 last = item->m_removed || !item->IsHostItem() ? 0 : static_cast< const CDRNDataGrid* >( item )->GetLastChangeTime();
        if ( last > lastChange )
            lastChange = last;
    }

    THeldKeyVector heldKeys;
    CDRNDataGrid::TKeyTimeVector changed;
    UInt32 itemNumber = 0;
    for ( UInt32 i=0; i<m_itemList.size(); ++i )
    {
        CDRNDataItem* item = m_itemList[ i ];
        if ( item->m_removed || !item->IsHostItem() )
            continue;
        CDRNDataGrid* grid = static_cast< CDRNDataGrid* >( item );
        if ( !grid->m_settings.m_keepOnHostLoss || !grid->HasState() )
            continue;
        const UInt32 before = writer.GetOffset();
        writer.WriteUInt8( PartItem );
        writer.WriteVarUInt32( grid->m_ownerPeerId );
        writer.WriteVarUInt32( grid->m_itemId );
        writer.WriteBool( grid->m_isOrigin );
        if ( writer.GetOffset() >= limit )
        {
            writer.SetOffset( before );
            break;
        }
        grid->GetKeysChangedSince( lastChange > RecentChange ? lastChange - RecentChange : 0, changed );
        for ( UInt32 n=0; n<changed.size(); ++n )
        {
            CHeldKey heldKey;
            heldKey.sendTime = changed[ n ].first;
            heldKey.keyIndex = changed[ n ].second;
            heldKey.itemNumber = itemNumber;
            heldKey.grid = grid;
            heldKeys.push_back( heldKey );
        }
        ++itemNumber;
    }

    std::sort( heldKeys.begin(), heldKeys.end() );
    for ( UInt32 i=0; i<heldKeys.size(); ++i )
    {
        const UInt32 before = writer.GetOffset();
        writer.WriteUInt8( PartKey );
        writer.WriteVarUInt32( heldKeys[ i ].itemNumber );
        heldKeys[ i ].grid->WriteHeldKey( writer, heldKeys[ i ].keyIndex );
        if ( writer.GetOffset() >= limit )
        {
            // older changes reached the others with more certainty than the newer ones
            writer.SetOffset( before );
            GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "DRNReplicator: " << (UInt32) heldKeys.size() - i << " of " << (UInt32) heldKeys.size() << " keys that changed lately do not fit in maxContributionBytes" );
            break;
        }
    }
    writer.WriteUInt8( PartEnd );
}

/*-------------------------------------------------------------------------*/

bool
CDRNReplicator::ReadContribution( const CDRNContribution& contribution, bool doTake )
{GUCEF_TRACE;

    CDRNWireReader reader( contribution.m_block );
    UInt8 part = 0;
    if ( !reader.ReadUInt8( part ) || ContributionVersion != part )
        return false;

    const UInt64 now = m_session->GetSessionTime();
    GUCEF::vector< CDRNDataGrid* > grids;       // NULL for one that is not here
    GUCEF::vector< bool > isWritten;
    while ( reader.ReadUInt8( part ) )
    {
        if ( PartEnd == part )
            return true;
        if ( PartItem == part )
        {
            UInt32 ownerPeerId = 0;
            UInt32 itemId = 0;
            bool isOrigin = false;
            if ( !reader.ReadVarUInt32( ownerPeerId ) || !reader.ReadVarUInt32( itemId ) || !reader.ReadBool( isOrigin ) )
                return false;
            CDRNDataItem* item = LookUp( ownerPeerId, itemId );
            const bool isHere = GUCEF_NULL != item && !item->m_removed && item->IsHostItem();
            grids.push_back( isHere ? static_cast< CDRNDataGrid* >( item ) : GUCEF_NULL );
            isWritten.push_back( isOrigin && contribution.m_peerId == m_lastHostPeerId );
            continue;
        }
        UInt32 itemNumber = 0;
        if ( PartKey != part || !reader.ReadVarUInt32( itemNumber ) || itemNumber >= grids.size() )
            return false;
        if ( !CDRNDataGrid::ReadHeldKey( reader, doTake ? grids[ itemNumber ] : GUCEF_NULL, now, isWritten[ itemNumber ] ) )
            return false;
    }
    return false;
}

/*-------------------------------------------------------------------------*/

bool
CDRNReplicator::OnLeadershipTaken( CDRNSession& /* session */, const TDRNContributionVector& contributions )
{GUCEF_TRACE;

    // one that cannot be read is no reason to have no host: what is here goes on without it
    for ( UInt32 i=0; i<contributions.size(); ++i )
    {
        if ( !ReadContribution( contributions[ i ], false ) )
        {
            GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "DRNReplicator: The contribution of member " << contributions[ i ].m_peerId << " cannot be read, it is left out" );
            continue;
        }
        ReadContribution( contributions[ i ], true );
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CDRNReplicator::IsReadyToLead( const CDRNSession& /* session */ ) const
{GUCEF_TRACE;

    return true;
}

/*-------------------------------------------------------------------------*/

void
CDRNReplicator::WriteResume( CDRNSession& /* session */, CDRNWireWriter& writer )
{GUCEF_TRACE;

    // the grids of the host that go on: { owner peer id, item id }, 0
    const UInt32 limit = m_session->m_settings.m_leaderElection.m_maxContributionBytes;
    writer.WriteUInt8( ContributionVersion );
    for ( UInt32 i=0; i<m_itemList.size(); ++i )
    {
        const CDRNDataItem* item = m_itemList[ i ];
        if ( item->m_removed || !item->IsHostItem() )
            continue;
        const CDRNDataGrid* grid = static_cast< const CDRNDataGrid* >( item );
        if ( !grid->m_isOrigin && !( grid->m_settings.m_keepOnHostLoss && grid->HasState() ) )
            continue;
        const UInt32 before = writer.GetOffset();
        writer.WriteVarUInt32( grid->m_ownerPeerId );
        writer.WriteVarUInt32( grid->m_itemId );
        if ( writer.GetOffset() >= limit )
        {
            writer.SetOffset( before );
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, "DRNReplicator: Not all grids of the host fit in maxContributionBytes, the others are lost" );
            break;
        }
    }
    writer.WriteVarUInt32( 0 );
}

/*-------------------------------------------------------------------------*/

bool
CDRNReplicator::OnLeadershipResumed( CDRNSession& /* session */, CDRNWireReader& reader )
{GUCEF_TRACE;

    UInt8 version = 0;
    if ( !reader.ReadUInt8( version ) || ContributionVersion != version )
        return false;
    TItemKeySet kept;
    while ( true )
    {
        UInt32 ownerPeerId = 0;
        UInt32 itemId = 0;
        if ( !reader.ReadVarUInt32( ownerPeerId ) )
            return false;
        if ( 0 == ownerPeerId )
            break;
        if ( !reader.ReadVarUInt32( itemId ) )
            return false;
        kept.insert( TItemKey( ownerPeerId, itemId ) );
    }

    const bool isHost = IsSequencer();
    CDRNItemsLostInfoEventData lostEventData;
    CDRNItemsLostInfo& lost = lostEventData.GetData();
    for ( UInt32 i=0; i<m_itemList.size(); ++i )
    {
        CDRNDataItem* item = m_itemList[ i ];
        if ( item->m_removed || !item->IsHostItem() )
            continue;
        if ( kept.find( TItemKey( item->m_ownerPeerId, item->m_itemId ) ) != kept.end() )
        {
            const bool wasOrigin = item->m_isOrigin;
            static_cast< CDRNDataGrid* >( item )->OnHostResumed( isHost );
            KeepWhenNeeded( *item );
            // whoever created it here goes on reading it
            if ( wasOrigin && !isHost && item->m_ownerPeerId == m_session->m_localPeerId )
                item->m_appSubscribed = true;
            continue;
        }
        if ( CDRNSession::LatencyGridName != item->m_name )
        {
            CDRNItemInfo info;
            info.m_ownerPeerId = item->m_ownerPeerId;
            info.m_itemId = item->m_itemId;
            info.m_name = item->m_name;
            info.m_kind = item->m_kind;
            lost.m_items.push_back( info );
        }
        MarkRemoved( *item );
    }

    // who serves whom depends on who is the host. A member serves its own items alone
    for ( UInt32 i=0; i<m_itemList.size(); ++i )
    {
        CDRNDataItem* item = m_itemList[ i ];
        if ( isHost || item->m_isOrigin )
            continue;
        while ( item->m_subscriberCount > 0 )
        {
            const UInt32 before = item->m_subscriberCount;
            item->OnSubscriberLost( item->GetSubscriberPeerId( 0 ) );
            if ( item->m_subscriberCount >= before )
                break;
        }
    }
    RemoveLostSubscribers();
    m_isSuspended = false;
    for ( UInt32 i=0; i<m_itemList.size(); ++i )
        if ( CDRNDataItem::ITEMKIND_STREAM == m_itemList[ i ]->m_kind )
            static_cast< CDRNDataStream* >( m_itemList[ i ] )->OnHostResumed( isHost );
    for ( UInt32 i=0; i<m_itemList.size(); ++i )
    {
        CDRNDataItem* item = m_itemList[ i ];
        if ( !item->m_isOrigin && !item->m_removed && ( item->IsHostItem() || !item->m_subscribeSent || item->m_upstreamPeerId != ChooseUpstream( *item ) ) )
            RenewSubscription( *item );
    }

    // every member tells the host what it has and wants, and the host tells them what there is: CatchUpWithMembers()
    m_toldLinks.clear();
    m_membersToList.clear();
    m_membersAwaited.clear();
    m_listedLinks.clear();
    m_awaitedUntil = CDRNClock::NowInMicroseconds() + MaxAwaitTime;
    const CDRNSession::TMemberVector& members = m_session->m_members;
    for ( UInt32 i=0; isHost && i<members.size(); ++i )
    {
        const CDRNSession::CMember* member = members[ i ];
        if ( GUCEF_NULL != member && !member->isLocal && !member->link.IsNULL() )
            m_membersAwaited.insert( member->peerId );
    }

    if ( !lost.m_items.empty() )
    {
        lost.m_reason = "the new host does not have them";
        GUCEF_WARNING_LOG( CORE::LOGLEVEL_IMPORTANT, "DRNReplicator: " << (UInt32) lost.m_items.size() << " grids of the host are lost, the new host does not have them" );
        m_session->Emit( CDRNSession::ItemsLostEvent, &lostEventData );
    }
    return true;
}

/*-------------------------------------------------------------------------*/

void
CDRNReplicator::RenewSubscription( CDRNDataItem& item )
{GUCEF_TRACE;

    item.m_subscribeSent = false;
    item.OnResubscribe();
    UpdateUpstream( item );
}

/*-------------------------------------------------------------------------*/

void
CDRNReplicator::RemoveLostSubscribers( void )
{GUCEF_TRACE;

    for ( UInt32 i=0; i<m_itemList.size(); ++i )
    {
        CDRNDataItem* item = m_itemList[ i ];
        for ( UInt32 n=item->m_subscriberCount; n>0; --n )
        {
            const UInt32 peerId = item->GetSubscriberPeerId( n-1 );
            if ( GUCEF_NULL == GetLinkToPeer( peerId ) )
                item->OnSubscriberLost( peerId );
        }
    }
}

/*-------------------------------------------------------------------------*/

void
CDRNReplicator::AnnounceAllTo( UInt32 peerId )
{GUCEF_TRACE;

    for ( UInt32 i=0; i<m_itemList.size(); ++i )
    {
        const CDRNDataItem* item = m_itemList[ i ];
        if ( !item->m_removed && item->m_ownerPeerId != peerId )
            SendAnnounce( peerId, *item );
    }
}

/*-------------------------------------------------------------------------*/

void
CDRNReplicator::CatchUpWithMembers( UInt64 nodeNow )
{GUCEF_TRACE;

    if ( !CanHostChange() || m_isSuspended )
        return;

    if ( !IsSequencer() )
    {
        // the host may have missed what happened here while there was no link with it, or another host while it was none
        const UInt32 hostPeerId = m_session->m_sequencerPeerId;
        CDRNPeerLink* link = GetLinkToPeer( hostPeerId );
        if ( GUCEF_NULL == link )
        {
            m_toldLinks.clear();
            return;
        }
        TPeerLinkMap::const_iterator told = m_toldLinks.find( hostPeerId );
        if ( told != m_toldLinks.end() && (*told).second.GetPointerAlways() == link )
            return;
        if ( told != m_toldLinks.end() )
            RenewSubscriptionsAt( hostPeerId );
        m_toldLinks.clear();
        m_toldLinks[ hostPeerId ] = m_session->GetMember( hostPeerId )->link;
        for ( UInt32 i=0; i<m_itemList.size(); ++i )
        {
            const CDRNDataItem* item = m_itemList[ i ];
            if ( item->m_isOrigin && !item->m_removed )
                SendAnnounce( hostPeerId, *item );
        }
        SendItemList( hostPeerId );
        return;
    }

    const CDRNSession::TMemberVector& members = m_session->m_members;
    for ( UInt32 i=0; i<members.size(); ++i )
    {
        const CDRNSession::CMember* member = members[ i ];
        if ( GUCEF_NULL == member || member->isLocal )
            continue;
        const UInt32 peerId = member->peerId;
        TPeerLinkMap::iterator told = m_toldLinks.find( peerId );
        if ( member->link.IsNULL() )
        {
            if ( told != m_toldLinks.end() )
                m_toldLinks.erase( told );
            m_membersToList.erase( peerId );
            m_membersAwaited.erase( peerId );
            m_listedLinks.erase( peerId );
            continue;
        }
        if ( told != m_toldLinks.end() && (*told).second.GetPointerAlways() == member->link.GetPointerAlways() )
            continue;
        if ( told != m_toldLinks.end() )
            RenewSubscriptionsAt( peerId );
        m_toldLinks[ peerId ] = member->link;
        AnnounceAllTo( peerId );
        m_membersToList.insert( peerId );
        TPeerLinkMap::const_iterator listed = m_listedLinks.find( peerId );
        if ( nodeNow < m_awaitedUntil && ( listed == m_listedLinks.end() || (*listed).second.GetPointerAlways() != member->link.GetPointerAlways() ) )
            m_membersAwaited.insert( peerId );
    }

    // the list is complete when every member told what it has
    if ( nodeNow >= m_awaitedUntil )
        m_membersAwaited.clear();
    if ( !m_membersAwaited.empty() || m_membersToList.empty() )
        return;
    for ( TPeerIdSet::const_iterator i=m_membersToList.begin(); i!=m_membersToList.end(); ++i )
        SendItemList( *i );
    m_membersToList.clear();
}

/*-------------------------------------------------------------------------*/

void
CDRNReplicator::SendItemList( UInt32 toPeerId )
{GUCEF_TRACE;

    CDRNPeerLink* link = GetLinkToPeer( toPeerId );
    if ( GUCEF_NULL == link || link->GetRemoteProtocolMinor() < DRN_PROTOCOL_MINOR_LEADER_ELECTION )
        return;

    // the tables are in ascending order: owner peer id, item id
    GUCEF::vector< TItemKey > keys;
    const bool isHost = IsSequencer();
    for ( TItemTable::const_iterator o=m_items.begin(); o!=m_items.end(); ++o )
    {
        const TOwnerItemMap& ownerItems = (*o).second.items;
        for ( TOwnerItemMap::const_iterator i=ownerItems.begin(); i!=ownerItems.end(); ++i )
        {
            const CDRNDataItem* item = (*i).second;
            if ( !item->m_removed && ( isHost ? ( item->IsHostItem() || item->m_ownerPeerId != toPeerId ) : item->m_isOrigin ) )
                keys.push_back( TItemKey( item->m_ownerPeerId, item->m_itemId ) );
        }
    }

    TItemKey from( 0, 0 );
    size_t next = 0;
    bool isLast = false;
    while ( !isLast )
    {
        size_t end = next + MaxItemsPerListPart;
        if ( end >= keys.size() )
        {
            end = keys.size();
            isLast = true;
        }
        m_txBuffer.SetDataSize( 0 );
        CDRNWireWriter writer( m_txBuffer );
        writer.WriteVarUInt32( m_session->m_localPeerId );
        writer.WriteVarUInt32( 0 );
        writer.WriteVarUInt32( from.first );
        writer.WriteVarUInt32( from.second );
        writer.WriteBool( isLast );
        writer.WriteVarUInt32( (UInt32) ( end - next ) );
        for ( ; next<end; ++next )
        {
            from = keys[ next ];
            writer.WriteVarUInt32( from.first );
            writer.WriteVarUInt32( from.second );
        }
        link->Send( DRN_LANE_RELIABLE_ORDERED, DRN_MSGCLASS_REPL, DRN_REPL_ITEM_LIST, m_txBuffer.GetConstBufferPtr(), writer.GetOffset() );
    }
}

/*-------------------------------------------------------------------------*/

void
CDRNReplicator::HandleItemList( UInt32 fromPeerId, CDRNWireReader& reader )
{GUCEF_TRACE;

    const bool isHost = IsSequencer();
    if ( !CanHostChange() || m_isSuspended || ( !isHost && fromPeerId != m_session->m_sequencerPeerId ) )
        return;

    // the part says what there is after one item up to the last one it names, and the last part to the end
    TItemKey from( 0, 0 );
    bool isLast = false;
    UInt32 count = 0;
    if ( !reader.ReadVarUInt32( from.first ) || !reader.ReadVarUInt32( from.second ) || !reader.ReadBool( isLast ) ||
         !CDRNLeadershipProtocol::ReadCount( reader, count, MaxItemsPerListPart ) || ( 0 == count && !isLast ) )
        return;
    TItemKeySet listed;
    for ( UInt32 i=0; i<count; ++i )
    {
        TItemKey key( 0, 0 );
        if ( !reader.ReadVarUInt32( key.first ) || !reader.ReadVarUInt32( key.second ) )
            return;
        listed.insert( key );
    }

    GUCEF::vector< TItemKey > gone;
    for ( UInt32 i=0; i<m_itemList.size(); ++i )
    {
        const CDRNDataItem* item = m_itemList[ i ];
        if ( item->m_removed || item->m_isOrigin )
            continue;
        if ( isHost && ( item->IsHostItem() || item->m_ownerPeerId != fromPeerId ) )
            continue;
        const TItemKey key( item->m_ownerPeerId, item->m_itemId );
        if ( from < key && ( isLast || !( *listed.rbegin() < key ) ) && listed.find( key ) == listed.end() )
            gone.push_back( key );
    }
    for ( UInt32 i=0; i<gone.size(); ++i )
        HandleItemRemoved( fromPeerId, gone[ i ].first, gone[ i ].second );
    if ( isLast && isHost )
    {
        m_membersAwaited.erase( fromPeerId );
        m_listedLinks[ fromPeerId ] = m_session->GetMember( fromPeerId )->link;
    }
    // the host tells what there is once it heard every member
    for ( UInt32 i=0; isLast && !isHost && i<m_itemList.size(); ++i )
        if ( CDRNDataItem::ITEMKIND_STREAM == m_itemList[ i ]->m_kind )
            static_cast< CDRNDataStream* >( m_itemList[ i ] )->OnHostSettled();
}

/*-------------------------------------------------------------------------*/

void
CDRNReplicator::GetItems( TDRNItemInfoVector& items ) const
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_session->GetNode().GetLock() );
    items.clear();
    for ( UInt32 i=0; i<m_itemList.size(); ++i )
    {
        const CDRNDataItem* item = m_itemList[ i ];
        if ( item->m_removed )
            continue;
        CDRNItemInfo info;
        info.m_ownerPeerId = item->m_ownerPeerId;
        info.m_itemId = item->m_itemId;
        info.m_name = item->m_name;
        info.m_kind = item->m_kind;
        items.push_back( info );
    }
}

/*-------------------------------------------------------------------------*/

void
CDRNReplicator::EmitItemEvent( const CORE::CEvent& eventid, const CDRNDataItem& item )
{GUCEF_TRACE;

    CDRNItemInfoEventData eventData;
    CDRNItemInfo& info = eventData.GetData();
    info.m_ownerPeerId = item.m_ownerPeerId;
    info.m_itemId = item.m_itemId;
    info.m_name = item.m_name;
    info.m_kind = item.m_kind;
    m_session->Emit( eventid, &eventData );
}

/*-------------------------------------------------------------------------*/

void
CDRNReplicator::SendItemReference( UInt32 toPeerId, UInt32 opcode, const CDRNDataItem& item )
{GUCEF_TRACE;

    CDRNPeerLink* link = GetLinkToPeer( toPeerId );
    if ( GUCEF_NULL == link )
        return;
    m_txBuffer.SetDataSize( 0 );
    CDRNWireWriter writer( m_txBuffer );
    writer.WriteVarUInt32( item.m_ownerPeerId );
    writer.WriteVarUInt32( item.m_itemId );
    link->Send( DRN_LANE_RELIABLE_ORDERED, DRN_MSGCLASS_REPL, opcode, m_txBuffer.GetConstBufferPtr(), writer.GetOffset() );
}

/*-------------------------------------------------------------------------*/

void
CDRNReplicator::SendAnnounce( UInt32 toPeerId, const CDRNDataItem& item )
{GUCEF_TRACE;

    CDRNPeerLink* link = GetLinkToPeer( toPeerId );
    if ( GUCEF_NULL == link )
        return;
    m_txBuffer.SetDataSize( 0 );
    CDRNWireWriter writer( m_txBuffer );
    writer.WriteVarUInt32( item.m_ownerPeerId );
    writer.WriteVarUInt32( item.m_itemId );
    writer.WriteString( item.m_name );
    writer.WriteUInt8( (UInt8) item.m_kind );
    item.WriteAnnounceSettings( writer, CanHostChange() );
    link->Send( DRN_LANE_RELIABLE_ORDERED, DRN_MSGCLASS_REPL, DRN_REPL_ITEM_ANNOUNCE, m_txBuffer.GetConstBufferPtr(), writer.GetOffset() );
}

/*-------------------------------------------------------------------------*/

void
CDRNReplicator::AnnounceToOthers( const CDRNDataItem& item, UInt32 exceptPeerId )
{GUCEF_TRACE;

    const CDRNSession::TMemberVector& members = m_session->m_members;
    for ( UInt32 i=0; i<members.size(); ++i )
    {
        const CDRNSession::CMember* member = members[ i ];
        if ( GUCEF_NULL == member || member->isLocal || member->link.IsNULL() )
            continue;
        if ( member->peerId == exceptPeerId || member->peerId == item.m_ownerPeerId )
            continue;
        SendAnnounce( member->peerId, item );
    }
}

/*-------------------------------------------------------------------------*/

void
CDRNReplicator::SendItemRemoved( UInt32 toPeerId, UInt32 ownerPeerId, UInt32 itemId )
{GUCEF_TRACE;

    CDRNPeerLink* link = GetLinkToPeer( toPeerId );
    if ( GUCEF_NULL == link )
        return;
    UInt8 payload[ 16 ];
    UInt32 size = CDRNWireWriter::EncodeVarUInt64( ownerPeerId, payload );
    size += CDRNWireWriter::EncodeVarUInt64( itemId, payload + size );
    link->Send( DRN_LANE_RELIABLE_ORDERED, DRN_MSGCLASS_REPL, DRN_REPL_ITEM_REMOVED, payload, size );
}

/*-------------------------------------------------------------------------*/

bool
CDRNReplicator::CanPublish( const CORE::CString& name, const char* kind ) const
{GUCEF_TRACE;

    if ( name.IsNULLOrEmpty() || name.ByteSize() > MaxItemNameLength + 1 )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "DRNReplicator: A " << kind << " needs a name, of at most " << MaxItemNameLength << " bytes" );
        return false;
    }
    if ( !HasRoomForItem( m_session->m_localPeerId, IsSequencer() ) )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "DRNReplicator: This member publishes too many items for " << kind << " \"" << name << "\"" );
        return false;
    }
    for ( UInt32 i=0; i<m_itemList.size(); ++i )
    {
        // the host writes what it took over beside its own items
        if ( m_itemList[ i ]->m_isOrigin && !m_itemList[ i ]->m_removed && m_itemList[ i ]->m_name == name )
        {
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "DRNReplicator: This member already publishes an item named \"" << name << "\"" );
            return false;
        }
    }
    return true;
}

/*-------------------------------------------------------------------------*/

CDRNDataGrid*
CDRNReplicator::CreateGrid( const CDRNDataGridSettings& settings )
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_session->GetNode().GetLock() );

    if ( !m_session->IsActive() || 0 == m_session->m_localPeerId )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "DRNReplicator: Grid \"" << settings.m_name << "\" needs an active session" );
        return GUCEF_NULL;
    }
    if ( DRN_AUTHORITY_OWNER != settings.m_authority && m_isSuspended )
        return GUCEF_NULL;  // the members are told of the grids of the host when they go on
    if ( DRN_AUTHORITY_OWNER != settings.m_authority && !IsSequencer() )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "DRNReplicator: Grid \"" << settings.m_name << "\" has " << CDRNDataGridSettings::AuthorityToString( settings.m_authority ) << " authority, only the sequencer creates such grids" );
        return GUCEF_NULL;
    }
    if ( !CanPublish( settings.m_name, "grid" ) )
        return GUCEF_NULL;

    const UInt32 localPeerId = m_session->m_localPeerId;
    CDRNDataGrid* grid = GUCEF_NEW CDRNDataGrid( *this, settings );
    grid->m_isOrigin = true;
    CORE::CString refusal;
    if ( !grid->MakePlan( refusal ) )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "DRNReplicator: Grid \"" << settings.m_name << "\" is not created. " << refusal );
        GUCEF_DELETE grid;
        return GUCEF_NULL;
    }
    grid->m_ownerPeerId = localPeerId;
    grid->m_itemId = m_nextItemId++;
    if ( 0 == m_nextItemId )
        m_nextItemId = 1;       // 0 is no item id
    grid->m_isHandedOut = true;
    grid->m_snapshotComplete = true;
    if ( CDRNSession::LatencyGridName == settings.m_name )
        grid->m_settings.m_keepOnHostLoss = false;    // every host measures its own
    grid->EnsureSlotCount( settings.m_capacity > 0 ? settings.m_capacity : 1 );
    grid->SetProtectionClass( settings.m_protection );
    grid->m_settings.m_protection = grid->m_protectionClass;
    if ( !AddItem( grid ) )
    {
        GUCEF_DELETE grid;
        return GUCEF_NULL;
    }

    if ( IsSequencer() )
        AnnounceToOthers( *grid, 0 );
    else
        SendAnnounce( m_session->m_sequencerPeerId, *grid );

    GUCEF_LOG( CORE::LOGLEVEL_BELOW_NORMAL, "DRNReplicator: Publishing grid \"" << settings.m_name << "\" as item " << localPeerId << "." << grid->m_itemId );
    return grid;
}

/*-------------------------------------------------------------------------*/

CDRNDataStream*
CDRNReplicator::CreateStream( const CDRNDataStreamSettings& settings )
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_session->GetNode().GetLock() );

    if ( !m_session->IsActive() || 0 == m_session->m_localPeerId )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "DRNReplicator: Stream \"" << settings.name << "\" needs an active session" );
        return GUCEF_NULL;
    }
    if ( !CanPublish( settings.name, "stream" ) )
        return GUCEF_NULL;

    const UInt32 localPeerId = m_session->m_localPeerId;
    CDRNDataStream* stream = GUCEF_NEW CDRNDataStream( *this, settings );
    stream->m_ownerPeerId = localPeerId;
    stream->m_itemId = m_nextItemId++;
    if ( 0 == m_nextItemId )
        m_nextItemId = 1;       // 0 is no item id
    stream->m_isOrigin = true;
    stream->m_isHandedOut = true;
    stream->m_snapshotComplete = true;
    stream->m_ringStarted = true;
    stream->SetProtectionClass( settings.protection );
    stream->m_settings.protection = stream->m_protectionClass;
    if ( !stream->InitPublisher() || !AddItem( stream ) )
    {
        GUCEF_DELETE stream;
        return GUCEF_NULL;
    }

    if ( IsSequencer() )
        AnnounceToOthers( *stream, 0 );
    else
        SendAnnounce( m_session->m_sequencerPeerId, *stream );

    GUCEF_LOG( CORE::LOGLEVEL_BELOW_NORMAL, "DRNReplicator: Publishing stream \"" << settings.name << "\" as item " << localPeerId << "." << stream->m_itemId );
    return stream;
}

/*-------------------------------------------------------------------------*/

bool
CDRNReplicator::RemoveItem( CDRNDataItem* item )
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_session->GetNode().GetLock() );
    if ( GUCEF_NULL == item || !item->m_isOrigin || item->m_removed || LookUp( item->m_ownerPeerId, item->m_itemId ) != item )
        return false;

    SetRemoved( *item );
    if ( IsSequencer() )
    {
        const CDRNSession::TMemberVector& members = m_session->m_members;
        for ( UInt32 i=0; i<members.size(); ++i )
        {
            const CDRNSession::CMember* member = members[ i ];
            if ( GUCEF_NULL != member && !member->isLocal && !member->link.IsNULL() )
                SendItemRemoved( member->peerId, item->m_ownerPeerId, item->m_itemId );
        }
    }
    else
    {
        SendItemRemoved( m_session->m_sequencerPeerId, item->m_ownerPeerId, item->m_itemId );
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CDRNReplicator::DestroyItem( CDRNDataItem* item )
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_session->GetNode().GetLock() );
    if ( GUCEF_NULL == item )
        return false;

    // an item that was destroyed before is found by its address alone: its memory is gone
    size_t listIndex = 0;
    while ( listIndex < m_itemList.size() && m_itemList[ listIndex ] != item )
        ++listIndex;
    if ( listIndex == m_itemList.size() )
    {
        // a replica whose place another one took
        for ( size_t i=0; i<m_retired.size(); ++i )
        {
            if ( m_retired[ i ] != item || item->m_isOrigin )
                continue;
            TItemTable::iterator owner = m_items.find( item->m_ownerPeerId );
            if ( owner != m_items.end() && (*owner).second.retiredCount > 0 )
                --(*owner).second.retiredCount;
            m_retired.erase( m_retired.begin() + i );
            GUCEF_DELETE item;
            return true;
        }
        return false;
    }
    if ( !item->m_isOrigin && !item->m_removed )
        return false;

    // the members are told as by RemoveItem(). The mail of the item to the application goes with it (CDRNApplicationNotifier)
    if ( !item->m_removed )
        RemoveItem( item );
    Forget( listIndex );
    GUCEF_DELETE item;
    return true;
}

/*-------------------------------------------------------------------------*/

UInt32
CDRNReplicator::GetItemObjectCount( void ) const
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_session->GetNode().GetLock() );
    return (UInt32) ( m_itemList.size() + m_retired.size() );
}

/*-------------------------------------------------------------------------*/

bool
CDRNReplicator::MatchesAppSubscription( const CDRNDataItem& item ) const
{GUCEF_TRACE;
    for ( UInt32 i=0; i<m_appSubscriptions.size(); ++i )
    {
        const CAppSubscription& subscription = m_appSubscriptions[ i ];
        if ( subscription.name == item.m_name && ( 0 == subscription.ownerPeerId || subscription.ownerPeerId == item.m_ownerPeerId ) )
            return true;
    }
    return false;
}

/*-------------------------------------------------------------------------*/

const CDRNReplicator::CAppSubscription*
CDRNReplicator::FindAppSubscription( const CDRNDataItem& item ) const
{GUCEF_TRACE;
    // the subscription for this owner first, then the one for every owner
    const CAppSubscription* anyOwner = GUCEF_NULL;
    for ( UInt32 i=0; i<m_appSubscriptions.size(); ++i )
    {
        const CAppSubscription& subscription = m_appSubscriptions[ i ];
        if ( subscription.name != item.m_name )
            continue;
        if ( subscription.ownerPeerId == item.m_ownerPeerId )
            return &subscription;
        if ( 0 == subscription.ownerPeerId )
            anyOwner = &subscription;
    }
    return anyOwner;
}

/*-------------------------------------------------------------------------*/

void
CDRNReplicator::ApplySubscribeOptions( CDRNDataItem& item, const CDRNSubscribeOptions& options )
{GUCEF_TRACE;

    if ( CDRNDataItem::ITEMKIND_STREAM == item.m_kind )
        static_cast< CDRNDataStream& >( item ).ApplySubscribeOptions( options );
}

/*-------------------------------------------------------------------------*/

void
CDRNReplicator::SetAppSubscribed( CDRNDataItem& item )
{GUCEF_TRACE;

    const bool isFilled = !item.m_appSubscribed && item.m_isKept && item.m_subscribeSent && item.m_snapshotComplete;
    item.m_appSubscribed = true;
    UpdateUpstream( item );
    // the replica that is kept for a change of host has what the application waits for
    if ( isFilled )
        item.Emit( CDRNDataItem::SnapshotCompleteEvent );
}

/*-------------------------------------------------------------------------*/

bool
CDRNReplicator::Subscribe( const CORE::CString& itemName, UInt32 ownerPeerId )
{GUCEF_TRACE;

    return Subscribe( itemName, ownerPeerId, CDRNSubscribeOptions() );
}

/*-------------------------------------------------------------------------*/

bool
CDRNReplicator::Subscribe( const CORE::CString& itemName, UInt32 ownerPeerId, const CDRNSubscribeOptions& options )
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_session->GetNode().GetLock() );
    if ( itemName.IsNULLOrEmpty() )
        return false;

    bool known = false;
    for ( UInt32 i=0; i<m_appSubscriptions.size(); ++i )
    {
        if ( m_appSubscriptions[ i ].name == itemName && m_appSubscriptions[ i ].ownerPeerId == ownerPeerId )
        {
            m_appSubscriptions[ i ].options = options;
            known = true;
        }
    }
    if ( !known )
    {
        CAppSubscription subscription;
        subscription.name = itemName;
        subscription.ownerPeerId = ownerPeerId;
        subscription.options = options;
        m_appSubscriptions.push_back( subscription );
    }

    for ( UInt32 i=0; i<m_itemList.size(); ++i )
    {
        CDRNDataItem* item = m_itemList[ i ];
        if ( item->m_isOrigin || item->m_removed || item->m_name != itemName || ( 0 != ownerPeerId && item->m_ownerPeerId != ownerPeerId ) )
            continue;
        ApplySubscribeOptions( *item, options );
        SetAppSubscribed( *item );
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CDRNReplicator::Unsubscribe( const CORE::CString& itemName, UInt32 ownerPeerId )
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_session->GetNode().GetLock() );
    bool found = false;
    for ( UInt32 i=0; i<m_appSubscriptions.size(); )
    {
        if ( m_appSubscriptions[ i ].name == itemName && m_appSubscriptions[ i ].ownerPeerId == ownerPeerId )
        {
            m_appSubscriptions.erase( m_appSubscriptions.begin() + i );
            found = true;
        }
        else
        {
            ++i;
        }
    }

    for ( UInt32 i=0; i<m_itemList.size(); ++i )
    {
        CDRNDataItem* item = m_itemList[ i ];
        if ( item->m_isOrigin || !item->m_appSubscribed || item->m_name != itemName || ( 0 != ownerPeerId && item->m_ownerPeerId != ownerPeerId ) )
            continue;
        if ( MatchesAppSubscription( *item ) )
            continue;
        item->m_appSubscribed = false;
        UpdateUpstream( *item );
        found = true;
    }
    return found;
}

/*-------------------------------------------------------------------------*/

bool
CDRNReplicator::Subscribe( CDRNDataItem& item )
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_session->GetNode().GetLock() );
    if ( item.m_isOrigin || item.m_removed )
        return false;
    SetAppSubscribed( item );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CDRNReplicator::Unsubscribe( CDRNDataItem& item )
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_session->GetNode().GetLock() );
    if ( item.m_isOrigin || !item.m_appSubscribed )
        return false;
    item.m_appSubscribed = false;
    UpdateUpstream( item );
    return true;
}

/*-------------------------------------------------------------------------*/

UInt32
CDRNReplicator::ChooseUpstream( const CDRNDataItem& item ) const
{GUCEF_TRACE;
    const UInt32 ownerPeerId = item.GetAuthorityPeerId();
    if ( ownerPeerId == m_session->m_localPeerId )
        return 0;
    if ( IsSequencer() )
        return GUCEF_NULL != GetLinkToPeer( ownerPeerId ) ? ownerPeerId : 0;
    if ( DRN_TOPOLOGY_PEER_TO_PEER == m_session->m_topology && GUCEF_NULL != GetLinkToPeer( ownerPeerId ) )
        return ownerPeerId;
    UInt32 sequencerPeerId = m_session->m_sequencerPeerId;
    return GUCEF_NULL != GetLinkToPeer( sequencerPeerId ) ? sequencerPeerId : 0;
}

/*-------------------------------------------------------------------------*/

void
CDRNReplicator::SendSubscribe( CDRNDataItem& item, UInt32 flags )
{GUCEF_TRACE;

    CDRNPeerLink* link = GetLinkToPeer( item.m_upstreamPeerId );
    if ( GUCEF_NULL == link )
    {
        item.m_subscribeSent = false;
        return;
    }
    item.OnResubscribe();
    m_txBuffer.SetDataSize( 0 );
    CDRNWireWriter writer( m_txBuffer );
    writer.WriteVarUInt32( item.m_ownerPeerId );
    writer.WriteVarUInt32( item.m_itemId );
    writer.WriteVarUInt32( flags );
    item.WriteSubscribeParams( writer );
    link->Send( DRN_LANE_RELIABLE_ORDERED, DRN_MSGCLASS_REPL, DRN_REPL_SUBSCRIBE, m_txBuffer.GetConstBufferPtr(), writer.GetOffset() );
    item.m_subscribeSent = true;
    item.m_subscribeRetryDelay = 0 == item.m_subscribeRetryDelay ? MinSubscribeRetry : 2 * item.m_subscribeRetryDelay;
    if ( item.m_subscribeRetryDelay > MaxSubscribeRetry )
        item.m_subscribeRetryDelay = MaxSubscribeRetry;
    item.m_subscribeRetryTime = CDRNClock::NowInMicroseconds() + item.m_subscribeRetryDelay;
}

/*-------------------------------------------------------------------------*/

bool
CDRNReplicator::IsWanted( const CDRNDataItem& item ) const
{GUCEF_TRACE;

    return item.m_appSubscribed || item.m_isKept || item.m_subscriberCount > 0;
}

/*-------------------------------------------------------------------------*/

void
CDRNReplicator::KeepWhenNeeded( CDRNDataItem& item )
{GUCEF_TRACE;

    item.m_isKept = !item.m_isOrigin && item.IsHostItem() && CanHostChange() && m_session->m_settings.m_leaderElection.m_eligible &&
                    static_cast< CDRNDataGrid& >( item ).m_settings.m_keepOnHostLoss;
}

/*-------------------------------------------------------------------------*/

void
CDRNReplicator::RepeatSubscription( CDRNDataItem& item, UInt64 nodeNow )
{GUCEF_TRACE;

    // a new host may not have known the item when the subscription arrived
    if ( item.IsAnswered() )
    {
        item.m_subscribeRetryDelay = 0;
        return;
    }
    if ( nodeNow < item.m_subscribeRetryTime || item.m_upstreamPeerId != m_session->m_sequencerPeerId )
        return;
    SendSubscribe( item, 0 );
}

/*-------------------------------------------------------------------------*/

void
CDRNReplicator::UpdateUpstream( CDRNDataItem& item )
{GUCEF_TRACE;

    if ( item.m_isOrigin || item.m_removed )
        return;

    bool wanted = IsWanted( item );
    if ( wanted && !item.m_subscribeSent )
    {
        UInt32 upstream = m_isSuspended && item.IsHostItem() ? 0 : ChooseUpstream( item );
        if ( 0 == upstream )
            return;     // tried again every tick
        item.m_upstreamPeerId = upstream;
        SendSubscribe( item, 0 );
    }
    else
    if ( !wanted && item.m_subscribeSent )
    {
        SendItemReference( item.m_upstreamPeerId, DRN_REPL_UNSUBSCRIBE, item );
        item.m_subscribeSent = false;
        item.OnResubscribe();
    }
}

/*-------------------------------------------------------------------------*/

void
CDRNReplicator::Resubscribe( CDRNDataItem& item )
{GUCEF_TRACE;

    if ( item.m_isOrigin || item.m_removed )
        return;
    if ( !item.m_subscribeSent )
    {
        UpdateUpstream( item );
        return;
    }
    SendSubscribe( item, DRN_SUBSCRIBE_FLAG_RESYNC );
}

/*-------------------------------------------------------------------------*/

void
CDRNReplicator::MarkRemoved( CDRNDataItem& item )
{GUCEF_TRACE;

    if ( item.m_removed )
        return;
    SetRemoved( item );
    item.Emit( CDRNDataItem::ItemRemovedEvent );
    EmitItemEvent( CDRNSession::ItemRemovedEvent, item );
}

/*-------------------------------------------------------------------------*/

void
CDRNReplicator::OnSessionMessage( CDRNSession& /* session */, CDRNPeerLink& link, UInt32 fromPeerId, const CDRNLinkMessage& message )
{GUCEF_TRACE;

    OnComponentMessage( link, fromPeerId, message );
}

/*-------------------------------------------------------------------------*/

bool
CDRNReplicator::MayAcceptPacketKind( const CDRNLinkMessage& /* message */ ) const
{GUCEF_TRACE;

    return true;    // judged per item
}

/*-------------------------------------------------------------------------*/

void
CDRNReplicator::OnComponentMessage( CDRNPeerLink& link, UInt32 fromPeerId, const CDRNLinkMessage& message )
{GUCEF_TRACE;

    if ( DRN_PACKETKIND_AEAD != message.m_packetKind && !IsAcceptedPublicData( fromPeerId, message ) )
    {
        link.RefuseDowngrade( message.m_msgClass, message.m_opcode, message.m_packetKind, "not the public data of a public item from its upstream" );
        return;
    }
    HandleMessage( fromPeerId, message );
}

/*-------------------------------------------------------------------------*/

bool
CDRNReplicator::IsAcceptedPublicData( UInt32 fromPeerId, const CDRNLinkMessage& message ) const
{GUCEF_TRACE;

    // a message of a MAC or PLAIN packet: only data flowing down from the upstream of an item announced PUBLIC, of an
    // opcode on the lane and in the packet kind that the item sends it with
    if ( !CDRNDataItem::IsPublicDataMessage( message.m_msgClass, message.m_opcode ) || message.m_lane >= DRN_LANE_COUNT )
        return false;
    CDRNWireReader reader( message.m_payload );
    UInt32 ownerPeerId = 0;
    UInt32 itemId = 0;
    if ( !reader.ReadVarUInt32( ownerPeerId ) || !reader.ReadVarUInt32( itemId ) )
        return false;
    const CDRNDataItem* item = LookUp( ownerPeerId, itemId );
    if ( GUCEF_NULL == item || item->m_removed )
        return true;    // nothing takes it: what is still in flight for an item that went away
    if ( item->m_isOrigin || DRN_PROTECTION_PUBLIC != item->m_protectionClass || fromPeerId != item->m_upstreamPeerId )
        return false;
    return item->m_laneKinds[ message.m_lane ] == message.m_packetKind && item->IsExpectedPublicData( message.m_lane, message.m_msgClass, message.m_opcode, reader );
}

/*-------------------------------------------------------------------------*/

void
CDRNReplicator::HandleMessage( UInt32 fromPeerId, const CDRNLinkMessage& message )
{GUCEF_TRACE;
    if ( 0 == fromPeerId )
        return;
    CDRNWireReader reader( message.m_payload );
    UInt32 ownerPeerId = 0;
    UInt32 itemId = 0;
    if ( !reader.ReadVarUInt32( ownerPeerId ) || !reader.ReadVarUInt32( itemId ) )
        return;

    if ( DRN_MSGCLASS_REPL == message.m_msgClass )
    {
        if ( DRN_REPL_ITEM_ANNOUNCE == message.m_opcode )
        {
            HandleAnnounce( fromPeerId, ownerPeerId, itemId, reader );
            return;
        }
        if ( DRN_REPL_ITEM_REMOVED == message.m_opcode )
        {
            HandleItemRemoved( fromPeerId, ownerPeerId, itemId );
            return;
        }
        if ( DRN_REPL_ITEM_LIST == message.m_opcode )
        {
            HandleItemList( fromPeerId, reader );
            return;
        }
    }

    CDRNDataItem* item = LookUp( ownerPeerId, itemId );
    if ( GUCEF_NULL == item || item->m_removed )
    {
        if ( DRN_MSGCLASS_REPL == message.m_msgClass && DRN_REPL_SUBSCRIBE == message.m_opcode && ownerPeerId == m_session->m_localPeerId )
            SendItemRemoved( fromPeerId, ownerPeerId, itemId );
        return;
    }

    if ( DRN_MSGCLASS_REPL == message.m_msgClass )
    {
        if ( DRN_REPL_SUBSCRIBE == message.m_opcode )
        {
            HandleSubscribe( fromPeerId, item, reader );
            return;
        }
        if ( DRN_REPL_UNSUBSCRIBE == message.m_opcode )
        {
            HandleUnsubscribe( fromPeerId, item );
            return;
        }
    }
    item->OnItemMessage( fromPeerId, message.m_msgClass, message.m_opcode, reader );
}

/*-------------------------------------------------------------------------*/

void
CDRNReplicator::HandleAnnounce( UInt32 fromPeerId, UInt32 ownerPeerId, UInt32 itemId, CDRNWireReader& reader )
{GUCEF_TRACE;

    CORE::CString name;
    UInt8 kind = 0;
    if ( !CDRNLeadershipProtocol::ReadBoundedString( reader, name, MaxItemNameLength ) || name.IsNULLOrEmpty() || !reader.ReadUInt8( kind ) )
        return;
    if ( ownerPeerId == m_session->m_localPeerId || 0 == ownerPeerId || ownerPeerId > DRN_MAX_PEER_ID || 0 == itemId )
        return;
    // the owner announces its items, the sequencer passes announcements on
    const bool isFromHost = !IsSequencer() && fromPeerId == m_session->m_sequencerPeerId;
    if ( fromPeerId != ownerPeerId && !isFromHost )
        return;
    // an item outlives its owner only when it belongs to the host, and the host can change
    const bool isOwnerMember = GUCEF_NULL != m_session->GetMember( ownerPeerId );
    if ( !isOwnerMember && !( isFromHost && CanHostChange() ) )
        return;
    CDRNDataItem* known = LookUp( ownerPeerId, itemId );
    if ( GUCEF_NULL != known && ( known->m_isOrigin || !known->m_removed ) )
        return;
    if ( !HasRoomForItem( ownerPeerId, ownerPeerId == m_session->m_sequencerPeerId || ( isFromHost && CanHostChange() ) ) )
    {
        GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "DRNReplicator: Member " << ownerPeerId << " announces more items than are taken, \"" << name << "\" is not" );
        return;
    }

    CDRNDataItem* item = GUCEF_NULL;
    if ( CDRNDataItem::ITEMKIND_GRID == kind )
    {
        CDRNDataGridSettings settings;
        settings.m_name = name;
        item = GUCEF_NEW CDRNDataGrid( *this, settings );
    }
    else
    if ( CDRNDataItem::ITEMKIND_STREAM == kind )
    {
        CDRNDataStreamSettings settings;
        settings.name = name;
        item = GUCEF_NEW CDRNDataStream( *this, settings );
    }
    else
    {
        return;
    }
    item->m_ownerPeerId = ownerPeerId;
    item->m_itemId = itemId;
    item->m_isOrigin = false;
    if ( !item->ReadAnnounceSettings( reader, CanHostChange() ) || ( item->IsHostItem() ? !isFromHost : !isOwnerMember ) )
    {
        GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "DRNReplicator: The announcement of \"" << name << "\" by member " << fromPeerId << " cannot be, it is refused" );
        GUCEF_DELETE item;
        return;
    }
    if ( GUCEF_NULL != known )
    {
        // the item is there after all: the application may still hold the replica that was removed
        size_t listIndex = 0;
        while ( m_itemList[ listIndex ] != known )
            ++listIndex;
        Forget( listIndex );
        if ( known->m_isHandedOut )
        {
            m_retired.push_back( known );
            ++m_items[ ownerPeerId ].retiredCount;
        }
        else
        {
            GUCEF_DELETE known;
        }
    }
    if ( !AddItem( item ) )
    {
        GUCEF_DELETE item;
        return;
    }
    KeepWhenNeeded( *item );

    GUCEF_LOG( CORE::LOGLEVEL_BELOW_NORMAL, "DRNReplicator: Item \"" << name << "\" " << ownerPeerId << "." << itemId << " announced" );
    if ( IsSequencer() )
        AnnounceToOthers( *item, fromPeerId );

    EmitItemEvent( CDRNSession::ItemAnnouncedEvent, *item );

    const CAppSubscription* subscription = FindAppSubscription( *item );
    if ( GUCEF_NULL != subscription )
    {
        ApplySubscribeOptions( *item, subscription->options );
        item->m_appSubscribed = true;
    }
    UpdateUpstream( *item );
}

/*-------------------------------------------------------------------------*/

void
CDRNReplicator::HandleItemRemoved( UInt32 fromPeerId, UInt32 ownerPeerId, UInt32 itemId )
{GUCEF_TRACE;

    CDRNDataItem* item = LookUp( ownerPeerId, itemId );
    if ( GUCEF_NULL == item || item->m_isOrigin )
        return;
    if ( fromPeerId != m_session->m_sequencerPeerId && ( item->IsHostItem() || ( fromPeerId != ownerPeerId && fromPeerId != item->m_upstreamPeerId ) ) )
        return;

    if ( IsSequencer() && !item->m_removed )
    {
        const CDRNSession::TMemberVector& members = m_session->m_members;
        for ( UInt32 i=0; i<members.size(); ++i )
        {
            const CDRNSession::CMember* member = members[ i ];
            if ( GUCEF_NULL != member && !member->isLocal && !member->link.IsNULL() && member->peerId != ownerPeerId && member->peerId != fromPeerId )
                SendItemRemoved( member->peerId, ownerPeerId, itemId );
        }
    }
    MarkRemoved( *item );
}

/*-------------------------------------------------------------------------*/

void
CDRNReplicator::HandleSubscribe( UInt32 fromPeerId, CDRNDataItem* item, CDRNWireReader& reader )
{GUCEF_TRACE;

    UInt32 flags = 0;
    if ( !reader.ReadVarUInt32( flags ) )
        return;

    // the publisher serves its subscribers, the sequencer serves those that reach the publisher through it
    if ( !item->m_isOrigin && !IsSequencer() )
        return;
    if ( !m_session->GetNode().GetAccessPolicy().MaySubscribeAs( fromPeerId, m_session->GetMemberAuthResult( fromPeerId ), item->m_name ) )
    {
        GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "DRNReplicator: Member " << fromPeerId << " may not subscribe to \"" << item->m_name << "\"" );
        return;
    }
    if ( item->OnSubscriberAdded( fromPeerId, flags, reader ) )
        UpdateUpstream( *item );
}

/*-------------------------------------------------------------------------*/

void
CDRNReplicator::HandleUnsubscribe( UInt32 fromPeerId, CDRNDataItem* item )
{GUCEF_TRACE;

    item->OnSubscriberRemoved( fromPeerId );
    UpdateUpstream( *item );
}

/*-------------------------------------------------------------------------*/

void
CDRNReplicator::RemoveSubscriberEverywhere( UInt32 peerId )
{GUCEF_TRACE;

    for ( UInt32 i=0; i<m_itemList.size(); ++i )
    {
        CDRNDataItem* item = m_itemList[ i ];
        UInt32 before = item->m_subscriberCount;
        item->OnSubscriberRemoved( peerId );
        if ( before != item->m_subscriberCount )
            UpdateUpstream( *item );
    }
}

/*-------------------------------------------------------------------------*/

void
CDRNReplicator::OnSessionTick( CDRNSession& session, UInt64 nodeNow )
{GUCEF_TRACE;
    m_tickSessionTime = session.GetSessionTime();

    DeleteUnusedReplicas();
    if ( CanHostChange() )
        RemoveLostSubscribers();

    // the byte budget of this tick per link
    UInt32 limit = session.GetSettings().m_maxBytesPerTickPerLink;
    if ( 0 == limit )
        limit = NoBudgetLimit;
    UInt32 memberSlots = (UInt32) session.m_members.size();
    if ( m_linkBudgets.size() < memberSlots )
        m_linkBudgets.resize( memberSlots, limit );
    for ( UInt32 i=0; i<m_linkBudgets.size(); ++i )
        m_linkBudgets[ i ] = limit;
    UInt32 bytesPerSecond = session.GetSettings().m_maxBytesPerSecondPerLink;
    if ( 0 == bytesPerSecond )
        m_linkTokens.clear();
    else
    {
        if ( m_linkTokens.size() < m_linkBudgets.size() )
            m_linkTokens.resize( m_linkBudgets.size() );
        for ( UInt32 i=0; i<m_linkBudgets.size(); ++i )
        {
            if ( GUCEF_NULL == GetLinkToPeer( i ) )
                continue;
            UInt32 allowed = m_linkTokens[ i ].Refill( nodeNow, bytesPerSecond, GetMessageBudget( i ) );
            if ( allowed < m_linkBudgets[ i ] )
                m_linkBudgets[ i ] = allowed;
        }
    }

    // replicas whose upstream went away subscribe again, through the sequencer if need be
    m_dueItems.clear();
    for ( UInt32 i=0; i<m_itemList.size(); ++i )
    {
        CDRNDataItem* item = m_itemList[ i ];
        if ( item->m_removed )
            continue;
        if ( !item->m_isOrigin )
        {
            if ( item->m_subscribeSent && GUCEF_NULL == GetLinkToPeer( item->m_upstreamPeerId ) )
            {
                item->m_subscribeSent = false;
                item->OnResubscribe();
            }
            if ( item->m_subscribeSent && CanHostChange() )
                RepeatSubscription( *item, nodeNow );
            if ( !item->m_subscribeSent && IsWanted( *item ) )
                UpdateUpstream( *item );
        }
        if ( item->IsDue( nodeNow ) )
            m_dueItems.push_back( item );
    }
    CatchUpWithMembers( nodeNow );

    // the most starved item goes first
    for ( UInt32 i=1; i<m_dueItems.size(); ++i )
    {
        CDRNDataItem* item = m_dueItems[ i ];
        Float32 key = item->m_priorityAccumulator + item->GetPriority();
        UInt32 n = i;
        while ( n > 0 && m_dueItems[ n-1 ]->m_priorityAccumulator + m_dueItems[ n-1 ]->GetPriority() < key )
        {
            m_dueItems[ n ] = m_dueItems[ n-1 ];
            --n;
        }
        m_dueItems[ n ] = item;
    }
    for ( UInt32 i=0; i<m_dueItems.size(); ++i )
    {
        CDRNDataItem* item = m_dueItems[ i ];
        if ( item->OnSendTick( nodeNow ) )
            item->m_priorityAccumulator = 0;
        else
            item->m_priorityAccumulator += item->GetPriority();
    }

    // hand what arrived to the application, acknowledge, grant credit
    for ( UInt32 i=0; i<m_itemList.size(); ++i )
    {
        CDRNDataItem* item = m_itemList[ i ];
        if ( !item->m_removed )
            item->OnEndOfTick( nodeNow );
    }
}

/*-------------------------------------------------------------------------*/

void
CDRNReplicator::OnMemberJoined( CDRNSession& /* session */, UInt32 peerId )
{GUCEF_TRACE;

    if ( !IsSequencer() )
        return;
    // the new member learns about every item there is
    if ( CanHostChange() && GUCEF_NULL != GetLinkToPeer( peerId ) )
        m_toldLinks[ peerId ] = m_session->GetMember( peerId )->link;
    AnnounceAllTo( peerId );
}

/*-------------------------------------------------------------------------*/

void
CDRNReplicator::OnMemberLeft( CDRNSession& /* session */, UInt32 peerId )
{GUCEF_TRACE;

    for ( UInt32 i=0; i<m_itemList.size(); ++i )
    {
        CDRNDataItem* item = m_itemList[ i ];
        if ( item->m_ownerPeerId == peerId && !( CanHostChange() && item->IsHostItem() ) )
            MarkRemoved( *item );
    }
    m_toldLinks.erase( peerId );
    m_membersToList.erase( peerId );
    m_membersAwaited.erase( peerId );
    m_listedLinks.erase( peerId );
    RemoveSubscriberEverywhere( peerId );
    RenewSubscriptionsAt( peerId );
}

/*-------------------------------------------------------------------------*/

void
CDRNReplicator::RenewSubscriptionsAt( UInt32 upstreamPeerId )
{GUCEF_TRACE;

    for ( UInt32 i=0; i<m_itemList.size(); ++i )
    {
        CDRNDataItem* item = m_itemList[ i ];
        if ( !item->m_isOrigin && !item->m_removed && item->m_subscribeSent && item->m_upstreamPeerId == upstreamPeerId )
            RenewSubscription( *item );
    }
}

/*-------------------------------------------------------------------------*/

void
CDRNReplicator::OnDirectLinkLost( UInt32 peerId )
{GUCEF_TRACE;

    // as a subscriber that takes nothing it would hold up the streams here
    if ( CanHostChange() )
    {
        for ( UInt32 i=0; i<m_itemList.size(); ++i )
            m_itemList[ i ]->OnSubscriberLost( peerId );
    }
    else
    {
        RemoveSubscriberEverywhere( peerId );
    }
    RenewSubscriptionsAt( peerId );
}

/*-------------------------------------------------------------------------*/

void
CDRNReplicator::OnSessionClosed( CDRNSession& /* session */ )
{GUCEF_TRACE;

    for ( UInt32 i=0; i<m_itemList.size(); ++i )
    {
        CDRNDataItem* item = m_itemList[ i ];
        SetRemoved( *item );
        item->m_subscribeSent = false;
    }
    m_isSuspended = false;
    m_toldLinks.clear();
    m_membersToList.clear();
    m_membersAwaited.clear();
    m_listedLinks.clear();
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace DRN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
