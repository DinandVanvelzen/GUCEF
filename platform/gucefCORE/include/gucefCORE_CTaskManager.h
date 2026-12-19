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

#ifndef GUCEF_CORE_CTASKMANAGER_H
#define GUCEF_CORE_CTASKMANAGER_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CTHREADPOOL_H
#include "gucefCORE_CThreadPool.h"
#define GUCEF_CORE_CTHREADPOOL_H
#endif /* GUCEF_CORE_CTHREADPOOL_H ? */

#ifndef GUCEF_CORE_CTASKMANAGERINFO_H
#include "gucefCORE_CTaskManagerInfo.h"
#define GUCEF_CORE_CTASKMANAGERINFO_H
#endif /* GUCEF_CORE_CTASKMANAGERINFO_H ? */

#ifndef GUCEF_CORE_CLONEABLES_H
#include "cloneables.h"
#define GUCEF_CORE_CLONEABLES_H
#endif /* GUCEF_CORE_CLONEABLES_H ? */

#ifndef GUCEF_CORE_CIDATANODESERIALIZABLETASKDATA_H
#include "gucefCORE_CIDataNodeSerializableTaskData.h"
#define GUCEF_CORE_CIDATANODESERIALIZABLETASKDATA_H
#endif /* GUCEF_CORE_CIDATANODESERIALIZABLETASKDATA_H ? */

#ifndef GUCEF_CORE_CASYNC_H
#include "gucefCORE_CASync.h"
#define GUCEF_CORE_CASYNC_H
#endif /* GUCEF_CORE_CASYNC_H ? */

#ifndef GUCEF_CORE_CJOBSCHEDULER_H
#include "gucefCORE_CJobScheduler.h"
#define GUCEF_CORE_CJOBSCHEDULER_H
#endif /* GUCEF_CORE_CJOBSCHEDULER_H ? */

#ifndef GUCEF_CORE_CTHREADPOOLCOUNTERS_H
#include "gucefCORE_CThreadPoolCounters.h"
#define GUCEF_CORE_CTHREADPOOLCOUNTERS_H
#endif /* GUCEF_CORE_CTHREADPOOLCOUNTERS_H ? */

#ifndef GUCEF_CORE_CSCHEDULEDJOBINFO_H
#include "gucefCORE_CScheduledJobInfo.h"
#define GUCEF_CORE_CSCHEDULEDJOBINFO_H
#endif /* GUCEF_CORE_CSCHEDULEDJOBINFO_H ? */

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

class CTaskDelegator;
class CTaskManagerTestAccess;

/*-------------------------------------------------------------------------*/

/**
 *  The task manager provides centralized management of tasks and more importantly
 *  the threads that execute those tasks. A task is defined as the logic you wish to
 *  have executed in a worker thread. Instead of creating the thread yourself you
 *  create a task consumer and then decide when your task needs to be executed. The
 *  task manager will deal with threads themselves. This separation of concerns allows
 *  for optimal thread reuse and scheduling. Threads have a global effect on your process
 *  and as such should be tracked globally within your process which is what the task
 *  manager does.
 *  You can group your threading concerns into distinct thread pools for which the task manager
 *  will provide an aggregated view.
 */
class GUCEF_CORE_PUBLIC_CPP CTaskManager : public CTSGNotifier
{
    public:

    static const CEvent ThreadPoolCreatedEvent;
    static const CEvent ThreadPoolDestructionEvent;
    static const CEvent ThreadPoolUnregisteredEvent;
    static const CEvent GlobalTaskConsumerFactoryRegisteredEvent;
    static const CEvent GlobalTaskConsumerFactoryUnregisteredEvent;
    static const CEvent GlobalTaskDataFactoryRegisteredEvent;
    static const CEvent GlobalTaskDataFactoryUnregisteredEvent;
    static const CEvent JobSchedulerCreatedEvent;
    static const CEvent JobSchedulerUnregisteredEvent;

