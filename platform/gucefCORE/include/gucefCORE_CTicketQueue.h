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

#ifndef GUCEF_CORE_CTICKETQUEUE_H
#define GUCEF_CORE_CTICKETQUEUE_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#include <map>
#include <vector>

#ifndef GUCEF_MT_CMUTEX_H
#include "gucefMT_CMutex.h"
#define GUCEF_MT_CMUTEX_H
#endif /* GUCEF_MT_CMUTEX_H ? */

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

#ifndef GUCEF_CORE_MACROS_H
#include "gucefCORE_macros.h"
#define GUCEF_CORE_MACROS_H
#endif /* GUCEF_CORE_MACROS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace CORE {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/** Tells which of the waiters of a CTicketQueue a resource can serve, from the key they joined with */
class GUCEF_CORE_PUBLIC_CPP CITicketFilter
{
    public:

    CITicketFilter( void );
    virtual ~CITicketFilter();

    /** Called with the lock of the queue held: it may not call the queue */
    virtual bool Accepts( const CString& key ) const = 0;
};

/*-------------------------------------------------------------------------*/

/**
 *  A thread safe first come, first served queue of those that wait for a limited resource. A waiter joins and gets a
 *  ticket; tickets increase in the order of joining and 0 is no ticket.
 *
 *  For one resource of a fixed capacity: SetCapacity(), then TryEnter() until it returns true, and Exit() when done.
 *  For several resources, or resources that serve only some waiters, the user decides itself and asks CountAhead()
 *  with a filter whether others have waited longer; it then takes its ticket out with Leave().
 *
 *  No call blocks: a waiter polls at a pace of its own and can report its position meanwhile.
 *
 *  The order of the waiters is ORDER_FIRST_COME (the default): the order of joining. In ORDER_FAIR each waiter also has
 *  an owner (who it waits for: a person, a conversation) and a priority, and the waiters are ranked by:
 *    1. priority, higher first;
 *    2. round: the n-th waiting ticket of an owner is in round n (from 0), so owners take turns;
 *    3. the turn of the owner: the sequence number of the last TryEnter() it got, or, for an owner that had no waiter
 *       left, the sequence number at the moment it joined again; so an owner that was just served goes behind the
 *       owners that waited meanwhile, and a new owner behind those that wait already;
 *    4. ticket.
 *  TryEnter(), CountAhead(), GetPosition() and GetEntries() follow the order.
 */
class GUCEF_CORE_PUBLIC_CPP CTicketQueue
{
    public:

    enum EOrder
    {
        ORDER_FIRST_COME = 0,   /**< the order of joining */
        ORDER_FAIR              /**< priority, then round robin across owners: see the class */
    };

    struct SEntry
    {
        UInt64 ticket;
        CString key;            /**< what the waiter can be served by, as the user defines it */
        CString what;           /**< a description of the waiter for status reports */
        UInt64 sinceTicks;      /**< MT::PrecisionTickCount() at joining */
        CString owner;          /**< ORDER_FAIR: who it waits for */
        Int32 priority;         /**< ORDER_FAIR: higher goes first */
    };
    typedef std::vector< SEntry > TEntryVector;

    CTicketQueue( void );
    explicit CTicketQueue( UInt32 capacity );
    ~CTicketQueue();

    /** @return the ticket, never 0 */
    UInt64 Join( const CString& key = CString::Empty, const CString& what = CString::Empty );

    /**
     *  Joins with an owner and a priority, which order the waiters in ORDER_FAIR; in ORDER_FIRST_COME they are only kept
     *  @return the ticket, never 0
     */
    UInt64 Join( const CString& key, const CString& what, const CString& owner, Int32 priority );

    /** Sets how the waiters are ordered; can change at any time */
    void SetOrder( EOrder order );

    EOrder GetOrder( void ) const;

    /** @return false when the ticket is not queued */
    bool Leave( UInt64 ticket );

    /**
     *  @param position  of the ticket, 1 is the head; 0 when it is not queued
     *  @param length    the number of waiters
     *  @return whether the ticket is queued
     */
    bool GetPosition( UInt64 ticket, UInt32& position, UInt32& length ) const;

    /**
     *  @param ticket  of a waiter; 0: of one that is not queued, so behind everyone
     *  @param filter  counts only the waiters it accepts; GUCEF_NULL: all
     *  @return the number of waiters ahead of the ticket in the order of the queue
     */
    UInt32 CountAhead( UInt64 ticket, const CITicketFilter* filter = GUCEF_NULL ) const;

    UInt32 GetLength( void ) const;

    /** The waiters in the order of the queue */
    void GetEntries( TEntryVector& entries ) const;

    /** How many TryEnter() lets in at once; at least 1, the default. Lowering it lets nobody out */
    void SetCapacity( UInt32 capacity );

    UInt32 GetCapacity( void ) const;

    /** The number that entered and did not exit */
    UInt32 GetRunning( void ) const;

    /**
     *  Lets a waiter in when the places that are free are more than the waiters ahead of it. It then leaves the queue
     *  and counts as running until Exit().
     *  @param ticket  of a queued waiter; 0: one that is not queued, which gets in only when places are left over
     *  @return false when it has to wait, or the ticket is not queued
     */
    bool TryEnter( UInt64 ticket );

    /** Gives back a place TryEnter() granted */
    void Exit( void );

    private:

    CTicketQueue( const CTicketQueue& src );              /**< not implemented */
    CTicketQueue& operator=( const CTicketQueue& src );   /**< not implemented */

    typedef std::map< UInt64, SEntry > TEntryMap;         /**< by ticket: the order of joining */
    typedef std::map< CString, UInt64 > TOwnerTurnMap;
    typedef std::vector< UInt64 > TTicketVector;

    /** The tickets in the order of the queue; with the lock held */
    void OrderLocked( TTicketVector& order ) const;

    /** The tickets ahead of 'ticket' that the filter accepts; with the lock held */
    UInt32 CountAheadLocked( UInt64 ticket, const CITicketFilter* filter ) const;

    UInt64 JoinLocked( const CString& key, const CString& what, const CString& owner, Int32 priority );

    TEntryMap m_entries;
    UInt64 m_lastTicket;
    UInt32 m_capacity;
    UInt32 m_running;
    EOrder m_order;
    TOwnerTurnMap m_ownerTurns;     /**< per owner with waiters: its turn, see the class */
    UInt64 m_turnSequence;          /**< raised by every TryEnter() that lets a waiter in */
    mutable MT::CMutex m_lock;
};

/*-------------------------------------------------------------------------*/

}; /* namespace CORE */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_CORE_CTICKETQUEUE_H ? */
