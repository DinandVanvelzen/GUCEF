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

#include <stdexcept>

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

#ifndef GUCEF_MT_CACTIVEOBJECT_H
#include "gucefMT_CActiveObject.h"
#define GUCEF_MT_CACTIVEOBJECT_H
#endif /* GUCEF_MT_CACTIVEOBJECT_H ? */

#ifndef GUCEF_MT_COBJECTSCOPELOCK_H
#include "gucefMT_CObjectScopeLock.h"
#define GUCEF_MT_COBJECTSCOPELOCK_H
#endif /* GUCEF_MT_COBJECTSCOPELOCK_H ? */

#ifndef GUCEF_MT_CTATOMIC_H
#include "gucefMT_CTAtomic.h"
#define GUCEF_MT_CTATOMIC_H
#endif /* GUCEF_MT_CTATOMIC_H ? */

#ifndef GUCEF_MT_DVMTOSWRAP_H
#include "gucefMT_dvmtoswrap.h"
#define GUCEF_MT_DVMTOSWRAP_H
#endif /* GUCEF_MT_DVMTOSWRAP_H ? */

#include "TestThreadPoolCancellation.h"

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

static MT::CMutex g_cancelTestLock;
static bool g_releaseBlockers = false;
static UInt32 g_blockersStarted = 0;
static UInt32 g_blockersEnded = 0;
static UInt32 g_blockersEnding = 0;
static UInt32 g_quickTasksRun = 0;
static UInt32 g_factoryTestConsumersAlive = 0;
static UInt32 g_factoryTestTasksStarted = 0;

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/** a task which keeps a thread busy until it is released or stopped */
class CCancelTestBlocker : public CORE::CTaskConsumer
{
    public:

    static const CORE::CString TaskType;

    CCancelTestBlocker( void ) : CORE::CTaskConsumer() {}
    virtual ~CCancelTestBlocker() GUCEF_VIRTUAL_OVERRIDE {}

    virtual CORE::CString GetType( void ) const GUCEF_VIRTUAL_OVERRIDE { return TaskType; }
    virtual const CORE::CString& GetClassTypeName( void ) const GUCEF_VIRTUAL_OVERRIDE { return TaskType; }

    virtual bool OnTaskStart( CORE::CTaskPtr task ) GUCEF_VIRTUAL_OVERRIDE
    {
        MT::CScopeMutex lock( g_cancelTestLock );
        ++g_blockersStarted;
        return true;
    }

    virtual bool OnTaskCycle( CORE::CTaskPtr task ) GUCEF_VIRTUAL_OVERRIDE
    {
        {
            MT::CScopeMutex lock( g_cancelTestLock );
            if ( g_releaseBlockers )
                return true;
        }
        RequestTaskCycleDelayInMs( 2 );
        return false;
    }

    virtual void OnTaskEnding( CORE::CTaskPtr task, bool willBeForced ) GUCEF_VIRTUAL_OVERRIDE
    {
        MT::CScopeMutex lock( g_cancelTestLock );
        ++g_blockersEnding;
    }

    virtual void OnTaskEnded( CORE::CTaskPtr task, bool wasForced ) GUCEF_VIRTUAL_OVERRIDE
    {
        {
            MT::CScopeMutex lock( g_cancelTestLock );
            ++g_blockersEnded;
        }
        CORE::CTaskConsumer::OnTaskEnded( task, wasForced );
    }
};

const CORE::CString CCancelTestBlocker::TaskType = "CancelTestBlocker";

/*-------------------------------------------------------------------------*/

/** a task which is done right away */
class CCancelTestQuick : public CORE::CTaskConsumer
{
    public:

    static const CORE::CString TaskType;

    CCancelTestQuick( void ) : CORE::CTaskConsumer() {}
    virtual ~CCancelTestQuick() GUCEF_VIRTUAL_OVERRIDE {}

    virtual CORE::CString GetType( void ) const GUCEF_VIRTUAL_OVERRIDE { return TaskType; }
    virtual const CORE::CString& GetClassTypeName( void ) const GUCEF_VIRTUAL_OVERRIDE { return TaskType; }

    virtual bool OnTaskCycle( CORE::CTaskPtr task ) GUCEF_VIRTUAL_OVERRIDE
    {
        MT::CScopeMutex lock( g_cancelTestLock );
        ++g_quickTasksRun;
        return true;
    }

    virtual void OnTaskEnded( CORE::CTaskPtr task, bool wasForced ) GUCEF_VIRTUAL_OVERRIDE
    {
        CORE::CTaskConsumer::OnTaskEnded( task, wasForced );
    }
};

const CORE::CString CCancelTestQuick::TaskType = "CancelTestQuick";

/*-------------------------------------------------------------------------*/

/** a task which runs until it is asked to end, and counts how many of its consumers exist */
class CFactoryTestConsumer : public CORE::CTaskConsumer
{
    public:

    static const CORE::CString TaskType;

    CFactoryTestConsumer( void ) : CORE::CTaskConsumer()
    {
        MT::CScopeMutex lock( g_cancelTestLock );
        ++g_factoryTestConsumersAlive;
    }

    virtual ~CFactoryTestConsumer() GUCEF_VIRTUAL_OVERRIDE
    {
        MT::CScopeMutex lock( g_cancelTestLock );
        --g_factoryTestConsumersAlive;
    }

    virtual CORE::CString GetType( void ) const GUCEF_VIRTUAL_OVERRIDE { return TaskType; }
    virtual const CORE::CString& GetClassTypeName( void ) const GUCEF_VIRTUAL_OVERRIDE { return TaskType; }

    virtual bool OnTaskStart( CORE::CTaskPtr task ) GUCEF_VIRTUAL_OVERRIDE
    {
        MT::CScopeMutex lock( g_cancelTestLock );
        ++g_factoryTestTasksStarted;
        return true;
    }

    virtual bool OnTaskCycle( CORE::CTaskPtr task ) GUCEF_VIRTUAL_OVERRIDE
    {
        RequestTaskCycleDelayInMs( 2 );
        return false;
    }

    virtual void OnTaskEnded( CORE::CTaskPtr task, bool wasForced ) GUCEF_VIRTUAL_OVERRIDE
    {
        // the time between the end of the task and the release of its consumer
        MT::PrecisionDelay( 5 );
        CORE::CTaskConsumer::OnTaskEnded( task, wasForced );
    }
};

const CORE::CString CFactoryTestConsumer::TaskType = "CancelTestFactoryConsumer";

typedef CORE::CTFactory< CORE::CTaskConsumer, CFactoryTestConsumer, MT::CMutex > TFactoryTestFactory;

/*-------------------------------------------------------------------------*/

/** A factory whose exceptions reach the thread that wants a consumer */
class CThrowingTestFactory : public CORE::CTaskManager::TTaskConsumerFactory
{
    public:

    virtual TProductPtr Create( void ) GUCEF_VIRTUAL_OVERRIDE { throw std::runtime_error( "CThrowingTestFactory" ); }
    virtual CORE::CString GetConcreteClassTypeName( void ) const GUCEF_VIRTUAL_OVERRIDE { return "CThrowingTestConsumer"; }
    virtual CORE::CICloneable* Clone( void ) const GUCEF_VIRTUAL_OVERRIDE { return GUCEF_NEW CThrowingTestFactory(); }
};

/*-------------------------------------------------------------------------*/

