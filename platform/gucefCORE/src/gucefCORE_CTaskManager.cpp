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

#ifndef GUCEF_MT_COBJECTSCOPEREADONLYLOCK_H
#include "gucefMT_CObjectScopeReadOnlyLock.h"
#define GUCEF_MT_COBJECTSCOPEREADONLYLOCK_H
#endif /* GUCEF_MT_COBJECTSCOPEREADONLYLOCK_H ? */ 

#ifndef GUCEF_MT_CSEMAPHORE_H
#include "gucefMT_CSemaphore.h"
#define GUCEF_MT_CSEMAPHORE_H
#endif /* GUCEF_MT_CSEMAPHORE_H ? */

#ifndef GUCEF_MT_CTATOMIC_H
#include "gucefMT_CTAtomic.h"
#define GUCEF_MT_CTATOMIC_H
#endif /* GUCEF_MT_CTATOMIC_H ? */

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#ifndef GUCEF_CORE_CGUCEFAPPLICATION_H
#include "CGUCEFApplication.h"
#define GUCEF_CORE_CGUCEFAPPLICATION_H
#endif /* GUCEF_CORE_CGUCEFAPPLICATION_H ? */

#include "gucefCORE_CAsyncUriRetrievalTask.h"

#ifndef GUCEF_CORE_CSINGLETASKDELEGATOR_H
#include "gucefCORE_CSingleTaskDelegator.h"
#define GUCEF_CORE_CSINGLETASKDELEGATOR_H
#endif /* GUCEF_CORE_CSINGLETASKDELEGATOR_H ? */

#ifndef GUCEF_CORE_CCOREGLOBAL_H
#include "gucefCORE_CCoreGlobal.h"
#define GUCEF_CORE_CCOREGLOBAL_H
#endif /* GUCEF_CORE_CCOREGLOBAL_H ? */

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#ifndef GUCEF_CORE_CSTDDATANODESERIALIZABLETASKDATA_H
#include "gucefCORE_CStdDataNodeSerializableTaskData.h"
#define GUCEF_CORE_CSTDDATANODESERIALIZABLETASKDATA_H
#endif /* GUCEF_CORE_CSTDDATANODESERIALIZABLETASKDATA_H ? */

#include "gucefCORE_CTaskManager.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace CORE {

/*-------------------------------------------------------------------------//
//                                                                         //
//      TYPES                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

typedef CTFactory< CTaskConsumer, CGenericCallbackTaskConsumer, MT::CMutex >     TGenericCallbackTaskConsumerFactory;

/*-------------------------------------------------------------------------//
//                                                                         //
//      GLOBAL VARS                                                        //
//                                                                         //
//-------------------------------------------------------------------------*/

/** How long UnregisterThreadPool() waits in total for the threads of the pool to end: a running task ends once it sees the stop request */
static const Int32 UnregisteredThreadPoolStopTimeoutInMs = 15000;

const CEvent CTaskManager::ThreadPoolCreatedEvent = "GUCEF::CORE::CTaskManager::ThreadPoolCreatedEvent";
const CEvent CTaskManager::ThreadPoolDestructionEvent = "GUCEF::CORE::CTaskManager::ThreadPoolDestructionEvent";
const CEvent CTaskManager::ThreadPoolUnregisteredEvent = "GUCEF::CORE::CTaskManager::ThreadPoolUnregisteredEvent";
const CEvent CTaskManager::GlobalTaskConsumerFactoryRegisteredEvent = "GUCEF::CORE::CTaskManager::GlobalTaskConsumerFactoryRegisteredEvent";
const CEvent CTaskManager::GlobalTaskConsumerFactoryUnregisteredEvent = "GUCEF::CORE::CTaskManager::GlobalTaskConsumerFactoryUnregisteredEvent";
const CEvent CTaskManager::GlobalTaskDataFactoryRegisteredEvent = "GUCEF::CORE::CTaskManager::GlobalTaskDataFactoryRegisteredEvent";
const CEvent CTaskManager::GlobalTaskDataFactoryUnregisteredEvent = "GUCEF::CORE::CTaskManager::GlobalTaskDataFactoryUnregisteredEvent";
const CEvent CTaskManager::JobSchedulerCreatedEvent = "GUCEF::CORE::CTaskManager::JobSchedulerCreatedEvent";
const CEvent CTaskManager::JobSchedulerUnregisteredEvent = "GUCEF::CORE::CTaskManager::JobSchedulerUnregisteredEvent";

const CString CTaskManager::ClassTypeName = "GUCEF::CORE::CTaskManager";
const CString CTaskManager::DefaultThreadPoolName = "default";
const CString CTaskManager::ExternalThreadPoolName = "external";

TGenericCallbackTaskConsumerFactory g_genericCallbackTaskConsumerFactory;
TAsyncUriRetrievalTaskConsumerFactory g_asyncUriRetrievalTaskConsumerFactory;

/** Outcome of the probe of the wake-up signal of the task delegators: 0 not probed yet, 1 works, -1 does not work */
static MT::CTAtomic< Int32 > g_taskDelegatorWakeUpProbe( 0 );

/** Test seam (CTaskManagerTestAccess): 0 the probe decides, 1 available, -1 not available */
static MT::CTAtomic< Int32 > g_taskDelegatorWakeUpOverride( 0 );

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

void 
CTaskManager::RegisterEvents( void )
{GUCEF_TRACE;

    ThreadPoolCreatedEvent.Initialize();
    ThreadPoolDestructionEvent.Initialize();
    ThreadPoolUnregisteredEvent.Initialize();
    GlobalTaskConsumerFactoryRegisteredEvent.Initialize();
    GlobalTaskConsumerFactoryUnregisteredEvent.Initialize();
    GlobalTaskDataFactoryRegisteredEvent.Initialize();
    GlobalTaskDataFactoryUnregisteredEvent.Initialize();
    JobSchedulerCreatedEvent.Initialize();
    JobSchedulerUnregisteredEvent.Initialize();
}

/*-------------------------------------------------------------------------*/

CTaskManager::CTaskManager( void )
    : CTSGNotifier() 
    , m_taskIdGenerator()
    , m_consumerFactory()     
    , m_taskDataFactory()
    , m_threadPools() 
    , m_desiredGlobalNrOfThreads( 0 )
    , m_activeGlobalNrOfThreads( 0 )
{GUCEF_TRACE;

    m_taskIdGenerator = TTaskIdGenerator::CreateSharedObj();

    ThreadPoolPtr defaultPool = CThreadPool::Create( CORE::CCoreGlobal::Instance()->GetPulseGenerator(), DefaultThreadPoolName );
    m_threadPools[ DefaultThreadPoolName ] = defaultPool;

    RegisterEventHandlers();
    RegisterThreadPoolEventHandlers( defaultPool.GetPointerAlways() );

    RegisterTaskConsumerFactory( CGenericCallbackTaskConsumer::TaskType, &g_genericCallbackTaskConsumerFactory );
    RegisterTaskConsumerFactory( CAsyncUriRetrievalTaskConsumer::TaskType, &g_asyncUriRetrievalTaskConsumerFactory );

    ThreadPoolCreatedEventData eData( DefaultThreadPoolName );
    NotifyObserversFromThread( ThreadPoolCreatedEvent, &eData );
}

/*-------------------------------------------------------------------------*/

CTaskManager::~CTaskManager( void )
{GUCEF_TRACE;

    // schedulers first: their dispatchers and runs are tasks of the pools below
    StopAndUnregisterAllJobSchedulers();

    MT::CObjectScopeLock lock( this, GUCEF_MT_INFINITE_LOCK_TIMEOUT );    
    UnregisterAllTaskConsumerFactories();
    UnregisterAllTaskDataFactories();
    UnregisterAllThreadPools();
    SignalUpcomingDestruction();
    lock.EarlyUnlock();
}

/*-------------------------------------------------------------------------*/

const CString&
CTaskManager::GetClassTypeName( void ) const
{GUCEF_TRACE;

    return ClassTypeName;
}

/*-------------------------------------------------------------------------*/

