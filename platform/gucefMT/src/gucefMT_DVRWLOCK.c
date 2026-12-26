/*
 *  gucefMT: GUCEF module providing multithreading solutions
 *
 *  Copyright (C) 1998 - 2020.  Dinand Vanvelzen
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

/*
 *  Which of the threads that use the lock can go on is decided in one place each, rwl_impl_can_read() and
 *  rwl_impl_can_write(), from the data below. All of it is guarded by one operating system lock, the guard. A thread
 *  that cannot go on sleeps in the one condition of the lock, which is raised whenever a change can let another go on.
 */

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#include <assert.h>
#include <stdlib.h>                   /* memory management */

#ifndef GUCEF_MT_DVMTOSWRAP_H
#include "gucefMT_dvmtoswrap.h"       /* wrappers for threading related O/S functionality */
#define GUCEF_MT_DVMTOSWRAP_H
#endif /* GUCEF_MT_DVMTOSWRAP_H ? */

#include "gucefMT_DVRWLOCK.h"         /* rwlock function prototypes */

#if ( GUCEF_PLATFORM == GUCEF_PLATFORM_MSWIN )

#include <windows.h>

#else

#include <errno.h>
#include <pthread.h>
#include <time.h>

#endif

/*-------------------------------------------------------------------------//
//                                                                         //
//      CONSTANTS                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

#define RWLOCK_DEFAULT_THREAD_INFO_STACK_GROW_AMT         24

#if ( ( GUCEF_PLATFORM == GUCEF_PLATFORM_APPLE_MACOS ) || ( GUCEF_PLATFORM == GUCEF_PLATFORM_APPLE_IPHONEOS ) || ( GUCEF_PLATFORM == GUCEF_PLATFORM_APPLE_IPADOS ) || ( GUCEF_PLATFORM == GUCEF_PLATFORM_APPLE_TVOS ) )
    /* no way to select the clock of a condition, but its relative timed wait does not use a wall clock at all */
    #define RWLOCK_RELATIVE_TIMED_WAIT      1
#else
    #define RWLOCK_RELATIVE_TIMED_WAIT      0
#endif

/*-------------------------------------------------------------------------//
//                                                                         //
//      TYPES                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  What one thread has of the lock and what it waits for. A thread has a slot for as long as one of the counts is not 0.
 */
struct SThreadSlot
{
    TThreadId threadId;
    GUCEF_SYSTEM_THREAD_ID_MEMBER( systemThreadId )     /* display only, recorded with threadId */
    Int32 readCount;                                    /* the read locks that the thread holds */
    Int32 queuedReadCount;                              /* 1 while the thread waits for a read lock */
    Int32 queuedWriteCount;                             /* 1 while the thread waits for the write lock */

    struct SThreadSlot* nextSlot;
};
typedef struct SThreadSlot TThreadSlot;

/**
 *    Readers/Writers lock data storage.
 */
struct SRWLock
{
    #if ( GUCEF_PLATFORM == GUCEF_PLATFORM_MSWIN )
    CRITICAL_SECTION guard;
    CONDITION_VARIABLE changed;
    #else
    pthread_mutex_t guard;
    pthread_cond_t changed;
    #endif

    Int32 sleeperCount;               /* the threads that are in the condition */
    UInt8 delflag;                    /* set when the destruction starts: nobody gets the lock anymore */
    UInt32 wpriority;                 /* not 0 when a writer that waits keeps new readers out, set once */
    TThreadSlot* threads;             /* the threads that use the lock, the one that came last in front */
    TThreadSlot* freeThreadInfo;
    Int32 activeReaderCount;          /* the threads with a readCount */
    Int32 queuedReaderCount;          /* the threads with a queuedReadCount */
    Int32 queuedWriterCount;          /* the threads with a queuedWriteCount */
    Int32 writeCount;                 /* the write locks that the thread 'lastWriter' holds, no other thread can have one */
    TThreadId lastWriterThreadId;     /* the thread holding the write lock, or the one that held it last */
    GUCEF_SYSTEM_THREAD_ID_MEMBER( lastWriterSystemThreadId )
};

