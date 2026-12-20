/*
 *  gucefCORE_TestApp: GUCEF test application for the CORE module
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

#include <exception>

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

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_MT_CTATOMIC_H
#include "gucefMT_CTAtomic.h"
#define GUCEF_MT_CTATOMIC_H
#endif /* GUCEF_MT_CTATOMIC_H ? */

#ifndef GUCEF_MT_DVMTOSWRAP_H
#include "gucefMT_dvmtoswrap.h"
#define GUCEF_MT_DVMTOSWRAP_H
#endif /* GUCEF_MT_DVMTOSWRAP_H ? */

#ifndef GUCEF_TEST_FRAMEWORK_H
#include "gucef_test_framework.h"
#define GUCEF_TEST_FRAMEWORK_H
#endif /* GUCEF_TEST_FRAMEWORK_H ? */

#include "TestThreadPoolSizing.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      MACROS                                                             //
//                                                                         //
//-------------------------------------------------------------------------*/

#define ERRORHERE       GUCEF_TESTFW_ERRORHERE
#define ASSERT_TRUE(t)  GUCEF_TESTFW_ASSERT_TRUE(t)
#define REQUIRE_TRUE(t)  do { if ( !(t) ) { ::GUCEF::TESTFW::CTestContext::Instance().RecordFailure( #t, __FILE__, __LINE__ ); throw std::exception(); } } while ( 0 )

using namespace GUCEF;
using namespace GUCEF::CORE;

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

const UInt32 g_awaitTaskMs = 2000;

MT::CTAtomic< UInt32 > g_sizingRuns( 0 );
MT::CTAtomic< UInt64 > g_sizingLastWorker( 0 );
MT::CTAtomic< UInt32 > g_blockersRunning( 0 );
MT::CTAtomic< UInt32 > g_blockersMaxRunning( 0 );
MT::CTAtomic< bool > g_blockersRelease( false );

/*-------------------------------------------------------------------------*/

/** A task that does nothing but note that it ran and on which thread */
class CSizingQuickTask : public CTaskConsumer
{
    public:

    static const CString TaskType;

    CSizingQuickTask( void ) : CTaskConsumer() {}
    virtual ~CSizingQuickTask() {}

    virtual CString GetType( void ) const GUCEF_VIRTUAL_OVERRIDE { return TaskType; }
    virtual const CString& GetClassTypeName( void ) const GUCEF_VIRTUAL_OVERRIDE { return TaskType; }
    virtual bool OnTaskCycle( CTaskPtr task ) GUCEF_VIRTUAL_OVERRIDE
    {
        g_sizingLastWorker.Store( (UInt64) reinterpret_cast< size_t >( GetTaskDelegator().GetPointerAlways() ) );
        g_sizingRuns.FetchAdd( 1 );
        return true;
    }
    virtual void OnTaskEnded( CTaskPtr task, bool wasForced ) GUCEF_VIRTUAL_OVERRIDE { CTaskConsumer::OnTaskEnded( task, wasForced ); }
};

const CString CSizingQuickTask::TaskType = "GUCEF::CORE::TestThreadPoolSizing::QuickTask";

typedef CTFactory< CTaskConsumer, CSizingQuickTask, MT::CMutex > TSizingQuickTaskFactory;

/*-------------------------------------------------------------------------*/

/** A task whose type is not known at first, which makes its setup fail */
class CSizingLateTypeTask : public CTaskConsumer
{
    public:

    CSizingLateTypeTask( void ) : CTaskConsumer(), m_type() {}
    virtual ~CSizingLateTypeTask() {}

    void SetType( const CString& type ) { m_type = type; }

    virtual CString GetType( void ) const GUCEF_VIRTUAL_OVERRIDE { return m_type; }
    virtual const CString& GetClassTypeName( void ) const GUCEF_VIRTUAL_OVERRIDE { return CSizingQuickTask::TaskType; }
    virtual bool OnTaskCycle( CTaskPtr task ) GUCEF_VIRTUAL_OVERRIDE
    {
        g_sizingRuns.FetchAdd( 1 );
        return true;
    }
    virtual void OnTaskEnded( CTaskPtr task, bool wasForced ) GUCEF_VIRTUAL_OVERRIDE { CTaskConsumer::OnTaskEnded( task, wasForced ); }