void
CTaskManager::RegisterEventHandlers( void )
{GUCEF_TRACE;

    CGUCEFApplication& app = CORE::CCoreGlobal::Instance()->GetApplication();

    TEventCallback callback( this, &CTaskManager::OnAppShutdown );
    SubscribeTo( &app, CGUCEFApplication::AppShutdownEvent, callback );
}

/*-------------------------------------------------------------------------*/

void
CTaskManager::OnAppShutdown( CORE::CNotifier* notifier    ,
                             const CORE::CEvent& eventId  ,
                             CORE::CICloneable* eventData )
{GUCEF_TRACE;

    // The threads are asked to stop, not waited for: the application raises this event under its own lock and that of
    // its notifier, which a task may need before it can end (it calls into the application, or subscribes to it).
    // CGUCEFApplication::Stop() waits for the threads once it gave those locks up. The thread pools stay registered:
    // the wait of the teardown of CCoreGlobal finds every thread that is still running there, before the global
    // objects the threads use are destroyed
    // the schedulers stop dispatching and ask their runs to cancel (returns at once), before the threads are asked to stop
    JobSchedulerVector schedulers;
    GetAllJobSchedulers( schedulers );
    for ( JobSchedulerVector::iterator i = schedulers.begin(); i != schedulers.end(); ++i )
        (*i)->BeginDrain();

    RequestAllThreadsToStop( false, false, GUCEF_MT_SUPER_LONG_LOCK_TIMEOUT );
}

/*-------------------------------------------------------------------------*/

void
CTaskManager::Shutdown( void )
{GUCEF_TRACE;

    // the schedulers stop first (their state is saved) and are unregistered: their dispatchers and runs are tasks of
    // the pools that stop below, a scheduler stopped afterwards would find its pools gone
    StopAndUnregisterAllJobSchedulers();

    RequestAllThreadsToStop( true, false, GUCEF_MT_SUPER_LONG_LOCK_TIMEOUT );
    UnregisterAllTaskDataFactories();
    UnregisterAllTaskConsumerFactories();
    UnregisterAllThreadPools();
}

/*-------------------------------------------------------------------------*/

void
CTaskManager::RegisterThreadPoolEventHandlers( CThreadPool* threadPool )
{GUCEF_TRACE;

    TEventCallback callback( this, &CTaskManager::OnThreadPoolThreadStarted );
    SubscribeTo( threadPool, CThreadPool::ThreadStartedEvent, callback );

    TEventCallback callback2( this, &CTaskManager::OnThreadPoolThreadKilled );
    SubscribeTo( threadPool, CThreadPool::ThreadKilledEvent, callback2 ); 

    TEventCallback callback3( this, &CTaskManager::OnThreadPoolThreadFinished );
    SubscribeTo( threadPool, CThreadPool::ThreadFinishedEvent, callback3 );    

    TEventCallback callback4( this, &CTaskManager::OnThreadPoolDestruction );
    SubscribeTo( threadPool, CNotifier::DestructionEvent, callback4 );

}

/*-------------------------------------------------------------------------*/

void
CTaskManager::OnThreadPoolThreadStarted( CNotifier* notifier    ,
                                         const CEvent& eventId  ,
                                         CICloneable* eventData )
{GUCEF_TRACE;

    MT::CObjectScopeLock lock( this, GUCEF_MT_LONG_LOCK_TIMEOUT );
    ++m_activeGlobalNrOfThreads;
}

/*-------------------------------------------------------------------------*/

void
CTaskManager::OnThreadPoolThreadKilled( CNotifier* notifier    ,
                                        const CEvent& eventId  ,
                                        CICloneable* eventData )
{GUCEF_TRACE;

    MT::CObjectScopeLock lock( this, GUCEF_MT_LONG_LOCK_TIMEOUT );
    --m_activeGlobalNrOfThreads;
}

/*-------------------------------------------------------------------------*/

void
CTaskManager::OnThreadPoolThreadFinished( CNotifier* notifier    ,
                                          const CEvent& eventId  ,
                                          CICloneable* eventData )
{GUCEF_TRACE;

    MT::CObjectScopeLock lock( this, GUCEF_MT_LONG_LOCK_TIMEOUT );
    --m_activeGlobalNrOfThreads;
}

/*-------------------------------------------------------------------------*/

void
CTaskManager::OnThreadPoolDestruction( CNotifier* notifier    ,
                                       const CEvent& eventId  ,
                                       CICloneable* eventData )
{GUCEF_TRACE;

    if ( CThreadPool::ClassTypeName == notifier->GetClassTypeName() )
    {
        CThreadPool* threadPool = static_cast< CThreadPool* >( notifier );
        CString threadPoolName = threadPool->GetThreadPoolName();

        // A registered pool is referenced by the registration and cannot be destroyed: a pool of this name that is
        // registered is another pool, which stays registered
        bool isRegistered = false;
        {
            MT::CObjectScopeReadOnlyLock lock( this, GUCEF_MT_LONG_LOCK_TIMEOUT );
            ThreadPoolMap::const_iterator i = m_threadPools.find( threadPoolName );
            isRegistered = i != m_threadPools.end() && (*i).second.GetPointerAlways() == threadPool;
        }
        if ( isRegistered )
            UnregisterThreadPool( threadPoolName );

        // Now what we are mainly after: Notify observers of the threadpool's demise by name
        ThreadPoolDestructionEventData eventData( threadPoolName );
        NotifyObserversFromThread( ThreadPoolDestructionEvent, &eventData );
    }
}

/*-------------------------------------------------------------------------*/

void
CTaskManager::OnPumpedNotify( CNotifier* notifier    ,
                              const CEvent& eventId  ,
                              CICloneable* eventData )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

ThreadPoolPtr 
CTaskManager::GetThreadPool( const CString& threadPoolName ) const
{GUCEF_TRACE;

    MT::CObjectScopeReadOnlyLock lock( this, GUCEF_MT_LONG_LOCK_TIMEOUT );

    ThreadPoolMap::const_iterator i = m_threadPools.find( threadPoolName );
    if ( i != m_threadPools.end() )
    {
        return (*i).second;
    }
    return ThreadPoolPtr();
}

/*-------------------------------------------------------------------------*/

ThreadPoolPtr 
CTaskManager::GetOrCreateThreadPool( const CString& threadPoolName            , 
                                     PulseGeneratorPtr threadPoolPulseContext ,
                                     bool createIfNotExists                   )
{GUCEF_TRACE;

    {
        MT::CObjectScopeLock lock( this, GUCEF_MT_LONG_LOCK_TIMEOUT );
        ThreadPoolMap::iterator i = m_threadPools.find( threadPoolName );
        if ( i != m_threadPools.end() )
            return (*i).second;
    }
    if ( !createIfNotExists )
        return ThreadPoolPtr();

    // The pool is made without the lock: it subscribes to the pulse generator, whose notification lock the thread that pulses
    // holds while it notifies. With the lock held here a pool made on another thread would block that thread as soon as it
    // asks for any pool. Another thread may have made the same pool meanwhile: then that one is used and this one is dropped
    ThreadPoolPtr newPool = CThreadPool::Create( threadPoolPulseContext, threadPoolName );
    {
        MT::CObjectScopeLock lock( this, GUCEF_MT_LONG_LOCK_TIMEOUT );
        ThreadPoolMap::iterator i = m_threadPools.find( threadPoolName );
        if ( i != m_threadPools.end() )
            return (*i).second;
        m_threadPools[ threadPoolName ] = newPool;
    }

    RegisterThreadPoolEventHandlers( newPool.GetPointerAlways() );

    ThreadPoolCreatedEventData eData( threadPoolName );
    NotifyObserversFromThread( ThreadPoolCreatedEvent, &eData );
    return newPool;
}

/*-------------------------------------------------------------------------*/

ThreadPoolPtr 
CTaskManager::GetOrCreateThreadPool( const CString& threadPoolName , 
                                     bool createIfNotExists        )
{GUCEF_TRACE;

    return GetOrCreateThreadPool( threadPoolName, CORE::CCoreGlobal::Instance()->GetPulseGenerator(), createIfNotExists );        
}

/*-------------------------------------------------------------------------*/

