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

#ifndef GUCEF_CORE_CCOREGLOBAL_H
#include "gucefCORE_CCoreGlobal.h"
#define GUCEF_CORE_CCOREGLOBAL_H
#endif /* GUCEF_CORE_CCOREGLOBAL_H ? */

#ifndef GUCEF_CORE_CTASKMANAGER_H
#include "gucefCORE_CTaskManager.h"
#define GUCEF_CORE_CTASKMANAGER_H
#endif /* GUCEF_CORE_CTASKMANAGER_H ? */

#ifndef GUCEF_CORE_DVCPPOSWRAP_H
#include "DVCPPOSWRAP.h"
#define GUCEF_CORE_DVCPPOSWRAP_H
#endif /* GUCEF_CORE_DVCPPOSWRAP_H ? */

#include "gucefCORE_CTask.h"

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


CTask::CTask( TTaskStatus taskStatus )
    : CNotifier()
    , CTSharedObjCreator< CTask, MT::CMutex >( this )
    , m_taskData( GUCEF_NULL )
    , m_serializedTaskData()
    , m_taskType()
    , m_threadPool()
    , m_taskConsumer()
    , m_assumedOwnershipOfTaskData( false )
    , m_cancellationRequested( false )
    , m_taskId()
    , m_taskStatus( taskStatus )
    , m_taskStatusExtraInfo()
    , m_chainTasks()
    , m_queuedAtMs( 0 )
    , m_startedAtMs( 0 )
    , m_runLink()
    , m_scheduledJobId()
    , m_scheduledRunId( 0 )
    , m_lock()
{GUCEF_TRACE;

    // Obtain a globally unique task id
    // Essentially the 'handle' by which the task can be referenced
    if ( !CCoreGlobal::Instance()->GetTaskManager().TryGetGlobalTaskId( m_taskId ) )
    {
        // Set status to an error but only if the input was not already an error condition
        // in which case the task object is just a conveyance for error info
        if ( !IsTaskInErrorState() )
            m_taskStatus = CORE::TASKSTATUS_RESOURCE_LIMIT_REACHED;
    }

    m_serializedTaskData.SetNodeType( GUCEF_DATATYPE_UNKNOWN );
}

/*-------------------------------------------------------------------------*/

CTask::CTask( const CTask& src )
    : CNotifier( src )
    , CTSharedObjCreator< CTask, MT::CMutex >( src , this )
    , m_taskData( GUCEF_NULL )
    , m_serializedTaskData( src.m_serializedTaskData )
    , m_taskType( src.m_taskType )
    , m_threadPool( src.m_threadPool )
    , m_taskConsumer( src.m_taskConsumer )
    , m_assumedOwnershipOfTaskData( false )
    , m_cancellationRequested( false )
    , m_taskId()
    , m_taskStatus( src.m_taskStatus )
    , m_taskStatusExtraInfo( src.m_taskStatusExtraInfo )
    , m_chainTasks( src.m_chainTasks )
    , m_queuedAtMs( src.m_queuedAtMs.Load() )
    , m_startedAtMs( src.m_startedAtMs.Load() )
    , m_runLink( src.m_runLink )
    , m_scheduledJobId( src.m_scheduledJobId )
    , m_scheduledRunId( src.m_scheduledRunId )
    , m_lock()
{GUCEF_TRACE;

    SetTaskData( src.m_taskData, false );
}

/*-------------------------------------------------------------------------*/

#ifdef GUCEF_RVALUE_REFERENCES_SUPPORTED

