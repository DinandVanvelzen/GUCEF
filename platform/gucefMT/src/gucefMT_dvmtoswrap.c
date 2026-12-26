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

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#if ( ( GUCEF_PLATFORM == GUCEF_PLATFORM_LINUX ) || ( GUCEF_PLATFORM == GUCEF_PLATFORM_ANDROID ) )
  #define _GNU_SOURCE
#endif

#include <assert.h>
#ifdef __APPLE__
#include <stdlib.h>
#else
#include <malloc.h>
#endif
#include <string.h>

#include "gucefMT_dvmtoswrap.h"         /* the function prototypes */

#if ( GUCEF_PLATFORM == GUCEF_PLATFORM_MSWIN )

  #include <Mmsystem.h>  /* needed for timeBeginPeriod() etc */
  #include <processthreadsapi.h>

  #ifndef GUCEF_MT_MSWINUTILS_H
  #include "gucefMT_mswinutils.h"
  #define GUCEF_MT_MSWINUTILS_H
  #endif /* GUCEF_MT_MSWINUTILS_H ? */

#elif ( ( GUCEF_PLATFORM == GUCEF_PLATFORM_LINUX ) || ( GUCEF_PLATFORM == GUCEF_PLATFORM_ANDROID ) || ( GUCEF_PLATFORM == GUCEF_PLATFORM_MACOS ) )

  #include <stdio.h>
  #include <stdlib.h>
  #include <unistd.h>
  #include <pthread.h>
  #include <signal.h>
  #include <sys/time.h>
  #include <time.h>
  #include <errno.h>

#elif ( GUCEF_PLATFORM == GUCEF_PLATFORM_WASM_EMSCRIPTEN )

  #include <stdio.h>
  #include <stdlib.h>
  #include <unistd.h>
  #include <pthread.h>
  #include <errno.h>
  #include <emscripten/threading.h>
  #include <emscripten/emscripten.h>
  #include <sys/time.h>
  #include <time.h>

#elif ( ( GUCEF_PLATFORM == GUCEF_PLATFORM_APPLE_MACOS ) || ( GUCEF_PLATFORM == GUCEF_PLATFORM_APPLE_IPHONEOS ) || ( GUCEF_PLATFORM == GUCEF_PLATFORM_APPLE_IPADOS ) || ( GUCEF_PLATFORM == GUCEF_PLATFORM_APPLE_TVOS ) || ( GUCEF_PLATFORM == GUCEF_PLATFORM_APPLE_VISIONOS ) )

  #include <stdint.h>
  #include <pthread.h>

#endif

/*
 *  Compile time check that TThreadId holds every bit of the platform's thread identity (see GetCurrentThreadID()).
 *  A failure here means the bitness detection in gucef_platform.h picked the wrong width for this target.
 */
#if ( GUCEF_PLATFORM == GUCEF_PLATFORM_MSWIN )
typedef char TThreadIdHoldsTheNativeThreadId[ ( sizeof( DWORD ) <= sizeof( TThreadId ) ) ? 1 : -1 ];
/* the thread status is set with InterlockedCompareExchange(), see ThreadMain() */
typedef char TThreadStatusIsSetAsALong[ ( sizeof( TThreadStatus ) == sizeof( LONG ) ) ? 1 : -1 ];
#else
typedef char TThreadIdHoldsTheNativeThreadId[ ( sizeof( pthread_t ) <= sizeof( TThreadId ) ) ? 1 : -1 ];
#endif

/*
 *  Compile time check that TSystemThreadId holds the operating system's thread id (see GetCurrentThreadSystemID())
 */
#if ( GUCEF_PLATFORM == GUCEF_PLATFORM_MSWIN )
typedef char TSystemThreadIdHoldsTheNativeThreadId[ ( sizeof( DWORD ) <= sizeof( TSystemThreadId ) ) ? 1 : -1 ];
#elif ( ( GUCEF_PLATFORM == GUCEF_PLATFORM_LINUX ) || ( GUCEF_PLATFORM == GUCEF_PLATFORM_ANDROID ) || ( GUCEF_PLATFORM == GUCEF_PLATFORM_MACOS ) )
typedef char TSystemThreadIdHoldsTheNativeThreadId[ ( sizeof( pid_t ) <= sizeof( TSystemThreadId ) ) ? 1 : -1 ];
#endif

/*-------------------------------------------------------------------------//
//                                                                         //
//      TYPES                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

#if ( GUCEF_PLATFORM == GUCEF_PLATFORM_MSWIN )

#define THREADENTRY_STARTING    0       /* the thread did not get to ThreadMain() yet */
#define THREADENTRY_BEGUN       1       /* the thread function is called */
#define THREADENTRY_REFUSED     2       /* the thread was killed before it began: it ends without calling the thread function */

#endif

struct SThreadData
{
    #if ( GUCEF_PLATFORM == GUCEF_PLATFORM_MSWIN )

    DWORD threadid;
    HANDLE threadhandle;
    LPTHREAD_START_ROUTINE func;
    void* data;
    /*
     *  handleLock guards 'threadhandle', 'threadid' and 'started': the handle is closed once the thread has ended and
     *  a closed handle is not valid, its value can be given to something else. Who uses the handle for longer than it
     *  holds handleLock uses a duplicate of it, see ThreadHandleDuplicate().
     *  A thread never takes the handleLock of its own thread data: a thread that is terminated while it holds a lock
     *  leaves it locked. It does take the handleLock of another thread data when it uses that, in ThreadWait() for
     *  example: terminating a thread that uses another thread data can leave that thread data locked, see ThreadKill().
     */
    CRITICAL_SECTION handleLock;
    int started;                    /* set once the thread data has a thread: a thread whose handle was closed did run and has ended */
    /*
     *  How far the thread is with what it runs, one of the THREADENTRY_ values, set with InterlockedCompareExchange().
     *  ThreadCreate() returns while the operating system still has the thread to itself, to tell every library that a
     *  thread starts. Whoever is first, the thread that begins or ThreadKill(), decides whether it runs anything.
     */
    volatile LONG entry;

    #elif ( ( GUCEF_PLATFORM == GUCEF_PLATFORM_LINUX ) || ( GUCEF_PLATFORM == GUCEF_PLATFORM_ANDROID ) || ( GUCEF_PLATFORM == GUCEF_PLATFORM_MACOS ) || ( GUCEF_PLATFORM == GUCEF_PLATFORM_WASM_EMSCRIPTEN ) )

    pthread_t thread;
    pthread_attr_t attr;
    TThreadFunc func;
    void* data;
    TSystemThreadId threadId;       /* what ThreadID() gives: it stays after the thread ended */
    pthread_cond_t exitSignal;
    pthread_mutex_t startMutex;     /* guards 'started', the hand shake between ThreadCreate() and the new thread */
    pthread_cond_t startSignal;
    int started;                    /* set by the new thread once threadId and threadStatus are valid */
    /*
     *  startMutex guards every member below it and 'thread', 'threadId' and 'threadStatus': the thread, those that wait
     *  for it, those that end it and those that ask about it can all be different threads.
     *
     *  'finished' is set by the thread itself once the thread function ended or the thread was cancelled.
     *  The thread cannot be reaped before this is set: who holds startMutex and finds 'started' set and this not set
     *  can use 'thread' for as long as it holds startMutex. It is also what a wait for the thread waits for, with
     *  exitSignal: pthread_timedjoin_np() is not available on every platform.
     */
    int finished;
    int joining;                    /* set while a thread is in pthread_join() for 'thread': a thread is joined once, whoever waits for it */
    /*
     *  Who still uses the thread data: its owner, until ThreadDataCleanup(), and every thread that was created with it,
     *  until the end of ThreadMain(). A thread that ThreadKill() gave up on can end after ThreadDataCleanup():
     *  the last one to let go of the thread data frees it, see ThreadDataRelease().
     */
    int users;
    /*
     *  Counts the threads the thread data was given, set by ThreadCreate(): the thread data can get a next thread
     *  while a wait for its thread has released startMutex. Who waits takes this before the wait and finds out with
     *  it afterwards whether 'thread' and 'finished' are still those of the thread it waited for.
     */
    unsigned int generation;
    unsigned int letGoGeneration;   /* the generation of the last thread that was given up on while it ran: that one can still run */

    #endif

    UInt32 returnValue;
    TThreadStatus threadStatus;
};
typedef struct SThreadData TThreadData;

/*-------------------------------------------------------------------------//
//                                                                         //
//      GLOBAL VARS                                                        //
//                                                                         //
//-------------------------------------------------------------------------*/

/*
 *      needed for PrecisionDelay() and PrecisionTickCount()
 *      Initialized in PrecisionTimerInit()
 */
#if ( GUCEF_PLATFORM == GUCEF_PLATFORM_MSWIN )
static LARGE_INTEGER highPerfTimerFrequency = { 0 };
static double highPerfTimerFrequencyTicksPerMs = 0;
#endif

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

void
ThreadDelay( UInt32 delay )
{
    GUCEF_BEGIN;
    #if ( GUCEF_PLATFORM == GUCEF_PLATFORM_MSWIN )
    Sleep( delay );
    #elif ( ( GUCEF_PLATFORM == GUCEF_PLATFORM_LINUX ) || ( GUCEF_PLATFORM == GUCEF_PLATFORM_ANDROID ) || ( GUCEF_PLATFORM == GUCEF_PLATFORM_MACOS ) )
    /* note that sleep() takes seconds while delay is in milliseconds */
    struct timespec remaining;
    remaining.tv_sec = (time_t) ( delay / 1000 );
    remaining.tv_nsec = (long) ( ( delay % 1000 ) * 1000000 );
    while ( 0 != nanosleep( &remaining, &remaining ) && EINTR == errno ) {}
    #elif ( GUCEF_PLATFORM == GUCEF_PLATFORM_WASM_EMSCRIPTEN )
    usleep( delay * 1000 ); // usleep expects microseconds
    #endif
    GUCEF_END;
}