/** What a thread that sleeps waits for, see rwl_impl_wait() */
struct SRWLockWait
{
    TRWLock* rwlock;
    TThreadId threadId;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

GUCEF_MT_PRIVATE_C
void
rwl_impl_enter( TRWLock* rwlock )
{
    #if ( GUCEF_PLATFORM == GUCEF_PLATFORM_MSWIN )
    EnterCriticalSection( &rwlock->guard );
    #else
    pthread_mutex_lock( &rwlock->guard );
    #endif
}

/*--------------------------------------------------------------------------*/

GUCEF_MT_PRIVATE_C
void
rwl_impl_leave( TRWLock* rwlock )
{
    #if ( GUCEF_PLATFORM == GUCEF_PLATFORM_MSWIN )
    LeaveCriticalSection( &rwlock->guard );
    #else
    pthread_mutex_unlock( &rwlock->guard );
    #endif
}

/*--------------------------------------------------------------------------*/

/** Wakes the threads that sleep, for each of them to see whether it can go on. The guard is held */
GUCEF_MT_PRIVATE_C
void
rwl_impl_signal_change( TRWLock* rwlock )
{
    if ( rwlock->sleeperCount > 0 )
    {
        #if ( GUCEF_PLATFORM == GUCEF_PLATFORM_MSWIN )
        WakeAllConditionVariable( &rwlock->changed );
        #else
        pthread_cond_broadcast( &rwlock->changed );
        #endif
    }
}

/*--------------------------------------------------------------------------*/

GUCEF_MT_PRIVATE_C
TThreadSlot*
rwl_impl_find_slot( const TRWLock* rwlock, TThreadId threadId )
{
    TThreadSlot* slot = rwlock->threads;
    while ( GUCEF_NULL != slot && slot->threadId != threadId )
        slot = slot->nextSlot;
    return slot;
}

/*--------------------------------------------------------------------------*/

/** Adds free slots, gives 0 when there is no memory for a single one */
GUCEF_MT_PRIVATE_C
char
rwl_impl_grow_free_slots( TRWLock* rwlock )
{
    UInt32 i=0;
    for ( i=0; i<RWLOCK_DEFAULT_THREAD_INFO_STACK_GROW_AMT; ++i )
    {
        TThreadSlot* slot = (TThreadSlot*) calloc( 1, sizeof( TThreadSlot ) );
        if ( GUCEF_NULL == slot )
            break;
        slot->nextSlot = rwlock->freeThreadInfo;
        rwlock->freeThreadInfo = slot;
    }
    return GUCEF_NULL != rwlock->freeThreadInfo ? 1 : 0;
}

/*--------------------------------------------------------------------------*/

GUCEF_MT_PRIVATE_C
void
rwl_impl_free_slots( TThreadSlot* slot )
{
    while ( GUCEF_NULL != slot )
    {
        TThreadSlot* nextSlot = slot->nextSlot;
        free( slot );
        slot = nextSlot;
    }
}

/*--------------------------------------------------------------------------*/

/** Gives the slot of the thread, a new one when it has none yet; null when there is no memory */
GUCEF_MT_PRIVATE_C
TThreadSlot*
rwl_impl_get_slot( TRWLock* rwlock, const struct SThreadIds* threadIds )
{
    TThreadSlot* slot = rwl_impl_find_slot( rwlock, threadIds->threadId );
    if ( GUCEF_NULL != slot )
        return slot;

    if ( GUCEF_NULL == rwlock->freeThreadInfo && 0 == rwl_impl_grow_free_slots( rwlock ) )
        return GUCEF_NULL;

    slot = rwlock->freeThreadInfo;
    rwlock->freeThreadInfo = slot->nextSlot;
    slot->threadId = threadIds->threadId;
    GUCEF_SYSTEM_THREAD_ID_CODE( slot->systemThreadId = threadIds->systemThreadId; )
    slot->readCount = 0;
    slot->queuedReadCount = 0;
    slot->queuedWriteCount = 0;
    slot->nextSlot = rwlock->threads;
    rwlock->threads = slot;
    return slot;
}

/*--------------------------------------------------------------------------*/

/** Frees the slot of a thread that has nothing of the lock and waits for nothing */
GUCEF_MT_PRIVATE_C
void
rwl_impl_release_unused_slot( TRWLock* rwlock, TThreadSlot* slot )
{
    TThreadSlot** link = &rwlock->threads;

    if ( 0 != slot->readCount || 0 != slot->queuedReadCount || 0 != slot->queuedWriteCount )
        return;

    while ( GUCEF_NULL != *link && slot != *link )
        link = &(*link)->nextSlot;
    if ( GUCEF_NULL == *link )
        return;

    *link = slot->nextSlot;
    slot->threadId = 0;
    GUCEF_SYSTEM_THREAD_ID_CODE( slot->systemThreadId = 0; )
    slot->nextSlot = rwlock->freeThreadInfo;
    rwlock->freeThreadInfo = slot;
}

/*--------------------------------------------------------------------------*/

GUCEF_MT_PRIVATE_C
void
rwl_impl_add_read( TRWLock* rwlock, TThreadSlot* slot )
{
    if ( 0 == slot->readCount )
        ++rwlock->activeReaderCount;
    ++slot->readCount;
}

/*--------------------------------------------------------------------------*/

/** Takes one read lock off the thread. The slot stays, see rwl_impl_release_unused_slot() */
GUCEF_MT_PRIVATE_C
void
rwl_impl_remove_read( TRWLock* rwlock, TThreadSlot* slot )
{
    --slot->readCount;
    if ( 0 == slot->readCount )
        --rwlock->activeReaderCount;
}

/*--------------------------------------------------------------------------*/

GUCEF_MT_PRIVATE_C
void
rwl_impl_add_write( TRWLock* rwlock, const struct SThreadIds* threadIds )
{
    ++rwlock->writeCount;
    rwlock->lastWriterThreadId = threadIds->threadId;
    GUCEF_SYSTEM_THREAD_ID_CODE( rwlock->lastWriterSystemThreadId = threadIds->systemThreadId; )
}

/*--------------------------------------------------------------------------*/

GUCEF_MT_PRIVATE_C
char
rwl_impl_is_active_writer( const TRWLock* rwlock, TThreadId threadId )
{
    return rwlock->writeCount > 0 && rwlock->lastWriterThreadId == threadId ? 1 : 0;
}

/*--------------------------------------------------------------------------*/

/** Whether the thread can have a read lock at once. 'slot' is that of the thread or null, the guard is held */
GUCEF_MT_PRIVATE_C
char
rwl_impl_can_read( const TRWLock* rwlock, const TThreadSlot* slot, TThreadId threadId )
{
    /* a writer can read as well */
    if ( rwlock->writeCount > 0 )
        return rwl_impl_is_active_writer( rwlock, threadId );

    /* who reads can read again, whoever waits: a writer that waits waits for this very thread */
    if ( GUCEF_NULL != slot && slot->readCount > 0 )
        return 1;

    return 0 == rwlock->wpriority || 0 == rwlock->queuedWriterCount ? 1 : 0;
}

/*--------------------------------------------------------------------------*/

/** Whether the thread can have the write lock at once. 'slot' is that of the thread or null, the guard is held */
GUCEF_MT_PRIVATE_C
char
rwl_impl_can_write( const TRWLock* rwlock, const TThreadSlot* slot, TThreadId threadId )
{
    const TThreadSlot* readerSlot = GUCEF_NULL;
    const TThreadSlot* firstReader = GUCEF_NULL;

    if ( rwlock->writeCount > 0 )
        return rwl_impl_is_active_writer( rwlock, threadId );

    /* with priority for the readers those that wait go first, only a thread that reads does not wait for them */
    if ( 0 == rwlock->wpriority && rwlock->queuedReaderCount > 0 && ( GUCEF_NULL == slot || 0 == slot->readCount ) )
        return 0;

    if ( 0 == rwlock->activeReaderCount )
        return 1;
    if ( GUCEF_NULL == slot || 0 == slot->readCount )
        return 0;
    if ( 1 == rwlock->activeReaderCount )
        return 1;

    /*
     *  The thread reads and so do others. When all of them wait to become the writer none of them ever stops reading:
     *  they would wait for each other forever. The one that came first is let through then.
     */
    readerSlot = rwlock->threads;
    while ( GUCEF_NULL != readerSlot )
    {
        if ( readerSlot->readCount > 0 )
        {
            if ( readerSlot != slot && 0 == readerSlot->queuedWriteCount )
                return 0;
            firstReader = readerSlot;
        }
        readerSlot = readerSlot->nextSlot;
    }
    return firstReader == slot ? 1 : 0;
}

/*--------------------------------------------------------------------------*/

GUCEF_MT_PRIVATE_C
void
rwl_impl_leave_queue( TRWLock* rwlock, TThreadSlot* slot )
{
    if ( slot->queuedReadCount > 0 )
    {
        slot->queuedReadCount = 0;
        --rwlock->queuedReaderCount;
    }
    if ( slot->queuedWriteCount > 0 )
    {
        slot->queuedWriteCount = 0;
        --rwlock->queuedWriterCount;
    }
    /* readers can wait for the last writer that waits, a writer for the last reader that waits, the destruction for all */
    rwl_impl_signal_change( rwlock );
}

/*--------------------------------------------------------------------------*/

#if ( GUCEF_PLATFORM != GUCEF_PLATFORM_MSWIN )

/** A thread that is cancelled while it sleeps has the guard again: what it waited for is taken back and the guard with it */
static void
rwl_impl_cancelled_in_wait( void* waitPtr )
{
    struct SRWLockWait* wait = (struct SRWLockWait*) waitPtr;
    TThreadSlot* slot = rwl_impl_find_slot( wait->rwlock, wait->threadId );

    --wait->rwlock->sleeperCount;
    if ( GUCEF_NULL != slot )
    {
        rwl_impl_leave_queue( wait->rwlock, slot );
        rwl_impl_release_unused_slot( wait->rwlock, slot );
    }
    rwl_impl_leave( wait->rwlock );
}

#endif

/*--------------------------------------------------------------------------*/

/**
 *  Sleeps until the lock changed or the time is over. The guard is held before and after and let go of meanwhile.
 *  Gives 0 once 'timeoutInMs' passed since 'startTicks'. It can also return without a reason.
 */
GUCEF_MT_PRIVATE_C
char
rwl_impl_wait( TRWLock* rwlock, TThreadId threadId, UInt64 startTicks, UInt32 timeoutInMs )
{
    Float64 leftInMs = 0;

    if ( GUCEF_RWLOCK_INFINITE_TIMEOUT != timeoutInMs )
    {
        leftInMs = (Float64) timeoutInMs - PrecisionTimerTicksToMs( PrecisionTickCount() - startTicks );
        if ( leftInMs <= 0 )
            return 0;
    }

    ++rwlock->sleeperCount;
    {
        #if ( GUCEF_PLATFORM == GUCEF_PLATFORM_MSWIN )

        /* rounded up: a wait of 0 ms would only spin until the time is over */
        SleepConditionVariableCS( &rwlock->changed, &rwlock->guard, GUCEF_RWLOCK_INFINITE_TIMEOUT == timeoutInMs ? INFINITE : (DWORD) leftInMs + 1 );
        --rwlock->sleeperCount;

        #else

        struct SRWLockWait wait;
        wait.rwlock = rwlock;
        wait.threadId = threadId;

        pthread_cleanup_push( &rwl_impl_cancelled_in_wait, &wait );
        if ( GUCEF_RWLOCK_INFINITE_TIMEOUT == timeoutInMs )
        {
            pthread_cond_wait( &rwlock->changed, &rwlock->guard );
        }
        else
        {
            const UInt64 leftInNs = (UInt64) ( leftInMs * 1000000.0 );
            struct timespec until;

            #if ( 0 != RWLOCK_RELATIVE_TIMED_WAIT )

            until.tv_sec = (time_t) ( leftInNs / 1000000000U );
            until.tv_nsec = (long) ( leftInNs % 1000000000U );
            pthread_cond_timedwait_relative_np( &rwlock->changed, &rwlock->guard, &until );

            #else

            clock_gettime( CLOCK_MONOTONIC, &until );
            until.tv_sec += (time_t) ( leftInNs / 1000000000U );
            until.tv_nsec += (long) ( leftInNs % 1000000000U );
            if ( until.tv_nsec >= 1000000000L )
            {
                until.tv_nsec -= 1000000000L;
                ++until.tv_sec;
            }
            pthread_cond_timedwait( &rwlock->changed, &rwlock->guard, &until );

            #endif
        }
        pthread_cleanup_pop( 0 );
        --rwlock->sleeperCount;

        #endif
    }
    return 1;
}

/*--------------------------------------------------------------------------*/

/**
 *  Waits until the thread of the slot can read, or write when 'write' is not 0. The guard is held.
 *  Gives GUCEF_RWLOCK_OPERATION_SUCCESS when it can: taking the lock is up to the caller, before it lets go of the guard.
 */
GUCEF_MT_PRIVATE_C
UInt32
rwl_impl_wait_for_turn( TRWLock* rwlock, TThreadSlot* slot, char write, UInt32 lockWaitTimeoutInMs )
{
    const TThreadId threadId = slot->threadId;
    UInt32 result = GUCEF_RWLOCK_WAIT_TIMEOUT;

    if ( 0 != ( write ? rwl_impl_can_write( rwlock, slot, threadId ) : rwl_impl_can_read( rwlock, slot, threadId ) ) )
        return GUCEF_RWLOCK_OPERATION_SUCCESS;

    if ( lockWaitTimeoutInMs > 0 )
    {
        const UInt64 startTicks = PrecisionTickCount();
        char timeLeft = 1;

        if ( write )
        {
            slot->queuedWriteCount = 1;
            ++rwlock->queuedWriterCount;
            /* with this one every reader can be a thread that waits to become the writer */
            if ( slot->readCount > 0 )
                rwl_impl_signal_change( rwlock );
        }
        else
        {
            slot->queuedReadCount = 1;
            ++rwlock->queuedReaderCount;
        }

        do
        {
            if ( 0 != rwlock->delflag )
            {
                result = GUCEF_RWLOCK_OPERATION_FAILED;
                break;
            }
            if ( 0 != ( write ? rwl_impl_can_write( rwlock, slot, threadId ) : rwl_impl_can_read( rwlock, slot, threadId ) ) )
            {
                result = GUCEF_RWLOCK_OPERATION_SUCCESS;
                break;
            }
            if ( 0 == timeLeft )
                break;
            timeLeft = rwl_impl_wait( rwlock, threadId, startTicks, lockWaitTimeoutInMs );
        }
        while ( 1 );

        rwl_impl_leave_queue( rwlock, slot );
    }
    return result;
}

/*--------------------------------------------------------------------------*/

/**
 *    Function that creates a readers/writers lock data storage struct
 *      writer_overrules is a boolean. When non zero writers will be given
 *    a higher priority then readers. If 0 then readers will have priority
 *    over writers.
 */
TRWLock*
rwl_create( UInt32 writer_overrules )
{
    TRWLock* rwlock = (TRWLock*) calloc( 1, sizeof( TRWLock ) );
    if ( GUCEF_NULL == rwlock )
        return GUCEF_NULL;

    rwlock->wpriority = writer_overrules;

    #if ( GUCEF_PLATFORM == GUCEF_PLATFORM_MSWIN )

    InitializeCriticalSection( &rwlock->guard );
    InitializeConditionVariable( &rwlock->changed );

    #else
    {
        pthread_condattr_t condAttributes;
        char condOk = 0;

        if ( 0 != pthread_mutex_init( &rwlock->guard, GUCEF_NULL ) )
        {
            free( rwlock );
            return GUCEF_NULL;
        }
        if ( 0 == pthread_condattr_init( &condAttributes ) )
        {
            #if ( 0 != RWLOCK_RELATIVE_TIMED_WAIT )
            condOk = 1;
            #else
            condOk = 0 == pthread_condattr_setclock( &condAttributes, CLOCK_MONOTONIC ) ? 1 : 0;
            #endif
            if ( 0 != condOk )
                condOk = 0 == pthread_cond_init( &rwlock->changed, &condAttributes ) ? 1 : 0;
            pthread_condattr_destroy( &condAttributes );
        }
        if ( 0 == condOk )
        {
            pthread_mutex_destroy( &rwlock->guard );
            free( rwlock );
            return GUCEF_NULL;
        }
    }
    #endif

    if ( 0 == rwl_impl_grow_free_slots( rwlock ) )
    {
        rwl_destroy( rwlock );
        return GUCEF_NULL;
    }
    return rwlock;
}

/*-------------------------------------------------------------------------*/

void
rwl_destroy( TRWLock* rwlock )
{
    if ( GUCEF_NULL == rwlock )
        return;

    rwl_impl_enter( rwlock );

    /* what the calling thread has of the lock is let go of: waiting for it would be waiting for itself forever */
    {
        const TThreadId threadId = GetCurrentThreadID();
        TThreadSlot* slot = rwl_impl_find_slot( rwlock, threadId );
        if ( 0 != rwl_impl_is_active_writer( rwlock, threadId ) )
            rwlock->writeCount = 0;
        if ( GUCEF_NULL != slot )
        {
            while ( slot->readCount > 0 )
                rwl_impl_remove_read( rwlock, slot );
            rwl_impl_release_unused_slot( rwlock, slot );
        }
    }

    /* those that wait give up, other threads that have the lock are waited for */
    rwlock->delflag = 1;
    rwl_impl_signal_change( rwlock );
    while ( GUCEF_NULL != rwlock->threads || rwlock->writeCount > 0 )
        rwl_impl_wait( rwlock, 0, 0, GUCEF_RWLOCK_INFINITE_TIMEOUT );

    rwl_impl_leave( rwlock );       /* never destroyed while locked */

    #if ( GUCEF_PLATFORM == GUCEF_PLATFORM_MSWIN )
    DeleteCriticalSection( &rwlock->guard );
    #else
    pthread_cond_destroy( &rwlock->changed );
    pthread_mutex_destroy( &rwlock->guard );
    #endif

    rwl_impl_free_slots( rwlock->freeThreadInfo );
    free( rwlock );
}

/*-------------------------------------------------------------------------*/

UInt32
rwl_writer_overrules( const TRWLock* rwlock )
{
    /* set once, before any other thread can know the lock */
    return GUCEF_NULL != rwlock ? rwlock->wpriority : 1;
}

/*--------------------------------------------------------------------------*/

UInt32
rwl_active_writers( const TRWLock* rwlock )
{
    UInt32 activeWriterCount = 0;
    if ( GUCEF_NULL != rwlock )
    {
        rwl_impl_enter( (TRWLock*) rwlock );
        activeWriterCount = rwlock->writeCount > 0 ? 1 : 0;
        rwl_impl_leave( (TRWLock*) rwlock );
    }
    return activeWriterCount;
}

/*--------------------------------------------------------------------------*/

UInt32
rwl_active_writer_reentrancy_depth( const TRWLock *rwlock )
{
    UInt32 depth = 0;
    if ( GUCEF_NULL != rwlock )
    {
        rwl_impl_enter( (TRWLock*) rwlock );
        depth = rwlock->writeCount > 0 ? (UInt32) ( rwlock->writeCount - 1 ) : 0;
        rwl_impl_leave( (TRWLock*) rwlock );
    }
    return depth;
}

/*--------------------------------------------------------------------------*/

UInt32
rwl_active_reader_reentrancy_depth( const TRWLock *rwlock, TThreadId threadId )
{
    UInt32 depth = 0;
    if ( GUCEF_NULL != rwlock )
    {
        const TThreadSlot* slot = GUCEF_NULL;
        rwl_impl_enter( (TRWLock*) rwlock );
        slot = rwl_impl_find_slot( rwlock, threadId );
        if ( GUCEF_NULL != slot && slot->readCount > 0 )
            depth = (UInt32) ( slot->readCount - 1 );
        rwl_impl_leave( (TRWLock*) rwlock );
    }
    return depth;
}

/*--------------------------------------------------------------------------*/

TSystemThreadId
rwl_active_reader_system_thread_id( const TRWLock *rwlock, TThreadId threadId )
{
    TSystemThreadId systemThreadId = 0;
    if ( GUCEF_NULL != rwlock && 0 != threadId )
    {
        const TThreadSlot* slot = GUCEF_NULL;
        rwl_impl_enter( (TRWLock*) rwlock );
        slot = rwl_impl_find_slot( rwlock, threadId );
        if ( GUCEF_NULL != slot && slot->readCount > 0 )
            systemThreadId = GUCEF_SYSTEM_THREAD_ID_OR_THREAD_ID( slot->systemThreadId, slot->threadId );
        rwl_impl_leave( (TRWLock*) rwlock );
    }
    return systemThreadId;
}

/*--------------------------------------------------------------------------*/

TThreadId
rwl_last_writer_thread_id( const TRWLock *rwlock )
{
    TThreadId threadId = 0;
    if ( GUCEF_NULL != rwlock )
    {
        rwl_impl_enter( (TRWLock*) rwlock );
        threadId = rwlock->lastWriterThreadId;
        rwl_impl_leave( (TRWLock*) rwlock );
    }
    return threadId;
}

/*--------------------------------------------------------------------------*/

TSystemThreadId
rwl_last_writer_system_thread_id( const TRWLock *rwlock )
{
    TSystemThreadId systemThreadId = 0;
    if ( GUCEF_NULL != rwlock )
    {
        rwl_impl_enter( (TRWLock*) rwlock );
        systemThreadId = GUCEF_SYSTEM_THREAD_ID_OR_THREAD_ID( rwlock->lastWriterSystemThreadId, rwlock->lastWriterThreadId );
        rwl_impl_leave( (TRWLock*) rwlock );
    }
    return systemThreadId;
}

/*--------------------------------------------------------------------------*/

UInt32
rwl_queued_writers( const TRWLock* rwlock )
{
    UInt32 queuedWriterCount = 0;
    if ( GUCEF_NULL != rwlock )
    {
        rwl_impl_enter( (TRWLock*) rwlock );
        queuedWriterCount = (UInt32) rwlock->queuedWriterCount;
        rwl_impl_leave( (TRWLock*) rwlock );
    }
    return queuedWriterCount;
}

/*-------------------------------------------------------------------------*/

UInt32
rwl_active_readers( const TRWLock *rwlock )
{
    UInt32 activeReaderCount = 0;
    if ( GUCEF_NULL != rwlock )
    {
        rwl_impl_enter( (TRWLock*) rwlock );
        activeReaderCount = (UInt32) rwlock->activeReaderCount;
        rwl_impl_leave( (TRWLock*) rwlock );
    }
    return activeReaderCount;
}

/*-------------------------------------------------------------------------*/

UInt32
rwl_queued_readers( const TRWLock *rwlock )
{
    UInt32 queuedReaderCount = 0;
    if ( GUCEF_NULL != rwlock )
    {
        rwl_impl_enter( (TRWLock*) rwlock );
        queuedReaderCount = (UInt32) rwlock->queuedReaderCount;
        rwl_impl_leave( (TRWLock*) rwlock );
    }
    return queuedReaderCount;
}

/*--------------------------------------------------------------------------*/

UInt32
rwl_reader_start( TRWLock* rwlock, UInt32 lockWaitTimeoutInMs )
{
    UInt32 result = GUCEF_RWLOCK_OPERATION_FAILED;
    if ( GUCEF_NULL != rwlock )
    {
        struct SThreadIds threadIds;
        GetCurrentThreadIds( &threadIds );

        rwl_impl_enter( rwlock );
        if ( 0 == rwlock->delflag )
        {
            TThreadSlot* slot = rwl_impl_get_slot( rwlock, &threadIds );
            if ( GUCEF_NULL != slot )
            {
                result = rwl_impl_wait_for_turn( rwlock, slot, 0, lockWaitTimeoutInMs );
                if ( GUCEF_RWLOCK_OPERATION_SUCCESS == result )
                    rwl_impl_add_read( rwlock, slot );
                else
                    rwl_impl_release_unused_slot( rwlock, slot );
            }
        }
        rwl_impl_leave( rwlock );
    }
    return result;
}

/*--------------------------------------------------------------------------*/

UInt32
rwl_reader_stop( TRWLock *rwlock )
{
    UInt32 result = GUCEF_RWLOCK_OPERATION_FAILED;
    if ( GUCEF_NULL != rwlock )
    {
        const TThreadId threadId = GetCurrentThreadID();
        TThreadSlot* slot = GUCEF_NULL;

        rwl_impl_enter( rwlock );
        slot = rwl_impl_find_slot( rwlock, threadId );
        if ( GUCEF_NULL != slot && slot->readCount > 0 )
        {
            rwl_impl_remove_read( rwlock, slot );
            if ( 0 == slot->readCount )
            {
                rwl_impl_release_unused_slot( rwlock, slot );
                rwl_impl_signal_change( rwlock );
            }
            result = GUCEF_RWLOCK_OPERATION_SUCCESS;
        }
        rwl_impl_leave( rwlock );

        /* Every stop needs a start of the same thread that worked */
        assert( GUCEF_RWLOCK_OPERATION_SUCCESS == result );
    }
    return result;
}

/*--------------------------------------------------------------------------*/

UInt32
rwl_reader_transition_to_writer( TRWLock* rwlock, UInt32 lockWaitTimeoutInMs )
{
    UInt32 result = GUCEF_RWLOCK_OPERATION_FAILED;
    if ( GUCEF_NULL != rwlock )
    {
        struct SThreadIds threadIds;
        TThreadSlot* slot = GUCEF_NULL;
        char isReader = 0;
        GetCurrentThreadIds( &threadIds );

        rwl_impl_enter( rwlock );
        slot = rwl_impl_find_slot( rwlock, threadIds.threadId );
        isReader = GUCEF_NULL != slot && slot->readCount > 0 ? 1 : 0;
        if ( 0 == rwlock->delflag && 0 != isReader )
        {
            /*
             *  The thread keeps its read lock while it waits, so it still has that when it does not get the write lock.
             *  A thread that holds the write lock as well has it at once, one lock deeper.
             */
            result = rwl_impl_wait_for_turn( rwlock, slot, 1, lockWaitTimeoutInMs );
            if ( GUCEF_RWLOCK_OPERATION_SUCCESS == result )
            {
                rwl_impl_add_write( rwlock, &threadIds );
                rwl_impl_remove_read( rwlock, slot );
                rwl_impl_release_unused_slot( rwlock, slot );
            }
        }
        rwl_impl_leave( rwlock );

        /* Only a thread that reads can go from reading to writing */
        assert( 0 != isReader );
    }
    return result;
}

/*--------------------------------------------------------------------------*/

UInt32
rwl_writer_start( TRWLock* rwlock, UInt32 lockWaitTimeoutInMs )
{
    UInt32 result = GUCEF_RWLOCK_OPERATION_FAILED;
    if ( GUCEF_NULL != rwlock )
    {
        struct SThreadIds threadIds;
        GetCurrentThreadIds( &threadIds );

        rwl_impl_enter( rwlock );
        if ( 0 == rwlock->delflag )
        {
            /* the writer has no slot of its own: one is only needed to wait */
            TThreadSlot* slot = rwl_impl_find_slot( rwlock, threadIds.threadId );
            if ( 0 != rwl_impl_can_write( rwlock, slot, threadIds.threadId ) )
            {
                result = GUCEF_RWLOCK_OPERATION_SUCCESS;
            }
            else
            {
                slot = rwl_impl_get_slot( rwlock, &threadIds );
                if ( GUCEF_NULL != slot )
                {
                    result = rwl_impl_wait_for_turn( rwlock, slot, 1, lockWaitTimeoutInMs );
                    rwl_impl_release_unused_slot( rwlock, slot );
                }
            }
            if ( GUCEF_RWLOCK_OPERATION_SUCCESS == result )
                rwl_impl_add_write( rwlock, &threadIds );
        }
        rwl_impl_leave( rwlock );
    }
    return result;
}

/*--------------------------------------------------------------------------*/

UInt32
rwl_writer_stop( TRWLock *rwlock )
{
    UInt32 result = GUCEF_RWLOCK_OPERATION_FAILED;
    if ( GUCEF_NULL != rwlock )
    {
        const TThreadId threadId = GetCurrentThreadID();

        rwl_impl_enter( rwlock );
        if ( 0 != rwl_impl_is_active_writer( rwlock, threadId ) )
        {
            --rwlock->writeCount;
            if ( 0 == rwlock->writeCount )
                rwl_impl_signal_change( rwlock );
            result = GUCEF_RWLOCK_OPERATION_SUCCESS;
        }
        rwl_impl_leave( rwlock );

        /* Every stop needs a start of the same thread that worked */
        assert( GUCEF_RWLOCK_OPERATION_SUCCESS == result );
    }
    return result;
}

/*--------------------------------------------------------------------------*/

UInt32
rwl_writer_transition_to_reader( TRWLock* rwlock, UInt32 lockWaitTimeoutInMs )
{
    UInt32 result = GUCEF_RWLOCK_OPERATION_FAILED;

    /* the thread has the lock already, there is nothing to wait for */
    (void) lockWaitTimeoutInMs;

    if ( GUCEF_NULL != rwlock )
    {
        struct SThreadIds threadIds;
        char isWriter = 0;
        GetCurrentThreadIds( &threadIds );

        rwl_impl_enter( rwlock );
        isWriter = rwl_impl_is_active_writer( rwlock, threadIds.threadId );
        if ( 0 != isWriter )
        {
            TThreadSlot* slot = rwl_impl_get_slot( rwlock, &threadIds );
            if ( GUCEF_NULL != slot )
            {
                rwl_impl_add_read( rwlock, slot );
                --rwlock->writeCount;
                if ( 0 == rwlock->writeCount )
                    rwl_impl_signal_change( rwlock );
                result = GUCEF_RWLOCK_OPERATION_SUCCESS;
            }
        }
        rwl_impl_leave( rwlock );

        /* Only the thread that holds the write lock can go from writing to reading */
        assert( 0 != isWriter );
    }
    return result;
}

/*--------------------------------------------------------------------------*/

void
rwl_signal_thread_killed( TRWLock *rwlock, TThreadId killedThreadId )
{
    if ( GUCEF_NULL != rwlock && 0 != killedThreadId )
    {
        TThreadSlot* slot = GUCEF_NULL;

        rwl_impl_enter( rwlock );
        if ( 0 != rwl_impl_is_active_writer( rwlock, killedThreadId ) )
            rwlock->writeCount = 0;

        slot = rwl_impl_find_slot( rwlock, killedThreadId );
        if ( GUCEF_NULL != slot )
        {
            if ( slot->readCount > 0 )
            {
                slot->readCount = 0;
                --rwlock->activeReaderCount;
            }
            rwl_impl_leave_queue( rwlock, slot );
            rwl_impl_release_unused_slot( rwlock, slot );
        }
        rwl_impl_signal_change( rwlock );
        rwl_impl_leave( rwlock );
    }
}

/*--------------------------------------------------------------------------*/