bool 
CTaskManager::UnregisterThreadPool( const CString& threadPoolName )
{GUCEF_TRACE;

    MT::CObjectScopeLock lock( this, GUCEF_MT_LONG_LOCK_TIMEOUT );

    ThreadPoolMap::iterator i = m_threadPools.find( threadPoolName );
    if ( i != m_threadPools.end() )
    {
        ThreadPoolPtr threadPool = (*i).second;
        m_threadPools.erase( i );
        GUCEF_SYSTEM_LOG( LOGLEVEL_NORMAL, "TaskManager:UnregisterThreadPool: Thread pool with name \"" + threadPoolName + "\" has been unregistered" );

        lock.EarlyUnlock();

        // The threads are stopped and joined and the delegators released while we still hold a reference, without our
        // lock (the ending threads and the pulse thread take the pool lock): whoever lets go of the last reference later
        // does not join them
        if ( !threadPool.IsNULL() )
            threadPool->StopThreadsAndReleaseDelegators( UnregisteredThreadPoolStopTimeoutInMs );
        
        ThreadPoolUnregisteredEventData eventData( threadPoolName );
        NotifyObserversFromThread( ThreadPoolUnregisteredEvent, &eventData );
    }

    ReleaseDeferredThreadPools();
    return true;
}

/*-------------------------------------------------------------------------*/

bool 
CTaskManager::UnregisterThreadPool( ThreadPoolPtr threadPool )
{GUCEF_TRACE;

    if ( threadPool.IsNULL() )
        return true; // nothing to do
    
    return UnregisterThreadPool( threadPool->GetThreadPoolName() );
}

/*-------------------------------------------------------------------------*/

void 
CTaskManager::UnregisterAllThreadPools( void )
{GUCEF_TRACE;

    // We dont bulk unregister because we want to provide proper notifications per entry
    
    CString::StringSet poolNames;
    GetAllThreadPoolNames( poolNames );

    CString::StringSet::iterator i = poolNames.begin();
    while ( i != poolNames.end() )
    {
        UnregisterThreadPool( (*i) );
        ++i;
    }
    ReleaseDeferredThreadPools();
}

/*-------------------------------------------------------------------------*/

void
CTaskManager::ReleaseThreadPoolReference( ThreadPoolPtr& threadPool )
{GUCEF_TRACE;

    if ( !threadPool.UnlinkUnlessLast() )
        DeferThreadPoolRelease( threadPool );
}

/*-------------------------------------------------------------------------*/

void
CTaskManager::DeferThreadPoolRelease( ThreadPoolPtr& threadPool )
{GUCEF_TRACE;

    // copied and let go of under the lock: ReleaseDeferredThreadPools() cannot let go of the copy in between, so the
    // reference let go of here is never the last
    MT::CScopeMutex lock( m_deferredPoolReleaseLock );
    m_deferredPoolReleases.push_back( threadPool );
    threadPool.Unlink();
}

/*-------------------------------------------------------------------------*/

void
CTaskManager::ReleaseDeferredThreadPools( void )
{GUCEF_TRACE;

    ThreadPoolVector pools;
    {
        MT::CScopeMutex lock( m_deferredPoolReleaseLock );
        if ( m_deferredPoolReleases.empty() )
            return;
        pools.swap( m_deferredPoolReleases );
    }

    // a pool of which the calling thread is a thread goes back, the others are destroyed here, without the leaf lock
    ThreadPoolVector::iterator i = pools.begin();
    while ( i != pools.end() )
    {
        if ( (*i)->IsCallingThreadOfThisPool() )
            DeferThreadPoolRelease( (*i) );
        ++i;
    }
    pools.clear();
}

/*-------------------------------------------------------------------------*/

CFutureResult 
CTaskManager::QueueTask( const CString& threadPoolName  ,
                         const CString& taskType        ,
                         CICloneable* taskData          ,
                         CObserver* taskObserver        ,
                         bool assumeOwnershipOfTaskData )
{GUCEF_TRACE;

    ThreadPoolPtr threadPool = GetOrCreateThreadPool( threadPoolName, false );
    if ( !threadPool.IsNULL() )
    {
        return threadPool->QueueTask( taskType                  ,
                                      taskData                  ,
                                      taskObserver              ,
                                      assumeOwnershipOfTaskData );
    }

    return CTask::CreateSharedObjWithParam( CORE::TASKSTATUS_RESOURCE_NOT_AVAILABLE );
}

/*-------------------------------------------------------------------------*/

CFutureResult
CTaskManager::StartOrQueueTask( CIDataNodeSerializableTaskData* taskData ,
                                CObserver* taskObserver                  ,
                                bool assumeOwnershipOfTaskData           )
{GUCEF_TRACE;

    if ( GUCEF_NULL == taskData )
    {
        return CTask::CreateSharedObjWithParam( CORE::TASKSTATUS_TASKDATA_INVALID );
    }
    
    const CString& threadPoolName = taskData->GetThreadPoolName();
    const CString& taskType = taskData->GetTaskTypeName();

    if ( !IsTaskOfTaskTypeExecutable( taskType, threadPoolName ) )
    {
        GUCEF_WARNING_LOG( LOGLEVEL_NORMAL, "TaskManager:StartOrQueueTask: Task type \"" + taskType + "\" is not an executable task type, aborting" );
        return CTask::CreateSharedObjWithParam( CORE::TASKSTATUS_TASKTYPE_INVALID );
    }

    ThreadPoolPtr threadPool = GetOrCreateThreadPool( threadPoolName, !taskData->GetOnlyUseExistingThreadPool() );        
    if ( !threadPool.IsNULL() )
    {
        // If we can queue we should always queue
        // worker threads will just pick up the work as capacity becomes available
        if ( taskData->GetTaskCanBeQueued() )
        {
            return threadPool->QueueTask( taskType                  ,
                                          taskData                  ,
                                          taskObserver              ,
                                          assumeOwnershipOfTaskData );
        }
        else
        {
            return threadPool->StartTask( taskType                  ,
                                          taskData                  ,
                                          assumeOwnershipOfTaskData );
        }
    }
    else
    {
        if ( taskData->GetOnlyUseExistingThreadPool() )
            return CTask::CreateSharedObjWithParam( CORE::TASKSTATUS_RESOURCE_NOT_AVAILABLE );
        else
            return CTask::CreateSharedObjWithParam( CORE::TASKSTATUS_RESOURCE_LIMIT_REACHED );
    }
}

/*-------------------------------------------------------------------------*/

CFutureResult
CTaskManager::StartOrQueueTask( const CDataNode& taskData ,
                                CObserver* taskObserver   )
{GUCEF_TRACE;

    CDataNodeSerializableSettings defaultSerializationSettings;
    CStdDataNodeSerializableTaskData* genericTaskData = GUCEF_NEW CStdDataNodeSerializableTaskData();
    if ( genericTaskData->Deserialize( taskData, defaultSerializationSettings ) )
    {
        CIDataNodeSerializableTaskDataBasicPtr taskDataObj = CreateCustomTaskDataForTaskTypeIfAvailable( genericTaskData->GetTaskTypeName() );
        if ( !taskDataObj.IsNULL() )
        {
            // Place the task data in the dedicated task data object instead of a generic one
            if ( taskDataObj->Deserialize( taskData, defaultSerializationSettings ) )
            {                
                GUCEF_DEBUG_LOG( LOGLEVEL_NORMAL, "TaskManager:StartOrQueueTask: Successfully deserialized custom task properties from provide DOM for task with type " + genericTaskData->GetTaskTypeName() );
                GUCEF_DELETE genericTaskData;                
                return StartOrQueueTask( taskDataObj.GetPointerAlways(), taskObserver, false );
            }
            else
            {
                GUCEF_WARNING_LOG( LOGLEVEL_NORMAL, "TaskManager:StartOrQueueTask: Unable to deserialize custom task properties from provide DOM for task with type " + genericTaskData->GetTaskTypeName() );
                GUCEF_DELETE genericTaskData;
                return CTask::CreateSharedObjWithParam( CORE::TASKSTATUS_TASKDATA_INVALID );
            }
        }
        else
        {
            // No custom task data object is available, lets stick with the generic one
            // Since we allocated the generic one and its in-scope, let the task assume ownsership of the object we created
            GUCEF_DEBUG_LOG( LOGLEVEL_NORMAL, "TaskManager:StartOrQueueTask: Successfully deserialized generic task properties from provide DOM for task with type " + genericTaskData->GetTaskTypeName() );
            return StartOrQueueTask( genericTaskData, taskObserver, true ); 
        }
    }
    else
    {
        GUCEF_DELETE genericTaskData;
        GUCEF_WARNING_LOG( LOGLEVEL_NORMAL, "TaskManager:StartOrQueueTask: Unable to derive standard task properties from provide DOM" ); 
        return CTask::CreateSharedObjWithParam( CORE::TASKSTATUS_TASKDATA_INVALID );
    }
}