/*--------------------------------------------------------------------------*/

#if ( GUCEF_PLATFORM == GUCEF_PLATFORM_MSWIN )

static UInt32 GUCEF_CALLSPEC_STD_PREFIX
ThreadMain( void* tdvptr ) GUCEF_CALLSPEC_STD_SUFFIX
{
    if ( GUCEF_NULL == tdvptr )
        return 0;

    GUCEF_BEGIN;
    {
        /* the status is THREADSTATUS_RUNNING already: ThreadCreate() sets it before the thread runs */
        TThreadData* td = (TThreadData*) tdvptr;
        UInt32 returnValue = 0;
        if ( THREADENTRY_STARTING != InterlockedCompareExchange( &td->entry, THREADENTRY_BEGUN, THREADENTRY_STARTING ) )
        {
            /* killed before it got here: it ends by itself, and this was the last use it has for the thread data */
            GUCEF_END;
            return 0;
        }
        returnValue = (UInt32) td->func( td->data );
        td->returnValue = returnValue;
        /*
         *  A thread that ended is not reported as running. One that ThreadKill() terminated does not get here.
         *  Set without handleLock, see SThreadData, and only when ThreadKill() did not set the status in the mean time.
         */
        InterlockedCompareExchange( (LONG volatile*) &td->threadStatus, (LONG) THREADSTATUS_FINISHED, (LONG) THREADSTATUS_RUNNING );
        GUCEF_END;
        return returnValue;
    }
}

#elif ( ( GUCEF_PLATFORM == GUCEF_PLATFORM_LINUX ) || ( GUCEF_PLATFORM == GUCEF_PLATFORM_ANDROID ) || ( GUCEF_PLATFORM == GUCEF_PLATFORM_MACOS ) || ( GUCEF_PLATFORM == GUCEF_PLATFORM_WASM_EMSCRIPTEN ) )

/**
 *  Lets go of the thread data for one of its users, see SThreadData: the last one frees it.
 */
static void
ThreadDataRelease( struct SThreadData* td )
{
    int users = 0;
    pthread_mutex_lock( &td->startMutex );
    users = --td->users;
    pthread_mutex_unlock( &td->startMutex );

    if ( 0 == users )
    {
        pthread_cond_destroy( &td->exitSignal );
        pthread_cond_destroy( &td->startSignal );
        pthread_mutex_destroy( &td->startMutex );
        free( td );
    }
}

/*--------------------------------------------------------------------------*/

/**
 *  Runs on the thread when its thread function ended and when the thread is cancelled:
 *  a ThreadWait() or ThreadKill() waits for what is set here. It is the last use the thread has for the thread data.
 */
static void
ThreadFinishedHandler( void* tdvptr )
{
    TThreadData* td = (TThreadData*) tdvptr;
    pthread_mutex_lock( &td->startMutex );
    /* a thread that ThreadKill() gave up on is not the thread of the thread data, which can have a next thread by then */
    if ( 0 != td->thread && 0 != pthread_equal( td->thread, pthread_self() ) )
    {
        td->finished = 1;
        if ( THREADSTATUS_RUNNING == td->threadStatus )
            td->threadStatus = THREADSTATUS_FINISHED;
        pthread_cond_broadcast( &td->exitSignal );
    }
    pthread_mutex_unlock( &td->startMutex );
    ThreadDataRelease( td );
}

/*--------------------------------------------------------------------------*/

void*
ThreadMain( void* tdvptr )
{
    if ( GUCEF_NULL == tdvptr )
        return GUCEF_NULL;

    GUCEF_BEGIN;
    TThreadData* td = (TThreadData*) tdvptr;
    TThreadFunc func = GUCEF_NULL;
    void* data = GUCEF_NULL;
    UInt32 returnValue = 0;

    /*
     *  Publish the thread id and status to the thread that is in ThreadCreate(): it waits for this before it returns,
     *  so ThreadID() is valid for every caller from the moment ThreadCreate() has returned, without a data race.
     */
    pthread_mutex_lock( &td->startMutex );
    #if ( GUCEF_PLATFORM == GUCEF_PLATFORM_WASM_EMSCRIPTEN )
    if ( 0 == td->thread || 0 == pthread_equal( td->thread, pthread_self() ) )
    {
        /*
         *  ThreadCreate() did not wait for this thread, see there, and the thread was let go of before it got here.
         *  What it was to run is not known anymore, the thread data can have a next thread: it ends as a thread
         *  that was ended before it ran anything.
         */
        pthread_mutex_unlock( &td->startMutex );
        ThreadDataRelease( td );
        GUCEF_END;
        return GUCEF_NULL;
    }
    #endif
    /* what this thread runs: the thread data can be given a next thread as soon as ThreadKill() gave up on this one */
    func = td->func;
    data = td->data;
    td->threadStatus = THREADSTATUS_RUNNING;
    #if ( GUCEF_PLATFORM == GUCEF_PLATFORM_MACOS )
    /* the same Mach thread port name that GetCurrentThreadSystemID() gives: Darwin has no gettid() */
    td->threadId = (TSystemThreadId) pthread_mach_thread_np( pthread_self() );
    #elif ( GUCEF_PLATFORM == GUCEF_PLATFORM_WASM_EMSCRIPTEN )
    /* the pthread handle, as GetCurrentThreadSystemID() gives it: Emscripten has no other id for a thread */
    td->threadId = (TSystemThreadId) (uintptr_t) pthread_self();
    #else
    td->threadId = gettid();
    #endif
    td->started = 1;
    pthread_cond_signal( &td->startSignal );
    pthread_mutex_unlock( &td->startMutex );

    /* the handler also runs when the thread is cancelled, which a ThreadWait() or ThreadKill() must be able to see */
    pthread_cleanup_push( &ThreadFinishedHandler, td );
    returnValue = func( data );
    pthread_mutex_lock( &td->startMutex );
    /* as in ThreadFinishedHandler(): a thread that ThreadKill() gave up on has nothing to say about the thread data */
    if ( 0 != td->thread && 0 != pthread_equal( td->thread, pthread_self() ) )
        td->returnValue = returnValue;
    pthread_mutex_unlock( &td->startMutex );
    pthread_cleanup_pop( 1 );
    GUCEF_END;
    return GUCEF_NULL;
}

#endif

/*--------------------------------------------------------------------------*/

struct SThreadData*
ThreadDataReserve( void )
{
    #if ( GUCEF_PLATFORM == GUCEF_PLATFORM_MSWIN )

    TThreadData* td = malloc( sizeof( TThreadData ) );
    if ( GUCEF_NULL != td )
    {
        memset( td, 0, sizeof(TThreadData) );
        InitializeCriticalSection( &td->handleLock );
        td->threadStatus = THREADSTATUS_UNDEFINED;
    }
    return td;

    #elif ( ( GUCEF_PLATFORM == GUCEF_PLATFORM_LINUX ) || ( GUCEF_PLATFORM == GUCEF_PLATFORM_ANDROID ) || ( GUCEF_PLATFORM == GUCEF_PLATFORM_MACOS ) || ( GUCEF_PLATFORM == GUCEF_PLATFORM_WASM_EMSCRIPTEN ) )

    TThreadData* td = malloc( sizeof( TThreadData ) );
    if ( GUCEF_NULL != td )
    {
        memset( td, 0, sizeof(TThreadData) );
        pthread_cond_init( &td->exitSignal, GUCEF_NULL );
        pthread_mutex_init( &td->startMutex, GUCEF_NULL );
        pthread_cond_init( &td->startSignal, GUCEF_NULL );
        td->threadStatus = THREADSTATUS_UNDEFINED;
        td->users = 1;
    }
    return td;

    #else

    #error unsupported target platform
    return GUCEF_NULL;

    #endif
}

/*--------------------------------------------------------------------------*/

#if ( GUCEF_PLATFORM == GUCEF_PLATFORM_MSWIN )

/**
 *  Gives a handle of its own for the thread of the thread data, which stays valid whoever closes the handle of the
 *  thread data in the mean time: to wait for the thread or to do something with it without handleLock held.
 *  The caller closes it.
 *
 *  @return NULL when the thread data has no thread, or no thread whose handle is still open
 */
static HANDLE
ThreadHandleDuplicate( struct SThreadData* td )
{
    HANDLE duplicate = NULL;
    EnterCriticalSection( &td->handleLock );
    if ( NULL != td->threadhandle )
    {
        if ( 0 == DuplicateHandle( GetCurrentProcess(), td->threadhandle, GetCurrentProcess(), &duplicate, 0, FALSE, DUPLICATE_SAME_ACCESS ) )
            duplicate = NULL;
    }
    LeaveCriticalSection( &td->handleLock );
    return duplicate;
}

/*--------------------------------------------------------------------------*/

/**
 *  Closes, with handleLock held, the handle of the thread data: every close of it goes through here, once per handle.
 */
static void
ThreadHandleClose( struct SThreadData* td )
{
    if ( NULL != td->threadhandle )
    {
        CloseHandle( td->threadhandle );
        td->threadhandle = NULL;
    }
}

#endif

/*--------------------------------------------------------------------------*/

