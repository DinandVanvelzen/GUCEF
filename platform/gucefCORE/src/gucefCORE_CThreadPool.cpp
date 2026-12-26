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
#include "gucefMT_dvmtoswrap.h"
#define GUCEF_MT_DVMTOSWRAP_H
#endif /* GUCEF_MT_DVMTOSWRAP_H ? */

#ifndef GUCEF_CORE_DVOSWRAP_H
#include "DVOSWRAP.h"
#define GUCEF_CORE_DVOSWRAP_H
#endif /* GUCEF_CORE_DVOSWRAP_H ? */

#ifndef GUCEF_MT_CSCOPEMUTEX_H
#include "gucefMT_CScopeMutex.h"
#define GUCEF_MT_CSCOPEMUTEX_H
#endif /* GUCEF_MT_CSCOPEMUTEX_H ? */

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#ifndef GUCEF_CORE_CCOREGLOBAL_H
#include "gucefCORE_CCoreGlobal.h"
#define GUCEF_CORE_CCOREGLOBAL_H
#endif /* GUCEF_CORE_CCOREGLOBAL_H ? */

#ifndef GUCEF_CORE_CTASKMANAGER_H
#include "gucefCORE_CTaskManager.h"
#define GUCEF_CORE_CTASKMANAGER_H
#endif /* GUCEF_CORE_CTASKMANAGER_H ? */

#ifndef GUCEF_CORE_CGUCEFAPPLICATION_H
#include "CGUCEFApplication.h"
#define GUCEF_CORE_CGUCEFAPPLICATION_H
#endif /* GUCEF_CORE_CGUCEFAPPLICATION_H ? */

#ifndef GUCEF_CORE_CSINGLETASKDELEGATOR_H
#include "gucefCORE_CSingleTaskDelegator.h"
#define GUCEF_CORE_CSINGLETASKDELEGATOR_H
#endif /* GUCEF_CORE_CSINGLETASKDELEGATOR_H ? */

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#include "gucefCORE_CThreadPool.h"

#ifndef GUCEF_CORE_CIMONOTONICCLOCK_H
#include "gucefCORE_CIMonotonicClock.h"
#define GUCEF_CORE_CIMONOTONICCLOCK_H
#endif /* GUCEF_CORE_CIMONOTONICCLOCK_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace CORE {

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

/** Counts the calling thread for the life of the scope, however the scope is left */
class CThreadCountScope
{
    public:

    explicit CThreadCountScope( MT::CTAtomic< UInt32 >& counter )
        : m_counter( counter )
    {GUCEF_TRACE;

        ++m_counter;
    }

    ~CThreadCountScope()
    {GUCEF_TRACE;

        --m_counter;
    }

    private:

    MT::CTAtomic< UInt32 >& m_counter;

    CThreadCountScope( const CThreadCountScope& src );              /**< not implemented */
    CThreadCountScope& operator=( const CThreadCountScope& src );   /**< not implemented */
};

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      GLOBAL VARS                                                        //
//                                                                         //
//-------------------------------------------------------------------------*/

const CString CThreadPool::ClassTypeName = "GUCEF::CORE::CThreadPool";

static const Int32 TaskOfFactoryEndTimeoutInMs = 30000;      /**< how long unregistering a consumer factory waits for the tasks of its consumers to end */
static const Int32 ConsumerReferenceTimeoutInMs = 1000;      /**< how long it waits after that for references to a consumer to go */

const CEvent CThreadPool::ThreadKilledEvent = "GUCEF::CORE::CThreadPool::ThreadKilledEvent";
const CEvent CThreadPool::ThreadStartedEvent = "GUCEF::CORE::CThreadPool::ThreadStartedEvent";
const CEvent CThreadPool::ThreadPausedEvent = "GUCEF::CORE::CThreadPool::ThreadPausedEvent";
const CEvent CThreadPool::ThreadResumedEvent = "GUCEF::CORE::CThreadPool::ThreadResumedEvent";
const CEvent CThreadPool::ThreadFinishedEvent = "GUCEF::CORE::CThreadPool::ThreadFinishedEvent";

const CEvent CThreadPool::TaskQueuedEvent = "GUCEF::CORE::CThreadPool::TaskQueuedEvent";
const CEvent CThreadPool::TaskStartupEvent = "GUCEF::CORE::CThreadPool::TaskStartupEvent";
const CEvent CThreadPool::TaskStartedEvent = "GUCEF::CORE::CThreadPool::TaskStartedEvent";
const CEvent CThreadPool::TaskStartupFailedEvent = "GUCEF::CORE::CThreadPool::TaskStartupFailedEvent";
const CEvent CThreadPool::TaskKilledEvent = "GUCEF::CORE::CThreadPool::TaskKilledEvent";
const CEvent CThreadPool::TaskStoppedEvent = "GUCEF::CORE::CThreadPool::TaskStoppedEvent";
const CEvent CThreadPool::TaskPausedEvent = "GUCEF::CORE::CThreadPool::TaskPausedEvent";
const CEvent CThreadPool::TaskResumedEvent = "GUCEF::CORE::CThreadPool::TaskResumedEvent";
const CEvent CThreadPool::TaskFinishedEvent = "GUCEF::CORE::CThreadPool::TaskFinishedEvent";

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

void
CThreadPool::RegisterEvents( void )
{GUCEF_TRACE;

    ThreadKilledEvent.Initialize();
    ThreadStartedEvent.Initialize();
    ThreadPausedEvent.Initialize();
    ThreadResumedEvent.Initialize();
    ThreadFinishedEvent.Initialize();

    TaskQueuedEvent.Initialize();
    TaskStartupEvent.Initialize();
    TaskStartedEvent.Initialize();
    TaskStartupFailedEvent.Initialize();
    TaskKilledEvent.Initialize();
    TaskStoppedEvent.Initialize();
    TaskPausedEvent.Initialize();
    TaskResumedEvent.Initialize();
    TaskFinishedEvent.Initialize();
}

/*-------------------------------------------------------------------------*/

CThreadPool::CThreadPool( PulseGeneratorPtr threadPoolPulseContext ,
                          const CString& poolName                  )
    : CTSGNotifier( threadPoolPulseContext, true, false )
    , CTSharedPtrCreator< CThreadPool, MT::CMutex >( this )
    , CTDynamicDestructorBase< CThreadPool >()
    , m_poolName( poolName )
    , m_consumerFactory()
    , m_desiredMaxTotalNrOfThreads( -1 )
    , m_desiredMinNrOfWorkerThreads( 0 )
    , m_taskQueue()
    , m_inUseTaskObjs()
    , m_allTaskObjs( TTaskObjFreeList::REUSE_OBJECT_VIA_CLEAR_METHOD_IF_AVAILABLE )
    , m_freeTaskConsumers()
    , m_taskDedicatedDelegators()
    , m_retiredDelegators()
    , m_taskGenericDelegators()
    , m_acceptNewWork( 1 )
    , m_allowAppThreadToWork( false )
    , m_queuedTotal( 0 )
    , m_startedTotal( 0 )
    , m_finishedTotal( 0 )
    , m_failedTotal( 0 )
    , m_cancelledTotal( 0 )
    , m_killedTotal( 0 )
    , m_cumulativeQueueWaitMs( 0 )
    , m_cumulativeRunMs( 0 )
    , m_runningTasks( 0 )
    , m_threadSequence( 0 )
    , m_consumersBeingLinked( 0 )
    , m_activeTaskClearCount( 0 )
{GUCEF_TRACE;

    RegisterEvents();

    CCoreGlobal::Instance()->GetApplication().Subscribe( &AsObserver(), CGUCEFApplication::AppShutdownEvent );
}

/*-------------------------------------------------------------------------*/

CThreadPool::~CThreadPool( void )
{GUCEF_TRACE;
    
    m_acceptNewWork.Store( 0, MT::MEMORDER_RELAXED );
    if ( !NotifyObservers( DestructionEvent ) )
        return;

    m_taskQueue.SetAcceptsNewMail( false );

    // The delegators refer to this pool weakly, their threads can still run: they are stopped, joined and released
    // without our lock held (an ending thread and a delegator's destruction notify this pool). A thread of this pool
    // never gets here: DestroyObject() defers deletion to the task manager if called from a pool thread or task clear
    TTaskDelegatorSet delegators;
    {
        MT::CObjectScopeLock lock( this );
        delegators.insert( m_taskGenericDelegators.begin(), m_taskGenericDelegators.end() );
        delegators.insert( m_taskDedicatedDelegators.begin(), m_taskDedicatedDelegators.end() );
        delegators.insert( m_retiredDelegators.begin(), m_retiredDelegators.end() );
        m_taskGenericDelegators.clear();
        m_taskDedicatedDelegators.clear();
        m_retiredDelegators.clear();
    }
    TTaskDelegatorSet::iterator i = delegators.begin();
    while ( i != delegators.end() )
    {
        // Kill the task
        TTaskDelegatorBasicPtr delegator = (*i);
        delegator->Deactivate( true, true );
        ++i;
    }
    delegators.clear();
}

/*-------------------------------------------------------------------------*/

CThreadPool::ThreadPoolPtr
CThreadPool::Create( PulseGeneratorPtr threadPoolPulseContext ,
                     const CString& poolName                  )
{GUCEF_TRACE;

    CThreadPool* threadPool = GUCEF_NEW CThreadPool( threadPoolPulseContext, poolName );
    ThreadPoolPtr ptr( threadPool, static_cast< CTDynamicDestructorBase< CThreadPool >* >( threadPool ), threadPool );
    threadPool->m_self = ptr;
    return ptr;
}

/*-------------------------------------------------------------------------*/

void
CThreadPool::DestroyObject( CThreadPool* objectToBeDestroyed ) const
{GUCEF_TRACE;

    if ( GUCEF_NULL == objectToBeDestroyed )
        return;

    if ( objectToBeDestroyed->IsCallingThreadOfThisPool() || objectToBeDestroyed->HasActiveTaskClear() )
    {
        CCoreGlobal::Instance()->GetTaskManager().DeferThreadPoolDeletion( objectToBeDestroyed );
        return;
    }

    GUCEF_DELETE objectToBeDestroyed;
}

/*-------------------------------------------------------------------------*/

void
CThreadPool::BeginTaskClear( void )
{GUCEF_TRACE;

    ++m_activeTaskClearCount;
}

/*-------------------------------------------------------------------------*/

void
CThreadPool::EndTaskClear( void )
{GUCEF_TRACE;

    --m_activeTaskClearCount;
}

/*-------------------------------------------------------------------------*/

bool
CThreadPool::HasActiveTaskClear( void ) const
{GUCEF_TRACE;

    return 0 != m_activeTaskClearCount.Load( MT::MEMORDER_ACQUIRE );
}

/*-------------------------------------------------------------------------*/

CThreadPool::ThreadPoolPtr
CThreadPool::CreateBasicSharedPtr( CThreadPool* dummyForCppNameMangling ) const
{GUCEF_TRACE;

    return m_self.GetSharedPtr();
}

/*-------------------------------------------------------------------------*/

const CString&
CThreadPool::GetClassTypeName( void ) const
{GUCEF_TRACE;

    return ClassTypeName;
}

/*-------------------------------------------------------------------------*/

void
CThreadPool::SetAllowMainApplicationThreadToPickUpQueuedTasks( bool allowAppThreadToWork )
{GUCEF_TRACE;

    m_allowAppThreadToWork = allowAppThreadToWork;
    SetPropagatePulseEvent( m_allowAppThreadToWork );
}

/*-------------------------------------------------------------------------*/

bool
CThreadPool::GetAllowMainApplicationThreadToPickUpQueuedTasks( void ) const
{GUCEF_TRACE;

    return m_allowAppThreadToWork;
}

/*-------------------------------------------------------------------------*/

UInt32
CThreadPool::CarryOutQueuedTasksIfAny( UInt32 maxTasks )
{GUCEF_TRACE;

    for ( UInt32 i=0; i<maxTasks; ++i )
    {
        CTaskPtr task;
        if ( GetQueuedTask( task ) )
        {
            // The delegator hands out shared pointers to itself while it runs the task (the consumer links back to it),
            // so it has to be shared pointer owned like the other delegators: one on the stack would be deleted by them
            CSingleTaskDelegator* rawExecutor = GUCEF_NEW CSingleTaskDelegator( CreateSharedPtr(), task );
            CTaskDelegatorPtr singleTaskExecutor( rawExecutor->CreateSharedPtr() );
            rawExecutor->ExecuteTaskFromCallingThread();
        }
        else
        {
            return i;
        }
    }
    return maxTasks;
}

/*-------------------------------------------------------------------------*/

void
CThreadPool::RemoveDelegator( CNotifier* notifier )
{GUCEF_TRACE;

    // This runs while we handle the delegator's own event, with our lock held, so it is retired here instead of
    // released: releasing it here would destroy it from within that event handling
    // See ReleaseRetiredDelegators()
    MT::CObjectScopeLock lock( this );
    TTaskDelegatorSet::iterator i = m_taskDedicatedDelegators.begin();
    while ( i != m_taskDedicatedDelegators.end() )
    {
        if ( static_cast< const CNotifier* >( (*i).GetPointerAlways() ) == notifier )
        {
            m_retiredDelegators.insert( (*i) );
            m_taskDedicatedDelegators.erase( i );
            return;
        }
        ++i;
    }
    i = m_taskGenericDelegators.begin();
    while ( i != m_taskGenericDelegators.end() )
    {
        if ( static_cast< const CNotifier* >( (*i).GetPointerAlways() ) == notifier )
        {
            m_retiredDelegators.insert( (*i) );
            m_taskGenericDelegators.erase( i );
            return;
        }
        ++i;
    }
}

/*-------------------------------------------------------------------------*/

void
CThreadPool::ReleaseRetiredDelegators( void )
{GUCEF_TRACE;

    TTaskDelegatorSet retiredDelegators;
    {
        MT::CObjectScopeLock lock( this );
        retiredDelegators.swap( m_retiredDelegators );

        // A delegator that was set up but not started has no ended thread, it stays
        TTaskDelegatorSet* delegatorSets[ 2 ] = { &m_taskDedicatedDelegators, &m_taskGenericDelegators };
        for ( UInt32 s=0; s<2; ++s )
        {
            TTaskDelegatorSet& delegators = *delegatorSets[ s ];
            TTaskDelegatorSet::iterator i = delegators.begin();
            while ( i != delegators.end() )
            {
                if ( !(*i).IsNULL() && (*i)->HasThreadEnded() )
                {
                    retiredDelegators.insert( (*i) );
                    delegators.erase( i++ );
                    continue;
                }
                ++i;
            }
        }
    }
    // the delegators are released here, outside of our lock
}

/*-------------------------------------------------------------------------*/

bool
CThreadPool::StopThreadsAndReleaseDelegators( Int32 timeoutInMs )
{GUCEF_TRACE;

    const bool callerIsThreadOfThisPool = IsCallingThreadOfThisPool();

    // The flag is cleared and the threads are asked to stop under our lock: the setup of a task checks the flag under
    // this lock before it adds a delegator, so the delegators copied here are all there will be
    TTaskDelegatorSet delegators;
    {
        MT::CObjectScopeLock lock( this );
        m_acceptNewWork.Store( 0, MT::MEMORDER_RELAXED );
        EnforceDesiredNrOfThreads( 0, 0, true );

        delegators.insert( m_taskGenericDelegators.begin(), m_taskGenericDelegators.end() );
        delegators.insert( m_taskDedicatedDelegators.begin(), m_taskDedicatedDelegators.end() );
        delegators.insert( m_retiredDelegators.begin(), m_retiredDelegators.end() );
    }

    // The waits join the threads, without any lock of ours held: an ending thread takes our lock (TaskCleanup(),
    // RemoveConsumer()) and the pulse thread takes it to deliver the end (RemoveDelegator())
    bool allThreadsEnded = true;
    if ( callerIsThreadOfThisPool )
    {
        GUCEF_WARNING_LOG( LOGLEVEL_NORMAL, "ThreadPool(" + m_poolName + "):StopThreadsAndReleaseDelegators: Called from a thread of this pool, the threads are asked to stop but not waited for" );
        allThreadsEnded = false;
    }
    else
    {
        const UInt64 waitStartTicks = MT::PrecisionTickCount();
        TTaskDelegatorSet::iterator i = delegators.begin();
        while ( i != delegators.end() )
        {
            Float64 waitedMs = MT::PrecisionTimerTicksToMs( MT::PrecisionTickCount() - waitStartTicks );
            Int32 remainingMs = timeoutInMs - (Int32) waitedMs;
            if ( remainingMs < 0 )
                remainingMs = 0;

            UInt32 waitResult = (*i)->WaitForThreadToFinish( remainingMs );
            if ( GUCEF_THREAD_WAIT_OK != waitResult && GUCEF_THREAD_WAIT_ABANDONEND != waitResult )
            {
                GUCEF_ERROR_LOG( LOGLEVEL_NORMAL, "ThreadPool(" + m_poolName + "):StopThreadsAndReleaseDelegators: Thread " +
                    ToString( (*i)->GetThreadID() ) + " did not end within " + ToString( timeoutInMs ) + " ms, its delegator stays" );
                allThreadsEnded = false;
            }
            ++i;
        }
    }

    // A queued task has no thread left to start it
    TTaskPtrVector queuedTasks;
    GetQueuedTasksSnapshot( queuedTasks );
    TTaskPtrVector::iterator t = queuedTasks.begin();
    while ( t != queuedTasks.end() )
    {
        RequestTaskCancellation( (*t)->GetTaskId(), false, true );
        ++t;
    }
    queuedTasks.clear();

    // The copies are let go of before the release: the sets hold the delegators which did not end, the release takes
    // the others. A copy can be the last reference by now (another thread released the retired delegators meanwhile),
    // its delegator is then destroyed here, without our lock held
    delegators.clear();
    ReleaseRetiredDelegators();

    GUCEF_SYSTEM_LOG( LOGLEVEL_NORMAL, "ThreadPool(" + m_poolName + "):StopThreadsAndReleaseDelegators: " +
        ( allThreadsEnded ? CString( "All threads ended" ) : CString( "Not all threads ended" ) ) );
    return allThreadsEnded;
}

/*-------------------------------------------------------------------------*/

