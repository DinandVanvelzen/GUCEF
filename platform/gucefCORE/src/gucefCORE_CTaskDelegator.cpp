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

#ifndef GUCEF_MT_DVMTOSWRAP_H
#include "gucefMT_dvmtoswrap.h"         /* OS wrappers for threading functionality */
#define GUCEF_MT_DVMTOSWRAP_H
#endif /* GUCEF_MT_DVMTOSWRAP_H ? */

#ifndef GUCEF_CORE_CCOREGLOBAL_H
#include "gucefCORE_CCoreGlobal.h"
#define GUCEF_CORE_CCOREGLOBAL_H
#endif /* GUCEF_CORE_CCOREGLOBAL_H ? */

#ifndef GUCEF_CORE_CTASKMANAGER_H
#include "gucefCORE_CTaskManager.h"
#define GUCEF_CORE_CTASKMANAGER_H
#endif /* GUCEF_CORE_CTASKMANAGER_H ? */

#include "gucefCORE_CTaskDelegator.h"

#ifndef GUCEF_MT_CSCOPEMUTEX_H
#include "gucefMT_CScopeMutex.h"
#define GUCEF_MT_CSCOPEMUTEX_H
#endif /* GUCEF_MT_CSCOPEMUTEX_H ? */

#ifndef GUCEF_MT_THREADNAME_H
#include "gucefMT_ThreadName.h"
#define GUCEF_MT_THREADNAME_H
#endif /* GUCEF_MT_THREADNAME_H ? */

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace CORE {

/*-------------------------------------------------------------------------//
//                                                                         //
//      GLOBAL VARS                                                        //
//                                                                         //
//-------------------------------------------------------------------------*/

const CEvent CTaskDelegator::ThreadKilledEvent = "GUCEF::CORE::CTaskDelegator::ThreadKilledEvent";
const CEvent CTaskDelegator::ThreadStartedEvent = "GUCEF::CORE::CTaskDelegator::ThreadStartedEvent";
const CEvent CTaskDelegator::ThreadPausedEvent = "GUCEF::CORE::CTaskDelegator::ThreadPausedEvent";
const CEvent CTaskDelegator::ThreadResumedEvent = "GUCEF::CORE::CTaskDelegator::ThreadResumedEvent";
const CEvent CTaskDelegator::ThreadFinishedEvent = "GUCEF::CORE::CTaskDelegator::ThreadFinishedEvent";
const UInt32 CTaskDelegator::IdleTaskWaitMs = 1000;

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

class CTaskDelegator::CThreadPoolRef
{
    public:

    explicit CThreadPoolRef( const ThreadPoolWeakPtr& threadPool ) : m_ptr( threadPool.GetSharedPtr() ) {}
    explicit CThreadPoolRef( const ThreadPoolPtr& threadPool ) : m_ptr( threadPool ) {}
    ~CThreadPoolRef() { CTaskDelegator::ReleaseThreadPoolReference( m_ptr ); }

    ThreadPoolPtr m_ptr;

    private:

    CThreadPoolRef( const CThreadPoolRef& src );                /**< not implemented */
    CThreadPoolRef& operator=( const CThreadPoolRef& src );     /**< not implemented */
};

/*-------------------------------------------------------------------------*/

void
CTaskDelegator::ReleaseThreadPoolReference( ThreadPoolPtr& threadPool )
{GUCEF_TRACE;

    CCoreGlobal::Instance()->GetTaskManager().ReleaseThreadPoolReference( threadPool );
}

/*-------------------------------------------------------------------------*/

void
CTaskDelegator::RegisterEvents( void )
{GUCEF_TRACE;

    ThreadKilledEvent.Initialize();
    ThreadStartedEvent.Initialize();
    ThreadPausedEvent.Initialize();
    ThreadResumedEvent.Initialize();
    ThreadFinishedEvent.Initialize();
}

/*-------------------------------------------------------------------------*/

CTaskDelegator::CTaskDelegator( const ThreadPoolPtr& threadPool )
    : MT::CActiveObject()
    , CNotifier()
    , CTSharedPtrCreator< CTaskDelegator, MT::CMutex >( this )
    , CIPulseGeneratorDriver()
    , m_pulseGenerator()
    , m_threadPool( threadPool )
    , m_consumerBusy( false )
    , m_sendRegularPulses( false )
    , m_immediatePulseTickets( 0 )
    , m_immediatePulseTicketMax( 1 )
    , m_taskRequestedCycleDelayInMs( 0 )
    , m_otherThreadPulseRequests( 0 )
    , m_requestedPulseDeltaInMs( 0 )
    , m_driverThreadId( 0 )
    GUCEF_SYSTEM_THREAD_ID_MEMBER_INIT( m_driverSystemThreadId, 0 )
    , m_wakeUpSignal( CTaskManager::IsTaskDelegatorWakeUpAvailable() ? GUCEF_NEW MT::CSemaphore( 0 ) : GUCEF_NULL )
    , m_wakeUpPosted( false )
    , m_waitingForTask( false )
    , m_threadSequence( 0 )
    , m_currentTaskInfoLock()
    , m_currentTaskInfoId( 0 )
    , m_currentTaskInfoType()
    , m_currentTaskInfoBusySinceMs( 0 )
{GUCEF_TRACE;

    RegisterEvents();

    GUCEF_ASSERT( !m_threadPool.IsExpired() );

    m_pulseGenerator = CPulseGenerator::CreateSharedObj();
    m_pulseGenerator->SetPulseGeneratorDriver( this );
}

/*-------------------------------------------------------------------------*/

CTaskDelegator::CTaskDelegator( const ThreadPoolPtr& threadPool ,
                                const CTaskPtr& task            )
    : MT::CActiveObject()
    , CNotifier()
    , CTSharedPtrCreator< CTaskDelegator, MT::CMutex >( this )
    , CIPulseGeneratorDriver()
    , m_pulseGenerator()
    , m_task( task )
    , m_threadPool( threadPool )
    , m_consumerBusy( false )
    , m_sendRegularPulses( false )
    , m_immediatePulseTickets( 0 )
    , m_immediatePulseTicketMax( 1 )
    , m_taskRequestedCycleDelayInMs( 0 )
    , m_otherThreadPulseRequests( 0 )
    , m_requestedPulseDeltaInMs( 0 )
    , m_driverThreadId( 0 )
    GUCEF_SYSTEM_THREAD_ID_MEMBER_INIT( m_driverSystemThreadId, 0 )
    , m_wakeUpSignal( CTaskManager::IsTaskDelegatorWakeUpAvailable() ? GUCEF_NEW MT::CSemaphore( 0 ) : GUCEF_NULL )
    , m_wakeUpPosted( false )
    , m_waitingForTask( false )
    , m_threadSequence( 0 )
    , m_currentTaskInfoLock()
    , m_currentTaskInfoId( 0 )
    , m_currentTaskInfoType()
    , m_currentTaskInfoBusySinceMs( 0 )
{GUCEF_TRACE;

    RegisterEvents();

    // asserts to ensure we have the required objects for this internal implementation
    GUCEF_ASSERT( !m_threadPool.IsExpired() );
    GUCEF_ASSERT( !m_task.IsNULL() );

    m_pulseGenerator = CPulseGenerator::CreateSharedObj();
    m_pulseGenerator->SetPulseGeneratorDriver( this );

    // If we are being handed the task already we can already establish the bi-directional link
    // this delegator is going to be the one to execute this task
    // This means the task is now assigned to the thread which is represented by this delegator
    CTaskConsumerPtr taskConsumer = m_task->GetTaskConsumer();
    GUCEF_ASSERT( !taskConsumer.IsNULL() );
    taskConsumer->SetTaskDelegator( CreateBasicSharedPtr() );
}

/*-------------------------------------------------------------------------*/

CTaskDelegator::~CTaskDelegator()
{GUCEF_TRACE;

    if ( !NotifyObservers( DestructionEvent ) ) 
        return;

    UnsubscribeAllFromNotifier();
    m_pulseGenerator->SetPulseGeneratorDriver( GUCEF_NULL );
    m_pulseGenerator.Unlink();
    m_threadPool.Unlink();

    // no request can reach WakeUp() any more: the pulse generator let go of this driver
    GUCEF_DELETE m_wakeUpSignal;
    m_wakeUpSignal = GUCEF_NULL;
    
    TaskCleanup( m_task );
    m_task.Unlink();
}

/*-------------------------------------------------------------------------*/

ThreadPoolPtr
CTaskDelegator::GetThreadPool( void )
{GUCEF_TRACE;

    return m_threadPool.GetSharedPtr();
}

/*-------------------------------------------------------------------------*/

PulseGeneratorPtr
CTaskDelegator::GetPulseGenerator( void )
{GUCEF_TRACE;

    return m_pulseGenerator;
}

/*-------------------------------------------------------------------------*/

void
CTaskDelegator::RequestImmediatePulse( CPulseGenerator& pulseGenerator )
{GUCEF_TRACE;

    if ( &pulseGenerator == m_pulseGenerator.GetPointerAlways() )
    {
        // counted before the ticket is handed out: a delegator thread that finds no ticket left after a cycle still sees
        // that a request of another thread came while the cycle ran (see ProcessTask())
        if ( MT::GetCurrentThreadID() != m_driverThreadId.Load() )
            ++m_otherThreadPulseRequests;
        m_immediatePulseTickets.Store( m_immediatePulseTicketMax.Load() );
        WakeUp();
    }
}

/*-------------------------------------------------------------------------*/

void
CTaskDelegator::RequestPulsesPerImmediatePulseRequest( CPulseGenerator& pulseGenerator                     ,
                                                       const Int32 requestedPulsesPerImmediatePulseRequest )
{GUCEF_TRACE;

    if ( &pulseGenerator == m_pulseGenerator.GetPointerAlways() )
    {
        if ( requestedPulsesPerImmediatePulseRequest > 1 )
            m_immediatePulseTicketMax.Store( requestedPulsesPerImmediatePulseRequest );
        else
            m_immediatePulseTicketMax.Store( 1 );
        m_sendRegularPulses.Store( true );
    }
}

/*-------------------------------------------------------------------------*/

void
CTaskDelegator::RequestPeriodicPulses( CPulseGenerator& pulseGenerator    ,
                                       const UInt32 pulseDeltaInMilliSecs )

{GUCEF_TRACE;

    if ( &pulseGenerator == m_pulseGenerator.GetPointerAlways() )
    {
        // the cycle delay is the delegator thread's own state, it takes the request at its next cycle
        m_requestedPulseDeltaInMs.Store( pulseDeltaInMilliSecs );
        m_sendRegularPulses.Store( true );
        WakeUp();
    }
}

/*-------------------------------------------------------------------------*/

void
CTaskDelegator::RequestPulseInterval( CPulseGenerator& pulseGenerator    ,
                                      const UInt32 pulseDeltaInMilliSecs )
{GUCEF_TRACE;

    if ( &pulseGenerator == m_pulseGenerator.GetPointerAlways() )
    {
        // the cycle delay is the delegator thread's own state, it takes the request at its next cycle
        m_requestedPulseDeltaInMs.Store( pulseDeltaInMilliSecs );
        m_sendRegularPulses.Store( true );
        WakeUp();
    }
}

/*-------------------------------------------------------------------------*/

void
CTaskDelegator::RequestStopOfPeriodicUpdates( CPulseGenerator& pulseGenerator )
{GUCEF_TRACE;

    if ( &pulseGenerator == m_pulseGenerator.GetPointerAlways() )
    {
        m_sendRegularPulses.Store( false );
    }
}

/*-------------------------------------------------------------------------*/

bool
CTaskDelegator::OnThreadStart( void* taskData )
{GUCEF_TRACE;

    // the id as MT::GetCurrentThreadID() gives it, on this thread: that is what the pulse generator's users compare with
    // (on Linux GetThreadID() is the kernel thread id, a different number, kept beside it for display)
    MT::SThreadIds driverIds;
    MT::GetCurrentThreadIds( &driverIds );
    GUCEF_SYSTEM_THREAD_ID_CODE( m_driverSystemThreadId.Store( driverIds.systemThreadId ); )
    m_driverThreadId.Store( driverIds.threadId );
    m_pulseGenerator->SetPulseDriverThreadId( m_driverThreadId.Load() );

    // the thread is known as <pool>#<n>, in the thread info and at the level of the operating system; where the
    // system keeps only a few bytes of a name the pool name is cut so the number stays
    CThreadPoolRef threadPool( m_threadPool );
    if ( !threadPool.m_ptr.IsNULL() )
    {
        UInt32 sequence = threadPool.m_ptr->NextThreadSequenceNumber();
        m_threadSequence.Store( sequence );
        CString suffix = "#" + ToString( sequence );
        CString poolName = threadPool.m_ptr->GetThreadPoolName();
        UInt32 maxPoolNameBytes = GUCEF_MT_MAX_OS_THREAD_NAME_BYTES > suffix.Length() ? GUCEF_MT_MAX_OS_THREAD_NAME_BYTES - suffix.Length() : 0;
        if ( poolName.Length() > maxPoolNameBytes )
            poolName = poolName.SubstrToIndex( maxPoolNameBytes, true );
        CString osThreadName = poolName + suffix;
        MT::SetCurrentThreadName( osThreadName.C_String() );
    }

    ThreadStartedEventData id( GetThreadID() );
    NotifyObservers( ThreadStartedEvent, &id );
    return true;
}

/*-------------------------------------------------------------------------*/

void
CTaskDelegator::OnThreadStarted( void* taskData )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

void
CTaskDelegator::TaskCleanup( CTaskPtr task )
{GUCEF_TRACE;

    if ( !task.IsNULL() )
    {
        try
        {
            // decouple the bi-directional link with the delegator
            // important to avoid memory leaks
            CTaskConsumerPtr taskConsumer = task->GetTaskConsumer();
            if ( !taskConsumer.IsNULL() ) 
                taskConsumer->SetTaskDelegator( CTaskDelegatorPtr() );

            CThreadPoolRef threadPool( m_threadPool );
            if ( !threadPool.m_ptr.IsNULL() )
            {
                threadPool.m_ptr->TaskCleanup( task );
            }
            else
            {
                // the destructor of this delegator, which let go of m_threadPool, or the pool is gone
                CThreadPoolRef taskThreadPool( task->GetThreadPool() );
                if ( !taskThreadPool.m_ptr.IsNULL() )
                {
                    taskThreadPool.m_ptr->TaskCleanup( task );
                }
                else
                {
                    // no pool is left to break the bi-directional link of the task and its consumer
                    task->SetTaskConsumer( CTaskConsumerPtr() );
                    if ( !taskConsumer.IsNULL() )
                        taskConsumer->SetCurrentTask( CTaskPtr() );
                }
            }
        }
        catch ( const timeout_exception& )
        {
            GUCEF_EXCEPTION_LOG( LOGLEVEL_NORMAL, "TaskDelegator:TaskCleanup: caught timeout_exception while attempting to clean up task of type " + task->GetTaskType() +
                " with id " + ToString( task->GetTaskId() ) );
        }
        catch ( const std::exception& e )
        {
            GUCEF_EXCEPTION_LOG( LOGLEVEL_NORMAL, "TaskDelegator:TaskCleanup: caught std exception while attempting to process task of type " + task->GetTaskType() +
                " with id " + ToString( task->GetTaskId() ) + " - std what = " + CString( e.what() ) );
        }
    }
}

/*-------------------------------------------------------------------------*/

void
CTaskDelegator::GiveUpPlaceInThreadPool( void )
{GUCEF_TRACE;

    CThreadPoolRef threadPool( m_threadPool );
    if ( threadPool.m_ptr.IsNULL() )
        return;

    // First the mark, then the look at the queue: whoever queues a task does it the other way around, so one of the two
    // starts the worker
    Deactivate( false, false );
    if ( threadPool.m_ptr->AcceptsNewWork() && threadPool.m_ptr->m_taskQueue.HasMail() )
        threadPool.m_ptr->EnsureUsableWorkerThread();
}

/*-------------------------------------------------------------------------*/

bool
CTaskDelegator::CancelCurrentTask( UInt32 taskId )
{GUCEF_TRACE;

    // Only woken: the thread stops on the cancellation mark of the task it carries out (IsStopOfCurrentTaskRequested()).
    // A flag of the delegator set here could land after the task ended and stop the next task of the thread
    if ( GetCurrentTaskId() == taskId )
    {
        WakeUp();   // the task ends now, not at the next cycle
        return true;
    }
    return false;
}

/*-------------------------------------------------------------------------*/

bool
CTaskDelegator::IsStopOfCurrentTaskRequested( void ) const
{GUCEF_TRACE;

    // Asked on the delegator thread, which alone assigns m_task: it is the task being carried out
    if ( IsDeactivationRequested() )
        return true;
    return !m_task.IsNULL() && m_task->IsCancellationRequested();
}

/*-------------------------------------------------------------------------*/

bool
CTaskDelegator::FetchQueuedTask( void )
{GUCEF_TRACE;

    CTaskPtr task;
    CThreadPoolRef threadPool( m_threadPool );
    if ( !threadPool.m_ptr.IsNULL() && threadPool.m_ptr->GetQueuedTask( task ) && !task.IsNULL() )
    {
        SetCurrentTaskPtr( task );
        return true;
    }
    return false;
}

/*-------------------------------------------------------------------------*/

void
CTaskDelegator::SetCurrentTaskPtr( const CTaskPtr& task )
{GUCEF_TRACE;

    // the previous task is released after the lock: its destruction may take other locks
    CTaskPtr previous;
    {
        MT::CScopeMutex lock( m_currentTaskInfoLock );
        previous = m_task;
        m_task = task;
    }
}

/*-------------------------------------------------------------------------*/

void
CTaskDelegator::ReleaseCurrentTaskPtr( void )
{GUCEF_TRACE;

    CTaskPtr previous;
    {
        MT::CScopeMutex lock( m_currentTaskInfoLock );
        previous = m_task;
        m_task.Unlink();
    }
}

/*-------------------------------------------------------------------------*/

CTaskPtr
CTaskDelegator::CopyCurrentTaskPtr( void ) const
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_currentTaskInfoLock );
    return m_task;
}