void
ThreadDataCleanup( struct SThreadData* td )
{
    if ( GUCEF_NULL != td )
    {
        ThreadKill( td );

        #if ( GUCEF_PLATFORM == GUCEF_PLATFORM_MSWIN )

        int inUse = 0;
        EnterCriticalSection( &td->handleLock );
        if ( NULL != td->threadhandle && THREADENTRY_REFUSED == td->entry )
        {
            /*
             *  Killed before it began, and the operating system did not let it get to its end yet, which happens when
             *  the calling thread is what it waits for. It still has to read that it may not begin: the memory stays.
             */
            inUse = WAIT_OBJECT_0 != WaitForSingleObject( td->threadhandle, 0 );
        }
        ThreadHandleClose( td );
        LeaveCriticalSection( &td->handleLock );
        if ( 0 == inUse )
        {
            DeleteCriticalSection( &td->handleLock );
            free( td );
        }

        #else

        /* a thread that ThreadKill() gave up on still uses the thread data when it ends: it is freed when that thread let go of it too */
        ThreadDataRelease( td );

        #endif
    }
}

/*--------------------------------------------------------------------------*/

#if ( ( GUCEF_PLATFORM == GUCEF_PLATFORM_LINUX ) || ( GUCEF_PLATFORM == GUCEF_PLATFORM_ANDROID ) || ( GUCEF_PLATFORM == GUCEF_PLATFORM_MACOS ) || ( GUCEF_PLATFORM == GUCEF_PLATFORM_WASM_EMSCRIPTEN ) )

/**
 *  Releases startMutex when the calling thread is cancelled while it waits with startMutex held:
 *  a wait on a condition is a cancellation point and it gives the mutex back to the thread before the thread ends.
 */
static void
ThreadStartMutexUnlockHandler( void* startMutex )
{
    pthread_mutex_unlock( (pthread_mutex_t*) startMutex );
}

/*--------------------------------------------------------------------------*/

/**
 *  Waits, with startMutex held, until the thread of the thread data has finished or the thread data has no thread
 *  left (it was reaped or given up on by another thread). Not every platform has pthread_timedjoin_np(): this waits
 *  on the finished flag that the thread sets on its way out. A negative timeout waits indefinitely.
 *
 *  The wait releases startMutex, in which the thread data can get a next thread, which only happens once the thread
 *  that is waited for has finished or was given up on: 'generation' is the generation of the thread to wait for,
 *  taken before startMutex was released, and the wait is over when the thread data has another one. 'thread' and
 *  'finished' are not those of the thread that was waited for then: compare the generation before using them.
 *
 *  @return 0 when there is no thread left to wait for (pthread_join() will then not block for long), ETIMEDOUT when it is still running
 */
static int
ThreadWaitUntilFinished( struct SThreadData* td  ,
                         Int32 timeoutInMs       ,
                         unsigned int generation )
{
    int errorCode = 0;
    struct timespec ts;

    if ( timeoutInMs < 0 )
    {
        while ( generation == td->generation && 0 == td->finished && 0 != td->thread )
            pthread_cond_wait( &td->exitSignal, &td->startMutex );
    }
    else
    {
        clock_gettime( CLOCK_REALTIME, &ts );
        ts.tv_sec += timeoutInMs / 1000;
        ts.tv_nsec += 1000000 * ( timeoutInMs % 1000 );
        if ( ts.tv_nsec >= 1000000000L )
        {
            ts.tv_sec += 1;
            ts.tv_nsec %= 1000000000L;
        }
        while ( generation == td->generation && 0 == td->finished && 0 != td->thread && 0 == errorCode )
            errorCode = pthread_cond_timedwait( &td->exitSignal, &td->startMutex, &ts );
    }
    if ( generation != td->generation || 0 != td->finished || 0 == td->thread )
        errorCode = 0;
    return errorCode;
}

/*--------------------------------------------------------------------------*/

/**
 *  Joins, with startMutex held, the thread of the thread data when it has finished. A thread can be joined once and
 *  its handle is not valid after that: of the threads that get here one joins, the others wait for that.
 *  startMutex is released during the join: the thread still runs what a thread runs when it exits.
 *
 *  'generation' is the generation of the thread to reap, see ThreadWaitUntilFinished(): a next thread of the thread
 *  data is left alone, it is not the thread the caller has seen the end of. Nor is a thread joined that has not
 *  finished: that join has no limit. The thread data gets no next thread during the join, see ThreadCreate().
 */
static void
ThreadReap( struct SThreadData* td  ,
            unsigned int generation )
{
    while ( generation == td->generation && 0 != td->joining )
        pthread_cond_wait( &td->exitSignal, &td->startMutex );

    if ( generation == td->generation && 0 != td->thread && 0 != td->finished )
    {
        pthread_t thread = td->thread;
        #if ( GUCEF_PLATFORM != GUCEF_PLATFORM_ANDROID )
        /* the join is a cancellation point and it is short: the calling thread is not cancelled half way through it */
        int cancelState = PTHREAD_CANCEL_ENABLE;
        pthread_setcancelstate( PTHREAD_CANCEL_DISABLE, &cancelState );
        #endif
        td->joining = 1;
        pthread_mutex_unlock( &td->startMutex );
        pthread_join( thread, GUCEF_NULL );
        pthread_mutex_lock( &td->startMutex );
        #if ( GUCEF_PLATFORM != GUCEF_PLATFORM_ANDROID )
        pthread_setcancelstate( cancelState, GUCEF_NULL );
        #endif
        td->thread = 0;
        td->joining = 0;
        pthread_cond_broadcast( &td->exitSignal );
    }
}

#endif

/*--------------------------------------------------------------------------*/

UInt32
ThreadCreate( struct SThreadData* td ,
              TThreadFunc func       ,
              void* data             )
{
    if ( GUCEF_NULL == td )
        return 0;

    #if ( GUCEF_PLATFORM == GUCEF_PLATFORM_MSWIN )

    UInt32 created = 0;

    EnterCriticalSection( &td->handleLock );

    /*
     *  Thread data holds one thread at a time and one handle. A previous thread that was not waited for can still
     *  run, where it uses the thread data: this waits until that thread has ended and closes its handle.
     *  Not when it is that previous thread itself that asks, which cannot wait for its own end: that fails.
     */
    while ( NULL != td->threadhandle )
    {
        HANDLE previousThread = NULL;
        if ( WAIT_OBJECT_0 == WaitForSingleObject( td->threadhandle, 0 ) )
        {
            ThreadHandleClose( td );
            break;
        }
        if ( GetCurrentThreadId() == td->threadid ||
             0 == DuplicateHandle( GetCurrentProcess(), td->threadhandle, GetCurrentProcess(), &previousThread, 0, FALSE, DUPLICATE_SAME_ACCESS ) )
        {
            LeaveCriticalSection( &td->handleLock );
            return 0;
        }

        /* others can end it, wait for it and close its handle in the mean time */
        LeaveCriticalSection( &td->handleLock );
        WaitForSingleObject( previousThread, INFINITE );
        CloseHandle( previousThread );
        EnterCriticalSection( &td->handleLock );
    }

    td->threadid = 0;
    td->started = 0;
    td->entry = THREADENTRY_STARTING;
    td->returnValue = 0;
    td->threadStatus = THREADSTATUS_CREATION_FAILED;
    td->func = (LPTHREAD_START_ROUTINE)func;
    td->data = data;
    td->threadhandle = CreateThread( NULL                                ,  /* Security Descriptor */
                                     0                                   ,  /* initial stack size */
                                     (LPTHREAD_START_ROUTINE) ThreadMain ,  /* thread function */
                                     (LPVOID) td                         ,  /* thread argument */
                                     CREATE_SUSPENDED                    ,  /* creation option: the thread id and the status are stored before the thread runs */
                                     &td->threadid                       ); /* thread identifier */
    if ( NULL != td->threadhandle )
    {
        /* the thread itself only has to report its end, see ThreadMain() */
        td->threadStatus = THREADSTATUS_RUNNING;
        if ( (DWORD) -1 != ResumeThread( td->threadhandle ) )
        {
            td->started = 1;
            created = 1;
        }
        else
        {
            TerminateThread( td->threadhandle, 1 );
            ThreadHandleClose( td );
            td->threadStatus = THREADSTATUS_CREATION_FAILED;
        }
    }

    LeaveCriticalSection( &td->handleLock );
    return created;

    #elif ( ( GUCEF_PLATFORM == GUCEF_PLATFORM_LINUX ) || ( GUCEF_PLATFORM == GUCEF_PLATFORM_ANDROID ) || ( GUCEF_PLATFORM == GUCEF_PLATFORM_MACOS ) || ( GUCEF_PLATFORM == GUCEF_PLATFORM_WASM_EMSCRIPTEN ) )

    UInt32 created = 0;

    pthread_mutex_lock( &td->startMutex );
    pthread_cleanup_push( &ThreadStartMutexUnlockHandler, &td->startMutex );

    /*
     *  Thread data holds one thread at a time. A previous thread that was not waited for can still be on its way out
     *  of ThreadMain(), where it uses the thread data, and it has to be reaped or it stays around for the life of
     *  the process: this waits until that thread has finished and lets go of it.
     *  Not when it is that previous thread itself that asks, which cannot wait for its own end: that fails.
     */
    if ( 0 == td->thread || 0 == pthread_equal( td->thread, pthread_self() ) )
    {
        #if ( GUCEF_PLATFORM == GUCEF_PLATFORM_WASM_EMSCRIPTEN )
        /*
         *  The main browser thread cannot wait for another thread to get somewhere: a thread beyond those of the
         *  thread pool only starts once the main browser thread is back in its event loop, and a previous thread
         *  that did not start yet does not end. A previous thread that has not finished is let go of there and
         *  the new thread is not waited for, see below.
         */
        const int creatorCannotWait = emscripten_is_main_browser_thread();
        if ( 0 != creatorCannotWait && 0 != td->thread && 0 == td->finished )
        {
            pthread_detach( td->thread );
            td->thread = 0;
            td->letGoGeneration = td->generation;
            pthread_cond_broadcast( &td->exitSignal );
        }
        #endif

        /*
         *  Every wait releases startMutex, in which another thread can give the thread data a next thread:
         *  this goes on when the thread data has no thread that runs and no thread that is being joined.
         */
        do
        {
            ThreadWaitUntilFinished( td, -1, td->generation );
            while ( 0 != td->joining )
                pthread_cond_wait( &td->exitSignal, &td->startMutex );
        }
        while ( 0 != td->thread && 0 == td->finished );

        if ( 0 != td->thread )
        {
            /* it has finished and nobody joins it: detached it is cleaned up once it is gone, without a wait for that */
            pthread_detach( td->thread );
            td->thread = 0;
        }

        /* from here on the thread data is that of a next thread: those that waited for the previous one find out with this */
        ++td->generation;
        pthread_cond_broadcast( &td->exitSignal );

        td->threadId = 0;
        td->started = 0;
        td->finished = 0;
        td->returnValue = 0;
        td->threadStatus = THREADSTATUS_CREATION_FAILED;
        td->data = data;
        td->func = func;

        if ( 0 == pthread_attr_init( &td->attr ) )
        {
            /*
             *  The new thread waits for startMutex first thing: it runs on once this thread waits for it below.
             *  It is a user of the thread data until the end of ThreadMain().
             */
            int retVal = 0;
            ++td->users;
            retVal = pthread_create( &td->thread ,
                                     &td->attr   ,
                                     &ThreadMain ,
                                     (void*) td  );
            pthread_attr_destroy( &td->attr );
            if ( 0 == retVal )
            {
                /*
                 *  Wait until the new thread has published its thread id and status, so that they can be used
                 *  right away by whoever has the thread data, from any thread, without a data race.
                 *  The new thread does this before it runs the thread function so this cannot depend on anything the caller holds.
                 */
                td->threadStatus = THREADSTATUS_UNDEFINED;
                #if ( GUCEF_PLATFORM == GUCEF_PLATFORM_WASM_EMSCRIPTEN )
                if ( 0 != creatorCannotWait )
                {
                    /* what the new thread publishes in ThreadMain(), which it can only get to after this thread returned to its event loop */
                    td->threadId = (TSystemThreadId) (uintptr_t) td->thread;
                    td->threadStatus = THREADSTATUS_RUNNING;
                    td->started = 1;
                }
                #endif
                while ( 0 == td->started )
                    pthread_cond_wait( &td->startSignal, &td->startMutex );
                created = 1;
            }
            else
            {
                --td->users;
                td->thread = 0;
                pthread_cond_broadcast( &td->exitSignal );
            }
        }
    }

    pthread_cleanup_pop( 1 );
    return created;

    #else

    #error unsupported target platform
    return 0;

    #endif
}

