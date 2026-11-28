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

#ifndef GUCEF_CORE_CTPOOLEDREF_H
#define GUCEF_CORE_CTPOOLEDREF_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_MT_CTATOMIC_H
#include "gucefMT_CTAtomic.h"
#define GUCEF_MT_CTATOMIC_H
#endif /* GUCEF_MT_CTATOMIC_H ? */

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

template< class T >
class CTRefCountedPool;

/** An object of a CTRefCountedPool with the count of the references to it */
template< class T >
struct CTPoolEntry
{
    CTPoolEntry( void ) : object(), refs( 0 ), owner( GUCEF_NULL ) {}

    T object;
    MT::CTAtomic< Int32 > refs;
    CTRefCountedPool< T >* owner;
};

/**
 *  A counted reference to an object of a CTRefCountedPool. Copying one only counts, nothing is allocated; when the
 *  last reference goes the object is given back to its pool with everything that it holds, to be used again.
 *  References can be copied and dropped from several threads. A reference that is the only one is a lease, which
 *  is how an object that one thread uses at a time (a codec instance) is borrowed from a pool.
 */
template< class T >
class CTPooledRef
{
    public:

    CTPooledRef( void ) : m_entry( GUCEF_NULL ) {}

    /** takes over a reference that is counted already: for the pool */
    explicit CTPooledRef( CTPoolEntry< T >* entry ) : m_entry( entry ) {}

    CTPooledRef( const CTPooledRef& src ) : m_entry( src.m_entry )
    {
        if ( GUCEF_NULL != m_entry )
            m_entry->refs.FetchAdd( 1 );
    }

    ~CTPooledRef() { Unlink(); }

    CTPooledRef& operator=( const CTPooledRef& src )
    {
        if ( this != &src )
        {
            if ( GUCEF_NULL != src.m_entry )
                src.m_entry->refs.FetchAdd( 1 );
            CTPoolEntry< T >* old = m_entry;
            m_entry = src.m_entry;
            Release( old );
        }
        return *this;
    }

    void Unlink( void )
    {
        CTPoolEntry< T >* old = m_entry;
        m_entry = GUCEF_NULL;
        Release( old );
    }

    bool IsNULL( void ) const { return GUCEF_NULL == m_entry; }

    T* operator->( void ) const { return &m_entry->object; }
    T& operator*( void ) const { return m_entry->object; }
    T* GetPointer( void ) const { return GUCEF_NULL == m_entry ? GUCEF_NULL : &m_entry->object; }

    private:

    /** drops one reference of an entry; the last one gives it back to the pool (defined with the pool) */
    static void Release( CTPoolEntry< T >* entry );

    CTPoolEntry< T >* m_entry;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace CORE */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_CORE_CTPOOLEDREF_H ? */
