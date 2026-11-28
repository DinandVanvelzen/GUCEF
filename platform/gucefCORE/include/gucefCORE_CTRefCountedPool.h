/*
 *  gucefCORE: GUCEF module providing O/S abstraction and generic solutions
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

#ifndef GUCEF_CORE_CTREFCOUNTEDPOOL_H
#define GUCEF_CORE_CTREFCOUNTEDPOOL_H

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

#ifndef GUCEF_CORE_CTPOOLEDREF_H
#include "gucefCORE_CTPooledRef.h"
#define GUCEF_CORE_CTPOOLEDREF_H
#endif /* GUCEF_CORE_CTPOOLEDREF_H ? */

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

/**
 *  A pool of objects of a type that are handed out as counted references (CTPooledRef) and taken back when the
 *  last reference to one goes. What an object holds is kept: a buffer keeps its memory, a codec instance its
 *  state, which is the point, since making those costs allocations that a path that has to be fast does not
 *  want to pay for every use. An object comes back as it was left, the one that acquires it sets it up.
 *
 *  Acquire() and the return of an object take a lock and nothing else once the objects exist: the list of
 *  unused objects is reserved when the pool is made. At most 'maxKept' unused objects are kept, the rest are
 *  deleted when they come back. T needs a default constructor.
 *
 *  A pool is made with Make() and ended with Release() by its owner. Objects that are out when the owner lets go
 *  keep the pool alive, and it ends when the last of them is back, so a reference can safely outlive the owner.
 */
template< class T >
class CTRefCountedPool
{
    public:

    typedef CTPooledRef< T >    TRef;
    typedef CTPoolEntry< T >    TEntry;

    static CTRefCountedPool* Make( UInt32 maxKept )
    {
        return new CTRefCountedPool( maxKept );
    }

    /** the owner lets go; the pool ends when no object is out */
    void Release( void )
    {
        DropPoolReference();
    }

    /** an object of the pool, as it was left by the last user; a new one if none is unused */
    TRef Acquire( void )
    {
        TEntry* entry = GUCEF_NULL;
        {
            MT::CScopeMutex lock( m_lock );
            if ( !m_free.empty() )
            {
                entry = m_free.back();
                m_free.pop_back();
            }
            else
                ++m_made;
        }
        if ( GUCEF_NULL == entry )
        {
            entry = new TEntry();
            entry->owner = this;
        }
        entry->refs.Store( 1 );
        m_poolRefs.FetchAdd( 1 );
        return TRef( entry );
    }

    /** an object whose last reference went: called by the references */
    void Return( TEntry* entry )
    {
        bool kept = false;
        {
            MT::CScopeMutex lock( m_lock );
            if ( m_free.size() < m_maxKept )
            {
                m_free.push_back( entry );
                kept = true;
            }
        }
        if ( !kept )
            delete entry;
        DropPoolReference();
    }

    /** how many objects were made, and how many are unused and kept, for tests and for sizing */
    UInt32 GetMadeCount( void ) const
    {
        MT::CScopeMutex lock( m_lock );
        return m_made;
    }

    UInt32 GetKeptCount( void ) const
    {
        MT::CScopeMutex lock( m_lock );
        return (UInt32) m_free.size();
    }

    private:

    explicit CTRefCountedPool( UInt32 maxKept )
        : m_lock(), m_free(), m_maxKept( maxKept ), m_made( 0 ), m_poolRefs( 1 )
    {
        m_free.reserve( maxKept );
    }

    ~CTRefCountedPool()
    {
        for ( size_t i = 0; i < m_free.size(); ++i )
            delete m_free[ i ];
    }

    CTRefCountedPool( const CTRefCountedPool& src );
    CTRefCountedPool& operator=( const CTRefCountedPool& src );

    void DropPoolReference( void )
    {
        if ( 1 == m_poolRefs.FetchSub( 1 ) )
            delete this;
    }

    private:

    mutable MT::CMutex m_lock;
    GUCEF::vector< TEntry* > m_free;
    UInt32 m_maxKept;
    UInt32 m_made;
    MT::CTAtomic< Int32 > m_poolRefs;       /**< the owner and every object that is out */
};

/*-------------------------------------------------------------------------*/

template< class T >
void
CTPooledRef< T >::Release( CTPoolEntry< T >* entry )
{
    if ( GUCEF_NULL != entry && 1 == entry->refs.FetchSub( 1 ) )
        entry->owner->Return( entry );
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace CORE */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_CORE_CTREFCOUNTEDPOOL_H ? */