/*--------------------------------------------------------------------------*/

TSystemThreadId
ThreadID( struct SThreadData* td )
{
    if ( GUCEF_NULL == td )
        return 0;

    #if ( GUCEF_PLATFORM == GUCEF_PLATFORM_MSWIN )
    return (TSystemThreadId) td->threadid;
    #elif ( ( GUCEF_PLATFORM == GUCEF_PLATFORM_LINUX ) || ( GUCEF_PLATFORM == GUCEF_PLATFORM_ANDROID ) || ( GUCEF_PLATFORM == GUCEF_PLATFORM_MACOS ) || ( GUCEF_PLATFORM == GUCEF_PLATFORM_WASM_EMSCRIPTEN ) )
    /* the id of the last thread: it is not cleared when that thread ends, it is what thread listings and log lines name it by */
    TSystemThreadId systemThreadId = 0;
    pthread_mutex_lock( &td->startMutex );
      #if GUCEF_SYSTEM_THREAD_ID_IS_THREAD_ID && ( GUCEF_PLATFORM != GUCEF_PLATFORM_WASM_EMSCRIPTEN )
    /* forced to be the identity, as GetCurrentThreadSystemID() gives it then, see ThreadIdentity() */
    systemThreadId = (TSystemThreadId) (uintptr_t) td->thread;
      #else
    systemThreadId = (TSystemThreadId) td->threadId;
      #endif
    pthread_mutex_unlock( &td->startMutex );
    return systemThreadId;
    #else
    #error unsupported target platform
    #endif
}

/*--------------------------------------------------------------------------*/

TThreadId
ThreadIdentity( struct SThreadData* td )
{
    if ( GUCEF_NULL == td )
        return 0;

    #if ( GUCEF_PLATFORM == GUCEF_PLATFORM_MSWIN )
    return (TThreadId) td->threadid;
    #elif ( ( GUCEF_PLATFORM == GUCEF_PLATFORM_LINUX ) || ( GUCEF_PLATFORM == GUCEF_PLATFORM_ANDROID ) || ( GUCEF_PLATFORM == GUCEF_PLATFORM_MACOS ) || ( GUCEF_PLATFORM == GUCEF_PLATFORM_WASM_EMSCRIPTEN ) )
    /*
     *  The pthread_t that pthread_create() gave the creating thread: what pthread_self() gives on the new thread.
     *  0 once the thread was reaped: the value can be given to a next thread after that.
     */
    TThreadId threadIdentity = 0;
    pthread_mutex_lock( &td->startMutex );
    threadIdentity = (TThreadId) (uintptr_t) td->thread;
    pthread_mutex_unlock( &td->startMutex );
    return threadIdentity;
    #else
    #error unsupported target platform
    #endif
}

/*--------------------------------------------------------------------------*/

TThreadStatus
ThreadStatus( struct SThreadData* td )
{
    if ( GUCEF_NULL == td )
        return THREADSTATUS_UNDEFINED;

    #if ( ( GUCEF_PLATFORM == GUCEF_PLATFORM_LINUX ) || ( GUCEF_PLATFORM == GUCEF_PLATFORM_ANDROID ) || ( GUCEF_PLATFORM == GUCEF_PLATFORM_MACOS ) || ( GUCEF_PLATFORM == GUCEF_PLATFORM_WASM_EMSCRIPTEN ) )
    TThreadStatus threadStatus = THREADSTATUS_UNDEFINED;
    pthread_mutex_lock( &td->startMutex );
    threadStatus = td->threadStatus;
    pthread_mutex_unlock( &td->startMutex );
    return threadStatus;
    #else
    return td->threadStatus;
    #endif
}

/*--------------------------------------------------------------------------*/

UInt32
ThreadSuspend( struct SThreadData* td )
{
    if ( GUCEF_NULL == td )
        return 0;

    #if ( GUCEF_PLATFORM == GUCEF_PLATFORM_MSWIN )

    UInt32 suspended = 0;
    HANDLE thread = NULL;
    int isCallingThread = 0;

    EnterCriticalSection( &td->handleLock );
    isCallingThread = ( NULL != td->threadhandle && GetCurrentThreadId() == td->threadid );
    LeaveCriticalSection( &td->handleLock );

    /* a thread that suspends itself can be ended while it is suspended: its pseudo handle is not something to close after */
    if ( 0 != isCallingThread )
        return ( (DWORD) -1 != SuspendThread( GetCurrentThread() ) );

    thread = ThreadHandleDuplicate( td );
    if ( NULL != thread )
    {
        suspended = ( (DWORD) -1 != SuspendThread( thread ) );
        CloseHandle( thread );
    }
    return suspended;

    #elif ( ( GUCEF_PLATFORM == GUCEF_PLATFORM_LINUX ) || ( GUCEF_PLATFORM == GUCEF_PLATFORM_ANDROID ) || ( GUCEF_PLATFORM == GUCEF_PLATFORM_MACOS ) )

    /* TODO: Implement with signals */
    return 0;

    #elif ( GUCEF_PLATFORM == GUCEF_PLATFORM_WASM_EMSCRIPTEN )

    /* Thread suspension is not directly supported in Emscripten/pthreads */
    return 0;

    #else

    #error unsupported target platform
    return 0;

    #endif
}

/*--------------------------------------------------------------------------*/

UInt32
ThreadResume( struct SThreadData* td )
{
    if ( GUCEF_NULL == td )
        return 0;

    #if ( GUCEF_PLATFORM == GUCEF_PLATFORM_MSWIN )

    UInt32 resumed = 0;
    HANDLE thread = ThreadHandleDuplicate( td );
    if ( NULL != thread )
    {
        resumed = ( (DWORD) -1 != ResumeThread( thread ) );
        CloseHandle( thread );
    }
    return resumed;

    #elif ( ( GUCEF_PLATFORM == GUCEF_PLATFORM_LINUX ) || ( GUCEF_PLATFORM == GUCEF_PLATFORM_ANDROID ) || ( GUCEF_PLATFORM == GUCEF_PLATFORM_MACOS ) )

    /* TODO: Implement with signals */
    return 0;

    #elif ( GUCEF_PLATFORM == GUCEF_PLATFORM_WASM_EMSCRIPTEN )

    /* Thread resumption is not directly supported in Emscripten/pthreads */
    return 0;

    #else

    #error unsupported target platform
    return 0;

    #endif
}

/*--------------------------------------------------------------------------*/

#if ( GUCEF_PLATFORM == GUCEF_PLATFORM_MSWIN )

/**
 *  Whether the thread function of the thread has returned: the thread is on its way out of the operating system, with
 *  nothing left to do for the thread data.
 */
static int
ThreadFunctionHasEnded( struct SThreadData* td )
{
    return (LONG) THREADSTATUS_FINISHED == InterlockedCompareExchange( (LONG volatile*) &td->threadStatus, (LONG) THREADSTATUS_FINISHED, (LONG) THREADSTATUS_FINISHED );
}

/*--------------------------------------------------------------------------*/