CTask::CTask( CTask&& src ) GUCEF_NOEXCEPT
    : CNotifier( GUCEF_MOVE( src ) )
    , CTSharedObjCreator< CTask, MT::CMutex >( GUCEF_MOVE( src ), this )
    , m_taskData( src.m_taskData )
    , m_serializedTaskData( GUCEF_MOVE( src.m_serializedTaskData ) )
    , m_taskType( GUCEF_MOVE( src.m_taskType ) )
    , m_threadPool( GUCEF_MOVE( src.m_threadPool ) )
    , m_taskConsumer( GUCEF_MOVE( src.m_taskConsumer ) )
    , m_assumedOwnershipOfTaskData( src.m_assumedOwnershipOfTaskData )
    , m_cancellationRequested( src.m_cancellationRequested )
    , m_taskId( GUCEF_MOVE( src.m_taskId ) )
    , m_taskStatus( src.m_taskStatus )
    , m_taskStatusExtraInfo( GUCEF_MOVE( src.m_taskStatusExtraInfo ) )
    , m_chainTasks( GUCEF_MOVE( src.m_chainTasks ) )
    , m_queuedAtMs( src.m_queuedAtMs.Load() )
    , m_startedAtMs( src.m_startedAtMs.Load() )
    , m_runLink( src.m_runLink )
    , m_scheduledJobId( GUCEF_MOVE( src.m_scheduledJobId ) )
    , m_scheduledRunId( src.m_scheduledRunId )
    , m_lock( GUCEF_MOVE( src.m_lock ) )
{GUCEF_TRACE;

    // Leave the source in a valid state
    src.m_taskData = GUCEF_NULL;
    src.m_assumedOwnershipOfTaskData = false;
}
#endif

/*-------------------------------------------------------------------------*/

CTask::~CTask()
{GUCEF_TRACE;

    ClearUseState();
}

/*-------------------------------------------------------------------------*/

void
CTask::SetTaskConsumer( CTaskConsumerPtr taskConsumer )
{GUCEF_TRACE;

    // shared pointers have their own assignment locks so copying them is thread safe
    // no need for extra locks here

    m_taskConsumer = taskConsumer;
}

/*-------------------------------------------------------------------------*/

CTaskConsumerPtr
CTask::GetTaskConsumer( void ) const
{GUCEF_TRACE;

    // shared pointers have their own assignment locks so copying them is thread safe
    // no need for extra locks here

    return m_taskConsumer;
}

/*-------------------------------------------------------------------------*/

const CString&
CTask::GetTaskType( void ) const
{GUCEF_TRACE;

    // for performance this is designed to be immutable after construction so no lock needed
    // obviously the task object itself needs to remain alive for this to be valid

    return m_taskType;
}

/*-------------------------------------------------------------------------*/

void
CTask::SetTaskData( CICloneable* taskData, bool assumeOwnershipOfTaskData )
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_lock );

    // First clean up what we had before
    if ( GUCEF_NULL != m_taskData && m_assumedOwnershipOfTaskData )
    {
        GUCEF_DELETE m_taskData;
        m_taskData = GUCEF_NULL;
        m_assumedOwnershipOfTaskData = false;
    }

    if ( !assumeOwnershipOfTaskData && GUCEF_NULL != taskData )
    {
        // We keep a copy of data we do not get to own, and that copy is ours to delete
        m_taskData = taskData->Clone();
        m_assumedOwnershipOfTaskData = GUCEF_NULL != m_taskData;
    }
    else
    {
        m_taskData = taskData;
        m_assumedOwnershipOfTaskData = assumeOwnershipOfTaskData;
    }
}

/*-------------------------------------------------------------------------*/

CICloneable*
CTask::GetTaskData( void ) const
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_lock );
    return m_taskData;
}

/*-------------------------------------------------------------------------*/

bool
CTask::HasTaskData( void ) const
{GUCEF_TRACE;

    return GUCEF_NULL != m_taskData;
}

/*-------------------------------------------------------------------------*/

CTask::TIntegerTypeUsedForTaskId
CTask::GetTaskId( void ) const
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_lock );
    return m_taskId;
}

/*-------------------------------------------------------------------------*/

bool
CTask::HadAssumedOwnershipOfTaskData( void ) const
{GUCEF_TRACE;

    return m_assumedOwnershipOfTaskData;
}

/*-------------------------------------------------------------------------*/

bool
CTask::IsTaskPartOfAChain( void ) const
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_lock );
    return !m_chainTasks.empty();
}

/*-------------------------------------------------------------------------*/

bool
CTask::IsLastTaskInAChain( void ) const
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_lock );

    if ( !m_chainTasks.empty() )
    {
        return m_taskId == m_chainTasks.back();
    }
    else
    {
        return true;
    }
}

/*-------------------------------------------------------------------------*/

