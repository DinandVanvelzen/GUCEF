/*
 *  gucefCORE_TestApp: GUCEF test application for the CORE module
 *  Copyright (C) 2002 - 2007.  Dinand Vanvelzen
 *
 *  This library is free software; you can redistribute it and/or
 *  modify it under the terms of the GNU Lesser General Public
 *  License as published by the Free Software Foundation; either
 *  version 2.1 of the License, or (at your option) any later version.
 *
 *  This library is distributed in the hope that it will be useful,
 *  but WITHOUT ANY WARRANTY; without even the implied warranty of
 *  MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the GNU
 *  Lesser General Public License for more details.
 *
 *  You should have received a copy of the GNU Lesser General Public
 *  License along with this library; if not, write to the Free Software
 *  Foundation, Inc., 59 Temple Place, Suite 330, Boston, MA 02111-1307 USA 
 */

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CASYNC_H
#include "gucefCORE_CASync.h"
#define GUCEF_CORE_CASYNC_H
#endif /* GUCEF_CORE_CASYNC_H ? */

#ifndef GUCEF_CORE_CCOREGLOBAL_H
#include "gucefCORE_CCoreGlobal.h"
#define GUCEF_CORE_CCOREGLOBAL_H
#endif /* GUCEF_CORE_CCOREGLOBAL_H ? */

#ifndef GUCEF_CORE_CTASKMANAGER_H
#include "gucefCORE_CTaskManager.h"
#define GUCEF_CORE_CTASKMANAGER_H
#endif /* GUCEF_CORE_CTASKMANAGER_H ? */

#ifndef GUCEF_CORE_CTASKCONSUMER_H
#include "gucefCORE_CTaskConsumer.h"
#define GUCEF_CORE_CTASKCONSUMER_H
#endif /* GUCEF_CORE_CTASKCONSUMER_H ? */

#ifndef GUCEF_CORE_CTFACTORY_H
#include "CTFactory.h"
#define GUCEF_CORE_CTFACTORY_H
#endif /* GUCEF_CORE_CTFACTORY_H ? */

#ifndef GUCEF_MT_CSCOPEMUTEX_H
#include "gucefMT_CScopeMutex.h"
#define GUCEF_MT_CSCOPEMUTEX_H
#endif /* GUCEF_MT_CSCOPEMUTEX_H ? */

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_TEST_FRAMEWORK_H
#include "gucef_test_framework.h"
#define GUCEF_TEST_FRAMEWORK_H
#endif /* GUCEF_TEST_FRAMEWORK_H ? */

#ifndef GUCEF_CORE_CTHREADPOOL_H
#include "gucefCORE_CThreadPool.h"
#define GUCEF_CORE_CTHREADPOOL_H
#endif /* GUCEF_CORE_CTTHREADPOOL_H ? */

#ifndef GUCEF_MT_CACTIVEOBJECT_H
#include "gucefMT_CActiveObject.h"
#define GUCEF_MT_CACTIVEOBJECT_H
#endif /* GUCEF_MT_CACTIVEOBJECT_H ? */

#ifndef GUCEF_MT_DVMTOSWRAP_H
#include "gucefMT_dvmtoswrap.h"
#define GUCEF_MT_DVMTOSWRAP_H
#endif /* GUCEF_MT_DVMTOSWRAP_H ? */

#ifndef GUCEF_CORE_CIDATANODESERIALIZABLETASKDATA_H
#include "gucefCORE_CIDataNodeSerializableTaskData.h"
#define GUCEF_CORE_CIDATANODESERIALIZABLETASKDATA_H
#endif /* GUCEF_CORE_CIDATANODESERIALIZABLETASKDATA_H ? */

#ifndef GUCEF_CORE_CPULSEGENERATOR_H
#include "gucefCORE_CPulseGenerator.h"
#define GUCEF_CORE_CPULSEGENERATOR_H
#endif /* GUCEF_CORE_CPULSEGENERATOR_H ? */

#include "TestThreadPoolLockStress.h"

#include <stdlib.h>
#include <stdio.h>
#ifndef _WIN32
#include <unistd.h>
#include <sys/stat.h>
#endif

using namespace GUCEF;

/*-------------------------------------------------------------------------//
//                                                                         //
//      MACROS                                                             //
//                                                                         //
//-------------------------------------------------------------------------*/

#define ERRORHERE       GUCEF_TESTFW_ERRORHERE
#define ASSERT_TRUE(t)  GUCEF_TESTFW_ASSERT_TRUE(t)
#define ASSERT_FALSE(t) GUCEF_TESTFW_ASSERT_FALSE(t)

/*-------------------------------------------------------------------------//
//                                                                         //
//      GLOBAL VARS                                                        //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  A thread that made no progress for this long is taken for deadlocked. It is below the default lock timeout
 *  (GUCEF_MT_DEFAULT_LOCK_TIMEOUT_IN_MS): a deadlock is reported before the lock waits time out and the threads carry on
 */
static const UInt32 StressStallTimeoutInMs = 30000;
static const UInt32 StressOverallTimeoutInMs = 600000;
static const UInt32 StressThreadCount = 14;
static const UInt32 StressRoleCount = 10;
static const UInt32 StressIterationsPerThread = 300;
static const UInt32 LockOrderRunTimeInMs = 4000;
static const UInt32 RetiredDelegatorRunTimeInMs = 4000;
static const UInt32 UnregisterIdleTimeoutInMs = 60000;

