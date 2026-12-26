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

#include "gucefDRN_CDRNUpstreamBudget.h"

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

/** Rates from here on are no limit, which keeps the products within 64 bits */
static const UInt64 MaxSharedRate = (UInt64) 1 << 36;

static const UInt32 MaxLinkWeight = 65535;
static const UInt32 NoLink = GUCEF_UINT32MAX;

/*-------------------------------------------------------------------------*/

/** The place of an entry in the height of the tree: fixed per index, and spread so that the tree stays low */
static UInt32
GetTreePriority( UInt32 link )
{GUCEF_TRACE;

    UInt32 value = ( link + 1 ) * 2654435761U;
    value ^= value >> 15;
    value *= 2246822519U;
    return value ^ ( value >> 13 );
}

/*-------------------------------------------------------------------------*/

CDRNUpstreamBudget::CLink::CLink( void )
    : used( false )
    , active( false )
    , weight( 0 )
    , maxRate( DRN_UNLIMITED )
    , left( NoLink )
    , right( NoLink )
    , treeRate( 0 )
    , treeWeight( 0 )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CDRNUpstreamBudget::CDRNUpstreamBudget( void )
    : m_links()
    , m_maxBytesPerSecond( DRN_UNLIMITED )
    , m_activeWeight( 0 )
    , m_root( NoLink )
    , m_firstFree( NoLink )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CDRNUpstreamBudget::~CDRNUpstreamBudget()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

void
CDRNUpstreamBudget::SetLimit( UInt64 maxBytesPerSecond )
{GUCEF_TRACE;

    m_maxBytesPerSecond = maxBytesPerSecond;
}

/*-------------------------------------------------------------------------*/

UInt64
CDRNUpstreamBudget::GetLimit( void ) const
{GUCEF_TRACE;

    return m_maxBytesPerSecond;
}

/*-------------------------------------------------------------------------*/

bool
CDRNUpstreamBudget::IsInTree( const CLink& link ) const
{GUCEF_TRACE;

    return link.active && link.maxRate < MaxSharedRate;
}

/*-------------------------------------------------------------------------*/

bool
CDRNUpstreamBudget::IsBefore( UInt32 link, UInt32 other ) const
{GUCEF_TRACE;

    UInt64 mine = m_links[ link ].maxRate * m_links[ other ].weight;
    UInt64 theirs = m_links[ other ].maxRate * m_links[ link ].weight;
    return mine != theirs ? mine < theirs : link < other;
}

/*-------------------------------------------------------------------------*/

void
CDRNUpstreamBudget::UpdateSums( UInt32 link )
{GUCEF_TRACE;

    CLink& entry = m_links[ link ];
    entry.treeRate = entry.maxRate;
    entry.treeWeight = entry.weight;
    if ( NoLink != entry.left )
    {
        entry.treeRate += m_links[ entry.left ].treeRate;
        entry.treeWeight += m_links[ entry.left ].treeWeight;
    }
    if ( NoLink != entry.right )
    {
        entry.treeRate += m_links[ entry.right ].treeRate;
        entry.treeWeight += m_links[ entry.right ].treeWeight;
    }
}

/*-------------------------------------------------------------------------*/

/** Parts the tree below root into the entries that come before link and those that come after it */
void
CDRNUpstreamBudget::Split( UInt32 root, UInt32 link, UInt32& before, UInt32& after )
{GUCEF_TRACE;

    if ( NoLink == root )
    {
        before = NoLink;
        after = NoLink;
        return;
    }
    if ( IsBefore( root, link ) )
    {
        before = root;
        Split( m_links[ root ].right, link, m_links[ root ].right, after );
    }
    else
    {
        after = root;
        Split( m_links[ root ].left, link, before, m_links[ root ].left );
    }
    UpdateSums( root );
}

/*-------------------------------------------------------------------------*/

UInt32
CDRNUpstreamBudget::Merge( UInt32 before, UInt32 after )
{GUCEF_TRACE;

    if ( NoLink == before )
        return after;
    if ( NoLink == after )
        return before;
    if ( GetTreePriority( before ) > GetTreePriority( after ) )
    {
        m_links[ before ].right = Merge( m_links[ before ].right, after );
        UpdateSums( before );
        return before;
    }
    m_links[ after ].left = Merge( before, m_links[ after ].left );
    UpdateSums( after );
    return after;
}

/*-------------------------------------------------------------------------*/

UInt32
CDRNUpstreamBudget::Insert( UInt32 root, UInt32 link )
{GUCEF_TRACE;

    if ( NoLink == root || GetTreePriority( link ) > GetTreePriority( root ) )
    {
        Split( root, link, m_links[ link ].left, m_links[ link ].right );
        UpdateSums( link );
        return link;
    }
    if ( IsBefore( link, root ) )
        m_links[ root ].left = Insert( m_links[ root ].left, link );
    else
        m_links[ root ].right = Insert( m_links[ root ].right, link );
    UpdateSums( root );
    return root;
}