/*-------------------------------------------------------------------------*/

CFutureResult 
CTaskManager::StartTask( const CString& threadPoolName ,
                         const CString& taskType       ,
                         CICloneable* taskData         )
{GUCEF_TRACE;

    ThreadPoolPtr threadPool = GetOrCreateThreadPool( threadPoolName, false );        
    if ( !threadPool.IsNULL() )
    {
        return threadPool->StartTask( taskType ,
                                      taskData );
    }
    return CTask::CreateSharedObjWithParam( CORE::TASKSTATUS_RESOURCE_NOT_AVAILABLE );
}

/*-------------------------------------------------------------------------*/

CFutureResult
CTaskManager::StartTaskIfNoneExists( const CString& threadPoolName ,
                                     const CString& taskType       ,
                                     CICloneable* taskData         )
{GUCEF_TRACE;

    ThreadPoolPtr threadPool = GetOrCreateThreadPool( threadPoolName, false );        
    if ( !threadPool.IsNULL() )
    {
        return threadPool->StartTaskIfNoneExists( taskType ,
                                                  taskData );
    }
    return CTask::CreateSharedObjWithParam( CORE::TASKSTATUS_RESOURCE_NOT_AVAILABLE );
}

/*-------------------------------------------------------------------------*/

CFutureResult
CTaskManager::StartTaskIfNoneExists( const CString& threadPoolName ,
                                     const CString& taskType       ,
                                     const CDataNode& taskData     )
{GUCEF_TRACE;

    ThreadPoolPtr threadPool = GetOrCreateThreadPool( threadPoolName, false );        
    if ( !threadPool.IsNULL() )
    {
        return threadPool->StartTaskIfNoneExists( taskType ,
                                                  taskData );
    }
    return CTask::CreateSharedObjWithParam( CORE::TASKSTATUS_RESOURCE_NOT_AVAILABLE );
}

/*-------------------------------------------------------------------------*/