static MT::CMutex g_stressLock;
static UInt32 g_stressTasksRun = 0;

static MT::CTAtomic< UInt32 > g_stressLockTimeouts( 0 );        /**< lock waits that timed out in a stress thread: a deadlock that resolved itself through the timeout */
static MT::CTAtomic< UInt32 > g_chainBlockerRelease( 0 );       /**< 1 lets the blocking chain callback return */
static MT::CTAtomic< UInt32 > g_chainBlockerRunning( 0 );       /**< 1 while the blocking chain callback runs */

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/** task data which is serializable: the task info of a task carrying it asks the task manager whether it is, with the task lock held */
class CStressTaskData : public CORE::CIDataNodeSerializableTaskData
{
    public:

    static const CORE::CString TaskType;

    CStressTaskData( void ) : CORE::CIDataNodeSerializableTaskData() {}
    CStressTaskData( const CStressTaskData& src ) : CORE::CIDataNodeSerializableTaskData( src ) {}
    virtual ~CStressTaskData() GUCEF_VIRTUAL_OVERRIDE {}

    virtual const CORE::CString& GetTaskTypeName( void ) const GUCEF_VIRTUAL_OVERRIDE { return TaskType; }
    virtual const CORE::CString& GetThreadPoolName( void ) const GUCEF_VIRTUAL_OVERRIDE { return CORE::CString::Empty; }
    virtual bool GetOnlyUseExistingThreadPool( void ) const GUCEF_VIRTUAL_OVERRIDE { return false; }
    virtual bool GetTaskCanBeQueued( void ) const GUCEF_VIRTUAL_OVERRIDE { return true; }
    virtual UInt32 GetTaskId( void ) const GUCEF_VIRTUAL_OVERRIDE { return 0; }
    virtual CORE::CICloneable* Clone( void ) const GUCEF_VIRTUAL_OVERRIDE { return GUCEF_NEW CStressTaskData( *this ); }
    virtual const CORE::CString& GetClassTypeName( void ) const GUCEF_VIRTUAL_OVERRIDE { static const CORE::CString name = "CORETEST::CStressTaskData"; return name; }
    virtual const char* GetCloneableTypeName( void ) const GUCEF_VIRTUAL_OVERRIDE { return CloneableTypeName(); }
    static const char* CloneableTypeName( void ) { return "CORETEST::CStressTaskData"; }

    virtual bool Serialize( CORE::CDataNode& domRootNode, const CORE::CDataNodeSerializableSettings& settings ) const GUCEF_VIRTUAL_OVERRIDE
    {
        domRootNode.SetAttribute( "stress", true );
        return true;
    }

    virtual bool Deserialize( const CORE::CDataNode& domRootNode, const CORE::CDataNodeSerializableSettings& settings ) GUCEF_VIRTUAL_OVERRIDE
    {
        return true;
    }
};

const CORE::CString CStressTaskData::TaskType = "LockStressTask";

/*-------------------------------------------------------------------------*/

/** gives access to the tasks of a chain, which are protected in CASync */
class CStressChainAccess : public CORE::CASync
{
    public:

    CStressChainAccess( CORE::ThreadPoolPtr threadPool ) : CORE::CASync( threadPool ) {}
    ~CStressChainAccess() {}

    CORE::CTaskPtr GetFirstTaskPublic( void ) const { return GetFirstTask(); }
    CORE::CTaskPtr GetLastTaskPublic( void ) const { return GetLastTask(); }
};

static int StressChainCallback( void ) { return 1; }
static int StressChainStepCallback( CORE::CTaskPtr task ) { return 2; }

/** the first step of a chain that stays running until it is released, so that its task stays in use */
static int BlockingChainCallback( void )
{
    g_chainBlockerRunning.Store( 1 );
    while ( 0 == g_chainBlockerRelease.Load() )
        MT::PrecisionDelay( 1 );
    g_chainBlockerRunning.Store( 0 );
    return 1;
}

/*-------------------------------------------------------------------------*/

/** a task which stays around for a few cycles so that the pool has tasks in use and queued while it is queried */
class CStressTask : public CORE::CTaskConsumer
{
    public:

    static const CORE::CString TaskType;

    CStressTask( void ) : CORE::CTaskConsumer(), m_cycles( 0 ) {}
    virtual ~CStressTask() GUCEF_VIRTUAL_OVERRIDE {}

    virtual CORE::CString GetType( void ) const GUCEF_VIRTUAL_OVERRIDE { return TaskType; }
    virtual const CORE::CString& GetClassTypeName( void ) const GUCEF_VIRTUAL_OVERRIDE { return TaskType; }

    virtual bool OnTaskStart( CORE::CTaskPtr task ) GUCEF_VIRTUAL_OVERRIDE
    {
        m_cycles = 0;
        return true;
    }

    virtual bool OnTaskCycle( CORE::CTaskPtr task ) GUCEF_VIRTUAL_OVERRIDE
    {
        if ( ++m_cycles < 3 )
        {
            RequestTaskCycleDelayInMs( 1 );
            return false;
        }
        MT::CScopeMutex lock( g_stressLock );
        ++g_stressTasksRun;
        return true;
    }

    virtual void OnTaskEnded( CORE::CTaskPtr task, bool wasForced ) GUCEF_VIRTUAL_OVERRIDE
    {
        CORE::CTaskConsumer::OnTaskEnded( task, wasForced );
    }

    private:

    UInt32 m_cycles;
};