/**
 *  Undoes every suspension of the thread, also those of before a ThreadKill(), so that it can come to its end
 */
static void
ThreadResumeFully( struct SThreadData* td )
{
    DWORD suspendCount = 0;
    do
    {
        suspendCount = ResumeThread( td->threadhandle );
    }
    while ( suspendCount > 1 && (DWORD) -1 != suspendCount );
}

/*--------------------------------------------------------------------------*/

/**
 *  Suspends the thread and returns once it does not run anymore, so that what is asked about it next stays true.
 *  Between this and the next step nothing can be done that takes a lock the thread can hold, such as that of the heap.
 */
static int
ThreadSuspendAndWait( struct SThreadData* td )
{
    CONTEXT context;
    if ( (DWORD) -1 == SuspendThread( td->threadhandle ) )
        return 0;

    /* SuspendThread() only asks for it, the context of a thread can be had once it is suspended */
    memset( &context, 0, sizeof( context ) );
    context.ContextFlags = CONTEXT_CONTROL;
    GetThreadContext( td->threadhandle, &context );
    return 1;
}

#endif

/*--------------------------------------------------------------------------*/

UInt32
ThreadKill( struct SThreadData* td )
{
    #if ( GUCEF_PLATFORM == GUCEF_PLATFORM_MSWIN )

    UInt32 ended = 0;
    if ( GUCEF_NULL == td )
        return 0;

    EnterCriticalSection( &td->handleLock );
    if ( NULL != td->threadhandle )
    {
        if ( WAIT_OBJECT_0 == WaitForSingleObject( td->threadhandle, 0 ) )
        {
            /* it has ended already: all that is left of it is its handle */
            ThreadHandleClose( td );
        }
        else
        if ( GetCurrentThreadId() == td->threadid )
        {
            if ( 0 != ThreadFunctionHasEnded( td ) )
            {
                /* it is ending already, this is called by what runs at the end of a thread */
                LeaveCriticalSection( &td->handleLock );
                return 0;
            }

            /*
             *  The calling thread ends itself, which does not return: without handleLock, which would stay locked.
             *  Its handle is closed by the next ThreadCreate() or by ThreadDataCleanup().
             */
            td->threadStatus = THREADSTATUS_KILLED;
            LeaveCriticalSection( &td->handleLock );
            TerminateThread( GetCurrentThread(), 1 );
            return 0;
        }
        else
        if ( THREADENTRY_BEGUN != InterlockedCompareExchange( &td->entry, THREADENTRY_REFUSED, THREADENTRY_STARTING ) )
        {
            /*
             *  The operating system is still starting the thread, for which it holds the loader lock as it does at the
             *  end of a thread, see below. It does not call the thread function anymore and ends by itself.
             */
            InterlockedCompareExchange( (LONG volatile*) &td->threadStatus, (LONG) THREADSTATUS_KILLED, (LONG) THREADSTATUS_RUNNING );
            ThreadResumeFully( td );
            if ( WAIT_OBJECT_0 == WaitForSingleObject( td->threadhandle, 5000 ) )
            {
                ThreadHandleClose( td );
                ended = 1;
            }
        }
        else
        if ( 0 != ThreadSuspendAndWait( td ) && 0 != ThreadFunctionHasEnded( td ) )
        {
            /*
             *  The operating system is taking the thread down. For a part of that the thread holds the loader lock of
             *  the process, to tell every library that a thread ends. Terminated there it leaves that lock locked for
             *  good: from then on no library can be loaded, no thread can start or end and the process cannot exit.
             *  It is not in the way of anybody and ends by itself: it only is waited for.
             */
            ThreadResumeFully( td );
            if ( WAIT_OBJECT_0 == WaitForSingleObject( td->threadhandle, 5000 ) )
                ThreadHandleClose( td );
        }
        else
        if ( 0 != TerminateThread( td->threadhandle, 1 ) )
        {
            /*
             *  The thread is terminated asynchronously: it has ended once its handle is signaled, which is waited for
             *  with handleLock held: the thread never takes that of its own thread data, see SThreadData.
             *  The status stays THREADSTATUS_FINISHED for a thread that came to its end by itself just before.
             */
            const DWORD waitResult = WaitForSingleObject( td->threadhandle, 5000 );
            InterlockedCompareExchange( (LONG volatile*) &td->threadStatus, (LONG) THREADSTATUS_KILLED, (LONG) THREADSTATUS_RUNNING );
            if ( WAIT_OBJECT_0 == waitResult )
            {
                ThreadHandleClose( td );
                ended = 1;
            }
            /*
             *  else: it has not ended yet. It stays the thread of the thread data, with its handle: a ThreadWait() waits
             *  for its end and a next ThreadCreate() too.
             */
        }
    }
    LeaveCriticalSection( &td->handleLock );
    return ended;

    #elif ( ( GUCEF_PLATFORM == GUCEF_PLATFORM_LINUX ) || ( GUCEF_PLATFORM == GUCEF_PLATFORM_ANDROID ) || ( GUCEF_PLATFORM == GUCEF_PLATFORM_MACOS ) || ( GUCEF_PLATFORM == GUCEF_PLATFORM_WASM_EMSCRIPTEN ) )

    if ( GUCEF_NULL != td )
    {
        /*
         *  Note that a thread handle is not valid once the thread has been joined or, when detached, has ended:
         *  using it after that (with pthread_kill() for instance) is undefined behaviour and crashes with glibc.
         *  As such td->thread is cleared whenever the thread is reaped or given up on.
         */
        UInt32 ended = 0;
        unsigned int generation = 0;

        pthread_mutex_lock( &td->startMutex );
        pthread_cleanup_push( &ThreadStartMutexUnlockHandler, &td->startMutex );
        generation = td->generation;
        if ( 0 != td->thread && 0 == td->finished )
        {
            /* The thread is still running, it cannot end and be reaped while startMutex is held: the handle is valid */
            td->threadStatus = THREADSTATUS_KILLED;

            #if ( ( GUCEF_PLATFORM == GUCEF_PLATFORM_ANDROID ) || ( GUCEF_PLATFORM == GUCEF_PLATFORM_WASM_EMSCRIPTEN ) )

            /* Android has no thread cancellation and a thread is not cancelled on Emscripten: the thread is given up on below */

            #else

            /* cancellation is the closest equivalent to TerminateThread() */
            if ( 0 == pthread_cancel( td->thread ) && 0 == pthread_equal( td->thread, pthread_self() ) )
            {
                /* others can reap it in the mean time, after which the thread data can get a next thread */
                ThreadWaitUntilFinished( td, 5000, generation );
            }

            #endif

            if ( generation != td->generation )
            {
                /*
                 *  The thread data has a next thread, which is not the thread that was ended here: that one is
                 *  left alone. The thread that was ended has finished, unless another thread gave up on it.
                 */
                if ( (int) ( generation - td->letGoGeneration ) > 0 )
                    ended = 1;
            }
            else
            if ( 0 != td->thread && 0 == td->finished )
            {
                /*
                 *  We could not end the thread, or it is the calling thread which ends at its next cancellation point:
                 *  let the system clean it up once it ends. From here on it is not the thread of this thread data,
                 *  which it keeps in use until it ends, see SThreadData.
                 */
                pthread_detach( td->thread );
                td->thread = 0;
                td->letGoGeneration = generation;
                pthread_cond_broadcast( &td->exitSignal );
            }
            else
            if ( 0 != td->finished )
            {
                /* not when it was given up on by another thread that ended it at the same time: it still runs then */
                ended = 1;
            }
        }
        ThreadReap( td, generation );
        pthread_cleanup_pop( 1 );
        return ended;
    }
    return 0;

    #else

    #error unsupported target platform
    return 0;

    #endif
}

/*--------------------------------------------------------------------------*/

