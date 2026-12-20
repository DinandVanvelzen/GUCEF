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

#ifndef GUCEF_MT_CSCOPEMUTEX_H
#include "gucefMT_CScopeMutex.h"
#define GUCEF_MT_CSCOPEMUTEX_H
#endif /* GUCEF_MT_CSCOPEMUTEX_H ? */

#ifndef GUCEF_MT_DVMTOSWRAP_H
#include "gucefMT_dvmtoswrap.h"
#define GUCEF_MT_DVMTOSWRAP_H
#endif /* GUCEF_MT_DVMTOSWRAP_H ? */

#ifndef GUCEF_MT_CACTIVEOBJECT_H
#include "gucefMT_CActiveObject.h"
#define GUCEF_MT_CACTIVEOBJECT_H
#endif /* GUCEF_MT_CACTIVEOBJECT_H ? */

#ifndef GUCEF_MT_CTATOMIC_H
#include "gucefMT_CTAtomic.h"
#define GUCEF_MT_CTATOMIC_H
#endif /* GUCEF_MT_CTATOMIC_H ? */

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

#ifndef GUCEF_CORE_CTHREADCURRENTCONTEXTARBITER_H
#include "gucefCORE_CThreadCurrentContextArbiter.h"
#define GUCEF_CORE_CTHREADCURRENTCONTEXTARBITER_H
#endif /* GUCEF_CORE_CTHREADCURRENTCONTEXTARBITER_H ? */

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_TEST_FRAMEWORK_H
#include "gucef_test_framework.h"
#define GUCEF_TEST_FRAMEWORK_H
#endif /* GUCEF_TEST_FRAMEWORK_H ? */

#ifndef GUCEF_CORE_TESTAPP_TESTALLOCATIONCOUNTER_H
#include "TestAllocationCounter.h"
#define GUCEF_CORE_TESTAPP_TESTALLOCATIONCOUNTER_H
#endif /* GUCEF_CORE_TESTAPP_TESTALLOCATIONCOUNTER_H ? */

#include "TestThreadCurrentContextArbiter.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      MACROS                                                             //
//                                                                         //
//-------------------------------------------------------------------------*/

#define ERRORHERE       GUCEF_TESTFW_ERRORHERE
#define ASSERT_TRUE(t)  GUCEF_TESTFW_ASSERT_TRUE(t)
#define ASSERT_FALSE(t) GUCEF_TESTFW_ASSERT_FALSE(t)

using namespace GUCEF;
using namespace GUCEF::CORE;

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

/** The calls of the owners in the order they were made, with the thread they were made on */
class CCallLog
{
    public:

    CCallLog( void ) : m_lock(), m_calls(), m_threads() {}

    void Add( const CString& call )
    {
        MT::CScopeMutex lock( m_lock );
        m_calls.push_back( call );
        m_threads.push_back( MT::GetCurrentThreadID() );
    }

    UInt32 GetCount( void ) const
    {
        MT::CScopeMutex lock( m_lock );
        return (UInt32) m_calls.size();
    }

    CString GetCall( UInt32 index ) const
    {
        MT::CScopeMutex lock( m_lock );
        return index < m_calls.size() ? m_calls[ index ] : CString();
    }

    TThreadId GetThread( UInt32 index ) const
    {
        MT::CScopeMutex lock( m_lock );
        return index < m_threads.size() ? m_threads[ index ] : 0;
    }

    /** The calls joined with a space, such as "A.restore A.release B.restore" */
    CString GetAll( void ) const
    {
        MT::CScopeMutex lock( m_lock );
        CString all;
        for ( size_t i=0; i<m_calls.size(); ++i )
        {
            if ( i > 0 )
                all += " ";
            all += m_calls[ i ];
        }
        return all;
    }

    void Clear( void )
    {
        MT::CScopeMutex lock( m_lock );
        m_calls.clear();
        m_threads.clear();
    }

    private:

    MT::CMutex m_lock;
    GUCEF::vector< CString > m_calls;
    GUCEF::vector< TThreadId > m_threads;
};

/*-------------------------------------------------------------------------*/

/** An owner that records its calls in a log */
class CRecordingOwner : public CIThreadCurrentContextOwner
{
    public:

    CRecordingOwner( const char* name, CCallLog& log )
        : CIThreadCurrentContextOwner()
        , m_name( name )
        , m_releaseCall( CString( name ) + ".release" )
        , m_restoreCall( CString( name ) + ".restore" )
        , m_log( log )
    {
    }

