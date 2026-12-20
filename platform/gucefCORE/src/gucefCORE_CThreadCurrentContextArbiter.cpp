/*
 *  gucefCORE: GUCEF module providing O/S abstraction and generic solutions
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

#ifndef GUCEF_CORE_ESSENTIALS_H
#include "gucef_essentials.h"
#define GUCEF_CORE_ESSENTIALS_H
#endif /* GUCEF_CORE_ESSENTIALS_H ? */

#include "gucefCORE_CThreadCurrentContextArbiter.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace CORE {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CThreadCurrentContextArbiter::CThreadCurrentContextArbiter( void )
    : m_owners()
    , m_threadStates()
    , m_lock()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CThreadCurrentContextArbiter::~CThreadCurrentContextArbiter()
{GUCEF_TRACE;

    UInt32 remaining = 0;
    {
        MT::CScopeMutex lock( m_lock );
        remaining = (UInt32) m_owners.size();
    }
    if ( remaining > 0 )
    {
        GUCEF_WARNING_LOG( LOGLEVEL_NORMAL, "ThreadCurrentContextArbiter: destroyed with " << remaining << " owner(s) still registered" );
    }
}

/*-------------------------------------------------------------------------*/

CThreadCurrentContextArbiter::CThreadState::CThreadState( void )
    : threadSerial( 0 )
    , owner( GUCEF_NULL )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CThreadCurrentContextArbiter::CThreadState*
CThreadCurrentContextArbiter::GetStateOfThisThread( void )
{GUCEF_TRACE;

    TThreadStateMap::iterator i = m_threadStates.find( MT::GetCurrentThreadID() );
    if ( i == m_threadStates.end() )
        return GUCEF_NULL;

    CThreadState& state = (*i).second;
    const UInt64 threadSerial = MT::GetCurrentThreadSerial();
    if ( state.threadSerial != threadSerial )
    {
        // the state is that of a thread which ended and had the same id
        state.threadSerial = threadSerial;
        state.owner = GUCEF_NULL;
    }
    return &state;
}

/*-------------------------------------------------------------------------*/

bool
CThreadCurrentContextArbiter::RegisterOwner( CIThreadCurrentContextOwner* owner )
{GUCEF_TRACE;

    if ( GUCEF_NULL == owner )
        return false;

    {
        MT::CScopeMutex lock( m_lock );
        if ( !m_owners.insert( owner ).second )
            return false;
    }

    GUCEF_DEBUG_LOG( LOGLEVEL_NORMAL, "ThreadCurrentContextArbiter: registered owner \"" << owner->GetThreadCurrentContextOwnerName() << "\"" );
    return true;
}

/*-------------------------------------------------------------------------*/

void
CThreadCurrentContextArbiter::UnregisterOwner( CIThreadCurrentContextOwner* owner )
{GUCEF_TRACE;

    if ( GUCEF_NULL == owner )
        return;

    bool wasActiveOnThisThread = false;
    {
        MT::CScopeMutex lock( m_lock );

        if ( 0 == m_owners.erase( owner ) )
            return;

        // The owner is no thread's active owner from here on. The entries stay: they are reused by the next
        // activation of their thread, which then allocates nothing.
        const CThreadState* stateOfThisThread = GetStateOfThisThread();
        wasActiveOnThisThread = GUCEF_NULL != stateOfThisThread && owner == stateOfThisThread->owner;
        TThreadStateMap::iterator i = m_threadStates.begin();
        while ( i != m_threadStates.end() )
        {
            if ( (*i).second.owner == owner )
                (*i).second.owner = GUCEF_NULL;
            ++i;
        }
    }

    if ( wasActiveOnThisThread )
        owner->ReleaseThreadCurrentContext();

    GUCEF_DEBUG_LOG( LOGLEVEL_NORMAL, "ThreadCurrentContextArbiter: unregistered owner \"" << owner->GetThreadCurrentContextOwnerName() << "\"" );
}

/*-------------------------------------------------------------------------*/

void
CThreadCurrentContextArbiter::Activate( CIThreadCurrentContextOwner* owner )
{GUCEF_TRACE;

    if ( GUCEF_NULL == owner )
        return;

    CIThreadCurrentContextOwner* active = GUCEF_NULL;
    bool isRegistered = false;
    {
        MT::CScopeMutex lock( m_lock );

        isRegistered = m_owners.find( owner ) != m_owners.end();
        if ( isRegistered )
        {
            CThreadState* state = GetStateOfThisThread();
            if ( GUCEF_NULL == state )
            {
                // the first activation on this thread is the only one that allocates
                state = &m_threadStates[ MT::GetCurrentThreadID() ];
                state->threadSerial = MT::GetCurrentThreadSerial();
            }
            active = state->owner;
        }
    }

    if ( !isRegistered )
    {
        GUCEF_ERROR_LOG( LOGLEVEL_NORMAL, "ThreadCurrentContextArbiter: refused to activate an owner that is not registered" );
        return;
    }

    if ( active == owner )
        return;

    if ( GUCEF_NULL != active )
    {
        // the release of the one has to be done before the restore of the other: the platform
        // allows one current context per thread
        active->ReleaseThreadCurrentContext();
        {
            MT::CScopeMutex lock( m_lock );
            CThreadState* state = GetStateOfThisThread();
            if ( GUCEF_NULL != state )
                state->owner = GUCEF_NULL;
        }
    }

    owner->RestoreThreadCurrentContext();

    {
        MT::CScopeMutex lock( m_lock );

        // an owner that was unregistered by another thread in the meantime is not recorded
        if ( m_owners.find( owner ) != m_owners.end() )
        {
            CThreadState* state = GetStateOfThisThread();
            if ( GUCEF_NULL != state )
                state->owner = owner;
        }
    }
}

/*-------------------------------------------------------------------------*/

CIThreadCurrentContextOwner*
CThreadCurrentContextArbiter::GetActiveOwner( void ) const
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_lock );

    TThreadStateMap::const_iterator i = m_threadStates.find( MT::GetCurrentThreadID() );
    if ( i != m_threadStates.end() && MT::GetCurrentThreadSerial() == (*i).second.threadSerial )
        return (*i).second.owner;
    return GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

UInt32
CThreadCurrentContextArbiter::GetOwnerCount( void ) const
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_lock );
    return (UInt32) m_owners.size();
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace CORE */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
