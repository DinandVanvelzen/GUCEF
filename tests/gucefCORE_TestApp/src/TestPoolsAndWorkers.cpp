/*
 *  gucefCORE_TestApp: Test application for the gucefCORE library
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

#ifndef GUCEF_CORE_CTREFCOUNTEDPOOL_H
#include "gucefCORE_CTRefCountedPool.h"
#define GUCEF_CORE_CTREFCOUNTEDPOOL_H
#endif /* GUCEF_CORE_CTREFCOUNTEDPOOL_H ? */

#ifndef GUCEF_CORE_CTJOBWORKERPOOL_H
#include "gucefCORE_CTJobWorkerPool.h"
#define GUCEF_CORE_CTJOBWORKERPOOL_H
#endif /* GUCEF_CORE_CTJOBWORKERPOOL_H ? */

#ifndef GUCEF_MT_CTBOUNDEDQUEUE_H
#include "gucefMT_CTBoundedQueue.h"
#define GUCEF_MT_CTBOUNDEDQUEUE_H
#endif /* GUCEF_MT_CTBOUNDEDQUEUE_H ? */

#ifndef GUCEF_MT_CTATOMIC_H
#include "gucefMT_CTAtomic.h"
#define GUCEF_MT_CTATOMIC_H
#endif /* GUCEF_MT_CTATOMIC_H ? */

#ifndef GUCEF_MT_DVMTOSWRAP_H
#include "gucefMT_dvmtoswrap.h"
#define GUCEF_MT_DVMTOSWRAP_H
#endif /* GUCEF_MT_DVMTOSWRAP_H ? */

#ifndef GUCEF_CORE_CDYNAMICBUFFER_H
#include "CDynamicBuffer.h"
#define GUCEF_CORE_CDYNAMICBUFFER_H
#endif /* GUCEF_CORE_CDYNAMICBUFFER_H ? */

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_TEST_FRAMEWORK_H
#include "gucef_test_framework.h"
#define GUCEF_TEST_FRAMEWORK_H
#endif /* GUCEF_TEST_FRAMEWORK_H ? */

#include "TestPoolsAndWorkers.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      MACROS                                                             //
//                                                                         //
//-------------------------------------------------------------------------*/

#define ERRORHERE       GUCEF_TESTFW_ERRORHERE
#define ASSERT_TRUE(t)  GUCEF_TESTFW_ASSERT_TRUE(t)
#define ASSERT_FALSE(t) GUCEF_TESTFW_ASSERT_FALSE(t)

using namespace GUCEF;

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

/** a task that runs a body once on a thread of the task manager and says when it is done */
class COneShotTask : public CORE::CTaskConsumer
{
    public:

    COneShotTask( void ) : CORE::CTaskConsumer(), done( false ), failures( 0 ) {}

    virtual CORE::CString GetType( void ) const GUCEF_VIRTUAL_OVERRIDE { return "TestPoolsAndWorkers::COneShotTask"; }

    virtual bool OnTaskCycle( CORE::CTaskPtr ) GUCEF_VIRTUAL_OVERRIDE
    {
        Run();
        return true;        // once
    }

    virtual void OnTaskEnded( CORE::CTaskPtr, bool ) GUCEF_VIRTUAL_OVERRIDE { done.Store( true ); }

    virtual void Run( void ) = 0;

    MT::CTAtomic< bool > done;
    MT::CTAtomic< UInt32 > failures;
};

typedef CORE::CTSharedPtr< COneShotTask, MT::CMutex > TOneShotTaskPtr;

/** takes and gives back objects of a pool, writing a pattern that is its own into every one that it holds */
class CPoolUserTask : public COneShotTask
{
    public:

    typedef CORE::CTRefCountedPool< CORE::CDynamicBuffer > TPool;

    CPoolUserTask( TPool* pool, UInt8 pattern ) : COneShotTask(), m_pool( pool ), m_pattern( pattern ) {}