/*-------------------------------------------------------------------------*/

bool
CTaskDelegator::WaitForQueuedTask( void )
{GUCEF_TRACE;

    // Without a task the thread waits until the pool queues one (CThreadPool wakes a waiting delegator,
    // WakeUpIfWaitingForTask()), at most IdleTaskWaitMs, instead of looking at the queue again after every cycle delay:
    // an idle worker thread wakes once per IdleTaskWaitMs, not 40 times per second. The flag is set before the queue is
    // looked at again, so a task queued in between is either found here or wakes the wait. Without a working
    // semaphore the cycle delay of the active object is the wait.
    // A post that is not for a task (a pulse request made before the thread ran, a request to stop) does not end the
    // wait of a thread that is not asked to stop: it looks at the queue and waits on, so that the cycle delay of the
    // active object, which a cycle that ends at once is followed by, never keeps a task queued meanwhile waiting
    if ( GUCEF_NULL == m_wakeUpSignal || IsDeactivationRequested() || m_threadPool.IsExpired() )
        return false;

    const UInt64 waitStartTicks = MT::PrecisionTickCount();
    bool haveTask = false;
    for ( ;; )
    {
        m_waitingForTask.Store( true );
        haveTask = FetchQueuedTask();
        if ( haveTask )
            break;

        const Float64 waitedMs = MT::PrecisionTimerTicksToMs( MT::PrecisionTickCount() - waitStartTicks );
        if ( waitedMs >= (Float64) IdleTaskWaitMs )
            break;

        // 0: a post was taken (a request made from now on posts again), 1: timed out, -1: no usable semaphore
        if ( 0 != m_wakeUpSignal->WaitOrTimeout( (UInt32) ( (Float64) IdleTaskWaitMs - waitedMs ) + 1 ) )
            break;
        m_wakeUpPosted.Store( false );

        // not counted as waiting while the queue is looked at for the task the post was for: the pool wakes another
        // thread for the next task, and a thread that took its task is not picked for it
        m_waitingForTask.Store( false );
        if ( IsDeactivationRequested() || IsPauseRequested() )
            break;
        haveTask = FetchQueuedTask();
        if ( haveTask )
            break;
    }
    m_waitingForTask.Store( false );
    if ( !haveTask )
        haveTask = !IsDeactivationRequested() && FetchQueuedTask();
    return haveTask;
}