bool
CTask::GetAllTasksInChain( TTaskPtrVector& tasks ) const
{GUCEF_TRACE;

    tasks.clear();

    TTaskIdVector chainTaskIds;
    TIntegerTypeUsedForTaskId ownTaskId = 0;
    GetChainTaskIds( chainTaskIds, ownTaskId );

    // first check if this is even a chained task
    // if not we can just return ourselves
    if ( chainTaskIds.empty() )
    {
        tasks.push_back( CreateBasicSharedPtr() );
        return true;
    }
    else
    {
        bool totalSuccess = true;
        tasks.reserve( chainTaskIds.size() );

        CThreadPoolPtr threadPool = GetThreadPool();  
        for ( UInt32 i=0; i<chainTaskIds.size(); ++i )
        {
            CTaskPtr task = threadPool.IsNULL() ? CTaskPtr() : threadPool->GetTaskObjById( chainTaskIds[ i ] );
            if ( !task.IsNULL() )
            {
                tasks.push_back( task );
            }
            else
            {
                totalSuccess = false;
                GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "Task:GetAllTasksInChain: Failed to resolve chain task obj from id " + ToString( chainTaskIds[i] ) + " in chain for task with id " + ToString( ownTaskId ) );
            }
        }
        return totalSuccess;
    }
}

/*-------------------------------------------------------------------------*/

bool
CTask::GetAllTasksInChain( TTaskPtrSet& taskSet ) const
{GUCEF_TRACE;

    TTaskPtrVector tasks;
    bool success = GetAllTasksInChain( tasks );
    for ( UInt32 i=0; i<tasks.size(); ++i )
    {
        taskSet.insert( tasks[ i ] );
    }
    return success;
}

/*-------------------------------------------------------------------------*/

bool
CTask::GetAllUpcomingTasksInChain( TTaskPtrSet& taskSet ) const
{GUCEF_TRACE;

    taskSet.clear();

    TTaskIdVector chainTaskIds;
    TIntegerTypeUsedForTaskId ownTaskId = 0;
    GetChainTaskIds( chainTaskIds, ownTaskId );

    // first check if this is even a chained task
    // if not we can just return ourselves
    if ( chainTaskIds.empty() )
    {
        // no chain, so no upcoming tasks
        return true;
    }
    else
    {
        bool totalSuccess = true;

        CThreadPoolPtr threadPool = GetThreadPool();  
        for ( UInt32 i=0; i<chainTaskIds.size(); ++i )
        {
            if ( ownTaskId == chainTaskIds[ i ] )
            {
                for ( UInt32 n=i+1; n<chainTaskIds.size(); ++n )
                {
                    CTaskPtr task = threadPool.IsNULL() ? CTaskPtr() : threadPool->GetTaskObjById( chainTaskIds[ n ] );
                    if ( !task.IsNULL() )
                    {
                        taskSet.insert( task );
                    }
                    else
                    {
                        totalSuccess = false;
                        GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "Task:GetAllUpcomingTasksInChain: Failed to resolve chain task obj from id " + ToString( chainTaskIds[ n ] ) + " in chain for task with id " + ToString( ownTaskId ) );
                    }
                }
                break;
            }
        }
        return totalSuccess;
    }
}

/*-------------------------------------------------------------------------*/

void
CTask::SetTaskStatus( TTaskStatus newStatus )
{GUCEF_TRACE;

    {
        MT::CScopeMutex lock( m_lock );
        m_taskStatus = newStatus;
    }

    PassTaskStatusToNextTask( newStatus );
}

/*-------------------------------------------------------------------------*/

