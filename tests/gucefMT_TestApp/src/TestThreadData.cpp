/*
 *  gucefMT_TestApp: GUCEF test application for the MT module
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

#ifndef GUCEF_MT_CTATOMIC_H
#include "gucefMT_CTAtomic.h"
#define GUCEF_MT_CTATOMIC_H
#endif /* GUCEF_MT_CTATOMIC_H ? */

#ifndef GUCEF_MT_DVMTOSWRAP_H
#include "gucefMT_dvmtoswrap.h"
#define GUCEF_MT_DVMTOSWRAP_H
#endif /* GUCEF_MT_DVMTOSWRAP_H ? */

#ifndef GUCEF_MT_CACTIVEOBJECT_H
#include "gucefMT_CActiveObject.h"
#define GUCEF_MT_CACTIVEOBJECT_H
#endif /* GUCEF_MT_CACTIVEOBJECT_H ? */

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_TEST_FRAMEWORK_H
#include "gucef_test_framework.h"
#define GUCEF_TEST_FRAMEWORK_H
#endif /* GUCEF_TEST_FRAMEWORK_H ? */

#include "TestThreadData.h"

#if ( GUCEF_PLATFORM != GUCEF_PLATFORM_MSWIN )
#include <pthread.h>    /* a thread specific value: its destructor runs when the thread is gone, see ThreadGoneNotify() */
#endif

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
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

const UInt32 RaceIterations = 2000;
const UInt32 DistinctThreadCount = 8;
const Int32 ThreadWaitLimitInMs = 60000;
const UInt32 WaiterIterations = 200;
const UInt32 WaiterCount = 4;
const UInt32 KillIterations = 100;
const UInt32 KillAtStartIterations = 2000;
const UInt32 ReactivateIterations = 500;
const UInt32 NextThreadIterations = 20;
const UInt32 NextThreadSettleTimeInMs = 20;
const Int32 NextThreadWaitLimitInMs = 2000;
const UInt32 NextActivationIterations = 100;
const UInt32 CleanupIterations = 5000;
const Float64 CleanupThreadLimitInMs = 10000;

/** What the thread function sees, shared between the creating thread and the new thread */
struct SThreadTestData
{
    SThreadTestData( void )
        : td( GUCEF_NULL )
        , selfId( 0 )
        , hold( false )
        , release( false )
    {}

    MT::SThreadData* td;     /**< set by the creator before MT::ThreadCreate(), read only after */
    TSystemThreadId selfId;            /**< written by the new thread, read by the creator after MT::ThreadWait() */
    MT::CTAtomic< bool > hold;  /**< when true the thread function keeps running until release is set */
    MT::CTAtomic< bool > release;
};

/*-------------------------------------------------------------------------*/

UInt32 GUCEF_CALLSPEC_PREFIX
ThreadTestFunc( void* data ) GUCEF_CALLSPEC_SUFFIX
{
    SThreadTestData* testData = static_cast< SThreadTestData* >( data );
    testData->selfId = MT::ThreadID( testData->td );
    while ( testData->hold.Load( MT::MEMORDER_ACQUIRE ) && !testData->release.Load( MT::MEMORDER_ACQUIRE ) )
        MT::ThreadDelay( 1 );
    return 0;
}

/*-------------------------------------------------------------------------*/

UInt32 GUCEF_CALLSPEC_PREFIX
EndAtOnceThread( void* data ) GUCEF_CALLSPEC_SUFFIX
{
    return 0;
}

/*-------------------------------------------------------------------------*/

/** What the affinity query thread sees */
struct SAffinityQueryData
{
    SAffinityQueryData( void )
        : target( GUCEF_NULL )
        , stop( false )
        , queries( 0 )
    {}

    MT::SThreadData* target;     /**< the thread data to ask, set before the query thread starts */
    MT::CTAtomic< bool > stop;
    MT::CTAtomic< UInt32 > queries;
};

/*-------------------------------------------------------------------------*/

/** Asks for the affinity of the thread of another thread data, for as long as it is not told to stop */
UInt32 GUCEF_CALLSPEC_PREFIX
AffinityQueryThreadFunc( void* data ) GUCEF_CALLSPEC_SUFFIX
{
    SAffinityQueryData* queryData = static_cast< SAffinityQueryData* >( data );
    while ( !queryData->stop.Load( MT::MEMORDER_ACQUIRE ) )
    {
        UInt64 affinityMask = 0;
        UInt32 affinityMaskSize = sizeof( affinityMask );
        UInt32 cpuId = 0;
        MT::ThreadGetCpuAffinity( queryData->target, affinityMaskSize, &affinityMask, &affinityMaskSize );
        MT::ThreadGetCpuAffinityByCpuId( queryData->target, &cpuId );
        queryData->queries.FetchAdd( 1 );
    }
    return 0;
}

/*-------------------------------------------------------------------------*/

/** What a thread that waits for the thread of another thread data sees */
struct SWaiterData
{
    SWaiterData( void )
        : target( GUCEF_NULL )
        , timeoutInMs( ThreadWaitLimitInMs )
        , entered( GUCEF_NULL )
        , waitResult( GUCEF_THREAD_WAIT_FAILED )
    {}

    MT::SThreadData* target;            /**< the thread data to wait for, set before the waiter starts */
    Int32 timeoutInMs;
    MT::CTAtomic< UInt32 >* entered;    /**< counts the waiters that are about to wait */
    UInt32 waitResult;                  /**< written by the waiter, read after the waiter was joined */
};

/*-------------------------------------------------------------------------*/

/** Waits for the thread of another thread data */
UInt32 GUCEF_CALLSPEC_PREFIX
WaiterThreadFunc( void* data ) GUCEF_CALLSPEC_SUFFIX
{
    SWaiterData* waiterData = static_cast< SWaiterData* >( data );
    waiterData->entered->FetchAdd( 1 );
    waiterData->waitResult = MT::ThreadWait( waiterData->target, waiterData->timeoutInMs );
    return 0;
}

/*-------------------------------------------------------------------------*/

/** What the thread that asks for the ids and the status of another thread sees */
struct SIdQueryData
{
    SIdQueryData( void )
        : target( GUCEF_NULL )
        , identityWhileRunning( 0 )
        , stop( false )
        , queries( 0 )
        , wrongIdentities( 0 )
        , wrongStatuses( 0 )
    {}

    MT::SThreadData* target;        /**< the thread data to ask, set before the query thread starts */
    TThreadId identityWhileRunning; /**< the identity of the thread of the target, set before the query thread starts */
    MT::CTAtomic< bool > stop;
    MT::CTAtomic< UInt32 > queries;
    MT::CTAtomic< UInt32 > wrongIdentities;
    MT::CTAtomic< UInt32 > wrongStatuses;
};

/*-------------------------------------------------------------------------*/

/** Asks for the ids and the status of the thread of another thread data, for as long as it is not told to stop */
UInt32 GUCEF_CALLSPEC_PREFIX
IdQueryThreadFunc( void* data ) GUCEF_CALLSPEC_SUFFIX
{
    SIdQueryData* queryData = static_cast< SIdQueryData* >( data );
    while ( !queryData->stop.Load( MT::MEMORDER_ACQUIRE ) )
    {
        // the identity of the thread for as long as it was not reaped, 0 after that: never something else
        TThreadId identity = MT::ThreadIdentity( queryData->target );
        if ( 0 != identity && identity != queryData->identityWhileRunning )
            queryData->wrongIdentities.FetchAdd( 1 );
        MT::ThreadID( queryData->target );
        MT::TThreadStatus status = MT::ThreadStatus( queryData->target );
        if ( MT::THREADSTATUS_RUNNING != status && MT::THREADSTATUS_FINISHED != status )
            queryData->wrongStatuses.FetchAdd( 1 );
        queryData->queries.FetchAdd( 1 );
    }
    return 0;
}

/*-------------------------------------------------------------------------*/

/** What a thread sees that reports that its work is done as the last thing it does */
struct SReuseData
{
    SReuseData( void )
        : runs( 0 )
        , done( 0 )
    {}

