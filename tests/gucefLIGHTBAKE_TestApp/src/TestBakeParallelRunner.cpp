/*
 *  gucefLIGHTBAKE_TestApp: GUCEF test application for the LightBake module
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

#ifndef GUCEF_TEST_FRAMEWORK_H
#include "gucef_test_framework.h"
#define GUCEF_TEST_FRAMEWORK_H
#endif /* GUCEF_TEST_FRAMEWORK_H ? */

#ifndef GUCEF_MT_CTATOMIC_H
#include "gucefMT_CTAtomic.h"
#define GUCEF_MT_CTATOMIC_H
#endif /* GUCEF_MT_CTATOMIC_H ? */

#ifndef GUCEF_MT_DVMTOSWRAP_H
#include "gucefMT_dvmtoswrap.h"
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

#ifndef GUCEF_CORE_CTASKCONSUMER_H
#include "gucefCORE_CTaskConsumer.h"
#define GUCEF_CORE_CTASKCONSUMER_H
#endif /* GUCEF_CORE_CTASKCONSUMER_H ? */

#ifndef GUCEF_LIGHTBAKE_CBAKEPARALLELRUNNER_H
#include "gucefLIGHTBAKE_CBakeParallelRunner.h"
#define GUCEF_LIGHTBAKE_CBAKEPARALLELRUNNER_H
#endif /* GUCEF_LIGHTBAKE_CBAKEPARALLELRUNNER_H ? */

#include "TestBakeParallelRunner.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      MACROS                                                             //
//                                                                         //
//-------------------------------------------------------------------------*/

#define ERRORHERE       GUCEF_TESTFW_ERRORHERE
#define ASSERT_TRUE(t)  GUCEF_TESTFW_ASSERT_TRUE(t)
#define ASSERT_FALSE(t) GUCEF_TESTFW_ASSERT_FALSE(t)

using namespace GUCEF;
using namespace GUCEF::LIGHTBAKE;

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

const UInt32 ItemCount = 24;
const UInt32 CallerCount = 2;

/** Counts how often each item comes by; every item takes a moment, so that callers and helpers overlap */
class CCountingProcessor : public CIBakeWorkProcessor
{
    public:

    CCountingProcessor( void )
        : CIBakeWorkProcessor()
    {GUCEF_TRACE;
        for ( UInt32 i=0; i<ItemCount; ++i )
            m_counts[ i ].Store( 0 );
    }

    virtual void ProcessItem( UInt32 itemIndex ) GUCEF_VIRTUAL_OVERRIDE
    {GUCEF_TRACE;
        MT::ThreadDelay( 2 );
        m_counts[ itemIndex ].FetchAdd( 1 );
    }

    bool IsEachItemDoneOnce( void ) const
    {GUCEF_TRACE;
        for ( UInt32 i=0; i<ItemCount; ++i )
            if ( 1 != m_counts[ i ].Load() )
                return false;
        return true;
    }

    private:

    MT::CTAtomic< UInt32 > m_counts[ ItemCount ];
};

/*-------------------------------------------------------------------------*/

/** Throws for the items that come to another thread than the one that made it, and lets the other thread have one */
class CThrowingProcessor : public CIBakeWorkProcessor
{
    public:

    CThrowingProcessor( void )
        : CIBakeWorkProcessor()
        , m_ownThreadId( MT::GetCurrentThreadID() )
        , m_thrownCount( 0 )
    {GUCEF_TRACE;
    }

    virtual void ProcessItem( UInt32 ) GUCEF_VIRTUAL_OVERRIDE
    {GUCEF_TRACE;
        if ( m_ownThreadId != MT::GetCurrentThreadID() )
        {
            m_thrownCount.FetchAdd( 1 );
            throw 1;
        }
        for ( UInt32 i=0; i<5000 && 0 == m_thrownCount.Load(); ++i )
            MT::ThreadDelay( 1 );
    }

    UInt32 GetThrownCount( void ) const { return m_thrownCount.Load(); }

    private:

    const UInt32 m_ownThreadId;
    MT::CTAtomic< UInt32 > m_thrownCount;
};

/*-------------------------------------------------------------------------*/

/** A task of the pool that runs items itself, once all callers have a thread */
class CCallerTask : public CORE::CTaskConsumer
{
    public:

    CCallerTask( MT::CTAtomic< UInt32 >& started, MT::CTAtomic< UInt32 >& finished, CCountingProcessor& processor )
        : CORE::CTaskConsumer()
        , m_started( &started )
        , m_finished( &finished )
        , m_processor( &processor )
    {GUCEF_TRACE;
    }

    virtual ~CCallerTask() GUCEF_VIRTUAL_OVERRIDE
    {GUCEF_TRACE;
    }

    virtual CORE::CString GetType( void ) const GUCEF_VIRTUAL_OVERRIDE
    {GUCEF_TRACE;
        return "CCallerTask";
    }

    virtual const CORE::CString& GetClassTypeName( void ) const GUCEF_VIRTUAL_OVERRIDE
    {GUCEF_TRACE;
        static const CORE::CString typeName = "CCallerTask";
        return typeName;
    }