bool
CTask::SetTaskStatusIfNotEnded( TTaskStatus newStatus )
{GUCEF_TRACE;

    {
        MT::CScopeMutex lock( m_lock );
        if ( TaskStatusIsAnEndState( m_taskStatus ) )
            return false;
        m_taskStatus = newStatus;
    }

    PassTaskStatusToNextTask( newStatus );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CTask::ReplaceTaskStatus( TTaskStatus expectedStatus, TTaskStatus newStatus )
{GUCEF_TRACE;

    {
        MT::CScopeMutex lock( m_lock );
        if ( expectedStatus != m_taskStatus )
            return false;
        m_taskStatus = newStatus;
    }

    PassTaskStatusToNextTask( newStatus );
    return true;
}

/*-------------------------------------------------------------------------*/

void
CTask::PassTaskStatusToNextTask( TTaskStatus newStatus )
{GUCEF_TRACE;

    CTaskPtr nextTask = GetNextTask();
    if ( !nextTask.IsNULL() )
    {
        // Propagate the status change to the next task in the chain
        // Downstream chain states are really just for informational purposes
        // However we want them to have a chain-like feel when viewed in any sort of task manager
        // A task that ended (cancelled before its turn) stays ended
        switch ( newStatus )
        {
            case CORE::TASKSTATUS_SETUP:
            {
                if ( !nextTask->IsTaskInErrorState() )
                    nextTask->SetTaskStatusIfNotEnded( newStatus );
                break;
            }
            case CORE::TASKSTATUS_STARTUP:
            case CORE::TASKSTATUS_RUNNING:
            {
                if ( !nextTask->IsTaskInErrorState() )
                    nextTask->SetTaskStatusIfNotEnded( CORE::TASKSTATUS_QUEUED );
                break;
            }
            case CORE::TASKSTATUS_STOPPED:
            case CORE::TASKSTATUS_KILLED:
            case CORE::TASKSTATUS_CANCELLED:
            {
                if ( !nextTask->IsTaskInErrorState() )
                    nextTask->SetTaskStatusIfNotEnded( newStatus );
                break;
            }
            default:
            {
                // by default don't propagate the status
                break;
            }
        }        
    }
}

/*-------------------------------------------------------------------------*/

TTaskStatus
CTask::GetTaskStatus( void ) const
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_lock );
    return m_taskStatus;
}

/*-------------------------------------------------------------------------*/

CString
CTask::GetTaskStatusString( void ) const
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_lock );    
    return TaskStatusToTaskStatusString( m_taskStatus );
}

/*-------------------------------------------------------------------------*/

void
CTask::SetTaskStatusExtraInfo( const CString& extraInfo )
{GUCEF_TRACE;
                                
    MT::CScopeMutex lock( m_lock );
    m_taskStatusExtraInfo = extraInfo;
}

/*-------------------------------------------------------------------------*/

CString
CTask::GetTaskStatusExtraInfo( void ) const
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_lock );
    return m_taskStatusExtraInfo;
}

/*-------------------------------------------------------------------------*/

TSystemThreadId
CTask::GetThreadId( void ) const
{GUCEF_TRACE;

    // shared pointers have their own assignment locks so copying them is thread safe
    // no need for extra locks here

    CTaskConsumerPtr taskConsumer = m_taskConsumer;
    if ( !taskConsumer.IsNULL() )
    {
        return taskConsumer->GetDelegatorThreadId();
    }
    return 0;
}

/*-------------------------------------------------------------------------*/

CTask::TTaskDelegatorBasicPtr
CTask::GetDelegator( void ) const
{GUCEF_TRACE;

    // shared pointers have their own assignment locks so copying them is thread safe
    // no need for extra locks here

    CTaskConsumerPtr taskConsumer = m_taskConsumer;
    if ( !taskConsumer.IsNULL() )
    {
        return taskConsumer->GetTaskDelegator();
    }
    return TTaskDelegatorBasicPtr();
}

/*-------------------------------------------------------------------------*/

bool
CTask::Init( const CString& taskType         ,
             CTaskConsumerPtr taskConsumer   ,
             CICloneable* taskData           ,
             bool assumedOwnershipOfTaskData ,
             CDataNode* serializedTaskData   ,
             TTaskStatus taskStatus          ,
             ThreadPoolPtr threadPool        )
{GUCEF_TRACE;

    // Sanity check
    if ( taskType.IsNULLOrEmpty() )
    {
        return false;
    }

    MT::CScopeMutex lock( m_lock );

    m_taskType = taskType;
    m_taskConsumer = taskConsumer;
    SetTaskData( taskData, assumedOwnershipOfTaskData );
    m_taskStatus = taskStatus;
    m_cancellationRequested = false;
    m_threadPool = threadPool; 

    if ( GUCEF_NULL != serializedTaskData )
    {
        // create a deep copy of the DOM tree
        m_serializedTaskData.Clear();
        m_serializedTaskData = *serializedTaskData;
    }

    return true;
}