    MT::CTAtomic< UInt32 > runs;    /**< the number of threads that ran */
    MT::CTAtomic< UInt32 > done;    /**< the number of threads that are at the end of their thread function */
};

/*-------------------------------------------------------------------------*/

UInt32 GUCEF_CALLSPEC_PREFIX
ReuseThreadFunc( void* data ) GUCEF_CALLSPEC_SUFFIX
{
    SReuseData* reuseData = static_cast< SReuseData* >( data );
    reuseData->runs.FetchAdd( 1 );
    reuseData->done.FetchAdd( 1 );
    return 0;
}

/*-------------------------------------------------------------------------*/

/**
 *  An active object whose thread cycles until it is asked to stop, or which blocks in its cycle
 *  without looking at such a request, the thread that a forced deactivation has to kill.
 */
class CTestActiveObject : public MT::CActiveObject
{
    public:

    CTestActiveObject( void )
        : MT::CActiveObject()
        , cycles( 0 )
        , blockInCycle( false )
        , endedNotifications( 0 )
        , forcedEndedNotifications( 0 )
    {}

    virtual ~CTestActiveObject()
    {
        Deactivate( true, true );
    }

    MT::TThreadStatus GetStatus( void ) const
    {
        return GetThreadStatus();
    }

    virtual const MT::CILockable* AsLockable( void ) const GUCEF_VIRTUAL_OVERRIDE
    {
        return this;
    }

    MT::CTAtomic< UInt32 > cycles;
    MT::CTAtomic< bool > blockInCycle;
    MT::CTAtomic< UInt32 > endedNotifications;
    MT::CTAtomic< UInt32 > forcedEndedNotifications;

    protected:

    virtual bool OnThreadStart( void* taskdata ) GUCEF_VIRTUAL_OVERRIDE
    {
        return true;
    }

    virtual bool OnThreadCycle( void* taskdata ) GUCEF_VIRTUAL_OVERRIDE
    {
        cycles.FetchAdd( 1 );
        while ( blockInCycle.Load( MT::MEMORDER_ACQUIRE ) )
            MT::ThreadDelay( 10 );
        return false;
    }

    virtual void OnThreadEnded( void* taskdata, bool forced ) GUCEF_VIRTUAL_OVERRIDE
    {
        endedNotifications.FetchAdd( 1 );
        if ( forced )
            forcedEndedNotifications.FetchAdd( 1 );
    }

    private:

    CTestActiveObject( const CTestActiveObject& src );
    CTestActiveObject& operator=( const CTestActiveObject& src );
};

/*-------------------------------------------------------------------------*/

/** What a thread sees that does not end when it is killed */
struct SUnstoppableData
{
    SUnstoppableData( void )
        : running( false )
        , release( false )
        , done( false )
        , gone( false )
    {}

    MT::CTAtomic< bool > running;   /**< set by the thread once it runs */
    MT::CTAtomic< bool > release;   /**< the thread function runs until this is set */
    MT::CTAtomic< bool > done;      /**< set by the thread as the last thing its thread function does */
    MT::CTAtomic< bool > gone;      /**< set once the thread is beyond everything it does with its thread data, not on Windows */
};

/*-------------------------------------------------------------------------*/

#if ( GUCEF_PLATFORM != GUCEF_PLATFORM_MSWIN )

pthread_once_t ThreadGoneKeyOnce = PTHREAD_ONCE_INIT;
pthread_key_t ThreadGoneKey;

/**
 *  The destructor of a thread specific value. Those run when the thread exits, which is after its thread function
 *  returned and after the thread let go of its thread data: a wait for this is a wait for the last use of the thread data.
 */
extern "C" void
ThreadGoneNotify( void* gone )
{
    static_cast< MT::CTAtomic< bool >* >( gone )->Store( true, MT::MEMORDER_RELEASE );
}

/*-------------------------------------------------------------------------*/

extern "C" void
ThreadGoneKeyCreate( void )
{
    pthread_key_create( &ThreadGoneKey, &ThreadGoneNotify );
}

#endif

/*-------------------------------------------------------------------------*/

/**
 *  Runs until it is released without anything that ends a killed thread on the platforms that cancel a thread:
 *  it has no cancellation point.
 */
UInt32 GUCEF_CALLSPEC_PREFIX
UnstoppableThreadFunc( void* data ) GUCEF_CALLSPEC_SUFFIX
{
    SUnstoppableData* unstoppableData = static_cast< SUnstoppableData* >( data );
    #if ( GUCEF_PLATFORM != GUCEF_PLATFORM_MSWIN )
    pthread_once( &ThreadGoneKeyOnce, &ThreadGoneKeyCreate );
    pthread_setspecific( ThreadGoneKey, &unstoppableData->gone );
    #endif
    unstoppableData->running.Store( true, MT::MEMORDER_RELEASE );
    while ( !unstoppableData->release.Load( MT::MEMORDER_ACQUIRE ) ) {}
    unstoppableData->done.Store( true, MT::MEMORDER_RELEASE );
    return 0;
}

/*-------------------------------------------------------------------------*/

/** What a thread that ends the thread of another thread data sees */
struct SKillerData
{
    SKillerData( void )
        : target( GUCEF_NULL )
        , entered( GUCEF_NULL )
        , killResult( 0 )
    {}

    MT::SThreadData* target;            /**< the thread data whose thread is ended, set before the killer starts */
    MT::CTAtomic< UInt32 >* entered;    /**< counts the killers that are about to kill */
    UInt32 killResult;                  /**< written by the killer, read after the killer was joined */
};

/*-------------------------------------------------------------------------*/

/** Ends the thread of another thread data */
UInt32 GUCEF_CALLSPEC_PREFIX
KillerThreadFunc( void* data ) GUCEF_CALLSPEC_SUFFIX
{
    SKillerData* killerData = static_cast< SKillerData* >( data );
    killerData->entered->FetchAdd( 1 );
    killerData->killResult = MT::ThreadKill( killerData->target );
    return 0;
}

/*-------------------------------------------------------------------------*/

/** What a thread that deactivates an active object sees */
struct SDeactivatorData
{
    SDeactivatorData( void )
        : target( GUCEF_NULL )
        , entered( GUCEF_NULL )
        , force( false )
        , deactivatorCount( WaiterCount )
    {}

    CTestActiveObject* target;
    MT::CTAtomic< UInt32 >* entered;
    bool force;
    UInt32 deactivatorCount;            /**< the number of deactivator threads that start together */
};

/*-------------------------------------------------------------------------*/

/** Deactivates an active object and waits for its thread, once every deactivator thread runs */
UInt32 GUCEF_CALLSPEC_PREFIX
DeactivatorThreadFunc( void* data ) GUCEF_CALLSPEC_SUFFIX
{
    SDeactivatorData* deactivatorData = static_cast< SDeactivatorData* >( data );
    deactivatorData->entered->FetchAdd( 1 );
    while ( deactivatorData->deactivatorCount != deactivatorData->entered->Load() )
        MT::ThreadDelay( 0 );
    deactivatorData->target->Deactivate( deactivatorData->force, true );
    return 0;
}

}; /* anonymous namespace */