/*-------------------------------------------------------------------------*/

bool
CTaskDelegator::WakeUpIfWaitingForTask( void )
{GUCEF_TRACE;

    bool waiting = true;
    if ( !m_waitingForTask.CompareExchangeStrong( waiting, false ) )
        return false;
    WakeUp();
    return true;
}

/*-------------------------------------------------------------------------*/

void
CTaskDelegator::OnDeactivationRequested( void )
{GUCEF_TRACE;

    // the wait for a task, or between the cycles of a task, ends now: the thread sees the request at once
    WakeUp();
}

/*-------------------------------------------------------------------------*/

bool
CTaskDelegator::OnThreadCycle( void* )
{GUCEF_TRACE;

    // the pool is gone: there is no work left for this thread, it ends
    if ( m_threadPool.IsExpired() )
        return true;

    ApplyRequestedPulseDelta();

    // A worker that finished a task looks at the queue again at once, as many times as there is work, and ends its
    // cycle in the wait for a queued task (WaitForQueuedTask()), never in the cycle delay of the active object: a task
    // queued while the worker sleeps that delay would wait it out, and the pool's wake-up only reaches a worker that
    // waits for a task. A request to stop or to pause is honoured between two tasks, as the active object does between
    // two cycles. Without a working semaphore the thread leaves after every task and the cycle delay is the wait
    bool haveTask = FetchQueuedTask() || WaitForQueuedTask();
    while ( haveTask )
    {
        try
        {
            bool attemptTimedOut = false;
            do
            {
                attemptTimedOut = false;
                try
                {
                    ProcessTask( m_task );
                }
                catch ( const timeout_exception& )
                {
                    GUCEF_EXCEPTION_LOG( LOGLEVEL_NORMAL, "TaskDelegator:OnThreadCycle: caught timeout_exception while attempting to process task of type " + m_task->GetTaskType() +
                        " with id " + ToString( m_task->GetTaskId() ) );
                    attemptTimedOut = true;
                }
            }
            while ( attemptTimedOut );
        }
        catch ( const std::exception& e )
        {
            CString errorMessage = "TaskDelegator:OnThreadCycle: caught std exception while attempting to process task of type " + m_task->GetTaskType() +
                " with id " + ToString( m_task->GetTaskId() ) + " - std what = " + CString( e.what() );
            GUCEF_EXCEPTION_LOG( LOGLEVEL_NORMAL, errorMessage );
            m_task->SetTaskStatus( TASKSTATUS_EXCEPTION_DURING_RUN );
            m_task->SetTaskStatusExtraInfo( errorMessage );
        }

        TaskCleanup( m_task );
        ReleaseCurrentTaskPtr();

        haveTask = GUCEF_NULL != m_wakeUpSignal && !IsDeactivationRequested() && !IsPauseRequested() &&
                   ( FetchQueuedTask() || WaitForQueuedTask() );
    }

    // Return false, this is an infinite task worker thread
    return false;
}