/*-------------------------------------------------------------------------*/

void
CTask::Clear( void )
{GUCEF_TRACE;

    ClearUseState();

    // Nobody who observed the previous use gets to see the next one
    UnsubscribeAllFromNotifier();

    // The next use is a different task and gets its own id, as a newly constructed task would: ids are handles,
    // something holding on to the id of the previous use must not reach the next one
    // The new id is obtained before the old one is released so it cannot be the same one
    MT::CScopeMutex lock( m_lock );
    TTaskId newTaskId;
    if ( CCoreGlobal::Instance()->GetTaskManager().TryGetGlobalTaskId( newTaskId ) )
    {
        {
            TTaskId previousTaskId( m_taskId );     // takes over the previous id, releasing it at the end of this scope
        }
        m_taskId = newTaskId;
    }
    else
    {
        m_taskStatus = CORE::TASKSTATUS_RESOURCE_LIMIT_REACHED;
    }
}

/*-------------------------------------------------------------------------*/

void
CTask::ClearUseState( void )
{GUCEF_TRACE;

    // The consumer, the pool and the run link of this use are let go of after the task lock: the last reference destroys
    // the object, and that takes locks which come before the task lock (the pool lock, the notification locks of the
    // observers of a consumer)
    CThreadPoolPtr threadPool;
    CTaskConsumerPtr taskConsumer;
    CJobSchedulerRunLinkPtr runLink;

    {
        MT::CScopeMutex lock( m_lock );

        taskConsumer = m_taskConsumer;
        threadPool = m_threadPool;
        runLink = m_runLink;

        SetTaskData( GUCEF_NULL, false );
        m_taskStatus = CORE::TASKSTATUS_UNDEFINED;
        m_cancellationRequested = false;
        m_taskStatusExtraInfo.Clear();
        m_serializedTaskData.Clear();
        m_serializedTaskData.SetNodeType( GUCEF_DATATYPE_UNKNOWN );
        m_chainTasks.clear();
        m_taskType.Clear();
        m_taskConsumer.Unlink();
        m_threadPool.Unlink();
        m_queuedAtMs.Store( 0, MT::MEMORDER_RELAXED );
        m_startedAtMs.Store( 0, MT::MEMORDER_RELAXED );
        m_runLink.Unlink();
        m_scheduledJobId.Clear();
        m_scheduledRunId = 0;
    }

    // The consumer and the run link go while the pool reference is still held: a consumer can refer to the pool too
    runLink.Unlink();
    taskConsumer.Unlink();

    // A task of a pool lives in the free list of that pool, and it is reset or destroyed by that free list
    // (CThreadPool::m_allTaskObjs): guard against deleting the pool while this task is unwinding its reference
    // (CThreadPool::DestroyObject() defers deletion to the task manager when HasActiveTaskClear() is true)
    if ( !threadPool.IsNULL() )
    {
        CThreadPool* rawPool = threadPool.GetPointerAlways();
        rawPool->BeginTaskClear();
        threadPool.Unlink();
        rawPool->EndTaskClear();
    }
}

/*-------------------------------------------------------------------------*/

void
CTask::SetQueuedAtMs( UInt64 queuedAtMs )
{GUCEF_TRACE;

    m_queuedAtMs.Store( queuedAtMs, MT::MEMORDER_RELAXED );
}

/*-------------------------------------------------------------------------*/

UInt64
CTask::GetQueuedAtMs( void ) const
{GUCEF_TRACE;

    return m_queuedAtMs.Load( MT::MEMORDER_RELAXED );
}

/*-------------------------------------------------------------------------*/

void
CTask::SetStartedAtMs( UInt64 startedAtMs )
{GUCEF_TRACE;

    m_startedAtMs.Store( startedAtMs, MT::MEMORDER_RELAXED );
}

/*-------------------------------------------------------------------------*/

UInt64
CTask::GetStartedAtMs( void ) const
{GUCEF_TRACE;

    return m_startedAtMs.Load( MT::MEMORDER_RELAXED );
}

