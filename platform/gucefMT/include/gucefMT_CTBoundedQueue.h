/*
 *  gucefMT: GUCEF module providing multithreading solutions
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

#ifndef GUCEF_MT_CTBOUNDEDQUEUE_H
#define GUCEF_MT_CTBOUNDEDQUEUE_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_MT_CMUTEX_H
#include "gucefMT_CMutex.h"
#define GUCEF_MT_CMUTEX_H
#endif /* GUCEF_MT_CMUTEX_H ? */

#ifndef GUCEF_MT_CSCOPEMUTEX_H
#include "gucefMT_CScopeMutex.h"
#define GUCEF_MT_CSCOPEMUTEX_H
#endif /* GUCEF_MT_CSCOPEMUTEX_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace MT {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  A first in, first out queue of a fixed size for any number of producers and consumers, guarded by a mutex.
 *  It allocates once, when it is made, and never again: pushing and popping copy the item into and out of
 *  the storage. Push() on a full queue and Pop() on an empty one say so by returning false and the caller
 *  decides what to do about it, nothing here waits. For exactly one producer and one consumer that must not
 *  lock see CTSpscQueue.
 *
 *  T must be copyable and have a default constructor. The slot of an item that is popped is set to a default
 *  constructed T, so that an item that holds a reference (a shared pointer) does not keep it while it
 *  sits in the queue.
 */
template< typename T >
class CTBoundedQueue
{
    public:

    explicit CTBoundedQueue( UInt32 capacity )
        : m_lock()
        , m_items( capacity > 0 ? new T[ capacity ] : GUCEF_NULL )
        , m_capacity( capacity > 0 ? capacity : 1 )
        , m_head( 0 )
        , m_count( 0 )
    {
        if ( GUCEF_NULL == m_items )
            m_items = new T[ 1 ];
    }

    ~CTBoundedQueue()
    {
        delete [] m_items;
    }

    /** puts a copy of the item at the back, false if the queue is full */
    bool Push( const T& item )
    {
        CScopeMutex lock( m_lock );
        if ( m_count == m_capacity )
            return false;
        UInt32 tail = m_head + m_count;
        if ( tail >= m_capacity )
            tail -= m_capacity;
        m_items[ tail ] = item;
        ++m_count;
        return true;
    }

    /** takes the item at the front, false if the queue is empty */
    bool Pop( T& item )
    {
        CScopeMutex lock( m_lock );
        if ( m_count == 0 )
            return false;
        item = m_items[ m_head ];
        m_items[ m_head ] = T();
        if ( ++m_head == m_capacity )
            m_head = 0;
        --m_count;
        return true;
    }

    /** drops what is in the queue */
    void Clear( void )
    {
        CScopeMutex lock( m_lock );
        while ( m_count > 0 )
        {
            m_items[ m_head ] = T();
            if ( ++m_head == m_capacity )
                m_head = 0;
            --m_count;
        }
    }

    UInt32 GetCount( void ) const
    {
        CScopeMutex lock( m_lock );
        return m_count;
    }

    UInt32 GetCapacity( void ) const { return m_capacity; }

    private:

    CTBoundedQueue( const CTBoundedQueue& src );
    CTBoundedQueue& operator=( const CTBoundedQueue& src );

    mutable CMutex m_lock;
    T* m_items;
    UInt32 m_capacity;
    UInt32 m_head;
    UInt32 m_count;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace MT */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_MT_CTBOUNDEDQUEUE_H ? */