/*-------------------------------------------------------------------------*/

bool
CTaskDelegator::ProcessTask( CTaskPtr task )
{GUCEF_TRACE;

    bool returnStatus = false;
    bool taskWasFinished = false;

    ApplyRequestedPulseDelta();

    // Create local refs for the invocation duration to avoid external interference
    PulseGeneratorPtr pulseGenerator = m_pulseGenerator;
    CThreadPoolRef threadPoolRef( m_threadPool );
    ThreadPoolPtr& threadPool = threadPoolRef.m_ptr;
    if GUCEF_PREDICT_FALSE( pulseGenerator.IsNULL() || threadPool.IsNULL() || task.IsNULL()  )
        return false;

    // A task which was asked to cancel before we got to it never starts (IsStopOfCurrentTaskRequested())

    // At this point we should have a valid task which has a valid task consumer
    CTaskConsumerPtr taskConsumer = task->GetTaskConsumer();
    if GUCEF_PREDICT_FALSE( taskConsumer.IsNULL() )
        return false;

    // first establish the bi-directional link
    // this delegator is going to be the one to execute this task
    // This means the task is now assigned to the thread which is represented by this delegator
    taskConsumer->SetTaskDelegator( CreateBasicSharedPtr() );

    // optionally the task has associated task data which we can use to pass to the consumer
    // just keep a pointer here
    CICloneable* taskData = task->GetTaskData();

    // Now that the consumer is linked to the delegator wait until we are
    // given the signal that we are ready to begin operations
    while ( taskConsumer->GetIsInPhasedSetup() )
    {
        if ( !IsStopOfCurrentTaskRequested() )
        {
            pulseGenerator->WaitTillNextPulseWindow( 25 );
        }
        else
        {
            break;
        }
    }
    
    if ( !IsStopOfCurrentTaskRequested() )
    {
        // Now we go through the execution sequence within a cycle as if this
        // where a thread sequence
        m_consumerBusy = true;

        // Notify the thread pool directly
        task->SetTaskStatus( TASKSTATUS_STARTUP );
        threadPool->OnTaskStartup( task );
        SetCurrentTaskInfo( task );
        if ( taskConsumer->OnTaskStart( task ) )
        {
            task->SetTaskStatus( TASKSTATUS_RUNNING );
            taskConsumer->OnTaskStarted( task );

            // cycle the task as long as it is not "done"
            while ( !IsStopOfCurrentTaskRequested() )
            {
                try
                {
                    // the requests of other threads so far: one made from now on may come after the cycle looked at
                    // what it was asked to do, the cycle delay the task asks for then does not apply (see below)
                    UInt32 otherThreadRequestsBeforeCycle = m_otherThreadPulseRequests.Load();

                    // Perform a cycle directly and ask the task if we are done
                    if ( taskConsumer->OnTaskCycle( task ) )
                    {
                        // Task says we are done
                        taskWasFinished = true;
                        break;
                    }

                    // A ticket is taken before the pulse, not after it: a request made while the pulse is delivered
                    // (by a handler of the pulse or by another thread meanwhile) hands out a ticket of its own, which
                    // is left for the next cycle. Only this thread takes tickets, others only hand them out
                    bool tookTicket = false;
                    Int32 tickets = m_immediatePulseTickets.Load();
                    while ( tickets > 0 && !tookTicket )
                        tookTicket = m_immediatePulseTickets.CompareExchangeStrong( tickets, tickets - 1 );

                    if ( tookTicket || m_sendRegularPulses.Load() )
                        SendDriverPulse( *pulseGenerator.GetPointerAlways() );

                    if ( m_immediatePulseTickets.Load() > 0 )
                    {
                        // tickets are left (more pulses per request, or a request made during the pulse): the next
                        // cycle comes without a wait
                    }
                    else
                    {
                        // Per cycle we allow external deferment of the next cycle which is distinct from the minimum cycle delta
                        // this allows others or the task logic itself to throttle and 'back off' on a per cycle basis as needed
                        UInt32 taskRequestedCycleDelayInMs = m_taskRequestedCycleDelayInMs.Load();

                        // An immediate pulse request of another thread made while the cycle ran overrides the delay, as one
                        // made during the delay does: the task may have looked at its input before the request was made
                        // (work queued, then the request). Its ticket was taken by the pulse above and its wake-up post ends
                        // only the first wait, so without this the request waited for the whole delay. The wait before the
                        // next cycle is then that of a cycle without a requested delay (the post of the request ends it)
                        if ( taskRequestedCycleDelayInMs > 0 && otherThreadRequestsBeforeCycle != m_otherThreadPulseRequests.Load() )
                        {
                            m_taskRequestedCycleDelayInMs.Store( 0 );
                            taskRequestedCycleDelayInMs = 0;
                        }
                        if ( taskRequestedCycleDelayInMs > 0 && taskRequestedCycleDelayInMs > m_minimalCycleDeltaInMilliSecs )
                        {
                            UInt32 timeLeftToWait = taskRequestedCycleDelayInMs;
                            while ( !IsStopOfCurrentTaskRequested() && timeLeftToWait >= m_minimalCycleDeltaInMilliSecs )
                            {
                                UInt32 elapsedWaitTimeInMilliSecs = 0;
                                if ( !m_sendRegularPulses.Load() && GUCEF_NULL != m_wakeUpSignal )
                                {
                                    // no periodic pulses are asked for: nothing to do before the delay is over but to
                                    // answer a request (WakeUp() ends the wait), so the thread sleeps the whole delay
                                    // instead of waking at every pulse window of its pulse generator
                                    UInt64 waitStart = MT::PrecisionTickCount();
                                    if ( 0 == m_wakeUpSignal->WaitOrTimeout( timeLeftToWait ) )
                                        m_wakeUpPosted.Store( false );
                                    elapsedWaitTimeInMilliSecs = (UInt32) MT::PrecisionTimerTicksToMs( MT::PrecisionTickCount() - waitStart );
                                }
                                else
                                    WaitTillNextPulseWindowOrWakeUp( *pulseGenerator, m_minimalCycleDeltaInMilliSecs, timeLeftToWait, &elapsedWaitTimeInMilliSecs );

                                Int64 timeLeftToWaitResult = ((Int64)timeLeftToWait) - elapsedWaitTimeInMilliSecs;
                                if ( timeLeftToWaitResult < m_minimalCycleDeltaInMilliSecs )
                                    timeLeftToWait = 0;
                                else
                                    timeLeftToWait = (UInt32) timeLeftToWaitResult;

                                // While we don't trigger OnTaskCycle for an extended period, we do still send out out driver pulses
                                // This is because pulses are more rudimentary on not per se tied to task cycles explicitly
                                // for example timer implementations may depend on it for additional processing time management
                                if ( m_sendRegularPulses.Load() )
                                    SendDriverPulse( *pulseGenerator.GetPointerAlways() );

                                // Any immediate pulse requests cause us to bust out of the extended cycle delay as it counts as an override
                                if ( m_immediatePulseTickets.Load() > 0 )
                                    break;
                            }
                            m_taskRequestedCycleDelayInMs.Store( 0 );
                        }
                        else
                        {
                            // periodic pulses asked for at a shorter interval than the minimal cycle delta are given
                            // at that interval: the requests are made for it (a protocol thread waiting for frames)
                            UInt32 minimalCycleDelta = m_minimalCycleDeltaInMilliSecs;
                            UInt32 requestedPulseDelta = m_requestedPulseDeltaInMs.Load();
                            if ( m_sendRegularPulses.Load() && 0 != requestedPulseDelta && requestedPulseDelta < minimalCycleDelta )
                                minimalCycleDelta = requestedPulseDelta;
                            // a pulse request of another thread ends the wait: a dedicated protocol task answers a
                            // frame from another thread at once instead of at its next cycle
                            WaitTillNextPulseWindowOrWakeUp( *pulseGenerator, minimalCycleDelta, 1000, GUCEF_NULL );
                        }
                    }
                }
                catch ( const timeout_exception& )
                {                
                    GUCEF_EXCEPTION_LOG( LOGLEVEL_NORMAL, "TaskDelegator: caught timeout_exception while attempting to carry out a cycle for task of type " + task->GetTaskType() + " with id " + ToString( task->GetTaskId() ) );

                    // if we timed out whatever async thing we were trying to do, 
                    // just try again next round
                }
            }

            taskConsumer->OnTaskEnding( task, false );
            task->SetTaskStatus( taskWasFinished ? TASKSTATUS_FINISHED : ( task->IsCancellationRequested() ? TASKSTATUS_CANCELLED : TASKSTATUS_STOPPED ) );
            taskConsumer->OnTaskEnded( task, false );            

            if ( !threadPool.IsNULL() )
            {
                // Notify the thread pool directly
                threadPool->OnTaskFinished( task );
            }
            returnStatus = true;
        }
        else
        {
            task->SetTaskStatus( TASKSTATUS_STARTUP_FAILED );
            taskConsumer->OnTaskStartupFailed( task );

            if ( !threadPool.IsNULL() )
            {
                // Notify the thread pool directly
                threadPool->OnTaskStartupFailed( task );
            }
        }
        m_consumerBusy = false;    
        ClearCurrentTaskInfo();
    }
    else
    {
        task->SetTaskStatus( task->IsCancellationRequested() ? TASKSTATUS_CANCELLED : TASKSTATUS_STOPPED );
        
        // We never even got to start the consumer's work
        // not an error, just an efficiency thing so we still return success
        if ( !threadPool.IsNULL() )
        {
            // Notify the thread pool directly
            threadPool->OnTaskStoppedBeforeStart( task );
        }
        returnStatus = true;
    }
    return returnStatus;
}