    virtual void Run( void ) GUCEF_VIRTUAL_OVERRIDE
    {
        for ( int i = 0; i < 3000; ++i )
        {
            TPool::TRef first = m_pool->Acquire();
            TPool::TRef second = first;                 // shared with the first, as a cache would
            if ( first->GetBufferSize() < 4096 )
                first->SetBufferSize( 4096 );
            first->SetDataSize( 4096 );
            memset( first->GetBufferPtr(), m_pattern, 4096 );
            MT::PrecisionDelay( 0 );
            const UInt8* bytes = static_cast< const UInt8* >( second->GetConstBufferPtr() );
            for ( int b = 0; b < 4096; b += 511 )
                if ( bytes[ b ] != m_pattern )
                    failures.FetchAdd( 1 );             // somebody else wrote in an object that this task holds
        }
    }

    private:

    TPool* m_pool;
    UInt8 m_pattern;
};

/** puts a run of numbers in a queue, every number carrying who it is from */
class CQueueProducerTask : public COneShotTask
{
    public:

    CQueueProducerTask( MT::CTBoundedQueue< UInt64 >* queue, UInt32 id, UInt32 count ) : COneShotTask(), m_queue( queue ), m_id( id ), m_count( count ) {}

    virtual void Run( void ) GUCEF_VIRTUAL_OVERRIDE
    {
        for ( UInt32 n = 0; n < m_count; ++n )
        {
            const UInt64 item = ( (UInt64) m_id << 32 ) | n;
            while ( !m_queue->Push( item ) )
                MT::PrecisionDelay( 0 );                // full: the consumers catch up
        }
    }

    private:

    MT::CTBoundedQueue< UInt64 >* m_queue;
    UInt32 m_id;
    UInt32 m_count;
};

/** takes numbers out of a queue until it has seen the number that it was told to expect, and checks the order per producer */
class CQueueConsumerTask : public COneShotTask
{
    public:

    CQueueConsumerTask( MT::CTBoundedQueue< UInt64 >* queue, MT::CTAtomic< UInt32 >* taken, UInt32 total, MT::CTAtomic< UInt64 >* sum )
        : COneShotTask(), m_queue( queue ), m_taken( taken ), m_total( total ), m_sum( sum ) {}

    virtual void Run( void ) GUCEF_VIRTUAL_OVERRIDE
    {
        UInt32 last[ 8 ];
        for ( int i = 0; i < 8; ++i )
            last[ i ] = 0xFFFFFFFFu;
        while ( m_taken->Load() < m_total )
        {
            UInt64 item = 0;
            if ( !m_queue->Pop( item ) )
            {
                MT::PrecisionDelay( 0 );
                continue;
            }
            m_taken->FetchAdd( 1 );
            m_sum->FetchAdd( item & 0xFFFFFFFFu );
            const UInt32 producer = (UInt32) ( item >> 32 );
            const UInt32 number = (UInt32) ( item & 0xFFFFFFFFu );
            // what one consumer gets from one producer is in the order that the producer made it
            if ( producer < 8 )
            {
                if ( last[ producer ] != 0xFFFFFFFFu && number <= last[ producer ] )
                    failures.FetchAdd( 1 );
                last[ producer ] = number;
            }
        }
    }

    private:

    MT::CTBoundedQueue< UInt64 >* m_queue;
    MT::CTAtomic< UInt32 >* m_taken;
    UInt32 m_total;
    MT::CTAtomic< UInt64 >* m_sum;
};

/** adds up the jobs that it gets */
struct SAddJob
{
    UInt32 value;
    SAddJob( void ) : value( 0 ) {}
    explicit SAddJob( UInt32 v ) : value( v ) {}
};

class CAddJobHandler : public CORE::CTJobWorkerPool< SAddJob >::IJobHandler
{
    public:

    CAddJobHandler( void ) : sum( 0 ), count( 0 ) {}

    virtual void HandleJob( SAddJob& job ) GUCEF_VIRTUAL_OVERRIDE
    {
        sum.FetchAdd( job.value );
        count.FetchAdd( 1 );
    }

    MT::CTAtomic< UInt64 > sum;
    MT::CTAtomic< UInt32 > count;
};