    virtual void ReleaseThreadCurrentContext( void ) GUCEF_VIRTUAL_OVERRIDE { m_log.Add( m_releaseCall ); }

    virtual void RestoreThreadCurrentContext( void ) GUCEF_VIRTUAL_OVERRIDE { m_log.Add( m_restoreCall ); }

    virtual const CString& GetThreadCurrentContextOwnerName( void ) const GUCEF_VIRTUAL_OVERRIDE { return m_name; }

    private:

    CString m_name;
    CString m_releaseCall;
    CString m_restoreCall;
    CCallLog& m_log;
};

/*-------------------------------------------------------------------------*/

/** An owner that only counts its calls: it allocates nothing itself */
class CCountingOwner : public CIThreadCurrentContextOwner
{
    public:

    explicit CCountingOwner( const char* name )
        : CIThreadCurrentContextOwner()
        , releases( 0 )
        , restores( 0 )
        , m_name( name )
    {
    }

    virtual void ReleaseThreadCurrentContext( void ) GUCEF_VIRTUAL_OVERRIDE { releases.FetchAdd( 1 ); }

    virtual void RestoreThreadCurrentContext( void ) GUCEF_VIRTUAL_OVERRIDE { restores.FetchAdd( 1 ); }

    virtual const CString& GetThreadCurrentContextOwnerName( void ) const GUCEF_VIRTUAL_OVERRIDE { return m_name; }

    MT::CTAtomic< Int32 > releases;
    MT::CTAtomic< Int32 > restores;

    private:

    CString m_name;
};

/*-------------------------------------------------------------------------*/

/**
 *  Runs on a thread of the task manager: waits until its peer task runs on its thread too, activates its owner
 *  there, waits until the peer has activated its own, and notes what the arbiter reports for its thread
 */
class CActivateOnThreadTask : public CTaskConsumer
{
    public:

    CActivateOnThreadTask( CThreadCurrentContextArbiter& arbiter, CIThreadCurrentContextOwner* owner )
        : CTaskConsumer()
        , running( false )
        , activated( false )
        , done( false )
        , threadId( 0 )
        , activeAfterPeerActivated( GUCEF_NULL )
        , peer( GUCEF_NULL )
        , m_arbiter( arbiter )
        , m_owner( owner )
    {
    }

    virtual CString GetType( void ) const GUCEF_VIRTUAL_OVERRIDE { return "TestThreadCurrentContextArbiter::CActivateOnThreadTask"; }

    virtual bool OnTaskCycle( CTaskPtr ) GUCEF_VIRTUAL_OVERRIDE
    {
        threadId = MT::GetCurrentThreadID();
        running.Store( true );
        if ( GUCEF_NULL != peer )
            WaitForFlag( peer->running, 5000 );

        m_arbiter.Activate( m_owner );
        activated.Store( true );

        if ( GUCEF_NULL != peer )
            WaitForFlag( peer->activated, 5000 );
        activeAfterPeerActivated = m_arbiter.GetActiveOwner();
        done.Store( true );
        return true;
    }

    virtual void OnTaskEnded( CTaskPtr, bool ) GUCEF_VIRTUAL_OVERRIDE {}

    static bool WaitForFlag( const MT::CTAtomic< bool >& flag, UInt32 timeoutInMs )
    {
        UInt32 waited = 0;
        while ( !flag.Load() && waited < timeoutInMs )
        {
            MT::PrecisionDelay( 2 );
            waited += 2;
        }
        return flag.Load();
    }

    MT::CTAtomic< bool > running;
    MT::CTAtomic< bool > activated;
    MT::CTAtomic< bool > done;
    TThreadId threadId;
    CIThreadCurrentContextOwner* activeAfterPeerActivated;
    CActivateOnThreadTask* peer;

    private:

    CThreadCurrentContextArbiter& m_arbiter;
    CIThreadCurrentContextOwner* m_owner;
};


/*-------------------------------------------------------------------------*/

/** Makes the owner active on its own thread and ends without a release, as a thread that lost its window does */
class CActivateOnOwnThread : public MT::CActiveObject
{
    public:

    CActivateOnOwnThread( CThreadCurrentContextArbiter& arbiter, CIThreadCurrentContextOwner* owner )
        : MT::CActiveObject()
        , ownThreadId( 0 )
        , ownThreadSerial( 0 )
        , activeAtStart( GUCEF_NULL )
        , activeAtEnd( GUCEF_NULL )
        , m_arbiter( arbiter )
        , m_owner( owner )
    {
    }

    virtual ~CActivateOnOwnThread() {}

    TThreadId ownThreadId;
    UInt64 ownThreadSerial;
    CIThreadCurrentContextOwner* activeAtStart;
    CIThreadCurrentContextOwner* activeAtEnd;

    protected:

    virtual bool OnThreadStart( void* ) GUCEF_VIRTUAL_OVERRIDE { return true; }

    virtual bool OnThreadCycle( void* ) GUCEF_VIRTUAL_OVERRIDE
    {
        ownThreadId = MT::GetCurrentThreadID();
        ownThreadSerial = MT::GetCurrentThreadSerial();
        activeAtStart = m_arbiter.GetActiveOwner();
        m_arbiter.Activate( m_owner );
        activeAtEnd = m_arbiter.GetActiveOwner();
        return true;
    }

    virtual void OnThreadEnding( void*, bool ) GUCEF_VIRTUAL_OVERRIDE {}
    virtual void OnThreadEnded( void*, bool ) GUCEF_VIRTUAL_OVERRIDE {}

    private:

    CActivateOnOwnThread( const CActivateOnOwnThread& src );
    CActivateOnOwnThread& operator=( const CActivateOnOwnThread& src );

    virtual const MT::CILockable* AsLockable( void ) const GUCEF_VIRTUAL_OVERRIDE { return this; }

    CThreadCurrentContextArbiter& m_arbiter;
    CIThreadCurrentContextOwner* m_owner;
};

typedef CTSharedPtr< CActivateOnThreadTask, MT::CMutex > TActivateOnThreadTaskPtr;

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