/*-------------------------------------------------------------------------*/

void
CTaskDelegator::ApplyRequestedPulseDelta( void )
{GUCEF_TRACE;

    UInt32 requestedPulseDeltaInMs = m_requestedPulseDeltaInMs.Load();
    if ( 0 != requestedPulseDeltaInMs )
        m_delayInMilliSecs = requestedPulseDeltaInMs;
}

/*-------------------------------------------------------------------------*/

void
CTaskDelegator::WakeUp( void )
{GUCEF_TRACE;

    // without a working semaphore the delegator waits with a plain delay and takes the request at its next cycle
    if ( GUCEF_NULL == m_wakeUpSignal )
        return;
    if ( MT::GetCurrentThreadID() == m_driverThreadId.Load() )
        return;

    // one post at a time: requests that come while a post waits to be taken need none of their own, the delegator
    // thread looks at all requests after it took it, so the semaphore never counts more than 1
    bool notPosted = false;
    if ( m_wakeUpPosted.CompareExchangeStrong( notPosted, true ) )
    {
        if ( !m_wakeUpSignal->Post() )
            m_wakeUpPosted.Store( false );
    }
}

/*-------------------------------------------------------------------------*/

void
CTaskDelegator::WaitTillNextPulseWindowOrWakeUp( CPulseGenerator& pulseGenerator       ,
                                                 UInt32 forcedMinimalDeltaInMilliSecs  ,
                                                 UInt32 desiredMaximumDeltaInMilliSecs ,
                                                 UInt32* elapsedTimeInMilliSecs        )
{GUCEF_TRACE;

    UInt32 timeLeftToWaitInMs = pulseGenerator.GetTimeTillNextPulseWindowInMilliSecs( forcedMinimalDeltaInMilliSecs, desiredMaximumDeltaInMilliSecs );
    if ( 0 == timeLeftToWaitInMs )
        return; // Time's up already

    // without a working semaphore (CTaskManager::IsTaskDelegatorWakeUpAvailable()) the wait is the plain delay it was before
    Int32 waitResult = GUCEF_NULL != m_wakeUpSignal ? m_wakeUpSignal->WaitOrTimeout( timeLeftToWaitInMs ) : -1;
    if ( 0 == waitResult )
    {
        // taken: a request made from now on posts again
        m_wakeUpPosted.Store( false );
    }
    else
    if ( 0 > waitResult )
    {
        // without a working semaphore the wait is the plain delay it was before
        MT::PrecisionDelay( timeLeftToWaitInMs );
    }

    if ( GUCEF_NULL != elapsedTimeInMilliSecs )
    {
        *elapsedTimeInMilliSecs = (UInt32) pulseGenerator.GetActualPulseDeltaInMilliSecs();
    }
}