static bool
StartAndWait( CORE::ThreadPoolPtr pool, TOneShotTaskPtr* tasks, UInt32 count, Int32 timeoutInMs )
{
    for ( UInt32 i = 0; i < count; ++i )
        if ( pool->StartTaskWithConsumer( tasks[ i ] ).HasNoFuture() )
            return false;
    for ( UInt32 i = 0; i < count; ++i )
    {
        MT::CTAtomic< bool >& done = tasks[ i ]->done;
        for ( Int32 waited = 0; !done.Load() && waited < timeoutInMs; waited += 5 )
            MT::PrecisionDelay( 5 );
        if ( !done.Load() )
            return false;
    }
    return true;
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

void
PerformPoolsAndWorkersTests( void )
{GUCEF_TRACE;

    GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "COMMENCING PoolsAndWorkers TESTS" );

    GUCEF_TESTFW_SUITE_SCOPE( "PoolsAndWorkers" );

    CORE::CTaskManager& taskManager = CORE::CCoreGlobal::Instance()->GetTaskManager();

    GUCEF_TESTFW_TESTCASE( "RefCountedPool: an object is used again, with what it holds, instead of a new one being made" )
        try
        {
            typedef CORE::CTRefCountedPool< CORE::CDynamicBuffer > TPool;
            TPool* pool = TPool::Make( 4 );
            UInt32 capacityAfterFirst = 0;
            for ( int i = 0; i < 1000; ++i )
            {
                TPool::TRef ref = pool->Acquire();
                ASSERT_FALSE( ref.IsNULL() );
                if ( i == 0 )
                {
                    ref->SetBufferSize( 70000 );
                    capacityAfterFirst = ref->GetBufferSize();
                }
                else
                    ASSERT_TRUE( capacityAfterFirst == ref->GetBufferSize() );      // the memory of the object stayed
            }
            ASSERT_TRUE( 1 == pool->GetMadeCount() );
            ASSERT_TRUE( 1 == pool->GetKeptCount() );
            pool->Release();
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "RefCountedPool: copies of a reference share the object and it goes back with the last one, the pool keeps no more than it is told to" )
        try
        {
            typedef CORE::CTRefCountedPool< CORE::CDynamicBuffer > TPool;
            TPool* pool = TPool::Make( 3 );
            {
                TPool::TRef a = pool->Acquire();
                TPool::TRef b = a;
                TPool::TRef c;
                c = b;
                ASSERT_TRUE( a.GetPointer() == b.GetPointer() && b.GetPointer() == c.GetPointer() );
                a.Unlink();
                b.Unlink();
                ASSERT_TRUE( 0 == pool->GetKeptCount() );       // one is still out
                c.Unlink();
                ASSERT_TRUE( 1 == pool->GetKeptCount() );
            }
            {
                TPool::TRef refs[ 8 ];
                for ( int i = 0; i < 8; ++i )
                    refs[ i ] = pool->Acquire();
                for ( int i = 0; i < 8; ++i )
                    ASSERT_FALSE( refs[ i ].IsNULL() );
                for ( int i = 0; i < 8; ++i )
                    for ( int j = i + 1; j < 8; ++j )
                        ASSERT_TRUE( refs[ i ].GetPointer() != refs[ j ].GetPointer() );
            }
            ASSERT_TRUE( 3 == pool->GetKeptCount() );           // 8 came back, 3 are kept and 5 were deleted
            pool->Release();
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "RefCountedPool: a reference outlives the owner of the pool, and the pool ends with the last of them" )
        try
        {
            typedef CORE::CTRefCountedPool< CORE::CDynamicBuffer > TPool;
            TPool* pool = TPool::Make( 4 );
            TPool::TRef survivor = pool->Acquire();
            survivor->SetBufferSize( 1000 );
            pool->Release();                                    // the owner lets go while an object is out
            survivor->SetDataSize( 10 );
            ASSERT_TRUE( 10 == survivor->GetDataSize() );
            survivor.Unlink();                                  // the pool ends here, with its objects
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "RefCountedPool: several task threads taking, filling and returning objects never get the object of another" )
        try
        {
            typedef CORE::CTRefCountedPool< CORE::CDynamicBuffer > TPool;
            TPool* pool = TPool::Make( 16 );
            CORE::ThreadPoolPtr threads = taskManager.GetOrCreateThreadPool( "PoolsAndWorkersTests" );
            const UInt32 count = 6;
            TOneShotTaskPtr tasks[ count ];
            for ( UInt32 i = 0; i < count; ++i )
                tasks[ i ] = TOneShotTaskPtr( GUCEF_NEW CPoolUserTask( pool, (UInt8) ( 0x11 * ( i + 1 ) ) ) );
            ASSERT_TRUE( StartAndWait( threads, tasks, count, 60000 ) );
            for ( UInt32 i = 0; i < count; ++i )
                ASSERT_TRUE( 0 == tasks[ i ]->failures.Load() );
            ASSERT_TRUE( pool->GetMadeCount() <= count );       // at most one per thread at a time
            pool->Release();
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "BoundedQueue: several producer and consumer tasks lose nothing, repeat nothing, and keep the order of each producer" )
        try
        {
            MT::CTBoundedQueue< UInt64 > queue( 64 );
            MT::CTAtomic< UInt32 > taken( 0 );
            MT::CTAtomic< UInt64 > sum( 0 );
            const UInt32 producers = 4, consumers = 3, perProducer = 20000;
            CORE::ThreadPoolPtr threads = taskManager.GetOrCreateThreadPool( "PoolsAndWorkersTests" );
            TOneShotTaskPtr tasks[ producers + consumers ];
            for ( UInt32 i = 0; i < producers; ++i )
                tasks[ i ] = TOneShotTaskPtr( GUCEF_NEW CQueueProducerTask( &queue, i, perProducer ) );
            for ( UInt32 i = 0; i < consumers; ++i )
                tasks[ producers + i ] = TOneShotTaskPtr( GUCEF_NEW CQueueConsumerTask( &queue, &taken, producers * perProducer, &sum ) );
            ASSERT_TRUE( StartAndWait( threads, tasks, producers + consumers, 120000 ) );
            ASSERT_TRUE( producers * perProducer == taken.Load() );
            const UInt64 expectedSum = (UInt64) producers * ( (UInt64) perProducer * ( perProducer - 1 ) / 2 );
            ASSERT_TRUE( expectedSum == sum.Load() );
            for ( UInt32 i = 0; i < producers + consumers; ++i )
                ASSERT_TRUE( 0 == tasks[ i ]->failures.Load() );
            ASSERT_TRUE( 0 == queue.GetCount() );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "JobWorkerPool: the workers are tasks of the task manager, take every job that is submitted once, and stop when asked" )
        try
        {
            CAddJobHandler handler;
            CORE::CTJobWorkerPool< SAddJob > workers( &handler, 128 );
            ASSERT_FALSE( workers.Submit( SAddJob( 1 ) ) );     // nothing runs yet
            ASSERT_TRUE( 3 == workers.Start( 3, "PoolsAndWorkersTests" ) );
            ASSERT_TRUE( 3 == workers.GetWorkerCount() );

            // the workers are known to the task manager like any other task
            CORE::ThreadPoolPtr threads = taskManager.GetThreadPool( "PoolsAndWorkersTests" );
            ASSERT_FALSE( threads.IsNULL() );

            const UInt32 jobs = 30000;
            UInt64 expected = 0;
            for ( UInt32 i = 1; i <= jobs; ++i )
            {
                while ( !workers.Submit( SAddJob( i ) ) )
                    MT::PrecisionDelay( 0 );                    // the queue is full: the workers catch up
                expected += i;
            }
            for ( int waited = 0; handler.count.Load() < jobs && waited < 20000; waited += 5 )
                MT::PrecisionDelay( 5 );
            ASSERT_TRUE( jobs == handler.count.Load() );
            ASSERT_TRUE( expected == handler.sum.Load() );

            workers.Stop();
            ASSERT_TRUE( 0 == workers.GetWorkerCount() );
            ASSERT_FALSE( workers.Submit( SAddJob( 1 ) ) );     // stopped
            ASSERT_TRUE( jobs == handler.count.Load() );

            // and it can be started again
            ASSERT_TRUE( 2 == workers.Start( 2, "PoolsAndWorkersTests" ) );
            ASSERT_TRUE( workers.Submit( SAddJob( 5 ) ) );
            for ( int waited = 0; handler.count.Load() < jobs + 1 && waited < 5000; waited += 5 )
                MT::PrecisionDelay( 5 );
            ASSERT_TRUE( jobs + 1 == handler.count.Load() );
            workers.Stop();
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/