UInt32
ThreadWait( struct SThreadData* td ,
            Int32 timeoutInMs      )
{
    #if ( GUCEF_PLATFORM == GUCEF_PLATFORM_MSWIN )
    UInt32 waitResult = GUCEF_THREAD_WAIT_FAILED;
    HANDLE thread = NULL;
    DWORD threadId = 0;
    if ( GUCEF_NULL == td )
        return GUCEF_THREAD_WAIT_FAILED;

    EnterCriticalSection( &td->handleLock );
    if ( NULL == td->threadhandle )
    {
        /*
         *  Only thread data that never ran a thread fails, and a thread that waits for itself.
         *  A thread whose handle was closed, by an earlier wait, by a wait of another thread or by a kill, did run
         *  and has ended: that is a success.
         */
        if ( 0 != td->started )
            waitResult = GUCEF_THREAD_WAIT_OK;
    }
    else
    if ( GetCurrentThreadId() != td->threadid )
    {
        /* any number of threads can wait at the same time, each with a handle of its own: see ThreadHandleDuplicate() */
        threadId = td->threadid;
        if ( 0 == DuplicateHandle( GetCurrentProcess(), td->threadhandle, GetCurrentProcess(), &thread, 0, FALSE, DUPLICATE_SAME_ACCESS ) )
            thread = NULL;
    }
    LeaveCriticalSection( &td->handleLock );

    if ( NULL != thread )
    {
        switch ( WaitForSingleObject( thread, timeoutInMs >= 0 ? (DWORD) timeoutInMs : INFINITE ) )
        {
            case WAIT_OBJECT_0:
            {
                /*
                 *  The thread has ended: this closes the handle of the thread data, unless another thread did.
                 *  The thread id tells whether the thread data has a next thread by now: the id of the thread that
                 *  was waited for is not given to another thread for as long as this thread has a handle for it.
                 */
                EnterCriticalSection( &td->handleLock );
                if ( threadId == td->threadid )
                    ThreadHandleClose( td );
                LeaveCriticalSection( &td->handleLock );
                waitResult = GUCEF_THREAD_WAIT_OK;
                break;
            }
            case WAIT_TIMEOUT:
            {
                waitResult = GUCEF_THREAD_WAIT_TIMEOUT;
                break;
            }
            case WAIT_ABANDONED:
            {
                waitResult = GUCEF_THREAD_WAIT_ABANDONEND;
                break;
            }
            case WAIT_FAILED:
            default:
            {
                waitResult = GUCEF_THREAD_WAIT_FAILED;
                break;
            }
        }
        CloseHandle( thread );
    }
    return waitResult;

    #elif ( ( GUCEF_PLATFORM == GUCEF_PLATFORM_LINUX ) || ( GUCEF_PLATFORM == GUCEF_PLATFORM_ANDROID ) || ( GUCEF_PLATFORM == GUCEF_PLATFORM_MACOS ) || ( GUCEF_PLATFORM == GUCEF_PLATFORM_WASM_EMSCRIPTEN ) )

    UInt32 waitResult = GUCEF_THREAD_WAIT_FAILED;
    if ( GUCEF_NULL == td )
        return GUCEF_THREAD_WAIT_FAILED;

    pthread_mutex_lock( &td->startMutex );
    pthread_cleanup_push( &ThreadStartMutexUnlockHandler, &td->startMutex );
    if ( ( 0 != td->started && 0 == td->thread ) || ( 0 != td->thread && 0 == pthread_equal( td->thread, pthread_self() ) ) )
    {
        /*
         *  Only thread data that never ran a thread fails, and a thread that waits for itself.
         *  A thread that was joined already, by an earlier wait, by a wait of another thread or by a kill, has no handle
         *  left but it did run and has finished: that is a success as it is on Windows, where the handle stays valid.
         */
        const unsigned int generation = td->generation;
        int errorCode = ThreadWaitUntilFinished( td, timeoutInMs, generation );
        if ( 0 == errorCode )
        {
            /* the thread has ended: this reaps it, unless another thread did or does or the thread data has a next thread by now */
            ThreadReap( td, generation );
            waitResult = GUCEF_THREAD_WAIT_OK;
        }
        else
        if ( ETIMEDOUT == errorCode )
            waitResult = GUCEF_THREAD_WAIT_TIMEOUT;
    }
    pthread_cleanup_pop( 1 );
    return waitResult;

    #else

    #error unsupported target platform
    return 0;

    #endif
}

/*--------------------------------------------------------------------------*/

GUCEF_MT_PUBLIC_C UInt32
ThreadSetCpuAffinity( struct SThreadData* td  ,
                      UInt32 affinityMaskSize ,
                      void* affinityMask      )
{
    if ( GUCEF_NULL == affinityMask || 0 == affinityMaskSize )
        return 0;

    #if ( GUCEF_PLATFORM == GUCEF_PLATFORM_MSWIN )

    /* we can only set 64 processors in the current processor group for now
       the passed affinity mask is assumed to be the current processor group.
       @TODO: Improve this
    */
    if ( affinityMaskSize <= 8 )
    {
        DWORD_PTR mask = 0;
        if ( 8 == affinityMaskSize )
            mask = (DWORD_PTR) *(UInt64*) affinityMask;
        else
        if ( 4 == affinityMaskSize )
            mask = (DWORD_PTR) *(UInt32*) affinityMask;
        else
        if ( 2 == affinityMaskSize )
            mask = (DWORD_PTR) *(UInt16*) affinityMask;
        else
        if ( 1 == affinityMaskSize )
            mask = (DWORD_PTR) *(UInt8*) affinityMask;

        if ( GUCEF_NULL != td )
        {
            HANDLE thread = ThreadHandleDuplicate( td );
            if ( NULL != thread )
            {
                mask = SetThreadAffinityMask( thread, mask );
                CloseHandle( thread );
                if ( 0 != mask )
                    return 1;
            }
        }
    }
    return 0;

    #elif ( ( GUCEF_PLATFORM == GUCEF_PLATFORM_LINUX ) || ( GUCEF_PLATFORM == GUCEF_PLATFORM_ANDROID ) )

    if ( GUCEF_NULL != td )
    {
        /*
         *  Only a thread that runs has an affinity to set. The handle and the kernel thread id are used with
         *  startMutex held: the thread cannot end and be reaped while a running thread is found here, which
         *  invalidates the handle and lets the kernel give the thread id to another thread.
         */
        int statusCode = ESRCH;
        pthread_mutex_lock( &td->startMutex );
        if ( 0 != td->started && 0 == td->finished && 0 != td->thread )
        {
            #if ( GUCEF_PLATFORM == GUCEF_PLATFORM_ANDROID )
            /* by its kernel thread id, which is what sched_setaffinity() takes: a pthread_t is a pointer on Android, not a thread id */
            statusCode = ( 0 == sched_setaffinity( (pid_t) td->threadId, (size_t) affinityMaskSize, (cpu_set_t*) affinityMask ) ) ? 0 : errno;
            #else
            statusCode = pthread_setaffinity_np( td->thread, (size_t) affinityMaskSize, (cpu_set_t*) affinityMask );
            #endif
        }
        pthread_mutex_unlock( &td->startMutex );
        if ( 0 == statusCode )
            return 1;
    }
    return 0;

    #elif ( GUCEF_PLATFORM == GUCEF_PLATFORM_MACOS )

    /* Darwin has no API to pin a thread to a CPU, only affinity tags that are hints for cache sharing */
    return 0;

    #elif ( GUCEF_PLATFORM == GUCEF_PLATFORM_WASM_EMSCRIPTEN )

    return 0;

    #else

    #error unsupported target platform
    return 0;

    #endif
}

/*--------------------------------------------------------------------------*/

UInt32
ThreadGetCpuAffinity( struct SThreadData* td        ,
                      UInt32 affinityMaskBufferSize ,
                      void* affinityMask            ,
                      UInt32* affinityMaskSize      )
{
    if ( GUCEF_NULL == td )
        return 0;

    #if ( GUCEF_PLATFORM == GUCEF_PLATFORM_MSWIN )

    /*
     *  Windows has SetThreadAffinityMask but no official API function is provided for Getting said mask.
     *  We use the 'undocumented' NtQueryInformationThread function if its available
     */
    struct WIN32_THREAD_BASIC_INFORMATION basicInfo;
    HANDLE thread = NULL;
    if ( GUCEF_NULL != affinityMaskSize )
    {
        *affinityMaskSize = sizeof( basicInfo.AffinityMask );
    }
    memset( &basicInfo, 0, sizeof(basicInfo) );
    thread = ThreadHandleDuplicate( td );
    if ( NULL != thread )
    {
        LONG queryResult = TryNtQueryInformationThread( thread, ThreadBasicInformation, &basicInfo, sizeof(basicInfo), NULL );
        CloseHandle( thread );
        if ( WIN32_NT_SUCCESS( queryResult ) )
        {
            if ( affinityMaskBufferSize >= sizeof( basicInfo.AffinityMask ) )
            {
                memcpy( affinityMask, &basicInfo.AffinityMask, sizeof( basicInfo.AffinityMask ) );

                return 1;
            }
        }
    }
    return 0;

    #elif ( ( GUCEF_PLATFORM == GUCEF_PLATFORM_LINUX ) || ( GUCEF_PLATFORM == GUCEF_PLATFORM_ANDROID ) )

    if ( GUCEF_NULL != affinityMaskSize )
    {
        *affinityMaskSize = sizeof(cpu_set_t);
    }
    if ( GUCEF_NULL != affinityMask )
    {
        /*
         *  A thread that did not start yet or that ended has no affinity to report: thread data lives longer than its thread.
         *  The handle and the kernel thread id are used with startMutex held, see ThreadSetCpuAffinity().
         */
        int statusCode = ESRCH;
        pthread_mutex_lock( &td->startMutex );
        if ( 0 != td->started && 0 == td->finished && 0 != td->thread )
        {
            #if ( GUCEF_PLATFORM == GUCEF_PLATFORM_ANDROID )
            statusCode = ( 0 == sched_getaffinity( (pid_t) td->threadId, (size_t) affinityMaskBufferSize, (cpu_set_t*) affinityMask ) ) ? 0 : errno;
            #else
            statusCode = pthread_getaffinity_np( td->thread, (size_t) affinityMaskBufferSize, (cpu_set_t*) affinityMask );
            #endif
        }
        pthread_mutex_unlock( &td->startMutex );
        if ( 0 == statusCode )
            return 1;
    }
    return 0;

    #elif ( GUCEF_PLATFORM == GUCEF_PLATFORM_MACOS )

    /* CPU affinity is not supported on Darwin, see ThreadSetCpuAffinity() */
    if ( GUCEF_NULL != affinityMaskSize )
    {
        *affinityMaskSize = 0;
    }
    return 0;

    #elif ( GUCEF_PLATFORM == GUCEF_PLATFORM_WASM_EMSCRIPTEN )

    /* CPU affinity is not supported in WebAssembly */
    if ( GUCEF_NULL != affinityMaskSize )
    {
        *affinityMaskSize = 0;
    }
    return 0;

    #else

    #error unsupported target platform
    return 0;

    #endif
}

/*--------------------------------------------------------------------------*/

UInt32
ThreadSetCpuAffinityByCpuId( struct SThreadData* td ,
                             UInt32 cpuId           )
{

    if ( cpuId < 64 )
    {
        UInt64 cpuMask = 0;
        cpuMask |= (UInt64)1 << cpuId;

        return ThreadSetCpuAffinity( td, sizeof( cpuMask ), &cpuMask );
    }
    else
    {
        return 0;
    }
}

/*--------------------------------------------------------------------------*/