    typedef TCloneableString    ThreadPoolCreatedEventData;                           /**< name of the thread pool that is created */
    typedef TCloneableString    ThreadPoolDestructionEventData;                       /**< name of the thread pool that is being destroyed */
    typedef TCloneableString    ThreadPoolUnregisteredEventData;                      /**< name of the thread pool that is unregistered */
    typedef TCloneableString    GlobalTaskConsumerFactoryRegisteredEventData;         /**< name of the task consumer factory which is newly registered */
    typedef TCloneableString    GlobalTaskConsumerFactoryUnregisteredEventData;       /**< name of the task consumer factory which is no longer registered */
    typedef TCloneableString    GlobalTaskDataFactoryRegisteredEventData;             /**< name of the task data factory which is newly registered */
    typedef TCloneableString    GlobalTaskDataFactoryUnregisteredEventData;           /**< name of the task data factory which is no longer registered */
    typedef TCloneableString    JobSchedulerCreatedEventData;                         /**< host name of the job scheduler that is created */
    typedef TCloneableString    JobSchedulerUnregisteredEventData;                    /**< host name of the job scheduler that is unregistered */

    static void RegisterEvents( void );

    public:

    typedef CThreadPool::TTaskConsumerFactory               TTaskConsumerFactory;
    typedef CThreadPool::TTaskDataFactory                   TTaskDataFactory;
    typedef CThreadPool::TTaskInfoMap                       TTaskInfoMap;
    typedef CThreadPool::TThreadInfoMap                     TThreadInfoMap;
    typedef GUCEF::map< CString, CThreadPoolInfo >          TThreadPoolInfoMap;
    typedef GUCEF::vector< ThreadPoolPtr >                  ThreadPoolVector;
    typedef GUCEF::vector< JobSchedulerPtr >                JobSchedulerVector;
    typedef GUCEF::map< CString, CThreadPoolCounters >      TThreadPoolCounterMap;

    static const CString ClassTypeName;
    static const CString DefaultThreadPoolName; 

    /**
     *  Name of the pseudo thread pool that tracks threads GUCEF did not create. The task manager is the one place
     *  that knows every thread of the process, and some threads are made by the operating system or a driver
     *  (audio device callbacks are the typical case). Such a thread announces itself with RegisterExternalThread()
     *  (or the CExternalThreadScope helper) and shows up in the thread and pool info like any other thread.
     *  Nothing is ever scheduled on this pool: GetThreadPool() does not return it and tasks cannot be queued to it.
     */
    static const CString ExternalThreadPoolName;

    ThreadPoolPtr GetThreadPool( const CString& threadPoolName = DefaultThreadPoolName ) const;

    ThreadPoolPtr GetOrCreateThreadPool( const CString& threadPoolName            , 
                                         PulseGeneratorPtr threadPoolPulseContext ,
                                         bool createIfNotExists = true            );

    ThreadPoolPtr GetOrCreateThreadPool( const CString& threadPoolName , 
                                         bool createIfNotExists = true );

    void GetAllThreadPools( ThreadPoolVector& threadPools ) const;

    bool UnregisterThreadPool( const CString& threadPoolName );

    bool UnregisterThreadPool( ThreadPoolPtr threadPool );

    void UnregisterAllThreadPools( void );

    /**
     *  Job schedulers are a facility of the task manager: threads are globally impactful and the task manager is the
     *  overview of them, so schedulers are created, owned and found here, like thread pools. Returns the scheduler
     *  registered under the settings' host name, or creates, registers and returns a new one (JobSchedulerCreatedEvent).
     *  A second call with the same name returns the existing scheduler and ignores the settings given.
     *  The main pulse generator is the application's main (notification) pulse generator: scheduler events are mailed
     *  to it and MAIN_THREAD runs are carried out on its thread. Start() is the caller's, after jobs are added.
     *  Shutdown() stops and unregisters every scheduler before the pools stop.
     */
    JobSchedulerPtr GetOrCreateJobScheduler( const CJobSchedulerSettings& settings ,
                                             PulseGeneratorPtr mainPulseGenerator  );