    private:

    CString m_type;
};

/*-------------------------------------------------------------------------*/

/** A task that holds its worker until it is released, and notes how many of them run at the same time */
class CSizingBlockerTask : public CTaskConsumer
{
    public:

    static const CString TaskType;

    CSizingBlockerTask( void ) : CTaskConsumer() {}
    virtual ~CSizingBlockerTask() {}

    virtual CString GetType( void ) const GUCEF_VIRTUAL_OVERRIDE { return TaskType; }
    virtual const CString& GetClassTypeName( void ) const GUCEF_VIRTUAL_OVERRIDE { return TaskType; }
    virtual bool OnTaskCycle( CTaskPtr task ) GUCEF_VIRTUAL_OVERRIDE
    {
        const UInt32 running = g_blockersRunning.FetchAdd( 1 ) + 1;
        UInt32 maxRunning = g_blockersMaxRunning.Load();
        while ( running > maxRunning && !g_blockersMaxRunning.CompareExchangeStrong( maxRunning, running ) )
        {
        }
        while ( !g_blockersRelease.Load() )
            MT::ThreadDelay( 1 );
        g_blockersRunning.FetchSub( 1 );
        return true;
    }
    virtual void OnTaskEnded( CTaskPtr task, bool wasForced ) GUCEF_VIRTUAL_OVERRIDE { CTaskConsumer::OnTaskEnded( task, wasForced ); }
};

const CString CSizingBlockerTask::TaskType = "GUCEF::CORE::TestThreadPoolSizing::BlockerTask";

typedef CTFactory< CTaskConsumer, CSizingBlockerTask, MT::CMutex > TSizingBlockerTaskFactory;

/*-------------------------------------------------------------------------*/

bool
WaitForFuture( const CFutureResult& future, UInt32 timeoutInMs )
{
    for ( UInt32 waited=0; waited<timeoutInMs; waited += 2 )
    {
        if ( future.IsReady() )
            return true;
        MT::ThreadDelay( 2 );
    }
    return future.IsReady();
}

/*-------------------------------------------------------------------------*/

/** Queues a quick task and waits for it: true when it ran within the time */
bool
QueueQuickTaskAndWait( ThreadPoolPtr& pool, UInt32 timeoutInMs )
{
    const UInt32 runsBefore = g_sizingRuns.Load();
    CFutureResult future = pool->QueueTask( CSizingQuickTask::TaskType );
    if ( !future.HasAFuture() )
        return false;
    return WaitForFuture( future, timeoutInMs ) && g_sizingRuns.Load() == runsBefore + 1;
}

}

/*-------------------------------------------------------------------------*/

