/*
 *  gucefCORE: GUCEF module providing O/S abstraction and generic solutions
 *  Copyright (C) 2002 - 2008.  Dinand Vanvelzen
 *
 *  This library is free software; you can redistribute it and/or
 *  modify it under the terms of the GNU Lesser General Public
 *  License as published by the Free Software Foundation; either
 *  version 2.1 of the License, or (at your option) any later version.
 *
 *  This library is distributed in the hope that it will be useful,
 *  but WITHOUT ANY WARRANTY; without even the implied warranty of
 *  MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the GNU
 *  Lesser General Public License for more details.
 *
 *  You should have received a copy of the GNU Lesser General Public
 *  License along with this library; if not, write to the Free Software
 *  Foundation, Inc., 59 Temple Place, Suite 330, Boston, MA 02111-1307 USA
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

#ifndef GUCEF_MT_DVMTOSWRAP_H
#include "gucefMT_dvmtoswrap.h"
#define GUCEF_MT_DVMTOSWRAP_H
#endif /* GUCEF_MT_DVMTOSWRAP_H ? */

#ifndef GUCEF_CORE_CTICKETQUEUE_H
#include "gucefCORE_CTicketQueue.h"
#define GUCEF_CORE_CTICKETQUEUE_H
#endif /* GUCEF_CORE_CTICKETQUEUE_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace CORE {

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

CITicketFilter::CITicketFilter( void )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CITicketFilter::~CITicketFilter()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CTicketQueue::CTicketQueue( void )
    : m_entries()
    , m_lastTicket( 0 )
    , m_capacity( 1 )
    , m_running( 0 )
    , m_order( ORDER_FIRST_COME )
    , m_ownerTurns()
    , m_turnSequence( 0 )
    , m_lock()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CTicketQueue::CTicketQueue( UInt32 capacity )
    : m_entries()
    , m_lastTicket( 0 )
    , m_capacity( capacity > 0 ? capacity : 1 )
    , m_running( 0 )
    , m_order( ORDER_FIRST_COME )
    , m_ownerTurns()
    , m_turnSequence( 0 )
    , m_lock()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CTicketQueue::~CTicketQueue()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

UInt64
CTicketQueue::JoinLocked( const CString& key, const CString& what, const CString& owner, Int32 priority )
{GUCEF_TRACE;

    const UInt64 ticket = ++m_lastTicket;
    SEntry& entry = m_entries[ ticket ];
    entry.ticket = ticket;
    entry.key = key;
    entry.what = what;
    entry.sinceTicks = MT::PrecisionTickCount();
    entry.owner = owner;
    entry.priority = priority;
    // an owner without waiters joins at the current turn: behind the owners that wait already
    if ( m_ownerTurns.end() == m_ownerTurns.find( owner ) )
        m_ownerTurns[ owner ] = m_turnSequence;
    return ticket;
}

/*-------------------------------------------------------------------------*/

UInt64
CTicketQueue::Join( const CString& key, const CString& what )
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_lock );
    return JoinLocked( key, what, CString::Empty, 0 );
}

/*-------------------------------------------------------------------------*/

UInt64
CTicketQueue::Join( const CString& key, const CString& what, const CString& owner, Int32 priority )
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_lock );
    return JoinLocked( key, what, owner, priority );
}

/*-------------------------------------------------------------------------*/

void
CTicketQueue::SetOrder( EOrder order )
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_lock );
    m_order = order;
}

/*-------------------------------------------------------------------------*/

CTicketQueue::EOrder
CTicketQueue::GetOrder( void ) const
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_lock );
    return m_order;
}

/*-------------------------------------------------------------------------*/

namespace {

/** The rank of a waiter in ORDER_FAIR: compared field by field */
struct SFairRank
{
    Int32 priority;
    UInt32 round;
    UInt64 turn;
    UInt64 ticket;

    bool operator<( const SFairRank& other ) const
    {
        if ( priority != other.priority )
            return priority > other.priority;
        if ( round != other.round )
            return round < other.round;
        if ( turn != other.turn )
            return turn < other.turn;
        return ticket < other.ticket;
    }
};

}

/*-------------------------------------------------------------------------*/

void
CTicketQueue::OrderLocked( TTicketVector& order ) const
{GUCEF_TRACE;

    order.clear();
    order.reserve( m_entries.size() );
    if ( ORDER_FIRST_COME == m_order )
    {
        for ( TEntryMap::const_iterator i = m_entries.begin(); i != m_entries.end(); ++i )
            order.push_back( (*i).first );
        return;
    }
    std::map< CString, UInt32 > rounds;
    std::vector< SFairRank > ranks;
    ranks.reserve( m_entries.size() );
    for ( TEntryMap::const_iterator i = m_entries.begin(); i != m_entries.end(); ++i )
    {
        const SEntry& entry = (*i).second;
        SFairRank rank;
        rank.priority = entry.priority;
        rank.round = rounds[ entry.owner ]++;
        TOwnerTurnMap::const_iterator t = m_ownerTurns.find( entry.owner );
        rank.turn = t != m_ownerTurns.end() ? (*t).second : 0;
        rank.ticket = entry.ticket;
        ranks.push_back( rank );
    }
    std::sort( ranks.begin(), ranks.end() );
    for ( size_t i=0; i<ranks.size(); ++i )
        order.push_back( ranks[ i ].ticket );
}