void
CThreadPool::OnPumpedNotify( CNotifier* notifier    ,
                             const CEvent& eventid  ,
                             CICloneable* eventdata )
{GUCEF_TRACE;

    if ( CPulseGenerator::PulseEvent == eventid )
    {
        if ( m_allowAppThreadToWork )
        {
            UInt32 tasksExecuted = CarryOutQueuedTasksIfAny( 1 );

            GUCEF_DEBUG_LOG( LOGLEVEL_BELOW_NORMAL, "ThreadPool(" + m_poolName + "): Executed " + 
                ToString( tasksExecuted ) + " tasks using the main application thread" );
        }
        return;
    }
    else
    if ( CGUCEFApplication::AppShutdownEvent == eventid )
    {
        MT::CObjectScopeLock lock( this );

        // Make sure we shut down all tasks
        EnforceDesiredNrOfThreads( 0, 0, true );
    }
    else
    if ( CTaskDelegator::ThreadKilledEvent == eventid )
    {
        NotifyObservers( ThreadKilledEvent, eventdata );
        RemoveDelegator( notifier );
    }
    else
    if ( CTaskDelegator::ThreadStartedEvent == eventid )
    {
        NotifyObservers( ThreadStartedEvent, eventdata );
    }
    else
    if ( CTaskDelegator::ThreadPausedEvent == eventid )
    {
        NotifyObservers( ThreadPausedEvent, eventdata );
    }
    else
    if ( CTaskDelegator::ThreadResumedEvent == eventid )
    {
        NotifyObservers( ThreadResumedEvent, eventdata );
    }
    else
    if ( CTaskDelegator::ThreadFinishedEvent == eventid )
    {
        NotifyObservers( ThreadFinishedEvent, eventdata );
        RemoveDelegator( notifier );
    }
    else
    if ( CTaskConsumer::TaskKilledEvent == eventid )
    {
        NotifyObservers( TaskKilledEvent, eventdata );
    }
    else
    if ( CTaskConsumer::TaskStartedEvent == eventid )
    {
        NotifyObservers( TaskStartedEvent, eventdata );
    }
    else
    if ( CTaskConsumer::TaskStartupFailedEvent == eventid )
    {
        NotifyObservers( TaskStartupFailedEvent );
    }
    else
    if ( CTaskConsumer::TaskPausedEvent == eventid )
    {
        NotifyObservers( TaskPausedEvent );
    }
    else
    if ( CTaskConsumer::TaskResumedEvent == eventid )
    {
        NotifyObservers( TaskResumedEvent );
    }
    else
    if ( CTaskConsumer::TaskFinishedEvent == eventid )
    {
        NotifyObservers( TaskFinishedEvent );
    }
}

/*-------------------------------------------------------------------------*/

void
CThreadPool::GetQueuedTasksSnapshot( TTaskPtrVector& tasks ) const
{GUCEF_TRACE;

    MT::CScopeMutex mailboxReader( m_taskQueue.GetLock() );

    TTaskMailbox::const_iterator i = m_taskQueue.begin( mailboxReader );
    while ( i != m_taskQueue.end() )
    {
        const CTaskPtr& task = (*i).eventid;
        if ( !task.IsNULL() )
            tasks.push_back( task );
        ++i;
    }
}

/*-------------------------------------------------------------------------*/

UInt32
CThreadPool::RemoveFromTaskQueue( const GUCEF::set< const CTask* >& tasksToRemove, TTaskPtrVector& removedTasks )
{GUCEF_TRACE;

    MT::CScopeMutex mailboxWriter( m_taskQueue.GetLock() );

    UInt32 removed = 0;
    TTaskMailbox::iterator i = m_taskQueue.begin( mailboxWriter );
    while ( i != m_taskQueue.end() )
    {
        const CTaskPtr& queuedTask = (*i).eventid;
        if ( !queuedTask.IsNULL() && tasksToRemove.find( queuedTask.GetPointerAlways() ) != tasksToRemove.end() )
        {
            removedTasks.push_back( queuedTask );
            ++removed;
            m_taskQueue.erase( mailboxWriter, i );
            i = m_taskQueue.begin( mailboxWriter );
            continue;
        }
        ++i;
    }
    return removed;
}

/*-------------------------------------------------------------------------*/

void
CThreadPool::RemoveConsumer( const CTaskConsumer* taskConsumer )
{GUCEF_TRACE;

    if ( GUCEF_NULL == taskConsumer )
        return;

    UInt32 queueItemsRemoved = 0;
    bool taskConsumerUnlinked = false;

    // The queue is not walked with the task getters: the mailbox lock stays a leaf (see GetQueuedTasksSnapshot())
    // The copies keep the tasks referenced until they are taken out of the queue: a task that was let go of could be
    // reused for another task meanwhile, which would then be taken out of the queue in its place (matched by identity)
    TTaskPtrVector queuedTasks;
    GetQueuedTasksSnapshot( queuedTasks );

    // Note that in the mailbox elements only have a task consumer if one was provided
    // at the time the task was queued (as would be typical for an externally managed consumer)
    GUCEF::set< const CTask* > tasksOfConsumer;
    for ( TTaskPtrVector::const_iterator q = queuedTasks.begin(); q != queuedTasks.end(); ++q )
    {
        const CTaskPtr& queuedTask = (*q);
        CTaskConsumerPtr consumer = queuedTask->GetTaskConsumer();
        if ( !consumer.IsNULL() && taskConsumer == consumer )
            tasksOfConsumer.insert( queuedTask.GetPointerAlways() );
    }

    if ( !tasksOfConsumer.empty() )
    {
        TTaskPtrVector removedTasks;
        queueItemsRemoved = RemoveFromTaskQueue( tasksOfConsumer, removedTasks );
    }

    CTaskPtr consumerTask = taskConsumer->GetCurrentTask();
    if ( !consumerTask.IsNULL() )
    {
        CTask::TIntegerTypeUsedForTaskId taskId = consumerTask->GetTaskId();

        MT::CObjectScopeLock poolLock( this );

        TTaskId2TaskPtrMap::iterator n = m_inUseTaskObjs.find( taskId );
        if ( n != m_inUseTaskObjs.end() )
        {
            CTaskPtr task = (*n).second;
            if ( !task.IsNULL() )
            {
                // things could have changed by now so double check association
                CTaskConsumerPtr consumerOfTask = task->GetTaskConsumer();
                if ( consumerOfTask.GetPointerAlways() == taskConsumer )
                {
                    m_inUseTaskObjs.erase( n );

                    poolLock.EarlyUnlock();

                    // The task the consumer is referencing is currently being worked on
                    // We have to stop it
                    bool hasStopped = RequestTaskToStop( taskId, true, true );
                    if ( !hasStopped )
                        hasStopped = KillThreadWorkingOnTask( taskId );

                    task->SetTaskConsumer( CTaskConsumerPtr() );

                    taskConsumerUnlinked = true;
                }
            }
        }
        else
        {
            poolLock.EarlyUnlock();
        }
    }

    GUCEF_DEBUG_LOG( LOGLEVEL_BELOW_NORMAL, "ThreadPool(" + m_poolName + "): Removing references to consumer " + ToString( taskConsumer ) +
        ". This consumer had " + ToString( queueItemsRemoved ) + " queued work items. Unlinked consumer: " + ToString( taskConsumerUnlinked ) );
}

/*-------------------------------------------------------------------------*/

Int32
CThreadPool::EnforceDesiredNrOfThreads( Int32 desiredMaxTotalNrOfThreads   ,
                                        UInt32 desiredMinNrOfWorkerThreads ,
                                        bool gracefullEnforcement          )
{GUCEF_TRACE;

    // This is an internal function but still make sure that the TaskManager is locked
    // when this function is called. There are no locks here for efficiency!!!
    m_desiredMaxTotalNrOfThreads = desiredMaxTotalNrOfThreads;
    m_desiredMinNrOfWorkerThreads = desiredMinNrOfWorkerThreads;

    // Check if we need to do anything, calculate capacity
    // The minimum is a floor for the workers that can take tasks: a worker that ended or was asked to
    // deactivate stays listed until its end notification is handled on the pulse thread, but takes no more tasks
    UInt32 totalActiveNrOfThreads = (UInt32) m_taskGenericDelegators.size() + (UInt32) m_taskDedicatedDelegators.size();
    UInt32 usableWorkerThreads = GetUsableNrOfWorkerThreads();
    Int32 threadHeadroom = -1;
    Int32 missingWorkerThreads = 0;
    if ( m_desiredMaxTotalNrOfThreads >= 0 )
    {
        threadHeadroom = (Int32) m_desiredMaxTotalNrOfThreads - (Int32) totalActiveNrOfThreads;        
        if ( threadHeadroom > 0 )
        {
            missingWorkerThreads = (Int32) m_desiredMinNrOfWorkerThreads - (Int32) usableWorkerThreads;
            if ( missingWorkerThreads > threadHeadroom )
                missingWorkerThreads = threadHeadroom;
        }
    }
    else
    {
        // No maximum: the headroom has no meaning, a pool without a maximum has no excess
        missingWorkerThreads = (Int32) m_desiredMinNrOfWorkerThreads - (Int32) usableWorkerThreads;
    }

    if ( missingWorkerThreads > 0 )
    {
        StartWorkerThreads( missingWorkerThreads );
    }
    else
    if ( m_desiredMaxTotalNrOfThreads >= 0 && threadHeadroom < 0 )
    {
        // Check the number of threads that are already asked to deactivate. A delegator whose thread already ended
        // counts as well: it stays in the sets until its end notification is handled on the pulse thread, and an
        // idle worker asked to stop ends at once, so a second enforcement right after the first must not take it
        // for a live thread and ask yet another one to stop
        Int32 deactivatingCount = 0;
        TTaskDelegatorSet::iterator i = m_taskGenericDelegators.begin();
        while ( i != m_taskGenericDelegators.end() )
        {
            if ( (*i)->HasThreadEnded() || ( (*i)->IsActive() && (*i)->IsDeactivationRequested() ) )
            {
                ++deactivatingCount;
            }
            ++i;
        }
        i = m_taskDedicatedDelegators.begin();
        while ( i != m_taskDedicatedDelegators.end() )
        {
            if ( (*i)->HasThreadEnded() || ( (*i)->IsActive() && (*i)->IsDeactivationRequested() ) )
            {
                ++deactivatingCount;
            }
            ++i;
        }

        // Check if we need to do anything
        Int32 leftToBeDeactivated = -1 * ( threadHeadroom + deactivatingCount );
        if ( leftToBeDeactivated > 0 )
        {
            GUCEF_SYSTEM_LOG( LOGLEVEL_NORMAL, "ThreadPool(" + m_poolName + "): There is an excess of " +
                    ToString( leftToBeDeactivated ) + " threads, taking into account " + ToString( deactivatingCount ) +
                    " threads which are already deactivating" );

            UInt32 workersAskedToShutDown = 0;
            TTaskDelegatorSet taskDelegators = m_taskGenericDelegators;
            TTaskDelegatorSet::iterator i = taskDelegators.begin();
            while ( leftToBeDeactivated > 0 && i != taskDelegators.end() )
            {
                const TTaskDelegatorBasicPtr& delegator = (*i);

                if ( delegator->IsActive() )
                {
                    // If the thread is not yet asked to deactivate we will do so now up
                    // to the number of thread we wish to deactivate
                    if ( !delegator->IsDeactivationRequested() )
                    {
                        // Ask thread to deactivate
                        TSystemThreadId threadId = delegator->GetThreadID();
                        TTaskDelegatorBasicPtr delegatorRefCopy = (*i);
                        delegatorRefCopy->Deactivate( !gracefullEnforcement, false );

                        GUCEF_SYSTEM_LOG( LOGLEVEL_NORMAL, "ThreadPool(" + m_poolName + "): Asked thread " + ToString( threadId ) + " to deactivate" );

                        --leftToBeDeactivated;
                        ++workersAskedToShutDown;
                    }
                }
                ++i;
            }

            if ( leftToBeDeactivated > 0 )
            {
                GUCEF_SYSTEM_LOG( LOGLEVEL_NORMAL, "ThreadPool(" + m_poolName + "): After asking " + ToString( workersAskedToShutDown ) +
                        " worker threads to deactivate there is a remaining thread excess of " +
                        ToString( leftToBeDeactivated ) + " threads. Will ask " + ToString( leftToBeDeactivated ) + " dedicated threads to deactivate" );
            
                taskDelegators = m_taskDedicatedDelegators;
                TTaskDelegatorSet::iterator i = taskDelegators.begin();
                while ( leftToBeDeactivated > 0 && i != taskDelegators.end() )
                {
                    if ( (*i)->IsActive() )
                    {
                        // If the thread is not yet asked to deactivate we will do so now up
                        // to the number of thread we wish to deactivate
                        if ( !(*i)->IsDeactivationRequested() )
                        {
                            // Ask thread to deactivate
                            TTaskDelegatorBasicPtr delegator = (*i);
                            delegator->Deactivate( !gracefullEnforcement, false );
                            --leftToBeDeactivated;
                        }
                    }
                    ++i;
                }
            }
        }
    }
    // else: we don't have to do anything

    return threadHeadroom;
}

/*-------------------------------------------------------------------------*/

UInt32
CThreadPool::GetUsableNrOfWorkerThreads( void ) const
{GUCEF_TRACE;

    // The caller holds the lock of the pool
    UInt32 usableWorkers = 0;
    TTaskDelegatorSet::const_iterator i = m_taskGenericDelegators.begin();
    while ( i != m_taskGenericDelegators.end() )
    {
        const TTaskDelegatorBasicPtr& delegator = (*i);
        if ( !delegator.IsNULL() && !delegator->HasThreadEnded() && !delegator->IsDeactivationRequested() )
        {
            ++usableWorkers;
        }
        ++i;
    }
    return usableWorkers;
}

/*-------------------------------------------------------------------------*/

void
CThreadPool::StartWorkerThreads( Int32 nrOfThreads )
{GUCEF_TRACE;

    // The caller holds the lock of the pool
    GUCEF_SYSTEM_LOG( LOGLEVEL_NORMAL, "ThreadPool(" << m_poolName << "): Increasing the number of worker threads used for processing tasks to " <<
        ( (UInt32) m_taskGenericDelegators.size() + (UInt32) nrOfThreads ) << ", adding " << nrOfThreads );

    for ( Int32 i=0; i<nrOfThreads; ++i )
    {
        // Just spawn a generic task delegator
        CTaskDelegator* rawDelegator = GUCEF_NEW CTaskDelegator( CreateSharedPtr() );
        CTaskDelegatorPtr delegator( rawDelegator->CreateSharedPtr() );
        SubscribeTo( delegator.GetPointerAlways() );
        m_taskGenericDelegators.insert( delegator );

        if ( delegator->Activate() )
        {
            GUCEF_SYSTEM_LOG( LOGLEVEL_NORMAL, "ThreadPool(" << m_poolName << "): Created worker thread with ID " << delegator->GetThreadID() );
        }
        else
        {
            m_taskGenericDelegators.erase( delegator );
            GUCEF_ERROR_LOG( LOGLEVEL_CRITICAL, "ThreadPool(" << m_poolName << "): Failed to create worker thread" );
        }
    }
}

/*-------------------------------------------------------------------------*/

void
CThreadPool::EnsureUsableWorkerThread( void )
{GUCEF_TRACE;

    if GUCEF_PREDICT_FALSE( m_allowAppThreadToWork )
        return;

    {
        MT::CObjectScopeLock lock( this );
        if GUCEF_PREDICT_TRUE( 0 != GetUsableNrOfWorkerThreads() )
            return;
    }

    // None of the workers can take a task: they ended, or were asked to deactivate. Those that ended are released first
    // (the caller holds a reference to this pool), so they do not count against the maximum
    ReleaseRetiredDelegators();

    MT::CObjectScopeLock lock( this );
    if ( 0 != GetUsableNrOfWorkerThreads() )
        return;

    // A worker is started within the maximum: with a maximum of 0 the pool has no workers by design. A thread that was asked
    // to deactivate does not count against it: it takes no further task and ends once its current one returns, and its end
    // starts no worker, so counting it would leave the queued task without a worker
    if ( m_desiredMaxTotalNrOfThreads >= 0 )
    {
        Int32 totalNrOfThreads = 0;
        TTaskDelegatorSet::const_iterator i = m_taskDedicatedDelegators.begin();
        while ( i != m_taskDedicatedDelegators.end() )
        {
            const TTaskDelegatorBasicPtr& delegator = (*i);
            if ( !delegator.IsNULL() && !delegator->HasThreadEnded() && !delegator->IsDeactivationRequested() )
                ++totalNrOfThreads;
            ++i;
        }
        if ( totalNrOfThreads >= m_desiredMaxTotalNrOfThreads )
            return;
    }
    StartWorkerThreads( 1 );
}

/*-------------------------------------------------------------------------*/

CTaskPtr
CThreadPool::PrepTaskObj( const CString& taskType        ,
                          CICloneable* taskData          ,
                          CObserver* taskObserver        ,
                          bool assumeOwnershipOfTaskData )
{GUCEF_TRACE;

    if ( !AcceptsNewWork() )
        return CTask::CreateSharedObjWithParam( CORE::TASKSTATUS_RESOURCE_LIMIT_REACHED );

/*
    // If the caller wants to have a reference to the task consumer we will create it now
    // This does tend to lead to more consumers being created than strictly necessary since it
    // scales with the number of tasks queued, but it is the most convenient way to do it
    CTaskConsumerPtr taskConsumer;
    if ( GUCEF_NULL != outTask )
    {            
        if ( !GetOrCreateTaskConsumerOfType( taskType, taskConsumer ) )
        {
            GUCEF_ERROR_LOG( LOGLEVEL_NORMAL, "ThreadPool(" + m_poolName + "): Cannot queue task of type \"" + taskType + "\" because no suitable task consumer is available" );
            return CORE::TASKSTATUS_TASKTYPE_INVALID;
        }
        taskConsumer->Subscribe( taskObserver );

        // Assume queue success below for now, may have to undo if it fails
        taskConsumer->SetTaskStatus( CORE::TASKSTATUS_QUEUED );
    }
*/

    CTaskPtr task;
    if ( !GetOrCreateTaskObj( task ) || task.IsNULL() || task->GetTaskStatus() == CORE::TASKSTATUS_RESOURCE_LIMIT_REACHED )
    {
        TaskCleanup( task );
        return CTask::CreateSharedObjWithParam( CORE::TASKSTATUS_RESOURCE_LIMIT_REACHED );
    }

    if ( !task->Init( taskType                       ,
                      CTaskConsumerPtr()             ,
                      taskData                       ,
                      assumeOwnershipOfTaskData      ,
                      GUCEF_NULL                     ,
                      CORE::TASKSTATUS_SETUP  ,
                      CreateBasicSharedPtr()         ) )
    {
        task->SetTaskStatus( CORE::TASKSTATUS_SETUP_FAILED );
    }
    return task;
}

/*-------------------------------------------------------------------------*/