/*-------------------------------------------------------------------------*/

void
CTaskDelegator::RequestTaskCycleDelayInMs( UInt32 requestedDelayInMs )
{GUCEF_TRACE;

    m_taskRequestedCycleDelayInMs.Store( requestedDelayInMs );
}

/*-------------------------------------------------------------------------*/

void
CTaskDelegator::OnThreadPausedForcibly( void* taskdata )
{GUCEF_TRACE;

    ThreadPausedEventData id( GetThreadID() );
    if ( !NotifyObservers( ThreadPausedEvent, &id ) ) return;

    CTaskPtr task = CopyCurrentTaskPtr();
    if ( !task.IsNULL() )
    {
        CTaskConsumerPtr taskConsumer = task->GetTaskConsumer();
        if ( !taskConsumer.IsNULL() )
        {
            task->SetTaskStatus( TASKSTATUS_PAUSED );
            taskConsumer->OnTaskPaused( task, true );

            CThreadPoolRef threadPool( m_threadPool );
            if ( !threadPool.m_ptr.IsNULL() )
            {
                // Notify the thread pool directly
                threadPool.m_ptr->OnTaskPaused( task );
            }
        }
    }
}

/*-------------------------------------------------------------------------*/

void
CTaskDelegator::OnThreadResumed( void* taskdata )
{GUCEF_TRACE;

    ThreadResumedEventData id( GetThreadID() );
    if ( !NotifyObservers( ThreadResumedEvent, &id ) ) return;

    CTaskPtr task = CopyCurrentTaskPtr();
    if ( !task.IsNULL() )
    {
        CTaskConsumerPtr taskConsumer = task->GetTaskConsumer();
        if ( !taskConsumer.IsNULL() )
        {        
            CThreadPoolRef threadPool( m_threadPool );
            if ( !threadPool.m_ptr.IsNULL() )
            {
                // Notify the thread pool directly
                threadPool.m_ptr->OnTaskResumed( task );
            }

            task->SetTaskStatus( TASKSTATUS_RESUMED );
            taskConsumer->OnTaskResumed( task );
        }
    }
}