const CORE::CString CStressTask::TaskType = "LockStressTask";

/*-------------------------------------------------------------------------*/

/**
 *  A thread of a stress test which repeats an operation, a number of times or for a time. Its progress is counted so
 *  that a watchdog can tell a thread that is stuck from one that is slow. A lock wait that timed out is counted: it is
 *  a deadlock that the timeout resolved
 */
class CStressLoopThread : public MT::CActiveObject
{
    public:

    CStressLoopThread( UInt32 iterations, UInt32 runTimeInMs )
        : MT::CActiveObject()
        , m_iterations( 0 )
        , m_done( 0 )
        , m_maxIterations( iterations )
        , m_runTimeInMs( runTimeInMs )
        , m_startTicks( 0 )
    {GUCEF_TRACE;
    }

    virtual ~CStressLoopThread() {}

    bool IsDone( void ) const { return 0 != m_done.Load(); }

    UInt32 GetProgress( void ) const { return m_iterations.Load(); }

    virtual const MT::CILockable* AsLockable( void ) const GUCEF_VIRTUAL_OVERRIDE { return GUCEF_NULL; }

    protected:

    virtual void DoOperation( void ) = 0;

    UInt32 GetIterations( void ) const { return m_iterations.Load(); }

    virtual bool OnThreadStart( void* taskdata ) GUCEF_VIRTUAL_OVERRIDE
    {GUCEF_TRACE;

        m_startTicks = MT::PrecisionTickCount();
        return true;
    }

    virtual bool OnThreadCycle( void* taskdata ) GUCEF_VIRTUAL_OVERRIDE
    {GUCEF_TRACE;

        for ( UInt32 n=0; n<10; ++n )
        {
            try
            {
                DoOperation();
            }
            catch ( const timeout_exception& )
            {
                g_stressLockTimeouts.FetchAdd( 1 );
            }
            catch ( ... )
            {
                // other exceptions are not what is tested here, only that nothing blocks
            }
            m_iterations.FetchAdd( 1 );
        }

        bool finished = false;
        if ( 0 != m_maxIterations )
            finished = m_iterations.Load() >= m_maxIterations;
        else
            finished = MT::PrecisionTimerTicksToMs( MT::PrecisionTickCount() - m_startTicks ) >= (Float64) m_runTimeInMs;
        if ( finished )
        {
            m_done.Store( 1 );
            return true;
        }
        return false;
    }

    private:

    MT::CTAtomic< UInt32 > m_iterations;
    MT::CTAtomic< UInt32 > m_done;
    UInt32 m_maxIterations;
    UInt32 m_runTimeInMs;
    UInt64 m_startTicks;
};

/*-------------------------------------------------------------------------*/

/** One thread of the stress test, the role decides which pool operations it keeps repeating */
class CStressThread : public CStressLoopThread
{
    public:

    CStressThread( CORE::ThreadPoolPtr pool, UInt32 role )
        : CStressLoopThread( StressIterationsPerThread, 0 )
        , m_pool( pool )
        , m_role( role )
    {GUCEF_TRACE;
    }

    virtual ~CStressThread() { Deactivate( false, true ); }

    protected:

    virtual void DoOperation( void ) GUCEF_VIRTUAL_OVERRIDE
    {GUCEF_TRACE;

        // The task manager waits GUCEF_MT_LONG_LOCK_TIMEOUT for its lock and throws when that passes, by design: it holds its
        // lock while it asks the busy pools (role 8), and the task data copy of the task info asks it (role 3). Those timeouts
        // are not counted; a lock that stays taken is found by the stall watchdog, which is below the default lock timeout
        try
        {
            DoPoolOperation();
        }
        catch ( const timeout_exception& )
        {
        }
    }

    private:

    void DoPoolOperation( void )
    {GUCEF_TRACE;

        switch ( m_role % StressRoleCount )
        {
            case 0: // queue
            case 1:
            {
                m_pool->QueueTask( CStressTask::TaskType, GUCEF_NEW CStressTaskData(), GUCEF_NULL, true );
                break;
            }
            case 2: // queue and start
            {
                m_pool->StartTask( CStressTask::TaskType );
                break;
            }
            case 3: // query
            {
                CORE::CThreadPool::TTaskInfoMap infoMap;
                m_pool->GetAllTaskInfo( infoMap, 0 == ( GetIterations() % 2 ), GUCEF_NULL );
                UInt32 taskId = 0;
                m_pool->TaskOfTypeExists( CStressTask::TaskType, &taskId, GUCEF_NULL, GUCEF_NULL );
                break;
            }
            case 4: // query
            {
                CORE::CThreadPool::TTaskIdVector ids;
                m_pool->GetAllTaskIdsForTasksWithWork( ids, true );
                CORE::CThreadPoolInfo poolInfo;
                m_pool->GetInfo( poolInfo );
                CORE::CThreadPool::TThreadInfoMap threadInfo;
                m_pool->GetAllThreadInfo( threadInfo );
                UInt32 a, b, c, d;
                m_pool->GetTaskTotals( a, b, c, d );
                break;
            }
            case 5: // cancel what is found
            {
                CORE::CThreadPool::TTaskIdVector ids;
                m_pool->GetAllTaskIdsForTasksWithWork( ids, true );
                if ( !ids.empty() )
                    m_pool->RequestTaskCancellation( ids[ GetIterations() % ids.size() ], false, true );
                break;
            }
            case 6: // wait on and look at what is found
            {
                CORE::CThreadPool::TTaskIdVector ids;
                m_pool->GetAllTaskIdsForTasksWithWork( ids, false );
                if ( !ids.empty() )
                {
                    UInt32 id = ids[ GetIterations() % ids.size() ];
                    CORE::CTaskInfo taskInfo;
                    m_pool->GetTaskInfo( id, taskInfo, false, GUCEF_NULL );
                    TSystemThreadId threadId = 0;
                    m_pool->GetThreadIdForTaskId( id, threadId );
                    m_pool->WaitForTaskToFinish( id, 20 );
                }
                break;
            }
            case 7: // chains: the chain steps resolve each other through the pool with their task lock held
            {
                CStressChainAccess chain( m_pool );
                CORE::CFutureResult chainFuture = chain.QueueCallback( StressChainCallback ).ThenCallback( StressChainStepCallback );
                CORE::CTaskPtr first = chain.GetFirstTaskPublic();
                if ( !first.IsNULL() && 0 == ( GetIterations() % 3 ) )
                    m_pool->RequestTaskCancellation( first->GetTaskId(), false, false );
                break;
            }
            case 8: // the task manager asks its pools, with the manager lock held
            {
                CORE::CTaskManager& taskManager = CORE::CCoreGlobal::Instance()->GetTaskManager();
                CORE::CTaskManager::TTaskInfoMap infoMap;
                taskManager.GetAllTaskInfo( infoMap, 0 == ( GetIterations() % 2 ), GUCEF_NULL );
                CORE::CTaskManagerInfo managerInfo;
                taskManager.GetInfo( managerInfo );
                CORE::CTaskManager::TThreadInfoMap threadInfo;
                taskManager.GetAllThreadInfo( threadInfo );
                UInt32 a, b, c, d;
                taskManager.GetTaskTotals( a, b, c, d );
                taskManager.GetGlobalNrOfQueuedTasks();
                taskManager.GetGlobalNrOfActiveThreads();
                CORE::CThreadPool::TTaskIdVector ids;
                m_pool->GetAllTaskIdsForTasksWithWork( ids, true );
                if ( !ids.empty() )
                {
                    CORE::CTaskInfo taskInfo;
                    CORE::CString poolName;
                    taskManager.GetTaskInfo( ids[ GetIterations() % ids.size() ], taskInfo, poolName, true, GUCEF_NULL );
                }
                break;
            }
            default: // stop everything now and then, new work is still accepted
            {
                if ( 0 == ( GetIterations() % 5 ) )
                    m_pool->RequestAllTasksToStop( false, true, 10 );
                else
                    m_pool->QueueTask( CStressTask::TaskType );
                break;
            }
        }
    }

    CORE::ThreadPoolPtr m_pool;
    UInt32 m_role;
};

/*-------------------------------------------------------------------------*/

/**
 *  Looks up the tasks of a chain through one of them: the task resolves its chain members through the pool.
 *  The task lock is not held while the pool lock is taken (the pool takes the task lock with its own lock held)
 */
class CChainLookupThread : public CStressLoopThread
{
    public:

    CChainLookupThread( CORE::ThreadPoolPtr pool, CORE::CTaskPtr chainTask )
        : CStressLoopThread( 0, LockOrderRunTimeInMs )
        , m_pool( pool )
        , m_chainTask( chainTask )
    {GUCEF_TRACE;
    }

    virtual ~CChainLookupThread() { Deactivate( false, true ); }

    protected:

    virtual void DoOperation( void ) GUCEF_VIRTUAL_OVERRIDE
    {GUCEF_TRACE;

        // the cancellation of a running task looks up the upcoming tasks of its chain, the task keeps running
        m_pool->RequestTaskCancellation( m_chainTask->GetTaskId(), false, true );
        m_chainTask->RequestCancellation();
    }

    private:

    CORE::ThreadPoolPtr m_pool;
    CORE::CTaskPtr m_chainTask;
};

/*-------------------------------------------------------------------------*/

/** Asks the pool about a task in use with the pool lock held: the pool takes the lock of the task meanwhile */
class CPoolLookupThread : public CStressLoopThread
{
    public:

    CPoolLookupThread( CORE::ThreadPoolPtr pool, CORE::CTaskPtr task )
        : CStressLoopThread( 0, LockOrderRunTimeInMs )
        , m_pool( pool )
        , m_task( task )
    {GUCEF_TRACE;
    }

    virtual ~CPoolLookupThread() { Deactivate( false, true ); }

    protected:

    virtual void DoOperation( void ) GUCEF_VIRTUAL_OVERRIDE
    {GUCEF_TRACE;

        UInt32 taskId = 0;
        m_pool->GetTaskIdForThreadId( m_task->GetThreadId(), taskId );
        m_pool->StartTaskIfNoneExists( m_task->GetTaskType() );
        CORE::CThreadPool::TTaskIdVector ids;
        m_pool->GetAllTaskIdsForTasksWithWork( ids, true );
        UInt32 a, b, c, d;
        m_pool->GetTaskTotals( a, b, c, d );
    }

    private:

    CORE::ThreadPoolPtr m_pool;
    CORE::CTaskPtr m_task;
};

/*-------------------------------------------------------------------------*/

/** Delivers the mail of the observers of the global pulse generator, the thread pools among them */
class CPulseThread : public CStressLoopThread
{
    public:

    CPulseThread( void )
        : CStressLoopThread( 0, RetiredDelegatorRunTimeInMs )
    {GUCEF_TRACE;
    }