/*-------------------------------------------------------------------------*/

void
CTask::SetScheduledRun( const CJobSchedulerRunLinkPtr& runLink, const CString& jobId, UInt64 runId )
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_lock );
    m_runLink = runLink;
    m_scheduledJobId = jobId;
    m_scheduledRunId = runId;
}

/*-------------------------------------------------------------------------*/

bool
CTask::GetScheduledRun( CJobSchedulerRunLinkPtr& runLink, CString& jobId, UInt64& runId ) const
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_lock );
    runLink = m_runLink;
    jobId = m_scheduledJobId;
    runId = m_scheduledRunId;
    return !m_runLink.IsNULL();
}

/*-------------------------------------------------------------------------*/

bool
CTask::IsScheduledRun( void ) const
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_lock );
    return !m_runLink.IsNULL();
}
                                                                                                                                                                                                                                     
/*-------------------------------------------------------------------------*/

bool
CTask::GetSerializedTaskDataCopy( CDataNode& domNode                                      ,
                                  const CDataNodeSerializableSettings& serializerSettings ) const
{GUCEF_TRACE;

    CString taskType;
    {
        MT::CScopeMutex lock( m_lock );

        if ( m_serializedTaskData.GetNodeType() != GUCEF_DATATYPE_UNKNOWN )
        {
            // Deep copy the original task data dom
            domNode = m_serializedTaskData;
            return true;
        }
        if ( GUCEF_NULL == m_taskData )
            return false;
        taskType = m_taskType;
    }

    // It is also possible that while we were handed the instantiated data object instead of a serialized payload
    // that the data object is in fact serializable.
    // The task manager is asked without the task lock: the task manager holds its own lock while it asks the pools
    // about their tasks, which take the task lock (the lock order is task manager lock, pool lock, task lock)
    if ( !CCoreGlobal::Instance()->GetTaskManager().IsCustomTaskDataForTaskTypeSerializable( taskType ) )
        return false;

    MT::CScopeMutex lock( m_lock );
    if ( GUCEF_NULL != m_taskData )
    {
        const CIDataNodeSerializable* serializableTaskData = static_cast< const CIDataNodeSerializable* >( m_taskData );
        if ( serializableTaskData->Serialize( domNode, serializerSettings ) )
        {
            return true;
        }
    }

    return false;
}

/*-------------------------------------------------------------------------*/

bool
CTask::IsTaskInEndState( void ) const
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_lock );
    return TaskStatusIsAnEndState( m_taskStatus );
}

/*-------------------------------------------------------------------------*/

bool
CTask::IsTaskInErrorState( void ) const
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_lock );
    return TaskStatusIsAnError( m_taskStatus );
}

/*-------------------------------------------------------------------------*/

MT::TLockStatus
CTask::WaitForTaskToFinish( Int32 timeoutInMs ) const
{GUCEF_TRACE;

    UInt64 startTicks = MT::PrecisionTickCount();
    while ( !IsTaskInEndState() )
    {
        // Windows has ended the other threads of a process that is exiting: a task that ran on one never gets to an end state
        if ( IsProcessExiting() )
            return MT::LOCKSTATUS_OPERATION_FAILED;

        MT::PrecisionDelay( 10 );

        UInt64 ticksNow = MT::PrecisionTickCount();
        if ( timeoutInMs > 0 )
            if ( MT::PrecisionTimerTicksToMs( ticksNow - startTicks ) >= timeoutInMs )
                return MT::LOCKSTATUS_WAIT_TIMEOUT;
    }
    return MT::LOCKSTATUS_OPERATION_SUCCESS;
}

/*-------------------------------------------------------------------------*/

CTaskPtr
CTask::GetFirstTaskInChain( void ) const
{GUCEF_TRACE;

    TTaskIdVector chainTaskIds;
    TIntegerTypeUsedForTaskId ownTaskId = 0;
    GetChainTaskIds( chainTaskIds, ownTaskId );

    if ( !chainTaskIds.empty() )
    {
        CThreadPoolPtr threadPool = GetThreadPool();
        if ( !threadPool.IsNULL() )
        {
            TIntegerTypeUsedForTaskId firstTaskId = chainTaskIds.front();
            if ( ownTaskId != firstTaskId )
            {
                CTaskPtr task = threadPool->GetTaskObjById( firstTaskId );
                return task;
            }

            // This task is the first in the chain
            return CreateSharedPtr();
        }
        return CTaskPtr();
    }

    // this task is alone in its chain hence always the first
    return CreateSharedPtr();
}

