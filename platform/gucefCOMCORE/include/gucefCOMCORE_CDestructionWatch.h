/*
 *  gucefCOMCORE: GUCEF module providing basic communication facilities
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

#ifndef GUCEF_COMCORE_CDESTRUCTIONWATCH_H
#define GUCEF_COMCORE_CDESTRUCTIONWATCH_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_COMCORE_MACROS_H
#include "gucefCOMCORE_macros.h"
#define GUCEF_COMCORE_MACROS_H
#endif /* GUCEF_COMCORE_MACROS_H ? */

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
namespace COMCORE {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  Tells a member function whether its object was destroyed while it was inside it, typically by an observer it notified.
 *
 *  The object has a member of type CDestructionWatch::CWatchedObject whose SignalDestruction() its destructor calls
 *  before anything else, a watch is a local of the member function. Member functions on several threads can each have
 *  their watches of one object: they begin and end in any order. That keeps the watches intact, it does not make it
 *  safe to destroy an object while another thread is inside it.
 */
class CDestructionWatch
{
    public:

    /** The watches of one object */
    class CWatchedObject
    {
        public:

        CWatchedObject( void )
            : m_lock()
            , m_firstWatch( GUCEF_NULL )
        {
        }

        void SignalDestruction( void )
        {
            MT::CScopeMutex lock( m_lock );
            for ( CDestructionWatch* watch=m_firstWatch; GUCEF_NULL != watch; watch=watch->m_nextWatch )
                watch->m_isDestroyed = true;
            m_firstWatch = GUCEF_NULL;
        }

        private:

        CWatchedObject( const CWatchedObject& src );             /**< not implemented */
        CWatchedObject& operator=( const CWatchedObject& src );  /**< not implemented */

        friend class CDestructionWatch;

        MT::CMutex m_lock;
        CDestructionWatch* m_firstWatch;
    };

    CDestructionWatch( CWatchedObject& watchedObject )
        : m_watchedObject( watchedObject )
        , m_nextWatch( GUCEF_NULL )
        , m_isDestroyed( false )
    {
        MT::CScopeMutex lock( m_watchedObject.m_lock );
        m_nextWatch = m_watchedObject.m_firstWatch;
        m_watchedObject.m_firstWatch = this;
    }

    ~CDestructionWatch()
    {
        // m_watchedObject is a member of the object: it is gone when the object is
        if ( !m_isDestroyed )
        {
            MT::CScopeMutex lock( m_watchedObject.m_lock );
            CDestructionWatch** link = &m_watchedObject.m_firstWatch;
            while ( GUCEF_NULL != *link && this != *link )
                link = &(*link)->m_nextWatch;
            if ( GUCEF_NULL != *link )
                *link = m_nextWatch;
        }
    }

    /** @return true when no member of the object can be used anymore */
    bool IsDestroyed( void ) const { return m_isDestroyed; }

    private:

    CDestructionWatch( const CDestructionWatch& src );             /**< not implemented */
    CDestructionWatch& operator=( const CDestructionWatch& src );  /**< not implemented */

    friend class CWatchedObject;

    CWatchedObject& m_watchedObject;
    CDestructionWatch* m_nextWatch;
    bool m_isDestroyed;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace COMCORE */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_COMCORE_CDESTRUCTIONWATCH_H ? */