    virtual ~CPulseThread() { Deactivate( false, true ); }

    protected:

    virtual void DoOperation( void ) GUCEF_VIRTUAL_OVERRIDE
    {GUCEF_TRACE;

        CORE::CCoreGlobal::Instance()->GetPulseGenerator()->ForceDirectPulse();
    }
};

/*-------------------------------------------------------------------------*/

/**
 *  Starts short dedicated tasks: their threads end at once, and the ends are mailed to the pool, whose delivery takes
 *  the pool lock. A start releases the delegators of the ended threads
 */
class CDedicatedStartThread : public CStressLoopThread
{
    public:

    CDedicatedStartThread( CORE::ThreadPoolPtr pool, bool onlyIfNoneExists )
        : CStressLoopThread( 0, RetiredDelegatorRunTimeInMs )
        , m_pool( pool )
        , m_onlyIfNoneExists( onlyIfNoneExists )
    {GUCEF_TRACE;
    }

    virtual ~CDedicatedStartThread() { Deactivate( false, true ); }

    protected:

    virtual void DoOperation( void ) GUCEF_VIRTUAL_OVERRIDE
    {GUCEF_TRACE;

        if ( m_onlyIfNoneExists )
            m_pool->StartTaskIfNoneExists( CStressTask::TaskType );
        else
            m_pool->StartTask( CStressTask::TaskType );

        // a thread per start: the starts are spaced so that the threads end about as fast as they are made
        MT::PrecisionDelay( 1 );
    }

    private:

    CORE::ThreadPoolPtr m_pool;
    bool m_onlyIfNoneExists;
};

/** Notes the destruction of the pool it observes */
class CPoolDestructionFlag : public CORE::CObserver
{
    public:

    CPoolDestructionFlag( void ) : CORE::CObserver(), m_destroyed( 0 ) {}

    bool IsDestroyed( void ) const { return 0 != m_destroyed.Load(); }

    protected:

    virtual void OnNotify( CORE::CNotifier* notifier, const CORE::CEvent& eventid, CORE::CICloneable* eventdata ) GUCEF_VIRTUAL_OVERRIDE
    {
        if ( CORE::CNotifier::DestructionEvent == eventid )
            m_destroyed.Store( 1 );
    }

    private:

    MT::CTAtomic< UInt32 > m_destroyed;
};

/*-------------------------------------------------------------------------*/

/**
 *  Ends the process when it is not disarmed within the given time: a test that hangs cannot report itself, a hang is
 *  not an acceptable outcome
 */
class CHangWatchdog : public MT::CActiveObject
{
    public:

    CHangWatchdog( const char* testName, UInt32 timeoutInMs )
        : MT::CActiveObject()
        , m_testName( testName )
        , m_timeoutInMs( timeoutInMs )
        , m_startTicks( MT::PrecisionTickCount() )
        , m_disarmed( 0 )
    {GUCEF_TRACE;
    }

    /** The thread is ended here, while it can still call the members of this class */
    virtual ~CHangWatchdog()
    {
        Disarm();
        Deactivate( false, true );
    }

    void Disarm( void ) { m_disarmed.Store( 1 ); }

    virtual const MT::CILockable* AsLockable( void ) const GUCEF_VIRTUAL_OVERRIDE { return GUCEF_NULL; }

    protected:

    virtual bool OnThreadStart( void* taskdata ) GUCEF_VIRTUAL_OVERRIDE
    {GUCEF_TRACE;

        return true;
    }

    virtual bool OnThreadCycle( void* taskdata ) GUCEF_VIRTUAL_OVERRIDE
    {GUCEF_TRACE;

        if ( 0 != m_disarmed.Load() )
            return true;
        if ( MT::PrecisionTimerTicksToMs( MT::PrecisionTickCount() - m_startTicks ) >= (Float64) m_timeoutInMs )
        {
            fprintf( stderr, "%s: did not finish within %u ms, hang\n", m_testName, m_timeoutInMs );
            fflush( stderr );
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_CRITICAL, CORE::CString( m_testName ) + ": did not finish in time, hang" );
            CORE::CLogStreamScope::FlushLogs();
            _exit( 1 );
        }
        return false;
    }

    private:

    const char* m_testName;
    UInt32 m_timeoutInMs;
    UInt64 m_startTicks;
    MT::CTAtomic< UInt32 > m_disarmed;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

#if ( GUCEF_PLATFORM == GUCEF_PLATFORM_LINUX )

/** Whether the kernel thread with the given id is a thread of this process: an ended thread is gone from /proc */
static bool
LinuxThreadOfProcessExists( CORE::CThreadPool::TThreadIdVector::value_type threadId )
{
    char path[ 64 ];
    snprintf( path, sizeof( path ), "/proc/self/task/%lu", (unsigned long) threadId );
    struct stat info;
    return 0 == stat( path, &info );
}

/** A join returns when the thread has ended, the kernel removes its entry in /proc a moment later */
static bool
WaitForLinuxThreadToBeGone( CORE::CThreadPool::TThreadIdVector::value_type threadId, UInt32 timeoutInMs )
{
    for ( UInt32 waited=0; waited<timeoutInMs; ++waited )
    {
        if ( !LinuxThreadOfProcessExists( threadId ) )
            return true;
        MT::PrecisionDelay( 1 );
    }
    return !LinuxThreadOfProcessExists( threadId );
}

#endif

/*-------------------------------------------------------------------------*/