/** A blocker with a type of its own, made by CCancellingTestFactory */
class CCancelledTestBlocker : public CCancelTestBlocker
{
    public:

    static const CORE::CString TaskType;

    virtual CORE::CString GetType( void ) const GUCEF_VIRTUAL_OVERRIDE { return TaskType; }
    virtual const CORE::CString& GetClassTypeName( void ) const GUCEF_VIRTUAL_OVERRIDE { return TaskType; }
};

const CORE::CString CCancelledTestBlocker::TaskType = "CancelTestCancelledBlocker";

/*-------------------------------------------------------------------------*/

/** A factory that cancels a task while the thread that took it from the queue asks for its consumer: the task never starts */
class CCancellingTestFactory : public CORE::CTaskManager::TTaskConsumerFactory
{
    public:

    explicit CCancellingTestFactory( CORE::ThreadPoolPtr pool ) : m_pool( pool ), m_taskId( 0 ) {}

    void SetTaskId( UInt32 taskId ) { m_taskId.Store( taskId ); }

    virtual TProductPtr Create( void ) GUCEF_VIRTUAL_OVERRIDE
    {
        for ( UInt32 waited=0; 0 == m_taskId.Load() && waited<5000; waited+=2 )
            MT::ThreadDelay( 2 );
        m_pool->RequestTaskCancellation( m_taskId.Load(), false, false );
        return m_factory.Create();
    }

    virtual CORE::CString GetConcreteClassTypeName( void ) const GUCEF_VIRTUAL_OVERRIDE { return m_factory.GetConcreteClassTypeName(); }
    virtual CORE::CICloneable* Clone( void ) const GUCEF_VIRTUAL_OVERRIDE { return GUCEF_NEW CCancellingTestFactory( m_pool ); }

    private:

    CORE::CTFactory< CORE::CTaskConsumer, CCancelledTestBlocker, MT::CMutex > m_factory;
    CORE::ThreadPoolPtr m_pool;
    MT::CTAtomic< UInt32 > m_taskId;
};

/*-------------------------------------------------------------------------*/

/** Waits until the pool holds no task: neither one that waits or runs nor one that ended and was not released */
static bool
WaitUntilPoolHoldsNoTask( const CORE::ThreadPoolPtr& pool, UInt32 timeoutInMs )
{GUCEF_TRACE;

    for ( UInt32 waited=0; ; waited+=5 )
    {
        CORE::CThreadPool::TTaskIdVector taskIds;
        pool->GetAllTaskIdsForTasksWithWork( taskIds, true );
        if ( taskIds.empty() )
            return true;
        if ( waited >= timeoutInMs )
            return false;
        MT::ThreadDelay( 5 );
    }
}

/*-------------------------------------------------------------------------*/

/** gives access to the first task of a chain, which is protected in CASync */
class CChainAccess : public CORE::CASync
{
    public:

    CChainAccess( CORE::ThreadPoolPtr threadPool ) : CORE::CASync( threadPool ) {}
    ~CChainAccess() {}

    CORE::CTaskPtr GetFirstTaskPublic( void ) const { return GetFirstTask(); }
    CORE::CTaskPtr GetLastTaskPublic( void ) const { return GetLastTask(); }
};

static int
QuickChainCallback( void )
{
    MT::CScopeMutex lock( g_cancelTestLock );
    ++g_quickTasksRun;
    return 1;
}