    JobSchedulerPtr GetJobScheduler( const CString& hostName ) const;

    void GetAllJobSchedulers( JobSchedulerVector& schedulers ) const;

    void GetAllJobSchedulerNames( CString::StringSet& hostNames ) const;

    /** Stops (outside the task manager lock) and unregisters the scheduler (JobSchedulerUnregisteredEvent) */
    bool UnregisterJobScheduler( const CString& hostName );
    
    /**
     *  Queues a task for execution as soon as a thread is available
     *  to execute it.
     *
     *  @param assumeOwnershipOfTaskData    Whether the taskData given (if any) needs a private copy 
     *                                      or whether the task manager can assume ownership
     */
    CFutureResult QueueTask( const CString& threadPoolName          ,
                             const CString& taskType                ,
                             CICloneable* taskData = GUCEF_NULL     ,
                             CObserver* taskObserver = GUCEF_NULL   ,
                             bool assumeOwnershipOfTaskData = false );

    /**
     *  Queues a task for execution as soon as a thread is available
     *  to execute it.
     *
     *  @param assumeOwnershipOfTaskData    Whether the taskData given (if any) needs a private copy 
     *                                      or whether the task manager can assume ownership
     */
    CFutureResult StartOrQueueTask( CIDataNodeSerializableTaskData* taskData ,
                                    CObserver* taskObserver = GUCEF_NULL     ,
                                    bool assumeOwnershipOfTaskData = false   );

    /**
     *  Attempts to distill a task description from the given data node based representation
     *  
     */
    CFutureResult StartOrQueueTask( const CDataNode& taskData              ,
                                    CObserver* taskObserver = GUCEF_NULL   );

    /**
     *  Immediately starts executing a task using the task
     *  information provided. Based on the provided information
     *  a task consumer will be constructed to actually carry out the task
     */
    CFutureResult StartTask( const CString& threadPoolName      ,
                             const CString& taskType            ,
                             CICloneable* taskData = GUCEF_NULL );

    /**
     *  Checks if a task of the given type already exists, if yes nothing new happens
     *  If no a new task one would be started right away
     */
    CFutureResult StartTaskIfNoneExists( const CString& threadPoolName      ,
                                         const CString& taskType            ,
                                         CICloneable* taskData = GUCEF_NULL );

    /**
     *  Checks if a task of the given type already exists, if yes nothing new happens
     *  If no a new task one would be started right away
     */
    CFutureResult StartTaskIfNoneExists( const CString& threadPoolName ,
                                         const CString& taskType       ,
                                         const CDataNode& taskData     );

    void RegisterTaskConsumerFactory( const CString& taskType       ,
                                      TTaskConsumerFactory* factory );

    void UnregisterTaskConsumerFactory( const CString& taskType );

    void UnregisterAllTaskConsumerFactories( void );

    void GetAllRegisteredTaskConsumerFactoryTypes( CORE::CString::StringSet& taskTypes );

    void GetRegisteredTaskConsumerFactoryTypes( const CString& threadPoolName       ,
                                                CORE::CString::StringSet& taskTypes );

    void RegisterTaskDataFactory( const CString& taskType   ,
                                  TTaskDataFactory* factory );

    void UnregisterTaskDataFactory( const CString& taskType );

    void UnregisterAllTaskDataFactories( void );

    bool IsTaskOfTaskTypeExecutable( const CString& taskType, const CString& threadPoolName = CString::Empty ) const;
    
    bool IsCustomTaskDataForTaskTypeSerializable( const CString& taskType, const CString& threadPoolName = CString::Empty ) const;

    CIDataNodeSerializableTaskDataBasicPtr CreateCustomTaskDataForTaskTypeIfAvailable( const CString& taskType, const CString& threadPoolName = CString::Empty ) const;
    