TTaskStatus
CThreadPool::ValidateTaskForIngress( CTaskPtr& task ) const
{GUCEF_TRACE;

    if GUCEF_PREDICT_FALSE( task.IsNULL() )
    {
        GUCEF_ERROR_LOG( LOGLEVEL_NORMAL, "ThreadPool(" + m_poolName + "): Cannot queue task because it is NULL" );
        return CORE::TASKSTATUS_QUEUEING_FAILED;
    }
    if GUCEF_PREDICT_FALSE( task->IsTaskInErrorState() )
    {
        GUCEF_ERROR_LOG( LOGLEVEL_NORMAL, "ThreadPool(" + m_poolName + "): Cannot queue task because it is in an error state" );
        return CORE::TASKSTATUS_QUEUEING_FAILED;
    }
    if GUCEF_PREDICT_FALSE( !AcceptsNewWork() )
    {
        task->SetTaskStatus( CORE::TASKSTATUS_RESOURCE_LIMIT_REACHED );
        return CORE::TASKSTATUS_RESOURCE_LIMIT_REACHED ;
    }
    return CORE::TASKSTATUS_SETUP;
}

/*-------------------------------------------------------------------------*/

TTaskStatus
CThreadPool::ValidateTaskChainForIngress( const TTaskPtrVector& tasks ) const
{GUCEF_TRACE;

    if GUCEF_PREDICT_FALSE( tasks.empty() )
    {
        GUCEF_ERROR_LOG( LOGLEVEL_NORMAL, "ThreadPool(" + m_poolName + "): Cannot queue task chain because the task list is empty" );
        return CORE::TASKSTATUS_QUEUEING_FAILED;
    }

    // Validate the task chain before accepting it
    TTaskPtrVector::const_iterator i = tasks.begin();
    while ( i != tasks.end() )
    {
        const CTaskPtr& task = (*i);
        if GUCEF_PREDICT_FALSE( task.IsNULL() )
        {
            GUCEF_ERROR_LOG( LOGLEVEL_NORMAL, "ThreadPool(" + m_poolName + "): Cannot queue task chain because one of the tasks is NULL" );
            return CORE::TASKSTATUS_TASK_CHAINING_FAILED;
        }
        if GUCEF_PREDICT_FALSE( task->IsTaskInErrorState() )
        {
            GUCEF_ERROR_LOG( LOGLEVEL_NORMAL, "ThreadPool(" + m_poolName + "): Cannot queue task chain because one of the tasks is in an error state" );
            return CORE::TASKSTATUS_TASK_CHAINING_FAILED;
        }
        ++i;
    }

    if GUCEF_PREDICT_FALSE( !AcceptsNewWork() )
    {
        TTaskPtrVector::const_iterator i = tasks.begin();
        while ( i != tasks.end() )
        {
            CTaskPtr task = (*i);
            task->SetTaskStatus( CORE::TASKSTATUS_RESOURCE_LIMIT_REACHED );
            ++i;
        }
        return CORE::TASKSTATUS_RESOURCE_LIMIT_REACHED ;
    }

    return CORE::TASKSTATUS_SETUP;
}

/*-------------------------------------------------------------------------*/

CFutureResult
CThreadPool::QueueTask( CTaskPtr task )
{GUCEF_TRACE;

    TTaskStatus status = ValidateTaskForIngress( task );
    if ( TaskStatusIsAnError( status ) )
    {
        return status;
    }

    task->SetTaskStatus( CORE::TASKSTATUS_QUEUED );
    task->SetQueuedAtMs( CSystemMonotonicClock::Instance().GetMonotonicTimeInMs() );
    m_queuedTotal.FetchAdd( 1, MT::MEMORDER_RELAXED );

    {
        MT::CObjectScopeLock lock( this );
        m_inUseTaskObjs[ task->GetTaskId() ] = task;
    }

    // Now that everything has been setup we can queue the first task in the chain
    // which will in turn trigger the rest of the chain as each task finishes
    // As soon as the task is added to the queue other threads may pick it up right away
    
    if ( m_taskQueue.AddMail( task ) )
    {
        if GUCEF_PREDICT_FALSE( !AcceptsNewWork() )
        {
            // The pool stopped accepting work after the validation: whoever ends the tasks that are left in the queue
            // may have looked already, so nobody would carry this one out or end it
            RequestTaskCancellation( task->GetTaskId(), false, true );
            return task;
        }

        // We don't want to queue a task that will never be picked up by anyone: a worker that ended or was asked
        // to deactivate takes no task, so only the workers that can take one count
        EnsureUsableWorkerThread();
        WakeDelegatorWaitingForTask();
        return task;
    }
    else
    {
        // Since we failed to add the task to the queue we need to roll back everything

        task->SetTaskStatus( CORE::TASKSTATUS_QUEUEING_FAILED );
        {
            MT::CObjectScopeLock lock( this );
            m_inUseTaskObjs.erase( task->GetTaskId() );
        }

        return CORE::TASKSTATUS_QUEUEING_FAILED;
    }
}

/*-------------------------------------------------------------------------*/

void
CThreadPool::WakeDelegatorWaitingForTask( void )
{GUCEF_TRACE;

    // A worker thread without a task waits for one (CTaskDelegator::IdleTaskWaitMs): one of the waiting ones is woken
    // for every task queued, the others keep waiting. One that is no longer waiting (it found a task meanwhile) is not
    // counted, so the next task wakes another one; when none waits, the busy ones take the task after their own
    MT::CObjectScopeLock lock( this );
    TTaskDelegatorSet::iterator i = m_taskGenericDelegators.begin();
    while ( i != m_taskGenericDelegators.end() )
    {
        TTaskDelegatorBasicPtr delegator = (*i);
        if ( !delegator.IsNULL() && delegator->WakeUpIfWaitingForTask() )
            return;
        ++i;
    }
}

/*-------------------------------------------------------------------------*/

CFutureResult
CThreadPool::QueueTaskChain( const TTaskPtrVector& tasks )
{GUCEF_TRACE;

    TTaskStatus status = ValidateTaskChainForIngress( tasks );
    if ( TaskStatusIsAnError( status ) )
    {
        return status;
    }

    CTaskPtr firstTask = tasks.front();
    firstTask->SetTaskStatus( CORE::TASKSTATUS_QUEUED );
    firstTask->SetQueuedAtMs( CSystemMonotonicClock::Instance().GetMonotonicTimeInMs() );
    m_queuedTotal.FetchAdd( 1, MT::MEMORDER_RELAXED );
    status = CORE::TASKSTATUS_QUEUED;

    {
        TTaskQueuedEventData eventData( firstTask->GetTaskId() );
        NotifyObserversFromThread( TaskQueuedEvent, &eventData );
    }
    {
        // We queue the tasks in the 'in-use' map which allows for lookup of said tasks via the task id
        // for chains we the subsequent taks are only added to the in-use map not the actual queue since
        // there is a required order of execution and we dont want other threads to pick up tasks out of order

        MT::CObjectScopeLock lock( this );

        m_inUseTaskObjs[ firstTask->GetTaskId() ] = firstTask;

        TTaskPtrVector::const_iterator i = tasks.begin();
        ++i;
        while ( i != tasks.end() )
        {
            CTaskPtr task = (*i);
            task->SetTaskStatus( CORE::TASKSTATUS_CHAIN_PREREQ_QUEUED );
            m_inUseTaskObjs[ task->GetTaskId() ] = task;

            TTaskQueuedEventData eventData( task->GetTaskId() );
            NotifyObserversFromThread( TaskQueuedEvent, &eventData );

            ++i;
        }
    }

    // Now that everything has been setup we can queue the first task in the chain
    // which will in turn trigger the rest of the chain as each task finishes
    // As soon as the task is added to the queue other threads may pick it up right away
    
    if ( m_taskQueue.AddMail( firstTask ) )
    {
        if GUCEF_PREDICT_FALSE( !AcceptsNewWork() )
        {
            // as in QueueTask(): the pool stopped accepting work after the validation
            RequestTaskCancellation( firstTask->GetTaskId(), false, true );
            return tasks.back();
        }

        // We don't want to queue a task that will never be picked up by anyone: a worker that ended or was asked
        // to deactivate takes no task, so only the workers that can take one count
        EnsureUsableWorkerThread();
        WakeDelegatorWaitingForTask();

        // We return the last task as that is the task one would wait for to finish the chain
        // any failure earlier in the chain will propagate to the last task as well
        CTaskPtr lastTask = tasks.back();
        return lastTask;
    }
    else
    {
        // Since we failed to add the first task to the queue we need to roll back everything

        firstTask->SetTaskStatus( CORE::TASKSTATUS_QUEUEING_FAILED );

        TTaskPtrVector::const_iterator i = tasks.begin();
        ++i;
        while ( i != tasks.end() )
        {
            CTaskPtr task = (*i);
            task->SetTaskStatus( CORE::TASKSTATUS_CHAIN_PREREQ_FAILED );
            ++i;
        }

        {
            MT::CObjectScopeLock lock( this );
            i = tasks.begin();
            while ( i != tasks.end() )
            {
                const CTaskPtr& task = (*i);
                m_inUseTaskObjs.erase( task->GetTaskId() );
                ++i;
            }            
        }

        return CORE::TASKSTATUS_QUEUEING_FAILED;
    }
}

/*-------------------------------------------------------------------------*/

CFutureResult
CThreadPool::QueueTask( const CString& taskType        ,
                        CICloneable* taskData          ,
                        CObserver* taskObserver        ,
                        bool assumeOwnershipOfTaskData )
{GUCEF_TRACE;

    CTaskPtr task = PrepTaskObj( taskType                  ,
                                 taskData                  ,
                                 taskObserver              ,
                                 assumeOwnershipOfTaskData );

    return QueueTask( task );
}

/*-------------------------------------------------------------------------*/

CFutureResult
CThreadPool::QueueScheduledRunTask( const CString& taskType                  ,
                                    CICloneable* taskData                    ,
                                    bool assumeOwnershipOfTaskData           ,
                                    const CJobSchedulerRunLinkPtr& runLink   ,
                                    const CString& jobId                     ,
                                    UInt64 runId                             )
{GUCEF_TRACE;

    CTaskPtr task = PrepTaskObj( taskType                  ,
                                 taskData                  ,
                                 GUCEF_NULL                ,
                                 assumeOwnershipOfTaskData );

    // set before the task is queued: once it is, another thread may carry it out and end it
    if ( !task.IsNULL() && !task->IsTaskInErrorState() )
        task->SetScheduledRun( runLink, jobId, runId );

    return QueueTask( task );
}

/*-------------------------------------------------------------------------*/

UInt32
CThreadPool::NextThreadSequenceNumber( void )
{GUCEF_TRACE;

    return m_threadSequence.FetchAdd( 1, MT::MEMORDER_RELAXED ) + 1;
}

/*-------------------------------------------------------------------------*/

void
CThreadPool::CountEndedTask( const CTaskPtr& task )
{GUCEF_TRACE;

    // a task object that never got as far as the queue or a thread (a set up that failed) is not counted
    UInt64 startedAtMs = task->GetStartedAtMs();
    if ( 0 == startedAtMs && 0 == task->GetQueuedAtMs() )
        return;

    switch ( task->GetTaskStatus() )
    {
        case CORE::TASKSTATUS_FINISHED:     { m_finishedTotal.FetchAdd( 1, MT::MEMORDER_RELAXED ); break; }
        case CORE::TASKSTATUS_CANCELLED:
        case CORE::TASKSTATUS_STOPPED:      { m_cancelledTotal.FetchAdd( 1, MT::MEMORDER_RELAXED ); break; }
        case CORE::TASKSTATUS_KILLED:       { m_killedTotal.FetchAdd( 1, MT::MEMORDER_RELAXED ); break; }
        default:                            { m_failedTotal.FetchAdd( 1, MT::MEMORDER_RELAXED ); break; }
    }

    if ( 0 != startedAtMs )
    {
        UInt64 nowMs = CSystemMonotonicClock::Instance().GetMonotonicTimeInMs();
        if ( nowMs > startedAtMs )
            m_cumulativeRunMs.FetchAdd( nowMs - startedAtMs, MT::MEMORDER_RELAXED );
        m_runningTasks.FetchSub( 1, MT::MEMORDER_RELAXED );
    }
}

/*-------------------------------------------------------------------------*/

void
CThreadPool::GetCounters( CThreadPoolCounters& counters ) const
{GUCEF_TRACE;

    counters.Clear();
    counters.SetThreadPoolName( m_poolName );
    counters.SetQueuedTotal( m_queuedTotal.Load( MT::MEMORDER_RELAXED ) );
    counters.SetStartedTotal( m_startedTotal.Load( MT::MEMORDER_RELAXED ) );
    counters.SetFinishedTotal( m_finishedTotal.Load( MT::MEMORDER_RELAXED ) );
    counters.SetFailedTotal( m_failedTotal.Load( MT::MEMORDER_RELAXED ) );
    counters.SetCancelledTotal( m_cancelledTotal.Load( MT::MEMORDER_RELAXED ) );
    counters.SetKilledTotal( m_killedTotal.Load( MT::MEMORDER_RELAXED ) );
    counters.SetCumulativeQueueWaitMs( m_cumulativeQueueWaitMs.Load( MT::MEMORDER_RELAXED ) );
    counters.SetCumulativeRunMs( m_cumulativeRunMs.Load( MT::MEMORDER_RELAXED ) );
    counters.SetSampleMonotonicMs( CSystemMonotonicClock::Instance().GetMonotonicTimeInMs() );
}

/*-------------------------------------------------------------------------*/

UInt32
CThreadPool::GetRunningTaskCount( void ) const
{GUCEF_TRACE;

    return m_runningTasks.Load( MT::MEMORDER_RELAXED );
}

/*-------------------------------------------------------------------------*/

void
CThreadPool::SubscribeToTaskConsumerEvents( CTaskConsumerPtr& taskConsumer )
{GUCEF_TRACE;

    CORE::CNotifier* notifier = taskConsumer.GetPointerAlways();
    SubscribeTo( notifier, CTaskConsumer::TaskKilledEvent );
    SubscribeTo( notifier, CTaskConsumer::TaskStartedEvent );
    SubscribeTo( notifier, CTaskConsumer::TaskStartupFailedEvent );
    SubscribeTo( notifier, CTaskConsumer::TaskPausedEvent );
    SubscribeTo( notifier, CTaskConsumer::TaskResumedEvent );
    SubscribeTo( notifier, CTaskConsumer::TaskFinishedEvent );
}

/*-------------------------------------------------------------------------*/

void
CThreadPool::SetNrOfWorkerThreadsToLogicalCPUs( const UInt32 factor )
{GUCEF_TRACE;

    SetDesiredMinNrOfWorkerThreads( GetLogicalCPUCount() * factor );
}

/*-------------------------------------------------------------------------*/

void
CThreadPool::SetDesiredMaxTotalNrOfThreads( const Int32 nrOfThreads )
{GUCEF_TRACE;

    {
        MT::CObjectScopeLock lock( this );
        m_desiredMaxTotalNrOfThreads = nrOfThreads;
        EnforceDesiredNrOfThreads( m_desiredMaxTotalNrOfThreads, m_desiredMinNrOfWorkerThreads, true );
    }

    // Tasks that were queued before must not wait for the next queued task to get a worker
    if ( 0 != m_taskQueue.AmountOfMail() )
        EnsureUsableWorkerThread();
}

/*-------------------------------------------------------------------------*/

Int32
CThreadPool::GetDesiredMaxTotalNrOfThreads( void ) const
{GUCEF_TRACE;

    return m_desiredMaxTotalNrOfThreads;
}

/*-------------------------------------------------------------------------*/

void
CThreadPool::SetDesiredMinNrOfWorkerThreads( const UInt32 nrOfThreads )
{GUCEF_TRACE;

    {
        MT::CObjectScopeLock lock( this );
        m_desiredMinNrOfWorkerThreads = nrOfThreads;
        EnforceDesiredNrOfThreads( m_desiredMaxTotalNrOfThreads, m_desiredMinNrOfWorkerThreads, true );
    }

    // Tasks that were queued before must not wait for the next queued task to get a worker
    if ( 0 != m_taskQueue.AmountOfMail() )
        EnsureUsableWorkerThread();
}

/*-------------------------------------------------------------------------*/

UInt32
CThreadPool::GetDesiredMinNrOfWorkerThreads( void ) const
{GUCEF_TRACE;

    return m_desiredMinNrOfWorkerThreads;
}

/*-------------------------------------------------------------------------*/

UInt32
CThreadPool::GetActiveNrOfDedicatedThreads( void ) const
{GUCEF_TRACE;

    // the sets change under our lock, on the threads that set up tasks and on the pulse thread
    MT::CObjectScopeReadOnlyLock lock( this );
    return (UInt32) m_taskDedicatedDelegators.size();
}

/*-------------------------------------------------------------------------*/

UInt32
CThreadPool::GetActiveNrOfWorkerThreads( void ) const
{GUCEF_TRACE;

    // the sets change under our lock, on the threads that set up tasks and on the pulse thread
    MT::CObjectScopeReadOnlyLock lock( this );
    return (UInt32) m_taskGenericDelegators.size();
}

/*-------------------------------------------------------------------------*/

UInt32
CThreadPool::GetActiveNrOfThreads( void ) const
{GUCEF_TRACE;

    // the sets change under our lock, on the threads that set up tasks and on the pulse thread
    MT::CObjectScopeReadOnlyLock lock( this );
    return (UInt32) m_taskDedicatedDelegators.size() + (UInt32) m_taskGenericDelegators.size();
}

/*-------------------------------------------------------------------------*/

UInt32 
CThreadPool::GetNrOfQueuedTasks( void ) const
{GUCEF_TRACE;

    return m_taskQueue.AmountOfMail();
}

/*-------------------------------------------------------------------------*/

void
CThreadPool::RegisterTaskConsumerFactory( const CString& taskType       ,
                                          TTaskConsumerFactory* factory )
{GUCEF_TRACE;

    MT::CObjectScopeLock lock( this );
    m_consumerFactory.RegisterConcreteFactory( taskType, factory );
    GUCEF_SYSTEM_LOG( LOGLEVEL_NORMAL, "ThreadPool(" + m_poolName + "): new consumer factory registered of type " + taskType );
}

/*-------------------------------------------------------------------------*/

void
CThreadPool::UnregisterTaskConsumerFactory( const CString& taskType )
{GUCEF_TRACE;

    MT::CObjectScopeLock lock( this );
    m_consumerFactory.UnregisterConcreteFactory( taskType );
    GUCEF_SYSTEM_LOG( LOGLEVEL_NORMAL, "ThreadPool(" + m_poolName + "): consumer factory unregistered of type " + taskType );
    lock.EarlyUnlock();

    ReleaseTaskConsumersOfFactory( taskType );
}

/*-------------------------------------------------------------------------*/