static UInt32
GetStressTasksRun( void )
{
    MT::CScopeMutex lock( g_stressLock );
    return g_stressTasksRun;
}

/*-------------------------------------------------------------------------*/

/**
 *  Waits for the given threads to be done. A thread that makes no progress for StressStallTimeoutInMs is stuck: the stuck
 *  threads cannot be joined, so the failure is reported and the process leaves, a hang is not an acceptable outcome
 */
static void
WaitForStressThreadsOrExit( CStressLoopThread** threads, UInt32 threadCount, const char* testName )
{
    GUCEF::vector< UInt32 > lastProgress( threadCount, 0 );
    GUCEF::vector< UInt64 > lastProgressTicks( threadCount, MT::PrecisionTickCount() );
    const UInt64 startTicks = MT::PrecisionTickCount();

    for ( ;; )
    {
        bool allDone = true;
        const UInt64 nowTicks = MT::PrecisionTickCount();
        for ( UInt32 i=0; i<threadCount; ++i )
        {
            if ( threads[ i ]->IsDone() )
                continue;
            allDone = false;

            UInt32 progress = threads[ i ]->GetProgress();
            if ( progress != lastProgress[ i ] )
            {
                lastProgress[ i ] = progress;
                lastProgressTicks[ i ] = nowTicks;
            }
            else
            if ( MT::PrecisionTimerTicksToMs( nowTicks - lastProgressTicks[ i ] ) >= (Float64) StressStallTimeoutInMs )
            {
                fprintf( stderr, "%s: thread %u made no progress for %u ms, deadlock\n", testName, i, StressStallTimeoutInMs );
                fflush( stderr );
                GUCEF_ERROR_LOG( CORE::LOGLEVEL_CRITICAL, CORE::CString( testName ) + ": a thread made no progress, deadlock" );
                CORE::CLogStreamScope::FlushLogs();
                _exit( 1 );
            }
        }
        if ( allDone )
            return;

        if ( MT::PrecisionTimerTicksToMs( nowTicks - startTicks ) >= (Float64) StressOverallTimeoutInMs )
        {
            fprintf( stderr, "%s: the threads did not finish within %u ms\n", testName, StressOverallTimeoutInMs );
            fflush( stderr );
            _exit( 1 );
        }
        MT::PrecisionDelay( 10 );
    }
}

/*-------------------------------------------------------------------------*/