/*-------------------------------------------------------------------------*/

UInt32
CTicketQueue::CountAheadLocked( UInt64 ticket, const CITicketFilter* filter ) const
{GUCEF_TRACE;

    UInt32 count = 0;
    if ( ORDER_FIRST_COME == m_order )
    {
        for ( TEntryMap::const_iterator i = m_entries.begin(); i != m_entries.end(); ++i )
        {
            if ( 0 != ticket && (*i).first >= ticket )
                break;
            if ( GUCEF_NULL == filter || filter->Accepts( (*i).second.key ) )
                ++count;
        }
        return count;
    }
    // in the fair order a ticket that is not queued is behind everyone, as ticket 0 is
    if ( 0 != ticket && m_entries.end() == m_entries.find( ticket ) )
        ticket = 0;
    TTicketVector order;
    OrderLocked( order );
    for ( size_t i=0; i<order.size(); ++i )
    {
        if ( 0 != ticket && order[ i ] == ticket )
            break;
        if ( GUCEF_NULL != filter )
        {
            TEntryMap::const_iterator e = m_entries.find( order[ i ] );
            if ( !filter->Accepts( (*e).second.key ) )
                continue;
        }
        ++count;
    }
    return count;
}

/*-------------------------------------------------------------------------*/

bool
CTicketQueue::Leave( UInt64 ticket )
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_lock );
    TEntryMap::iterator i = m_entries.find( ticket );
    if ( i == m_entries.end() )
        return false;
    const CString owner = (*i).second.owner;
    m_entries.erase( i );
    bool ownerWaits = false;
    for ( TEntryMap::const_iterator e = m_entries.begin(); e != m_entries.end() && !ownerWaits; ++e )
        ownerWaits = (*e).second.owner == owner;
    if ( !ownerWaits )
        m_ownerTurns.erase( owner );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CTicketQueue::GetPosition( UInt64 ticket, UInt32& position, UInt32& length ) const
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_lock );
    position = 0;
    length = (UInt32) m_entries.size();
    TTicketVector order;
    OrderLocked( order );
    for ( size_t i=0; i<order.size(); ++i )
    {
        if ( order[ i ] == ticket )
        {
            position = (UInt32) i + 1;
            return true;
        }
    }
    return false;
}

/*-------------------------------------------------------------------------*/

UInt32
CTicketQueue::CountAhead( UInt64 ticket, const CITicketFilter* filter ) const
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_lock );
    return CountAheadLocked( ticket, filter );
}

/*-------------------------------------------------------------------------*/

UInt32
CTicketQueue::GetLength( void ) const
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_lock );
    return (UInt32) m_entries.size();
}

/*-------------------------------------------------------------------------*/

void
CTicketQueue::GetEntries( TEntryVector& entries ) const
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_lock );
    entries.clear();
    entries.reserve( m_entries.size() );
    TTicketVector order;
    OrderLocked( order );
    for ( size_t i=0; i<order.size(); ++i )
        entries.push_back( (*m_entries.find( order[ i ] )).second );
}

/*-------------------------------------------------------------------------*/

void
CTicketQueue::SetCapacity( UInt32 capacity )
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_lock );
    m_capacity = capacity > 0 ? capacity : 1;
}

/*-------------------------------------------------------------------------*/

UInt32
CTicketQueue::GetCapacity( void ) const
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_lock );
    return m_capacity;
}

/*-------------------------------------------------------------------------*/

UInt32
CTicketQueue::GetRunning( void ) const
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_lock );
    return m_running;
}

/*-------------------------------------------------------------------------*/

bool
CTicketQueue::TryEnter( UInt64 ticket )
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_lock );
    if ( 0 != ticket && m_entries.end() == m_entries.find( ticket ) )
        return false;
    if ( m_running >= m_capacity )
        return false;
    const UInt32 ahead = CountAheadLocked( ticket, GUCEF_NULL );
    if ( ahead >= m_capacity - m_running )
        return false;
    TEntryMap::iterator i = m_entries.find( ticket );
    if ( i != m_entries.end() )
    {
        const CString owner = (*i).second.owner;
        m_entries.erase( i );
        // the owner was served: its next waiter takes its turn behind the owners that waited meanwhile
        ++m_turnSequence;
        bool ownerWaits = false;
        for ( TEntryMap::const_iterator e = m_entries.begin(); e != m_entries.end() && !ownerWaits; ++e )
            ownerWaits = (*e).second.owner == owner;
        if ( ownerWaits )
            m_ownerTurns[ owner ] = m_turnSequence;
        else
            m_ownerTurns.erase( owner );
    }
    ++m_running;
    return true;
}

/*-------------------------------------------------------------------------*/

void
CTicketQueue::Exit( void )
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_lock );
    if ( m_running > 0 )
        --m_running;
}

/*-------------------------------------------------------------------------*/

}; /* namespace CORE */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