    virtual bool OnTaskCycle( CORE::CTaskPtr ) GUCEF_VIRTUAL_OVERRIDE
    {GUCEF_TRACE;
        m_started->FetchAdd( 1 );
        for ( UInt32 i=0; i<10000 && m_started->Load() < CallerCount; ++i )
            MT::ThreadDelay( 1 );
        const CBakeParallelRunner runner;
        if ( ItemCount == runner.Run( ItemCount, *m_processor, 24, GUCEF_NULL ) )
            m_finished->FetchAdd( 1 );
        return true;
    }

    virtual void OnTaskEnded( CORE::CTaskPtr, bool ) GUCEF_VIRTUAL_OVERRIDE
    {GUCEF_TRACE;
    }

    private:

    MT::CTAtomic< UInt32 >* m_started;
    MT::CTAtomic< UInt32 >* m_finished;
    CCountingProcessor* m_processor;
};

typedef CORE::CTSharedPtr< CCallerTask, MT::CMutex > TCallerTaskPtr;

/*-------------------------------------------------------------------------*/

/** The state of a round. One that did not finish is left behind: its tasks still use it */
class CRound
{
    public:

    CRound( void )
        : started( 0 )
        , finished( 0 )
    {GUCEF_TRACE;
    }

    MT::CTAtomic< UInt32 > started;
    MT::CTAtomic< UInt32 > finished;
    CCountingProcessor processors[ CallerCount ];
};

}; /* anonymous namespace */

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

void
PerformBakeParallelRunnerTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( "BakeParallelRunner" );

    GUCEF_TESTFW_TESTCASE( "BakeParallelRunner: every item is processed once, with one and with many workers" )
    try
    {
        const CBakeParallelRunner runner;
        const UInt32 workers[] = { 1, 4, 64 };
        for ( UInt32 w=0; w<3; ++w )
        {
            CCountingProcessor processor;
            ASSERT_TRUE( ItemCount == runner.Run( ItemCount, processor, workers[ w ], GUCEF_NULL ) );
            ASSERT_TRUE( processor.IsEachItemDoneOnce() );
        }
        CCountingProcessor untouched;
        MT::CTAtomic< bool > cancelled( true );
        ASSERT_TRUE( 0 == runner.Run( 0, untouched, 4, GUCEF_NULL ) );
        ASSERT_TRUE( 0 == runner.Run( ItemCount, untouched, 4, &cancelled ) );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "BakeParallelRunner: an item that throws in a task does not count and the run ends" )
    try
    {
        const CBakeParallelRunner runner;
        CThrowingProcessor processor;
        const UInt32 processed = runner.Run( ItemCount, processor, 4, GUCEF_NULL );
        ASSERT_TRUE( processor.GetThrownCount() > 0 );
        ASSERT_TRUE( ItemCount == processed + processor.GetThrownCount() );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "BakeParallelRunner: it ends when it is called by the tasks of a pool that is at its largest number of threads" )
    try
    {
        CORE::ThreadPoolPtr pool = CORE::CCoreGlobal::Instance()->GetTaskManager().GetThreadPool();
        ASSERT_FALSE( pool.IsNULL() );
        pool->WaitForAllTasksToFinish( 10000 );
        const Int32 maxThreads = pool->GetDesiredMaxTotalNrOfThreads();
        const UInt32 minWorkers = pool->GetDesiredMinNrOfWorkerThreads();
        pool->SetDesiredMinNrOfWorkerThreads( 0 );

        bool isDone = true;
        bool isComplete = true;
        for ( UInt32 r=0; r<20 && isDone; ++r )
        {
            CRound* round = GUCEF_NEW CRound();
            for ( UInt32 i=0; i<CallerCount; ++i )
            {
                TCallerTaskPtr task( GUCEF_NEW CCallerTask( round->started, round->finished, round->processors[ i ] ) );
                pool->StartTaskWithConsumer( task );
            }
            for ( UInt32 i=0; i<10000 && round->started.Load() < CallerCount; ++i )
                MT::ThreadDelay( 1 );
            // a pool with more threads than it may have asks threads to end, also those that did not get to their task yet
            const UInt64 startTime = MT::PrecisionTickCount() / ( MT::PrecisionTimerResolution() / 1000 );
            while ( round->finished.Load() < CallerCount && MT::PrecisionTickCount() / ( MT::PrecisionTimerResolution() / 1000 ) - startTime < 5000 )
                pool->SetDesiredMaxTotalNrOfThreads( (Int32) CallerCount );
            pool->SetDesiredMaxTotalNrOfThreads( maxThreads );
            for ( UInt32 i=0; i<10000 && round->finished.Load() < CallerCount; ++i )
                MT::ThreadDelay( 1 );
            isDone = CallerCount == round->finished.Load();
            for ( UInt32 i=0; i<CallerCount && isDone; ++i )
                isComplete = isComplete && round->processors[ i ].IsEachItemDoneOnce();
            if ( isDone )
            {
                pool->WaitForAllTasksToFinish( 5000 );
                GUCEF_DELETE round;
            }
        }
        pool->SetDesiredMinNrOfWorkerThreads( minWorkers );
        ASSERT_TRUE( isDone );
        ASSERT_TRUE( isComplete );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/