void
CThreadPool::GetTasksOfFactoryConsumers( const CString& taskType, TTaskPtrVector& tasks ) const
{GUCEF_TRACE;

    // The task getters are asked after the pool lock was released, see TaskOfTypeExists()
    TTaskPtrVector inUseTasks;
    {
        MT::CObjectScopeReadOnlyLock readerLock( this );

        inUseTasks.reserve( m_inUseTaskObjs.size() );
        for ( TTaskId2TaskPtrMap::const_iterator i = m_inUseTaskObjs.begin(); i != m_inUseTaskObjs.end(); ++i )
            inUseTasks.push_back( (*i).second );
    }

    const TThreadId callingThreadId = MT::GetCurrentThreadID();
    for ( TTaskPtrVector::const_iterator t = inUseTasks.begin(); t != inUseTasks.end(); ++t )
    {
        if ( (*t).IsNULL() || taskType != (*t)->GetTaskType() )
            continue;
        CTaskConsumerPtr consumer = (*t)->GetTaskConsumer();
        if ( consumer.IsNULL() || !consumer->IsOwnedByThreadPool() )
            continue;
        TTaskDelegatorBasicPtr delegator = (*t)->GetDelegator();
        if ( !delegator.IsNULL() && delegator->GetPulseDriverThreadId() == callingThreadId )
            continue;
        tasks.push_back( (*t) );
    }
}

/*-------------------------------------------------------------------------*/

void
CThreadPool::ReleaseTaskConsumersOfFactory( const CString& taskType )
{GUCEF_TRACE;

    // A thread that takes a queued task links the consumer it obtained to the task right after that
    while ( m_consumersBeingLinked.Load() > 0 )
        MT::PrecisionDelay( 1 );

    // The tasks go first, all are asked to end before one is waited for
    TTaskPtrVector tasks;
    GetTasksOfFactoryConsumers( taskType, tasks );
    const UInt64 startTicks = MT::PrecisionTickCount();
    while ( !tasks.empty() )
    {
        for ( TTaskPtrVector::const_iterator t = tasks.begin(); t != tasks.end(); ++t )
            RequestTaskCancellation( (*t)->GetTaskId(), false, true );

        for ( TTaskPtrVector::const_iterator w = tasks.begin(); w != tasks.end(); ++w )
        {
            const Float64 waitedMs = MT::PrecisionTimerTicksToMs( MT::PrecisionTickCount() - startTicks );
            const Int32 msLeft = waitedMs < (Float64) TaskOfFactoryEndTimeoutInMs ? TaskOfFactoryEndTimeoutInMs - (Int32) waitedMs : 0;
            (*w)->WaitForTaskToFinish( msLeft );
        }

        // An ended task is in use until its thread cleaned up after it, which is when its consumer is kept for reuse
        tasks.clear();
        GetTasksOfFactoryConsumers( taskType, tasks );
        if ( !tasks.empty() )
        {
            if ( MT::PrecisionTimerTicksToMs( MT::PrecisionTickCount() - startTicks ) >= (Float64) TaskOfFactoryEndTimeoutInMs )
            {
                GUCEF_ERROR_LOG( LOGLEVEL_IMPORTANT, "ThreadPool(" << m_poolName << "): " << (UInt32) tasks.size() << " tasks of type " << taskType <<
                    " did not end in time while the factory of their consumers is unregistered" );
                break;
            }
            MT::PrecisionDelay( 1 );
        }
    }
    tasks.clear();

    // The consumers kept for reuse. A thread that just ended a task can hold a reference to its consumer for a moment
    // longer, the consumer has to be destroyed before the caller can go on to destroy the factory
    CTaskConsumerPtrSet consumers;
    const UInt64 releaseStartTicks = MT::PrecisionTickCount();
    for ( ;; )
    {
        {
            MT::CObjectScopeLock lock( this );
            TStringToTaskConsumerSetMap::iterator i = m_freeTaskConsumers.find( taskType );
            if ( i != m_freeTaskConsumers.end() )
            {
                consumers.insert( (*i).second.begin(), (*i).second.end() );
                m_freeTaskConsumers.erase( i );
            }
        }

        // the consumers are released here, outside of our lock
        CTaskConsumerPtrSet consumersInUse;
        for ( CTaskConsumerPtrSet::const_iterator c = consumers.begin(); c != consumers.end(); ++c )
        {
            if ( (*c).GetReferenceCount() > 1 )
                consumersInUse.insert( (*c) );
        }
        consumers.clear();
        if ( consumersInUse.empty() )
            break;
        if ( MT::PrecisionTimerTicksToMs( MT::PrecisionTickCount() - releaseStartTicks ) >= (Float64) ConsumerReferenceTimeoutInMs )
        {
            GUCEF_WARNING_LOG( LOGLEVEL_NORMAL, "ThreadPool(" << m_poolName << "): " << (UInt32) consumersInUse.size() << " task consumers of type " << taskType <<
                " are still referenced while their factory is unregistered" );
            break;
        }
        consumers.swap( consumersInUse );
        MT::PrecisionDelay( 1 );
    }
}

/*-------------------------------------------------------------------------*/