/*-------------------------------------------------------------------------*/

CTaskPtr
CTask::GetLastTaskInChain( void ) const
{GUCEF_TRACE;

    TTaskIdVector chainTaskIds;
    TIntegerTypeUsedForTaskId ownTaskId = 0;
    GetChainTaskIds( chainTaskIds, ownTaskId );

    if ( !chainTaskIds.empty() )
    {
        CThreadPoolPtr threadPool = GetThreadPool();
        if ( !threadPool.IsNULL() )
        {
            TIntegerTypeUsedForTaskId lastTaskId = chainTaskIds.back();
            if ( ownTaskId != lastTaskId )
            {
                CTaskPtr task = threadPool->GetTaskObjById( lastTaskId );
                return task;
            }

            // This task is the last in the chain
            return CreateSharedPtr();
        }
        return CTaskPtr();
    }

    // this task is alone in its chain hence always the last
    return CreateSharedPtr();
}

/*-------------------------------------------------------------------------*/

CTaskPtr
CTask::GetFirstErrorStateTask( void ) const
{GUCEF_TRACE;

    // shared pointers have their own assignment locks so copying them is thread safe
    // no need for extra locks here

    CTaskPtr task = GetFirstTaskInChain();
    if ( task.IsNULL() )
        return CTask::CreateSharedObjWithParam( CORE::TASKSTATUS_RESOURCE_NOT_AVAILABLE );

    while ( !task->IsTaskInErrorState() )
    {
        CTaskPtr nextTask = task->GetNextTask();
        if ( !nextTask.IsNULL() )
            task = nextTask;
        else
            return task;
    }
    return task;
}

/*-------------------------------------------------------------------------*/

bool
CTask::UpdateTaskChainIds( const TTaskIdVector& taskIds )
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_lock );
    m_chainTasks = taskIds;
    return true;
}

/*-------------------------------------------------------------------------*/

void
CTask::GetChainTaskIds( TTaskIdVector& chainTaskIds, TIntegerTypeUsedForTaskId& ownTaskId ) const
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_lock );
    chainTaskIds = m_chainTasks;
    ownTaskId = m_taskId;
}

/*-------------------------------------------------------------------------*/

bool
CTask::ValidateTaskChainIdSequence( const TTaskIdVector& taskIds )
{GUCEF_TRACE;

    // Validate that all task ids only exist a single time in the chain
    // this is to prevent loops and duplicate tasks in a chain
    for ( UInt32 i=0; i<taskIds.size(); ++i )
    {
        for ( UInt32 n=i+1; n<taskIds.size(); ++n )
        {
            if ( taskIds[ i ] == taskIds[ n ] )
            {
                // duplicate found
                GUCEF_DEBUG_LOG( LOGLEVEL_NORMAL, "Task:ValidateTaskChainIdSequence: Illegal attempt to create a task chain with duplicate task id " +
                    ToString( taskIds[ i ] ) );
                return false;
            }
        }
    }

    return true;
}

/*-------------------------------------------------------------------------*/

CTaskPtr
CTask::GetNextTask( void ) const
{GUCEF_TRACE;

    TTaskIdVector chainTaskIds;
    TIntegerTypeUsedForTaskId ownTaskId = 0;
    GetChainTaskIds( chainTaskIds, ownTaskId );

    if ( !chainTaskIds.empty() )
    {
        CThreadPoolPtr threadPool = GetThreadPool();
        if ( !threadPool.IsNULL() )
        {
            for ( UInt32 i=0; i<chainTaskIds.size(); ++i )
            {
                if ( ownTaskId == chainTaskIds[ i ] )
                {
                    if ( i+1 < chainTaskIds.size() )
                    {
                        CTaskPtr nextTask = threadPool->GetTaskObjById( chainTaskIds[ i+1 ] );
                        return nextTask;
                    }
                    else
                    {
                        // this is already the last task in the chain
                        return CTaskPtr();
                    }
                    break;
                }
            }
        }
    }
    return CTaskPtr();
}