/*-------------------------------------------------------------------------*/

void
CTaskDelegator::OnThreadEnding( void* taskdata    ,
                                bool willBeForced )
{GUCEF_TRACE;

    // This is invoked from a different thread than the thread represented by the TaskDelegator
    CTaskPtr task = CopyCurrentTaskPtr();
    if ( !task.IsNULL() )
    {
        CTaskConsumerPtr taskConsumer = task->GetTaskConsumer();
        if ( !taskConsumer.IsNULL() )
        {
            taskConsumer->OnTaskEnding( task, willBeForced );
        }
    }
}

/*-------------------------------------------------------------------------*/

void
CTaskDelegator::OnThreadEnded( void* taskdata ,
                               bool forced    )
{GUCEF_TRACE;

    // if we get here and the m_consumerBusy flag is set then the task was killed
    // and we did not finish whatever the consumer was doing gracefully
    // We should give the consumer a chance to cleanup
    CTaskPtr task = CopyCurrentTaskPtr();
    if ( !task.IsNULL() )
    {
        CTaskConsumerPtr taskConsumer = task->GetTaskConsumer();
        if ( !taskConsumer.IsNULL() )
        {
            TTaskStatus taskStatusBeforeEnd = taskConsumer->GetTaskStatus();
            if ( !( TASKSTATUS_STOPPED == taskStatusBeforeEnd   ||
                    TASKSTATUS_CANCELLED == taskStatusBeforeEnd ||
                    TASKSTATUS_FINISHED == taskStatusBeforeEnd  ) )
            {
                taskConsumer->SetTaskStatus( task->IsCancellationRequested() ? TASKSTATUS_CANCELLED : TASKSTATUS_STOPPED );
            }
        
            taskConsumer->OnTaskEnded( task, m_consumerBusy );

            CThreadPoolRef threadPool( m_threadPool );
            if ( !threadPool.m_ptr.IsNULL() )
                threadPool.m_ptr->RemoveConsumer( task->GetTaskConsumer().GetPointerAlways() );
            taskConsumer->SetTaskDelegator( CTaskDelegatorPtr() );
        }
    }

    // the thread is gone: a thread made later may get the same id, it must not pass for the driver of the pulse generator
    m_driverThreadId.Store( 0 );
    GUCEF_SYSTEM_THREAD_ID_CODE( m_driverSystemThreadId.Store( 0 ); )
    PulseGeneratorPtr pulseGenerator = m_pulseGenerator;
    if ( !pulseGenerator.IsNULL() )
        pulseGenerator->SetPulseDriverThreadId( 0 );

    if ( forced )
    {
        ThreadFinishedEventData id( GetThreadID() );
        NotifyObservers( ThreadKilledEvent, &id );
    }
    else
    {
        ThreadFinishedEventData id( GetThreadID() );
        NotifyObservers( ThreadFinishedEvent, &id );
    }
}

