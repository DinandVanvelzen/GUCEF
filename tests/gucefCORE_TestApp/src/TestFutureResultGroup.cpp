/*
 *  gucefCORE_TestApp: GUCEF test application for the CORE module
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

#ifndef GUCEF_CORE_CFUTURERESULTGROUP_H
#include "gucefCORE_CFutureResultGroup.h"
#define GUCEF_CORE_CFUTURERESULTGROUP_H
#endif /* GUCEF_CORE_CFUTURERESULTGROUP_H ? */

#ifndef GUCEF_CORE_CFUTURERESULTSOURCE_H
#include "gucefCORE_CFutureResultSource.h"
#define GUCEF_CORE_CFUTURERESULTSOURCE_H
#endif /* GUCEF_CORE_CFUTURERESULTSOURCE_H ? */

#ifndef GUCEF_MT_CACTIVEOBJECT_H
#include "gucefMT_CActiveObject.h"
#define GUCEF_MT_CACTIVEOBJECT_H
#endif /* GUCEF_MT_CACTIVEOBJECT_H ? */

#ifndef GUCEF_MT_CTATOMIC_H
#include "gucefMT_CTAtomic.h"
#define GUCEF_MT_CTATOMIC_H
#endif /* GUCEF_MT_CTATOMIC_H ? */

#ifndef GUCEF_MT_DVMTOSWRAP_H
#include "gucefMT_dvmtoswrap.h"
#define GUCEF_MT_DVMTOSWRAP_H
#endif /* GUCEF_MT_DVMTOSWRAP_H ? */

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_TEST_FRAMEWORK_H
#include "gucef_test_framework.h"
#define GUCEF_TEST_FRAMEWORK_H
#endif /* GUCEF_TEST_FRAMEWORK_H ? */

#include "TestFutureResultGroup.h"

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
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/** A thread GUCEF's task manager knows nothing about that completes a source after a delay */
class CGroupCompletingThread : public MT::CActiveObject
{
    public:

    CGroupCompletingThread( const CORE::CFutureResultSource& source, UInt32 delayInMs )
        : MT::CActiveObject(), m_source( source ), m_delayInMs( delayInMs ), m_done( false )
    {}

    virtual bool OnThreadStart( void* taskdata ) GUCEF_VIRTUAL_OVERRIDE { return true; }

    virtual bool OnThreadCycle( void* taskdata ) GUCEF_VIRTUAL_OVERRIDE
    {GUCEF_TRACE;
        if ( m_delayInMs > 0 )
            MT::PrecisionDelay( m_delayInMs );
        m_source.Complete();
        m_done.Store( true, MT::MEMORDER_RELEASE );
        return true; // stop cycling
    }

    virtual const MT::CILockable* AsLockable( void ) const GUCEF_VIRTUAL_OVERRIDE { return GUCEF_NULL; }

    bool WaitUntilDone( UInt32 timeoutInMs )
    {
        UInt32 waited = 0;
        while ( ( !m_done.Load( MT::MEMORDER_ACQUIRE ) || IsActive() ) && waited < timeoutInMs )
        {
            MT::PrecisionDelay( 1 );
            ++waited;
        }
        return m_done.Load( MT::MEMORDER_ACQUIRE ) && !IsActive();
    }

    private:

    CORE::CFutureResultSource m_source;
    UInt32 m_delayInMs;
    MT::CTAtomic< bool > m_done;
};

/** A thread that adds futures that are already complete to a group, at the same time as others do */
class CGroupAddingThread : public MT::CActiveObject
{
    public:

    CGroupAddingThread( CORE::CFutureResultGroup& group, UInt32 count )
        : MT::CActiveObject(), m_group( group ), m_count( count ), m_done( false )
    {}

    virtual bool OnThreadStart( void* taskdata ) GUCEF_VIRTUAL_OVERRIDE { return true; }

    virtual bool OnThreadCycle( void* taskdata ) GUCEF_VIRTUAL_OVERRIDE
    {GUCEF_TRACE;
        for ( UInt32 i=0; i<m_count; ++i )
        {
            CORE::CFutureResultSource source;
            source.Complete();
            m_group.Add( source.GetFuture() );
        }
        m_done.Store( true, MT::MEMORDER_RELEASE );
        return true; // stop cycling
    }

    virtual const MT::CILockable* AsLockable( void ) const GUCEF_VIRTUAL_OVERRIDE { return GUCEF_NULL; }