void
PerformThreadPoolSizingTests( void )
{GUCEF_TRACE;

    GUCEF_LOG( LOGLEVEL_NORMAL, "COMMENCING ThreadPoolSizing TESTS" );

    GUCEF_TESTFW_SUITE_SCOPE( "ThreadPoolSizing" );

    CTaskManager& taskManager = CCoreGlobal::Instance()->GetTaskManager();

    GUCEF_TESTFW_TESTCASE( "A pool without a maximum that is told its minimum again keeps its worker: setting the minimum to 0 and then 1 asks no worker to deactivate, and the next queued task runs on that same worker" )
        try
        {
            TSizingQuickTaskFactory factory;
            taskManager.RegisterTaskConsumerFactory( CSizingQuickTask::TaskType, &factory );
            const char* poolName = "gucefCORE_TestApp.ThreadPoolSizing.MinFloor";
            ThreadPoolPtr pool = taskManager.GetOrCreateThreadPool( poolName );
            REQUIRE_TRUE( !pool.IsNULL() );
            REQUIRE_TRUE( pool->GetDesiredMaxTotalNrOfThreads() < 0 );

            REQUIRE_TRUE( QueueQuickTaskAndWait( pool, g_awaitTaskMs ) );
            REQUIRE_TRUE( 1 == pool->GetActiveNrOfWorkerThreads() );
            const UInt64 firstWorker = g_sizingLastWorker.Load();

            pool->SetDesiredMinNrOfWorkerThreads( 0 );
            pool->SetDesiredMinNrOfWorkerThreads( 1 );
            MT::ThreadDelay( 100 );
            ASSERT_TRUE( 1 == pool->GetActiveNrOfWorkerThreads() );
            ASSERT_TRUE( 1 == pool->GetDesiredMinNrOfWorkerThreads() );

            // without a maximum there is no excess, the minimum is a floor
            pool->SetDesiredMinNrOfWorkerThreads( 0 );
            MT::ThreadDelay( 100 );
            ASSERT_TRUE( 1 == pool->GetActiveNrOfWorkerThreads() );

            ASSERT_TRUE( QueueQuickTaskAndWait( pool, g_awaitTaskMs ) );
            ASSERT_TRUE( firstWorker == g_sizingLastWorker.Load() );        // not a replacement of a worker that was stopped
            ASSERT_TRUE( 1 == pool->GetActiveNrOfWorkerThreads() );

            ASSERT_TRUE( pool->RequestAllThreadsToStop( true, false, 5000 ) );
            taskManager.UnregisterThreadPool( poolName );
            taskManager.UnregisterTaskConsumerFactory( CSizingQuickTask::TaskType );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END;

    GUCEF_TESTFW_TESTCASE( "After all threads of a pool were asked to stop and the pool may have workers again, a queued task gets a worker and runs: the workers that ended but are still listed do not count" )
        try
        {
            TSizingQuickTaskFactory factory;
            taskManager.RegisterTaskConsumerFactory( CSizingQuickTask::TaskType, &factory );
            const char* poolName = "gucefCORE_TestApp.ThreadPoolSizing.AfterStop";
            ThreadPoolPtr pool = taskManager.GetOrCreateThreadPool( poolName );
            REQUIRE_TRUE( !pool.IsNULL() );

            REQUIRE_TRUE( QueueQuickTaskAndWait( pool, g_awaitTaskMs ) );

            // the workers end; their end notifications are not handled, the pulse generator is not pumped
            REQUIRE_TRUE( pool->RequestAllThreadsToStop( true, true, 5000 ) );
            pool->SetDesiredMaxTotalNrOfThreads( -1 );
            ASSERT_TRUE( QueueQuickTaskAndWait( pool, g_awaitTaskMs ) );
            ASSERT_TRUE( QueueQuickTaskAndWait( pool, g_awaitTaskMs ) );

            ASSERT_TRUE( pool->RequestAllThreadsToStop( true, false, 5000 ) );
            taskManager.UnregisterThreadPool( poolName );
            taskManager.UnregisterTaskConsumerFactory( CSizingQuickTask::TaskType );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END;

    GUCEF_TESTFW_TESTCASE( "Tasks that were queued while the maximum allowed no worker get one when the maximum is raised, without another task being queued" )
        try
        {
            TSizingQuickTaskFactory factory;
            taskManager.RegisterTaskConsumerFactory( CSizingQuickTask::TaskType, &factory );
            const char* poolName = "gucefCORE_TestApp.ThreadPoolSizing.RaisedMax";
            ThreadPoolPtr pool = taskManager.GetOrCreateThreadPool( poolName );
            REQUIRE_TRUE( !pool.IsNULL() );
            pool->SetDesiredMaxTotalNrOfThreads( 0 );
            REQUIRE_TRUE( 0 == pool->GetActiveNrOfWorkerThreads() );

            const UInt32 runsBefore = g_sizingRuns.Load();
            CFutureResult first = pool->QueueTask( CSizingQuickTask::TaskType );
            CFutureResult second = pool->QueueTask( CSizingQuickTask::TaskType );
            REQUIRE_TRUE( first.HasAFuture() && second.HasAFuture() );
            MT::ThreadDelay( 100 );
            ASSERT_TRUE( 0 == pool->GetActiveNrOfWorkerThreads() );         // a maximum of 0 is respected
            ASSERT_TRUE( runsBefore == g_sizingRuns.Load() );

            pool->SetDesiredMaxTotalNrOfThreads( 2 );
            ASSERT_TRUE( WaitForFuture( first, g_awaitTaskMs ) );
            ASSERT_TRUE( WaitForFuture( second, g_awaitTaskMs ) );
            ASSERT_TRUE( runsBefore + 2 == g_sizingRuns.Load() );

            ASSERT_TRUE( pool->RequestAllThreadsToStop( true, false, 5000 ) );
            taskManager.UnregisterThreadPool( poolName );
            taskManager.UnregisterTaskConsumerFactory( CSizingQuickTask::TaskType );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END;

    GUCEF_TESTFW_TESTCASE( "A pool with a maximum of 2 and two workers that is told a maximum of 1 shrinks by one worker: of two tasks that hold their worker only one runs" )
        try
        {
            TSizingBlockerTaskFactory factory;
            taskManager.RegisterTaskConsumerFactory( CSizingBlockerTask::TaskType, &factory );
            const char* poolName = "gucefCORE_TestApp.ThreadPoolSizing.Shrink";
            ThreadPoolPtr pool = taskManager.GetOrCreateThreadPool( poolName );
            REQUIRE_TRUE( !pool.IsNULL() );
            g_blockersRelease.Store( false );
            g_blockersRunning.Store( 0 );
            g_blockersMaxRunning.Store( 0 );

            pool->SetDesiredMaxTotalNrOfThreads( 2 );
            pool->SetDesiredMinNrOfWorkerThreads( 2 );
            REQUIRE_TRUE( 2 == pool->GetActiveNrOfWorkerThreads() );
            MT::ThreadDelay( 50 );

            pool->SetDesiredMaxTotalNrOfThreads( 1 );
            MT::ThreadDelay( 100 );

            CFutureResult first = pool->QueueTask( CSizingBlockerTask::TaskType );
            CFutureResult second = pool->QueueTask( CSizingBlockerTask::TaskType );
            REQUIRE_TRUE( first.HasAFuture() && second.HasAFuture() );
            MT::ThreadDelay( 300 );
            ASSERT_TRUE( 1 == g_blockersRunning.Load() );
            ASSERT_TRUE( 1 == g_blockersMaxRunning.Load() );

            g_blockersRelease.Store( true );
            ASSERT_TRUE( WaitForFuture( first, 5000 ) );
            ASSERT_TRUE( WaitForFuture( second, 5000 ) );
            ASSERT_TRUE( 1 == g_blockersMaxRunning.Load() );

            ASSERT_TRUE( pool->RequestAllThreadsToStop( true, false, 5000 ) );
            taskManager.UnregisterThreadPool( poolName );
            taskManager.UnregisterTaskConsumerFactory( CSizingBlockerTask::TaskType );
        }
        catch ( ... )
        {
            g_blockersRelease.Store( true );
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END;

    GUCEF_TESTFW_TESTCASE( "A worker that was asked to deactivate and still runs its task does not count against the maximum: with a maximum of 0 and then 1, a task queued while that worker runs gets a worker and runs, also after that worker ended" )
        try
        {
            TSizingBlockerTaskFactory blockerFactory;
            TSizingQuickTaskFactory quickFactory;
            taskManager.RegisterTaskConsumerFactory( CSizingBlockerTask::TaskType, &blockerFactory );
            taskManager.RegisterTaskConsumerFactory( CSizingQuickTask::TaskType, &quickFactory );
            const char* poolName = "gucefCORE_TestApp.ThreadPoolSizing.DeactivatingWorker";
            ThreadPoolPtr pool = taskManager.GetOrCreateThreadPool( poolName );
            REQUIRE_TRUE( !pool.IsNULL() );
            g_blockersRelease.Store( false );
            g_blockersRunning.Store( 0 );
            g_blockersMaxRunning.Store( 0 );

            pool->SetDesiredMaxTotalNrOfThreads( 1 );
            CFutureResult blocker = pool->QueueTask( CSizingBlockerTask::TaskType );
            REQUIRE_TRUE( blocker.HasAFuture() );
            for ( UInt32 waited=0; waited<g_awaitTaskMs && 0 == g_blockersRunning.Load(); waited += 2 )
                MT::ThreadDelay( 2 );
            REQUIRE_TRUE( 1 == g_blockersRunning.Load() );

            // the worker that runs the blocker is asked to deactivate; it ends once the blocker is released
            pool->SetDesiredMaxTotalNrOfThreads( 0 );
            pool->SetDesiredMaxTotalNrOfThreads( 1 );

            const UInt32 runsBefore = g_sizingRuns.Load();
            CFutureResult quick = pool->QueueTask( CSizingQuickTask::TaskType );
            REQUIRE_TRUE( quick.HasAFuture() );
            ASSERT_TRUE( WaitForFuture( quick, g_awaitTaskMs ) );

            g_blockersRelease.Store( true );
            ASSERT_TRUE( WaitForFuture( blocker, 5000 ) );
            ASSERT_TRUE( WaitForFuture( quick, g_awaitTaskMs ) );
            ASSERT_TRUE( runsBefore + 1 == g_sizingRuns.Load() );

            // the deactivated worker ended: the next task runs on the worker that took its place, no other is started.
            // The ended worker stays listed, its end notification is not handled as the pulse generator is not pumped
            MT::ThreadDelay( 100 );
            ASSERT_TRUE( QueueQuickTaskAndWait( pool, g_awaitTaskMs ) );
            ASSERT_TRUE( 2 >= pool->GetActiveNrOfWorkerThreads() );

            ASSERT_TRUE( pool->RequestAllThreadsToStop( true, false, 5000 ) );
            taskManager.UnregisterThreadPool( poolName );
            taskManager.UnregisterTaskConsumerFactory( CSizingQuickTask::TaskType );
            taskManager.UnregisterTaskConsumerFactory( CSizingBlockerTask::TaskType );
        }
        catch ( ... )
        {
            g_blockersRelease.Store( true );
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END;

    GUCEF_TESTFW_TESTCASE( "A task consumer whose setup failed can be started again: the next start sets it up anew and runs it" )
        try
        {
            const char* poolName = "gucefCORE_TestApp.ThreadPoolSizing.FailedSetup";
            ThreadPoolPtr pool = taskManager.GetOrCreateThreadPool( poolName );
            REQUIRE_TRUE( !pool.IsNULL() );
            CTSharedPtr< CSizingLateTypeTask, MT::CMutex > consumer( GUCEF_NEW CSizingLateTypeTask() );
            const UInt32 runsBefore = g_sizingRuns.Load();

            // a task without a type cannot be set up
            CFutureResult failed = pool->StartTaskWithConsumer( consumer );
            ASSERT_TRUE( failed.HasNoFuture() );

            consumer->SetType( "GUCEF::CORE::TestThreadPoolSizing::LateTypeTask" );
            CFutureResult started = pool->StartTaskWithConsumer( consumer );
            ASSERT_TRUE( started.HasAFuture() );
            for ( UInt32 waited=0; waited<g_awaitTaskMs && runsBefore == g_sizingRuns.Load(); waited += 2 )
                MT::ThreadDelay( 2 );
            ASSERT_TRUE( runsBefore + 1 == g_sizingRuns.Load() );

            ASSERT_TRUE( pool->RequestAllThreadsToStop( true, false, 5000 ) );
            taskManager.UnregisterThreadPool( poolName );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END;
}

/*-------------------------------------------------------------------------*/