/*-------------------------------------------------------------------------*/

CTaskPtr
CTask::GetPriorTask( void ) const
{GUCEF_TRACE;

    TTaskIdVector chainTaskIds;
    TIntegerTypeUsedForTaskId ownTaskId = 0;
    GetChainTaskIds( chainTaskIds, ownTaskId );

    if ( !chainTaskIds.empty() )
    {
        CThreadPoolPtr threadPool = GetThreadPool();
        if ( !threadPool.IsNULL() )
        {
            for ( UInt32 i=0; i<chainTaskIds.size(); ++i )
            {
                if ( ownTaskId == chainTaskIds[ i ] )
                {
                    if ( i > 0 )
                    {
                        CTaskPtr priorTask = threadPool->GetTaskObjById( chainTaskIds[ i-1 ] );
                        return priorTask;
                    }
                    else
                    {
                        // this is already the first task in the chain
                        return CTaskPtr();
                    }
                    break;
                }
            }
        }
    }
    return CTaskPtr();
}

/*-------------------------------------------------------------------------*/

CThreadPoolPtr
CTask::GetThreadPool( void ) const
{GUCEF_TRACE;

    // shared pointers have their own assignment locks so copying them is thread safe
    // no need for extra locks here

    ThreadPoolPtr pool = m_threadPool;
    if ( !pool.IsNULL() )
    {
        return pool;
    }

    CTaskConsumerPtr taskConsumer = m_taskConsumer;
    if ( !taskConsumer.IsNULL() )
    {
        return taskConsumer->GetThreadPool();
    }

    return CThreadPoolPtr();
}

/*-------------------------------------------------------------------------*/

void
CTask::SetCancellationRequested( bool cancellationRequested )
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_lock );
    m_cancellationRequested = cancellationRequested;
}

/*-------------------------------------------------------------------------*/

bool
CTask::IsCancellationRequested( void ) const
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_lock );
    return m_cancellationRequested;
}

/*-------------------------------------------------------------------------*/

bool
CTask::RequestCancellation( void ) const
{GUCEF_TRACE;

    // shared pointers have their own assignment locks so copying them is thread safe
    // no need for extra locks here

    TIntegerTypeUsedForTaskId taskId = GetTaskId();
    CThreadPoolPtr threadPool = GetThreadPool();
    if ( !threadPool.IsNULL() )
        return threadPool->RequestTaskCancellation( taskId, false, true );

    // A task that is not in a pool (the status carrier behind a CFutureResultSource) has nobody to forward
    // the request to, so record it. Whoever does the work polls IsCancellationRequested()
    if ( !IsTaskInEndState() )
    {
        const_cast< CTask* >( this )->SetCancellationRequested( true );
        return true;
    }
    return false;
}

/*-------------------------------------------------------------------------*/

bool
CTask::operator==( const CTask& other ) const
{GUCEF_TRACE;

    return m_taskId == other.m_taskId;
}

/*-------------------------------------------------------------------------*/

bool
CTask::operator!=( const CTask& other ) const
{GUCEF_TRACE;

    return m_taskId != other.m_taskId;
}

/*-------------------------------------------------------------------------*/

bool
CTask::operator<( const CTask& other ) const
{GUCEF_TRACE;

    return m_taskId < other.m_taskId;
}

/*-------------------------------------------------------------------------*/

const MT::CILockable* 
CTask::AsLockable( void ) const
{GUCEF_TRACE;

    return &m_lock;
}

/*-------------------------------------------------------------------------*/

MT::TLockStatus
CTask::Lock( UInt32 lockWaitTimeoutInMs ) const
{GUCEF_TRACE;

    return m_lock.Lock( lockWaitTimeoutInMs );
}

/*-------------------------------------------------------------------------*/

MT::TLockStatus
CTask::Unlock( void ) const
{GUCEF_TRACE;

    return m_lock.Unlock();
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace CORE */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