    UInt32 GetGlobalNrOfActiveThreads( void ) const;

    /**
     *  Announces the calling thread as an external thread. The thread is known under the given name from now on.
     *  Registering the same thread again just counts, it has to be unregistered as many times as it was registered.
     */
    bool RegisterExternalThread( const CString& threadName );

    /**
     *  Removes the calling thread from the external threads (one registration)
     */
    bool UnregisterExternalThread( void );

    UInt32 GetNrOfExternalThreads( void ) const;


    UInt32 GetGlobalMinNrOfDesiredWorkerThreads( void ) const;

    UInt32 GetGlobalNrOfQueuedTasks( void ) const;

    bool GetTaskTotals( UInt32& nrOfInUseTasks   ,
                        UInt32& nrOfActiveTasks  ,
                        UInt32& nrOfDormantTasks ,
                        UInt32& nrOfFreeTaskObjs ) const;

    /**
     *  Requests all threads to stop in all thread pools and optionally waits for them to finish up to the specified timeout
     *  Note that if you do not specify to no longer accept new work the threadpool will continue to accept new work potentially
     *  and as such the 'stop' would only apply to the threads known at the time of the beginning of the call
     *  Note that you cannot perform a waitOnStop if the calling thread is one of the threads being stopped, that is disalllowed to prevent deadlocks
     *  Returns false if a timeout occured
     */
    bool RequestAllThreadsToStop( bool waitOnStop, bool acceptNewWork, Int32 timeoutInMsPerThread );

    void GetAllThreadPoolNames( CORE::CString::StringSet& poolNames ) const;

    virtual const CString& GetClassTypeName( void ) const  GUCEF_VIRTUAL_OVERRIDE;

    CTaskConsumerPtr CreateTaskConsumer( const CString& taskType );

    /**
     *  Obtains a coherent snapshot of task manager information in a single lock protected call
     */
    bool GetInfo( CTaskManagerInfo& info ) const;

    /**
     *  Obtains a coherent snapshot of task information in a single lock protected call
     */
    bool GetTaskInfo( UInt32 taskId                                                          , 
                      CTaskInfo& info                                                        , 
                      CString& threadPoolName                                                ,
                      bool obtainTaskDataCopyIfPossible                                      ,
                      CDataNodeSerializableSettings* taskDataSerializerSettings = GUCEF_NULL ) const;

    /**
     *  Obtains a coherent snapshot of all task information in a single lock protected call
     */
    bool GetAllTaskInfo( TTaskInfoMap& info                                                     ,
                         bool obtainTaskDataCopyIfPossible                                      ,
                         CDataNodeSerializableSettings* taskDataSerializerSettings = GUCEF_NULL ) const;

    /**
     *  Obtains a coherent snapshot of thread pool information in a single lock protected call
     */
    bool GetThreadPoolInfo( const CString& poolName, CThreadPoolInfo& info ) const;

    /**
     *  Obtains a coherent snapshot of all threadpool information in a single lock protected call
     */
    bool GetAllThreadPoolInfo( TThreadPoolInfoMap& info ) const;

    /**
     *  Obtains a coherent snapshot of thread information in a single lock protected call
     */
    bool GetThreadInfo( TSystemThreadId threadId         , 
                        CThreadInfo& info       ,
                        CString& threadPoolName ) const;

    /**
     *  Obtains a coherent snapshot of all thread information in a single lock protected call
     */
    bool GetAllThreadInfo( TThreadInfoMap& info ) const;

    /**
     *  The counters of every pool (CThreadPoolCounters), without a walk over tasks: read lock of the task manager only
     */
    bool GetPoolCounters( TThreadPoolCounterMap& counters ) const;

    /**
     *  The jobs of every job scheduler as the overview shows them next to the pools and tasks, including which run on
     *  the main thread. Taken per scheduler (CJobScheduler::GetScheduledJobInfo()) without the task manager lock held
     */
    bool GetAllScheduledJobInfo( TScheduledJobInfoVector& info ) const;