UInt32
ThreadGetCpuAffinityByCpuId( struct SThreadData* td ,
                             UInt32* cpuId          )
{
    if ( GUCEF_NULL == td || GUCEF_NULL == cpuId )
        return 0;

    #if ( GUCEF_PLATFORM == GUCEF_PLATFORM_MSWIN )

    *cpuId = (UInt32) GetCurrentProcessorNumber();
    return 1;

    #elif ( GUCEF_PLATFORM == GUCEF_PLATFORM_WASM_EMSCRIPTEN )
    
    /* CPU affinity is not supported in WebAssembly */
    *cpuId = 0;
    return 0;
    
    #else

    UInt64 affinityMask = 0;
    UInt32 affinityMaskSize = sizeof( affinityMask );
    if ( 0 != ThreadGetCpuAffinity( td                ,
                                    affinityMaskSize  ,
                                    &affinityMask     ,
                                    &affinityMaskSize ) )
    {
        UInt32 i=0;
        for ( i=0; i<64; ++i )
        {
            if ( 0 != GUCEF_GETBITX( affinityMask, i ) )
            {
                *cpuId = i;
                return 1;
            }
        }
    }
    return 0;

    #endif
}

/*--------------------------------------------------------------------------*/

/*
 *  The identity of the calling thread, see GetCurrentThreadID(). Static, so the compiler inlines it into GetCurrentThreadIds()
 *  and recording both ids of an owner costs no extra call.
 */
static TThreadId
CurrentThreadIdImpl( void )
{
    #if ( GUCEF_PLATFORM == GUCEF_PLATFORM_MSWIN )

    /* the Win32 function, spelled with a lowercase d */
    return (TThreadId) GetCurrentThreadId();

    #elif ( ( GUCEF_PLATFORM == GUCEF_PLATFORM_LINUX ) || ( GUCEF_PLATFORM == GUCEF_PLATFORM_ANDROID ) )

    /*
     *  pthread_t is an integer here (unsigned long in glibc and musl, long in bionic) of the same width as TThreadId:
     *  the conversion keeps every bit. pthread_self() reads a register, gettid() would be a system call per lock.
     */
    return (TThreadId) pthread_self();

    #elif ( GUCEF_PLATFORM == GUCEF_PLATFORM_WASM_EMSCRIPTEN ) || ( GUCEF_PLATFORM == GUCEF_PLATFORM_APPLE_MACOS ) || ( GUCEF_PLATFORM == GUCEF_PLATFORM_APPLE_IPHONEOS ) || ( GUCEF_PLATFORM == GUCEF_PLATFORM_APPLE_IPADOS ) || ( GUCEF_PLATFORM == GUCEF_PLATFORM_APPLE_TVOS ) || ( GUCEF_PLATFORM == GUCEF_PLATFORM_APPLE_VISIONOS )

    /*
     *  pthread_t is a pointer here. The main runtime thread of Emscripten has a valid pthread_self() as well, with
     *  or without thread support, so it gets a real id like every other thread (never 0, which means "no thread")
     */
    return (TThreadId) (uintptr_t) pthread_self();

    #else

    #error unsupported target platform
    return 0;

    #endif
}

/*--------------------------------------------------------------------------*/

TThreadId
GetCurrentThreadID( void )
{
    return CurrentThreadIdImpl();
}

/*--------------------------------------------------------------------------*/

#if !GUCEF_SYSTEM_THREAD_ID_IS_THREAD_ID && ( ( GUCEF_PLATFORM == GUCEF_PLATFORM_LINUX ) || ( GUCEF_PLATFORM == GUCEF_PLATFORM_ANDROID ) )

/*
 *  gettid() is a system call: GetCurrentThreadSystemID() keeps the answer per thread. A per-thread copy is needed, a
 *  copy kept with anything keyed by GetCurrentThreadID() would go stale because pthread_t values are reused for new
 *  threads. fork() gives the forking thread another id in the child while its copy stays: the child clears it.
 */
#if defined( __GLIBC__ ) && ( defined( __GNUC__ ) || defined( __clang__ ) )
  /*
   *  read on every lock that records its owner: the initial-exec model makes that one load relative to the thread
   *  pointer instead of a call to __tls_get_addr(). glibc keeps static TLS space in reserve for libraries loaded with
   *  dlopen(), which this single variable fits in.
   */
  #define GUCEF_MT_SYSTEM_THREAD_ID_TLS_MODEL   __attribute__(( tls_model( "initial-exec" ) ))
#else
  #define GUCEF_MT_SYSTEM_THREAD_ID_TLS_MODEL
#endif
static __thread pid_t g_currentThreadSystemId GUCEF_MT_SYSTEM_THREAD_ID_TLS_MODEL = 0;
static pthread_once_t g_currentThreadSystemIdForkHandlerOnce = PTHREAD_ONCE_INIT;

static void
ClearCurrentThreadSystemIdInForkChild( void )
{
    g_currentThreadSystemId = 0;
}

static void
RegisterCurrentThreadSystemIdForkHandler( void )
{
    pthread_atfork( GUCEF_NULL, GUCEF_NULL, &ClearCurrentThreadSystemIdInForkChild );
}

#endif

/*--------------------------------------------------------------------------*/

/*
 *  The operating system's id of the calling thread, see GetCurrentThreadSystemID()
 */
static TSystemThreadId
CurrentThreadSystemIdImpl( void )
{
    #if GUCEF_SYSTEM_THREAD_ID_IS_THREAD_ID

    /*
     *  The same value as the identity: on Windows both are the DWORD of GetCurrentThreadId(), on Emscripten both are
     *  the pthread handle. A build that forces the define to 1 on another platform gets the identity as well, so the
     *  system id of an owner recorded by an object always equals what this function gives on the owning thread.
     */
    return (TSystemThreadId) CurrentThreadIdImpl();

    #elif ( GUCEF_PLATFORM == GUCEF_PLATFORM_MSWIN )

    /* only with the define forced to 0: the same DWORD */
    return (TSystemThreadId) GetCurrentThreadId();

    #elif ( GUCEF_PLATFORM == GUCEF_PLATFORM_WASM_EMSCRIPTEN )

    /* only with the define forced to 0: the pthread handle, as ThreadID() gives it */
    return (TSystemThreadId) (uintptr_t) pthread_self();

    #elif ( ( GUCEF_PLATFORM == GUCEF_PLATFORM_LINUX ) || ( GUCEF_PLATFORM == GUCEF_PLATFORM_ANDROID ) )

    /* pid_t is 32 bit, the same number ThreadID() stores for a thread created with ThreadCreate() */
    if ( 0 == g_currentThreadSystemId )
    {
        pthread_once( &g_currentThreadSystemIdForkHandlerOnce, &RegisterCurrentThreadSystemIdForkHandler );
        g_currentThreadSystemId = gettid();
    }
    return (TSystemThreadId) g_currentThreadSystemId;

    #elif ( GUCEF_PLATFORM == GUCEF_PLATFORM_APPLE_MACOS ) || ( GUCEF_PLATFORM == GUCEF_PLATFORM_APPLE_IPHONEOS ) || ( GUCEF_PLATFORM == GUCEF_PLATFORM_APPLE_IPADOS ) || ( GUCEF_PLATFORM == GUCEF_PLATFORM_APPLE_TVOS ) || ( GUCEF_PLATFORM == GUCEF_PLATFORM_APPLE_VISIONOS )

    /* a 32 bit Mach port name, unique among the live threads of the process */
    return (TSystemThreadId) pthread_mach_thread_np( pthread_self() );

    #else

    #error unsupported target platform: decide GUCEF_SYSTEM_THREAD_ID_IS_THREAD_ID for it in gucef_platform.h
    return 0;

    #endif
}

/*--------------------------------------------------------------------------*/

TSystemThreadId
GetCurrentThreadSystemID( void )
{
    return CurrentThreadSystemIdImpl();
}

/*--------------------------------------------------------------------------*/

void
GetCurrentThreadIds( struct SThreadIds* ids )
{
    ids->threadId = CurrentThreadIdImpl();

    #if !GUCEF_SYSTEM_THREAD_ID_IS_THREAD_ID
      #if GUCEF_MT_RECORD_SYSTEM_THREAD_ID
    ids->systemThreadId = CurrentThreadSystemIdImpl();
      #else
    ids->systemThreadId = 0;
      #endif
    #endif
}

/*--------------------------------------------------------------------------*/

/** The serial number of the calling thread, 0 until it is asked for, and the last one that was given out */
#if ( GUCEF_PLATFORM == GUCEF_PLATFORM_MSWIN )
static __declspec( thread ) UInt64 g_currentThreadSerial = 0;
static volatile LONG64 g_lastThreadSerial = 0;
#else
static __thread UInt64 g_currentThreadSerial = 0;
static UInt64 g_lastThreadSerial = 0;
#endif

UInt64
GetCurrentThreadSerial( void )
{
    if ( 0 == g_currentThreadSerial )
    {
        #if ( GUCEF_PLATFORM == GUCEF_PLATFORM_MSWIN )
        g_currentThreadSerial = (UInt64) InterlockedIncrement64( &g_lastThreadSerial );
        #else
        g_currentThreadSerial = __atomic_add_fetch( &g_lastThreadSerial, 1, __ATOMIC_RELAXED );
        #endif
    }
    return g_currentThreadSerial;
}

/*--------------------------------------------------------------------------*/

