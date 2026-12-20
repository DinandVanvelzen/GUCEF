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

#ifndef GUCEF_CORE_CTHREADCURRENTCONTEXTARBITER_H
#define GUCEF_CORE_CTHREADCURRENTCONTEXTARBITER_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_MT_CMUTEX_H
#include "gucefMT_CMutex.h"
#define GUCEF_MT_CMUTEX_H
#endif /* GUCEF_MT_CMUTEX_H ? */

#ifndef GUCEF_MT_DVMTOSWRAP_H
#include "gucefMT_dvmtoswrap.h"
#define GUCEF_MT_DVMTOSWRAP_H
#endif /* GUCEF_MT_DVMTOSWRAP_H ? */

#ifndef GUCEF_CORE_MACROS_H
#include "gucefCORE_macros.h"
#define GUCEF_CORE_MACROS_H
#endif /* GUCEF_CORE_MACROS_H ? */

#ifndef GUCEF_CORE_CITHREADCURRENTCONTEXTOWNER_H
#include "gucefCORE_CIThreadCurrentContextOwner.h"
#define GUCEF_CORE_CITHREADCURRENTCONTEXTOWNER_H
#endif /* GUCEF_CORE_CITHREADCURRENTCONTEXTOWNER_H ? */

#include "gucef_stl.h"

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
 *  Hands the thread-current context of a thread from one owner to the next, for graphics APIs that keep their
 *  context current on the rendering thread (see CIThreadCurrentContextOwner). The process has one, reached through
 *  CCoreGlobal::GetThreadCurrentContextArbiter().
 *
 *  Every user of an owner runs Activate() before it calls into the graphics API. The arbiter remembers per thread
 *  which owner is active there. Activation is sticky: nothing is restored at the end of a scope, the next user
 *  activates its own owner.
 *
 *  Thread safety: all members can be called from any thread. The owner callbacks are made outside the lock of the
 *  arbiter, on the calling thread. An owner is not destroyed while another thread can still be activating it:
 *  unregister it first, and stop its users first.
 *
 *  The state of a thread stays for the life of the arbiter, so the first activation on a thread allocates and later
 *  ones do not. A thread can end while an owner is active on it: a new thread that gets the same thread id starts
 *  with no owner active, and uses the state of the one that ended.
 */
class GUCEF_CORE_PUBLIC_CPP CThreadCurrentContextArbiter
{
    public:

    CThreadCurrentContextArbiter( void );

    ~CThreadCurrentContextArbiter();

    /**
     *  Makes the owner known to the arbiter. Returns false for a null owner and for an owner that is registered
     *  already. The arbiter does not take ownership.
     */
    bool RegisterOwner( CIThreadCurrentContextOwner* owner );

    /**
     *  Removes the owner. When the owner is the active owner of the calling thread it is asked to release its
     *  context first. On other threads where it is active the arbiter only forgets that: the owner's context
     *  there is released by that thread's own users or by the owner.
     */
    void UnregisterOwner( CIThreadCurrentContextOwner* owner );

    /**
     *  Makes the owner the active owner of the calling thread. When another owner is active there it is asked to
     *  release its context, then this owner is asked to restore its own. When this owner is active already nothing
     *  is called. A null owner and an owner that is not registered are refused with an error in the log.
     */
    void Activate( CIThreadCurrentContextOwner* owner );

    /** The active owner of the calling thread, null when no owner is active on it */
    CIThreadCurrentContextOwner* GetActiveOwner( void ) const;

    /** The number of registered owners */
    UInt32 GetOwnerCount( void ) const;

    private:

    CThreadCurrentContextArbiter( const CThreadCurrentContextArbiter& src );            /**< not implemented */
    CThreadCurrentContextArbiter& operator=( const CThreadCurrentContextArbiter& src ); /**< not implemented */

    private:

    typedef GUCEF::set< CIThreadCurrentContextOwner* > TOwnerSet;

    /** The active owner of a thread. Thread ids are used again for new threads, serial numbers are not */
    class CThreadState
    {
        public:

        CThreadState( void );

        UInt64 threadSerial;                    /**< MT::GetCurrentThreadSerial() of the thread the owner is active on */
        CIThreadCurrentContextOwner* owner;     /**< null for none */
    };
    typedef GUCEF::map< TThreadId, CThreadState > TThreadStateMap;

    /** The state of the calling thread, null when it has none yet. The lock is held */
    CThreadState* GetStateOfThisThread( void );

    TOwnerSet m_owners;                 /**< the registered owners */
    TThreadStateMap m_threadStates;     /**< per thread id the active owner; entries are never removed */
    MT::CMutex m_lock;                  /**< guards both containers, never held across a call of an owner */
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace CORE */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_CORE_CTHREADCURRENTCONTEXTARBITER_H ? */