    /**
     *  Obtains a snapshot in time of which task which what id is being processed by a thread with the given thread id
     *  Note that since this is information that can change at any time this is for informational/debugging (display?) purposes only
     *
     *  @param taskId set to 0 by default/failure and set to the relevant task id on success
     */
    bool GetTaskIdForThreadId( const TSystemThreadId threadId ,
                               UInt32& taskId        ) const;

    /**
     *  Obtains a snapshot in time of which thread with a given thread id is processing a task with the given task id, if any
     *  Note that since this is information that can change at any time this is for informational/debugging (display?) purposes only
     *
     *  @param threadId set to 0 by default/failure and set to the relevant thread id on success 
     */
    bool GetThreadIdForTaskId( const UInt32 taskId ,
                               TSystemThreadId& threadId    ) const;

    /**
     *  If the task with the given id was provided with any 'work' data and said data is serializable this can be used to 
     *  obtain a copy of said data
     */
    bool GetSerializedTaskDataCopy( const UInt32 taskId                                     ,
                                    CDataNode& domNode                                      ,
                                    const CDataNodeSerializableSettings& serializerSettings ) const;

    /**
     *  Gracefully shuts everything down and unregisters all that was registered
     */    
    void Shutdown( void );

    void SetTaskIdRecycleCheckThreshold( UInt32 threshold );

    UInt32 GetTaskIdRecycleCheckThreshold( void ) const;

    /**
     *  Whether a task delegator can end its wait between cycles on a pulse request of another thread, which takes a
     *  working MT::CSemaphore. Probed once per process, at the first call. When the semaphore does not work a warning
     *  is logged once and the delegators wait between their cycles with a plain delay: they take pulse requests of
     *  other threads at their next cycle, within their minimal cycle delta.
     */
    static bool IsTaskDelegatorWakeUpAvailable( void );
    
    protected:

    virtual void OnPumpedNotify( CNotifier* notifier           ,
                                 const CEvent& eventid         ,
                                 CICloneable* eventdata = GUCEF_NULL ) GUCEF_VIRTUAL_OVERRIDE;

    void OnThreadPoolThreadStarted( CNotifier* notifier    ,
                                    const CEvent& eventId  ,
                                    CICloneable* eventData );

    void OnThreadPoolThreadKilled( CNotifier* notifier    ,
                                   const CEvent& eventId  ,
                                   CICloneable* eventData );

    void OnThreadPoolThreadFinished( CNotifier* notifier    ,
                                     const CEvent& eventId  ,
                                     CICloneable* eventData );

    void OnThreadPoolDestruction( CNotifier* notifier    ,
                                  const CEvent& eventId  ,
                                  CICloneable* eventData );

    void OnAppShutdown( CORE::CNotifier* notifier    ,
                        const CORE::CEvent& eventId  ,
                        CORE::CICloneable* eventData );
    
    private:
    friend class CThreadPool;
    friend class CTask;

    bool TryGetGlobalTaskId( CTask::TTaskId& taskId );

    void ReleaseGlobalTaskId( CTask::TTaskId& taskId );

    private:
    friend class CTaskDelegator;

    /**
     *  Lets go of a reference to a pool from a place where the pool cannot be destroyed: the last reference goes to
     *  DeferThreadPoolRelease(). Such places are a thread of the pool, which the destruction of the pool would join, and
     *  a task of the pool, which lives in the free list of the pool. threadPool is NULL afterwards
     */
    void ReleaseThreadPoolReference( ThreadPoolPtr& threadPool );

    /**
     *  Takes over the last reference to a pool that a thread or a task of that pool lets go of: destroyed there, the pool
     *  would join that very thread or destroy that very task. threadPool is NULL afterwards. The pool is destroyed by
     *  ReleaseDeferredThreadPools()
     */
    void DeferThreadPoolRelease( ThreadPoolPtr& threadPool );