bool
CThreadPool::GetOrCreateTaskObj( CTaskPtr& taskObj )
{GUCEF_TRACE;

    // Free list concept
    // re-use a task object previously used if any are available, avoiding the setup costs
    taskObj = m_allTaskObjs.Acquire();
    if GUCEF_PREDICT_FALSE( taskObj.IsNULL() )
    {
        GUCEF_ERROR_LOG( LOGLEVEL_NORMAL, "ThreadPool(" + m_poolName + "):GetOrCreateTaskObj: Failed to create a new task object" );
        return false;
    }

    if ( CORE::TASKSTATUS_RESOURCE_LIMIT_REACHED == taskObj->GetTaskStatus() )
    {
        GUCEF_ERROR_LOG( LOGLEVEL_NORMAL, "ThreadPool(" + m_poolName + "):GetOrCreateTaskObj: Failed to create a new task object due to task internal resource limit" );
        return false;
    }

    GUCEF_DEBUG_LOG( LOGLEVEL_BELOW_NORMAL, "ThreadPool(" + m_poolName + "):GetOrCreateTaskObj: Obtained task object with task id " + ToString( taskObj->GetTaskId() ) );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CThreadPool::GetOrCreateTaskConsumerOfType( const CString& taskConsumerType ,
                                            CTaskConsumerPtr& taskConsumer  )
{GUCEF_TRACE;

    MT::CObjectScopeLock lock( this );

    // Free list concept
    // re-use a task consumer previously used if any are available
    TStringToTaskConsumerSetMap::iterator i = m_freeTaskConsumers.find( taskConsumerType );
    if ( i != m_freeTaskConsumers.end() )
    {
        CTaskConsumerPtrSet& freeConsumers = (*i).second;
        if ( !freeConsumers.empty() )
        {
            taskConsumer = *freeConsumers.begin();
            freeConsumers.erase( freeConsumers.begin() );
            taskConsumer->SetThreadPool( CreateBasicSharedPtr() );
            return true;
        }
    }

    lock.EarlyUnlock();

    // Create a consumer for the given task type
    taskConsumer = m_consumerFactory.Create( taskConsumerType );
    if ( taskConsumer.IsNULL() )
    {
        // No pool local factory registered capable of handling the task type
        // We now check the global factory for the same
        taskConsumer = CCoreGlobal::Instance()->GetTaskManager().CreateTaskConsumer( taskConsumerType );
    }
    if ( !taskConsumer.IsNULL() )
    {
        taskConsumer->SetIsOwnedByThreadPool( true );
        taskConsumer->SetThreadPool( CreateBasicSharedPtr() );
        SubscribeToTaskConsumerEvents( taskConsumer );
    }
    return !taskConsumer.IsNULL();
}

/*-------------------------------------------------------------------------*/

bool
CThreadPool::GetQueuedTask( CTaskPtr& task )
{GUCEF_TRACE;

    CTaskPtr taskFromQueue;
    if ( m_taskQueue.GetMail( taskFromQueue ) )
    {
        // sanity check
        if GUCEF_PREDICT_FALSE( taskFromQueue.IsNULL() ) 
        {
            // Try the next queue item (if any)
            return GetQueuedTask( task );
        }

        // Its possible that the task consumer was created earlier
        // create one now if it was not. The latter is preferred since it allows for a smaller pool of consumers to be maintained
        // Downside is that it further abstracts the internals such that the caller wont have a reference to the task consumer
        // As such we leave it up to the caller wrt this trade-off
        CTaskConsumerPtr taskConsumer = taskFromQueue->GetTaskConsumer();
        if ( taskConsumer.IsNULL() )
        {
            // The task does not yet have a consumer, get one. Whoever unregisters the factory waits until the task has it
            TTaskStatus failureStatus = CORE::TASKSTATUS_TASKTYPE_INVALID;
            {
                CThreadCountScope linking( m_consumersBeingLinked );
                try
                {
                    if ( GetOrCreateTaskConsumerOfType( taskFromQueue->GetTaskType(), taskConsumer ) && !taskConsumer.IsNULL() )
                    {
                        taskConsumer->SetCurrentTask( taskFromQueue );
                        taskFromQueue->SetTaskConsumer( taskConsumer );
                    }
                }
                catch ( const std::exception& e )
                {
                    const CString errorMessage = "ThreadPool(" + m_poolName + "):GetQueuedTask: caught std exception while obtaining a consumer for a task of type " +
                        taskFromQueue->GetTaskType() + " - std what = " + CString( e.what() );
                    GUCEF_EXCEPTION_LOG( LOGLEVEL_NORMAL, errorMessage );
                    taskFromQueue->SetTaskStatusExtraInfo( errorMessage );
                    taskFromQueue->SetTaskConsumer( CTaskConsumerPtr() );
                    taskConsumer.Unlink();
                    failureStatus = CORE::TASKSTATUS_SETUP_FAILED;
                }
            }

            if ( taskConsumer.IsNULL() )
            {
                GUCEF_ERROR_LOG( LOGLEVEL_NORMAL, "ThreadPool(" + m_poolName + "):GetQueuedTask: Cannot provide task to thread since no suitable task consumer is available for type " + taskFromQueue->GetTaskType() );

                // The task ends here: no thread is going to carry it out and end it, whoever waits for it would wait on
                taskFromQueue->SetTaskStatus( taskFromQueue->IsCancellationRequested() ? CORE::TASKSTATUS_CANCELLED : failureStatus );
                OnTaskStartupFailed( taskFromQueue );
                TaskCleanup( taskFromQueue );

                // Try the next queue item (if any)
                return GetQueuedTask( task );
            }
        }
        else
        {
            taskConsumer->SetCurrentTask( taskFromQueue );
            taskFromQueue->SetTaskConsumer( taskConsumer );
        }

        task = taskFromQueue;

        return true;
    }
    return false;
}

/*-------------------------------------------------------------------------*/

CFutureResult
CThreadPool::SetupSingularTask( CTaskConsumerPtr taskConsumer  ,
                                CICloneable* taskData          ,
                                bool assumeOwnershipOfTaskData )
{GUCEF_TRACE;

    // Our caller holds a reference to us, which makes this a safe point to release delegators whose threads ended
    ReleaseRetiredDelegators();
    return SetupSingularTaskImpl( taskConsumer, taskData, assumeOwnershipOfTaskData, GUCEF_NULL, false );
}

/*-------------------------------------------------------------------------*/

CFutureResult
CThreadPool::SetupSingularTaskImpl( CTaskPtr task )
{GUCEF_TRACE;

    // Our caller holds a reference to us, which makes this a safe point to release delegators whose threads ended
    ReleaseRetiredDelegators();

    // We will need a task object which represents the task to be executed
    // This variant of the function expects things to arrive more pre-baked
    if ( task.IsNULL() || CORE::TASKSTATUS_RESOURCE_LIMIT_REACHED == task->GetTaskStatus() )
        return CTask::CreateSharedObjWithParam( CORE::TASKSTATUS_RESOURCE_LIMIT_REACHED );

    // Sanity check: the task consumer should not already have a delegator assigned for this use-case
    CTaskConsumerPtr taskConsumer = task->GetTaskConsumer();
    if ( !taskConsumer.IsNULL() && !taskConsumer->GetTaskDelegator().IsNULL() )
    {
        TSystemThreadId threadId = taskConsumer->GetTaskDelegator()->GetThreadID();
        GUCEF_ERROR_LOG( LOGLEVEL_NORMAL, "ThreadPool(" + m_poolName + "): Cannot setup task because the taskConsumer given already has a delegator (thread: " + ToString( threadId ) + ") assigned" );
        task->SetTaskStatus( CORE::TASKSTATUS_SETUP_FAILED );
        return task;
    }

    // When given a task for immediate execution we should be able to have or get a task consumer right away
    bool consumerWasCreatedByPool = true;
    if ( taskConsumer.IsNULL() )
    {
        CString taskType = task->GetTaskType();
        if ( taskType.IsNULLOrEmpty() )
        {
            GUCEF_ERROR_LOG( LOGLEVEL_NORMAL, "ThreadPool(" + m_poolName + "): Cannot setup task because it has no taskConsumer or task type" );
            return CTask::CreateSharedObjWithParam( CORE::TASKSTATUS_TASKTYPE_INVALID );
        }

        bool consumerObtained = GetOrCreateTaskConsumerOfType( taskType, taskConsumer );
        if ( !consumerObtained || taskConsumer.IsNULL() )
        {
            GUCEF_ERROR_LOG( LOGLEVEL_NORMAL, "ThreadPool(" + m_poolName + "): Cannot setup task because no taskConsumer could be obtained for task of type: " + taskType );
            return CTask::CreateSharedObjWithParam( CORE::TASKSTATUS_SETUP_FAILED );
        }

        // the task consumer was created by the pool so we already have a reference to it and are subscribed to its events
        task->SetTaskConsumer( taskConsumer );
    }
    else
    {
        consumerWasCreatedByPool = taskConsumer->IsOwnedByThreadPool();
        if ( !consumerWasCreatedByPool )
        {
            // If it was externally created the consumer may not be linked to the thread pool yet
            taskConsumer->SetThreadPool( CreateBasicSharedPtr() );

            // We listen for task consumer generic events
            SubscribeToTaskConsumerEvents( taskConsumer );
        }
    }

    // IMPORTANT: We set the flag to signal to the thread on startup that we wish to perform a phased setup
    //            This causes the consumer to be linked but no OnTaskStart or the like will not yet be invoked on the task consumer 
    taskConsumer->SetIsInPhasedSetup( true );

    MT::CObjectScopeLock lock( this );

    // Check if we are accepting new work, if not we refuse to do anything else
    if ( !AcceptsNewWork() )
    {
        GUCEF_SYSTEM_LOG( LOGLEVEL_NORMAL, "ThreadPool(" + m_poolName + "): Refusing to setup task immediately of type \"" + task->GetTaskType() +
            "\" with id " + ToString( task->GetTaskId() ) + " because the thread pool is not accepting new work" );
        taskConsumer->SetIsInPhasedSetup( false );    // the setup failed: the next start has to set the consumer up anew
        task->SetTaskStatus( CORE::TASKSTATUS_RESOURCE_LIMIT_REACHED );
        return task;
    }

    // Now spawn a task delegator
    GUCEF_SYSTEM_LOG( LOGLEVEL_NORMAL, "ThreadPool(" + m_poolName + "): Setting up task of type \"" + taskConsumer->GetType() + "\" with ID " + ToString( task->GetTaskId() )  );
    // The consumer is linked to its task before its thread starts, as GetQueuedTask() does for queued work: everything
    // that works through the consumer (RequestTaskToStop(), the task id, the status) needs that link from the start
    taskConsumer->SetCurrentTask( task );
    CTaskDelegatorPtr delegator( ( GUCEF_NEW CSingleTaskDelegator( CreateSharedPtr(), task ) )->CreateSharedPtr() );
    SubscribeTo( delegator.GetPointerAlways() );

    m_taskDedicatedDelegators.insert( delegator );
    m_inUseTaskObjs[ task->GetTaskId() ] = task;
    m_allTaskObjs.MarkActive( task );

    if ( delegator->Activate() )
    {
        GUCEF_SYSTEM_LOG( LOGLEVEL_NORMAL, "ThreadPool(" + m_poolName + "): Successfully activated dedicated delegator for task type \"" + taskConsumer->GetType() +
            "\" with task ID " + UInt32ToString( task->GetTaskId() ) + " and thread ID " + ToString( delegator->GetThreadID() )  );

        TThreadStartedEventData threadIdData( delegator->GetThreadID() );
        NotifyObserversFromThread( ThreadStartedEvent, &threadIdData );

        return task;
    }
    else
    {
        m_taskDedicatedDelegators.erase( delegator );
        m_inUseTaskObjs.erase( task->GetTaskId() );
        m_allTaskObjs.MarkDormant( task );

        GUCEF_ERROR_LOG( LOGLEVEL_NORMAL, "ThreadPool(" + m_poolName + "): Failed to activate dedicated delegator for task type \"" + taskConsumer->GetType() +
            "\" with task ID " + ToString( task->GetTaskId() )  + " and thread ID " + ToString( delegator->GetThreadID() )  );

        taskConsumer->SetCurrentTask( CTaskPtr() );
        taskConsumer->SetIsInPhasedSetup( false );    // the setup failed: the next start has to set the consumer up anew
        task->SetTaskStatus( CORE::TASKSTATUS_STARTUP_FAILED );
        return task;
    }
}

/*-------------------------------------------------------------------------*/

CFutureResult
CThreadPool::SetupSingularTaskImpl( CTaskConsumerPtr taskConsumer  ,
                                    CICloneable* taskData          ,
                                    bool assumeOwnershipOfTaskData ,
                                    CDataNode* taskDataDom         ,
                                    bool consumerWasCreatedByPool  )
{GUCEF_TRACE;

    // Retired delegators are released by the callers before they take our lock (SetupSingularTask(), StartTask()):
    // destroying a delegator notifies our mailbox, whose pulse may wait for our lock in RemoveDelegator()

    // We will need a task object which represents the task to be executed
    CTaskPtr task;
    if ( !GetOrCreateTaskObj( task ) || task.IsNULL() || CORE::TASKSTATUS_RESOURCE_LIMIT_REACHED == task->GetTaskStatus() )
        return CTask::CreateSharedObjWithParam( CORE::TASKSTATUS_RESOURCE_LIMIT_REACHED );

    if ( taskConsumer.IsNULL() )
    {
        GUCEF_ERROR_LOG( LOGLEVEL_NORMAL, "ThreadPool(" + m_poolName + "): Cannot setup task because a nullptr is passed as the taskConsumer" );
        return CTask::CreateSharedObjWithParam( CORE::TASKSTATUS_SETUP_FAILED );
    }

    MT::CObjectScopeLock lock( this );

    // Check if we are accepting new work, if not we refuse to set up the task consumer
    if ( !AcceptsNewWork() )
    {
        GUCEF_SYSTEM_LOG( LOGLEVEL_NORMAL, "ThreadPool(" + m_poolName + "): Refusing to setup task immediately of type \"" + taskConsumer->GetType() + "\" because the thread pool is not accepting new work" );
        task->SetTaskStatus( CORE::TASKSTATUS_RESOURCE_LIMIT_REACHED );
        return task;
    }

    // Sanity check: the task consumer should not already have a delegator assigned for this use-case
    if ( !taskConsumer->GetTaskDelegator().IsNULL() )
    {
        TSystemThreadId threadId = taskConsumer->GetTaskDelegator()->GetThreadID();
        GUCEF_ERROR_LOG( LOGLEVEL_NORMAL, "ThreadPool(" + m_poolName + "): Cannot setup task because the taskConsumer given already has a delegator (thread: " + ToString( threadId ) + ") assigned" );
        task->SetTaskStatus( CORE::TASKSTATUS_SETUP_FAILED );
        return task;
    }

    if ( !consumerWasCreatedByPool )
    {
        // Leverage the special friendship to internally set up the relationship / ownership
        // Keep in mind we support both task consumers who's life cycle is managed by the pool but also
        // externalized consumers which have an independent life cycle. As such we need to keep track of which is
        // which so we don't assume life cycle ownership when in fact we have none
        taskConsumer->SetIsOwnedByThreadPool( false );    
        taskConsumer->SetThreadPool( CreateBasicSharedPtr() );

        // We listen for task consumer generic events
        SubscribeToTaskConsumerEvents( taskConsumer );
    }
    // else: the task consumer was created by the pool so we already have a reference to it and are subscribed to its events

    // IMPORTANT: We set the flag to signal to the thread on startup that we wish to perform a phased setup
    //            This causes the consumer to be linked but no OnTaskStart or the like will not yet be invoked on the task consumer 
    taskConsumer->SetIsInPhasedSetup( true );

    if GUCEF_PREDICT_FALSE( !task->Init( taskConsumer->GetType()       ,
                                         taskConsumer                  ,
                                         taskData                      ,
                                         assumeOwnershipOfTaskData     ,
                                         taskDataDom                   ,
                                         CORE::TASKSTATUS_SETUP ,
                                         CreateBasicSharedPtr()        ) )
    {
        GUCEF_ERROR_LOG( LOGLEVEL_NORMAL, "ThreadPool(" + m_poolName + "):SetupSingularTaskImpl: Init failed for Task" );
        taskConsumer->SetIsInPhasedSetup( false );    // the setup failed: the next start has to set the consumer up anew
        task->SetTaskStatus( CORE::TASKSTATUS_SETUP_FAILED );
        return task;
    }

    // Now spawn a task delegator
    GUCEF_SYSTEM_LOG( LOGLEVEL_NORMAL, "ThreadPool(" + m_poolName + "): Setting up task of type \"" + taskConsumer->GetType() + "\" with ID " + ToString( task->GetTaskId() )  );
    // The consumer is linked to its task before its thread starts, as GetQueuedTask() does for queued work: everything
    // that works through the consumer (RequestTaskToStop(), the task id, the status) needs that link from the start
    taskConsumer->SetCurrentTask( task );
    CTaskDelegatorPtr delegator( ( GUCEF_NEW CSingleTaskDelegator( CreateSharedPtr(), task ) )->CreateSharedPtr() );
    SubscribeTo( delegator.GetPointerAlways() );
    m_taskDedicatedDelegators.insert( delegator );

    m_inUseTaskObjs[ task->GetTaskId() ] = task;
    m_allTaskObjs.MarkActive( task );

    if ( delegator->Activate() )
    {
        GUCEF_SYSTEM_LOG( LOGLEVEL_NORMAL, "ThreadPool(" + m_poolName + "): Successfully activated dedicated delegator for task type \"" + taskConsumer->GetType() +
            "\" with task ID " + UInt32ToString( task->GetTaskId() ) + " and thread ID " + ToString( delegator->GetThreadID() )  );
        
        TThreadStartedEventData threadIdData( delegator->GetThreadID() );
        NotifyObserversFromThread( ThreadStartedEvent, &threadIdData );

        return task;
    }
    else
    {
        m_taskDedicatedDelegators.erase( delegator );
        m_inUseTaskObjs.erase( task->GetTaskId() );
        m_allTaskObjs.MarkDormant( task );

        GUCEF_ERROR_LOG( LOGLEVEL_NORMAL, "ThreadPool(" + m_poolName + "): Failed to activate dedicated delegator for task type \"" + taskConsumer->GetType() +
            "\" with task ID " + ToString( task->GetTaskId() )  + " and thread ID " + ToString( delegator->GetThreadID() )  );

        taskConsumer->SetCurrentTask( CTaskPtr() );
        taskConsumer->SetIsInPhasedSetup( false );    // the setup failed: the next start has to set the consumer up anew
        task->SetTaskStatus( CORE::TASKSTATUS_STARTUP_FAILED );
        return task;
    }
}

/*-------------------------------------------------------------------------*/

CFutureResult
CThreadPool::StartTaskChain( const TTaskPtrVector& tasks )
{GUCEF_TRACE;

    TTaskStatus status = ValidateTaskChainForIngress( tasks );
    if ( TaskStatusIsAnError( status ) )
    {
        return status;
    }

    CTaskPtr firstTask = tasks.front();

    {
        // The whole chain is known to the pool before a thread gets the first task: the first task can end as soon as it is
        // set up (it is cancelled, the pool stops), and its end is what ends and releases the tasks after it
        MT::CObjectScopeLock lock( this );

        m_inUseTaskObjs[ firstTask->GetTaskId() ] = firstTask;

        TTaskPtrVector::const_iterator i = tasks.begin();
        ++i;
        while ( i != tasks.end() )
        {
            CTaskPtr task = (*i);
            task->SetTaskStatus( CORE::TASKSTATUS_CHAIN_PREREQ_QUEUED );
            m_inUseTaskObjs[ task->GetTaskId() ] = task;
            ++i;
        }
    }

    CFutureResult future = SetupSingularTaskImpl( firstTask );
    if GUCEF_PREDICT_FALSE( future.HasNoFuture() )
    {
        PerformTaskFailureChainCleanup( firstTask );
        return future;
    }

    // Check to see if setup has been performed yet
    // If it was not explicitly invoked yet we will just incorporate the setup step here
    // The consumer is read while its thread still waits: once it may commence the task can run to its end
    // A task that was cancelled or stopped before it could commence has ended already and has no consumer any more
    CTaskConsumerPtr taskConsumer = firstTask->GetTaskConsumer();
    if ( taskConsumer.IsNULL() )
        return tasks.back();
    GUCEF_SYSTEM_LOG( LOGLEVEL_NORMAL, "ThreadPool(" + m_poolName + "): First chain task of task type \"" + taskConsumer->GetType() +
            "\" with task ID " + ToString( taskConsumer->GetCurrentTaskId() ) +
            ", linked to thread " + ToString( taskConsumer->GetDelegatorThreadId() ) + ", is instructed to commence work. There are "
            + SizeTToString( tasks.size() ) + " tasks in the chain." );

    if ( taskConsumer->GetIsInPhasedSetup() )
    {
        // IMPORTANT: We remove the flag to signal to the delegator it should commence operations
        taskConsumer->SetIsInPhasedSetup( false );
    }

    // We return the last task as that is the task one would wait for to finish the chain
    // any failure earlier in the chain will propagate to the last task as well
    CTaskPtr lastTask = tasks.back();
    return lastTask;
}

/*-------------------------------------------------------------------------*/

CFutureResult
CThreadPool::StartTask( CTaskPtr task )
{GUCEF_TRACE;

    TTaskStatus status = ValidateTaskForIngress( task );
    if ( TaskStatusIsAnError( status ) )
    {
        return status;
    }

    CFutureResult future = SetupSingularTaskImpl( task );
    if GUCEF_PREDICT_FALSE( future.HasNoFuture() )
        return future;

    // Check to see if setup has been performed yet
    // If it was not explicitly invoked yet we will just incorporate the setup step here
    // The consumer is read while its thread still waits: once it may commence the task can run to its end
    // A task that was cancelled or stopped before it could commence has ended already and has no consumer any more
    CTaskConsumerPtr taskConsumer = task->GetTaskConsumer();
    if ( taskConsumer.IsNULL() )
        return task;
    GUCEF_SYSTEM_LOG( LOGLEVEL_NORMAL, "ThreadPool(" + m_poolName + "): Task of task type \"" + taskConsumer->GetType() +
            "\" with task ID " + ToString( taskConsumer->GetCurrentTaskId() ) +
            ", linked to thread " + ToString( taskConsumer->GetDelegatorThreadId() ) + ", is instructed to commence work" );

    if ( taskConsumer->GetIsInPhasedSetup() )
    {
        // IMPORTANT: We remove the flag to signal to the delegator it should commence operations
        taskConsumer->SetIsInPhasedSetup( false );
    }

    return task;
}

/*-------------------------------------------------------------------------*/

CFutureResult
CThreadPool::StartTaskWithConsumer( CTaskConsumerPtr taskConsumer  ,
                                    CICloneable* taskData          ,
                                    bool assumeOwnershipOfTaskData )
{GUCEF_TRACE;

    if ( taskConsumer.IsNULL() )
    {
        GUCEF_ERROR_LOG( LOGLEVEL_NORMAL, "ThreadPool(" + m_poolName + "): Cannot start task because a nullptr is passed as the taskConsumer" );
        return CTask::CreateSharedObjWithParam( CORE::TASKSTATUS_UNDEFINED );
    }

    // Check to see if setup has been performed yet
    // If it was not explicitly invoked yet we will just incorporate the setup step here
    if ( !taskConsumer->GetIsInPhasedSetup() )
    {
        // The task is handed back as given by the setup: the consumer only learns about its current task
        // once the thread of its delegator got to it, which is not necessarily the case yet
        CFutureResult future = SetupSingularTask( taskConsumer, taskData, assumeOwnershipOfTaskData );
        if GUCEF_PREDICT_FALSE( future.HasNoFuture() )
            return future;

        GUCEF_SYSTEM_LOG( LOGLEVEL_NORMAL, "ThreadPool(" + m_poolName + "): Task of task type \"" + taskConsumer->GetType() +
                "\" with task ID " + ToString( future.GetTaskId() ) + " is instructed to commence work" );

        // IMPORTANT: We remove the flag to signal to the delegator it should commence operations
        taskConsumer->SetIsInPhasedSetup( false );
        return future;
    }

    // Everything taken from the consumer is taken while its thread still waits: once it may commence the task
    // can run to its end, after which the consumer no longer refers to it
    CTaskPtr task = taskConsumer->GetCurrentTask();
    GUCEF_SYSTEM_LOG( LOGLEVEL_NORMAL, "ThreadPool(" + m_poolName + "): Task of task type \"" + taskConsumer->GetType() +
            "\" with task ID " + ToString( taskConsumer->GetCurrentTaskId() ) +
            ", linked to thread " + ToString( taskConsumer->GetDelegatorThreadId() ) + ", is instructed to commence work" );

    // IMPORTANT: We remove the flag to signal to the delegator it should commence operations
    taskConsumer->SetIsInPhasedSetup( false );
    return task;
}

/*-------------------------------------------------------------------------*/

CFutureResult
CThreadPool::StartTask( const CString& taskType        ,
                        CICloneable* taskData          ,
                        bool assumeOwnershipOfTaskData )
{GUCEF_TRACE;

    // Delegators whose threads ended are released before our lock is taken: destroying one notifies our mailbox,
    // and the pulse that empties the mailbox may be waiting for our lock (RemoveDelegator()), a deadlock otherwise
    ReleaseRetiredDelegators();

    return StartTaskImpl( taskType, taskData, assumeOwnershipOfTaskData );
}

/*-------------------------------------------------------------------------*/

CFutureResult
CThreadPool::StartTaskImpl( const CString& taskType        ,
                            CICloneable* taskData          ,
                            bool assumeOwnershipOfTaskData )
{GUCEF_TRACE;

    MT::CObjectScopeLock lock( this );

    if ( !AcceptsNewWork() )
    {        
        return CTask::CreateSharedObjWithParam( CORE::TASKSTATUS_RESOURCE_LIMIT_REACHED );
    }

    CTaskConsumerPtr taskConsumer;
    if ( !GetOrCreateTaskConsumerOfType( taskType, taskConsumer ) || taskConsumer.IsNULL() )
    {
        GUCEF_ERROR_LOG( LOGLEVEL_IMPORTANT, "ThreadPool(" + m_poolName + "): Failed to start task of type \"" + taskType +
            " because no such task type is known" );

        return CTask::CreateSharedObjWithParam( CORE::TASKSTATUS_TASKTYPE_INVALID );
    }

    CFutureResult taskFuture = SetupSingularTaskImpl( taskConsumer, taskData, assumeOwnershipOfTaskData, GUCEF_NULL, true );
    if ( taskFuture.HasAFuture() )
    {
        // The consumer is read while its thread still waits: once it may commence the task can run to its end
        GUCEF_SYSTEM_LOG( LOGLEVEL_NORMAL, "ThreadPool(" + m_poolName + "): Task of task type \"" + taskType +
                "\" with task ID " + ToString( taskConsumer->GetCurrentTaskId() ) +
                ", linked to thread " + ToString( taskConsumer->GetDelegatorThreadId() ) + ", is instructed to commence work" );

        // IMPORTANT: We remove the flag to signal to the delegator it should commence operations
        taskConsumer->SetIsInPhasedSetup( false );
        return taskFuture;
    }
    else
    {
        GUCEF_ERROR_LOG( LOGLEVEL_IMPORTANT, "ThreadPool(" + m_poolName + "): Failed to start task of type \"" + taskType +
            "\" with task ID " + UInt32ToString( taskConsumer->GetCurrentTaskId() )  + " because task setup failed" );
        return taskFuture;
    }
}

/*-------------------------------------------------------------------------*/

CFutureResult
CThreadPool::StartTask( const CString& taskType        ,
                        const CDataNode& taskData      ,
                        bool assumeOwnershipOfTaskData )
{GUCEF_TRACE;

    TAbstractTaskDataFactory::TProductPtr taskDataPtr = m_taskDataFactory.Create( taskType );
    if ( taskDataPtr.IsNULL() )
    {
        GUCEF_ERROR_LOG( LOGLEVEL_NORMAL, "ThreadPool(" + m_poolName + "):StartTask: Task of type \"" + taskType + "\" cannot be created because no task data factory exists for the given type" );
        return CTask::CreateSharedObjWithParam( CORE::TASKSTATUS_TASKTYPE_INVALID );
    }

    CDataNodeSerializableSettings defaultSerializerSettings;
    if ( !taskDataPtr->Deserialize( taskData, defaultSerializerSettings ) )
    {
        GUCEF_ERROR_LOG( LOGLEVEL_NORMAL, "ThreadPool(" + m_poolName + "):StartTask: Task of type \"" + taskType + "\" cannot be created because deserialization of the task data failed" );
        return CTask::CreateSharedObjWithParam( CORE::TASKSTATUS_TASKDATA_INVALID );
    }

    // Now start the task with the data we constructed    
    return StartTask( taskType, taskDataPtr.GetPointerAlways(), assumeOwnershipOfTaskData );
}

/*-------------------------------------------------------------------------*/

bool 
CThreadPool::TaskOfTypeExists( const CString& taskType  , 
                               UInt32* taskIdIfExists   , 
                               TSystemThreadId* threadIdIfExists ,
                               TTaskStatus* taskStatus  ) const
{GUCEF_TRACE;

    // The in-use tasks are copied under the pool lock and asked about their type after it was released: the pool lock
    // is not held for the task locks of all tasks in use. The answer is a snapshot; StartTaskIfNoneExists() holds the
    // pool lock around this check and the start
    TTaskPtrVector inUseTasks;
    {
        MT::CObjectScopeReadOnlyLock readerLock( this );

        inUseTasks.reserve( m_inUseTaskObjs.size() );
        TTaskId2TaskPtrMap::const_iterator i = m_inUseTaskObjs.begin();
        while ( i != m_inUseTaskObjs.end() )
        {
            inUseTasks.push_back( (*i).second );
            ++i;
        }
    }

    TTaskPtrVector::const_iterator t = inUseTasks.begin();
    while ( t != inUseTasks.end() )
    {
        const CTaskPtr& task = (*t);

        if ( !task.IsNULL() && taskType == task->GetTaskType() )
        {
            if ( GUCEF_NULL != taskIdIfExists )
                *taskIdIfExists = task->GetTaskId();    
            if ( GUCEF_NULL != threadIdIfExists )
                *threadIdIfExists = task->GetThreadId(); 
            if ( GUCEF_NULL != taskStatus )
                *taskStatus = task->GetTaskStatus(); 

            return true;
        }
        ++t;
    }

    if ( GUCEF_NULL != taskIdIfExists )
        *taskIdIfExists = 0;    
    if ( GUCEF_NULL != threadIdIfExists )
        *threadIdIfExists = 0; 
    if ( GUCEF_NULL != taskStatus )
        *taskStatus = CORE::TASKSTATUS_UNDEFINED; 

    return false;
}

/*-------------------------------------------------------------------------*/

CFutureResult
CThreadPool::StartTaskIfNoneExists( const CString& taskType        ,
                                    CICloneable* taskData          ,
                                    bool assumeOwnershipOfTaskData )
{GUCEF_TRACE;

    // The retired delegators are released before the lock is taken, the start below runs with it held (see StartTaskImpl())
    ReleaseRetiredDelegators();

    MT::CObjectScopeLock lock( this );

    // Check if a task of the type given already exists while we have the lock
    UInt32 taskIdIfExists = 0;   
    TSystemThreadId threadIdIfExists = 0;
    TTaskStatus taskStatus = CORE::TASKSTATUS_UNDEFINED;
    if ( TaskOfTypeExists( taskType, &taskIdIfExists, &threadIdIfExists, &taskStatus ) )
    {
        GUCEF_SYSTEM_LOG( LOGLEVEL_NORMAL, "ThreadPool(" + m_poolName + "):StartTaskIfNoneExists: Task of type \"" + taskType + "\" with ID " +
                                            UInt32ToString( taskIdIfExists ) + " already exists and its using thread with ID " + ToString( threadIdIfExists ) );
        return CTask::CreateSharedObjWithParam( CORE::TASKSTATUS_TASK_WITH_TYPE_EXISTS );
    }


    // No such task exists, just create a new one    
    return StartTaskImpl( taskType, taskData, assumeOwnershipOfTaskData );
}

/*-------------------------------------------------------------------------*/

CFutureResult 
CThreadPool::StartTaskIfNoneExists( const CString& taskType   ,
                                    const CDataNode& taskData )
{GUCEF_TRACE;

    // The retired delegators are released before the lock is taken, the start below runs with it held (see StartTaskImpl())
    ReleaseRetiredDelegators();

    MT::CObjectScopeLock lock( this );

    // Check if a task of the type given already exists while we have the lock
    UInt32 taskIdIfExists = 0;   
    TSystemThreadId threadIdIfExists = 0;
    TTaskStatus taskStatus = CORE::TASKSTATUS_UNDEFINED;
    if ( TaskOfTypeExists( taskType, &taskIdIfExists, &threadIdIfExists, &taskStatus ) )
    {
        GUCEF_SYSTEM_LOG( LOGLEVEL_NORMAL, "ThreadPool(" + m_poolName + "):StartTaskIfNoneExists: Task of type \"" + taskType + "\" with ID " +
                                            UInt32ToString( taskIdIfExists ) + " already exists and its using thread with ID " + ToString( threadIdIfExists ) );
        return CTask::CreateSharedObjWithParam( CORE::TASKSTATUS_TASK_WITH_TYPE_EXISTS );
    }

    // No such task exists, just create a new one
    // First we must construct the task data
    
    TAbstractTaskDataFactory::TProductPtr taskDataPtr = m_taskDataFactory.Create( taskType );
    if ( taskDataPtr.IsNULL() )
    {
        GUCEF_ERROR_LOG( LOGLEVEL_NORMAL, "ThreadPool(" + m_poolName + "):StartTaskIfNoneExists: Task of type \"" + taskType + "\" cannot be created because no task data factory exists for the given type" );
        return CTask::CreateSharedObjWithParam( CORE::TASKSTATUS_TASKTYPE_INVALID );
    }

    CDataNodeSerializableSettings defaultSerializerSettings;
    if ( !taskDataPtr->Deserialize( taskData, defaultSerializerSettings ) )
    {
        GUCEF_ERROR_LOG( LOGLEVEL_NORMAL, "ThreadPool(" + m_poolName + "):StartTaskIfNoneExists: Task of type \"" + taskType + "\" cannot be created because deserialization of the task data failed" );
        return CTask::CreateSharedObjWithParam( CORE::TASKSTATUS_TASKDATA_INVALID );
    }

    // Now start the task with the data we constructed    
    return StartTaskImpl( taskType, taskDataPtr.GetPointerAlways(), false );
}

/*-------------------------------------------------------------------------*/

void
CThreadPool::TaskCleanup( CTaskPtr task )
{GUCEF_TRACE;

    if ( task.IsNULL() )
        return;

    CountEndedTask( task );

    // A run of a scheduled job: what its scheduler is told once the task object is given back below (the object can
    // be reused for another task from then on, so everything is read before)
    CJobSchedulerRunLinkPtr runLink;
    CString scheduledJobId;
    UInt64 scheduledRunId = 0;
    UInt32 endedTaskId = 0;
    TTaskStatus endedStatus = CORE::TASKSTATUS_UNDEFINED;
    CString endedStatusExtra;
    if ( task->GetScheduledRun( runLink, scheduledJobId, scheduledRunId ) )
    {
        endedTaskId = task->GetTaskId();
        endedStatus = task->GetTaskStatus();
        endedStatusExtra = task->GetTaskStatusExtraInfo();
    }

    // Make sure we update the bi-directional link, breaking it
    // Otherwise you will end up with a memory leak
    CTaskConsumerPtr taskConsumer = task->GetTaskConsumer();
    task->SetTaskConsumer( CTaskConsumerPtr() );
    if ( !taskConsumer.IsNULL() )
    {
        taskConsumer->SetCurrentTask( CTaskPtr() );
        taskConsumer->SetTaskDelegator( TTaskDelegatorBasicPtr() );
    }

    // Update our 'free lists' administration for the task    
    if ( task->IsTaskPartOfAChain() )
    {
        // For a chain its all or nothing: the pool lets go of it when its last task ended. A task which ended in any other
        // way than that it finished ends the chain: the tasks after it do not get their turn
        if ( task->IsLastTaskInAChain() )
        {
            TTaskPtrVector chainTasks;
            size_t tasksBefore = 0;
            GetChainTasksInUse( task, chainTasks, tasksBefore );
            ReleaseTasks( chainTasks );
        }
        else
        if ( CORE::TASKSTATUS_FINISHED != task->GetTaskStatus() )
        {
            PerformTaskFailureChainCleanup( task );
        }
    }
    else
    {
        // If there is only one task its always the last in the chain
        MT::CObjectScopeLock lock( this );

        m_inUseTaskObjs.erase( task->GetTaskId() );
        m_allTaskObjs.MarkDormant( task );
    }
    

    // Update our 'free lists' administration for the task consumer
    if ( !taskConsumer.IsNULL() && taskConsumer->IsOwnedByThreadPool() )
    {
        // A consumer references its pool: kept in the free list with that reference it would keep this pool alive
        // It gets the reference back when it is used again
        taskConsumer->SetThreadPool( ThreadPoolPtr() );

        MT::CObjectScopeLock lock( this );
        m_freeTaskConsumers[ taskConsumer->GetType() ].insert( taskConsumer );
    }

    // no lock of the pool is held here: the scheduler takes its own (CJobScheduler::OnRunTaskEnded())
    if ( !runLink.IsNULL() )
        runLink->OnRunTaskEnded( scheduledRunId, endedTaskId, endedStatus, endedStatusExtra );
}

/*-------------------------------------------------------------------------*/

void
CThreadPool::GetChainTasksInUse( const CTaskPtr& task, TTaskPtrVector& chainTasks, size_t& tasksBefore ) const
{GUCEF_TRACE;

    tasksBefore = 0;
    CTask::TTaskIdVector chainTaskIds;
    TIntegerTypeUsedForTaskId ownTaskId = 0;
    task->GetChainTaskIds( chainTaskIds, ownTaskId );
    chainTasks.reserve( chainTaskIds.size() );

    MT::CObjectScopeReadOnlyLock readLock( this );
    bool isBefore = true;
    for ( size_t i=0; i<chainTaskIds.size(); ++i )
    {
        if ( ownTaskId == chainTaskIds[ i ] )
            isBefore = false;

        TTaskId2TaskPtrMap::const_iterator n = m_inUseTaskObjs.find( chainTaskIds[ i ] );
        if ( n != m_inUseTaskObjs.end() )
        {
            chainTasks.push_back( (*n).second );
            if ( isBefore )
                ++tasksBefore;
        }
    }
}

/*-------------------------------------------------------------------------*/

void
CThreadPool::ReleaseTasks( const TTaskPtrVector& tasks )
{GUCEF_TRACE;

    MT::CObjectScopeLock lock( this );
    for ( size_t i=0; i<tasks.size(); ++i )
    {
        m_inUseTaskObjs.erase( tasks[ i ]->GetTaskId() );
        m_allTaskObjs.MarkDormant( tasks[ i ] );
    }
}

/*-------------------------------------------------------------------------*/

void
CThreadPool::PerformTaskFailureChainCleanup( CTaskPtr task )
{GUCEF_TRACE;

    if ( task.IsNULL() || !task->IsTaskPartOfAChain() )
        return;

    TTaskPtrVector chainTasks;
    size_t tasksBefore = 0;
    GetChainTasksInUse( task, chainTasks, tasksBefore );

    // The tasks after this one fail with it, but for those which ended already (cancelled together with the task)
    for ( size_t i=tasksBefore; i<chainTasks.size(); ++i )
    {
        if ( chainTasks[ i ] != task )
            chainTasks[ i ]->SetTaskStatusIfNotEnded( CORE::TASKSTATUS_CHAIN_PREREQ_FAILED );
    }

    ReleaseTasks( chainTasks );
}

/*-------------------------------------------------------------------------*/

void
CThreadPool::OnTaskStartup( CTaskPtr task )
{GUCEF_TRACE;

    if GUCEF_PREDICT_TRUE( !task.IsNULL() )
    {
        UInt64 startedAtMs = CSystemMonotonicClock::Instance().GetMonotonicTimeInMs();
        if ( 0 == startedAtMs )
            startedAtMs = 1;    // 0 means not started
        task->SetStartedAtMs( startedAtMs );
        UInt64 queuedAtMs = task->GetQueuedAtMs();
        if ( 0 != queuedAtMs && startedAtMs > queuedAtMs )
            m_cumulativeQueueWaitMs.FetchAdd( startedAtMs - queuedAtMs, MT::MEMORDER_RELAXED );
        m_startedTotal.FetchAdd( 1, MT::MEMORDER_RELAXED );
        m_runningTasks.FetchAdd( 1, MT::MEMORDER_RELAXED );

        TTaskStartupEventData eData( task->GetTaskId() ); 
        NotifyObserversFromThread( TaskStartupEvent, &eData ); 
    }
}

/*-------------------------------------------------------------------------*/

void
CThreadPool::OnTaskStarted( CTaskPtr task )
{GUCEF_TRACE;

    if GUCEF_PREDICT_TRUE( !task.IsNULL() )
    {
        GUCEF_DEBUG_LOG( LOGLEVEL_NORMAL, "ThreadPool(" + m_poolName + "): Task with ID " + ToString( task->GetTaskId() ) + " started" );

        TTaskStartedEventData eData( task->GetTaskId() ); 
        NotifyObserversFromThread( TaskStartedEvent, &eData ); 
    }
}

/*-------------------------------------------------------------------------*/

void
CThreadPool::OnTaskStartupFailed( CTaskPtr task )
{GUCEF_TRACE;

    if GUCEF_PREDICT_TRUE( !task.IsNULL() )
    {
        GUCEF_DEBUG_LOG( LOGLEVEL_NORMAL, "ThreadPool(" + m_poolName + "): Task with ID " + ToString( task->GetTaskId() ) + " failed startup" );

        TTaskStartupFailedEventData eData( task->GetTaskId() ); 
        NotifyObserversFromThread( TaskStartupFailedEvent, &eData );

        PerformTaskFailureChainCleanup( task );
    }
}

/*-------------------------------------------------------------------------*/

void
CThreadPool::OnTaskKilled( CTaskPtr task )
{GUCEF_TRACE;

    if GUCEF_PREDICT_TRUE( !task.IsNULL() )
    {
        GUCEF_DEBUG_LOG( LOGLEVEL_NORMAL, "ThreadPool(" + m_poolName + "): Task with ID " + ToString( task->GetTaskId() ) + " was killed" );

        TTaskKilledEventData eData( task->GetTaskId() ); 
        NotifyObserversFromThread( TaskKilledEvent, &eData );

        PerformTaskFailureChainCleanup( task );
    }
}

/*-------------------------------------------------------------------------*/

void
CThreadPool::OnTaskStopped( CTaskPtr task )
{GUCEF_TRACE;

    if GUCEF_PREDICT_TRUE( !task.IsNULL() )
    {
        GUCEF_DEBUG_LOG( LOGLEVEL_NORMAL, "ThreadPool(" + m_poolName + "): Task with ID " + ToString( task->GetTaskId() ) + " was stopped" );

        TTaskStoppedEventData eData( task->GetTaskId() ); 
        NotifyObserversFromThread( TaskStoppedEvent, &eData ); 
    }
}

/*-------------------------------------------------------------------------*/

void
CThreadPool::OnTaskStoppedBeforeStart( CTaskPtr task )
{GUCEF_TRACE;

    OnTaskStopped( task );

    // Only the end of this task would have started the ones after it in a chain
    PerformTaskFailureChainCleanup( task );
}

/*-------------------------------------------------------------------------*/

void
CThreadPool::OnTaskPaused( CTaskPtr task )
{GUCEF_TRACE;

    if GUCEF_PREDICT_TRUE( !task.IsNULL() )
    {
        GUCEF_DEBUG_LOG( LOGLEVEL_NORMAL, "ThreadPool(" + m_poolName + "): Task with ID " + ToString( task->GetTaskId() ) + " was paused" );

        TTaskPausedEventData eData( task->GetTaskId() ); 
        NotifyObserversFromThread( TaskPausedEvent, &eData ); 
    }
}

/*-------------------------------------------------------------------------*/

void
CThreadPool::OnTaskResumed( CTaskPtr task )
{GUCEF_TRACE;

    if GUCEF_PREDICT_TRUE( !task.IsNULL() )
    {
        GUCEF_DEBUG_LOG( LOGLEVEL_NORMAL, "ThreadPool(" + m_poolName + "): Task with ID " + ToString( task->GetTaskId() ) + " has resumed" );

        TTaskResumedEventData eData( task->GetTaskId() ); 
        NotifyObserversFromThread( TaskResumedEvent, &eData ); 
    }
}

/*-------------------------------------------------------------------------*/

void
CThreadPool::OnTaskFinished( CTaskPtr task )
{GUCEF_TRACE;

    if GUCEF_PREDICT_TRUE( !task.IsNULL() )
    {
        GUCEF_DEBUG_LOG( LOGLEVEL_NORMAL, "ThreadPool(" + m_poolName + "): Task with ID " + ToString( task->GetTaskId() ) + " has finished" );

        TTaskFinishedEventData eData( task->GetTaskId() ); 
        NotifyObserversFromThread( TaskFinishedEvent, &eData );

        if ( task->IsTaskPartOfAChain() )
        {
            CTaskPtr nextTask = task->GetNextTask();
            if ( nextTask.IsNULL() )
            {
                // The last task is let go of in TaskCleanup(). Otherwise the pool no longer has the next task: the chain is done
                if ( !task->IsLastTaskInAChain() )
                    PerformTaskFailureChainCleanup( task );
            }
            else
            {
                // Either this thread gives the next task its turn or another thread ended it before that, not both: a task
                // that is queued is ended by the thread that takes it from the queue or by whoever takes it out of the queue
                if ( !nextTask->SetTaskStatusIfNotEnded( CORE::TASKSTATUS_QUEUED ) )
                {
                    // The rest of the chain was cancelled while this task ran: the chain is done
                    PerformTaskFailureChainCleanup( task );
                    return;
                }

                CFutureResult future = QueueTask( nextTask );
                if ( future.HasNoFuture() )
                {
                    GUCEF_ERROR_LOG( LOGLEVEL_NORMAL, "ThreadPool(" + m_poolName + "):OnTaskFinished: Failed to queue next task in chain (id=" +
                        ToString( nextTask->GetTaskId() ) + ") for task with ID " + ToString( task->GetTaskId() ) );

                    // The tasks after it can never start: whoever waits for them has to be told
                    PerformTaskFailureChainCleanup( task );
                }
                else
                {
                    GUCEF_DEBUG_LOG( LOGLEVEL_NORMAL, "ThreadPool(" + m_poolName + "):OnTaskFinished: Queued next task in chain (id=" +
                        ToString( nextTask->GetTaskId() ) + ") for task with ID " + ToString( task->GetTaskId() ) );
                }
            }
        }
    }
}

/*-------------------------------------------------------------------------*/

CThreadPool::TTaskDelegatorBasicPtr
CThreadPool::GetDelegatorForTaskId( TIntegerTypeUsedForTaskId taskID ,
                                    bool& taskExists                 ) const
{GUCEF_TRACE;

    taskExists = false;
    MT::CObjectScopeReadOnlyLock readLock( this );

    TTaskId2TaskPtrMap::const_iterator i = m_inUseTaskObjs.find( taskID );
    if ( i != m_inUseTaskObjs.end() )
    {
        CTaskPtr task = (*i).second;

        readLock.EarlyReaderUnlock();

        if ( !task.IsNULL() )
        {
            taskExists = true;
            CTaskConsumerPtr taskConsumer = task->GetTaskConsumer();
            if ( !taskConsumer.IsNULL() )
            {
                TTaskDelegatorBasicPtr delegator = taskConsumer->GetTaskDelegator();
                return delegator;
            }
        }
    }

    return CThreadPool::TTaskDelegatorBasicPtr();
}

/*-------------------------------------------------------------------------*/

bool
CThreadPool::PauseTask( const UInt32 taskID          ,
                        const bool force             ,
                        const bool okIfTaskIsUnknown )
{GUCEF_TRACE;

    bool taskExists = false;
    TTaskDelegatorBasicPtr delegator = GetDelegatorForTaskId( taskID, taskExists );
    if ( !delegator.IsNULL() )
    {
        delegator->Pause( force );                    

        GUCEF_SYSTEM_LOG( LOGLEVEL_NORMAL, "ThreadPool(" + m_poolName + "): Paused task with ID " + ToString( taskID ) );
        TTaskPausedEventData eData( taskID );
        NotifyObserversFromThread( TaskPausedEvent, &eData );
        return true;
    }
    else
    {
        if ( !taskExists )
        {
            GUCEF_SYSTEM_LOG( LOGLEVEL_NORMAL, "ThreadPool(" + m_poolName + "): Cannot pause task with ID " + ToString( taskID ) + ". It is not known to this pool" );
            return okIfTaskIsUnknown;
        }
        return true;
    }
}

/*-------------------------------------------------------------------------*/

bool
CThreadPool::ResumeTask( const UInt32 taskID          ,
                         const bool okIfTaskIsUnknown )
{GUCEF_TRACE;

    bool taskExists = false;
    TTaskDelegatorBasicPtr delegator = GetDelegatorForTaskId( taskID, taskExists );
    if ( !delegator.IsNULL() )
    {
        delegator->Resume();

        GUCEF_SYSTEM_LOG( LOGLEVEL_NORMAL, "ThreadPool(" + m_poolName + "): Resumed task with ID " + ToString( taskID ) );
        TTaskResumedEventData eData( taskID );
        NotifyObserversFromThread( TaskResumedEvent, &eData );
        return true;
    }
    else
    {
        if ( !taskExists )
        {
            GUCEF_SYSTEM_LOG( LOGLEVEL_NORMAL, "ThreadPool(" + m_poolName + "): Cannot resume task with ID " + ToString( taskID ) + ". It is not known to this pool" );
            return okIfTaskIsUnknown;
        }
        return true;
    }
}

/*-------------------------------------------------------------------------*/

bool
CThreadPool::RequestTaskToStop( const UInt32 taskID    ,
                                bool callerShouldWait  ,
                                bool okIfTaskIsUnknown )
{GUCEF_TRACE;

    bool taskExists = false;
    TTaskDelegatorBasicPtr delegator = GetDelegatorForTaskId( taskID, taskExists );
    if ( !delegator.IsNULL() )
    {
        delegator->Deactivate( false, callerShouldWait );

        GUCEF_SYSTEM_LOG( LOGLEVEL_NORMAL, "ThreadPool(" + m_poolName + "): Requested task with ID " + ToString( taskID ) + " to stop" );
        TTaskResumedEventData eData( taskID );
        NotifyObserversFromThread( TaskResumedEvent, &eData );
        return true;
    }
    else
    {
        if ( taskExists )
        {
            GUCEF_SYSTEM_LOG( LOGLEVEL_NORMAL, "ThreadPool(" + m_poolName + "): task with ID " + ToString( taskID ) + " is known but not active" );
            return true;
        }
        else
        {
            GUCEF_SYSTEM_LOG( LOGLEVEL_NORMAL, "ThreadPool(" + m_poolName + "): Cannot ask task with ID " + ToString( taskID ) + " to stop. It is not known to this pool" );
            return okIfTaskIsUnknown;
        }        
    }
}

/*-------------------------------------------------------------------------*/

bool
CThreadPool::RequestTaskToStop( CTaskConsumerPtr taskConsumer ,
                                bool callerShouldWait         )
{GUCEF_TRACE;

    if ( !taskConsumer.IsNULL() )
        return RequestTaskToStop( taskConsumer->GetCurrentTaskId(), callerShouldWait );
    return false;
}

/*-------------------------------------------------------------------------*/

bool
CThreadPool::RequestTaskCancellation( const UInt32 taskId    ,
                                      bool callerShouldWait  ,
                                      bool okIfTaskIsUnknown )
{GUCEF_TRACE;

    CTaskPtr task = GetTaskObjById( taskId );
    if ( task.IsNULL() )
    {
        GUCEF_DEBUG_LOG( LOGLEVEL_NORMAL, "ThreadPool(" + m_poolName + "): Cannot cancel task with ID " + ToString( taskId ) + ", it is not known to this pool" );
        return okIfTaskIsUnknown;
    }

    // A task which has ended can no longer be cancelled, which is not a problem
    if ( TaskStatusIsAnEndState( task->GetTaskStatus() ) )
        return true;

    // The tasks which come after this one in a chain can no longer run if this one does not finish, they are cancelled with it
    CTask::TTaskPtrSet upcomingTasks;
    const bool isChained = task->IsTaskPartOfAChain();
    if ( isChained )
        task->GetAllUpcomingTasksInChain( upcomingTasks );

    typedef GUCEF::set< TIntegerTypeUsedForTaskId > TTaskIdSet;
    TTaskIdSet idsToCancel;
    idsToCancel.insert( taskId );
    for ( CTask::TTaskPtrSet::const_iterator u = upcomingTasks.begin(); u != upcomingTasks.end(); ++u )
        idsToCancel.insert( (*u)->GetTaskId() );

    // Whatever is still waiting in the queue is taken out of it and will never start
    // The queue is not walked with the task getters (the mailbox lock stays a leaf, see GetQueuedTasksSnapshot()):
    // the queued tasks to cancel are picked from a copy, which keeps them referenced, and then taken out of the queue
    // by identity. A task a thread took from the queue meanwhile is not removed and is cancelled through its delegator
    TTaskIdSet idsRemovedFromQueue;
    {
        TTaskPtrVector queuedTasks;
        GetQueuedTasksSnapshot( queuedTasks );

        GUCEF::set< const CTask* > tasksToRemove;
        for ( TTaskPtrVector::const_iterator q = queuedTasks.begin(); q != queuedTasks.end(); ++q )
        {
            if ( idsToCancel.find( (*q)->GetTaskId() ) != idsToCancel.end() )
                tasksToRemove.insert( (*q).GetPointerAlways() );
        }

        if ( !tasksToRemove.empty() )
        {
            TTaskPtrVector removedTasks;
            RemoveFromTaskQueue( tasksToRemove, removedTasks );
            for ( TTaskPtrVector::const_iterator r = removedTasks.begin(); r != removedTasks.end(); ++r )
                idsRemovedFromQueue.insert( (*r)->GetTaskId() );
        }
    }

    // A task which is not running does not have a thread which can end it, so we do it here: it is not going to start.
    // This is the case for the tasks we just took out of the queue and for those waiting for a prerequisite task in a chain.
    // Anything else is already in the hands of a thread, which will end the task as cancelled when it stops it.
    // The task before a waiting one can end at this moment and give it its turn: the status is checked and changed as one
    // step, so the task is ended here or queued there (OnTaskFinished()). A queued one has its cancellation mark by then
    // and is ended by the thread that takes it.
    // This goes from the last task to the first: a task passes its end state on to the next one, which has to be ended by then
    TTaskPtrVector chainTasks;
    size_t tasksBefore = 0;
    if ( isChained )
        GetChainTasksInUse( task, chainTasks, tasksBefore );
    else
        chainTasks.push_back( task );

    TTaskPtrVector endedHere;
    bool mainTaskEndedHere = false;
    for ( size_t i=chainTasks.size(); i>tasksBefore; --i )
    {
        CTaskPtr candidate = chainTasks[ i-1 ];
        if ( candidate->IsTaskInEndState() )
            continue;

        candidate->SetCancellationRequested( true );

        const bool removedFromQueue = idsRemovedFromQueue.find( candidate->GetTaskId() ) != idsRemovedFromQueue.end();
        if ( removedFromQueue ? candidate->SetTaskStatusIfNotEnded( CORE::TASKSTATUS_CANCELLED )
                              : candidate->ReplaceTaskStatus( CORE::TASKSTATUS_CHAIN_PREREQ_QUEUED, CORE::TASKSTATUS_CANCELLED ) )
        {
            endedHere.push_back( candidate );
            if ( candidate == task )
                mainTaskEndedHere = true;
        }
        else
        if ( candidate != task )
        {
            // it has got its turn meanwhile: the thread it is with sees the mark now, not after a cycle delay of the task
            bool taskExists = false;
            TTaskDelegatorBasicPtr delegator = GetDelegatorForTaskId( candidate->GetTaskId(), taskExists );
            if ( !delegator.IsNULL() )
                delegator->CancelCurrentTask( candidate->GetTaskId() );
        }
    }

    for ( size_t i=endedHere.size(); i>0; --i )
    {
        GUCEF_SYSTEM_LOG( LOGLEVEL_NORMAL, "ThreadPool(" << m_poolName << "): Task with ID " << endedHere[ i-1 ]->GetTaskId() << " was cancelled before it started" );
        OnTaskStopped( endedHere[ i-1 ] );
    }

    if ( !endedHere.empty() )
    {
        // A task of the chain that did not end yet still has to run or runs. The chain is then released when that task ends:
        // it finds that the task after it has ended already (see OnTaskFinished()). That holds for the task that is cancelled
        // itself too: it can have ended since it was looked at above, after which only this thread is left to release the
        // chain. The tasks after it were ended first and the tasks are looked at after that, so either the thread that
        // ends the task or this one sees that all have ended, or both do
        bool allTasksEnded = true;
        for ( size_t i=0; allTasksEnded && i<chainTasks.size(); ++i )
            allTasksEnded = chainTasks[ i ]->IsTaskInEndState();

        if ( allTasksEnded )
        {
            for ( size_t i=0; i<endedHere.size(); ++i )
                TaskCleanup( endedHere[ i ] );

            // The last task was not among them if another thread cancelled it at the same time
            PerformTaskFailureChainCleanup( task );
        }
    }
    if ( mainTaskEndedHere )
        return true;

    // The task is with a thread already. Only the task is asked to stop, not the thread: the delegator wraps the task
    // up, which ends it as cancelled, and the thread is then free to carry out other work.
    // If there is no delegator yet the thread is about to pick the task up and will see it was cancelled
    bool taskExists = false;
    TTaskDelegatorBasicPtr delegator = GetDelegatorForTaskId( taskId, taskExists );
    if ( !delegator.IsNULL() )
        delegator->CancelCurrentTask( taskId );

    GUCEF_SYSTEM_LOG( LOGLEVEL_NORMAL, "ThreadPool(" + m_poolName + "): Requested task with ID " + ToString( taskId ) + " to cancel" );

    if ( callerShouldWait )
        task->WaitForTaskToFinish( GUCEF_MT_DEFAULT_LOCK_TIMEOUT_IN_MS );
    return true;
}

/*-------------------------------------------------------------------------*/

CTaskPtr
CThreadPool::GetTaskObjById( TIntegerTypeUsedForTaskId taskId ) const
{GUCEF_TRACE;

    MT::CObjectScopeReadOnlyLock readerLock( this );

    TTaskId2TaskPtrMap::const_iterator i = m_inUseTaskObjs.find( taskId );
    if ( i != m_inUseTaskObjs.end() )
    {
        CTaskPtr task = (*i).second;
        readerLock.EarlyReaderUnlock();

        return task;
    }
    return CTaskPtr();
}

/*-------------------------------------------------------------------------*/

CThreadPool::TTaskDelegatorBasicPtr
CThreadPool::GetDelegatorForThreadId( const TSystemThreadId threadId ) const
{GUCEF_TRACE;

    MT::CObjectScopeReadOnlyLock lock( this );

    TTaskDelegatorSet::const_iterator i = m_taskDedicatedDelegators.begin();
    while ( i != m_taskDedicatedDelegators.end() )
    {
        const TTaskDelegatorBasicPtr& delegator = (*i);
        if ( !delegator.IsNULL() && delegator->GetThreadID() == threadId )
        {
            return delegator;
        }
        ++i;
    }
    i = m_taskGenericDelegators.begin();
    while ( i != m_taskGenericDelegators.end() )
    {
        const TTaskDelegatorBasicPtr& delegator = (*i);
        if ( !delegator.IsNULL() && delegator->GetThreadID() == threadId )
        {
            return delegator;
        }
        ++i;
    }
    
    return TTaskDelegatorBasicPtr();
}

/*-------------------------------------------------------------------------*/

bool
CThreadPool::WaitForThreadToFinish( const TSystemThreadId threadId ,
                                    Int32 timeoutInMs     )
{GUCEF_TRACE;

    TTaskDelegatorBasicPtr delegator = GetDelegatorForThreadId( threadId );
    if ( !delegator.IsNULL() )
    {
        GUCEF_DEBUG_LOG( LOGLEVEL_NORMAL, "ThreadPool(" + m_poolName + "):WaitForThreadToFinish: Waiting for thread with ID " + ToString( threadId ) + " to finish" );
        UInt32 waitResult = delegator->WaitForThreadToFinish( timeoutInMs );

        if ( GUCEF_THREAD_WAIT_OK == waitResult         || 
             GUCEF_THREAD_WAIT_ABANDONEND == waitResult )
        {
            GUCEF_DEBUG_LOG( LOGLEVEL_NORMAL, "ThreadPool(" + m_poolName + "):WaitForThreadToFinish: Successfully waited for thread with ID " + ToString( threadId ) + " to finish" );
            return true;
        }
        else
        if ( GUCEF_THREAD_WAIT_TIMEOUT == waitResult )
        {
            GUCEF_DEBUG_LOG( LOGLEVEL_NORMAL, "ThreadPool(" + m_poolName + "):WaitForThreadToFinish: Timeout occurred while waiting for thread with ID " + ToString( threadId ) + " to finish" );
            return false;
        }
        else
        {
            GUCEF_DEBUG_LOG( LOGLEVEL_NORMAL, "ThreadPool(" + m_poolName + "):WaitForThreadToFinish: Error occurred while waiting for thread with ID " + ToString( threadId ) + " to finish" );
            return false;
        }
    }

    // No such thread as such we consider it already finished
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CThreadPool::WaitForTaskToFinish( const UInt32 taskId ,
                                  Int32 timeoutInMs   )
{GUCEF_TRACE;

    MT::CObjectScopeReadOnlyLock readerLock( this );

    TTaskId2TaskPtrMap::iterator i = m_inUseTaskObjs.find( taskId );
    if ( i != m_inUseTaskObjs.end() )
    {
        CTaskPtr task = (*i).second;

        readerLock.EarlyReaderUnlock();

        if ( !task.IsNULL() )
        {
            // compared by MT::GetCurrentThreadID(): the task's GetThreadId() is the operating system's id of its thread,
            // a different number on Linux
            CTask::TTaskDelegatorBasicPtr delegator = task->GetDelegator();
            const bool callerRunsTheTask = !delegator.IsNULL() && delegator->GetPulseDriverThreadId() == MT::GetCurrentThreadID();

            if ( !callerRunsTheTask )
            {
                GUCEF_DEBUG_LOG( LOGLEVEL_NORMAL, "ThreadPool(" + m_poolName + "):WaitForTaskToFinish: Waiting for task with ID " + ToString( taskId ) + " to finish" );

                MT::TLockStatus lockStatus = task->WaitForTaskToFinish( timeoutInMs );

                if ( MT::LOCKSTATUS_OPERATION_SUCCESS == lockStatus )
                {
                    GUCEF_DEBUG_LOG( LOGLEVEL_NORMAL, "ThreadPool(" + m_poolName + "):WaitForTaskToFinish: Successfully waited for task with ID " + ToString( taskId ) + " to finish" );
                    return true;
                }
                else if ( MT::LOCKSTATUS_WAIT_TIMEOUT == lockStatus )
                {
                    GUCEF_DEBUG_LOG( LOGLEVEL_NORMAL, "ThreadPool(" + m_poolName + "):WaitForTaskToFinish: Timeout occurred while waiting for task with ID " + ToString( taskId ) + " to finish" );
                    return false;
                }
                else
                {
                    GUCEF_DEBUG_LOG( LOGLEVEL_NORMAL, "ThreadPool(" + m_poolName + "):WaitForTaskToFinish: Error occurred while waiting for task with ID " + ToString( taskId ) + " to finish" );
                    return false;
                }
            }
            else
            {
                GUCEF_ERROR_LOG( LOGLEVEL_CRITICAL, "ThreadPool(" + m_poolName + "):WaitForTaskToFinish: Task with ID " + ToString( taskId ) + 
                    " is requested to be waited on from thread " + ToString( task->GetThreadId() ) + 
                    " which is also the thread running the task. This is not allowed to prevent deadlocks" );                    
                return false;
            }
        }
        else
        {
            // If a consumer does not have a delegator then it hasnt started yet
            GUCEF_DEBUG_LOG( LOGLEVEL_NORMAL, "ThreadPool(" + m_poolName + "):WaitForTaskToFinish: No such Task with ID " + ToString( taskId ) );
            return true;
        }
    }
    else
    {
        GUCEF_DEBUG_LOG( LOGLEVEL_NORMAL, "ThreadPool(" + m_poolName + "):WaitForTaskToFinish: No such Task with ID " + ToString( taskId ) );
        return true;
    }
}

/*-------------------------------------------------------------------------*/

bool
CThreadPool::WaitForTaskToFinish( CTaskConsumerPtr taskConsumer ,
                                  Int32 timeoutInMs             )
{GUCEF_TRACE;

    if ( !taskConsumer.IsNULL() )
        return WaitForTaskToFinish( taskConsumer->GetCurrentTaskId(), timeoutInMs );
    return true;
}

/*-------------------------------------------------------------------------*/

bool 
CThreadPool::WaitForAllTasksToFinish( Int32 timeoutInMs )
{GUCEF_TRACE;

    // first of all we cannot be done waiting on 'ALL' tasks if the queue still has work
    // as such we simply check if there is any mail left in the mailbox or if all remaining
    // mailbox content has been grabbed already for delivery
    
    MT::TLockStatus waitStatus = m_taskQueue.WaitForZeroMailInMailbox( timeoutInMs );
    if ( MT::LOCKSTATUS_OPERATION_SUCCESS == waitStatus )
    {
        // If there is no mail left waiting to be picked up we can go check the actual 'deliveries'
        // if our postal workers (threads) are finished with their tasks or not
        // This is a little more expensive than waiting for the mailbox to clear which is why we wait for that first

        TTaskIdVector taskIds;
        GetAllTaskIdsForTasksWithWork( taskIds, true );

        bool totalSuccess = true;
        TTaskIdVector::iterator i = taskIds.begin();
        while ( i != taskIds.end() )
        {
            totalSuccess = WaitForTaskToFinish( (*i), timeoutInMs ) && totalSuccess;
            ++i;
        }
        return totalSuccess;
    }
    return false;
}

/*-------------------------------------------------------------------------*/

bool 
CThreadPool::WaitForAllThreadsToFinish( Int32 timeoutInMs )
{GUCEF_TRACE;

    TThreadIdVector threadIds;
    GetAllCurrentThreadIds( threadIds );

    bool totalSuccess = true;
    TThreadIdVector::iterator i = threadIds.begin();
    while ( i != threadIds.end() )
    {
        totalSuccess = WaitForThreadToFinish( (*i), timeoutInMs ) && totalSuccess;
        ++i;
    }
    return totalSuccess;
}

/*-------------------------------------------------------------------------*/

void
CThreadPool::GetAllTaskIdsForTasksWithWork( TTaskIdVector& taskIds, bool includeQueued ) const
{GUCEF_TRACE;

    // The queued tasks are collected under the pool and mailbox locks and asked for their id after those were released:
    // the mailbox lock stays a leaf. The in-use map is keyed by task id, no need to ask the tasks.

    TTaskPtrVector queuedTasks;

    {
        MT::CObjectScopeReadOnlyLock readLock( this );

        if ( includeQueued )
        {
            MT::CScopeMutex mailboxReader( m_taskQueue.GetLock() );

            TTaskMailbox::const_iterator i = m_taskQueue.begin( mailboxReader );
            while ( i != m_taskQueue.end() )
            {
                const TTaskMailbox::Mail& mailElement = (*i);
                queuedTasks.push_back( mailElement.eventid );

                ++i;
            }
        }

        TTaskId2TaskPtrMap::const_iterator n = m_inUseTaskObjs.begin();
        while ( n != m_inUseTaskObjs.end() )
        {
            taskIds.push_back( (*n).first );
            ++n;
        }
    }

    TTaskPtrVector::const_iterator q = queuedTasks.begin();
    while ( q != queuedTasks.end() )
    {
        taskIds.push_back( (*q)->GetTaskId() );
        ++q;
    }
}

/*-------------------------------------------------------------------------*/

void 
CThreadPool::GetAllCurrentThreadIds( TThreadIdVector& threadIds ) const
{GUCEF_TRACE;

    MT::CObjectScopeReadOnlyLock lock( this );

    TTaskDelegatorSet::const_iterator i = m_taskDedicatedDelegators.begin();
    while ( i != m_taskDedicatedDelegators.end() )
    {
        const TTaskDelegatorBasicPtr& delegator = (*i);
        if ( !delegator.IsNULL() )
        {
            threadIds.push_back( delegator->GetThreadID() );
        }
        ++i;
    }
    i = m_taskGenericDelegators.begin();
    while ( i != m_taskGenericDelegators.end() )
    {
        const TTaskDelegatorBasicPtr& delegator = (*i);
        if ( !delegator.IsNULL() )
        {
            threadIds.push_back( delegator->GetThreadID() );
        }
        ++i;
    }
}

/*-------------------------------------------------------------------------*/

bool
CThreadPool::IsCallingThreadOfThisPool( void ) const
{GUCEF_TRACE;

    const TThreadId callerIdentity = MT::GetCurrentThreadID();

    MT::CObjectScopeReadOnlyLock lock( this );

    const TTaskDelegatorSet* delegatorSets[ 3 ] = { &m_taskDedicatedDelegators, &m_taskGenericDelegators, &m_retiredDelegators };
    for ( UInt32 s=0; s<3; ++s )
    {
        TTaskDelegatorSet::const_iterator i = delegatorSets[ s ]->begin();
        while ( i != delegatorSets[ s ]->end() )
        {
            if ( !(*i).IsNULL() && (*i)->GetThreadIdentity() == callerIdentity )
                return true;
            ++i;
        }
    }
    return false;
}

/*-------------------------------------------------------------------------*/

bool
CThreadPool::RequestAllTasksToStop( bool waitOnStop, bool acceptNewWork, Int32 timeoutInMs  )
{GUCEF_TRACE;

    GUCEF_SYSTEM_LOG( LOGLEVEL_NORMAL, "ThreadPool(" + m_poolName + "): Requesting all tasks to stop" );

    // First signal to all tasks that we want them to stop doing work.
    // We don't wait yet for them to finish, we do that after signaling all of them and releasing the lock
    // Note that the administration we use to find all tasks is the same one that would be updated by the action
    // as such a 2 step process is needed

    MT::CObjectScopeReadOnlyLock readLock( this );

    m_acceptNewWork.Store( acceptNewWork ? 1 : 0, MT::MEMORDER_RELAXED );

    TTaskId2TaskPtrMap::iterator i = m_inUseTaskObjs.begin();
    while ( i != m_inUseTaskObjs.end() )
    {
        CTaskPtr& task = (*i).second; 
        TTaskDelegatorBasicPtr delegator = task->GetDelegator();
        if ( !delegator.IsNULL() )
        {
            delegator->Deactivate( false, false );

            GUCEF_SYSTEM_LOG( LOGLEVEL_NORMAL, "ThreadPool(" + m_poolName + "): Requested task with ID " + ToString( task->GetTaskId() ) + " to stop" );
        }
        ++i;
    }

    readLock.EarlyReaderUnlock();

    // The threads of the stopped tasks end. Tasks still in the queue need a thread which takes them, a task queued
    // from now on looks after that itself (see QueueTask())
    if ( acceptNewWork && m_taskQueue.HasMail() )
        EnsureUsableWorkerThread();

    // Now comes step 2: Waiting for all tasks to finish
    if ( waitOnStop )
    {
        // Note that this could be considered a snapshot in time when there is no work since its possible new work could come in
        // the relevance is up to the application usage of this functionality
        if ( !WaitForAllTasksToFinish( timeoutInMs ) )
        {
            GUCEF_ERROR_LOG( LOGLEVEL_NORMAL, "ThreadPool(" + m_poolName + "):RequestAllTasksToStop: Failed to wait for all tasks to finish" );
            return false;
        }
        GUCEF_SYSTEM_LOG( LOGLEVEL_NORMAL, "ThreadPool(" + m_poolName + "):RequestAllTasksToStop: Completed wait on all tasks to stop" );
    }

    return true;
}

/*-------------------------------------------------------------------------*/

bool
CThreadPool::RequestAllThreadsToStop( bool waitOnStop, bool acceptNewWork, Int32 timeoutInMs )
{GUCEF_TRACE;

    GUCEF_SYSTEM_LOG( LOGLEVEL_NORMAL, "ThreadPool(" + m_poolName + "): Requesting all tasks to stop" );

    MT::CObjectScopeLock lock( this );
    m_acceptNewWork.Store( acceptNewWork ? 1 : 0, MT::MEMORDER_RELAXED );
    Int32 threadDeltaNeeded = EnforceDesiredNrOfThreads( 0, 0, true );
    lock.EarlyUnlock();

    if ( 0 != threadDeltaNeeded && waitOnStop )
    {
        if ( !WaitForAllTasksToFinish( timeoutInMs ) )
        {
            GUCEF_ERROR_LOG( LOGLEVEL_NORMAL, "ThreadPool(" + m_poolName + "):RequestAllThreadsToStop: Failed to wait for all tasks to finish" );
            return false;
        }
        GUCEF_SYSTEM_LOG( LOGLEVEL_NORMAL, "ThreadPool(" + m_poolName + "):RequestAllThreadsToStop: Completed wait on all tasks to stop" );

        if ( !WaitForAllThreadsToFinish( timeoutInMs ) )
        {
            GUCEF_ERROR_LOG( LOGLEVEL_NORMAL, "ThreadPool(" + m_poolName + "):RequestAllThreadsToStop: Failed to wait for all threads to finish" );
            return false;
        }
        GUCEF_SYSTEM_LOG( LOGLEVEL_NORMAL, "ThreadPool(" + m_poolName + "):RequestAllThreadsToStop: Completed wait on all threads to stop" );
    }

    return true;
}

/*-------------------------------------------------------------------------*/

bool
CThreadPool::KillThreadWorkingOnTask( const UInt32 taskID )
{GUCEF_TRACE;

    bool taskExists = false;
    TTaskDelegatorBasicPtr delegator = GetDelegatorForTaskId( taskID, taskExists );
    if ( !delegator.IsNULL() )
    {                     
        TSystemThreadId threadId = delegator->GetThreadID();

        delegator->Deactivate( true, true );

        GUCEF_SYSTEM_LOG( LOGLEVEL_VERY_IMPORTANT, "ThreadPool(" + m_poolName + "): Killing task with ID " + ToString( taskID ) + " to stop" );
        TTaskKilledEventData eData( taskID );
        NotifyObserversFromThread( TaskKilledEvent, &eData );
        return true;
    }
    else
    {
        if ( taskExists )
        {
            GUCEF_SYSTEM_LOG( LOGLEVEL_NORMAL, "ThreadPool(" + m_poolName + "): task with ID " + ToString( taskID ) + " is known but not active" );
            return true;
        }
        else
        {
            GUCEF_SYSTEM_LOG( LOGLEVEL_NORMAL, "ThreadPool(" + m_poolName + "): Cannot ask task with ID " + ToString( taskID ) + " to stop. It is not known to this pool" );
            return false;
        }        
    }
}

/*-------------------------------------------------------------------------*/

void
CThreadPool::GetAllRegisteredTaskConsumerFactoryTypes( CORE::CString::StringSet& taskTypes ) const
{GUCEF_TRACE;

    m_consumerFactory.ObtainKeySet( taskTypes );
}

/*-------------------------------------------------------------------------*/

void
CThreadPool::GetAllRegisteredTaskDataFactoryTypes( CORE::CString::StringSet& taskTypes ) const
{GUCEF_TRACE;

    m_taskDataFactory.ObtainKeySet( taskTypes );
}

/*-------------------------------------------------------------------------*/

void
CThreadPool::RegisterTaskDataFactory( const CString& taskType   ,
                                      TTaskDataFactory* factory )
{GUCEF_TRACE;

    m_taskDataFactory.RegisterConcreteFactory( taskType, factory );
}

/*-------------------------------------------------------------------------*/

void
CThreadPool::UnregisterTaskDataFactory( const CString& taskType )
{GUCEF_TRACE;

    m_taskDataFactory.UnregisterConcreteFactory( taskType );
}

/*-------------------------------------------------------------------------*/

bool 
CThreadPool::IsTaskOfTaskTypeExecutable( const CString& taskType ) const
{GUCEF_TRACE;

    return m_taskDataFactory.IsConstructible( taskType );
}

/*-------------------------------------------------------------------------*/

bool 
CThreadPool::IsCustomTaskDataForTaskTypeSerializable( const CString& taskType ) const
{GUCEF_TRACE;

    return m_taskDataFactory.IsConstructible( taskType );
}

/*-------------------------------------------------------------------------*/

CIDataNodeSerializableTaskDataBasicPtr
CThreadPool::CreateCustomTaskDataForTaskTypeIfAvailable( const CString& taskType ) const
{GUCEF_TRACE;

    return m_taskDataFactory.Create( taskType );
}

/*-------------------------------------------------------------------------*/

bool
CThreadPool::GetTaskIdForThreadId( const TSystemThreadId threadId ,
                                   UInt32& taskId        ) const
{GUCEF_TRACE;

    taskId = 0;
    MT::CObjectScopeReadOnlyLock readerLock( this );

    TTaskDelegatorSet::const_iterator i = m_taskDedicatedDelegators.begin();
    while ( i != m_taskDedicatedDelegators.end() )
    {
        const TTaskDelegatorBasicPtr& delegator = (*i);
        if ( !delegator.IsNULL() )
        {
            if ( threadId == delegator->GetThreadID() )
            {
                taskId = delegator->GetCurrentTaskId();
                return true;
            }
        }
        ++i;
    }
    i = m_taskGenericDelegators.begin();
    while ( i != m_taskGenericDelegators.end() )
    {
        const TTaskDelegatorBasicPtr& delegator = (*i);
        if ( !delegator.IsNULL() )
        {
            if ( threadId == delegator->GetThreadID() )
            {
                taskId = delegator->GetCurrentTaskId();
                return true;
            }
        }
        ++i;
    }
    return false;
}

/*-------------------------------------------------------------------------*/

bool
CThreadPool::GetThreadIdForTaskId( const UInt32 taskId ,
                                   TSystemThreadId& threadId    ) const
{GUCEF_TRACE;

    threadId = 0;
    MT::CObjectScopeReadOnlyLock readerLock( this );

    TTaskId2TaskPtrMap::const_iterator i = m_inUseTaskObjs.find( taskId );
    if ( i != m_inUseTaskObjs.end() )
    {
        CTaskPtr task = (*i).second;
        if ( !task.IsNULL() )
        {
            threadId = task->GetThreadId();
            return true;
        }
    }
    return false;
}

/*-------------------------------------------------------------------------*/

bool 
CThreadPool::GetInfo( CThreadPoolInfo& info ) const
{GUCEF_TRACE;

    info.Clear();
    
    // Obtain an overall lock to get a coherent snapshot of thread pool info
    MT::CObjectScopeReadOnlyLock lock( this );

    info.SetActiveNrOfDedicatedThreads( (UInt32) m_taskDedicatedDelegators.size() );
    info.SetActiveNrOfWorkerThreads( (UInt32) m_taskGenericDelegators.size() );
    info.SetDesiredMaxNrOfThreads( m_desiredMaxTotalNrOfThreads );
    info.SetDesiredMinNrOfWorkerThreads( m_desiredMinNrOfWorkerThreads );
    info.SetAllowMainApplicationThreadToPickUpQueuedTasks( m_allowAppThreadToWork );
    m_consumerFactory.ObtainKeySet( info.GetTaskConsumerFactoryTypes() );
    m_taskDataFactory.ObtainKeySet( info.GetTaskDataFactoryTypes() );
    info.SetQueuedTaskCount( m_taskQueue.AmountOfMail() );
    info.SetThreadPoolName( m_poolName );
    info.SetRunningTaskCount( GetRunningTaskCount() );
    CThreadPoolCounters counters;
    GetCounters( counters );
    info.SetCounters( counters );

    return true;
}

/*-------------------------------------------------------------------------*/

bool
CThreadPool::GetTaskInfo( UInt32 taskId                                                   , 
                          CTaskInfo& info                                                 , 
                          bool obtainTaskDataCopyIfPossible                               ,
                          const CDataNodeSerializableSettings* taskDataSerializerSettings ) const
{GUCEF_TRACE;

    info.Clear();
    MT::CObjectScopeReadOnlyLock lock( this );                                                   

    TTaskId2TaskPtrMap::const_iterator i = m_inUseTaskObjs.find( taskId );
    if ( i != m_inUseTaskObjs.end() )
    {
        CTaskPtr task = (*i).second;
        if ( !task.IsNULL() )
        {
            lock.EarlyReaderUnlock();
            
            info.SetTaskId( taskId );
            info.SetThreadId( task->GetThreadId() );
            info.SetTaskStatus( task->GetTaskStatus() );
            info.SetTaskTypeName( task->GetTaskType() );
            info.SetThreadPoolName( m_poolName );
            info.SetQueuedAtMs( task->GetQueuedAtMs() );
            info.SetStartedAtMs( task->GetStartedAtMs() );
            CJobSchedulerRunLinkPtr runLink;
            CString scheduledJobId;
            UInt64 scheduledRunId = 0;
            if ( task->GetScheduledRun( runLink, scheduledJobId, scheduledRunId ) )
            {
                info.SetSchedulerName( runLink->GetSchedulerName() );
                info.SetScheduledJobId( scheduledJobId );
                info.SetScheduledRunId( scheduledRunId );
            }
            info.SetCustomTaskDataIsSerializable( IsCustomTaskDataForTaskTypeSerializable( info.GetTaskTypeName() ) );
            info.SetHasTaskData( task->HasTaskData() );
            if ( obtainTaskDataCopyIfPossible && info.GetHasTaskData() && info.GetCustomTaskDataIsSerializable() )
            {
                if ( GUCEF_NULL != taskDataSerializerSettings )
                {
                    task->GetSerializedTaskDataCopy( info.GetCustomTaskData(), *taskDataSerializerSettings );
                }
                else
                {
                    CDataNodeSerializableSettings defaultSerializableSettings;
                    task->GetSerializedTaskDataCopy( info.GetCustomTaskData(), defaultSerializableSettings );
                }
            }
            return true;
        }
    }

    return false;
}

/*-------------------------------------------------------------------------*/

bool
CThreadPool::GetTaskTotals( UInt32& nrOfInUseTasks   ,
                            UInt32& nrOfActiveTasks  ,
                            UInt32& nrOfDormantTasks ,
                            UInt32& nrOfFreeTaskObjs ) const
{GUCEF_TRACE;

    nrOfInUseTasks = 0;
    nrOfActiveTasks = 0;
    nrOfDormantTasks = 0;
    nrOfFreeTaskObjs = 0;

    try
    {
        MT::CObjectScopeReadOnlyLock lock( this );

        // Count in use tasks
        nrOfInUseTasks = (UInt32) m_inUseTaskObjs.size();
        nrOfActiveTasks = m_allTaskObjs.GetActiveCount();
        nrOfDormantTasks = m_allTaskObjs.GetDormantCount();
        nrOfFreeTaskObjs = m_allTaskObjs.GetFreedCount();

        return true;
    }
    catch ( timeout_exception& )
    {
        GUCEF_DEBUG_LOG( LOGLEVEL_NORMAL, "ThreadPool(" + m_poolName + "):GetTaskTotals: Timeout occurred while trying to obtain task totals" );
        return false;
    }
}

/*-------------------------------------------------------------------------*/

bool
CThreadPool::GetAllTaskInfo( TTaskInfoMap& info                                              ,
                             bool obtainTaskDataCopyIfPossible                               ,
                             const CDataNodeSerializableSettings* taskDataSerializerSettings ) const
{GUCEF_TRACE;

    info.clear();

    // Only the task ids are collected under the pool lock, GetTaskInfo() asks each task without it.
    // A task that ended in between is no longer in use: it is left out, that is not a failure
    typedef GUCEF::vector< UInt32 > TTaskIdList;
    TTaskIdList taskIds;
    {
        MT::CObjectScopeReadOnlyLock readerLock( this );

        taskIds.reserve( m_inUseTaskObjs.size() );
        TTaskId2TaskPtrMap::const_iterator i = m_inUseTaskObjs.begin();
        while ( i != m_inUseTaskObjs.end() )
        {
            taskIds.push_back( (*i).first );
            ++i;
        }
    }

    bool totalSuccess = true;
    TTaskIdList::const_iterator n = taskIds.begin();
    while ( n != taskIds.end() )
    {
        UInt32 taskId = (*n);
        CTaskInfo& taskInfo = info[ taskId ];

        if ( !GetTaskInfo( taskId                       , 
                           taskInfo                     , 
                           obtainTaskDataCopyIfPossible , 
                           taskDataSerializerSettings   ) )
        {
            // GetTaskInfo() fails only for a task that is not in use (any more)
            info.erase( taskId );
        }
        ++n;
    }

    return totalSuccess;
}

/*-------------------------------------------------------------------------*/

bool
CThreadPool::GetThreadInfo( TSystemThreadId threadId, CThreadInfo& info ) const
{GUCEF_TRACE;

    info.Clear();
    MT::CObjectScopeReadOnlyLock lock( this );

    TTaskDelegatorSet::const_iterator i = m_taskDedicatedDelegators.begin();
    while ( i != m_taskDedicatedDelegators.end() )
    {
        if ( threadId == (*i)->GetThreadID() )
        {
            info.SetThreadPoolName( m_poolName );
            return (*i)->GetThreadInfo( info );
        }
        ++i;
    }
    i = m_taskGenericDelegators.begin();
    while ( i != m_taskGenericDelegators.end() )
    {
        if ( threadId == (*i)->GetThreadID() )
        {
            info.SetThreadPoolName( m_poolName );
            return (*i)->GetThreadInfo( info );
        }
        ++i;
    }
    return false;
}

/*-------------------------------------------------------------------------*/

bool
CThreadPool::GetAllThreadInfo( TThreadInfoMap& info ) const
{GUCEF_TRACE;

    info.clear();
    MT::CObjectScopeReadOnlyLock lock( this );

    bool totalSuccess = true;
    TTaskDelegatorSet::const_iterator i = m_taskDedicatedDelegators.begin();
    while ( i != m_taskDedicatedDelegators.end() )
    {
        const TTaskDelegatorBasicPtr& delegator = (*i);
        if ( !delegator.IsNULL() )
        {
            TSystemThreadId threadId = (*i)->GetThreadID();
            CThreadInfo& threadInfo = info[ threadId ];
            threadInfo.SetThreadPoolName( m_poolName );
            totalSuccess = delegator->GetThreadInfo( threadInfo ) && totalSuccess;
        }        
        ++i;
    }
    i = m_taskGenericDelegators.begin();
    while ( i != m_taskGenericDelegators.end() )
    {
        const TTaskDelegatorBasicPtr& delegator = (*i);
        if ( !delegator.IsNULL() )
        {
            TSystemThreadId threadId = (*i)->GetThreadID();
            CThreadInfo& threadInfo = info[ threadId ];
            threadInfo.SetThreadPoolName( m_poolName );
            totalSuccess = delegator->GetThreadInfo( threadInfo ) && totalSuccess;
        }        
        ++i;
    }
    return totalSuccess;
}

/*-------------------------------------------------------------------------*/

bool
CThreadPool::GetSerializedTaskDataCopy( UInt32 taskId                                           ,
                                        CDataNode& domNode                                      ,
                                        const CDataNodeSerializableSettings& serializerSettings ) const
{GUCEF_TRACE;

    MT::CObjectScopeReadOnlyLock lock( this );

    TTaskId2TaskPtrMap::const_iterator i = m_inUseTaskObjs.find( taskId );
    if ( i != m_inUseTaskObjs.end() )
    {
        CTaskPtr task = (*i).second;

        lock.EarlyReaderUnlock();

        if ( !task.IsNULL() )
        {
            return task->GetSerializedTaskDataCopy( domNode, serializerSettings );
        }
    }
    return false;
}

/*-------------------------------------------------------------------------*/

const CString& 
CThreadPool::GetThreadPoolName( void ) const
{GUCEF_TRACE;
    
    // no lock since this is only ever set in the constructor with no way to change it after the fact
    return m_poolName;  
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace CORE */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