/*-------------------------------------------------------------------------//
//                                                                         //
//      TESTS                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

void
PerformThreadDataTests( void )
{GUCEF_TRACE;

    GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "COMMENCING ThreadData TESTS" );

    GUCEF_TESTFW_SUITE_SCOPE( "gucefMT.ThreadData" );

    GUCEF_TESTFW_TESTCASE( "A thread that an earlier wait already joined is reported as finished by every later wait" )
    try
    {
        SThreadTestData testData;
        testData.td = MT::ThreadDataReserve();
        ASSERT_TRUE( GUCEF_NULL != testData.td );
        testData.hold.Store( true, MT::MEMORDER_RELEASE );
        ASSERT_TRUE( 0 != MT::ThreadCreate( testData.td, &ThreadTestFunc, &testData ) );

        // while it runs a wait times out and the thread is not joined
        ASSERT_TRUE( GUCEF_THREAD_WAIT_TIMEOUT == MT::ThreadWait( testData.td, 50 ) );

        testData.release.Store( true, MT::MEMORDER_RELEASE );
        ASSERT_TRUE( GUCEF_THREAD_WAIT_OK == MT::ThreadWait( testData.td, ThreadWaitLimitInMs ) );

        // it ended and was joined: waiting again for something that has finished succeeds, with a limit and without
        const UInt64 start = MT::PrecisionTickCount();
        ASSERT_TRUE( GUCEF_THREAD_WAIT_OK == MT::ThreadWait( testData.td, ThreadWaitLimitInMs ) );
        ASSERT_TRUE( GUCEF_THREAD_WAIT_OK == MT::ThreadWait( testData.td, 0 ) );
        ASSERT_TRUE( GUCEF_THREAD_WAIT_OK == MT::ThreadWait( testData.td, -1 ) );
        ASSERT_TRUE( ( MT::PrecisionTickCount() - start ) < ( 2 * MT::PrecisionTimerResolution() ) );

        // a thread that came to its end by itself is not one that a kill ended, and it stays finished
        ASSERT_TRUE( 0 == MT::ThreadKill( testData.td ) );
        ASSERT_TRUE( MT::THREADSTATUS_FINISHED == MT::ThreadStatus( testData.td ) );
        MT::ThreadDataCleanup( testData.td );

        // a thread data that never ran a thread has nothing that finished and nothing to end
        MT::SThreadData* unused = MT::ThreadDataReserve();
        ASSERT_TRUE( GUCEF_NULL != unused );
        ASSERT_TRUE( GUCEF_THREAD_WAIT_FAILED == MT::ThreadWait( unused, 50 ) );
        ASSERT_TRUE( 0 == MT::ThreadKill( unused ) );
        MT::ThreadDataCleanup( unused );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "ThreadID is valid and consistent right after ThreadCreate returns" )
    try
    {
        UInt32 zeroCount = 0;
        UInt32 mismatchCount = 0;
        UInt32 failedCount = 0;
        for ( UInt32 i=0; i<RaceIterations; ++i )
        {
            SThreadTestData testData;
            testData.td = MT::ThreadDataReserve();
            ASSERT_TRUE( GUCEF_NULL != testData.td );
            if ( 0 == MT::ThreadCreate( testData.td, &ThreadTestFunc, &testData ) )
            {
                ++failedCount;
                MT::ThreadDataCleanup( testData.td );
                continue;
            }

            // Read from the creating thread, concurrent with the new thread starting up
            TSystemThreadId idAfterCreate = MT::ThreadID( testData.td );

            ASSERT_TRUE( GUCEF_THREAD_WAIT_OK == MT::ThreadWait( testData.td, ThreadWaitLimitInMs ) );
            if ( 0 == idAfterCreate )
                ++zeroCount;
            else
            if ( idAfterCreate != testData.selfId )
                ++mismatchCount;
            MT::ThreadDataCleanup( testData.td );
        }
        ASSERT_TRUE( 0 == failedCount );
        ASSERT_TRUE( 0 == zeroCount );
        ASSERT_TRUE( 0 == mismatchCount );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Concurrently running threads have distinct non-zero ids as seen by creator and thread itself" )
    try
    {
        SThreadTestData testData[ DistinctThreadCount ];
        for ( UInt32 i=0; i<DistinctThreadCount; ++i )
        {
            testData[ i ].hold.Store( true, MT::MEMORDER_RELEASE );
            testData[ i ].td = MT::ThreadDataReserve();
            ASSERT_TRUE( GUCEF_NULL != testData[ i ].td );
            ASSERT_TRUE( 0 != MT::ThreadCreate( testData[ i ].td, &ThreadTestFunc, &testData[ i ] ) );
        }

        TSystemThreadId creatorIds[ DistinctThreadCount ];
        for ( UInt32 i=0; i<DistinctThreadCount; ++i )
        {
            creatorIds[ i ] = MT::ThreadID( testData[ i ].td );
            ASSERT_TRUE( 0 != creatorIds[ i ] );
        }
        for ( UInt32 i=0; i<DistinctThreadCount; ++i )
            for ( UInt32 n=i+1; n<DistinctThreadCount; ++n )
                ASSERT_TRUE( creatorIds[ i ] != creatorIds[ n ] );

        for ( UInt32 i=0; i<DistinctThreadCount; ++i )
            testData[ i ].release.Store( true, MT::MEMORDER_RELEASE );
        for ( UInt32 i=0; i<DistinctThreadCount; ++i )
        {
            ASSERT_TRUE( GUCEF_THREAD_WAIT_OK == MT::ThreadWait( testData[ i ].td, ThreadWaitLimitInMs ) );
            ASSERT_TRUE( creatorIds[ i ] == testData[ i ].selfId );
            MT::ThreadDataCleanup( testData[ i ].td );
        }
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Thread data without a running thread reports no affinity" )
    try
    {
        UInt64 affinityMask = 0;
        UInt32 affinityMaskSize = sizeof( affinityMask );
        UInt32 cpuId = 0;

        // thread data lives longer than its thread: before the thread is created
        MT::SThreadData* unused = MT::ThreadDataReserve();
        ASSERT_TRUE( GUCEF_NULL != unused );
        ASSERT_TRUE( 0 == MT::ThreadGetCpuAffinity( unused, affinityMaskSize, &affinityMask, &affinityMaskSize ) );
        affinityMask = 1;
        ASSERT_TRUE( 0 == MT::ThreadSetCpuAffinity( unused, sizeof( affinityMask ), &affinityMask ) );
        MT::ThreadDataCleanup( unused );

        // and after the thread ended and was joined: the questions are answered, whatever the platform has to say
        SThreadTestData testData;
        testData.td = MT::ThreadDataReserve();
        ASSERT_TRUE( GUCEF_NULL != testData.td );
        ASSERT_TRUE( 0 != MT::ThreadCreate( testData.td, &ThreadTestFunc, &testData ) );
        ASSERT_TRUE( GUCEF_THREAD_WAIT_OK == MT::ThreadWait( testData.td, ThreadWaitLimitInMs ) );
        affinityMaskSize = sizeof( affinityMask );
        MT::ThreadGetCpuAffinity( testData.td, affinityMaskSize, &affinityMask, &affinityMaskSize );
        MT::ThreadGetCpuAffinityByCpuId( testData.td, &cpuId );
        MT::ThreadDataCleanup( testData.td );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "The affinity of a thread can be asked from another thread while the thread ends and is joined" )
    try
    {
        for ( UInt32 i=0; i<RaceIterations; ++i )
        {
            SThreadTestData testData;
            testData.td = MT::ThreadDataReserve();
            ASSERT_TRUE( GUCEF_NULL != testData.td );
            testData.hold.Store( true, MT::MEMORDER_RELEASE );
            ASSERT_TRUE( 0 != MT::ThreadCreate( testData.td, &ThreadTestFunc, &testData ) );

            SAffinityQueryData queryData;
            queryData.target = testData.td;
            MT::SThreadData* queryThread = MT::ThreadDataReserve();
            ASSERT_TRUE( GUCEF_NULL != queryThread );
            ASSERT_TRUE( 0 != MT::ThreadCreate( queryThread, &AffinityQueryThreadFunc, &queryData ) );

            // the thread ends and is joined while the other thread keeps asking
            while ( 0 == queryData.queries.Load() )
                MT::ThreadDelay( 0 );
            testData.release.Store( true, MT::MEMORDER_RELEASE );
            ASSERT_TRUE( GUCEF_THREAD_WAIT_OK == MT::ThreadWait( testData.td, ThreadWaitLimitInMs ) );
            const UInt32 queriesAtJoin = queryData.queries.Load();
            while ( queriesAtJoin == queryData.queries.Load() )
                MT::ThreadDelay( 0 );

            queryData.stop.Store( true, MT::MEMORDER_RELEASE );
            ASSERT_TRUE( GUCEF_THREAD_WAIT_OK == MT::ThreadWait( queryThread, ThreadWaitLimitInMs ) );
            MT::ThreadDataCleanup( queryThread );
            MT::ThreadDataCleanup( testData.td );
        }
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Threads that wait for the same thread all see it end" )
    try
    {
        UInt32 notOkCount = 0;
        for ( UInt32 i=0; i<WaiterIterations; ++i )
        {
            SThreadTestData testData;
            testData.td = MT::ThreadDataReserve();
            ASSERT_TRUE( GUCEF_NULL != testData.td );
            testData.hold.Store( true, MT::MEMORDER_RELEASE );
            ASSERT_TRUE( 0 != MT::ThreadCreate( testData.td, &ThreadTestFunc, &testData ) );

            MT::CTAtomic< UInt32 > entered( 0 );
            SWaiterData waiterData[ WaiterCount ];
            MT::SThreadData* waiters[ WaiterCount ];
            for ( UInt32 n=0; n<WaiterCount; ++n )
            {
                waiterData[ n ].target = testData.td;
                waiterData[ n ].entered = &entered;
                // with a limit and without: both kinds of wait are in use
                waiterData[ n ].timeoutInMs = ( 0 == n % 2 ) ? ThreadWaitLimitInMs : -1;
                waiters[ n ] = MT::ThreadDataReserve();
                ASSERT_TRUE( GUCEF_NULL != waiters[ n ] );
                ASSERT_TRUE( 0 != MT::ThreadCreate( waiters[ n ], &WaiterThreadFunc, &waiterData[ n ] ) );
            }

            // every other round the thread ends while the waiters wait, else while they start to
            while ( WaiterCount != entered.Load() )
                MT::ThreadDelay( 0 );
            if ( 0 == i % 2 )
                MT::ThreadDelay( 2 );
            testData.release.Store( true, MT::MEMORDER_RELEASE );

            for ( UInt32 n=0; n<WaiterCount; ++n )
            {
                ASSERT_TRUE( GUCEF_THREAD_WAIT_OK == MT::ThreadWait( waiters[ n ], ThreadWaitLimitInMs ) );
                if ( GUCEF_THREAD_WAIT_OK != waiterData[ n ].waitResult )
                    ++notOkCount;
                MT::ThreadDataCleanup( waiters[ n ] );
            }
            ASSERT_TRUE( GUCEF_THREAD_WAIT_OK == MT::ThreadWait( testData.td, 0 ) );
            MT::ThreadDataCleanup( testData.td );
        }
        ASSERT_TRUE( 0 == notOkCount );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "A wait for a thread that runs times out while another thread waits for it too" )
    try
    {
        SThreadTestData testData;
        testData.td = MT::ThreadDataReserve();
        ASSERT_TRUE( GUCEF_NULL != testData.td );
        testData.hold.Store( true, MT::MEMORDER_RELEASE );
        ASSERT_TRUE( 0 != MT::ThreadCreate( testData.td, &ThreadTestFunc, &testData ) );

        MT::CTAtomic< UInt32 > entered( 0 );
        SWaiterData waiterData;
        waiterData.target = testData.td;
        waiterData.entered = &entered;
        waiterData.timeoutInMs = -1;
        MT::SThreadData* waiter = MT::ThreadDataReserve();
        ASSERT_TRUE( GUCEF_NULL != waiter );
        ASSERT_TRUE( 0 != MT::ThreadCreate( waiter, &WaiterThreadFunc, &waiterData ) );
        while ( 1 != entered.Load() )
            MT::ThreadDelay( 0 );
        MT::ThreadDelay( 20 );

        ASSERT_TRUE( GUCEF_THREAD_WAIT_TIMEOUT == MT::ThreadWait( testData.td, 0 ) );
        ASSERT_TRUE( GUCEF_THREAD_WAIT_TIMEOUT == MT::ThreadWait( testData.td, 50 ) );

        testData.release.Store( true, MT::MEMORDER_RELEASE );
        ASSERT_TRUE( GUCEF_THREAD_WAIT_OK == MT::ThreadWait( testData.td, ThreadWaitLimitInMs ) );
        ASSERT_TRUE( GUCEF_THREAD_WAIT_OK == MT::ThreadWait( waiter, ThreadWaitLimitInMs ) );
        ASSERT_TRUE( GUCEF_THREAD_WAIT_OK == waiterData.waitResult );
        MT::ThreadDataCleanup( waiter );
        MT::ThreadDataCleanup( testData.td );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "A wait for a thread returns when that thread ended, also when the thread data runs a next thread by then" )
    try
    {
        UInt32 waitsForTheNextThread = 0;
        for ( UInt32 i=0; i<NextThreadIterations && 0 == waitsForTheNextThread; ++i )
        {
            SThreadTestData testData;
            testData.td = MT::ThreadDataReserve();
            ASSERT_TRUE( GUCEF_NULL != testData.td );
            testData.hold.Store( true, MT::MEMORDER_RELEASE );
            ASSERT_TRUE( 0 != MT::ThreadCreate( testData.td, &ThreadTestFunc, &testData ) );

            MT::CTAtomic< UInt32 > entered( 0 );
            SWaiterData waiterData;
            waiterData.target = testData.td;
            waiterData.entered = &entered;
            waiterData.timeoutInMs = ( 0 == i % 2 ) ? ThreadWaitLimitInMs : -1;
            MT::SThreadData* waiter = MT::ThreadDataReserve();
            ASSERT_TRUE( GUCEF_NULL != waiter );
            ASSERT_TRUE( 0 != MT::ThreadCreate( waiter, &WaiterThreadFunc, &waiterData ) );
            while ( 1 != entered.Load() )
                MT::ThreadDelay( 0 );

            // the waiter is in its wait by now: a waiter that starts its wait later than the next thread waits for that one
            MT::ThreadDelay( NextThreadSettleTimeInMs );

            // the thread ends and the thread data gets a next thread right away, which runs on
            SThreadTestData nextTestData;
            nextTestData.td = testData.td;
            nextTestData.hold.Store( true, MT::MEMORDER_RELEASE );
            testData.release.Store( true, MT::MEMORDER_RELEASE );
            ASSERT_TRUE( 0 != MT::ThreadCreate( testData.td, &ThreadTestFunc, &nextTestData ) );

            // the wait was for the thread that ended: it does not go on to wait for the next thread
            if ( GUCEF_THREAD_WAIT_OK != MT::ThreadWait( waiter, NextThreadWaitLimitInMs ) )
                ++waitsForTheNextThread;
            ASSERT_TRUE( MT::THREADSTATUS_RUNNING == MT::ThreadStatus( testData.td ) );
            ASSERT_TRUE( 0 != MT::ThreadIdentity( testData.td ) );
            ASSERT_TRUE( GUCEF_THREAD_WAIT_TIMEOUT == MT::ThreadWait( testData.td, 0 ) );

            nextTestData.release.Store( true, MT::MEMORDER_RELEASE );
            ASSERT_TRUE( GUCEF_THREAD_WAIT_OK == MT::ThreadWait( testData.td, ThreadWaitLimitInMs ) );
            ASSERT_TRUE( GUCEF_THREAD_WAIT_OK == MT::ThreadWait( waiter, ThreadWaitLimitInMs ) );
            ASSERT_TRUE( GUCEF_THREAD_WAIT_OK == waiterData.waitResult );
            ASSERT_TRUE( MT::THREADSTATUS_FINISHED == MT::ThreadStatus( testData.td ) );
            MT::ThreadDataCleanup( waiter );
            MT::ThreadDataCleanup( testData.td );
        }
        ASSERT_TRUE( 0 == waitsForTheNextThread );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    #if ( ( GUCEF_PLATFORM == GUCEF_PLATFORM_LINUX ) || ( GUCEF_PLATFORM == GUCEF_PLATFORM_MACOS ) || ( GUCEF_PLATFORM == GUCEF_PLATFORM_MSWIN ) )

    // the platforms that can end a thread that runs: Android and Emscripten can not
    GUCEF_TESTFW_TESTCASE( "A kill of a thread leaves the next thread of the thread data alone" )
    try
    {
        UInt32 nextThreadsLetGoOf = 0;
        UInt32 nextThreadsNotRunning = 0;
        UInt32 killsWithoutAThreadThatEnded = 0;
        for ( UInt32 i=0; i<NextThreadIterations; ++i )
        {
            // a thread that a kill does not end on the platforms that cancel a thread: the kill waits for its end
            SUnstoppableData unstoppableData;
            MT::SThreadData* td = MT::ThreadDataReserve();
            ASSERT_TRUE( GUCEF_NULL != td );
            ASSERT_TRUE( 0 != MT::ThreadCreate( td, &UnstoppableThreadFunc, &unstoppableData ) );
            while ( !unstoppableData.running.Load( MT::MEMORDER_ACQUIRE ) )
                MT::ThreadDelay( 0 );

            MT::CTAtomic< UInt32 > entered( 0 );
            SKillerData killerData;
            killerData.target = td;
            killerData.entered = &entered;
            MT::SThreadData* killer = MT::ThreadDataReserve();
            ASSERT_TRUE( GUCEF_NULL != killer );
            ASSERT_TRUE( 0 != MT::ThreadCreate( killer, &KillerThreadFunc, &killerData ) );
            while ( 1 != entered.Load() )
                MT::ThreadDelay( 0 );

            // the killer is in its kill by now: a killer that starts its kill later than the next thread ends that one
            MT::ThreadDelay( NextThreadSettleTimeInMs );

            // the thread comes to its end, or was terminated, and the thread data gets a next thread right away
            SThreadTestData nextTestData;
            nextTestData.td = td;
            nextTestData.hold.Store( true, MT::MEMORDER_RELEASE );
            unstoppableData.release.Store( true, MT::MEMORDER_RELEASE );
            ASSERT_TRUE( 0 != MT::ThreadCreate( td, &ThreadTestFunc, &nextTestData ) );
            ASSERT_TRUE( GUCEF_THREAD_WAIT_OK == MT::ThreadWait( killer, ThreadWaitLimitInMs ) );

            // the kill was for the thread that ended: the next thread is still the thread of the thread data and it runs
            if ( 1 != killerData.killResult )
                ++killsWithoutAThreadThatEnded;
            if ( 0 == MT::ThreadIdentity( td ) )
                ++nextThreadsLetGoOf;
            if ( MT::THREADSTATUS_RUNNING != MT::ThreadStatus( td ) || GUCEF_THREAD_WAIT_TIMEOUT != MT::ThreadWait( td, 0 ) )
                ++nextThreadsNotRunning;

            nextTestData.release.Store( true, MT::MEMORDER_RELEASE );
            ASSERT_TRUE( GUCEF_THREAD_WAIT_OK == MT::ThreadWait( td, ThreadWaitLimitInMs ) );
            MT::ThreadDataCleanup( killer );
            MT::ThreadDataCleanup( td );
        }
        ASSERT_TRUE( 0 == killsWithoutAThreadThatEnded );
        ASSERT_TRUE( 0 == nextThreadsLetGoOf );
        ASSERT_TRUE( 0 == nextThreadsNotRunning );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "A thread can be killed the moment it was created, the threads after it still start and end" )
    try
    {
        UInt32 killsThatFailed = 0;
        for ( UInt32 i=0; i<KillAtStartIterations; ++i )
        {
            SThreadTestData testData;
            testData.td = MT::ThreadDataReserve();
            ASSERT_TRUE( GUCEF_NULL != testData.td );
            testData.hold.Store( true, MT::MEMORDER_RELEASE );
            ASSERT_TRUE( 0 != MT::ThreadCreate( testData.td, &ThreadTestFunc, &testData ) );
            if ( 0 == MT::ThreadKill( testData.td ) || MT::THREADSTATUS_KILLED != MT::ThreadStatus( testData.td ) )
                ++killsThatFailed;
            MT::ThreadDataCleanup( testData.td );
        }
        ASSERT_TRUE( 0 == killsThatFailed );

        // a kill that leaves a lock of the operating system locked shows here: no thread starts anymore
        SThreadTestData lastData;
        lastData.td = MT::ThreadDataReserve();
        ASSERT_TRUE( GUCEF_NULL != lastData.td );
        ASSERT_TRUE( 0 != MT::ThreadCreate( lastData.td, &ThreadTestFunc, &lastData ) );
        ASSERT_TRUE( GUCEF_THREAD_WAIT_OK == MT::ThreadWait( lastData.td, ThreadWaitLimitInMs ) );
        ASSERT_TRUE( MT::THREADSTATUS_FINISHED == MT::ThreadStatus( lastData.td ) );
        MT::ThreadDataCleanup( lastData.td );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "A thread can be killed while another thread waits for it" )
    try
    {
        for ( UInt32 i=0; i<KillIterations; ++i )
        {
            SThreadTestData testData;
            testData.td = MT::ThreadDataReserve();
            ASSERT_TRUE( GUCEF_NULL != testData.td );
            testData.hold.Store( true, MT::MEMORDER_RELEASE );
            ASSERT_TRUE( 0 != MT::ThreadCreate( testData.td, &ThreadTestFunc, &testData ) );
            ASSERT_TRUE( MT::THREADSTATUS_RUNNING == MT::ThreadStatus( testData.td ) );

            MT::CTAtomic< UInt32 > entered( 0 );
            SWaiterData waiterData;
            waiterData.target = testData.td;
            waiterData.entered = &entered;
            waiterData.timeoutInMs = ( 0 == i % 2 ) ? ThreadWaitLimitInMs : -1;
            MT::SThreadData* waiter = MT::ThreadDataReserve();
            ASSERT_TRUE( GUCEF_NULL != waiter );
            ASSERT_TRUE( 0 != MT::ThreadCreate( waiter, &WaiterThreadFunc, &waiterData ) );
            while ( 1 != entered.Load() )
                MT::ThreadDelay( 0 );
            if ( 0 == i % 2 )
                MT::ThreadDelay( 2 );

            // the thread never ends by itself: it is never released
            ASSERT_TRUE( 0 != MT::ThreadKill( testData.td ) );

            // there is nothing left to end
            ASSERT_TRUE( 0 == MT::ThreadKill( testData.td ) );

            ASSERT_TRUE( GUCEF_THREAD_WAIT_OK == MT::ThreadWait( waiter, ThreadWaitLimitInMs ) );
            ASSERT_TRUE( GUCEF_THREAD_WAIT_OK == waiterData.waitResult );
            ASSERT_TRUE( GUCEF_THREAD_WAIT_OK == MT::ThreadWait( testData.td, 0 ) );
            ASSERT_TRUE( MT::THREADSTATUS_KILLED == MT::ThreadStatus( testData.td ) );
            MT::ThreadDataCleanup( waiter );
            MT::ThreadDataCleanup( testData.td );
        }
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    #endif

    #if ( ( GUCEF_PLATFORM == GUCEF_PLATFORM_LINUX ) || ( GUCEF_PLATFORM == GUCEF_PLATFORM_MACOS ) )

    // The platforms that cancel a thread, which gives back the lock of the thread data it waits with. Not Windows: a thread
    // that is terminated while it uses the thread data of another thread can leave that thread data locked, see ThreadKill()
    GUCEF_TESTFW_TESTCASE( "A thread that is killed while it waits for another thread leaves the thread data of that thread of use" )
    try
    {
        for ( UInt32 i=0; i<KillIterations; ++i )
        {
            SThreadTestData testData;
            testData.td = MT::ThreadDataReserve();
            ASSERT_TRUE( GUCEF_NULL != testData.td );
            testData.hold.Store( true, MT::MEMORDER_RELEASE );
            ASSERT_TRUE( 0 != MT::ThreadCreate( testData.td, &ThreadTestFunc, &testData ) );

            MT::CTAtomic< UInt32 > entered( 0 );
            SWaiterData waiterData;
            waiterData.target = testData.td;
            waiterData.entered = &entered;
            waiterData.timeoutInMs = ( 0 == i % 2 ) ? ThreadWaitLimitInMs : -1;
            MT::SThreadData* waiter = MT::ThreadDataReserve();
            ASSERT_TRUE( GUCEF_NULL != waiter );
            ASSERT_TRUE( 0 != MT::ThreadCreate( waiter, &WaiterThreadFunc, &waiterData ) );
            while ( 1 != entered.Load() )
                MT::ThreadDelay( 0 );
            if ( 0 == i % 2 )
                MT::ThreadDelay( 2 );

            // the waiter is ended in its wait or right before it
            ASSERT_TRUE( 0 != MT::ThreadKill( waiter ) );
            ASSERT_TRUE( GUCEF_THREAD_WAIT_OK == MT::ThreadWait( waiter, 0 ) );

            // the thread it waited for is not affected: it runs, can be asked about and can be waited for
            ASSERT_TRUE( MT::THREADSTATUS_RUNNING == MT::ThreadStatus( testData.td ) );
            ASSERT_TRUE( 0 != MT::ThreadIdentity( testData.td ) );
            ASSERT_TRUE( GUCEF_THREAD_WAIT_TIMEOUT == MT::ThreadWait( testData.td, 0 ) );
            testData.release.Store( true, MT::MEMORDER_RELEASE );
            ASSERT_TRUE( GUCEF_THREAD_WAIT_OK == MT::ThreadWait( testData.td, ThreadWaitLimitInMs ) );
            ASSERT_TRUE( MT::THREADSTATUS_FINISHED == MT::ThreadStatus( testData.td ) );
            MT::ThreadDataCleanup( waiter );
            MT::ThreadDataCleanup( testData.td );
        }
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    #endif

    #if ( GUCEF_PLATFORM != GUCEF_PLATFORM_MSWIN )

    // The platforms where a thread can run on after a kill: a kill gives up on it after 5 seconds, at once where threads cannot be ended.
    // What this asserts is that the thread data is of use until it is cleaned up and that the thread comes to its end after that.
    // That the thread does not use thread data that was freed on its way out only shows in a run with the address sanitizer.
    GUCEF_TESTFW_LONG_TESTCASE( "A thread that a kill gave up on ends after its thread data was cleaned up" )
    try
    {
        SUnstoppableData unstoppableData;
        MT::SThreadData* td = MT::ThreadDataReserve();
        ASSERT_TRUE( GUCEF_NULL != td );
        ASSERT_TRUE( 0 != MT::ThreadCreate( td, &UnstoppableThreadFunc, &unstoppableData ) );
        while ( !unstoppableData.running.Load( MT::MEMORDER_ACQUIRE ) )
            MT::ThreadDelay( 0 );

        // the thread runs on: it is let go of, which is not a thread that was ended
        ASSERT_TRUE( 0 == MT::ThreadKill( td ) );
        ASSERT_FALSE( unstoppableData.done.Load( MT::MEMORDER_ACQUIRE ) );
        ASSERT_TRUE( MT::THREADSTATUS_KILLED == MT::ThreadStatus( td ) );
        ASSERT_TRUE( 0 == MT::ThreadIdentity( td ) );
        ASSERT_TRUE( GUCEF_THREAD_WAIT_OK == MT::ThreadWait( td, 0 ) );
        MT::ThreadDataCleanup( td );

        // the thread comes to its end without the thread data it ran with: it is gone once it is beyond its last use of that
        ASSERT_FALSE( unstoppableData.gone.Load( MT::MEMORDER_ACQUIRE ) );
        unstoppableData.release.Store( true, MT::MEMORDER_RELEASE );
        while ( !unstoppableData.gone.Load( MT::MEMORDER_ACQUIRE ) )
            MT::ThreadDelay( 0 );
        ASSERT_TRUE( unstoppableData.done.Load( MT::MEMORDER_ACQUIRE ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_LONG_TESTCASE( "Thread data runs a next thread while a thread that a kill gave up on still runs" )
    try
    {
        SUnstoppableData unstoppableData;
        MT::SThreadData* td = MT::ThreadDataReserve();
        ASSERT_TRUE( GUCEF_NULL != td );
        ASSERT_TRUE( 0 != MT::ThreadCreate( td, &UnstoppableThreadFunc, &unstoppableData ) );
        while ( !unstoppableData.running.Load( MT::MEMORDER_ACQUIRE ) )
            MT::ThreadDelay( 0 );
        ASSERT_TRUE( 0 == MT::ThreadKill( td ) );

        SThreadTestData testData;
        testData.td = td;
        testData.hold.Store( true, MT::MEMORDER_RELEASE );
        ASSERT_TRUE( 0 != MT::ThreadCreate( td, &ThreadTestFunc, &testData ) );
        const TThreadId identity = MT::ThreadIdentity( td );
        ASSERT_TRUE( 0 != identity );

        // the end of the thread that was let go of is not the end of the thread that the thread data has
        unstoppableData.release.Store( true, MT::MEMORDER_RELEASE );
        while ( !unstoppableData.gone.Load( MT::MEMORDER_ACQUIRE ) )
            MT::ThreadDelay( 0 );
        ASSERT_TRUE( unstoppableData.done.Load( MT::MEMORDER_ACQUIRE ) );
        ASSERT_TRUE( MT::THREADSTATUS_RUNNING == MT::ThreadStatus( td ) );
        ASSERT_TRUE( identity == MT::ThreadIdentity( td ) );
        ASSERT_TRUE( GUCEF_THREAD_WAIT_TIMEOUT == MT::ThreadWait( td, 0 ) );

        testData.release.Store( true, MT::MEMORDER_RELEASE );
        ASSERT_TRUE( GUCEF_THREAD_WAIT_OK == MT::ThreadWait( td, ThreadWaitLimitInMs ) );
        ASSERT_TRUE( MT::THREADSTATUS_FINISHED == MT::ThreadStatus( td ) );
        MT::ThreadDataCleanup( td );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    #endif

    GUCEF_TESTFW_TESTCASE( "The ids and the status of a thread can be asked from another thread while the thread ends and is joined" )
    try
    {
        UInt32 wrongIdentities = 0;
        UInt32 wrongStatuses = 0;
        for ( UInt32 i=0; i<RaceIterations; ++i )
        {
            SThreadTestData testData;
            testData.td = MT::ThreadDataReserve();
            ASSERT_TRUE( GUCEF_NULL != testData.td );
            testData.hold.Store( true, MT::MEMORDER_RELEASE );
            ASSERT_TRUE( 0 != MT::ThreadCreate( testData.td, &ThreadTestFunc, &testData ) );

            SIdQueryData queryData;
            queryData.target = testData.td;
            queryData.identityWhileRunning = MT::ThreadIdentity( testData.td );
            ASSERT_TRUE( 0 != queryData.identityWhileRunning );
            MT::SThreadData* queryThread = MT::ThreadDataReserve();
            ASSERT_TRUE( GUCEF_NULL != queryThread );
            ASSERT_TRUE( 0 != MT::ThreadCreate( queryThread, &IdQueryThreadFunc, &queryData ) );

            // the thread ends and is joined while the other thread keeps asking
            while ( 0 == queryData.queries.Load() )
                MT::ThreadDelay( 0 );
            testData.release.Store( true, MT::MEMORDER_RELEASE );
            ASSERT_TRUE( GUCEF_THREAD_WAIT_OK == MT::ThreadWait( testData.td, ThreadWaitLimitInMs ) );
            const UInt32 queriesAtJoin = queryData.queries.Load();
            while ( queriesAtJoin == queryData.queries.Load() )
                MT::ThreadDelay( 0 );

            queryData.stop.Store( true, MT::MEMORDER_RELEASE );
            ASSERT_TRUE( GUCEF_THREAD_WAIT_OK == MT::ThreadWait( queryThread, ThreadWaitLimitInMs ) );
            wrongIdentities += queryData.wrongIdentities.Load();
            wrongStatuses += queryData.wrongStatuses.Load();
            MT::ThreadDataCleanup( queryThread );
            MT::ThreadDataCleanup( testData.td );
        }
        ASSERT_TRUE( 0 == wrongIdentities );
        ASSERT_TRUE( 0 == wrongStatuses );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "A thread that ended is reported as finished, with the id it ran with" )
    try
    {
        SThreadTestData testData;
        testData.td = MT::ThreadDataReserve();
        ASSERT_TRUE( GUCEF_NULL != testData.td );
        ASSERT_TRUE( MT::THREADSTATUS_UNDEFINED == MT::ThreadStatus( testData.td ) );
        ASSERT_TRUE( 0 == MT::ThreadID( testData.td ) );
        ASSERT_TRUE( 0 == MT::ThreadIdentity( testData.td ) );

        testData.hold.Store( true, MT::MEMORDER_RELEASE );
        ASSERT_TRUE( 0 != MT::ThreadCreate( testData.td, &ThreadTestFunc, &testData ) );
        ASSERT_TRUE( MT::THREADSTATUS_RUNNING == MT::ThreadStatus( testData.td ) );
        const TSystemThreadId idWhileRunning = MT::ThreadID( testData.td );
        ASSERT_TRUE( 0 != idWhileRunning );
        ASSERT_TRUE( 0 != MT::ThreadIdentity( testData.td ) );

        testData.release.Store( true, MT::MEMORDER_RELEASE );
        ASSERT_TRUE( GUCEF_THREAD_WAIT_OK == MT::ThreadWait( testData.td, ThreadWaitLimitInMs ) );
        ASSERT_TRUE( MT::THREADSTATUS_FINISHED == MT::ThreadStatus( testData.td ) );

        #if !GUCEF_SYSTEM_THREAD_ID_IS_THREAD_ID
        // the system id is a number for display and for thread listings: it stays what the thread ran with
        ASSERT_TRUE( idWhileRunning == MT::ThreadID( testData.td ) );
        #endif
        #if ( ( GUCEF_PLATFORM == GUCEF_PLATFORM_LINUX ) || ( GUCEF_PLATFORM == GUCEF_PLATFORM_MACOS ) )
        // the identity is what same-thread checks compare: a thread that was reaped has none, its value can be given to a next thread
        ASSERT_TRUE( 0 == MT::ThreadIdentity( testData.td ) );
        #endif
        MT::ThreadDataCleanup( testData.td );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Thread data runs a next thread right after the previous one came to its end, without a wait in between" )
    try
    {
        SReuseData reuseData;
        MT::SThreadData* td = MT::ThreadDataReserve();
        ASSERT_TRUE( GUCEF_NULL != td );
        UInt32 failedCount = 0;
        for ( UInt32 i=0; i<RaceIterations; ++i )
        {
            if ( 0 == MT::ThreadCreate( td, &ReuseThreadFunc, &reuseData ) )
            {
                ++failedCount;
                continue;
            }
            // the thread is at the very end of its thread function or beyond: it was not waited for
            while ( ( i + 1 ) != reuseData.done.Load() )
                MT::ThreadDelay( 0 );
        }
        ASSERT_TRUE( 0 == failedCount );
        ASSERT_TRUE( GUCEF_THREAD_WAIT_OK == MT::ThreadWait( td, ThreadWaitLimitInMs ) );
        ASSERT_TRUE( RaceIterations == reuseData.runs.Load() );
        ASSERT_TRUE( MT::THREADSTATUS_FINISHED == MT::ThreadStatus( td ) );
        MT::ThreadDataCleanup( td );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    // A thread that is terminated while the operating system takes it down can leave a lock of the process locked, after which no
    // thread gets to run its thread function: every next thread has to report that it did, within a time
    GUCEF_TESTFW_TESTCASE( "Thread data can be cleaned up the moment its thread has finished, the threads after it still start and end" )
    try
    {
        bool allFinished = true;
        for ( UInt32 i=0; i<CleanupIterations && allFinished; ++i )
        {
            struct MT::SThreadData* td = MT::ThreadDataReserve();
            ASSERT_TRUE( 0 != MT::ThreadCreate( td, &EndAtOnceThread, GUCEF_NULL ) );
            const UInt64 startTicks = MT::PrecisionTickCount();
            while ( MT::THREADSTATUS_FINISHED != MT::ThreadStatus( td ) && MT::PrecisionTimerTicksToMs( MT::PrecisionTickCount() - startTicks ) < CleanupThreadLimitInMs )
                MT::ThreadDelay( 0 );
            allFinished = MT::THREADSTATUS_FINISHED == MT::ThreadStatus( td );
            if ( allFinished )
                MT::ThreadDataCleanup( td );
        }
        ASSERT_TRUE( allFinished );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "An active object can be activated again as soon as it reports that it is not active" )
    try
    {
        CTestActiveObject activeObject;
        ASSERT_TRUE( MT::THREADSTATUS_UNDEFINED == activeObject.GetStatus() );
        for ( UInt32 i=0; i<ReactivateIterations; ++i )
        {
            const UInt32 cyclesBefore = activeObject.cycles.Load();
            ASSERT_TRUE( activeObject.Activate( GUCEF_NULL, 0, 0 ) );
            ASSERT_TRUE( 0 != activeObject.GetThreadID() );
            while ( cyclesBefore == activeObject.cycles.Load() )
                MT::ThreadDelay( 0 );
            ASSERT_TRUE( MT::THREADSTATUS_RUNNING == activeObject.GetStatus() );

            // asked to stop without a wait for it: the object reports that it is not active before its thread is gone
            activeObject.Deactivate( false, false );
            while ( activeObject.IsActive() )
                MT::ThreadDelay( 0 );
        }
        ASSERT_TRUE( GUCEF_THREAD_WAIT_OK == activeObject.WaitForThreadToFinish( ThreadWaitLimitInMs ) );
        ASSERT_TRUE( MT::THREADSTATUS_FINISHED == activeObject.GetStatus() );
        ASSERT_TRUE( ReactivateIterations == activeObject.endedNotifications.Load() );
        ASSERT_TRUE( 0 == activeObject.forcedEndedNotifications.Load() );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Threads that deactivate one active object at the same time all return with its thread ended" )
    try
    {
        const Float64 ticksPerMs = MT::PrecisionTimerResolution() / 1000.0;
        for ( UInt32 i=0; i<WaiterIterations; ++i )
        {
            CTestActiveObject activeObject;
            ASSERT_TRUE( activeObject.Activate( GUCEF_NULL, 0, 0 ) );
            while ( 0 == activeObject.cycles.Load() )
                MT::ThreadDelay( 0 );

            const UInt64 startTickCount = MT::PrecisionTickCount();
            MT::CTAtomic< UInt32 > entered( 0 );
            SDeactivatorData deactivatorData[ WaiterCount ];
            MT::SThreadData* deactivators[ WaiterCount ];
            for ( UInt32 n=0; n<WaiterCount; ++n )
            {
                deactivatorData[ n ].target = &activeObject;
                deactivatorData[ n ].entered = &entered;
                deactivatorData[ n ].force = ( 0 == n % 2 );
                deactivators[ n ] = MT::ThreadDataReserve();
                ASSERT_TRUE( GUCEF_NULL != deactivators[ n ] );
                ASSERT_TRUE( 0 != MT::ThreadCreate( deactivators[ n ], &DeactivatorThreadFunc, &deactivatorData[ n ] ) );
            }
            for ( UInt32 n=0; n<WaiterCount; ++n )
            {
                ASSERT_TRUE( GUCEF_THREAD_WAIT_OK == MT::ThreadWait( deactivators[ n ], ThreadWaitLimitInMs ) );
                MT::ThreadDataCleanup( deactivators[ n ] );
            }
            const Float64 deactivationTimeInMs = ( MT::PrecisionTickCount() - startTickCount ) / ticksPerMs;

            // whichever way the thread came to its end: it has ended and that is notified about once
            ASSERT_FALSE( activeObject.IsActive() );
            ASSERT_TRUE( GUCEF_THREAD_WAIT_OK == activeObject.WaitForThreadToFinish( 0 ) );
            ASSERT_TRUE( 1 == activeObject.endedNotifications.Load() );

            // A forced deactivation gives the thread 5 seconds to end by itself, which takes it a cycle: it is not ended by force.
            // Unless the machine is that busy that the thread did not get to run in that time, which is no error of the object.
            if ( deactivationTimeInMs < 4000 )
            {
                ASSERT_TRUE( 0 == activeObject.forcedEndedNotifications.Load() );
            }
        }
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "A deactivation that waits for the thread of an active object is about that thread, not about a next activation" )
    try
    {
        CTestActiveObject activeObject;
        UInt32 wrongNotifications = 0;
        UInt32 nextActivationsEnded = 0;
        for ( UInt32 i=0; i<NextActivationIterations && 0 == wrongNotifications && 0 == nextActivationsEnded; ++i )
        {
            const UInt32 cyclesBefore = activeObject.cycles.Load();
            ASSERT_TRUE( activeObject.Activate( GUCEF_NULL, 0, 0 ) );
            while ( cyclesBefore == activeObject.cycles.Load() )
                MT::ThreadDelay( 0 );

            // another thread asks the thread to stop and waits for it, with and without force
            MT::CTAtomic< UInt32 > entered( 0 );
            SDeactivatorData deactivatorData;
            deactivatorData.target = &activeObject;
            deactivatorData.entered = &entered;
            deactivatorData.force = ( 0 == i % 2 );
            deactivatorData.deactivatorCount = 1;
            MT::SThreadData* deactivator = MT::ThreadDataReserve();
            ASSERT_TRUE( GUCEF_NULL != deactivator );
            ASSERT_TRUE( 0 != MT::ThreadCreate( deactivator, &DeactivatorThreadFunc, &deactivatorData ) );

            // the object is activated again as soon as its thread ended on that request, while the other thread still is in its deactivation
            while ( activeObject.IsActive() )
                MT::ThreadDelay( 0 );
            const UInt32 cyclesAtEnd = activeObject.cycles.Load();
            ASSERT_TRUE( activeObject.Activate( GUCEF_NULL, 0, 0 ) );
            while ( cyclesAtEnd == activeObject.cycles.Load() )
                MT::ThreadDelay( 0 );
            ASSERT_TRUE( GUCEF_THREAD_WAIT_OK == MT::ThreadWait( deactivator, ThreadWaitLimitInMs ) );
            MT::ThreadDataCleanup( deactivator );

            // the deactivation ended the first thread, which notified about it: the next activation runs and has no end to notify about
            if ( ( 2 * i ) + 1 != activeObject.endedNotifications.Load() || 0 != activeObject.forcedEndedNotifications.Load() )
                ++wrongNotifications;
            if ( !activeObject.IsActive() || MT::THREADSTATUS_RUNNING != activeObject.GetStatus() )
                ++nextActivationsEnded;

            activeObject.Deactivate( false, true );
            ASSERT_FALSE( activeObject.IsActive() );
            ASSERT_TRUE( ( 2 * i ) + 2 == activeObject.endedNotifications.Load() );
        }
        ASSERT_TRUE( 0 == wrongNotifications );
        ASSERT_TRUE( 0 == nextActivationsEnded );
        ASSERT_TRUE( 0 == activeObject.forcedEndedNotifications.Load() );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    #if ( GUCEF_PLATFORM != GUCEF_PLATFORM_MSWIN )

    // the platforms where a thread is not suspended by another thread: on Windows the thread of this test would stay suspended
    GUCEF_TESTFW_TESTCASE( "An active object that is paused by force is still active and cannot be activated again" )
    try
    {
        CTestActiveObject activeObject;
        ASSERT_TRUE( activeObject.Activate( GUCEF_NULL, 0, 0 ) );
        while ( 0 == activeObject.cycles.Load() )
            MT::ThreadDelay( 0 );

        activeObject.Pause( true );
        ASSERT_TRUE( activeObject.IsActive() );
        ASSERT_TRUE( MT::THREADSTATUS_RUNNING == activeObject.GetStatus() );

        // an object that reports that it is not active while its thread runs lets Activate() wait for that thread without end
        if ( activeObject.IsActive() )
        {
            ASSERT_FALSE( activeObject.Activate( GUCEF_NULL, 0, 0 ) );
        }

        activeObject.Deactivate( false, true );
        ASSERT_FALSE( activeObject.IsActive() );
        ASSERT_TRUE( 1 == activeObject.endedNotifications.Load() );
        ASSERT_TRUE( MT::THREADSTATUS_FINISHED == activeObject.GetStatus() );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    #endif

    #if ( ( GUCEF_PLATFORM == GUCEF_PLATFORM_LINUX ) || ( GUCEF_PLATFORM == GUCEF_PLATFORM_MACOS ) || ( GUCEF_PLATFORM == GUCEF_PLATFORM_MSWIN ) )

    // a forced deactivation gives the thread 5 seconds before it kills it
    GUCEF_TESTFW_LONG_TESTCASE( "A forced deactivation kills the thread of an active object that does not respond" )
    try
    {
        CTestActiveObject activeObject;
        activeObject.blockInCycle.Store( true, MT::MEMORDER_RELEASE );
        ASSERT_TRUE( activeObject.Activate( GUCEF_NULL, 0, 0 ) );
        while ( 0 == activeObject.cycles.Load() )
            MT::ThreadDelay( 0 );

        activeObject.Deactivate( true, true );

        ASSERT_TRUE( 1 == activeObject.endedNotifications.Load() );
        ASSERT_TRUE( 1 == activeObject.forcedEndedNotifications.Load() );
        ASSERT_TRUE( GUCEF_THREAD_WAIT_OK == activeObject.WaitForThreadToFinish( 0 ) );
        ASSERT_TRUE( MT::THREADSTATUS_KILLED == activeObject.GetStatus() );
        ASSERT_TRUE( 1 == activeObject.cycles.Load() );

        // the object is of use again
        activeObject.blockInCycle.Store( false, MT::MEMORDER_RELEASE );
        ASSERT_FALSE( activeObject.IsActive() );
        ASSERT_TRUE( activeObject.Activate( GUCEF_NULL, 0, 0 ) );
        while ( 1 == activeObject.cycles.Load() )
            MT::ThreadDelay( 0 );
        ASSERT_TRUE( MT::THREADSTATUS_RUNNING == activeObject.GetStatus() );
        activeObject.Deactivate( false, true );
        ASSERT_TRUE( 2 == activeObject.endedNotifications.Load() );
        ASSERT_TRUE( MT::THREADSTATUS_FINISHED == activeObject.GetStatus() );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    #endif

    GUCEF_TESTFW_TESTCASE( "Thread CPU time advances while the thread computes, not while it waits" )
    try
    {
        const UInt64 cpuBeforeSleep = MT::GetCurrentThreadCpuTimeInNs();
        MT::ThreadDelay( 500 );
        const UInt64 cpuAfterSleep = MT::GetCurrentThreadCpuTimeInNs();
        ASSERT_TRUE( cpuAfterSleep >= cpuBeforeSleep );
        ASSERT_TRUE( cpuAfterSleep - cpuBeforeSleep < 250000000 );

        // computes until the thread has used 100 ms; the wall clock bounds the loop should the CPU time not advance
        volatile UInt32 sink = 0;
        const UInt64 startTicks = MT::PrecisionTickCount();
        Float64 elapsedMs = 0.0;
        UInt64 used = 0;
        while ( used < 100000000 && elapsedMs < 60000.0 )
        {
            for ( UInt32 i=0; i<100000; ++i )
                sink = sink + i;
            used = MT::GetCurrentThreadCpuTimeInNs() - cpuAfterSleep;
            elapsedMs = MT::PrecisionTimerTicksToMs( MT::PrecisionTickCount() - startTicks );
        }
        ASSERT_TRUE( used >= 100000000 );

        // one thread cannot use more time than passes, but for the tick the platform advances the time by
        ASSERT_TRUE( (Float64) used / 1000000.0 <= elapsedMs + 32.0 );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/