/*-------------------------------------------------------------------------*/

/** The link is in the tree, with the rate and weight it was put in with */
UInt32
CDRNUpstreamBudget::Remove( UInt32 root, UInt32 link )
{GUCEF_TRACE;

    if ( root == link )
        return Merge( m_links[ link ].left, m_links[ link ].right );
    if ( IsBefore( link, root ) )
        m_links[ root ].left = Remove( m_links[ root ].left, link );
    else
        m_links[ root ].right = Remove( m_links[ root ].right, link );
    UpdateSums( root );
    return root;
}

/*-------------------------------------------------------------------------*/

UInt32
CDRNUpstreamBudget::AddLink( UInt32 weight )
{GUCEF_TRACE;

    UInt32 index = m_firstFree;
    if ( NoLink != index )
        m_firstFree = m_links[ index ].left;
    else
    {
        index = (UInt32) m_links.size();
        m_links.push_back( CLink() );
    }
    CLink& entry = m_links[ index ];
    entry = CLink();
    entry.used = true;
    if ( 0 == weight )
        weight = 1;
    entry.weight = weight < MaxLinkWeight ? weight : MaxLinkWeight;
    return index;
}

/*-------------------------------------------------------------------------*/

void
CDRNUpstreamBudget::RemoveLink( UInt32 link )
{GUCEF_TRACE;

    if ( link >= m_links.size() || !m_links[ link ].used )
        return;
    SetActive( link, 0, false );
    m_links[ link ].used = false;
    m_links[ link ].left = m_firstFree;
    m_firstFree = link;
}

/*-------------------------------------------------------------------------*/

void
CDRNUpstreamBudget::SetActive( UInt32 link, UInt64 /* now */, bool active )
{GUCEF_TRACE;

    CLink& entry = m_links[ link ];
    if ( entry.active == active )
        return;
    if ( IsInTree( entry ) )
        m_root = Remove( m_root, link );
    entry.active = active;
    if ( active )
        m_activeWeight += entry.weight;
    else
        m_activeWeight -= entry.weight;
    if ( IsInTree( entry ) )
        m_root = Insert( m_root, link );
}

/*-------------------------------------------------------------------------*/

void
CDRNUpstreamBudget::SetMaxRate( UInt32 link, UInt64 maxBytesPerSecond )
{GUCEF_TRACE;

    CLink& entry = m_links[ link ];
    if ( entry.maxRate == maxBytesPerSecond )
        return;
    if ( IsInTree( entry ) )
        m_root = Remove( m_root, link );
    entry.maxRate = maxBytesPerSecond;
    if ( IsInTree( entry ) )
        m_root = Insert( m_root, link );
}

/*-------------------------------------------------------------------------*/

void
CDRNUpstreamBudget::OnSent( UInt32 /* link */, UInt64 /* now */, UInt32 /* bytes */ )
{GUCEF_TRACE;

    // the shares follow from who has something to send, the weights and the rates of the links
}

/*-------------------------------------------------------------------------*/

UInt64
CDRNUpstreamBudget::GetSendRate( UInt32 link, UInt64 /* now */ ) const
{GUCEF_TRACE;

    if ( m_maxBytesPerSecond >= MaxSharedRate )
        return DRN_UNLIMITED;
    const CLink& entry = m_links[ link ];
    UInt64 weights = entry.active ? m_activeWeight : m_activeWeight + entry.weight;

    // links with a rate below their share get that rate and leave the rest to the others: in the order of rate per
    // weight, find those for which this holds
    UInt64 fixedRate = 0;
    UInt64 fixedWeight = 0;
    UInt32 node = m_root;
    while ( NoLink != node )
    {
        const CLink& other = m_links[ node ];
        UInt64 rate = fixedRate + other.maxRate;
        UInt64 weight = fixedWeight + other.weight;
        if ( NoLink != other.left )
        {
            rate += m_links[ other.left ].treeRate;
            weight += m_links[ other.left ].treeWeight;
        }
        if ( rate <= m_maxBytesPerSecond && other.maxRate * ( weights - weight ) <= ( m_maxBytesPerSecond - rate ) * other.weight )
        {
            fixedRate = rate;
            fixedWeight = weight;
            node = other.right;
        }
        else
            node = other.left;
    }

    UInt64 share = entry.maxRate;
    if ( weights > fixedWeight )
    {
        UInt64 rest = m_maxBytesPerSecond - fixedRate;
        UInt64 open = weights - fixedWeight;
        UInt64 byWeight = rest / open * entry.weight + rest % open * entry.weight / open;
        if ( byWeight < share )
            share = byWeight;
    }
    if ( 0 == share && 0 != entry.maxRate && 0 != m_maxBytesPerSecond )
        return 1;
    return share;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace DRN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