/** the steps after the first one of a chain are given the task they are carried out as */
static int
QuickChainStepCallback( CORE::CTaskPtr task )
{
    MT::CScopeMutex lock( g_cancelTestLock );
    ++g_quickTasksRun;
    return 2;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

static void
ResetCounters( void )
{
    MT::CScopeMutex lock( g_cancelTestLock );
    g_releaseBlockers = false;
    g_blockersStarted = 0;
    g_blockersEnded = 0;
    g_blockersEnding = 0;
    g_quickTasksRun = 0;
}

/*-------------------------------------------------------------------------*/

static void
ReleaseBlockers( void )
{
    MT::CScopeMutex lock( g_cancelTestLock );
    g_releaseBlockers = true;
}

/*-------------------------------------------------------------------------*/

static UInt32
GetCounter( const UInt32& counter )
{
    MT::CScopeMutex lock( g_cancelTestLock );
    return counter;
}

/*-------------------------------------------------------------------------*/

static bool
WaitForCounter( const UInt32& counter, UInt32 atLeast, UInt32 timeoutInMs )
{
    for ( UInt32 waited=0; waited<timeoutInMs; waited += 2 )
    {
        if ( GetCounter( counter ) >= atLeast )
            return true;
        MT::ThreadDelay( 2 );
    }
    return GetCounter( counter ) >= atLeast;
}

/*-------------------------------------------------------------------------*/

/** a pool with a single worker thread, so that a task which keeps it busy makes the next ones wait in the queue */
static CORE::ThreadPoolPtr
CreateSingleThreadPool( const CORE::CString& name )
{
    CORE::ThreadPoolPtr pool = CORE::CCoreGlobal::Instance()->GetTaskManager().GetOrCreateThreadPool( name );
    pool->SetDesiredMaxTotalNrOfThreads( 1 );
    return pool;
}

/*-------------------------------------------------------------------------*/

/** Gets (or makes) a thread pool on a thread of its own and notes when that returned */
class CPoolCreatorThread : public MT::CActiveObject
{
    public:

    explicit CPoolCreatorThread( const CORE::CString& poolName )
        : MT::CActiveObject()
        , m_poolName( poolName )
        , m_doneLock()
        , m_done( false )
    {GUCEF_TRACE;
    }

    // the thread may still be ending (OnThreadEnding(), OnThreadEnded()) when the test sees it done: it is waited for
    // before this part of the object goes
    virtual ~CPoolCreatorThread() { Deactivate( false, true ); }

    bool IsDone( void ) const
    {GUCEF_TRACE;

        MT::CScopeMutex lock( m_doneLock );
        return m_done;
    }

    virtual const MT::CILockable* AsLockable( void ) const GUCEF_VIRTUAL_OVERRIDE { return GUCEF_NULL; }

    protected:

    virtual bool OnThreadStart( void* taskdata ) GUCEF_VIRTUAL_OVERRIDE { return true; }

    virtual bool OnThreadCycle( void* taskdata ) GUCEF_VIRTUAL_OVERRIDE
    {GUCEF_TRACE;

        CORE::CCoreGlobal::Instance()->GetTaskManager().GetOrCreateThreadPool( m_poolName );
        MT::CScopeMutex lock( m_doneLock );
        m_done = true;
        return true;
    }

    private:

    CORE::CString m_poolName;
    MT::CMutex m_doneLock;
    bool m_done;
};

/*-------------------------------------------------------------------------*/

/** Waits until the thread is done, up to the time; whether it was */
static bool
WaitUntilDone( const CPoolCreatorThread& thread, UInt32 timeoutInMs )
{GUCEF_TRACE;

    for ( UInt32 waited=0; !thread.IsDone() && waited<timeoutInMs; waited+=10 )
        MT::PrecisionDelay( 10 );
    return thread.IsDone();
}

/*-------------------------------------------------------------------------*/

void
PerformThreadPoolCancellationTests( void )
{GUCEF_TRACE;

    GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "COMMENCING thread pool cancellation TESTS" );

    GUCEF_TESTFW_SUITE_SCOPE( "ThreadPoolCancellation" );

    typedef CORE::CTFactory< CORE::CTaskConsumer, CCancelTestBlocker, MT::CMutex > TBlockerFactory;
    typedef CORE::CTFactory< CORE::CTaskConsumer, CCancelTestQuick, MT::CMutex > TQuickFactory;
    TBlockerFactory blockerFactory;
    TQuickFactory quickFactory;
    CORE::CTaskManager& taskManager = CORE::CCoreGlobal::Instance()->GetTaskManager();
    taskManager.RegisterTaskConsumerFactory( CCancelTestBlocker::TaskType, &blockerFactory );
    taskManager.RegisterTaskConsumerFactory( CCancelTestQuick::TaskType, &quickFactory );

    GUCEF_TESTFW_TESTCASE( "Test: A task waiting in the queue is cancelled and never starts" )
        try
        {
            ResetCounters();
            CORE::ThreadPoolPtr pool = CreateSingleThreadPool( "CancelTestPoolQueued" );

            // the first task occupies the only thread, the second has to wait
            CORE::CFutureResult running = pool->QueueTask( CCancelTestBlocker::TaskType );
            ASSERT_TRUE( running.HasAFuture() );
            ASSERT_TRUE( WaitForCounter( g_blockersStarted, 1, 5000 ) );
            CORE::CFutureResult waiting = pool->QueueTask( CCancelTestQuick::TaskType );
            ASSERT_TRUE( waiting.HasAFuture() );
            ASSERT_FALSE( waiting.IsReady() );

            ASSERT_TRUE( waiting.RequestCancellation() );

            // the future is ready at once and reports the cancellation
            ASSERT_TRUE( waiting.IsReady() );
            CORE::CTaskPtr waitingTask = waiting.GetResult( 2000 );
            ASSERT_FALSE( waitingTask.IsNULL() );
            if ( !waitingTask.IsNULL() )
                ASSERT_TRUE( CORE::TASKSTATUS_CANCELLED == waitingTask->GetTaskStatus() );

            // the thread is free again and the cancelled task did not run
            ReleaseBlockers();
            CORE::CTaskPtr runningTask = running.GetResult( 5000 );
            ASSERT_FALSE( runningTask.IsNULL() );
            MT::ThreadDelay( 100 );
            ASSERT_TRUE( 0 == GetCounter( g_quickTasksRun ) );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
        ReleaseBlockers();
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Test: A running task is asked to end and ends as cancelled" )
        try
        {
            ResetCounters();
            CORE::ThreadPoolPtr pool = CreateSingleThreadPool( "CancelTestPoolRunning" );

            CORE::CFutureResult running = pool->QueueTask( CCancelTestBlocker::TaskType );
            ASSERT_TRUE( running.HasAFuture() );
            ASSERT_TRUE( WaitForCounter( g_blockersStarted, 1, 5000 ) );
            ASSERT_FALSE( running.IsReady() );

            ASSERT_TRUE( running.RequestCancellation() );

            CORE::CTaskPtr task = running.GetResult( 5000 );
            ASSERT_FALSE( task.IsNULL() );
            if ( !task.IsNULL() )
                ASSERT_TRUE( CORE::TASKSTATUS_CANCELLED == task->GetTaskStatus() );

            // the consumer got the chance to wrap up
            ASSERT_TRUE( WaitForCounter( g_blockersEnded, 1, 5000 ) );
            ASSERT_TRUE( GetCounter( g_blockersEnding ) >= 1 );

            // only the task was cancelled: the thread which carried it out is free to pick up the next one
            CORE::CFutureResult next = pool->QueueTask( CCancelTestQuick::TaskType );
            ASSERT_TRUE( next.HasAFuture() );
            CORE::CTaskPtr nextTask = next.GetResult( 5000 );
            ASSERT_FALSE( nextTask.IsNULL() );
            if ( !nextTask.IsNULL() )
                ASSERT_TRUE( CORE::TASKSTATUS_FINISHED == nextTask->GetTaskStatus() );
            ASSERT_TRUE( 1 == GetCounter( g_quickTasksRun ) );
            ASSERT_TRUE( 1 == pool->GetActiveNrOfThreads() );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
        ReleaseBlockers();
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Test: Cancelling the first task of a chain cancels the whole chain" )
        try
        {
            ResetCounters();
            CORE::ThreadPoolPtr pool = CreateSingleThreadPool( "CancelTestPoolChain" );

            CORE::CFutureResult running = pool->QueueTask( CCancelTestBlocker::TaskType );
            ASSERT_TRUE( running.HasAFuture() );
            ASSERT_TRUE( WaitForCounter( g_blockersStarted, 1, 5000 ) );

            // a chain of two behind it, neither of which can start
            CChainAccess chain( pool );
            CORE::CFutureResult chainFuture = chain.QueueCallback( QuickChainCallback ).ThenCallback( QuickChainStepCallback );
            ASSERT_TRUE( chainFuture.HasAFuture() );
            CORE::CTaskPtr first = chain.GetFirstTaskPublic();
            CORE::CTaskPtr last = chain.GetLastTaskPublic();
            ASSERT_FALSE( first.IsNULL() );
            ASSERT_FALSE( last.IsNULL() );
            ASSERT_FALSE( first->GetTaskId() == last->GetTaskId() );

            if ( !first.IsNULL() && !last.IsNULL() )
            {
                ASSERT_TRUE( pool->RequestTaskCancellation( first->GetTaskId(), false, false ) );
                ASSERT_TRUE( CORE::TASKSTATUS_CANCELLED == first->GetTaskStatus() );
                ASSERT_TRUE( CORE::TASKSTATUS_CANCELLED == last->GetTaskStatus() );
            }

            ReleaseBlockers();
            running.GetResult( 5000 );
            MT::ThreadDelay( 100 );
            ASSERT_TRUE( 0 == GetCounter( g_quickTasksRun ) );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
        ReleaseBlockers();
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Test: Cancelling a chain whose first task runs ends all its tasks and the pool lets go of them" )
        try
        {
            ResetCounters();
            CORE::ThreadPoolPtr pool = CreateSingleThreadPool( "CancelTestPoolRunningChain" );
            CChainAccess chain( pool );
            CORE::CFutureResult chainFuture = chain.Queue( CCancelTestBlocker::TaskType ).ThenCallback( QuickChainStepCallback );
            CORE::CTaskPtr first = chain.GetFirstTaskPublic();
            CORE::CTaskPtr last = chain.GetLastTaskPublic();
            ASSERT_TRUE( chainFuture.HasAFuture() && !first.IsNULL() && !last.IsNULL() );
            ASSERT_TRUE( WaitForCounter( g_blockersStarted, 1, 5000 ) );
            if ( !first.IsNULL() && !last.IsNULL() )
            {
                ASSERT_TRUE( pool->RequestTaskCancellation( first->GetTaskId(), false, false ) );
                ASSERT_TRUE( WaitUntilPoolHoldsNoTask( pool, 5000 ) );
                ASSERT_TRUE( CORE::TASKSTATUS_CANCELLED == first->GetTaskStatus() );
                ASSERT_TRUE( CORE::TASKSTATUS_CANCELLED == last->GetTaskStatus() );
            }
            ASSERT_TRUE( 0 == GetCounter( g_quickTasksRun ) );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
        ReleaseBlockers();
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Test: Cancelling a chain whose first task was taken from the queue and did not start ends all its tasks and the pool lets go of them" )
        try
        {
            ResetCounters();
            CORE::ThreadPoolPtr pool = CreateSingleThreadPool( "CancelTestPoolChainBeforeStart" );
            CCancellingTestFactory cancellingFactory( pool );
            pool->RegisterTaskConsumerFactory( CCancelledTestBlocker::TaskType, &cancellingFactory );
            {
                CChainAccess chain( pool );
                CORE::CFutureResult chainFuture = chain.Queue( CCancelledTestBlocker::TaskType ).ThenCallback( QuickChainStepCallback );
                CORE::CTaskPtr first = chain.GetFirstTaskPublic();
                CORE::CTaskPtr last = chain.GetLastTaskPublic();
                ASSERT_TRUE( chainFuture.HasAFuture() && !first.IsNULL() && !last.IsNULL() );
                if ( !first.IsNULL() && !last.IsNULL() )
                {
                    cancellingFactory.SetTaskId( first->GetTaskId() );
                    ASSERT_TRUE( WaitUntilPoolHoldsNoTask( pool, 5000 ) );
                    ASSERT_TRUE( CORE::TASKSTATUS_CANCELLED == first->GetTaskStatus() );
                    ASSERT_TRUE( CORE::TASKSTATUS_CANCELLED == last->GetTaskStatus() );
                }
            }
            pool->UnregisterTaskConsumerFactory( CCancelledTestBlocker::TaskType );
            ASSERT_TRUE( 0 == GetCounter( g_blockersStarted ) && 0 == GetCounter( g_quickTasksRun ) );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Test: Cancelling a chain which waits in the queue ends all its tasks and the pool lets go of them" )
        try
        {
            ResetCounters();
            CORE::ThreadPoolPtr pool = CreateSingleThreadPool( "CancelTestPoolQueuedChain" );
            CORE::CFutureResult blocker = pool->QueueTask( CCancelTestBlocker::TaskType );
            ASSERT_TRUE( WaitForCounter( g_blockersStarted, 1, 5000 ) );

            // the order the tasks of a chain are looked at in depends on their addresses: several chains cover both
            for ( UInt32 i=0; i<25; ++i )
            {
                CChainAccess chain( pool );
                CORE::CFutureResult chainFuture = chain.Queue( CCancelTestQuick::TaskType ).ThenCallback( QuickChainStepCallback );
                CORE::CTaskPtr first = chain.GetFirstTaskPublic();
                CORE::CTaskPtr last = chain.GetLastTaskPublic();
                ASSERT_TRUE( chainFuture.HasAFuture() && !first.IsNULL() && !last.IsNULL() );
                if ( !first.IsNULL() && !last.IsNULL() )
                {
                    ASSERT_TRUE( pool->RequestTaskCancellation( first->GetTaskId(), false, false ) );
                    ASSERT_TRUE( CORE::TASKSTATUS_CANCELLED == first->GetTaskStatus() );
                    ASSERT_TRUE( CORE::TASKSTATUS_CANCELLED == last->GetTaskStatus() );
                }
            }

            // a task whose turn has not come: the one before it still runs, and releases the chain when it ends
            for ( UInt32 i=0; i<25; ++i )
            {
                CChainAccess chain( pool );
                CORE::CFutureResult chainFuture = chain.Queue( CCancelTestQuick::TaskType ).ThenCallback( QuickChainStepCallback );
                CORE::CTaskPtr first = chain.GetFirstTaskPublic();
                CORE::CTaskPtr last = chain.GetLastTaskPublic();
                ASSERT_TRUE( chainFuture.HasAFuture() && !first.IsNULL() && !last.IsNULL() );
                if ( !first.IsNULL() && !last.IsNULL() )
                {
                    ASSERT_TRUE( pool->RequestTaskCancellation( last->GetTaskId(), false, false ) );
                    ASSERT_TRUE( CORE::TASKSTATUS_CANCELLED == last->GetTaskStatus() );
                    ASSERT_FALSE( CORE::TaskStatusIsAnEndState( first->GetTaskStatus() ) );
                    CORE::CTaskInfo firstInfo;
                    ASSERT_TRUE( pool->GetTaskInfo( first->GetTaskId(), firstInfo, false, GUCEF_NULL ) );
                }
            }

            ReleaseBlockers();
            ASSERT_TRUE( WaitUntilPoolHoldsNoTask( pool, 5000 ) );
            ASSERT_TRUE( 25 == GetCounter( g_quickTasksRun ) );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
        ReleaseBlockers();
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Test: A task which waits in the queue when all tasks are asked to stop is carried out if the pool accepts new work" )
        try
        {
            ResetCounters();
            CORE::ThreadPoolPtr pool = CreateSingleThreadPool( "CancelTestPoolStopAll" );
            CORE::CFutureResult blocker = pool->QueueTask( CCancelTestBlocker::TaskType );
            ASSERT_TRUE( WaitForCounter( g_blockersStarted, 1, 5000 ) );
            CORE::CFutureResult quick = pool->QueueTask( CCancelTestQuick::TaskType );
            ASSERT_TRUE( quick.HasAFuture() );

            ASSERT_TRUE( pool->RequestAllTasksToStop( false, true, 0 ) );
            ReleaseBlockers();
            ASSERT_TRUE( WaitForCounter( g_quickTasksRun, 1, 5000 ) );
            ASSERT_TRUE( WaitUntilPoolHoldsNoTask( pool, 5000 ) );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
        ReleaseBlockers();
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Test: Cancelling an unknown task or a task which has finished is handled" )
        try
        {
            ResetCounters();
            CORE::ThreadPoolPtr pool = CreateSingleThreadPool( "CancelTestPoolOther" );

            // a task id which does not exist: only a problem if the caller says so
            ASSERT_TRUE( pool->RequestTaskCancellation( 0x7FFFFFF0, false, true ) );
            ASSERT_FALSE( pool->RequestTaskCancellation( 0x7FFFFFF0, false, false ) );

            // a task which is done stays what it is
            CORE::CFutureResult quick = pool->QueueTask( CCancelTestQuick::TaskType );
            ASSERT_TRUE( quick.HasAFuture() );
            CORE::CTaskPtr task = quick.GetResult( 5000 );
            ASSERT_FALSE( task.IsNULL() );
            if ( !task.IsNULL() )
            {
                ASSERT_TRUE( CORE::TASKSTATUS_FINISHED == task->GetTaskStatus() );
                ASSERT_TRUE( quick.RequestCancellation() );
                ASSERT_TRUE( CORE::TASKSTATUS_FINISHED == task->GetTaskStatus() );
            }
            ASSERT_TRUE( 1 == GetCounter( g_quickTasksRun ) );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Test: A factory of task consumers that is unregistered while its tasks run is not used after that, of the task manager and of a pool" )
        try
        {
            for ( UInt32 round=0; round<20; ++round )
            {
                const bool factoryOfPool = 1 == round % 2;
                {
                    MT::CScopeMutex lock( g_cancelTestLock );
                    g_factoryTestTasksStarted = 0;
                }
                TFactoryTestFactory* factory = GUCEF_NEW TFactoryTestFactory();
                CORE::ThreadPoolPtr pool = taskManager.GetOrCreateThreadPool( "CancelTestPoolFactory" );
                pool->SetDesiredMinNrOfWorkerThreads( 2 );
                pool->SetDesiredMaxTotalNrOfThreads( 2 );
                if ( factoryOfPool )
                    pool->RegisterTaskConsumerFactory( CFactoryTestConsumer::TaskType, factory );
                else
                    taskManager.RegisterTaskConsumerFactory( CFactoryTestConsumer::TaskType, factory );

                CORE::CFutureResult first = pool->QueueTask( CFactoryTestConsumer::TaskType );
                CORE::CFutureResult second = pool->QueueTask( CFactoryTestConsumer::TaskType );
                ASSERT_TRUE( WaitForCounter( g_factoryTestTasksStarted, 2, 5000 ) );
                ASSERT_TRUE( 2 == GetCounter( g_factoryTestConsumersAlive ) );

                if ( factoryOfPool )
                    pool->UnregisterTaskConsumerFactory( CFactoryTestConsumer::TaskType );
                else
                    taskManager.UnregisterTaskConsumerFactory( CFactoryTestConsumer::TaskType );

                // the consumers are destroyed by the factory: none may be left when the owner of the factory goes on to destroy it
                const UInt32 alive = GetCounter( g_factoryTestConsumersAlive );
                ASSERT_TRUE( 0 == alive );
                ASSERT_TRUE( first.IsReady() && second.IsReady() );
                if ( 0 == alive )
                    GUCEF_DELETE factory;
                else
                {
                    pool->RequestAllThreadsToStop( true, false, 5000 );
                    break;
                }

                // the threads of the pool are free for other work
                CORE::CFutureResult next = pool->QueueTask( CCancelTestQuick::TaskType );
                CORE::CTaskPtr nextTask = next.GetResult( 5000 );
                ASSERT_TRUE( !nextTask.IsNULL() && CORE::TASKSTATUS_FINISHED == nextTask->GetTaskStatus() );
            }
            taskManager.UnregisterThreadPool( "CancelTestPoolFactory" );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Test: A pool that stops while tasks start leaves no task consumer behind" )
        try
        {
            TFactoryTestFactory factory;
            const CORE::CString poolName( "CancelTestPoolStopWhileStarting" );
            for ( UInt32 round=0; round<30; ++round )
            {
                CORE::ThreadPoolPtr pool = taskManager.GetOrCreateThreadPool( poolName );
                pool->RegisterTaskConsumerFactory( CFactoryTestConsumer::TaskType, &factory );
                CORE::CFutureResult futures[ 4 ] = { CORE::CFutureResult( CORE::TASKSTATUS_UNDEFINED ), CORE::CFutureResult( CORE::TASKSTATUS_UNDEFINED ),
                                                     CORE::CFutureResult( CORE::TASKSTATUS_UNDEFINED ), CORE::CFutureResult( CORE::TASKSTATUS_UNDEFINED ) };
                for ( UInt32 i=0; i<4; ++i )
                    futures[ i ] = pool->StartTask( CFactoryTestConsumer::TaskType );
                if ( 0 == round % 3 )
                    futures[ 0 ].RequestCancellation();
                if ( 0 == round % 2 )
                    taskManager.UnregisterThreadPool( poolName );
                else
                {
                    pool->RequestAllThreadsToStop( true, false, 5000 );
                    taskManager.UnregisterThreadPool( poolName );
                }
                for ( UInt32 i=0; i<4; ++i )
                    ASSERT_TRUE( futures[ i ].IsReady() );
            }
            MT::PrecisionDelay( 100 );
            ASSERT_TRUE( 0 == GetCounter( g_factoryTestConsumersAlive ) );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Test: A queued task whose type has no factory ends with an error and the tasks after it are carried out" )
        try
        {
            ResetCounters();
            CORE::ThreadPoolPtr pool = CreateSingleThreadPool( "CancelTestPoolNoFactory" );
            CORE::CFutureResult unknown = pool->QueueTask( "CancelTestTypeWithoutFactory" );
            CORE::CFutureResult next = pool->QueueTask( CCancelTestQuick::TaskType );
            CORE::CTaskPtr nextTask = next.GetResult( 5000 );
            ASSERT_TRUE( !nextTask.IsNULL() && CORE::TASKSTATUS_FINISHED == nextTask->GetTaskStatus() );
            ASSERT_TRUE( unknown.Await( 5000 ).IsReady() );
            CORE::CTaskPtr unknownTask = unknown.GetResult( 1000 );
            ASSERT_TRUE( !unknownTask.IsNULL() && CORE::TASKSTATUS_TASKTYPE_INVALID == unknownTask->GetTaskStatus() );
            ASSERT_TRUE( pool->WaitForAllTasksToFinish( 5000 ) );
            ASSERT_TRUE( 1 == GetCounter( g_quickTasksRun ) );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Test: A queued task whose factory throws ends with an error, the tasks after it are carried out and the factory can be unregistered" )
        try
        {
            ResetCounters();
            CThrowingTestFactory throwingFactory;
            const CORE::CString throwingType( "CancelTestThrowingFactory" );
            CORE::ThreadPoolPtr pool = CreateSingleThreadPool( "CancelTestPoolThrowingFactory" );
            pool->RegisterTaskConsumerFactory( throwingType, &throwingFactory );
            CORE::CFutureResult throwing = pool->QueueTask( throwingType );
            CORE::CFutureResult next = pool->QueueTask( CCancelTestQuick::TaskType );
            CORE::CTaskPtr nextTask = next.GetResult( 5000 );
            ASSERT_TRUE( !nextTask.IsNULL() && CORE::TASKSTATUS_FINISHED == nextTask->GetTaskStatus() );
            CORE::CTaskPtr throwingTask = throwing.GetResult( 5000 );
            ASSERT_TRUE( !throwingTask.IsNULL() && CORE::TASKSTATUS_SETUP_FAILED == throwingTask->GetTaskStatus() );
            pool->UnregisterTaskConsumerFactory( throwingType );
            ASSERT_TRUE( pool->WaitForAllTasksToFinish( 5000 ) );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Test: The cancelled status can be converted to and from text" )
        try
        {
            ASSERT_TRUE( CORE::CString( "CANCELLED" ) == CORE::TaskStatusToTaskStatusString( CORE::TASKSTATUS_CANCELLED ) );
            ASSERT_TRUE( CORE::TASKSTATUS_CANCELLED == CORE::TaskStatusStringToTaskStatus( "CANCELLED" ) );
            ASSERT_TRUE( CORE::TaskStatusIsAnEndState( CORE::TASKSTATUS_CANCELLED ) );
            ASSERT_FALSE( CORE::TaskStatusIsAnError( CORE::TASKSTATUS_CANCELLED ) );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Test: A thread pool made on a worker thread while the main thread pulses does not block the other users of the task manager" )
        try
        {
            // the main thread notifies the observers of the pulse generator (it holds its notification lock) when a task makes a
            // new pool, which subscribes to that pulse generator: the task manager must not be locked while the pool is made,
            // or the main thread blocks on it as soon as it asks the task manager for a pool
            taskManager.GetOrCreateThreadPool( "PoolCreationTestExisting" );
            CORE::PulseGeneratorPtr pulseGenerator = CORE::CCoreGlobal::Instance()->GetPulseGenerator();
            CORE::CNotifierScopeLock* pulseLock = GUCEF_NEW CORE::CNotifierScopeLock( pulseGenerator.GetPointerAlways() );
            CPoolCreatorThread creator( "PoolCreationTestNew" );
            ASSERT_TRUE( creator.Activate( GUCEF_NULL, 0, 0 ) );
            MT::PrecisionDelay( 300 );
            CPoolCreatorThread finder( "PoolCreationTestExisting" );
            ASSERT_TRUE( finder.Activate( GUCEF_NULL, 0, 0 ) );
            const bool notBlocked = WaitUntilDone( finder, 3000 );
            GUCEF_DELETE pulseLock;

            ASSERT_TRUE( notBlocked );
            ASSERT_TRUE( WaitUntilDone( creator, 70000 ) && WaitUntilDone( finder, 70000 ) );
            ASSERT_FALSE( taskManager.GetThreadPool( "PoolCreationTestNew" ).IsNULL() );
            taskManager.UnregisterThreadPool( "PoolCreationTestNew" );
            taskManager.UnregisterThreadPool( "PoolCreationTestExisting" );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    ReleaseBlockers();
    taskManager.UnregisterTaskConsumerFactory( CCancelTestBlocker::TaskType );
    taskManager.UnregisterTaskConsumerFactory( CCancelTestQuick::TaskType );

    CORE::CLogStreamScope::FlushLogs();
    GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "ALL thread pool cancellation TESTS COMPLETED" );
}

/*-------------------------------------------------------------------------*/

static MT::CTAtomic< UInt32 > g_chainGateRunning( 0 );
static MT::CTAtomic< UInt32 > g_chainGateOpen( 0 );

/** The first task of a chain which runs until the test opens the gate */
static int
GateChainCallback( void )
{
    g_chainGateRunning.Store( 1 );
    for ( UInt32 waited=0; 0 == g_chainGateOpen.Load() && waited<20000; ++waited )
        MT::PrecisionDelay( 1 );
    return 1;
}

static int
ThrowingChainCallback( void )
{
    throw std::runtime_error( "ThrowingChainCallback" );
}

/*-------------------------------------------------------------------------*/

static void
ResetChainGate( void )
{
    g_chainGateRunning.Store( 0 );
    g_chainGateOpen.Store( 0 );
}

/*-------------------------------------------------------------------------*/

static bool
WaitForValue( const MT::CTAtomic< UInt32 >& value, UInt32 timeoutInMs )
{
    for ( UInt32 waited=0; 0 == value.Load() && waited<timeoutInMs; ++waited )
        MT::PrecisionDelay( 1 );
    return 0 != value.Load();
}

/*-------------------------------------------------------------------------*/

static bool
WaitForTaskEnd( const CORE::CTaskPtr& task, UInt32 timeoutInMs )
{
    for ( UInt32 waited=0; !task->IsTaskInEndState() && waited<timeoutInMs; ++waited )
        MT::PrecisionDelay( 1 );
    return task->IsTaskInEndState();
}

/*-------------------------------------------------------------------------*/

/** Whether the pool lets go of the task with the given id within the time */
static bool
WaitUntilPoolLetsGoOfTask( const CORE::ThreadPoolPtr& pool, UInt32 taskId, UInt32 timeoutInMs )
{
    for ( UInt32 waited=0; ; ++waited )
    {
        CORE::CTaskInfo taskInfo;
        if ( !pool->GetTaskInfo( taskId, taskInfo, false, GUCEF_NULL ) )
            return true;
        if ( waited >= timeoutInMs )
            return false;
        MT::PrecisionDelay( 1 );
    }
}

/*-------------------------------------------------------------------------*/

/** Does its work once on a thread of its own */
class CChainTestThread : public MT::CActiveObject
{
    public:

    CChainTestThread( void ) : MT::CActiveObject(), m_done( 0 ) {}

    virtual ~CChainTestThread() {}

    bool WaitUntilDone( UInt32 timeoutInMs ) const { return WaitForValue( m_done, timeoutInMs ); }

    virtual const MT::CILockable* AsLockable( void ) const GUCEF_VIRTUAL_OVERRIDE { return GUCEF_NULL; }

    protected:

    virtual void DoWork( void ) = 0;

    virtual bool OnThreadStart( void* taskdata ) GUCEF_VIRTUAL_OVERRIDE { return true; }

    virtual bool OnThreadCycle( void* taskdata ) GUCEF_VIRTUAL_OVERRIDE
    {GUCEF_TRACE;

        DoWork();
        m_done.Store( 1 );
        return true;
    }

    private:

    MT::CTAtomic< UInt32 > m_done;
};

/*-------------------------------------------------------------------------*/

/** Cancels a task */
class CTaskCancellingThread : public CChainTestThread
{
    public:

    CTaskCancellingThread( const CORE::ThreadPoolPtr& pool, UInt32 taskId ) : CChainTestThread(), m_pool( pool ), m_taskId( taskId ) {}
    virtual ~CTaskCancellingThread() { Deactivate( false, true ); }

    protected:

    virtual void DoWork( void ) GUCEF_VIRTUAL_OVERRIDE { m_pool->RequestTaskCancellation( m_taskId, false, false ); }

    private:

    CORE::ThreadPoolPtr m_pool;
    UInt32 m_taskId;
};

/*-------------------------------------------------------------------------*/

/** Cancels whatever task the pool has, until it is told to stop */
class CAnyTaskCancellingThread : public CChainTestThread
{
    public:

    CAnyTaskCancellingThread( const CORE::ThreadPoolPtr& pool, MT::CTAtomic< UInt32 >& stop ) : CChainTestThread(), m_pool( pool ), m_stop( stop ) {}
    virtual ~CAnyTaskCancellingThread() { Deactivate( false, true ); }

    protected:

    virtual void DoWork( void ) GUCEF_VIRTUAL_OVERRIDE
    {GUCEF_TRACE;

        for ( UInt32 n=0; 0 == m_stop.Load(); ++n )
        {
            CORE::CThreadPool::TTaskIdVector taskIds;
            m_pool->GetAllTaskIdsForTasksWithWork( taskIds, true );
            if ( !taskIds.empty() )
                m_pool->RequestTaskCancellation( taskIds[ n % taskIds.size() ], false, true );
        }
    }

    private:

    CORE::ThreadPoolPtr m_pool;
    MT::CTAtomic< UInt32 >& m_stop;
};

/*-------------------------------------------------------------------------*/

/** Makes chains of two and three tasks, queued or started, and cancels one of the tasks of most of them */
class CChainMakingThread : public CChainTestThread
{
    public:

    CChainMakingThread( const CORE::ThreadPoolPtr& pool, UInt32 seed, UInt32 chainCount, bool cancelChains )
        : CChainTestThread()
        , m_pool( pool )
        , m_random( seed )
        , m_chainCount( chainCount )
        , m_cancelChains( cancelChains )
        , m_lastTasks()
    {}
    virtual ~CChainMakingThread() { Deactivate( false, true ); }

    /** the last task of every chain that was made; to be asked for once the thread is done */
    const CORE::CTask::TTaskPtrVector& GetLastTasks( void ) const { return m_lastTasks; }

    protected:

    virtual void DoWork( void ) GUCEF_VIRTUAL_OVERRIDE
    {GUCEF_TRACE;

        for ( UInt32 n=0; n<m_chainCount; ++n )
        {
            CChainAccess chain( m_pool );
            if ( 0 == NextRandom() % 8 )
                chain.Start( CCancelTestQuick::TaskType );
            else
                chain.QueueCallback( QuickChainCallback );
            CORE::CTaskPtr tasks[ 3 ];
            UInt32 taskCount = 0;
            tasks[ taskCount++ ] = chain.GetLastTaskPublic();
            chain.ThenCallback( QuickChainStepCallback );
            tasks[ taskCount++ ] = chain.GetLastTaskPublic();
            if ( 0 != NextRandom() % 2 )
            {
                chain.ThenCallback( QuickChainStepCallback );
                tasks[ taskCount++ ] = chain.GetLastTaskPublic();
            }
            CORE::CFutureResult chainFuture = chain.Submit();
            m_lastTasks.push_back( tasks[ taskCount-1 ] );

            if ( m_cancelChains && 0 != NextRandom() % 8 )
            {
                volatile UInt32 spin = NextRandom() % 4096;
                while ( spin > 0 )
                    spin = spin - 1;
                m_pool->RequestTaskCancellation( tasks[ NextRandom() % taskCount ]->GetTaskId(), false, true );
            }
        }
    }

    private:

    UInt32 NextRandom( void )
    {
        m_random = m_random * 1103515245 + 12345;
        return ( m_random >> 16 ) & 0x7FFF;
    }

    CORE::ThreadPoolPtr m_pool;
    UInt32 m_random;
    UInt32 m_chainCount;
    bool m_cancelChains;
    CORE::CTask::TTaskPtrVector m_lastTasks;
};

/*-------------------------------------------------------------------------*/

/** The number of tasks that did not end within the time */
static UInt32
CountTasksThatDoNotEnd( const CORE::CTask::TTaskPtrVector& tasks, UInt32 timeoutInMs )
{
    UInt32 notEnded = 0;
    for ( UInt32 i=0; i<(UInt32) tasks.size(); ++i )
    {
        if ( !WaitForTaskEnd( tasks[ i ], 0 == notEnded ? timeoutInMs : 0 ) )
        {
            ++notEnded;
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "ThreadPoolChains: task " << tasks[ i ]->GetTaskId() << " did not end, its status is " << tasks[ i ]->GetTaskStatusString() );
        }
    }
    return notEnded;
}

/*-------------------------------------------------------------------------*/

void
PerformThreadPoolChainTests( void )
{GUCEF_TRACE;

    GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "COMMENCING thread pool chain TESTS" );

    GUCEF_TESTFW_SUITE_SCOPE( "ThreadPoolChains" );

    typedef CORE::CTFactory< CORE::CTaskConsumer, CCancelTestBlocker, MT::CMutex > TBlockerFactory;
    typedef CORE::CTFactory< CORE::CTaskConsumer, CCancelTestQuick, MT::CMutex > TQuickFactory;
    TBlockerFactory blockerFactory;
    TQuickFactory quickFactory;
    CORE::CTaskManager& taskManager = CORE::CCoreGlobal::Instance()->GetTaskManager();
    taskManager.RegisterTaskConsumerFactory( CCancelTestBlocker::TaskType, &blockerFactory );
    taskManager.RegisterTaskConsumerFactory( CCancelTestQuick::TaskType, &quickFactory );

    GUCEF_TESTFW_TESTCASE( "Test: A chain whose first task ends and whose second task is queued while the first is being cancelled is let go of by the pool" )
        try
        {
            ResetCounters();
            ResetChainGate();
            CORE::ThreadPoolPtr pool = CreateSingleThreadPool( "ChainTestPoolCancelWhileEnding" );
            CChainAccess chain( pool );
            CORE::CTaskPtr tasks[ 3 ];
            chain.QueueCallback( GateChainCallback );
            tasks[ 0 ] = chain.GetLastTaskPublic();
            chain.ThenCallback( QuickChainStepCallback );
            tasks[ 1 ] = chain.GetLastTaskPublic();
            chain.ThenCallback( QuickChainStepCallback );
            tasks[ 2 ] = chain.GetLastTaskPublic();
            CORE::CFutureResult chainFuture = chain.Submit();
            ASSERT_TRUE( chainFuture.HasAFuture() );
            ASSERT_TRUE( WaitForValue( g_chainGateRunning, 5000 ) );

            // the only thread carries this one out after the first task of the chain: the second one stays in the queue
            CORE::CFutureResult blocker = pool->QueueTask( CCancelTestBlocker::TaskType );

            const UInt32 referencesBefore = tasks[ 2 ].GetReferenceCount();
            CTaskCancellingThread canceller( pool, tasks[ 0 ]->GetTaskId() );
            bool cancellerHoldsTheChain = false;
            {
                // The cancellation finds the first task running, collects the tasks after it (seen by the references to the
                // last one) and then waits at the lock of the last task: it goes on once the first task has ended
                MT::CObjectScopeLock lastTaskLock( tasks[ 2 ]->AsLockable() );
                ASSERT_TRUE( canceller.Activate( GUCEF_NULL, 0, 0 ) );
                for ( UInt32 waited=0; !cancellerHoldsTheChain && waited<5000; ++waited )
                {
                    cancellerHoldsTheChain = tasks[ 2 ].GetReferenceCount() > referencesBefore;
                    if ( !cancellerHoldsTheChain )
                        MT::PrecisionDelay( 1 );
                }
                g_chainGateOpen.Store( 1 );
                ASSERT_TRUE( WaitForCounter( g_blockersStarted, 1, 5000 ) );
            }
            ASSERT_TRUE( cancellerHoldsTheChain );
            ASSERT_TRUE( canceller.WaitUntilDone( 5000 ) );

            ASSERT_TRUE( CORE::TASKSTATUS_FINISHED == tasks[ 0 ]->GetTaskStatus() );
            ASSERT_TRUE( CORE::TASKSTATUS_CANCELLED == tasks[ 1 ]->GetTaskStatus() );
            ASSERT_TRUE( CORE::TASKSTATUS_CANCELLED == tasks[ 2 ]->GetTaskStatus() );
            for ( UInt32 i=0; i<3; ++i )
                ASSERT_TRUE( WaitUntilPoolLetsGoOfTask( pool, tasks[ i ]->GetTaskId(), 1000 ) );
            ReleaseBlockers();
            ASSERT_TRUE( WaitUntilPoolHoldsNoTask( pool, 1000 ) );
            ASSERT_TRUE( 0 == GetCounter( g_quickTasksRun ) );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
        g_chainGateOpen.Store( 1 );
        ReleaseBlockers();
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Test: A task that was cancelled before its turn stays cancelled when the task before it starts" )
        try
        {
            ResetCounters();
            ResetChainGate();
            CORE::ThreadPoolPtr pool = CreateSingleThreadPool( "ChainTestPoolStaysCancelled" );
            CORE::CFutureResult blocker = pool->QueueTask( CCancelTestBlocker::TaskType );
            ASSERT_TRUE( WaitForCounter( g_blockersStarted, 1, 5000 ) );
            CChainAccess chain( pool );
            CORE::CFutureResult chainFuture = chain.QueueCallback( GateChainCallback ).ThenCallback( QuickChainStepCallback );
            CORE::CTaskPtr last = chain.GetLastTaskPublic();
            ASSERT_TRUE( pool->RequestTaskCancellation( last->GetTaskId(), false, false ) );
            ASSERT_TRUE( CORE::TASKSTATUS_CANCELLED == last->GetTaskStatus() );

            ReleaseBlockers();
            ASSERT_TRUE( WaitForValue( g_chainGateRunning, 5000 ) );
            ASSERT_TRUE( CORE::TASKSTATUS_CANCELLED == last->GetTaskStatus() );
            g_chainGateOpen.Store( 1 );
            ASSERT_TRUE( WaitUntilPoolHoldsNoTask( pool, 5000 ) );
            ASSERT_TRUE( CORE::TASKSTATUS_CANCELLED == last->GetTaskStatus() );
            ASSERT_TRUE( 0 == GetCounter( g_quickTasksRun ) );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
        g_chainGateOpen.Store( 1 );
        ReleaseBlockers();
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Test: The tasks after a task that ends with an exception end and the pool lets go of the chain" )
        try
        {
            ResetCounters();
            CORE::ThreadPoolPtr pool = CreateSingleThreadPool( "ChainTestPoolException" );
            CChainAccess chain( pool );
            CORE::CFutureResult chainFuture = chain.QueueCallback( ThrowingChainCallback ).ThenCallback( QuickChainStepCallback );
            CORE::CTaskPtr first = chain.GetFirstTaskPublic();
            CORE::CTaskPtr last = chain.GetLastTaskPublic();
            ASSERT_TRUE( WaitForTaskEnd( last, 2000 ) );
            ASSERT_TRUE( CORE::TASKSTATUS_EXCEPTION_DURING_RUN == first->GetTaskStatus() );
            ASSERT_TRUE( CORE::TASKSTATUS_CHAIN_PREREQ_FAILED == last->GetTaskStatus() );
            ASSERT_TRUE( WaitUntilPoolHoldsNoTask( pool, 2000 ) );
            ASSERT_TRUE( 0 == GetCounter( g_quickTasksRun ) );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Test: The last task of a started chain is cancelled at once while the first one runs" )
        try
        {
            ResetCounters();
            CORE::ThreadPoolPtr pool = CreateSingleThreadPool( "ChainTestPoolStarted" );
            CChainAccess chain( pool );
            chain.Start( CCancelTestBlocker::TaskType );
            chain.ThenCallback( QuickChainStepCallback );
            chain.ThenCallback( QuickChainStepCallback );
            CORE::CTaskPtr last = chain.GetLastTaskPublic();
            CORE::CFutureResult chainFuture = chain.Submit();
            ASSERT_TRUE( chainFuture.HasAFuture() );
            ASSERT_TRUE( WaitForCounter( g_blockersStarted, 1, 5000 ) );
            ASSERT_TRUE( CORE::TASKSTATUS_CHAIN_PREREQ_QUEUED == last->GetTaskStatus() );
            ASSERT_TRUE( pool->RequestTaskCancellation( last->GetTaskId(), false, false ) );
            ASSERT_TRUE( CORE::TASKSTATUS_CANCELLED == last->GetTaskStatus() );

            // the task before it still has its turn
            ReleaseBlockers();
            ASSERT_TRUE( WaitUntilPoolHoldsNoTask( pool, 5000 ) );
            ASSERT_TRUE( 1 == GetCounter( g_quickTasksRun ) );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
        ReleaseBlockers();
    GUCEF_TESTFW_TESTCASE_END

    ReleaseBlockers();
    taskManager.UnregisterTaskConsumerFactory( CCancelTestBlocker::TaskType );
    taskManager.UnregisterTaskConsumerFactory( CCancelTestQuick::TaskType );

    CORE::CLogStreamScope::FlushLogs();
    GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "ALL thread pool chain TESTS COMPLETED" );
}

/*-------------------------------------------------------------------------*/

void
PerformThreadPoolChainStressTests( void )
{GUCEF_TRACE;

    GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "COMMENCING thread pool chain stress TESTS" );

    GUCEF_TESTFW_SUITE_SCOPE( "ThreadPoolChainStress" );

    typedef CORE::CTFactory< CORE::CTaskConsumer, CCancelTestQuick, MT::CMutex > TQuickFactory;
    TQuickFactory quickFactory;
    CORE::CTaskManager& taskManager = CORE::CCoreGlobal::Instance()->GetTaskManager();
    taskManager.RegisterTaskConsumerFactory( CCancelTestQuick::TaskType, &quickFactory );

    GUCEF_TESTFW_TESTCASE( "Test: Every chain ends and is let go of when its tasks are cancelled from several threads while they are made, run and end" )
        try
        {
            ResetCounters();
            CORE::ThreadPoolPtr pool = taskManager.GetOrCreateThreadPool( "ChainTestPoolStress" );
            pool->SetDesiredMaxTotalNrOfThreads( 3 );
            MT::CTAtomic< UInt32 > stopCancelling( 0 );
            {
                CChainMakingThread makerA( pool, 1 + (UInt32) MT::PrecisionTickCount(), 1500, true );
                CChainMakingThread makerB( pool, 2 + (UInt32) MT::PrecisionTickCount(), 1500, true );
                CAnyTaskCancellingThread canceller( pool, stopCancelling );
                ASSERT_TRUE( canceller.Activate( GUCEF_NULL, 0, 0 ) );
                ASSERT_TRUE( makerA.Activate( GUCEF_NULL, 0, 0 ) && makerB.Activate( GUCEF_NULL, 0, 0 ) );
                ASSERT_TRUE( makerA.WaitUntilDone( 60000 ) && makerB.WaitUntilDone( 60000 ) );
                stopCancelling.Store( 1 );
                ASSERT_TRUE( canceller.WaitUntilDone( 10000 ) );
                ASSERT_TRUE( 0 == CountTasksThatDoNotEnd( makerA.GetLastTasks(), 10000 ) );
                ASSERT_TRUE( 0 == CountTasksThatDoNotEnd( makerB.GetLastTasks(), 10000 ) );
                ASSERT_TRUE( WaitUntilPoolHoldsNoTask( pool, 5000 ) );
            }
            taskManager.UnregisterThreadPool( "ChainTestPoolStress" );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Test: Every chain made while the pool shuts down ends" )
        try
        {
            ResetCounters();
            UInt32 notEnded = 0;
            for ( UInt32 round=0; round<20; ++round )
            {
                CORE::ThreadPoolPtr pool = taskManager.GetOrCreateThreadPool( "ChainTestPoolShutdown" );
                pool->SetDesiredMaxTotalNrOfThreads( 2 );
                CChainMakingThread maker( pool, round, 100, 0 == round % 2 );
                ASSERT_TRUE( maker.Activate( GUCEF_NULL, 0, 0 ) );
                for ( UInt32 waited=0; GetCounter( g_quickTasksRun ) < 10 * ( round + 1 ) && waited<200; ++waited )
                    MT::PrecisionDelay( 1 );
                taskManager.UnregisterThreadPool( "ChainTestPoolShutdown" );
                ASSERT_TRUE( maker.WaitUntilDone( 20000 ) );

                // a chain the pool refused has no future and keeps the status of the refusal
                const CORE::CTask::TTaskPtrVector& lastTasks = maker.GetLastTasks();
                CORE::CTask::TTaskPtrVector acceptedTasks;
                for ( UInt32 i=0; i<(UInt32) lastTasks.size(); ++i )
                {
                    if ( !lastTasks[ i ]->IsTaskInErrorState() )
                        acceptedTasks.push_back( lastTasks[ i ] );
                }
                notEnded += CountTasksThatDoNotEnd( acceptedTasks, 0 == notEnded ? 2000 : 0 );
            }
            ASSERT_TRUE( 0 == notEnded );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    taskManager.UnregisterTaskConsumerFactory( CCancelTestQuick::TaskType );

    CORE::CLogStreamScope::FlushLogs();
    GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "ALL thread pool chain stress TESTS COMPLETED" );
}

/*-------------------------------------------------------------------------*/
