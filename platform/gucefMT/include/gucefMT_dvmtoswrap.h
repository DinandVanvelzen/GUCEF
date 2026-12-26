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

#ifndef GUCEF_MT_DVMTOSWRAP_H
#define GUCEF_MT_DVMTOSWRAP_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_MT_ETYPES_H
#include "gucefMT_ETypes.h"             /* Simple types used */
#define GUCEF_MT_ETYPES_H
#endif /* GUCEF_MT_ETYPES_H */

#ifndef GUCEF_MT_MACROS_H
#include "gucefMT_macros.h"             /* module config */
#define GUCEF_MT_MACROS_H
#endif /* GUCEF_MT_MACROS_H ? */

#ifndef GUCEF_MT_THREADSTATUS_H
#include "gucefMT_ThreadStatus.h"
#define GUCEF_MT_THREADSTATUS_H
#endif /* GUCEF_MT_THREADSTATUS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifdef __cplusplus
namespace GUCEF {
namespace MT {
#endif /* __cplusplus ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      TYPES                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

struct TThreadData;

typedef UInt32 ( GUCEF_CALLSPEC_PREFIX *TThreadFunc)( void* ) GUCEF_CALLSPEC_SUFFIX;

/**
 *  Both ids of a thread, see GetCurrentThreadIds(): the identity (TThreadId, for ownership and same-thread checks)
 *  and, only where the operating system's id is a different number (GUCEF_SYSTEM_THREAD_ID_IS_THREAD_ID is 0), the
 *  system id (TSystemThreadId, for display). Where the define is 1 the system id is the identity itself.
 */
struct SThreadIds
{
    TThreadId threadId;
    GUCEF_SYSTEM_THREAD_ID_MEMBER( systemThreadId )
};
typedef struct SThreadIds TThreadIds;

#define GUCEF_THREAD_WAIT_FAILED        0
#define GUCEF_THREAD_WAIT_OK            1
#define GUCEF_THREAD_WAIT_TIMEOUT       2
#define GUCEF_THREAD_WAIT_ABANDONEND    3

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

/*
 *      Prevent C++ Name mangeling
 */
#ifdef __cplusplus
   extern "C" {
#endif   /* __cplusplus */

/*--------------------------------------------------------------------------*/

/**
 *      Delays the caller thread for a minimum of 'delay' number of milliseconds
 *
 *      @param delay the minimum delay in miliseconds
 */
GUCEF_MT_PUBLIC_C void
ThreadDelay( UInt32 delay );

/*--------------------------------------------------------------------------*/

/**
 *      Reserves a storage structure with sufficient space to hold thread data
 *      To be used to create the storage passed to ThreadCreate()
 * 
 *      @return structure reserved for containing O/S specific thread data.
 */
GUCEF_MT_PUBLIC_C struct SThreadData*
ThreadDataReserve( void );

/*--------------------------------------------------------------------------*/

/**
 *      Cleans up the storage structure allocated by ThreadDataReserve().
 *      A thread of it that still runs is ended as ThreadKill() does.
 * 
 *      @return structure reserved for containing O/S specific thread data.
 */
GUCEF_MT_PUBLIC_C void
ThreadDataCleanup( struct SThreadData* td );

/*--------------------------------------------------------------------------*/

/**
 *      Creates a thread that uses the given function with the given data
 *      parameter. 
 *
 *      Thread data holds one thread at a time: when its previous thread was not waited for and still runs,
 *      this waits until that thread has ended. It fails when that previous thread itself asks for it.
 *      A ThreadWait() or ThreadKill() of the previous thread that is under way in another thread is about that
 *      previous thread: it returns and leaves the new thread alone.
 *
 *      On Emscripten the main browser thread cannot wait for another thread: called from there a previous thread
 *      that still runs is let go of as ThreadKill() does, and the new thread can start to run after this returned.
 *
 *      @param td structure containing O/S specific thread data.
 *      @param func pointer to the function that is to serve as the main thread routine
 *      @param data data argument for the thread function
 *      @return integer boolean with 1 for success and 0 for failure
 */
GUCEF_MT_PUBLIC_C UInt32
ThreadCreate( struct SThreadData* td ,
              TThreadFunc func       ,
              void* data             );

/*--------------------------------------------------------------------------*/

/**
 *  Returns the id the operating system uses for the given thread created with ThreadCreate(), as tools such as
 *  top, gdb or the Windows task manager show it: the kernel thread id (gettid()) on Linux and Android, the thread id
 *  on Windows, the pthread handle on Emscripten. It is meant for display and for operating system calls.
 *  GetCurrentThreadSystemID() gives the same kind of number for the calling thread.
 *  It is not the same number as GetCurrentThreadID() on Linux and Android: never compare the two.
 *  To test whether code runs on a given thread compare GetCurrentThreadID() values only, see ThreadIdentity().
 *  It stays the id the thread ran with after the thread ended, until the thread data gets a next thread: the
 *  operating system can give the number to another thread by then, ask ThreadStatus() whether the thread still runs.
 *  Where GUCEF_SYSTEM_THREAD_ID_IS_THREAD_ID is forced to 1 on a POSIX platform it is ThreadIdentity().
 */
GUCEF_MT_PUBLIC_C TSystemThreadId
ThreadID( struct SThreadData* td );

/*--------------------------------------------------------------------------*/

/**
 *  Returns the identity of the given thread created with ThreadCreate(), the value GetCurrentThreadID() gives on that
 *  thread. Valid from the moment ThreadCreate() has returned. 0 for a null pointer or a thread that was not created.
 *  On the POSIX platforms and Emscripten also 0 once the thread ended and was reaped by ThreadWait(), ThreadKill()
 *  or a next ThreadCreate(): the value can be the identity of a next thread after that.
 */
GUCEF_MT_PUBLIC_C TThreadId
ThreadIdentity( struct SThreadData* td );

/*--------------------------------------------------------------------------*/

GUCEF_MT_PUBLIC_C UInt32
ThreadSuspend( struct SThreadData* td );

/*--------------------------------------------------------------------------*/

GUCEF_MT_PUBLIC_C UInt32
ThreadResume( struct SThreadData* td );

/*--------------------------------------------------------------------------*/

/**
 *  Ends the thread of the thread data when it still runs: terminated on Windows, cancelled on Linux and macOS, which
 *  ends it at its next cancellation point. A thread that does not end within 5 seconds, and every running thread
 *  on Android and Emscripten where threads are not cancelled, is let go of: it runs on and it is not the thread of
 *  the thread data anymore, which can be given a next thread and can be cleaned up while that thread still runs.
 *  Threads that wait for the thread in ThreadWait() return.
 *  On Windows a thread whose termination takes longer than 5 seconds stays the thread of the thread data until it
 *  has ended: ThreadWait() and a next ThreadCreate() wait for that.
 *  On Windows a thread is not terminated while the operating system starts it or takes it down: a thread that did not
 *  begin yet ends without a call of its thread function, one whose thread function has returned ends by itself, and
 *  both are waited for, up to 5 seconds.
 *
 *  A thread is ended wherever it is, with whatever it holds. On Windows that includes the lock of another thread
 *  data it is using at that moment, in ThreadWait() or ThreadKill() for example: ending a thread that uses the
 *  thread data of another thread is not safe there, later calls with that thread data can block without end.
 *
 *  @return 1 when the thread still ran and has ended when this returns, 0 when there was no thread to end, when it
 *          had ended already, when it was let go of while it still runs and, on Windows, when it has not ended yet
 */
GUCEF_MT_PUBLIC_C UInt32
ThreadKill( struct SThreadData* td );

/*--------------------------------------------------------------------------*/

/**
 *  THREADSTATUS_RUNNING from the moment ThreadCreate() has returned until the thread function has ended, then
 *  THREADSTATUS_FINISHED. THREADSTATUS_KILLED from a ThreadKill() of a thread that still ran.
 */
GUCEF_MT_PUBLIC_C TThreadStatus
ThreadStatus( struct SThreadData* td );

/*--------------------------------------------------------------------------*/

/**
 *  Waits until the thread of the thread data has ended, a negative timeout waits without limit.
 *  Any number of threads can wait for the same thread and a thread that ended already can be waited for again:
 *  that succeeds. It fails for thread data that never ran a thread and for a thread that waits for itself.
 *
 *  @return 0 on error, 1 on success, 2 on timeout, 3 on abandoned lock
 */
GUCEF_MT_PUBLIC_C UInt32
ThreadWait( struct SThreadData* td ,
            Int32 timeoutInMs      );

/*--------------------------------------------------------------------------*/

GUCEF_MT_PUBLIC_C UInt32
ThreadSetCpuAffinity( struct SThreadData* td  ,
                      UInt32 affinityMaskSize ,
                      void* affinityMask      );

/*--------------------------------------------------------------------------*/

/**
 *  Function to obtain a mask data structure for the relevant O/S specifying thread affinity if any
 *  If affinityMask is GUCEF_NULL but affinityMaskSize is provided than affinityMaskSize will be set to the to-be-expected byte size of the mask
 *  @return 0 on error, 1 on success
 */ 
GUCEF_MT_PUBLIC_C UInt32
ThreadGetCpuAffinity( struct SThreadData* td        ,
                      UInt32 affinityMaskBufferSize ,
                      void* affinityMask            ,
                      UInt32* affinityMaskSize      );

/*--------------------------------------------------------------------------*/

/**
 *  Function to set CPU affinity of the given thread using a CPU ID as a more convenient interface over ThreadSetCpuAffinity
 *  @return 0 on error, 1 on success
 */ 
GUCEF_MT_PUBLIC_C UInt32
ThreadSetCpuAffinityByCpuId( struct SThreadData* td ,
                             UInt32 cpuId           );

/*--------------------------------------------------------------------------*/

/**
 *  Function to obtain the current CPU affinity of the given thread as a snapshot-in-time
 *  Note that if no affinity is set the cpuId will represent the last CPU the thread was running on
 *  @return 0 on error, 1 on success
 */ 
GUCEF_MT_PUBLIC_C UInt32
ThreadGetCpuAffinityByCpuId( struct SThreadData* td ,
                             UInt32* cpuId          );

/*--------------------------------------------------------------------------*/

/**
 *  Returns the identity of the calling thread, see TThreadId.
 *  Cheap enough for every lock and unlock: on POSIX platforms it is pthread_self() with all of its bits, no system call.
 *  On Linux and Android this is not the number ThreadID() gives, see there.
 */
GUCEF_MT_PUBLIC_C TThreadId
GetCurrentThreadID( void );

/*--------------------------------------------------------------------------*/

/**
 *  Returns the id the operating system uses for the calling thread, the same kind of number ThreadID() gives for a
 *  thread created with ThreadCreate(): the kernel thread id (gettid()) on Linux and Android, the thread id on Windows,
 *  the Mach thread port on Apple, the pthread handle on Emscripten. Meant for display (log lines, thread listings)
 *  and for operating system calls. On Linux and Android the first call on a thread makes a system call, later calls
 *  read a per-thread copy. Do not use it to test which thread runs, use GetCurrentThreadID() for that.
 *  Where GUCEF_SYSTEM_THREAD_ID_IS_THREAD_ID is 1 (also when forced with -D) this is GetCurrentThreadID().
 */
GUCEF_MT_PUBLIC_C TSystemThreadId
GetCurrentThreadSystemID( void );

/*--------------------------------------------------------------------------*/

/**
 *  Fills 'ids' with both ids of the calling thread: GetCurrentThreadID() and, where the system id is a different
 *  number, GetCurrentThreadSystemID() (its per-thread copy: one thread local read more than GetCurrentThreadID()).
 *  Meant for objects that record an owning thread, see SThreadIds.
 *  When gucefMT is built with GUCEF_MT_RECORD_SYSTEM_THREAD_ID set to 0 the system id is filled with 0 ("not
 *  recorded") and the call costs the same as GetCurrentThreadID().
 */
GUCEF_MT_PUBLIC_C void
GetCurrentThreadIds( struct SThreadIds* ids );

/*--------------------------------------------------------------------------*/

/**
 *  Returns a number of the calling thread that no other thread of the process has or gets, also not after it ended.
 *  GetCurrentThreadID() can give a new thread the value of one that ended: who keeps something per thread id for
 *  longer than the thread lives compares this number too. The first call on a thread takes a new number, later calls
 *  read a per-thread copy. It is never 0.
 */
GUCEF_MT_PUBLIC_C UInt64
GetCurrentThreadSerial( void );

/*--------------------------------------------------------------------------*/

GUCEF_MT_PUBLIC_C UInt32
GetProcessID( void );

/*--------------------------------------------------------------------------*/

/**
 *      Very accurate delay mechanism.
 *      Uses the target O/S to attempt to delay
 *      for the given number of milliseconds as accurately as possible.
 *      The CPU will be yielded whenever possible as long as possible
 *      while attempting to guarantee a delay as close to the requested number
 *      of milliseconds as possible.
 *
 *      This function requires you to call PrecisionTimerInit() at
 *      application startup and PrecisionTimerShutdown() at application
 *      shutdown.
 *
 *      Note that for the MSWIN platform you will have to link to winmm.lib
 *      The code used for that platform is not linked to by default
 *
 *      @param delay the number of milliseconds you wish to delay the caller thread
 */
GUCEF_MT_PUBLIC_C void
PrecisionDelay( UInt32 delayInMs );

/*--------------------------------------------------------------------------*/

/**
 *  Returns the application tick count in ticks.
 *  The time a single tick represents can be obtained with PrecisionTimerResolution()
 */
GUCEF_MT_PUBLIC_C UInt64
PrecisionTickCount( void );

/*--------------------------------------------------------------------------*/

/**
 *  Returns the CPU time the calling thread has used, in user and in kernel mode, in nanoseconds; 0 if the platform
 *  cannot tell. Time the thread waits, for a processor or for anything else, is not in it. What a platform advances
 *  it by differs: nanoseconds on Linux, on Windows the clock tick of the scheduler (up to about 16 ms).
 */
GUCEF_MT_PUBLIC_C UInt64
GetCurrentThreadCpuTimeInNs( void );

/*--------------------------------------------------------------------------*/

/**
 *  Returns the resolution of the precision timer in time-slices per second
 *  So a return value of 1000 would indicate the system's precision timer (if one is available)
 *  is capable of a precision in the millisecond range with each time-slice having a resolution
 *  of about 1 millisecond. This means that each 'tick' will count for about 1 milliseconds in this
 *  example.
 */
GUCEF_MT_PUBLIC_C UInt64
PrecisionTimerResolution( void );

/*--------------------------------------------------------------------------*/

/**
 *  Helper function to convert ticks to milliseconds
 *  Typically used for the converting the difference of 2 tick counts into a timespan in milliseconds
 */
GUCEF_MT_PUBLIC_C Float64
PrecisionTimerTicksToMs( UInt64 ticks );

/*--------------------------------------------------------------------------*/

/**
 *      Does whatever initialization is required for PrecisionDelay() and
 *      PrecisionTickCount() to perform their magic.
 *      MUST be called at application startup.
 *      Also see PrecisionTimerShutdown()
 */
GUCEF_MT_PUBLIC_C void
PrecisionTimerInit( void );

/*--------------------------------------------------------------------------*/

/**
 *      Cleans up whatever needs to be cleaned up after a class to
 *      PrecisionTimerInit().
 *      MUST be called if you called PrecisionTimerInit() !!!
 *      call at application shutdown.
 */
GUCEF_MT_PUBLIC_C void
PrecisionTimerShutdown( void );

/*--------------------------------------------------------------------------*/

#ifdef __cplusplus
   }
#endif /* __cplusplus */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifdef __cplusplus
}; /* namespace MT */
}; /* namespace GUCEF */
#endif /* __cplusplus ? */

/*--------------------------------------------------------------------------*/

#endif /* GUCEF_MT_DVMTOSWRAP_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      Info & Changes                                                     //
//                                                                         //
//-------------------------------------------------------------------------//

- 07-02-2005 :
       - Initial implementation.

---------------------------------------------------------------------------*/
