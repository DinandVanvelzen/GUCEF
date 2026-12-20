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

#ifndef GUCEF_MT_CACTIVEOBJECT_H
#define GUCEF_MT_CACTIVEOBJECT_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_MT_ETYPES_H
#include "gucefMT_ETypes.h"             /* Simple types used */
#define GUCEF_MT_ETYPES_H
#endif /* GUCEF_MT_ETYPES_H */

#ifndef GUCEF_MT_GUCEFMT_MACROS_H
#include "gucefMT_macros.h"             /* often used gucef macros */
#define GUCEF_MT_GUCEFMT_MACROS_H
#endif /* GUCEF_MT_GUCEFMT_MACROS_H ? */

#ifndef GUCEF_MT_CMUTEX_H
#include "gucefMT_CMutex.h"
#define GUCEF_MT_CMUTEX_H
#endif /* GUCEF_MT_CMUTEX_H ? */

#ifndef GUCEF_MT_CILOCKABLE_H
#include "gucefMT_CILockable.h"
#define GUCEF_MT_CILOCKABLE_H
#endif /* GUCEF_MT_CILOCKABLE_H ? */

#ifndef GUCEF_MT_THREADSTATUS_H
#include "gucefMT_ThreadStatus.h"
#define GUCEF_MT_THREADSTATUS_H
#endif /* GUCEF_MT_THREADSTATUS_H ? */

#ifndef GUCEF_MT_CTATOMIC_H
#include "gucefMT_CTAtomic.h"
#define GUCEF_MT_CTATOMIC_H
#endif /* GUCEF_MT_CTATOMIC_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace MT {