void
PerformThreadPoolLockStressTests( void )
{GUCEF_TRACE;

    GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "COMMENCING thread pool lock stress TESTS" );

    GUCEF_TESTFW_SUITE_SCOPE( "ThreadPoolLockStress" );

    typedef CORE::CTFactory< CORE::CTaskConsumer, CStressTask, MT::CMutex > TStressFactory;
    TStressFactory stressFactory;
    CORE::CTaskManager& taskManager = CORE::CCoreGlobal::Instance()->GetTaskManager();
    taskManager.RegisterTaskConsumerFactory( CStressTask::TaskType, &stressFactory );
    typedef CORE::CTFactory< CORE::CIDataNodeSerializableTaskData, CStressTaskData, MT::CMutex > TStressDataFactory;
    TStressDataFactory stressDataFactory;

    GUCEF_TESTFW_TESTCASE( "Test: Queueing, starting, cancelling, stopping and querying from several threads does not deadlock" )
        try
        {
            CORE::ThreadPoolPtr pool = taskManager.GetOrCreateThreadPool( "LockStressPool" );
            pool->SetDesiredMaxTotalNrOfThreads( 3 );
            pool->RegisterTaskDataFactory( CStressTaskData::TaskType, &stressDataFactory );

            g_stressLockTimeouts.Store( 0 );
            CStressLoopThread* threads[ StressThreadCount ];
            for ( UInt32 i=0; i<StressThreadCount; ++i )
                threads[ i ] = new CStressThread( pool, i );
            for ( UInt32 i=0; i<StressThreadCount; ++i )
                threads[ i ]->Activate( GUCEF_NULL );

            WaitForStressThreadsOrExit( threads, StressThreadCount, "ThreadPoolLockStress" );

            for ( UInt32 i=0; i<StressThreadCount; ++i )
                delete threads[ i ];

            // the pool is still usable and drains
            CORE::CFutureResult last = pool->QueueTask( CStressTask::TaskType );
            ASSERT_TRUE( last.HasAFuture() );
            // thousands of short tasks can be queued by then for a single worker thread, on a machine that is busy with a build
            ASSERT_TRUE( pool->WaitForAllTasksToFinish( 120000 ) );
            ASSERT_TRUE( GetStressTasksRun() > 0 );

            // the pool let go of every task that ended, a thread does that shortly after the end of the task
            CORE::CThreadPool::TTaskIdVector tasksLeft;
            for ( UInt32 waited=0; waited<20000; waited+=5 )
            {
                tasksLeft.clear();
                pool->GetAllTaskIdsForTasksWithWork( tasksLeft, true );
                if ( tasksLeft.empty() )
                    break;
                MT::PrecisionDelay( 5 );
            }
            for ( UInt32 i=0; i<(UInt32) tasksLeft.size(); ++i )
            {
                CORE::CTaskInfo taskInfo;
                pool->GetTaskInfo( tasksLeft[ i ], taskInfo, false, GUCEF_NULL );
                GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "ThreadPoolLockStress: the pool still holds task " << tasksLeft[ i ] << " of type " << taskInfo.GetTaskTypeName() <<
                    " with status " << CORE::TaskStatusToTaskStatusString( taskInfo.GetTaskStatus() ) );
            }
            ASSERT_TRUE( tasksLeft.empty() );
            pool->UnregisterTaskDataFactory( CStressTaskData::TaskType );
            taskManager.UnregisterThreadPool( "LockStressPool" );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Test: Looking up the chain of a task in use while the pool is asked about that task does not deadlock" )
        try
        {
            // The lock order is pool lock, task lock. The pool takes the lock of a task with its own lock held (the id of the
            // task of a thread, whether a task of a type exists), a task looks up the members of its chain through the pool.
            // A chain lookup with the task lock held is the opposite order: with both done at once on the same task, a deadlock
            CORE::ThreadPoolPtr pool = taskManager.GetOrCreateThreadPool( "LockOrderPool" );
            pool->SetDesiredMaxTotalNrOfThreads( 4 );
            g_stressLockTimeouts.Store( 0 );
            g_chainBlockerRelease.Store( 0 );

            CStressChainAccess chain( pool );
            CORE::CFutureResult chainFuture = chain.QueueCallback( BlockingChainCallback ).ThenCallback( StressChainStepCallback );
            CORE::CTaskPtr first = chain.GetFirstTaskPublic();
            ASSERT_TRUE( chainFuture.HasAFuture() && !first.IsNULL() );

            if ( !first.IsNULL() )
            {
                for ( UInt32 waited=0; 0 == g_chainBlockerRunning.Load() && waited<20000; waited+=5 )
                    MT::PrecisionDelay( 5 );
                ASSERT_TRUE( 1 == g_chainBlockerRunning.Load() );

                const UInt32 threadCount = 4;
                CStressLoopThread* threads[ threadCount ];
                threads[ 0 ] = new CChainLookupThread( pool, first );
                threads[ 1 ] = new CPoolLookupThread( pool, first );
                threads[ 2 ] = new CChainLookupThread( pool, first );
                threads[ 3 ] = new CPoolLookupThread( pool, first );
                for ( UInt32 i=0; i<threadCount; ++i )
                    threads[ i ]->Activate( GUCEF_NULL );

                WaitForStressThreadsOrExit( threads, threadCount, "ThreadPoolLockOrder" );

                for ( UInt32 i=0; i<threadCount; ++i )
                    delete threads[ i ];
                ASSERT_TRUE( 0 == g_stressLockTimeouts.Load() );
            }

            g_chainBlockerRelease.Store( 1 );
            ASSERT_TRUE( pool->WaitForAllTasksToFinish( 20000 ) );
            taskManager.UnregisterThreadPool( "LockOrderPool" );
        }
        catch ( ... )
        {
            g_chainBlockerRelease.Store( 1 );
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Test: Starting a task if none exists while the ends of dedicated threads are delivered does not deadlock" )
        try
        {
            // A dedicated task's thread ends at once, its end is mailed to the pool and the pulse delivers it with the pool lock
            // (the delegator is retired). A start releases the retired delegators: a delegator destroyed with the pool lock
            // held waits for the delivery of its own mail, which waits for the pool lock
            CORE::ThreadPoolPtr pool = taskManager.GetOrCreateThreadPool( "RetiredDelegatorPool" );
            g_stressLockTimeouts.Store( 0 );

            const UInt32 threadCount = 4;
            CStressLoopThread* threads[ threadCount ];
            threads[ 0 ] = new CPulseThread();
            threads[ 1 ] = new CDedicatedStartThread( pool, true );
            threads[ 2 ] = new CDedicatedStartThread( pool, true );
            threads[ 3 ] = new CDedicatedStartThread( pool, true );
            for ( UInt32 i=0; i<threadCount; ++i )
                threads[ i ]->Activate( GUCEF_NULL );

            WaitForStressThreadsOrExit( threads, threadCount, "ThreadPoolRetiredDelegators" );

            for ( UInt32 i=0; i<threadCount; ++i )
                delete threads[ i ];
            ASSERT_TRUE( 0 == g_stressLockTimeouts.Load() );

            ASSERT_TRUE( pool->WaitForAllTasksToFinish( 20000 ) );
            CORE::CCoreGlobal::Instance()->GetPulseGenerator()->ForceDirectPulse();
            taskManager.UnregisterThreadPool( "RetiredDelegatorPool" );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Test: Unregistering a pool with idle workers ends and joins its threads and releases the pool" )
        CHangWatchdog* watchdog = GUCEF_NULL;
        try
        {
            // The workers reference their pool and the pool its workers until the end of a thread is delivered on the
            // pulse thread. No pulse runs here: the unregistration itself has to end the threads, join them and let
            // go of the workers, so that the reference of the test is the last one to the pool
            watchdog = new CHangWatchdog( "ThreadPoolUnregisterIdle", UnregisterIdleTimeoutInMs );
            watchdog->Activate( GUCEF_NULL );

            const UInt32 workerCount = 3;
            CPoolDestructionFlag poolObserver;
            CORE::CThreadPool::TThreadIdVector threadIds;
            {
                CORE::ThreadPoolPtr pool = taskManager.GetOrCreateThreadPool( "UnregisterIdlePool" );
                ASSERT_FALSE( pool.IsNULL() );
                poolObserver.SubscribeTo( pool.GetPointerAlways() );
                pool->SetDesiredMaxTotalNrOfThreads( (Int32) workerCount );
                pool->SetDesiredMinNrOfWorkerThreads( workerCount );

                // one task has run: a worker that went back to waiting is as idle as one that never had work
                CORE::CFutureResult done = pool->QueueTask( CStressTask::TaskType );
                ASSERT_TRUE( done.HasAFuture() );
                ASSERT_TRUE( pool->WaitForAllTasksToFinish( 20000 ) );
                ASSERT_TRUE( workerCount == pool->GetActiveNrOfWorkerThreads() );

                // a thread sets its id once it runs
                bool allIdsKnown = false;
                for ( UInt32 waited=0; !allIdsKnown && waited<20000; waited+=5 )
                {
                    threadIds.clear();
                    pool->GetAllCurrentThreadIds( threadIds );
                    allIdsKnown = workerCount == (UInt32) threadIds.size();
                    for ( UInt32 n=0; allIdsKnown && n<(UInt32)threadIds.size(); ++n )
                        allIdsKnown = 0 != threadIds[ n ];
                    if ( !allIdsKnown )
                        MT::PrecisionDelay( 5 );
                }
                ASSERT_TRUE( allIdsKnown );

                #if ( GUCEF_PLATFORM == GUCEF_PLATFORM_LINUX )
                for ( UInt32 n=0; n<(UInt32)threadIds.size(); ++n )
                    ASSERT_TRUE( LinuxThreadOfProcessExists( threadIds[ n ] ) );
                #endif

                const UInt64 unregisterStartTicks = MT::PrecisionTickCount();
                ASSERT_TRUE( taskManager.UnregisterThreadPool( pool ) );
                const Float64 unregisterMs = MT::PrecisionTimerTicksToMs( MT::PrecisionTickCount() - unregisterStartTicks );

                // idle workers end at once when asked: the wait is short, not its upper bound
                ASSERT_TRUE( unregisterMs < 5000.0 );
                ASSERT_TRUE( 0 == pool->GetActiveNrOfThreads() );
                ASSERT_FALSE( poolObserver.IsDestroyed() );
            }

            // the workers were released with their joined threads: the reference of the test was the last one
            ASSERT_TRUE( poolObserver.IsDestroyed() );

            #if ( GUCEF_PLATFORM == GUCEF_PLATFORM_LINUX )
            for ( UInt32 n=0; n<(UInt32)threadIds.size(); ++n )
                ASSERT_TRUE( WaitForLinuxThreadToBeGone( threadIds[ n ], 20000 ) );
            #endif

            watchdog->Disarm();
        }
        catch ( ... )
        {
            ERRORHERE;
        }
        if ( GUCEF_NULL != watchdog )
        {
            watchdog->Disarm();
            delete watchdog;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Test: A task that holds the last reference to its pool is recycled without destroying the pool under it" )
        CHangWatchdog* watchdog = GUCEF_NULL;
        try
        {
            // A task refers to its pool and lives in the free list of that pool. When the last reference to a finished
            // task goes, the free list resets the task for its next use: the pool reference that reset lets go of can
            // be the last one, and the pool may not be destroyed there, under the free list and the task it is resetting
            watchdog = new CHangWatchdog( "ThreadPoolTaskRecycleReleasesPool", UnregisterIdleTimeoutInMs );
            watchdog->Activate( GUCEF_NULL );

            CPoolDestructionFlag poolObserver;
            {
                CORE::CFutureResult done( CORE::TASKSTATUS_UNDEFINED );
                {
                    CORE::ThreadPoolPtr pool = taskManager.GetOrCreateThreadPool( "TaskRecycleReleasesPool" );
                    ASSERT_FALSE( pool.IsNULL() );
                    poolObserver.SubscribeTo( pool.GetPointerAlways() );
                    pool->SetDesiredMaxTotalNrOfThreads( 1 );
                    pool->SetDesiredMinNrOfWorkerThreads( 1 );

                    done = pool->QueueTask( CStressTask::TaskType );
                    ASSERT_TRUE( done.HasAFuture() );
                    ASSERT_TRUE( pool->WaitForAllTasksToFinish( 20000 ) );

                    // the threads are joined and the workers released here: what is left are the reference of the test
                    // and that of the task of the future
                    ASSERT_TRUE( taskManager.UnregisterThreadPool( pool ) );
                    ASSERT_TRUE( 0 == pool->GetActiveNrOfThreads() );
                }

                // the finished task keeps the pool it lives in
                ASSERT_FALSE( poolObserver.IsDestroyed() );
            }

            // the reference of the future was the last one to the task: the free list reset it, and the pool reference
            // of the task, the last one, went to the task manager instead of destroying the pool during that reset
            ASSERT_FALSE( poolObserver.IsDestroyed() );

            // the task manager lets go of the pools it took over at the next unregistration
            ASSERT_TRUE( taskManager.UnregisterThreadPool( CORE::CString( "TaskRecycleReleasesPoolNotRegistered" ) ) );
            ASSERT_TRUE( poolObserver.IsDestroyed() );

            watchdog->Disarm();
        }
        catch ( ... )
        {
            ERRORHERE;
        }
        if ( GUCEF_NULL != watchdog )
        {
            watchdog->Disarm();
            delete watchdog;
        }
    GUCEF_TESTFW_TESTCASE_END

    taskManager.UnregisterTaskConsumerFactory( CStressTask::TaskType );

    CORE::CLogStreamScope::FlushLogs();
    GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "ALL thread pool lock stress TESTS COMPLETED" );
}

/*-------------------------------------------------------------------------*/