/*-------------------------------------------------------------------------*/

CTaskConsumerPtr
CTaskDelegator::GetTaskConsumer( void ) const
{GUCEF_TRACE;

    CTaskPtr task = CopyCurrentTaskPtr();
    if ( !task.IsNULL() )
        return task->GetTaskConsumer();
    return CTaskConsumerPtr();
}

/*-------------------------------------------------------------------------*/

bool 
CTaskDelegator::HasTaskData( UInt32 taskId ) const
{GUCEF_TRACE;

    CTaskPtr task = CopyCurrentTaskPtr();
    if ( !task.IsNULL() )
    {    
        if ( taskId == task->GetTaskId() )
            return GUCEF_NULL != task->GetTaskData();
    }
    return false;
}

/*-------------------------------------------------------------------------*/

CTaskPtr
CTaskDelegator::GetCurrentTask( void ) const
{GUCEF_TRACE;

    return CopyCurrentTaskPtr();
}

/*-------------------------------------------------------------------------*/

CTask::TIntegerTypeUsedForTaskId
CTaskDelegator::GetCurrentTaskId( void ) const
{GUCEF_TRACE;

    CTaskPtr task = CopyCurrentTaskPtr();
    if ( !task.IsNULL() )
    {    
        return task->GetTaskId();
    }
    return 0;
}

/*-------------------------------------------------------------------------*/

bool
CTaskDelegator::GetThreadInfo( CThreadInfo& info ) const
{GUCEF_TRACE;

    info.SetThreadId( GetThreadID() );
    info.SetThreadStatus( GetThreadStatus() );

    UInt32 sequence = m_threadSequence.Load();
    if ( 0 != sequence )
    {
        CThreadPoolRef threadPool( m_threadPool );
        if ( !threadPool.m_ptr.IsNULL() )
            info.SetThreadName( threadPool.m_ptr->GetThreadPoolName() + "#" + ToString( sequence ) );
    }

    // what the delegator thread noted of its current task: m_task itself is not read here, that thread assigns it
    {
        MT::CScopeMutex lock( m_currentTaskInfoLock );
        info.SetCurrentTaskId( m_currentTaskInfoId );
        info.SetCurrentTaskTypeName( m_currentTaskInfoType );
        info.SetBusySinceMs( m_currentTaskInfoBusySinceMs );
    }
        
    UInt64 affinityMask = 0;
    UInt32 affinityMaskSize = sizeof(affinityMask);
    if ( GetCpuAffinityMask( affinityMaskSize, &affinityMask, affinityMaskSize ) )
    {
        info.SetThreadAffinityMask( affinityMask );
    }
    else
    {
        info.SetThreadAffinityMask( 0 );
    }

    UInt32 threadCpuId = 0;
    if ( GetCpuAffinityByCpuId( threadCpuId ) )
    {
        info.SetThreadAffinityByCpuId( threadCpuId );
    }
    else
    {
        info.SetThreadAffinityByCpuId( 0 );
    }

    return true;
}

/*-------------------------------------------------------------------------*/

void
CTaskDelegator::SetCurrentTaskInfo( const CTaskPtr& task )
{GUCEF_TRACE;

    // the task getters take the task lock, which is taken before this leaf lock and not after it
    UInt32 taskId = task->GetTaskId();
    CString taskType = task->GetTaskType();
    UInt64 startedAtMs = task->GetStartedAtMs();

    MT::CScopeMutex lock( m_currentTaskInfoLock );
    m_currentTaskInfoId = taskId;
    m_currentTaskInfoType = taskType;
    m_currentTaskInfoBusySinceMs = startedAtMs;
}

/*-------------------------------------------------------------------------*/

void
CTaskDelegator::ClearCurrentTaskInfo( void )
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_currentTaskInfoLock );
    m_currentTaskInfoId = 0;
    m_currentTaskInfoType.Clear();
    m_currentTaskInfoBusySinceMs = 0;
}

/*-------------------------------------------------------------------------*/

const MT::CILockable*
CTaskDelegator::AsLockable( void ) const
{GUCEF_TRACE;

    return static_cast< const MT::CActiveObject* >( this );
}

/*-------------------------------------------------------------------------*/

MT::TLockStatus
CTaskDelegator::Lock( UInt32 lockWaitTimeoutInMs ) const
{GUCEF_TRACE;

    return MT::CActiveObject::Lock( lockWaitTimeoutInMs );
}

/*-------------------------------------------------------------------------*/

MT::TLockStatus
CTaskDelegator::Unlock( void ) const
{GUCEF_TRACE;

    return MT::CActiveObject::Unlock();
}

/*-------------------------------------------------------------------------*/

TThreadId
CTaskDelegator::GetPulseDriverThreadId( void ) const
{GUCEF_TRACE;

    // 0 until the delegator thread runs (OnThreadStart()) and once it ended. GetThreadID() is no fallback for the time
    // before that: it is the operating system's id of the thread, a different number than MT::GetCurrentThreadID()
    return m_driverThreadId.Load();
}
/*-------------------------------------------------------------------------*/

TSystemThreadId
CTaskDelegator::GetPulseDriverSystemThreadId( void ) const
{GUCEF_TRACE;

    return GUCEF_SYSTEM_THREAD_ID_OR_THREAD_ID( m_driverSystemThreadId.Load(), m_driverThreadId.Load() );
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace CORE */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