/*-------------------------------------------------------------------------//
//                                                                         //
//      TYPES                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

struct SThreadData;

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

class GUCEF_MT_PUBLIC_CPP CActiveObject : public virtual MT::CILockable
{
    public:

    CActiveObject( void );

    CActiveObject( const CActiveObject& src );

    virtual ~CActiveObject();

    /**
     *  Flag that indicates whether the thread is active
     */
    bool IsActive( void ) const;

    /**
     *  Flag that indicates whether the thread of the last activation has ended, which stays set until the next activation
     *  Unlike !IsActive() this is not the case for an object which was never activated
     */
    bool HasThreadEnded( void ) const;

    /**
     *  Flag that indicates whether the thread has been asked to gracefully deactivate
     */
    bool IsDeactivationRequested( void ) const;

    /**
     *  Flag that indicates whether the thread has been asked to pause on the next available thread cycle.
     */
    bool IsPauseRequested( void ) const;

    /**
     *  Activates the object (if it is not active already).
     *  This operation will spawn a thread.
     */
    bool Activate( void* threadData = GUCEF_NULL           ,
                   const UInt32 cycleDelay = 25            ,
                   const UInt32 minimalCycleDeltaInMs = 10 );

    /**
     *  Deactivates the active object
     *  If 'force' is false then the thread will deactivate on the next available thread cycle.
     *  If 'force' is true then the thread will be killed immediatly regardless of whether it is busy processing a cycle.
     *
     *  Use caution when killing a thread because this is likely to cause memory leaks etc. and should not be used for normal operation.
     *  If a thread is killed in this manner OnTaskEnd() will still be called from the calling thread so you can place cleanup code there.
     */
    void Deactivate( bool force, bool callerShouldWait );

    /**
     *  Pauses the active object.
     *  If 'force' is false then the thread will pause on the next available thread cycle.
     *  If 'force' is true then the thread will be paused immediatly regardless of whether it is busy processing a cycle
     *  A paused object is still active: it has its thread and Activate() fails until that thread has ended.
     */
    void Pause( bool force );

    void Resume( void );

    /**
     *  The operating system's id of the object's thread (ThreadID()), the number debuggers and thread listings show.
     *  For display and as the key of thread listings; 0 when no thread was created.
     *  It stays the id of the last thread after that thread ended: GetThreadStatus() tells whether it runs.
     *  To test whether code runs on the object's thread compare GetThreadIdentity() with GetCurrentThreadID().
     */
    TSystemThreadId GetThreadID( void ) const;

    /**
     *  The identity of the object's thread (ThreadIdentity(), what GetCurrentThreadID() gives on that thread),
     *  0 when no thread was created and, on the POSIX platforms, once the thread ended and was reaped.
     *  Where GUCEF_SYSTEM_THREAD_ID_IS_THREAD_ID is 1 it equals GetThreadID().
     */
    TThreadId GetThreadIdentity( void ) const;

    /**
     *  Sets the CPU affinity mask for the thread
     */
    bool SetCpuAffinityMask( UInt32 affinityMaskSize ,
                             void* affinityMask      );

    /**
     *  Gets the CPU affinity mask for the thread
     *  affinityMaskSize will contain the actual size of the mask in the given buffer
     */
    bool GetCpuAffinityMask( UInt32 affinityMaskBufferSize ,
                             void* affinityMask            ,
                             UInt32& affinityMaskSize      ) const;

    /**
     *  Convenience member function for setting a single CPU affinity
     *  Uses SetCpuAffinityMask()
     */
    bool SetCpuAffinityByCpuId( UInt32 cpuId );

    /**
     *  Convenience member function for getting a single CPU affinity
     *  Will return the last CPU the thread executed on.
     *  Whether the thread will stay on said CPU depends on the affinity mask at large
     */
    bool GetCpuAffinityByCpuId( UInt32& cpuId ) const;

    /**
     *  Blocks the calling thread until the thread has finished
     *  @return result codes from ThreadWait()
     */
    UInt32 WaitForThreadToFinish( Int32 timeoutInMs ) const;

    protected:

    virtual TLockStatus Lock( UInt32 lockWaitTimeoutInMs = GUCEF_MT_DEFAULT_LOCK_TIMEOUT_IN_MS ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual TLockStatus Unlock( void ) const GUCEF_VIRTUAL_OVERRIDE;

    /**
     *  Startup routine for the task. You should return true if startup succeeded and the task can commence
     *  cycling.
     */
    virtual bool OnThreadStart( void* taskdata ) = 0;

    /**
     *  Called after a successfull call to OnThreadStart
     */
    virtual void OnThreadStarted( void* taskdata );

    /**
     *  Perorm all your main task work in this function.
     *  It will be called repeatedly until true is returned indicating that the task has been completed.
     *  Thus for ongoing tasks you can write this function to take care of a single interation of the task.
     */
    virtual bool OnThreadCycle( void* taskdata ) = 0;

    virtual void OnThreadPausedForcibly( void* taskdata );

    virtual void OnThreadResumed( void* taskdata );

    /**
     *  Called by Deactivate() on the calling thread right after the request to stop was recorded, before it waits for
     *  the thread (or kills it). A descendant whose thread waits for something between its cycles ends that wait here,
     *  so the thread sees the request now instead of when its wait times out. It may be called with the object's lock
     *  held, so it must not wait for the thread or take a lock the thread holds while it cycles; the default does nothing.
     */
    virtual void OnDeactivationRequested( void );

    /**
     *  Last chance notification to decended classes of impending end of the tread
     *  If the 'willBeForced' flag is true the thread will be killed next
     *  Since this would be used in cases where the thread is misbehaving one should
     *  keep that in mind in the implementation of this callback
     */
    virtual void OnThreadEnding( void* taskdata    ,
                                 bool willBeForced );

    /**
     *  This is where all the cleanup should be done for task data
     *  Note that this member function will be called from within the spawned thread when ending gracefully
     *  but in the case of a forcefull termination of the spawned thread this member function will be called
     *  from the thread that triggered the forcefull termination.
     */
    virtual void OnThreadEnded( void* taskdata ,
                                bool forced    );

    void* GetThreadData( void ) const;

    TThreadStatus GetThreadStatus( void ) const;

    protected:

    UInt32 m_delayInMilliSecs;
    UInt32 m_minimalCycleDeltaInMilliSecs;

    private:

    bool CallOnThreadStartWithTimeout( Int32 maxRetries, void* taskData );
    bool CallOnThreadStartedWithTimeout( Int32 maxRetries, void* taskData );
    bool CallOnThreadEndingWithTimeout( Int32 maxRetries, void* taskData, bool willBeForced );

    /**
     *  OnThreadEnded() is delivered exactly once per activation: either by the thread itself when it ends
     *  gracefully or by Deactivate() when it did not get to (killed, or still running after the wait)
     *  Returns true for the single caller which should deliver it
     */
    bool ClaimThreadEndedNotification( void );

    /**
     *  As above for a Deactivate(), which waits for the thread without the lock: the object can have been activated
     *  again by the time the wait is over. 'activationId' is the activation that the caller ended, taken with the
     *  lock held before the wait: nothing is claimed when it is not the activation the object is in.
     */
    bool ClaimThreadEndedNotification( UInt32 activationId );

    private:
    CActiveObject& operator=( const CActiveObject& src );

    /** The entry point of the thread, of the type TThreadFunc */
    static UInt32 GUCEF_CALLSPEC_PREFIX OnActivate( void* thisobject ) GUCEF_CALLSPEC_SUFFIX;

    struct SThreadData* _td;
    void* m_threadData;
    // The state flags are read and written by the object's thread and by the threads that control it, so they are
    // atomics: besides the value itself this orders, for example, everything the thread did before it cleared
    // _active before whatever an observer of IsActive() == false does next, such as destroying the object
    CTAtomic< bool > m_isDeactivationRequested;
    CTAtomic< bool > _suspend;
    CTAtomic< bool > _active;
    bool m_threadEndedNotified;
    UInt32 m_activationId;      /**< counts the activations, guarded by the lock: tells an activation from the next one */
    CMutex m_datalock;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace MT */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_MT_CACTIVEOBJECT_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      Info & Changes                                                     //
//                                                                         //
//-------------------------------------------------------------------------//

- 07-02-2005 :
       - Initial implementation.

---------------------------------------------------------------------------*/