    /**
     *  Lets go of the pools DeferThreadPoolRelease() took over, except those of which the calling thread is a thread.
     *  Called from UnregisterThreadPool() and UnregisterAllThreadPools(), without the locks of the pools
     */
    void ReleaseDeferredThreadPools( void );

    private:
    friend class CTaskManagerTestAccess;

    /**
     *  Test seam: what IsTaskDelegatorWakeUpAvailable() answers from now on, for the delegators made from then on:
     *  1 available, -1 not available (the fallback of a build whose semaphore does not work), 0 the outcome of the probe
     */
    static void OverrideTaskDelegatorWakeUpAvailability( Int32 availability );

    private:
    friend class CCoreGlobal;

    CTaskManager( void );

    virtual ~CTaskManager();

    private:

    void RemoveConsumer( CTaskConsumer* taskConsumer );

    void RegisterThreadPoolEventHandlers( CThreadPool* threadPool );

    void RegisterEventHandlers( void );

    /** Stops (outside the task manager lock) and unregisters every job scheduler: the first step of Shutdown() */
    void StopAndUnregisterAllJobSchedulers( void );

    /** The scheduler and job counts of the info classes, asked of the schedulers without the task manager lock */
    void AddScheduledJobCounts( CTaskManagerInfo* managerInfo, TThreadPoolInfoMap* poolInfo ) const;

    CTaskManager( const CTaskManager& src );            /**< not implemented */
    CTaskManager& operator=( const CTaskManager& src ); /**< not implemented */

    private:

    typedef GUCEF::map< CString, ThreadPoolPtr > ThreadPoolMap;
    typedef GUCEF::map< CString, JobSchedulerPtr > JobSchedulerMap;
    typedef CTAbstractFactory< CString, CTaskConsumer, MT::CMutex > TAbstractTaskConsumerFactory;
    typedef CTAbstractFactory< CString, CIDataNodeSerializableTaskData, MT::CMutex > TAbstractTaskDataFactory;
    typedef CTask::TTaskIdGenerator TTaskIdGenerator;
    typedef CTEventHandlerFunctor< CTaskManager > TEventCallback;

    struct SExternalThread
    {
        CString name;
        UInt32 registrations;
        GUCEF_SYSTEM_THREAD_ID_MEMBER( systemThreadId )    /**< MT::GetCurrentThreadSystemID() of the thread where it differs from the key */
        SExternalThread( void ) : name(), registrations( 0 ) GUCEF_SYSTEM_THREAD_ID_MEMBER_INIT( systemThreadId, 0 ) {}
    };
    typedef GUCEF::map< TThreadId, SExternalThread > TExternalThreadMap;     /**< by MT::GetCurrentThreadID() */

    /** The operating system's id of an external thread: the id its CThreadInfo shows, like ThreadID() for a pool thread */
    static TSystemThreadId GetExternalSystemThreadId( const TExternalThreadMap::value_type& thread );

    void MakeExternalThreadInfo( const TExternalThreadMap::value_type& thread, CThreadInfo& info ) const;
    void GetExternalThreadPoolInfo( CThreadPoolInfo& info ) const;

    TTaskIdGenerator::TNumericIDGeneratorTypedPtr m_taskIdGenerator;
    TAbstractTaskConsumerFactory m_consumerFactory;
    TAbstractTaskDataFactory m_taskDataFactory;
    ThreadPoolMap m_threadPools;
    JobSchedulerMap m_jobSchedulers;

    TExternalThreadMap m_externalThreads;
    UInt32 m_desiredGlobalNrOfThreads;
    Int32 m_activeGlobalNrOfThreads;
    MT::CMutex m_deferredPoolReleaseLock;           /**< leaf lock of m_deferredPoolReleases */
    ThreadPoolVector m_deferredPoolReleases;        /**< see DeferThreadPoolRelease() */
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace CORE */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_CORE_CTASKMANAGER_H ? */