UInt64
PrecisionTickCount( void )
{
    #if ( GUCEF_PLATFORM == GUCEF_PLATFORM_MSWIN )
    LARGE_INTEGER t;

    assert( sizeof( LARGE_INTEGER ) <= sizeof( UInt64 ) );

    if ( QueryPerformanceCounter( &t ) == TRUE )
    {
        return t.QuadPart;
    }
    else
    {
        return GetTickCount64();
    }
    #elif ( ( GUCEF_PLATFORM == GUCEF_PLATFORM_LINUX ) || ( GUCEF_PLATFORM == GUCEF_PLATFORM_ANDROID ) || ( GUCEF_PLATFORM == GUCEF_PLATFORM_MACOS ) )

    /*
     *  The monotonic clock, in microseconds, as QueryPerformanceCounter() on Windows: every user of the tick count
     *  measures durations (timeouts, pulse intervals, grace periods), which a step of the wall clock (an NTP step, an
     *  operator setting the date, a VM resumed) must not shorten or lengthen. Not the time of the day: that is CDateTime
     */
    struct timespec now;
    if ( 0 != clock_gettime( CLOCK_MONOTONIC, &now ) )
    {
        struct timeval time;
        gettimeofday( &time, NULL );
        return (UInt64) time.tv_usec + (UInt64) time.tv_sec * 1000000;
    }
    return (UInt64) ( now.tv_nsec / 1000 ) +    /* Microseconds. */
           (UInt64) now.tv_sec * 1000000;       /* Seconds. */

    #elif ( GUCEF_PLATFORM == GUCEF_PLATFORM_WASM_EMSCRIPTEN )

    return (UInt64)(emscripten_get_now() * 1000.0);

    #else

    #error unsupported target platform
    return 0;

    #endif
}

/*--------------------------------------------------------------------------*/

UInt64
GetCurrentThreadCpuTimeInNs( void )
{
    #if ( GUCEF_PLATFORM == GUCEF_PLATFORM_MSWIN )

    FILETIME creationTime;
    FILETIME exitTime;
    FILETIME kernelTime;
    FILETIME userTime;
    ULARGE_INTEGER kernel;
    ULARGE_INTEGER user;

    if ( FALSE == GetThreadTimes( GetCurrentThread(), &creationTime, &exitTime, &kernelTime, &userTime ) )
        return 0;
    kernel.LowPart = kernelTime.dwLowDateTime;
    kernel.HighPart = kernelTime.dwHighDateTime;
    user.LowPart = userTime.dwLowDateTime;
    user.HighPart = userTime.dwHighDateTime;
    return ( (UInt64) kernel.QuadPart + (UInt64) user.QuadPart ) * 100;    /* FILETIME counts 100 ns units */

    #elif ( ( GUCEF_PLATFORM == GUCEF_PLATFORM_LINUX ) || ( GUCEF_PLATFORM == GUCEF_PLATFORM_ANDROID ) || ( GUCEF_PLATFORM == GUCEF_PLATFORM_MACOS ) || ( GUCEF_PLATFORM == GUCEF_PLATFORM_WASM_EMSCRIPTEN ) )

    struct timespec used;
    if ( 0 != clock_gettime( CLOCK_THREAD_CPUTIME_ID, &used ) )
        return 0;
    return (UInt64) used.tv_nsec + (UInt64) used.tv_sec * 1000000000;

    #else

    #error unsupported target platform
    return 0;

    #endif
}

/*--------------------------------------------------------------------------*/

UInt64
PrecisionTimerResolution( void )
{
    #if ( GUCEF_PLATFORM == GUCEF_PLATFORM_MSWIN )

    ULARGE_INTEGER t;
    if ( QueryPerformanceFrequency( (LARGE_INTEGER*) &t ) == TRUE )
    {
        return t.QuadPart;
    }
    else
    {
        return 100; /* this is the WIN32 resolution of GetTickCount(); which has a time-slice size of about 10 ms */
    }

    #elif ( ( GUCEF_PLATFORM == GUCEF_PLATFORM_LINUX ) || ( GUCEF_PLATFORM == GUCEF_PLATFORM_ANDROID ) || ( GUCEF_PLATFORM == GUCEF_PLATFORM_MACOS ) )

    return 1000000;

    #elif ( GUCEF_PLATFORM == GUCEF_PLATFORM_WASM_EMSCRIPTEN )

    return 1000000; /* microseconds precision */

    #else

    #error unsupported target platform
    return 0;

    #endif
}

/*--------------------------------------------------------------------------*/

void
PrecisionDelay( UInt32 delayInMs )
{
    #if ( GUCEF_PLATFORM == GUCEF_PLATFORM_MSWIN )

    /*
     *      note: BE SURE YOU CALL timeBeginPeriod(1) at program startup!!!
     *      note: BE SURE YOU CALL timeEndPeriod(1) at program exit!!!
     *      note: that this code will require linking to winmm.lib
     */

    LARGE_INTEGER startTime;
    LARGE_INTEGER currentTime;
    LONGLONG ticksPassed;
    LONGLONG ticksToWait;
    LONGLONG ticksLeft;
    BOOL qpcSuccess;
    int done = 0;

    qpcSuccess = QueryPerformanceCounter( &startTime );
    if ( FALSE == qpcSuccess )
    {
        /*
         *  Fall back to regular sleep
         */
         Sleep( delayInMs );
         return;
    }

    ticksToWait = (LONGLONG) ( highPerfTimerFrequencyTicksPerMs * delayInMs );

    while ( 1 )
    {
        QueryPerformanceCounter( &currentTime );
        ticksPassed = (LONGLONG) ( currentTime.QuadPart - startTime.QuadPart );
        if ( ticksPassed < 0 )
            return;

        ticksLeft = (LONGLONG) ( ticksToWait - ticksPassed );
        if ( ticksLeft <= 0 )
            return;

        if ( ticksLeft > (Int32) ( highPerfTimerFrequencyTicksPerMs * 50 ) )
        {
            // Lets not hog the CPU if the time we have to wait is lengthy
            UInt32 longSleepTimeInMs = (UInt32) ( ( ticksLeft - (highPerfTimerFrequencyTicksPerMs*15) ) / highPerfTimerFrequencyTicksPerMs );
            Sleep( longSleepTimeInMs );
        }
        else
        if ( ticksLeft > (Int32) ( highPerfTimerFrequencyTicksPerMs * 20 ) )
        {
            Sleep( 10 );
        }
        else

        /*
         *      if > 2ms left, do Sleep(1), which will actually sleep some
         *      steady amount, probably 1-2 ms,
         *      and do so in a nice way (cpu meter drops; laptop battery spared).
         *      otherwise, do a few Sleep(0)'s, which just give up the time slice,
         *      but don't really save cpu or battery, but do pass a tiny
         *     amount of time.
         */
        if ( ticksLeft > (Int32) ( highPerfTimerFrequencyTicksPerMs * 2 ) )
        {
            Sleep( 1 );
        }
        else
        {
            int i;
            for ( i=0; i<10; ++i )
            {
                Sleep( 0 );  /* causes thread to give up its time slice */
            }

            /* no return here: the loop goes on until the time asked for has passed, also for delays of 2 ms or less */
        }
    }

    #elif ( ( GUCEF_PLATFORM == GUCEF_PLATFORM_LINUX ) || ( GUCEF_PLATFORM == GUCEF_PLATFORM_ANDROID ) || ( GUCEF_PLATFORM == GUCEF_PLATFORM_MACOS ) )

    usleep( delayInMs * 1000 );

    #elif ( GUCEF_PLATFORM == GUCEF_PLATFORM_WASM_EMSCRIPTEN )

    usleep( delayInMs * 1000 );

    #else
    #error unsupported target platform
    #endif
}

/*--------------------------------------------------------------------------*/

Float64
PrecisionTimerTicksToMs( UInt64 ticks )
{
    /* divide the ticks by the time resolution per tick */
    Float64 milliSecs = ticks / ( PrecisionTimerResolution() / 1000.0 );
    return milliSecs;
}

/*--------------------------------------------------------------------------*/

void
PrecisionTimerInit( void )
{
    #if ( GUCEF_PLATFORM == GUCEF_PLATFORM_MSWIN )
    if ( highPerfTimerFrequency.QuadPart == 0 )
    {
        /*
         *      Change Sleep() resolution to 1-2 milliseconds
         *
         *      Note that calling timeBeginPeriod() also affects the granularity of some
         *      other timing calls, such as CreateWaitableTimer() and WaitForSingleObject();
         *      however, some functions are still unaffected, such as _ftime().
         */
        timeBeginPeriod( 1 );

        /*
         *      Initialize the timer frequency structure for use
         */
        QueryPerformanceFrequency( &highPerfTimerFrequency );
        highPerfTimerFrequencyTicksPerMs = (double) ( highPerfTimerFrequency.QuadPart / 1000.0 );
    }
    #endif
}

/*--------------------------------------------------------------------------*/

void
PrecisionTimerShutdown( void )
{
    #if ( GUCEF_PLATFORM == GUCEF_PLATFORM_MSWIN )
    if ( highPerfTimerFrequency.QuadPart != 0 )
    {
        /*
         *      Undo timer resolution change
         */
        timeEndPeriod( 1 );
    }
    #endif
}

/*--------------------------------------------------------------------------*/

UInt32
GetProcessID( void )
{
    #if ( GUCEF_PLATFORM == GUCEF_PLATFORM_MSWIN )

    return (UInt32) GetCurrentProcessId();

    #elif ( ( GUCEF_PLATFORM == GUCEF_PLATFORM_LINUX ) || ( GUCEF_PLATFORM == GUCEF_PLATFORM_ANDROID ) || ( GUCEF_PLATFORM == GUCEF_PLATFORM_MACOS ) )

    return (UInt32) getpid();

    #elif ( GUCEF_PLATFORM == GUCEF_PLATFORM_WASM_EMSCRIPTEN )

    return 1; /* Only a single process in WebAssembly */

    #else

    #error unsupported target platform
    return 0;

    #endif
}

/*--------------------------------------------------------------------------*/