bool
CTaskManager::RegisterExternalThread( const CString& threadName )
{GUCEF_TRACE;

    MT::SThreadIds threadIds;
    MT::GetCurrentThreadIds( &threadIds );
    MT::CObjectScopeLock lock( this, GUCEF_MT_LONG_LOCK_TIMEOUT );

    SExternalThread& thread = m_externalThreads[ threadIds.threadId ];
    if ( 0 == thread.registrations )
    {
        thread.name = threadName;
        GUCEF_SYSTEM_THREAD_ID_CODE( thread.systemThreadId = threadIds.systemThreadId; )
    }
    ++thread.registrations;
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CTaskManager::UnregisterExternalThread( void )
{GUCEF_TRACE;

    const TThreadId threadId = MT::GetCurrentThreadID();
    MT::CObjectScopeLock lock( this, GUCEF_MT_LONG_LOCK_TIMEOUT );

    TExternalThreadMap::iterator i = m_externalThreads.find( threadId );
    if ( i == m_externalThreads.end() )
        return false;

    if ( (*i).second.registrations > 1 )
        --(*i).second.registrations;
    else
        m_externalThreads.erase( i );
    return true;
}

/*-------------------------------------------------------------------------*/

UInt32
CTaskManager::GetNrOfExternalThreads( void ) const
{GUCEF_TRACE;

    MT::CObjectScopeReadOnlyLock lock( this, GUCEF_MT_LONG_LOCK_TIMEOUT );
    return (UInt32) m_externalThreads.size();
}

/*-------------------------------------------------------------------------*/

TSystemThreadId
CTaskManager::GetExternalSystemThreadId( const TExternalThreadMap::value_type& thread )
{GUCEF_TRACE;

    return GUCEF_SYSTEM_THREAD_ID_OR_THREAD_ID( thread.second.systemThreadId, thread.first );
}

/*-------------------------------------------------------------------------*/

void
CTaskManager::MakeExternalThreadInfo( const TExternalThreadMap::value_type& thread, CThreadInfo& info ) const
{GUCEF_TRACE;

    info.Clear();
    info.SetThreadId( GetExternalSystemThreadId( thread ) );
    info.SetThreadStatus( MT::THREADSTATUS_RUNNING );
    info.SetThreadName( thread.second.name );
    info.SetIsExternal( true );
}

/*-------------------------------------------------------------------------*/

void
CTaskManager::GetExternalThreadPoolInfo( CThreadPoolInfo& info ) const
{GUCEF_TRACE;

    info.Clear();
    info.SetThreadPoolName( ExternalThreadPoolName );
    info.SetActiveNrOfDedicatedThreads( (UInt32) m_externalThreads.size() );
}

/*-------------------------------------------------------------------------*/

UInt32 
CTaskManager::GetGlobalNrOfActiveThreads( void ) const
{GUCEF_TRACE;

    MT::CObjectScopeReadOnlyLock lock( this, GUCEF_MT_LONG_LOCK_TIMEOUT );

    UInt32 threadCount = 0;
    ThreadPoolMap::const_iterator i = m_threadPools.begin();
    while ( i != m_threadPools.end() )
    {
        threadCount += (*i).second->GetActiveNrOfThreads();
        ++i;
    }
    return threadCount;
}

/*-------------------------------------------------------------------------*/

UInt32
CTaskManager::GetGlobalMinNrOfDesiredWorkerThreads( void ) const
{GUCEF_TRACE;

    MT::CObjectScopeReadOnlyLock lock( this, GUCEF_MT_LONG_LOCK_TIMEOUT );

    UInt32 threadCount = 0;
    ThreadPoolMap::const_iterator i = m_threadPools.begin();
    while ( i != m_threadPools.end() )
    {
        threadCount += (*i).second->GetDesiredMinNrOfWorkerThreads();
        ++i;
    }
    return threadCount;
}

/*-------------------------------------------------------------------------*/

UInt32 
CTaskManager::GetGlobalNrOfQueuedTasks( void ) const
{GUCEF_TRACE;

    MT::CObjectScopeReadOnlyLock lock( this, GUCEF_MT_LONG_LOCK_TIMEOUT );

    UInt32 taskCount = 0;
    ThreadPoolMap::const_iterator i = m_threadPools.begin();
    while ( i != m_threadPools.end() )
    {
        taskCount += (*i).second->GetNrOfQueuedTasks();
        ++i;
    }
    return taskCount;
}

/*-------------------------------------------------------------------------*/

bool
CTaskManager::GetTaskTotals( UInt32& nrOfInUseTasks   ,
                             UInt32& nrOfActiveTasks  ,
                             UInt32& nrOfDormantTasks ,
                             UInt32& nrOfFreeTaskObjs ) const
{GUCEF_TRACE;

    nrOfInUseTasks = 0;
    nrOfActiveTasks = 0;
    nrOfDormantTasks = 0;
    nrOfFreeTaskObjs = 0;

    UInt32 poolNrOfInUseTasks = 0;
    UInt32 poolNrOfActiveTasks = 0;
    UInt32 poolNrOfDormantTasks = 0;
    UInt32 poolNrOfFreeTaskObjs = 0;

    MT::CObjectScopeReadOnlyLock lock( this, GUCEF_MT_LONG_LOCK_TIMEOUT );

    bool totalSuccess = true;
    ThreadPoolMap::const_iterator i = m_threadPools.begin();
    while ( i != m_threadPools.end() )
    {
        totalSuccess = (*i).second->GetTaskTotals( poolNrOfInUseTasks, poolNrOfActiveTasks, poolNrOfDormantTasks, poolNrOfFreeTaskObjs ) && totalSuccess;

        nrOfInUseTasks += poolNrOfInUseTasks;
        nrOfActiveTasks += poolNrOfActiveTasks;
        nrOfDormantTasks += poolNrOfDormantTasks;
        nrOfFreeTaskObjs += poolNrOfFreeTaskObjs;

        ++i;
    }
    return totalSuccess;
}

/*-------------------------------------------------------------------------*/

void 
CTaskManager::GetAllThreadPools( ThreadPoolVector& threadPools ) const
{GUCEF_TRACE;

    MT::CObjectScopeReadOnlyLock lock( this, GUCEF_MT_LONG_LOCK_TIMEOUT );

    ThreadPoolMap::const_iterator i = m_threadPools.begin();
    while ( i != m_threadPools.end() )
    {
        threadPools.push_back( (*i).second );
        ++i;
    }
}

/*-------------------------------------------------------------------------*/

bool 
CTaskManager::RequestAllThreadsToStop( bool waitOnStop, bool acceptNewWork, Int32 timeoutInMsPerThread )
{GUCEF_TRACE;

    ThreadPoolVector threadPools;
    GetAllThreadPools( threadPools );

    bool totalSuccess = true;
    ThreadPoolVector::iterator i = threadPools.begin();
    while ( i != threadPools.end() )
    {
        totalSuccess = (*i)->RequestAllThreadsToStop( waitOnStop, acceptNewWork, timeoutInMsPerThread ) && totalSuccess;
        ++i;
    }
    return totalSuccess;
}

/*-------------------------------------------------------------------------*/

void
CTaskManager::RemoveConsumer( CTaskConsumer* taskConsumer )
{GUCEF_TRACE;

    if ( GUCEF_NULL == taskConsumer )
        return; // nothing to do

    ThreadPoolVector threadPools;
    GetAllThreadPools( threadPools );

    ThreadPoolVector::iterator i = threadPools.begin();
    while ( i != threadPools.end() )
    {
        (*i)->RemoveConsumer( taskConsumer );
        ++i;
    }    
}

/*-------------------------------------------------------------------------*/

void
CTaskManager::RegisterTaskConsumerFactory( const CString& taskType       ,
                                           TTaskConsumerFactory* factory )
{GUCEF_TRACE;

    m_consumerFactory.RegisterConcreteFactory( taskType, factory );
    GUCEF_SYSTEM_LOG( LOGLEVEL_NORMAL, "TaskManager: new global consumer factory registered of type " + taskType );    
    GlobalTaskConsumerFactoryRegisteredEventData eData( taskType );
    NotifyObserversFromThread( GlobalTaskConsumerFactoryRegisteredEvent, &eData );
}

/*-------------------------------------------------------------------------*/

void
CTaskManager::UnregisterTaskConsumerFactory( const CString& taskType )
{GUCEF_TRACE;

    m_consumerFactory.UnregisterConcreteFactory( taskType );
    GUCEF_SYSTEM_LOG( LOGLEVEL_NORMAL, "TaskManager: global consumer factory unregistered of type " + taskType );

    // Consumers made by the factory cannot outlive it: their tasks end and the consumers the pools keep for reuse are
    // released. A pool with a factory of its own for the type does not have consumers of the global one
    ThreadPoolVector threadPools;
    GetAllThreadPools( threadPools );
    ThreadPoolVector::iterator i = threadPools.begin();
    while ( i != threadPools.end() )
    {
        if ( !(*i)->m_consumerFactory.IsConstructible( taskType ) )
            (*i)->ReleaseTaskConsumersOfFactory( taskType );
        ++i;
    }
    GlobalTaskConsumerFactoryUnregisteredEventData eData( taskType );
    NotifyObserversFromThread( GlobalTaskConsumerFactoryUnregisteredEvent, &eData );
}

/*-------------------------------------------------------------------------*/

void 
CTaskManager::UnregisterAllTaskConsumerFactories( void )
{GUCEF_TRACE;

    // We dont bulk unregister because we want to provide proper notifications

    CString::StringSet taskTypes;
    m_consumerFactory.ObtainKeySet( taskTypes );

    CString::StringSet::iterator i = taskTypes.begin();
    while ( i != taskTypes.end() )
    {
        UnregisterTaskConsumerFactory( (*i) );
        ++i;
    }
}

/*-------------------------------------------------------------------------*/

void
CTaskManager::RegisterTaskDataFactory( const CString& taskType   ,
                                       TTaskDataFactory* factory )
{GUCEF_TRACE;

    m_taskDataFactory.RegisterConcreteFactory( taskType, factory );
    GUCEF_SYSTEM_LOG( LOGLEVEL_NORMAL, "TaskManager: new global task data factory registered of type " + taskType );
    GlobalTaskDataFactoryRegisteredEventData eData( taskType );
    NotifyObserversFromThread( GlobalTaskDataFactoryRegisteredEvent, &eData );
}

/*-------------------------------------------------------------------------*/

void
CTaskManager::UnregisterTaskDataFactory( const CString& taskType )
{GUCEF_TRACE;

    m_taskDataFactory.UnregisterConcreteFactory( taskType );
    GUCEF_SYSTEM_LOG( LOGLEVEL_NORMAL, "TaskManager: global task data factory unregistered of type " + taskType );
    GlobalTaskDataFactoryUnregisteredEventData eData( taskType );
    NotifyObserversFromThread( GlobalTaskDataFactoryUnregisteredEvent, &eData );
}

/*-------------------------------------------------------------------------*/

void 
CTaskManager::UnregisterAllTaskDataFactories( void )
{GUCEF_TRACE;

    // We dont bulk unregister because we want to provide proper notifications

    CString::StringSet taskTypes;
    m_taskDataFactory.ObtainKeySet( taskTypes );

    CString::StringSet::iterator i = taskTypes.begin();
    while ( i != taskTypes.end() )
    {
        UnregisterTaskDataFactory( (*i) );
        ++i;
    }
}

/*-------------------------------------------------------------------------*/

void
CTaskManager::SetTaskIdRecycleCheckThreshold( UInt32 threshold )
{GUCEF_TRACE;

    m_taskIdGenerator->SetRecycleCheckThreshold( threshold );
}

/*-------------------------------------------------------------------------*/

UInt32
CTaskManager::GetTaskIdRecycleCheckThreshold( void ) const
{GUCEF_TRACE;

    return m_taskIdGenerator->GetRecycleCheckThreshold();
}

/*-------------------------------------------------------------------------*/

bool
CTaskManager::IsTaskDelegatorWakeUpAvailable( void )
{GUCEF_TRACE;

    Int32 availability = g_taskDelegatorWakeUpOverride.Load();
    if ( 0 != availability )
        return availability > 0;

    availability = g_taskDelegatorWakeUpProbe.Load();
    if ( 0 == availability )
    {
        // A semaphore without a post must not be taken, one post must be taken exactly once. A placeholder
        // implementation that returns success for every wait would make a delegator spin instead of wait
        MT::CSemaphore probe( 0 );
        const bool works = 1 == probe.WaitOrTimeout( 0 ) &&
                           probe.Post()                   &&
                           0 == probe.WaitOrTimeout( 0 ) &&
                           1 == probe.WaitOrTimeout( 0 );

        Int32 notProbed = 0;
        if ( g_taskDelegatorWakeUpProbe.CompareExchangeStrong( notProbed, works ? 1 : -1 ) && !works )
        {
            GUCEF_WARNING_LOG( LOGLEVEL_IMPORTANT, "TaskManager: MT::CSemaphore does not work in this build. Task delegators wait between their cycles "
                "with a plain delay and take pulse requests of other threads at their next cycle" );
        }
        availability = g_taskDelegatorWakeUpProbe.Load();
    }
    return availability > 0;
}

/*-------------------------------------------------------------------------*/

void
CTaskManager::OverrideTaskDelegatorWakeUpAvailability( Int32 availability )
{GUCEF_TRACE;

    g_taskDelegatorWakeUpOverride.Store( availability > 0 ? 1 : ( availability < 0 ? -1 : 0 ) );
}

/*-------------------------------------------------------------------------*/

bool
CTaskManager::TryGetGlobalTaskId( CTask::TTaskId& taskId )
{GUCEF_TRACE;

    try
    {
        //@TODO: gcc does not allow direct assignment, check this
        TTaskIdGenerator::TNumericID tmp = m_taskIdGenerator->GenerateID( true );
        taskId = tmp;
    }
    catch ( const TTaskIdGenerator::EMaximumReached& )
    {
        GUCEF_SYSTEM_LOG( LOGLEVEL_NORMAL, "TaskManager: Global task id limit reached" );
        return false; // no more task ids available
    }
    return true; // task id successfully generated
}

/*-------------------------------------------------------------------------*/

void
CTaskManager::ReleaseGlobalTaskId( CTask::TTaskId& taskId )
{GUCEF_TRACE;

    m_taskIdGenerator->ReleaseID( &taskId );
}

/*-------------------------------------------------------------------------*/

CTaskConsumerPtr
CTaskManager::CreateTaskConsumer( const CString& taskType )
{GUCEF_TRACE;

    CTaskConsumerPtr taskConsumer( m_consumerFactory.Create( taskType ) );
    return taskConsumer;
}

/*-------------------------------------------------------------------------*/

void
CTaskManager::GetAllRegisteredTaskConsumerFactoryTypes( CORE::CString::StringSet& taskTypes )
{GUCEF_TRACE;

    MT::CObjectScopeReadOnlyLock lock( this, GUCEF_MT_LONG_LOCK_TIMEOUT );

    ThreadPoolMap::iterator i = m_threadPools.begin();
    while ( i != m_threadPools.end() )
    {
        (*i).second->GetAllRegisteredTaskConsumerFactoryTypes( taskTypes );
        ++i;
    }
}

/*-------------------------------------------------------------------------*/

void
CTaskManager::GetRegisteredTaskConsumerFactoryTypes( const CString& threadPoolName       ,
                                                     CORE::CString::StringSet& taskTypes )
{GUCEF_TRACE;

    MT::CObjectScopeReadOnlyLock lock( this, GUCEF_MT_LONG_LOCK_TIMEOUT );

    ThreadPoolMap::iterator i = m_threadPools.find( threadPoolName );
    if ( i != m_threadPools.end() )
    {
        (*i).second->GetAllRegisteredTaskConsumerFactoryTypes( taskTypes );
    }
}

/*-------------------------------------------------------------------------*/

void 
CTaskManager::GetAllThreadPoolNames( CORE::CString::StringSet& poolNames ) const
{GUCEF_TRACE;

    MT::CObjectScopeReadOnlyLock lock( this, GUCEF_MT_LONG_LOCK_TIMEOUT );

    ThreadPoolMap::const_iterator i = m_threadPools.begin();
    while ( i != m_threadPools.end() )
    {
        poolNames.insert( (*i).first );
        ++i;
    }
    if ( !m_externalThreads.empty() )
        poolNames.insert( ExternalThreadPoolName );
}
/*-------------------------------------------------------------------------*/

bool 
CTaskManager::GetInfo( CTaskManagerInfo& info ) const
{GUCEF_TRACE;

    // the scheduler counts first, without the task manager lock (the two locks are never held together)
    AddScheduledJobCounts( &info, GUCEF_NULL );

    // Obtain an overall lock to get a coherent snapshot of threadpool info
    MT::CObjectScopeReadOnlyLock lock( this, GUCEF_MT_LONG_LOCK_TIMEOUT );

    info.SetActiveGlobalNrOfThreads( m_activeGlobalNrOfThreads );
    info.SetDesiredGlobalNrOfThreads( m_desiredGlobalNrOfThreads );
    m_consumerFactory.ObtainKeySet( info.GetTaskConsumerFactoryTypes() );
    m_taskDataFactory.ObtainKeySet( info.GetTaskDataFactoryTypes() );
    GetAllThreadPoolNames( info.GetThreadPoolNames() );
    info.SetGlobalNrOfQueuedTasks( GetGlobalNrOfQueuedTasks() );

    return true;
}

/*-------------------------------------------------------------------------*/

bool
CTaskManager::GetTaskIdForThreadId( const TSystemThreadId threadId ,
                                    UInt32& taskId        ) const
{GUCEF_TRACE;

    taskId = 0;
    MT::CObjectScopeReadOnlyLock lock( this, GUCEF_MT_LONG_LOCK_TIMEOUT );

    ThreadPoolMap::const_iterator i = m_threadPools.begin();
    while ( i != m_threadPools.end() )
    {
        if ( (*i).second->GetTaskIdForThreadId( threadId, taskId ) )
            return true;
        ++i;
    }
    return false;
}

/*-------------------------------------------------------------------------*/

bool
CTaskManager::GetThreadIdForTaskId( const UInt32 taskId ,
                                    TSystemThreadId& threadId    ) const
{GUCEF_TRACE;

    threadId = 0;
    MT::CObjectScopeReadOnlyLock lock( this, GUCEF_MT_LONG_LOCK_TIMEOUT );

    ThreadPoolMap::const_iterator i = m_threadPools.begin();
    while ( i != m_threadPools.end() )
    {
        if ( (*i).second->GetThreadIdForTaskId( taskId, threadId ) )
            return true;
        ++i;
    }
    return false;
}

/*-------------------------------------------------------------------------*/

bool
CTaskManager::GetTaskInfo( UInt32 taskId                                             , 
                           CTaskInfo& info                                           ,
                           CString& threadPoolName                                   ,
                           bool obtainTaskDataCopyIfPossible                         ,
                           CDataNodeSerializableSettings* taskDataSerializerSettings ) const
{GUCEF_TRACE;

    info.Clear();
    threadPoolName.Clear();
    MT::CObjectScopeReadOnlyLock lock( this, GUCEF_MT_LONG_LOCK_TIMEOUT );

    ThreadPoolMap::const_iterator i = m_threadPools.begin();
    while ( i != m_threadPools.end() )
    {
        if ( (*i).second->GetTaskInfo( taskId, info, obtainTaskDataCopyIfPossible, taskDataSerializerSettings ) )
        {
            threadPoolName = (*i).first;
            return true;
        }
        ++i;
    }
    return false;
}

/*-------------------------------------------------------------------------*/

bool
CTaskManager::GetAllTaskInfo( TTaskInfoMap& info                                        ,
                              bool obtainTaskDataCopyIfPossible                         ,
                              CDataNodeSerializableSettings* taskDataSerializerSettings ) const
{GUCEF_TRACE;

    info.clear();
    MT::CObjectScopeReadOnlyLock lock( this, GUCEF_MT_LONG_LOCK_TIMEOUT );

    bool totalSuccess = true;
    ThreadPoolMap::const_iterator i = m_threadPools.begin();
    while ( i != m_threadPools.end() )
    {
        totalSuccess = (*i).second->GetAllTaskInfo( info                         , 
                                                    obtainTaskDataCopyIfPossible , 
                                                    taskDataSerializerSettings   ) && totalSuccess;
        ++i;
    }
    return totalSuccess;
}

/*-------------------------------------------------------------------------*/

bool 
CTaskManager::GetAllThreadPoolInfo( TThreadPoolInfoMap& info ) const
{GUCEF_TRACE;

    info.clear();
    MT::CObjectScopeReadOnlyLock lock( this, GUCEF_MT_LONG_LOCK_TIMEOUT );

    bool totalSuccess = true; 
    ThreadPoolMap::const_iterator i = m_threadPools.begin();
    while ( i != m_threadPools.end() )
    {
        CThreadPoolInfo& poolInfo = info[ (*i).first ];
        totalSuccess = (*i).second->GetInfo( poolInfo ) && totalSuccess;
        ++i;
    }
    if ( !m_externalThreads.empty() )
        GetExternalThreadPoolInfo( info[ ExternalThreadPoolName ] );
    lock.EarlyReaderUnlock();

    // the jobs that run on each pool, asked of the schedulers without the task manager lock
    AddScheduledJobCounts( GUCEF_NULL, &info );
    return totalSuccess;
}

/*-------------------------------------------------------------------------*/

bool 
CTaskManager::GetThreadPoolInfo( const CString& poolName, CThreadPoolInfo& info ) const
{GUCEF_TRACE;

    info.Clear();
    MT::CObjectScopeReadOnlyLock lock( this, GUCEF_MT_LONG_LOCK_TIMEOUT );

    ThreadPoolMap::const_iterator i = m_threadPools.find( poolName );
    if ( i != m_threadPools.end() )
    {
        if ( (*i).second->GetInfo( info ) )
        {
            lock.EarlyReaderUnlock();
            TThreadPoolInfoMap single;
            single[ poolName ] = info;
            AddScheduledJobCounts( GUCEF_NULL, &single );
            info.SetScheduledJobCount( single[ poolName ].GetScheduledJobCount() );
            return true;
        }
    }
    else if ( ExternalThreadPoolName == poolName )
    {
        GetExternalThreadPoolInfo( info );
        return true;
    }
    return false;
}

/*-------------------------------------------------------------------------*/

bool
CTaskManager::GetThreadInfo( TSystemThreadId threadId         ,   
                             CThreadInfo& info       ,
                             CString& threadPoolName ) const
{GUCEF_TRACE;

    info.Clear();
    threadPoolName.Clear();
    MT::CObjectScopeReadOnlyLock lock( this, GUCEF_MT_LONG_LOCK_TIMEOUT );

    ThreadPoolMap::const_iterator i = m_threadPools.begin();
    while ( i != m_threadPools.end() )
    {
        if ( (*i).second->GetThreadInfo( threadId, info ) )
        {
            threadPoolName = (*i).first;
            return true;
        }
        ++i;
    }

    // thread infos carry the operating system's thread id, as the pools give it for their threads
    TExternalThreadMap::const_iterator e = m_externalThreads.begin();
    while ( e != m_externalThreads.end() )
    {
        if ( GetExternalSystemThreadId( *e ) == threadId )
        {
            MakeExternalThreadInfo( *e, info );
            threadPoolName = ExternalThreadPoolName;
            return true;
        }
        ++e;
    }

    return false;
}

/*-------------------------------------------------------------------------*/

bool
CTaskManager::GetAllThreadInfo( TThreadInfoMap& info ) const
{GUCEF_TRACE;

    info.clear();
    MT::CObjectScopeReadOnlyLock lock( this, GUCEF_MT_LONG_LOCK_TIMEOUT );

    bool totalSuccess = true;
    ThreadPoolMap::const_iterator i = m_threadPools.begin();
    while ( i != m_threadPools.end() )
    {
        totalSuccess = (*i).second->GetAllThreadInfo( info ) && totalSuccess;
        ++i;
    }

    TExternalThreadMap::const_iterator e = m_externalThreads.begin();
    while ( e != m_externalThreads.end() )
    {
        MakeExternalThreadInfo( *e, info[ GetExternalSystemThreadId( *e ) ] );
        ++e;
    }
    return totalSuccess;
}

/*-------------------------------------------------------------------------*/

bool 
CTaskManager::IsTaskOfTaskTypeExecutable( const CString& taskType, const CString& threadPoolName ) const
{GUCEF_TRACE;

    if ( threadPoolName.IsNULLOrEmpty() )
    {
        MT::CObjectScopeReadOnlyLock lock( this, GUCEF_MT_LONG_LOCK_TIMEOUT );

        // First check for per pool task consumer factories
        ThreadPoolMap::const_iterator i = m_threadPools.begin();
        while ( i != m_threadPools.end() )
        {
            if ( (*i).second->IsTaskOfTaskTypeExecutable( taskType ) )
                return true;
            ++i;
        }
        
        lock.EarlyReaderUnlock();

        // If no pool level task data factory is defined, lets see if we have a global one
        return m_consumerFactory.IsConstructible( taskType );
    }
    else
    {
        MT::CObjectScopeReadOnlyLock lock( this, GUCEF_MT_LONG_LOCK_TIMEOUT );

        // check for the explicit threadpool requested
        ThreadPoolMap::const_iterator i = m_threadPools.find( threadPoolName );
        if ( i != m_threadPools.end() )
        {
            if ( (*i).second->IsTaskOfTaskTypeExecutable( taskType ) )
                return true;
        }
        if ( DefaultThreadPoolName == threadPoolName )
        {
            return m_consumerFactory.IsConstructible( taskType );
        }
        return false;
    }
}

/*-------------------------------------------------------------------------*/

bool 
CTaskManager::IsCustomTaskDataForTaskTypeSerializable( const CString& taskType, const CString& threadPoolName ) const
{GUCEF_TRACE;

    if ( threadPoolName.IsNULLOrEmpty() )
    {
        MT::CObjectScopeReadOnlyLock lock( this, GUCEF_MT_LONG_LOCK_TIMEOUT );

        // First check for per pool task consumer factories
        ThreadPoolMap::const_iterator i = m_threadPools.begin();
        while ( i != m_threadPools.end() )
        {
            if ( (*i).second->IsCustomTaskDataForTaskTypeSerializable( taskType ) )
                return true;
            ++i;
        }
        
        lock.EarlyReaderUnlock();

        // If no pool level task data factory is defined, lets see if we have a global one
        return m_taskDataFactory.IsConstructible( taskType );
    }
    else
    {
        MT::CObjectScopeReadOnlyLock lock( this, GUCEF_MT_LONG_LOCK_TIMEOUT );

        // check for the explicit threadpool requested
        ThreadPoolMap::const_iterator i = m_threadPools.find( threadPoolName );
        if ( i != m_threadPools.end() )
        {
            if ( (*i).second->IsCustomTaskDataForTaskTypeSerializable( taskType ) )
                return true;
        }
        if ( DefaultThreadPoolName == threadPoolName )
        {
            return m_taskDataFactory.IsConstructible( taskType );
        }
        return false;
    }
}

/*-------------------------------------------------------------------------*/

CIDataNodeSerializableTaskDataBasicPtr 
CTaskManager::CreateCustomTaskDataForTaskTypeIfAvailable( const CString& taskType, const CString& threadPoolName ) const
{GUCEF_TRACE;

    CIDataNodeSerializableTaskDataBasicPtr taskData;
    if ( threadPoolName.IsNULLOrEmpty() )
    {
        MT::CObjectScopeReadOnlyLock lock( this, GUCEF_MT_LONG_LOCK_TIMEOUT );

        // First check for per pool task consumer factories
        ThreadPoolMap::const_iterator i = m_threadPools.begin();
        while ( i != m_threadPools.end() )
        {
            taskData = (*i).second->CreateCustomTaskDataForTaskTypeIfAvailable( taskType );
            if ( !taskData.IsNULL() )
                return taskData;
            ++i;
        }
        
        lock.EarlyReaderUnlock();

        // If no pool level task data factory is defined, lets see if we have a global one
        return m_taskDataFactory.Create( taskType );
    }
    else
    {
        MT::CObjectScopeReadOnlyLock lock( this, GUCEF_MT_LONG_LOCK_TIMEOUT );

        // check for the explicit threadpool requested
        ThreadPoolMap::const_iterator i = m_threadPools.find( threadPoolName );
        if ( i != m_threadPools.end() )
        {
            taskData = (*i).second->CreateCustomTaskDataForTaskTypeIfAvailable( taskType );
            if ( !taskData.IsNULL() )
                return taskData;
        }
        if ( DefaultThreadPoolName == threadPoolName )
        {
            return m_taskDataFactory.Create( taskType );
        }
        return taskData;
    }
}

/*-------------------------------------------------------------------------*/

bool
CTaskManager::GetSerializedTaskDataCopy( const UInt32 taskId                                     ,
                                         CDataNode& domNode                                      ,
                                         const CDataNodeSerializableSettings& serializerSettings ) const
{GUCEF_TRACE;

    MT::CObjectScopeReadOnlyLock lock( this, GUCEF_MT_LONG_LOCK_TIMEOUT );

    ThreadPoolMap::const_iterator i = m_threadPools.begin();
    while ( i != m_threadPools.end() )
    {
        if ( (*i).second->GetSerializedTaskDataCopy( taskId, domNode, serializerSettings ) )
            return true;
        ++i;
    }
    return false;
}

/*-------------------------------------------------------------------------*/

JobSchedulerPtr
CTaskManager::GetOrCreateJobScheduler( const CJobSchedulerSettings& settings ,
                                       PulseGeneratorPtr mainPulseGenerator  )
{GUCEF_TRACE;

    const CString& hostName = settings.GetHostName();
    if ( hostName.IsNULLOrEmpty() )
    {
        GUCEF_ERROR_LOG( LOGLEVEL_NORMAL, "TaskManager:GetOrCreateJobScheduler: a job scheduler needs a host name" );
        return JobSchedulerPtr();
    }

    {
        MT::CObjectScopeLock lock( this, GUCEF_MT_LONG_LOCK_TIMEOUT );
        JobSchedulerMap::iterator i = m_jobSchedulers.find( hostName );
        if ( i != m_jobSchedulers.end() )
        {
            GUCEF_DEBUG_LOG( LOGLEVEL_NORMAL, "TaskManager:GetOrCreateJobScheduler: \"" << hostName << "\" exists, the settings given are not used" );
            return (*i).second;
        }
    }

    // made without the task manager lock: the scheduler links to the main pulse generator. Another thread may have
    // made the same one meanwhile: then that one is used and this one is dropped
    if ( mainPulseGenerator.IsNULL() )
        mainPulseGenerator = CCoreGlobal::Instance()->GetPulseGenerator();
    JobSchedulerPtr newScheduler = ( GUCEF_NEW CJobScheduler( *this, mainPulseGenerator, settings ) )->CreateSharedPtr();
    {
        MT::CObjectScopeLock lock( this, GUCEF_MT_LONG_LOCK_TIMEOUT );
        JobSchedulerMap::iterator i = m_jobSchedulers.find( hostName );
        if ( i != m_jobSchedulers.end() )
            return (*i).second;
        m_jobSchedulers[ hostName ] = newScheduler;
    }

    GUCEF_SYSTEM_LOG( LOGLEVEL_NORMAL, "TaskManager:GetOrCreateJobScheduler: job scheduler \"" << hostName << "\" created" );
    JobSchedulerCreatedEventData eData( hostName );
    NotifyObserversFromThread( JobSchedulerCreatedEvent, &eData );
    return newScheduler;
}

/*-------------------------------------------------------------------------*/

JobSchedulerPtr
CTaskManager::GetJobScheduler( const CString& hostName ) const
{GUCEF_TRACE;

    MT::CObjectScopeReadOnlyLock lock( this, GUCEF_MT_LONG_LOCK_TIMEOUT );
    JobSchedulerMap::const_iterator i = m_jobSchedulers.find( hostName );
    if ( i != m_jobSchedulers.end() )
        return (*i).second;
    return JobSchedulerPtr();
}

/*-------------------------------------------------------------------------*/

void
CTaskManager::GetAllJobSchedulers( JobSchedulerVector& schedulers ) const
{GUCEF_TRACE;

    schedulers.clear();
    MT::CObjectScopeReadOnlyLock lock( this, GUCEF_MT_LONG_LOCK_TIMEOUT );
    for ( JobSchedulerMap::const_iterator i = m_jobSchedulers.begin(); i != m_jobSchedulers.end(); ++i )
        schedulers.push_back( (*i).second );
}

/*-------------------------------------------------------------------------*/

void
CTaskManager::GetAllJobSchedulerNames( CString::StringSet& hostNames ) const
{GUCEF_TRACE;

    hostNames.clear();
    MT::CObjectScopeReadOnlyLock lock( this, GUCEF_MT_LONG_LOCK_TIMEOUT );
    for ( JobSchedulerMap::const_iterator i = m_jobSchedulers.begin(); i != m_jobSchedulers.end(); ++i )
        hostNames.insert( (*i).first );
}

/*-------------------------------------------------------------------------*/

bool
CTaskManager::UnregisterJobScheduler( const CString& hostName )
{GUCEF_TRACE;

    // taken out of the registry under the lock, stopped without it (the two locks are never held together)
    JobSchedulerPtr scheduler;
    {
        MT::CObjectScopeLock lock( this, GUCEF_MT_LONG_LOCK_TIMEOUT );
        JobSchedulerMap::iterator i = m_jobSchedulers.find( hostName );
        if ( i == m_jobSchedulers.end() )
            return false;
        scheduler = (*i).second;
        m_jobSchedulers.erase( i );
    }

    scheduler->Stop();
    GUCEF_SYSTEM_LOG( LOGLEVEL_NORMAL, "TaskManager:UnregisterJobScheduler: job scheduler \"" << hostName << "\" stopped and unregistered" );
    JobSchedulerUnregisteredEventData eData( hostName );
    NotifyObserversFromThread( JobSchedulerUnregisteredEvent, &eData );
    return true;
}

/*-------------------------------------------------------------------------*/

void
CTaskManager::StopAndUnregisterAllJobSchedulers( void )
{GUCEF_TRACE;

    CString::StringSet hostNames;
    GetAllJobSchedulerNames( hostNames );
    for ( CString::StringSet::iterator i = hostNames.begin(); i != hostNames.end(); ++i )
        UnregisterJobScheduler( (*i) );
}

/*-------------------------------------------------------------------------*/

bool
CTaskManager::GetPoolCounters( TThreadPoolCounterMap& counters ) const
{GUCEF_TRACE;

    // the counters only: no walk over tasks, the read lock of the task manager only (the counters are atomics)
    counters.clear();
    MT::CObjectScopeReadOnlyLock lock( this, GUCEF_MT_LONG_LOCK_TIMEOUT );
    for ( ThreadPoolMap::const_iterator i = m_threadPools.begin(); i != m_threadPools.end(); ++i )
        (*i).second->GetCounters( counters[ (*i).first ] );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CTaskManager::GetAllScheduledJobInfo( TScheduledJobInfoVector& info ) const
{GUCEF_TRACE;

    // the schedulers are copied under the task manager lock and asked without it
    info.clear();
    JobSchedulerVector schedulers;
    GetAllJobSchedulers( schedulers );
    for ( JobSchedulerVector::iterator i = schedulers.begin(); i != schedulers.end(); ++i )
        (*i)->GetScheduledJobInfo( info );
    return true;
}

/*-------------------------------------------------------------------------*/

void
CTaskManager::AddScheduledJobCounts( CTaskManagerInfo* managerInfo, TThreadPoolInfoMap* poolInfo ) const
{GUCEF_TRACE;

    // called without the task manager lock: the schedulers take their own
    JobSchedulerVector schedulers;
    GetAllJobSchedulers( schedulers );
    TScheduledJobInfoVector jobs;
    for ( JobSchedulerVector::iterator i = schedulers.begin(); i != schedulers.end(); ++i )
        (*i)->GetScheduledJobInfo( jobs );

    if ( GUCEF_NULL != managerInfo )
    {
        UInt32 mainThreadJobs = 0;
        for ( TScheduledJobInfoVector::iterator j = jobs.begin(); j != jobs.end(); ++j )
            if ( JOBEXECUTIONTARGET_MAIN_THREAD == (*j).GetExecutionTarget() )
                ++mainThreadJobs;
        managerInfo->SetJobSchedulerCount( (UInt32) schedulers.size() );
        managerInfo->SetScheduledJobCount( (UInt32) jobs.size() );
        managerInfo->SetMainThreadScheduledJobCount( mainThreadJobs );
    }
    if ( GUCEF_NULL != poolInfo )
    {
        for ( TScheduledJobInfoVector::iterator j = jobs.begin(); j != jobs.end(); ++j )
        {
            TThreadPoolInfoMap::iterator p = poolInfo->find( (*j).GetThreadPoolName() );
            if ( p != poolInfo->end() )
                (*p).second.SetScheduledJobCount( (*p).second.GetScheduledJobCount() + 1 );
        }
    }
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace CORE */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