void
PerformThreadCurrentContextArbiterTests( void )
{GUCEF_TRACE;

    GUCEF_LOG( LOGLEVEL_NORMAL, "COMMENCING THREAD CURRENT CONTEXT ARBITER TESTS" );
    GUCEF_TESTFW_SUITE_SCOPE( "ThreadCurrentContextArbiter" );

    GUCEF_TESTFW_TESTCASE( "Test: The release of the active owner is made before the restore of the next one, and the active owner is recorded" )
        try
        {
            CThreadCurrentContextArbiter arbiter;
            CCallLog log;
            CRecordingOwner ownerA( "A", log );
            CRecordingOwner ownerB( "B", log );
            ASSERT_TRUE( arbiter.RegisterOwner( &ownerA ) );
            ASSERT_TRUE( arbiter.RegisterOwner( &ownerB ) );
            ASSERT_TRUE( 2 == arbiter.GetOwnerCount() );
            ASSERT_TRUE( GUCEF_NULL == arbiter.GetActiveOwner() );

            // nothing is active yet: nothing to release
            arbiter.Activate( &ownerA );
            ASSERT_TRUE( &ownerA == arbiter.GetActiveOwner() );
            ASSERT_TRUE( log.GetAll() == "A.restore" );

            arbiter.Activate( &ownerB );
            ASSERT_TRUE( &ownerB == arbiter.GetActiveOwner() );
            ASSERT_TRUE( log.GetAll() == "A.restore A.release B.restore" );

            arbiter.Activate( &ownerA );
            ASSERT_TRUE( &ownerA == arbiter.GetActiveOwner() );
            ASSERT_TRUE( log.GetAll() == "A.restore A.release B.restore B.release A.restore" );

            // all of it on the calling thread
            TThreadId thisThread = MT::GetCurrentThreadID();
            for ( UInt32 i=0; i<log.GetCount(); ++i )
                ASSERT_TRUE( thisThread == log.GetThread( i ) );

            arbiter.UnregisterOwner( &ownerA );
            arbiter.UnregisterOwner( &ownerB );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Test: Activating the owner that is active already makes no call" )
        try
        {
            CThreadCurrentContextArbiter arbiter;
            CCallLog log;
            CRecordingOwner ownerA( "A", log );
            CRecordingOwner ownerB( "B", log );
            ASSERT_TRUE( arbiter.RegisterOwner( &ownerA ) );
            ASSERT_TRUE( arbiter.RegisterOwner( &ownerB ) );

            arbiter.Activate( &ownerA );
            log.Clear();
            for ( UInt32 i=0; i<10; ++i )
                arbiter.Activate( &ownerA );
            ASSERT_TRUE( 0 == log.GetCount() );
            ASSERT_TRUE( &ownerA == arbiter.GetActiveOwner() );

            arbiter.Activate( &ownerB );
            log.Clear();
            arbiter.Activate( &ownerB );
            arbiter.Activate( &ownerB );
            ASSERT_TRUE( 0 == log.GetCount() );

            arbiter.UnregisterOwner( &ownerA );
            arbiter.UnregisterOwner( &ownerB );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Test: Null and unregistered owners are refused, and an owner registers once" )
        try
        {
            CThreadCurrentContextArbiter arbiter;
            CCallLog log;
            CRecordingOwner ownerA( "A", log );
            CRecordingOwner ownerB( "B", log );

            ASSERT_FALSE( arbiter.RegisterOwner( GUCEF_NULL ) );
            ASSERT_TRUE( arbiter.RegisterOwner( &ownerA ) );
            ASSERT_FALSE( arbiter.RegisterOwner( &ownerA ) );
            ASSERT_TRUE( 1 == arbiter.GetOwnerCount() );

            arbiter.Activate( GUCEF_NULL );
            ASSERT_TRUE( GUCEF_NULL == arbiter.GetActiveOwner() );

            // not registered: no call, no change of the active owner
            arbiter.Activate( &ownerA );
            arbiter.Activate( &ownerB );
            ASSERT_TRUE( &ownerA == arbiter.GetActiveOwner() );
            ASSERT_TRUE( log.GetAll() == "A.restore" );

            // unregistering an owner that is not registered does nothing
            arbiter.UnregisterOwner( &ownerB );
            arbiter.UnregisterOwner( GUCEF_NULL );
            ASSERT_TRUE( log.GetAll() == "A.restore" );

            arbiter.UnregisterOwner( &ownerA );
            ASSERT_TRUE( 0 == arbiter.GetOwnerCount() );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Test: Unregistering the active owner releases it, unregistering another owner makes no call" )
        try
        {
            CThreadCurrentContextArbiter arbiter;
            CCallLog log;
            CRecordingOwner ownerA( "A", log );
            CRecordingOwner ownerB( "B", log );
            ASSERT_TRUE( arbiter.RegisterOwner( &ownerA ) );
            ASSERT_TRUE( arbiter.RegisterOwner( &ownerB ) );

            arbiter.Activate( &ownerA );
            log.Clear();

            // B is registered and not active: nothing to release
            arbiter.UnregisterOwner( &ownerB );
            ASSERT_TRUE( 0 == log.GetCount() );
            ASSERT_TRUE( &ownerA == arbiter.GetActiveOwner() );

            arbiter.UnregisterOwner( &ownerA );
            ASSERT_TRUE( log.GetAll() == "A.release" );
            ASSERT_TRUE( MT::GetCurrentThreadID() == log.GetThread( 0 ) );
            ASSERT_TRUE( GUCEF_NULL == arbiter.GetActiveOwner() );
            ASSERT_TRUE( 0 == arbiter.GetOwnerCount() );

            // the thread has no active owner now: the next owner is restored without a release
            ASSERT_TRUE( arbiter.RegisterOwner( &ownerB ) );
            log.Clear();
            arbiter.Activate( &ownerB );
            ASSERT_TRUE( log.GetAll() == "B.restore" );
            arbiter.UnregisterOwner( &ownerB );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Test: The active owner is kept per thread: two task manager threads activate different owners without releasing each other" )
        try
        {
            CThreadCurrentContextArbiter arbiter;
            CCallLog log;
            CRecordingOwner ownerA( "A", log );
            CRecordingOwner ownerB( "B", log );
            ASSERT_TRUE( arbiter.RegisterOwner( &ownerA ) );
            ASSERT_TRUE( arbiter.RegisterOwner( &ownerB ) );

            // the thread of the test has A active
            arbiter.Activate( &ownerA );
            log.Clear();

            TActivateOnThreadTaskPtr taskA( GUCEF_NEW CActivateOnThreadTask( arbiter, &ownerA ) );
            TActivateOnThreadTaskPtr taskB( GUCEF_NEW CActivateOnThreadTask( arbiter, &ownerB ) );
            taskA->peer = taskB.GetPointerAlways();
            taskB->peer = taskA.GetPointerAlways();

            ThreadPoolPtr pool = CCoreGlobal::Instance()->GetTaskManager().GetOrCreateThreadPool( "TestThreadCurrentContextArbiter" );
            CFutureResult startedA = pool->StartTaskWithConsumer( taskA );
            CFutureResult startedB = pool->StartTaskWithConsumer( taskB );
            ASSERT_FALSE( startedA.HasNoFuture() );
            ASSERT_FALSE( startedB.HasNoFuture() );
            ASSERT_TRUE( CActivateOnThreadTask::WaitForFlag( taskA->done, 10000 ) );
            ASSERT_TRUE( CActivateOnThreadTask::WaitForFlag( taskB->done, 10000 ) );

            // two threads, other than the one of the test
            ASSERT_TRUE( taskA->threadId != taskB->threadId );
            ASSERT_TRUE( taskA->threadId != MT::GetCurrentThreadID() );
            ASSERT_TRUE( taskB->threadId != MT::GetCurrentThreadID() );

            // each thread has its own owner active, also after the other thread activated its owner
            ASSERT_TRUE( &ownerA == taskA->activeAfterPeerActivated );
            ASSERT_TRUE( &ownerB == taskB->activeAfterPeerActivated );
            ASSERT_TRUE( &ownerA == arbiter.GetActiveOwner() );

            // each thread restored its owner once, and nothing was released: on no thread another owner was active
            ASSERT_TRUE( 2 == log.GetCount() );
            for ( UInt32 i=0; i<log.GetCount(); ++i )
            {
                CString call = log.GetCall( i );
                ASSERT_TRUE( call == "A.restore" || call == "B.restore" );
                ASSERT_TRUE( call == "A.restore" ? log.GetThread( i ) == taskA->threadId : log.GetThread( i ) == taskB->threadId );
            }

            // the test thread still hands over on its own: A is released there, B is restored there
            log.Clear();
            arbiter.Activate( &ownerB );
            ASSERT_TRUE( log.GetAll() == "A.release B.restore" );
            ASSERT_TRUE( MT::GetCurrentThreadID() == log.GetThread( 0 ) && MT::GetCurrentThreadID() == log.GetThread( 1 ) );

            arbiter.UnregisterOwner( &ownerA );
            arbiter.UnregisterOwner( &ownerB );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Test: Unregistering an owner that is active on another thread makes no call on this thread" )
        try
        {
            CThreadCurrentContextArbiter arbiter;
            CCallLog log;
            CRecordingOwner ownerA( "A", log );
            ASSERT_TRUE( arbiter.RegisterOwner( &ownerA ) );

            TActivateOnThreadTaskPtr task( GUCEF_NEW CActivateOnThreadTask( arbiter, &ownerA ) );
            ThreadPoolPtr pool = CCoreGlobal::Instance()->GetTaskManager().GetOrCreateThreadPool( "TestThreadCurrentContextArbiter" );
            CFutureResult started = pool->StartTaskWithConsumer( task );
            ASSERT_FALSE( started.HasNoFuture() );
            ASSERT_TRUE( CActivateOnThreadTask::WaitForFlag( task->done, 10000 ) );
            ASSERT_TRUE( log.GetAll() == "A.restore" );

            // active on the thread of the task, not on this one: the owner is not asked to release on this thread
            log.Clear();
            arbiter.UnregisterOwner( &ownerA );
            ASSERT_TRUE( 0 == log.GetCount() );
            ASSERT_TRUE( GUCEF_NULL == arbiter.GetActiveOwner() );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Test: A new thread with the id of one that ended starts with no owner active" )
        try
        {
            // threads one after the other: the system gives the memory, and with it the id, of an ended thread to a new one
            CThreadCurrentContextArbiter arbiter;
            CCallLog log;
            CRecordingOwner ownerA( "A", log );
            ASSERT_TRUE( arbiter.RegisterOwner( &ownerA ) );

            const UInt32 threadCount = 200;
            GUCEF::set< TThreadId > threadIds;
            GUCEF::set< UInt64 > threadSerials;
            threadSerials.insert( MT::GetCurrentThreadSerial() );
            ASSERT_TRUE( 0 != MT::GetCurrentThreadSerial() );
            ASSERT_TRUE( MT::GetCurrentThreadSerial() == MT::GetCurrentThreadSerial() );
            for ( UInt32 i=0; i<threadCount; ++i )
            {
                CActivateOnOwnThread thread( arbiter, &ownerA );
                ASSERT_TRUE( thread.Activate( GUCEF_NULL ) );
                ASSERT_TRUE( thread.WaitForThreadToFinish( 30000 ) );
                ASSERT_TRUE( GUCEF_NULL == thread.activeAtStart );
                ASSERT_TRUE( &ownerA == thread.activeAtEnd );
                threadIds.insert( thread.ownThreadId );
                threadSerials.insert( thread.ownThreadSerial );
            }

            // the owner was made active on each thread, none counted as having it active already
            ASSERT_TRUE( threadCount == log.GetCount() );
            ASSERT_TRUE( threadCount + 1 == threadSerials.size() );
            GUCEF_LOG( LOGLEVEL_NORMAL, "Threads: " << threadCount << ", thread ids: " << (UInt32) threadIds.size() );
            #if ( GUCEF_PLATFORM == GUCEF_PLATFORM_LINUX )
            ASSERT_TRUE( threadIds.size() < threadCount );
            #endif
            ASSERT_TRUE( GUCEF_NULL == arbiter.GetActiveOwner() );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Test: An activation allocates nothing once the thread has been seen" )
        try
        {
            if ( !CORETEST::IsAllocationCountingAvailable() )
            {
                GUCEF_LOG( LOGLEVEL_NORMAL, "Allocations are not counted: " << CORETEST::GetAllocationCountingUnavailableReason() );
            }
            else
            {
                CThreadCurrentContextArbiter arbiter;
                CCountingOwner ownerA( "A" );
                CCountingOwner ownerB( "B" );
                ASSERT_TRUE( arbiter.RegisterOwner( &ownerA ) );
                ASSERT_TRUE( arbiter.RegisterOwner( &ownerB ) );

                // the first activation on this thread makes its entry
                arbiter.Activate( &ownerA );
                arbiter.Activate( &ownerB );

                const UInt32 rounds = 1000;
                CORETEST::StartAllocationCounting();
                for ( UInt32 i=0; i<rounds; ++i )
                {
                    arbiter.Activate( &ownerA );    // release B, restore A
                    arbiter.Activate( &ownerA );    // already active
                    arbiter.Activate( &ownerB );    // release A, restore B
                    arbiter.GetActiveOwner();
                }
                UInt32 allocations = CORETEST::StopAllocationCounting();
                ASSERT_TRUE( 0 == allocations );

                // the owners were really handed over: A and B were restored once at the start and once per round, released once per round
                ASSERT_TRUE( (Int32) ( rounds + 1 ) == ownerA.restores.Load() );
                ASSERT_TRUE( (Int32) ( rounds + 1 ) == ownerB.restores.Load() );
                ASSERT_TRUE( (Int32) ( rounds + 1 ) == ownerA.releases.Load() );
                ASSERT_TRUE( (Int32) rounds == ownerB.releases.Load() );

                arbiter.UnregisterOwner( &ownerA );
                arbiter.UnregisterOwner( &ownerB );
            }
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Test: The process has one arbiter on CCoreGlobal that takes owners" )
        try
        {
            CThreadCurrentContextArbiter& arbiter = CCoreGlobal::Instance()->GetThreadCurrentContextArbiter();
            ASSERT_TRUE( &arbiter == &CCoreGlobal::Instance()->GetThreadCurrentContextArbiter() );

            CCallLog log;
            CRecordingOwner owner( "GlobalTestOwner", log );
            const UInt32 before = arbiter.GetOwnerCount();
            ASSERT_TRUE( arbiter.RegisterOwner( &owner ) );
            ASSERT_TRUE( before + 1 == arbiter.GetOwnerCount() );
            arbiter.Activate( &owner );
            ASSERT_TRUE( &owner == arbiter.GetActiveOwner() );
            arbiter.UnregisterOwner( &owner );
            ASSERT_TRUE( log.GetAll() == "GlobalTestOwner.restore GlobalTestOwner.release" );
            ASSERT_TRUE( before == arbiter.GetOwnerCount() );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_LOG( LOGLEVEL_NORMAL, "ALL THREAD CURRENT CONTEXT ARBITER TESTS COMPLETED" );
}

/*-------------------------------------------------------------------------*/