    bool WaitUntilDone( UInt32 timeoutInMs )
    {
        UInt32 waited = 0;
        while ( ( !m_done.Load( MT::MEMORDER_ACQUIRE ) || IsActive() ) && waited < timeoutInMs )
        {
            MT::PrecisionDelay( 1 );
            ++waited;
        }
        return m_done.Load( MT::MEMORDER_ACQUIRE ) && !IsActive();
    }

    private:

    CORE::CFutureResultGroup& m_group;
    UInt32 m_count;
    MT::CTAtomic< bool > m_done;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      TESTS                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

static void
PerformBasicTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "FutureResultGroup: An empty group is ready and has nothing to wait for" )
    try
    {
        CORE::CFutureResultGroup group;
        ASSERT_TRUE( 0 == group.GetCount() );
        ASSERT_TRUE( group.IsAllReady() );
        ASSERT_TRUE( group.IsAllSucceeded() );
        ASSERT_FALSE( group.IsAnyReady() );
        ASSERT_TRUE( 0 == group.GetPendingCount() );
        ASSERT_TRUE( group.GetReadyFraction() == 1.0f );
        ASSERT_TRUE( CORE::TASKSTATUS_UNDEFINED == group.GetFirstErrorStatus() );
        ASSERT_TRUE( group.AwaitAll( 0 ) );
        ASSERT_FALSE( group.AwaitAny( 0 ) );
        ASSERT_FALSE( group.AwaitAny( 50 ) );
        ASSERT_TRUE( group.RequestCancellation() );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "FutureResultGroup: Counts how the futures ended" )
    try
    {
        CORE::CFutureResultSource done, failed, cancelled, pending;
        CORE::CFutureResultGroup group;
        group.Add( done.GetFuture() );
        group.Add( failed.GetFuture() );
        group.Add( cancelled.GetFuture() );
        group.Add( pending.GetFuture() );

        ASSERT_TRUE( 4 == group.GetCount() );
        ASSERT_TRUE( 4 == group.GetPendingCount() );
        ASSERT_FALSE( group.IsAnyReady() );

        ASSERT_TRUE( done.Complete() );
        ASSERT_TRUE( failed.Fail( CORE::TASKSTATUS_STARTUP_FAILED, "no" ) );
        ASSERT_TRUE( cancelled.Cancel() );

        ASSERT_TRUE( 3 == group.GetReadyCount() );
        ASSERT_TRUE( 1 == group.GetPendingCount() );
        ASSERT_TRUE( 1 == group.GetSucceededCount() );
        ASSERT_TRUE( 1 == group.GetFailedCount() );
        ASSERT_TRUE( 1 == group.GetCancelledCount() );
        ASSERT_TRUE( group.IsAnyReady() );
        ASSERT_FALSE( group.IsAllReady() );
        ASSERT_FALSE( group.IsAllSucceeded() );
        ASSERT_TRUE( CORE::TASKSTATUS_STARTUP_FAILED == group.GetFirstErrorStatus() );
        ASSERT_TRUE( group.GetReadyFraction() == 0.75f );

        ASSERT_TRUE( pending.Complete() );
        ASSERT_TRUE( group.IsAllReady() );
        ASSERT_TRUE( 0 == group.GetPendingCount() );
        ASSERT_TRUE( group.AwaitAll( 0 ) );
        ASSERT_FALSE( group.IsAllSucceeded() );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "FutureResultGroup: All succeeded when every future finished" )
    try
    {
        CORE::CFutureResultSource a, b, c;
        CORE::CFutureResultGroup group;
        group.Add( a.GetFuture() );
        group.Add( b.GetFuture() );
        group.Add( c.GetFuture() );
        ASSERT_FALSE( group.IsAllSucceeded() );
        a.Complete();
        b.Complete();
        c.Complete();
        ASSERT_TRUE( group.IsAllSucceeded() );
        ASSERT_TRUE( 3 == group.GetSucceededCount() );
        ASSERT_TRUE( CORE::TASKSTATUS_UNDEFINED == group.GetFirstErrorStatus() );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

static void
PerformWaitTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "FutureResultGroup: AwaitAll returns false on a timeout without throwing, true when done" )
    try
    {
        CORE::CFutureResultSource slow;
        CORE::CFutureResultGroup group;
        group.Add( slow.GetFuture() );

        ASSERT_FALSE( group.AwaitAll( 0 ) );

        UInt64 start = MT::PrecisionTickCount();
        ASSERT_FALSE( group.AwaitAll( 60 ) );
        UInt64 waitedMs = MT::PrecisionTimerTicksToMs( MT::PrecisionTickCount() - start );
        ASSERT_TRUE( waitedMs >= 50 );
        ASSERT_TRUE( waitedMs < 5000 );

        slow.Complete();
        ASSERT_TRUE( group.AwaitAll( 60 ) );
        ASSERT_TRUE( group.AwaitAll( -1 ) );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "FutureResultGroup: AwaitAll waits for futures that other threads complete" )
    try
    {
        const UInt32 count = 8;
        CORE::CFutureResultSource sources[ count ];
        CORE::CFutureResultGroup group;
        for ( UInt32 i=0; i<count; ++i )
            group.Add( sources[ i ].GetFuture() );

        CGroupCompletingThread* threads[ count ];
        for ( UInt32 i=0; i<count; ++i )
        {
            threads[ i ] = GUCEF_NEW CGroupCompletingThread( sources[ i ], 5 + i * 10 );
            ASSERT_TRUE( threads[ i ]->Activate( GUCEF_NULL, 0, 0 ) );
        }

        ASSERT_TRUE( group.AwaitAll( 10000 ) );
        ASSERT_TRUE( group.IsAllSucceeded() );
        ASSERT_TRUE( count == group.GetSucceededCount() );

        bool allDone = true;
        for ( UInt32 i=0; i<count; ++i )
        {
            allDone = allDone && threads[ i ]->WaitUntilDone( 5000 );
            GUCEF_DELETE threads[ i ];
        }
        ASSERT_TRUE( allDone );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "FutureResultGroup: AwaitAny reports the first future that is ready" )
    try
    {
        CORE::CFutureResultSource sources[ 3 ];
        CORE::CFutureResultGroup group;
        for ( UInt32 i=0; i<3; ++i )
            group.Add( sources[ i ].GetFuture() );

        UInt32 index = 99;
        ASSERT_FALSE( group.AwaitAny( 0, &index ) );
        ASSERT_TRUE( 99 == index );

        CGroupCompletingThread* thread = GUCEF_NEW CGroupCompletingThread( sources[ 1 ], 20 );
        ASSERT_TRUE( thread->Activate( GUCEF_NULL, 0, 0 ) );

        ASSERT_TRUE( group.AwaitAny( 10000, &index ) );
        ASSERT_TRUE( 1 == index );
        ASSERT_TRUE( 1 == group.GetReadyCount() );

        bool done = thread->WaitUntilDone( 5000 );
        GUCEF_DELETE thread;
        ASSERT_TRUE( done );

        // with several ready the first in the order of adding is reported
        sources[ 2 ].Complete();
        ASSERT_TRUE( group.AwaitAny( 0, &index ) );
        ASSERT_TRUE( 1 == index );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

static void
PerformCancellationAndAdmissionTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "FutureResultGroup: RequestCancellation reaches every future that is not ready" )
    try
    {
        CORE::CFutureResultSource a, b, finished;
        CORE::CFutureResultGroup group;
        group.Add( a.GetFuture() );
        group.Add( b.GetFuture() );
        group.Add( finished.GetFuture() );
        finished.Complete();

        group.RequestCancellation();
        ASSERT_TRUE( a.IsCancellationRequested() );
        ASSERT_TRUE( b.IsCancellationRequested() );
        ASSERT_FALSE( finished.IsCancellationRequested() );

        // the work ends the futures, the group reports the outcome
        ASSERT_TRUE( a.Cancel() );
        ASSERT_TRUE( b.Cancel() );
        ASSERT_TRUE( group.IsAllReady() );
        ASSERT_TRUE( 2 == group.GetCancelledCount() );
        ASSERT_TRUE( 1 == group.GetSucceededCount() );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "FutureResultGroup: RemoveReady keeps a bounded number of futures in flight" )
    try
    {
        const UInt32 total = 10;
        CORE::CFutureResultSource sources[ total ];
        CORE::CFutureResultGroup group;
        for ( UInt32 i=0; i<total; ++i )
            group.Add( sources[ i ].GetFuture() );

        for ( UInt32 i=0; i<4; ++i )
            sources[ i ].Complete();

        CORE::CFutureResult::TFutureResultVector removed;
        ASSERT_TRUE( 4 == group.RemoveReady( &removed ) );
        ASSERT_TRUE( 4 == removed.size() );
        ASSERT_TRUE( 6 == group.GetCount() );
        ASSERT_TRUE( 6 == group.GetPendingCount() );

        // the removed futures are the ones that were added first, in that order
        for ( UInt32 i=0; i<4; ++i )
            ASSERT_TRUE( removed[ i ].GetTaskId() == sources[ i ].GetFuture().GetTaskId() );

        // nothing more is ready: nothing is removed
        ASSERT_TRUE( 0 == group.RemoveReady() );
        ASSERT_TRUE( 6 == group.GetCount() );

        for ( UInt32 i=4; i<total; ++i )
            sources[ i ].Complete();
        ASSERT_TRUE( 6 == group.RemoveReady() );
        ASSERT_TRUE( 0 == group.GetCount() );
        ASSERT_TRUE( group.IsAllReady() );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "FutureResultGroup: Clear drops the futures without cancelling them" )
    try
    {
        CORE::CFutureResultSource source;
        CORE::CFutureResultGroup group;
        group.Add( source.GetFuture() );
        group.Clear();
        ASSERT_TRUE( 0 == group.GetCount() );
        ASSERT_FALSE( source.IsCancellationRequested() );
        ASSERT_FALSE( source.IsCompleted() );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

static void
PerformCopyAndAccessTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "FutureResultGroup: A copy is independent of the group it was made from" )
    try
    {
        CORE::CFutureResultSource a, b;
        CORE::CFutureResultGroup group;
        group.Add( a.GetFuture() );

        CORE::CFutureResultGroup copy( group );
        group.Add( b.GetFuture() );
        ASSERT_TRUE( 2 == group.GetCount() );
        ASSERT_TRUE( 1 == copy.GetCount() );

        CORE::CFutureResultGroup assigned;
        assigned = group;
        copy.Clear();
        ASSERT_TRUE( 2 == assigned.GetCount() );
        ASSERT_TRUE( 2 == group.GetCount() );

        // the futures are shared, so the outcome is seen by every holder
        a.Complete();
        ASSERT_TRUE( 1 == assigned.GetReadyCount() );
        ASSERT_TRUE( 1 == group.GetReadyCount() );

        // self assignment keeps the content
        CORE::CFutureResultGroup& self = group;
        group = self;
        ASSERT_TRUE( 2 == group.GetCount() );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "FutureResultGroup: GetFuture by index, and an error future outside the group" )
    try
    {
        CORE::CFutureResultSource a;
        CORE::CFutureResultGroup group;
        group.Add( a.GetFuture() );

        ASSERT_TRUE( group.GetFuture( 0 ).GetTaskId() == a.GetFuture().GetTaskId() );
        CORE::CFutureResult outside = group.GetFuture( 1 );
        ASSERT_TRUE( outside.HasNoFuture() );
        ASSERT_TRUE( outside.IsReady() );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "FutureResultGroup: Futures can be added from several threads while others observe" )
    try
    {
        const UInt32 threadCount = 4;
        const UInt32 perThread = 200;
        CORE::CFutureResultGroup group;

        CGroupAddingThread* threads[ threadCount ];
        for ( UInt32 i=0; i<threadCount; ++i )
        {
            threads[ i ] = GUCEF_NEW CGroupAddingThread( group, perThread );
            ASSERT_TRUE( threads[ i ]->Activate( GUCEF_NULL, 0, 0 ) );
        }

        // observe while the others add
        UInt32 lastCount = 0;
        bool monotone = true;
        for ( UInt32 i=0; i<50; ++i )
        {
            UInt32 count = group.GetCount();
            monotone = monotone && count >= lastCount;
            lastCount = count;
            group.IsAllReady();
            MT::PrecisionDelay( 1 );
        }

        bool allDone = true;
        for ( UInt32 i=0; i<threadCount; ++i )
        {
            allDone = allDone && threads[ i ]->WaitUntilDone( 10000 );
            GUCEF_DELETE threads[ i ];
        }
        ASSERT_TRUE( allDone );
        ASSERT_TRUE( monotone );
        ASSERT_TRUE( threadCount * perThread == group.GetCount() );
        ASSERT_TRUE( group.IsAllSucceeded() );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

void
PerformFutureResultGroupTests( void )
{GUCEF_TRACE;

    GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "COMMENCING FutureResultGroup TESTS" );

    GUCEF_TESTFW_SUITE_SCOPE( "FutureResultGroup" );

    PerformBasicTests();
    PerformWaitTests();
    PerformCancellationAndAdmissionTests();
    PerformCopyAndAccessTests();
}

/*-------------------------------------------------------------------------*/
