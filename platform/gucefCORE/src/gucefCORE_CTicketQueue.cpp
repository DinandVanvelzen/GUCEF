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
    , m_lock()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CTicketQueue::CTicketQueue( UInt32 capacity )
    : m_entries()
    , m_lastTicket( 0 )
    , m_capacity( capacity > 0 ? capacity : 1 )
    , m_running( 0 )
    , m_lock()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CTicketQueue::~CTicketQueue()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

UInt64
CTicketQueue::Join( const CString& key, const CString& what )
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_lock );
    const UInt64 ticket = ++m_lastTicket;
    SEntry& entry = m_entries[ ticket ];
    entry.ticket = ticket;
    entry.key = key;
    entry.what = what;
    entry.sinceTicks = MT::PrecisionTickCount();
    return ticket;
}

/*-------------------------------------------------------------------------*/

bool
CTicketQueue::Leave( UInt64 ticket )
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_lock );
    return m_entries.erase( ticket ) > 0;
}

/*-------------------------------------------------------------------------*/

bool
CTicketQueue::GetPosition( UInt64 ticket, UInt32& position, UInt32& length ) const
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_lock );
    position = 0;
    length = (UInt32) m_entries.size();
    UInt32 at = 0;
    for ( TEntryMap::const_iterator i = m_entries.begin(); i != m_entries.end(); ++i )
    {
        ++at;
        if ( (*i).first == ticket )
        {
            position = at;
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
    UInt32 count = 0;
    for ( TEntryMap::const_iterator i = m_entries.begin(); i != m_entries.end(); ++i )
    {
        if ( 0 != ticket && (*i).first >= ticket )
            break;
        if ( GUCEF_NULL == filter || filter->Accepts( (*i).second.key ) )
            ++count;
    }
    return count;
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
    for ( TEntryMap::const_iterator i = m_entries.begin(); i != m_entries.end(); ++i )
        entries.push_back( (*i).second );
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
    UInt32 ahead = 0;
    for ( TEntryMap::const_iterator i = m_entries.begin(); i != m_entries.end(); ++i )
    {
        if ( 0 != ticket && (*i).first >= ticket )
            break;
        ++ahead;
    }
    if ( ahead >= m_capacity - m_running )
        return false;
    m_entries.erase( ticket );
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
