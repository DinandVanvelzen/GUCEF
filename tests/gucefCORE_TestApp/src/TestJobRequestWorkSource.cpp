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

#include "gucefMT_dvmtoswrap.h"
#include "gucefMT_CSemaphore.h"
#include "gucefMT_CScopeMutex.h"
#include "CTFactory.h"
#include "gucefCORE_CTaskManager.h"
#include "gucefCORE_CTaskConsumer.h"
#include "gucefCORE_CCoreGlobal.h"
#include "gucefCORE_CIMonotonicClock.h"
#include "gucefCORE_CIJobWorkItemSink.h"
#include "gucefCORE_CJobRequestWorkSource.h"
#include "gucefCORE_CJobSchedulerFileStateStore.h"
#include "dvcppfileutils.h"
#include "gucefCORE_Logging.h"
#include "gucef_test_framework.h"
#include "TestJobSchedulerSupport.h"
#include "TestJsonDataNodeFidelity.h"
#include "TestJobRequestWorkSource.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

#define ASSERT_TRUE(t)  GUCEF_TESTFW_ASSERT_TRUE(t)
#define ASSERT_FALSE(t) GUCEF_TESTFW_ASSERT_FALSE(t)

using namespace GUCEF;
using namespace CORETEST;

typedef CORE::CJobSchedulerTestAccess TAccess;

namespace {

/** A request of the test task type: 'value' names the run in the run log */
CORE::SJobRequest
MakeRq( const CORE::CString& key, const CORE::CString& reason, const CORE::CString& value, const CORE::CString& lane = CORE::CString::Empty,
        UInt32 blockMs = 0, bool fail = false )
{
    CORE::SJobRequest request;
    request.key = key;
    request.reason = reason;
    request.publicLabel = "label " + value;
    request.laneName = lane;
    request.payload.SetNodeType( GUCEF_DATATYPE_OBJECT );
    request.payload.SetAttribute( "value", value );
    request.payload.SetAttribute( "cycles", 1 );
    request.payload.SetAttribute( "blockMs", blockMs );
    request.payload.SetAttribute( "fail", fail );
    return request;
}

/*-------------------------------------------------------------------------*/

CORE::CJobRetryPolicy
MakeRetry( UInt32 maxAttempts, UInt64 initialMs, UInt64 maxMs )
{
    CORE::CJobRetryPolicy retry;
    retry.SetMaxAttempts( maxAttempts );
    retry.SetBackoffInitialMs( initialMs );
    retry.SetBackoffMaxMs( maxMs );
    retry.SetJitterPercent( 0 );
    return retry;
}

/*-------------------------------------------------------------------------*/

CORE::SJobRequestStatus
StatusOf( const CORE::CJobRequestWorkSource& source, const CORE::CString& key )
{
    CORE::SJobRequestStatus status;
    source.GetRequest( key, status );
    return status;
}

/*-------------------------------------------------------------------------*/

UInt64
Evaluations( const CORE::CJobRequestWorkSource& source )
{
    CORE::CDataNode status;
    source.GetStatus( status, 0, false );
    return status.GetAttributeValueOrChildValueByName( "evaluations" ).AsUInt64( 0, true );
}

/*-------------------------------------------------------------------------*/

/** A scheduler of the test task type on manual clocks (manual dispatch), with lanes, and a request source attached as job "requests" */
class CRqWorld
{
    public:

    CManualClocks clocks;
    CMemoryJobStateStore store;
    CORE::CJobRequestWorkSource source;
    CORE::JobSchedulerPtr scheduler;
    bool started;

    explicit CRqWorld( const char* name, const char* jobLane = "main" )
        : clocks( JsUtc( 10 ) ), store(), source(), scheduler(), started( false )
    {
        scheduler = MakeJsScheduler( MakeJsSettings( name ), &clocks );
        source.SetClock( &clocks.utc );
        source.SetStateStore( &store );
        source.SetRetryPolicy( MakeRetry( 3, 1000, 4000 ) );
        AddLane( jobLane, 1 );
        m_jobLane = jobLane;
    }

    ~CRqWorld() { Stop(); }

    void AddLane( const char* laneName, UInt32 maxConcurrent )
    {
        CORE::CJobLaneDefinition lane;
        lane.SetName( laneName );
        lane.SetMaxConcurrent( maxConcurrent );
        CORE::CString error;
        scheduler->AddLane( lane, error );
    }

    bool Start( void )
    {
        CORE::CJobDefinition job = MakeJsJob( "requests", CORE::CJobTrigger::WorkSource(), "unused" );
        job.SetLaneName( m_jobLane );
        CORE::CString error;
        if ( !source.Attach( scheduler, job, error ) )
            return false;
        started = TAccess::StartManual( *scheduler, error );
        return started;
    }

    void Stop( void )
    {
        source.Detach();
        DropJsScheduler( scheduler );
    }

    private:

    CORE::CString m_jobLane;
};

/*-------------------------------------------------------------------------*/

/** A sink for a source without a scheduler: takes or refuses every item */
class CRqSink : public CORE::CIJobWorkItemSink
{
    public:

    explicit CRqSink( bool accept ) : CORE::CIJobWorkItemSink(), items(), m_accept( accept ) {}
    virtual ~CRqSink() GUCEF_VIRTUAL_OVERRIDE {}
    virtual bool Dispatch( const CORE::SJobWorkItem& item ) GUCEF_VIRTUAL_OVERRIDE { items.push_back( item ); return m_accept; }

    CORE::TJobWorkItemVector items;

    private:

    bool m_accept;
};

/*-------------------------------------------------------------------------*/

/**
 *  A gate per run value: the gated task posts 'started' when it begins and holds its thread until the test posts 'release', so the tests see which
 *  runs are under way at the same time without relying on how long anything takes. The wait of the task is bounded (GateSafetyMs) so that a failing
 *  test never hangs the application
 */
struct SJrGate
{
    MT::CSemaphore started;
    MT::CSemaphore release;

    SJrGate( void ) : started( 0 ), release( 0 ) {}
};

static const UInt32 GateSafetyMs = 30000;
static MT::CMutex g_jrGateLock;
static GUCEF::map< CORE::CString, SJrGate* > g_jrGates;

SJrGate*
FindGate( const CORE::CString& value )
{
    MT::CScopeMutex lock( g_jrGateLock );
    GUCEF::map< CORE::CString, SJrGate* >::iterator i = g_jrGates.find( value );
    return i == g_jrGates.end() ? GUCEF_NULL : (*i).second;
}

/** The gates of a test, removed when it ends (each gate is released first, so no task waits on a gone gate) */
class CJrGates
{
    public:

    CJrGates( void ) : m_values() {}

    ~CJrGates()
    {
        ReleaseAll();
        Clear();
    }

    /** Every gate opens: no task of the test waits any more */
    void ReleaseAll( void )
    {
        for ( size_t i=0; i<m_values.size(); ++i )
            Release( m_values[ i ] );
    }

    void Add( const CORE::CString& value )
    {
        MT::CScopeMutex lock( g_jrGateLock );
        g_jrGates[ value ] = GUCEF_NEW SJrGate();
        m_values.push_back( value );
    }

    /** Waits until the run of the value began (bounded by GateSafetyMs: a run that never begins fails the test, it does not hang it) */
    bool WaitStarted( const CORE::CString& value )
    {
        SJrGate* gate = FindGate( value );
        return GUCEF_NULL != gate && 0 == gate->started.WaitOrTimeout( GateSafetyMs );
    }

    /** Whether the run of the value began, without waiting */
    bool HasStarted( const CORE::CString& value )
    {
        SJrGate* gate = FindGate( value );
        if ( GUCEF_NULL == gate || 0 != gate->started.TryWait() )
            return false;
        gate->started.Post();
        return true;
    }

    void Release( const CORE::CString& value )
    {
        SJrGate* gate = FindGate( value );
        if ( GUCEF_NULL != gate )
            gate->release.Post();
    }

    /** After the scheduler of the test is gone: the gates are deleted */
    void Clear( void )
    {
        MT::CScopeMutex lock( g_jrGateLock );
        for ( size_t i=0; i<m_values.size(); ++i )
        {
            GUCEF::map< CORE::CString, SJrGate* >::iterator g = g_jrGates.find( m_values[ i ] );
            if ( g != g_jrGates.end() )
            {
                GUCEF_DELETE (*g).second;
                g_jrGates.erase( g );
            }
        }
        m_values.clear();
    }

    private:

    CORE::CString::StringVector m_values;
};

/*-------------------------------------------------------------------------*/

/** Opens every gate when the scope of a test ends, before its scheduler goes (declared after the world) */
class CJrGateReleaser
{
    public:

    explicit CJrGateReleaser( CJrGates& gates ) : m_gates( gates ) {}
    ~CJrGateReleaser() { m_gates.ReleaseAll(); }

    private:

    CJrGates& m_gates;
};

/*-------------------------------------------------------------------------*/

/** The task data of the gated task: the value of the test task, another task type */
class CJrGateTaskData : public CJsTestTaskData
{
    public:

    static const CORE::CString TaskType;

    CJrGateTaskData( void ) : CJsTestTaskData() {}
    CJrGateTaskData( const CJrGateTaskData& src ) : CJsTestTaskData( src ) {}
    virtual ~CJrGateTaskData() GUCEF_VIRTUAL_OVERRIDE {}

    virtual const CORE::CString& GetTaskTypeName( void ) const GUCEF_VIRTUAL_OVERRIDE { return TaskType; }
    virtual CORE::CICloneable* Clone( void ) const GUCEF_VIRTUAL_OVERRIDE { return GUCEF_NEW CJrGateTaskData( *this ); }
    virtual const CORE::CString& GetClassTypeName( void ) const GUCEF_VIRTUAL_OVERRIDE { return TaskType; }
    virtual const char* GetCloneableTypeName( void ) const GUCEF_VIRTUAL_OVERRIDE { return CloneableTypeName(); }
    static const char* CloneableTypeName( void ) { return "CORETEST::CJrGateTaskData"; }
};

const CORE::CString CJrGateTaskData::TaskType = "JrGateTask";

/*-------------------------------------------------------------------------*/

/** The gated task: posts the start of its run and waits for the release by the test on its own thread */
class CJrGateTask : public CORE::CTaskConsumer
{
    public:

    CJrGateTask( void ) : CORE::CTaskConsumer() {}
    virtual ~CJrGateTask() GUCEF_VIRTUAL_OVERRIDE {}

    virtual CORE::CString GetType( void ) const GUCEF_VIRTUAL_OVERRIDE { return CJrGateTaskData::TaskType; }
    virtual const CORE::CString& GetClassTypeName( void ) const GUCEF_VIRTUAL_OVERRIDE { return CJrGateTaskData::TaskType; }

    virtual bool OnTaskCycle( CORE::CTaskPtr task ) GUCEF_VIRTUAL_OVERRIDE
    {
        const CJrGateTaskData* data = task.IsNULL() ? GUCEF_NULL : MT::CICloneable::CloneableAs< CJrGateTaskData >( task->GetTaskData() );
        SJrGate* gate = GUCEF_NULL != data ? FindGate( data->value ) : GUCEF_NULL;
        if ( GUCEF_NULL != gate )
        {
            gate->started.Post();
            gate->release.WaitOrTimeout( GateSafetyMs );
        }
        return true;
    }

    virtual void OnTaskEnded( CORE::CTaskPtr task, bool wasForced ) GUCEF_VIRTUAL_OVERRIDE
    {
        CORE::CTaskConsumer::OnTaskEnded( task, wasForced );
    }
};

typedef CORE::CTFactory< CORE::CTaskConsumer, CJrGateTask, MT::CMutex > TJrGateTaskFactory;
typedef CORE::CTFactory< CORE::CIDataNodeSerializableTaskData, CJrGateTaskData, MT::CMutex > TJrGateTaskDataFactory;
static TJrGateTaskFactory g_jrGateTaskFactory;
static TJrGateTaskDataFactory g_jrGateTaskDataFactory;

/** A request of the gated task */
CORE::SJobRequest
MakeGatedRq( const CORE::CString& key, const CORE::CString& reason, const CORE::CString& value, const CORE::CString& lane = CORE::CString::Empty )
{
    CORE::SJobRequest request = MakeRq( key, reason, value, lane );
    request.taskTypeName = CJrGateTaskData::TaskType;
    return request;
}

/*-------------------------------------------------------------------------*/

/** Manual dispatch cycles until the condition of the gates holds (bounded by GateSafetyMs) */
bool
CycleUntilStarted( CORE::CJobScheduler& scheduler, CJrGates& gates, const CORE::CString& value )
{
    const UInt64 start = CORE::CSystemMonotonicClock::Instance().GetMonotonicTimeInMs();
    while ( CORE::CSystemMonotonicClock::Instance().GetMonotonicTimeInMs() - start < GateSafetyMs )
    {
        TAccess::Cycle( scheduler );
        if ( gates.HasStarted( value ) )
            return true;
        MT::ThreadDelay( 1 );
    }
    return false;
}

}; /* anonymous namespace */

/*-------------------------------------------------------------------------*/

static void
PerformCoalescingTests( void )
{
    GUCEF_TESTFW_TESTCASE( "JR-T1: requests for a queued key coalesce: the reasons are added, one run" )
    {
        CRqWorld world( "jr-t1" );
        ASSERT_TRUE( world.Start() );
        ClearJsRunLog();
        CORE::CString refusal;
        ASSERT_TRUE( CORE::JOBREQUESTANSWER_QUEUED == world.source.Request( MakeRq( "align:a", "tax-12", "t1" ), refusal ) );
        ASSERT_TRUE( CORE::JOBREQUESTANSWER_COALESCED == world.source.Request( MakeRq( "align:a", "broker-345", "t1" ), refusal ) );
        ASSERT_TRUE( CORE::JOBREQUESTANSWER_COALESCED == world.source.Request( MakeRq( "align:a", "tax-12", "t1" ), refusal ) );
        CORE::SJobRequestStatus status = StatusOf( world.source, "align:a" );
        ASSERT_TRUE( 2 == status.reasons.size() && "tax-12" == status.reasons[ 0 ] && "broker-345" == status.reasons[ 1 ] );
        ASSERT_TRUE( 2 == status.coalesced );
        ASSERT_TRUE( CycleUntilIdle( *world.scheduler ) );
        ASSERT_TRUE( 1 == CountJsRuns( "t1" ) );
        ASSERT_TRUE( 0 == world.source.GetRequestCount() );
        // an empty key is refused with the reason
        ASSERT_TRUE( CORE::JOBREQUESTANSWER_REFUSED == world.source.Request( MakeRq( "", "x", "t1" ), refusal ) && !refusal.IsNULLOrEmpty() );
    }
    GUCEF_TESTFW_TESTCASE_END;

    GUCEF_TESTFW_TESTCASE( "JR-T2: a request while the key runs queues exactly one run after it; a request while its run waits for the lane is covered by that run" )
    {
        CJrGates gates;
        gates.Add( "t2-k" );
        {
            CRqWorld world( "jr-t2" );
            CJrGateReleaser releaser( gates );
            ASSERT_TRUE( world.Start() );
            ClearJsRunLog();
            CORE::CString refusal;
            ASSERT_TRUE( CORE::JOBREQUESTANSWER_QUEUED == world.source.Request( MakeGatedRq( "k", "first", "t2-k" ), refusal ) );
            // the run of k begins and holds its thread until the test releases it
            ASSERT_TRUE( CycleUntilStarted( *world.scheduler, gates, "t2-k" ) );
            ASSERT_TRUE( CORE::JOBREQUESTSTATE_DISPATCHED == StatusOf( world.source, "k" ).state );
            ASSERT_TRUE( 0 != StatusOf( world.source, "k" ).runId );
            // the run is under way: one run after it, however many requests come
            ASSERT_TRUE( CORE::JOBREQUESTANSWER_AFTER_RUNNING == world.source.Request( MakeRq( "k", "second", "t2-k2" ), refusal ) );
            ASSERT_TRUE( CORE::JOBREQUESTANSWER_AFTER_RUNNING == world.source.Request( MakeRq( "k", "third", "t2-k2" ), refusal ) );
            CORE::SJobRequestStatus status = StatusOf( world.source, "k" );
            ASSERT_TRUE( status.runAgain && 2 == status.nextReasons.size() && 1 == status.reasons.size() );

            // a second key on the same lane (one at a time): handed to the scheduler, it waits for the lane; a request now is covered by it
            ASSERT_TRUE( CORE::JOBREQUESTANSWER_QUEUED == world.source.Request( MakeRq( "w", "first", "t2-w" ), refusal ) );
            TAccess::Cycle( *world.scheduler );
            ASSERT_TRUE( CORE::JOBREQUESTSTATE_DISPATCHED == StatusOf( world.source, "w" ).state );
            ASSERT_TRUE( CORE::JOBREQUESTANSWER_COALESCED == world.source.Request( MakeRq( "w", "second", "t2-w" ), refusal ) );
            ASSERT_FALSE( StatusOf( world.source, "w" ).runAgain );
            ASSERT_TRUE( 0 == CountJsRuns( "t2-w" ) );

            gates.Release( "t2-k" );
            ASSERT_TRUE( CycleUntilIdle( *world.scheduler, GateSafetyMs ) );
            // the run after it has the newest request's payload
            ASSERT_TRUE( 1 == CountJsRuns( "t2-k2" ) );
            ASSERT_TRUE( 1 == CountJsRuns( "t2-w" ) );
            ASSERT_TRUE( 0 == world.source.GetRequestCount() );
        }
        gates.Clear();
    }
    GUCEF_TESTFW_TESTCASE_END;
}

/*-------------------------------------------------------------------------*/

static void
PerformPersistenceTests( void )
{
    GUCEF_TESTFW_TESTCASE( "JR-T3: the requests survive a restart: keys, reasons, order, attempts, backoff and parked requests are read back, and the new process runs them" )
    {
        CManualClocks clocks( JsUtc( 11 ) );
        CMemoryJobStateStore store;
        CORE::CString refusal, error;
        {
            CORE::CJobRequestWorkSource before;
            before.SetClock( &clocks.utc );
            before.SetStateStore( &store );
            ASSERT_TRUE( before.Load( error ) );
            ASSERT_TRUE( CORE::JOBREQUESTANSWER_QUEUED == before.Request( MakeRq( "q1", "tax-1", "t3-q1" ), refusal ) );
            ASSERT_TRUE( CORE::JOBREQUESTANSWER_QUEUED == before.Request( MakeRq( "q2", "tax-2", "t3-q2", "other" ), refusal ) );
            ASSERT_TRUE( CORE::JOBREQUESTANSWER_COALESCED == before.Request( MakeRq( "q1", "broker-7", "t3-q1" ), refusal ) );
            ASSERT_TRUE( before.IsSaved() );
        }
        CORE::CJobRequestWorkSource after;
        after.SetClock( &clocks.utc );
        after.SetStateStore( &store );
        ASSERT_TRUE( after.Load( error ) );
        CORE::TJobRequestStatusVector requests;
        after.GetRequests( requests );
        ASSERT_TRUE( 2 == requests.size() );
        if ( 2 == requests.size() )
        {
            ASSERT_TRUE( "q1" == requests[ 0 ].key && "q2" == requests[ 1 ].key );
            ASSERT_TRUE( 2 == requests[ 0 ].reasons.size() && "broker-7" == requests[ 0 ].reasons[ 1 ] );
            ASSERT_TRUE( "other" == requests[ 1 ].laneName && "label t3-q2" == requests[ 1 ].publicLabel );
            ASSERT_TRUE( CORE::JOBREQUESTSTATE_QUEUED == requests[ 0 ].state && 0 == requests[ 0 ].attempts );
        }

        // the new process runs them: one run each, with the payload as it was
        CRqWorld world( "jr-t3" );
        world.AddLane( "other", 1 );
        CMemoryJobStateStore copy;
        CORE::CDataNode state;
        ASSERT_TRUE( store.GetState( state ) && copy.SaveState( state, error ) );
        world.source.SetStateStore( &copy );
        ASSERT_TRUE( world.source.Load( error ) );
        ClearJsRunLog();
        ASSERT_TRUE( world.Start() );
        ASSERT_TRUE( CycleUntilIdle( *world.scheduler ) );
        ASSERT_TRUE( 1 == CountJsRuns( "t3-q1" ) && 1 == CountJsRuns( "t3-q2" ) );
        ASSERT_TRUE( 0 == world.source.GetRequestCount() );
    }
    GUCEF_TESTFW_TESTCASE_END;

    GUCEF_TESTFW_TESTCASE( "JR-T3: the requests round trip through a file state store (json)" )
    {
        GUCEF_TESTFW_SKIP_IF( !JsonTestCodecAvailable(), "the json codec plugin is not available" );
        const CORE::CString path = CORE::CombinePath( CORE::RelativePath( "$CURWORKDIR$" ), "jobrequests_test.json" );
        CORE::DeleteFile( path );
        CManualClocks clocks( JsUtc( 11 ) );
        CORE::CString refusal, error;
        {
            CORE::CJobSchedulerFileStateStore fileStore( path );
            CORE::CJobRequestWorkSource before;
            before.SetClock( &clocks.utc );
            before.SetStateStore( &fileStore );
            ASSERT_TRUE( before.Load( error ) );
            ASSERT_TRUE( CORE::JOBREQUESTANSWER_QUEUED == before.Request( MakeRq( "align:acct-1", "tax-3", "f1" ), refusal ) );
            ASSERT_TRUE( before.IsSaved() );
        }
        CORE::CJobSchedulerFileStateStore fileStore( path );
        CORE::CJobRequestWorkSource after;
        after.SetClock( &clocks.utc );
        after.SetStateStore( &fileStore );
        ASSERT_TRUE( after.Load( error ) );
        CORE::SJobRequestStatus status = StatusOf( after, "align:acct-1" );
        ASSERT_TRUE( 1 == status.reasons.size() && "tax-3" == status.reasons[ 0 ] && CORE::JOBREQUESTSTATE_QUEUED == status.state );
        CRqSink sink( true );
        Int64 nextWake = 0;
        after.Evaluate( clocks.utc.GetUtcTimeInMs(), 0, sink, nextWake );
        ASSERT_TRUE( 1 == sink.items.size() && "f1" == sink.items[ 0 ].payload.GetAttributeValueOrChildValueByName( "value" ).AsString( CORE::CString::Empty, true ) );
        CORE::DeleteFile( path );
    }
    GUCEF_TESTFW_TESTCASE_END;

    GUCEF_TESTFW_TESTCASE( "JR-T4: crash recovery: a run under way when the process ended counts as a failed attempt, waits for the backoff and runs again; at the last attempt it is parked instead of looping" )
    {
        CManualClocks clocks( JsUtc( 12 ) );
        CMemoryJobStateStore store;
        CORE::CString refusal, error;
        {
            CORE::CJobRequestWorkSource crashed;
            crashed.SetClock( &clocks.utc );
            crashed.SetStateStore( &store );
            ASSERT_TRUE( CORE::JOBREQUESTANSWER_QUEUED == crashed.Request( MakeRq( "crash", "tax-9", "t4" ), refusal ) );
            CRqSink sink( true );
            Int64 nextWake = 0;
            crashed.Evaluate( clocks.utc.GetUtcTimeInMs(), 0, sink, nextWake );
            ASSERT_TRUE( 1 == sink.items.size() );
            ASSERT_TRUE( CORE::JOBREQUESTSTATE_DISPATCHED == StatusOf( crashed, "crash" ).state );
            // a request while it "runs" (no run id is known: the run counts as under way)
            ASSERT_TRUE( CORE::JOBREQUESTANSWER_AFTER_RUNNING == crashed.Request( MakeRq( "crash", "tax-10", "t4" ), refusal ) );
            // the process ends here: no end of the run is ever reported
        }
        CORE::CDataNode kept;
        ASSERT_TRUE( store.GetState( kept ) );

        // restarted with 3 attempts: queued again after the backoff of one attempt, with both reasons
        CMemoryJobStateStore copyA;
        ASSERT_TRUE( copyA.SaveState( kept, error ) );
        CRqWorld world( "jr-t4" );
        world.source.SetStateStore( &copyA );
        world.source.SetRetryPolicy( MakeRetry( 3, 1000, 4000 ) );
        ASSERT_TRUE( world.source.Load( error ) );
        CORE::SJobRequestStatus status = StatusOf( world.source, "crash" );
        ASSERT_TRUE( CORE::JOBREQUESTSTATE_QUEUED == status.state );
        ASSERT_TRUE( 1 == status.attempts );
        ASSERT_TRUE( 2 == status.reasons.size() && !status.runAgain );
        ASSERT_TRUE( !status.lastFailure.IsNULLOrEmpty() );
        ClearJsRunLog();
        ASSERT_TRUE( world.Start() );
        // the request that came during the interrupted run made it new work: attempts start at 1, and the backoff of one attempt still applies
        ASSERT_TRUE( status.notBeforeUtcMs == world.clocks.utc.GetUtcTimeInMs() + 1000 );
        ASSERT_TRUE( CycleUntilIdle( *world.scheduler ) );
        ASSERT_TRUE( 0 == CountJsRuns( "t4" ) );
        world.clocks.Advance( 1000 );
        ASSERT_TRUE( CycleUntilIdle( *world.scheduler ) );
        ASSERT_TRUE( 1 == CountJsRuns( "t4" ) );
        ASSERT_TRUE( 0 == world.source.GetRequestCount() );

        // an interrupted run at its last attempt: parked, not run
        CORE::CJobRequestWorkSource second;
        CMemoryJobStateStore lastStore;
        second.SetClock( &clocks.utc );
        second.SetStateStore( &lastStore );
        second.SetRetryPolicy( MakeRetry( 1, 1000, 4000 ) );
        ASSERT_TRUE( CORE::JOBREQUESTANSWER_QUEUED == second.Request( MakeRq( "poison", "tax-11", "t4p" ), refusal ) );
        CRqSink sink( true );
        Int64 nextWake = 0;
        second.Evaluate( clocks.utc.GetUtcTimeInMs(), 0, sink, nextWake );
        CORE::CDataNode poisonState;
        ASSERT_TRUE( lastStore.GetState( poisonState ) );
        CMemoryJobStateStore poisonCopy;
        ASSERT_TRUE( poisonCopy.SaveState( poisonState, error ) );
        CORE::CJobRequestWorkSource restarted;
        restarted.SetClock( &clocks.utc );
        restarted.SetStateStore( &poisonCopy );
        restarted.SetRetryPolicy( MakeRetry( 1, 1000, 4000 ) );
        ASSERT_TRUE( restarted.Load( error ) );
        ASSERT_TRUE( CORE::JOBREQUESTSTATE_PARKED == StatusOf( restarted, "poison" ).state );
        CRqSink none( true );
        restarted.Evaluate( clocks.utc.GetUtcTimeInMs() + 10000000, 0, none, nextWake );
        ASSERT_TRUE( none.items.empty() && 0 == nextWake );
    }
    GUCEF_TESTFW_TESTCASE_END;

    GUCEF_TESTFW_TESTCASE( "JR-T11: a failed write of the requests is tried again; the request is accepted meanwhile and the next write holds it" )
    {
        CRqWorld world( "jr-t11" );
        ASSERT_TRUE( world.Start() );
        world.store.SetFailSaves( 1 );
        CORE::CString refusal;
        ASSERT_TRUE( CORE::JOBREQUESTANSWER_QUEUED == world.source.Request( MakeRq( "x", "r", "t11", CORE::CString::Empty, 0, false ), refusal ) );
        ASSERT_FALSE( world.source.IsSaved() );
        ASSERT_TRUE( CycleUntilIdle( *world.scheduler ) );
        ASSERT_TRUE( world.source.IsSaved() );
        CORE::CDataNode status;
        world.source.GetStatus( status, 0, false );
        ASSERT_TRUE( 1 == status.GetAttributeValueOrChildValueByName( "saveFailures" ).AsUInt32( 0, true ) );
    }
    GUCEF_TESTFW_TESTCASE_END;
}

/*-------------------------------------------------------------------------*/

static void
PerformFailureTests( void )
{
    GUCEF_TESTFW_TESTCASE( "JR-T5: a failing run is retried after the doubling backoff, never in a hot loop, and parked after the last attempt; a new request revives it" )
    {
        CRqWorld world( "jr-t5" );
        ASSERT_TRUE( world.Start() );
        ClearJsRunLog();
        CORE::CString refusal;
        ASSERT_TRUE( CORE::JOBREQUESTANSWER_QUEUED == world.source.Request( MakeRq( "f", "r1", "t5", CORE::CString::Empty, 0, true ), refusal ) );
        ASSERT_TRUE( CycleUntilIdle( *world.scheduler ) );
        ASSERT_TRUE( 1 == CountJsRuns( "t5" ) );
        CORE::SJobRequestStatus status = StatusOf( world.source, "f" );
        ASSERT_TRUE( CORE::JOBREQUESTSTATE_QUEUED == status.state && 1 == status.attempts );
        ASSERT_TRUE( status.notBeforeUtcMs == world.clocks.utc.GetUtcTimeInMs() + 1000 );

        // the clock stands still: many cycles, no run; the scheduler is told to wake at the end of the backoff
        for ( UInt32 i=0; i<50; ++i )
            TAccess::Cycle( *world.scheduler );
        ASSERT_TRUE( 1 == CountJsRuns( "t5" ) );
        const Int64 delay = TAccess::Cycle( *world.scheduler );
        ASSERT_TRUE( delay > 0 && delay <= 1000 );

        world.clocks.Advance( 1000 );
        ASSERT_TRUE( CycleUntilIdle( *world.scheduler ) );
        ASSERT_TRUE( 2 == CountJsRuns( "t5" ) );
        status = StatusOf( world.source, "f" );
        ASSERT_TRUE( 2 == status.attempts && status.notBeforeUtcMs == world.clocks.utc.GetUtcTimeInMs() + 2000 );
        world.clocks.Advance( 1999 );
        ASSERT_TRUE( CycleUntilIdle( *world.scheduler ) );
        ASSERT_TRUE( 2 == CountJsRuns( "t5" ) );
        world.clocks.Advance( 1 );
        ASSERT_TRUE( CycleUntilIdle( *world.scheduler ) );
        ASSERT_TRUE( 3 == CountJsRuns( "t5" ) );
        status = StatusOf( world.source, "f" );
        ASSERT_TRUE( CORE::JOBREQUESTSTATE_PARKED == status.state && 3 == status.attempts );

        // parked: nothing runs however long it waits
        world.clocks.Advance( 3600000 );
        ASSERT_TRUE( CycleUntilIdle( *world.scheduler ) );
        ASSERT_TRUE( 3 == CountJsRuns( "t5" ) );
        const Int64 parkedDelay = TAccess::Cycle( *world.scheduler );
        ASSERT_TRUE( parkedDelay > 1000 );

        // a new request of the key: tried again from the first attempt (this time it succeeds)
        ASSERT_TRUE( CORE::JOBREQUESTANSWER_QUEUED == world.source.Request( MakeRq( "f", "r2", "t5", CORE::CString::Empty, 0, false ), refusal ) );
        ASSERT_TRUE( CycleUntilIdle( *world.scheduler ) );
        ASSERT_TRUE( 4 == CountJsRuns( "t5" ) );
        ASSERT_TRUE( 0 == world.source.GetRequestCount() );
    }
    GUCEF_TESTFW_TESTCASE_END;

    GUCEF_TESTFW_TESTCASE( "JR-T10: the work states its outcome (a permanent failure parks at once, a retry waits for the backoff); withdraw, retry-request and a run-now of the lane" )
    {
        CRqWorld world( "jr-t10" );
        ASSERT_TRUE( world.Start() );
        ClearJsRunLog();
        CORE::CString refusal;
        ASSERT_TRUE( CORE::JOBREQUESTANSWER_QUEUED == world.source.Request( MakeRq( "p", "r", "t10", CORE::CString::Empty, 300 ), refusal ) );
        TAccess::Cycle( *world.scheduler );
        ASSERT_TRUE( world.source.SetRunOutcome( "p", CORE::JOBREQUESTOUTCOME_FAILED, "the account is not known" ) );
        ASSERT_FALSE( world.source.SetRunOutcome( "nothing", CORE::JOBREQUESTOUTCOME_DONE, "" ) );
        ASSERT_TRUE( CycleUntilIdle( *world.scheduler ) );
        CORE::SJobRequestStatus status = StatusOf( world.source, "p" );
        ASSERT_TRUE( CORE::JOBREQUESTSTATE_PARKED == status.state && "the account is not known" == status.lastFailure );

        // retry-request through the scheduler's control: queued and run (the run succeeds and ends the request)
        CORE::SJobControlCommand retry;
        retry.action = CORE::JOBCONTROLACTION_CUSTOM;
        retry.targetKind = CORE::JOBCONTROLTARGET_JOB;
        retry.targetId = "requests";
        retry.customName = CORE::CJobRequestWorkSource::RetryActionName;
        retry.arguments[ "key" ] = "p";
        CORE::SJobControlResult result;
        ASSERT_TRUE( CORE::JOBCONTROLSTATUS_OK == world.scheduler->Control( retry, result ) );
        ASSERT_TRUE( CycleUntilIdle( *world.scheduler ) );
        ASSERT_TRUE( 2 == CountJsRuns( "t10" ) && 0 == world.source.GetRequestCount() );

        // a stated retry: queued with the backoff although the run succeeded
        ASSERT_TRUE( CORE::JOBREQUESTANSWER_QUEUED == world.source.Request( MakeRq( "p", "r", "t10", CORE::CString::Empty, 300 ), refusal ) );
        TAccess::Cycle( *world.scheduler );
        ASSERT_TRUE( world.source.SetRunOutcome( "p", CORE::JOBREQUESTOUTCOME_RETRY, "the ledger lane is busy" ) );
        ASSERT_TRUE( CycleUntilIdle( *world.scheduler ) );
        status = StatusOf( world.source, "p" );
        ASSERT_TRUE( CORE::JOBREQUESTSTATE_QUEUED == status.state && 1 == status.attempts && status.notBeforeUtcMs > world.clocks.utc.GetUtcTimeInMs() );

        // a run-now of the lane clears the backoff
        CORE::SJobControlCommand runNow;
        runNow.action = CORE::JOBCONTROLACTION_RUN_NOW;
        runNow.targetKind = CORE::JOBCONTROLTARGET_LANE;
        runNow.targetId = "main";
        ASSERT_TRUE( CORE::JOBCONTROLSTATUS_OK == world.scheduler->Control( runNow, result ) );
        ASSERT_TRUE( 0 == StatusOf( world.source, "p" ).notBeforeUtcMs );
        // withdraw: the queued request goes
        ASSERT_TRUE( world.source.Withdraw( "p" ) );
        ASSERT_TRUE( 0 == world.source.GetRequestCount() );
        ASSERT_FALSE( world.source.Withdraw( "p" ) );
        ASSERT_TRUE( CycleUntilIdle( *world.scheduler ) );
        ASSERT_TRUE( 3 == CountJsRuns( "t10" ) );
        CORE::TJobCustomActionVector actions;
        world.source.GetCustomActions( actions );
        ASSERT_TRUE( 2 == actions.size() );
    }
    GUCEF_TESTFW_TESTCASE_END;
}

/*-------------------------------------------------------------------------*/

static void
PerformLaneAndIdleTests( void )
{
    GUCEF_TESTFW_TESTCASE( "JR-T6: lane limits: the keys of a lane of one run one at a time, a key of another lane runs beside them" )
    {
        CJrGates gates;
        gates.Add( "t6-a1" );
        gates.Add( "t6-a2" );
        gates.Add( "t6-b1" );
        {
            CRqWorld world( "jr-t6", "a" );
            CJrGateReleaser releaser( gates );
            world.AddLane( "b", 1 );
            // threads enough for every lane: the limits of the lanes are what keeps runs apart, not the pool
            CORE::CCoreGlobal::Instance()->GetTaskManager().GetOrCreateThreadPool( MakeJsSettings( "jr-t6" ).GetRunPoolName() )->SetDesiredMinNrOfWorkerThreads( 4 );
            ASSERT_TRUE( world.Start() );
            CORE::CString refusal;
            ASSERT_TRUE( CORE::JOBREQUESTANSWER_QUEUED == world.source.Request( MakeGatedRq( "a1", "r", "t6-a1", "a" ), refusal ) );
            ASSERT_TRUE( CORE::JOBREQUESTANSWER_QUEUED == world.source.Request( MakeGatedRq( "a2", "r", "t6-a2", "a" ), refusal ) );
            ASSERT_TRUE( CORE::JOBREQUESTANSWER_QUEUED == world.source.Request( MakeGatedRq( "b1", "r", "t6-b1", "b" ), refusal ) );
            // a1 runs and is held; b1 of the other lane begins while a1 is held
            ASSERT_TRUE( CycleUntilStarted( *world.scheduler, gates, "t6-a1" ) );
            ASSERT_TRUE( CycleUntilStarted( *world.scheduler, gates, "t6-b1" ) );
            // a2 of the same lane does not begin while a1 is held, however many cycles pass
            for ( UInt32 i=0; i<50; ++i )
                TAccess::Cycle( *world.scheduler );
            ASSERT_FALSE( gates.HasStarted( "t6-a2" ) );
            ASSERT_TRUE( CORE::JOBREQUESTSTATE_DISPATCHED == StatusOf( world.source, "a2" ).state );
            // a1 ends: a2 begins
            gates.Release( "t6-a1" );
            ASSERT_TRUE( CycleUntilStarted( *world.scheduler, gates, "t6-a2" ) );
            gates.Release( "t6-a2" );
            gates.Release( "t6-b1" );
            ASSERT_TRUE( CycleUntilIdle( *world.scheduler, GateSafetyMs ) );
            ASSERT_TRUE( 0 == world.source.GetRequestCount() );
        }
        gates.Clear();
    }
    GUCEF_TESTFW_TESTCASE_END;

    GUCEF_TESTFW_TESTCASE( "JR-T7: no busy idle loop: with nothing to do the dispatcher plans its longest sleep, with a request waiting for its backoff it plans to wake at its end; one evaluation per cycle" )
    {
        CRqWorld world( "jr-t7" );
        world.source.SetRetryPolicy( MakeRetry( 3, 60000, 60000 ) );
        ASSERT_TRUE( world.Start() );
        const Int64 maxSleepMs = (Int64) MakeJsSettings( "jr-t7" ).GetMaxSleepMs();
        TAccess::Cycle( *world.scheduler );
        UInt64 evaluations = Evaluations( world.source );
        ASSERT_TRUE( maxSleepMs == TAccess::Cycle( *world.scheduler ) );
        ASSERT_TRUE( evaluations + 1 == Evaluations( world.source ) );

        // a request wakes it; its run fails and waits a minute: the dispatcher plans to sleep exactly until the end of the backoff
        ClearJsRunLog();
        CORE::CString refusal;
        ASSERT_TRUE( CORE::JOBREQUESTANSWER_QUEUED == world.source.Request( MakeRq( "idle", "r", "t7", CORE::CString::Empty, 0, true ), refusal ) );
        ASSERT_TRUE( CycleUntilIdle( *world.scheduler ) );
        ASSERT_TRUE( 1 == CountJsRuns( "t7" ) && 1 == StatusOf( world.source, "idle" ).attempts );
        evaluations = Evaluations( world.source );
        for ( UInt32 i=0; i<10; ++i )
            ASSERT_TRUE( 60000 == TAccess::Cycle( *world.scheduler ) );
        ASSERT_TRUE( evaluations + 10 == Evaluations( world.source ) );
        ASSERT_TRUE( 1 == CountJsRuns( "t7" ) );
        // the clock passes half the backoff: the plan is the other half
        world.clocks.Advance( 30000 );
        ASSERT_TRUE( 30000 == TAccess::Cycle( *world.scheduler ) );
        ASSERT_TRUE( 1 == CountJsRuns( "t7" ) );
    }
    GUCEF_TESTFW_TESTCASE_END;
}

/*-------------------------------------------------------------------------*/

static void
PerformBoundAndFollowUpTests( void )
{
    GUCEF_TESTFW_TESTCASE( "JR-T8: bounded memory: a storm of requests for a key keeps a bounded number of reasons (the rest counted), writes the state a bounded number of times and runs once; the number of keys is bounded" )
    {
        CRqWorld world( "jr-t8" );
        world.source.SetMaxReasonsPerRequest( 4 );
        world.source.SetMaxRequests( 3 );
        ASSERT_TRUE( world.Start() );
        ClearJsRunLog();
        CORE::CString refusal;
        const UInt32 savesBefore = world.store.GetSaveCount();
        UInt32 coalesced = 0;
        for ( UInt32 i=0; i<1000; ++i )
            if ( CORE::JOBREQUESTANSWER_COALESCED == world.source.Request( MakeRq( "storm", "r" + CORE::ToString( i ), "t8" ), refusal ) )
                ++coalesced;
        ASSERT_TRUE( 999 == coalesced );
        CORE::SJobRequestStatus status = StatusOf( world.source, "storm" );
        ASSERT_TRUE( 4 == status.reasons.size() && 996 == status.droppedReasons );
        ASSERT_TRUE( world.store.GetSaveCount() - savesBefore <= 5 );
        ASSERT_TRUE( CORE::JOBREQUESTANSWER_QUEUED == world.source.Request( MakeRq( "k2", "r", "t8-2" ), refusal ) );
        ASSERT_TRUE( CORE::JOBREQUESTANSWER_QUEUED == world.source.Request( MakeRq( "k3", "r", "t8-3" ), refusal ) );
        ASSERT_TRUE( CORE::JOBREQUESTANSWER_REFUSED == world.source.Request( MakeRq( "k4", "r", "t8-4" ), refusal ) && !refusal.IsNULLOrEmpty() );
        ASSERT_TRUE( CycleUntilIdle( *world.scheduler ) );
        ASSERT_TRUE( 1 == CountJsRuns( "t8" ) );
        ASSERT_TRUE( 0 == world.source.GetRequestCount() );
    }
    GUCEF_TESTFW_TESTCASE_END;

    GUCEF_TESTFW_TESTCASE( "JR-T9: a follow-up: after every successful run of an align: key a reconcile is requested; the aligns of one batch give one reconcile after them" )
    {
        CRqWorld world( "jr-t9" );
        world.source.AddFollowUp( "align:", MakeRq( "reconcile", "", "t9-reconcile" ) );
        ASSERT_TRUE( world.Start() );
        ClearJsRunLog();
        CORE::CString refusal;
        ASSERT_TRUE( CORE::JOBREQUESTANSWER_QUEUED == world.source.Request( MakeRq( "align:a1", "tax-1", "t9-a1" ), refusal ) );
        ASSERT_TRUE( CORE::JOBREQUESTANSWER_QUEUED == world.source.Request( MakeRq( "align:a2", "tax-1", "t9-a2" ), refusal ) );
        ASSERT_TRUE( CycleUntilIdle( *world.scheduler ) );
        ASSERT_TRUE( 1 == CountJsRuns( "t9-a1" ) && 1 == CountJsRuns( "t9-a2" ) );
        ASSERT_TRUE( 1 == CountJsRuns( "t9-reconcile" ) );
        TJsRunLog log;
        GetJsRunLog( log );
        ASSERT_TRUE( 3 == log.size() && "t9-reconcile" == log[ log.size() - 1 ].value );
        ASSERT_TRUE( 0 == world.source.GetRequestCount() );
        // a failed align asks for no reconcile
        world.source.SetRetryPolicy( MakeRetry( 1, 1000, 1000 ) );
        ASSERT_TRUE( CORE::JOBREQUESTANSWER_QUEUED == world.source.Request( MakeRq( "align:a3", "tax-2", "t9-a3", CORE::CString::Empty, 0, true ), refusal ) );
        ASSERT_TRUE( CycleUntilIdle( *world.scheduler ) );
        ASSERT_TRUE( 1 == CountJsRuns( "t9-reconcile" ) );
        ASSERT_TRUE( CORE::JOBREQUESTSTATE_PARKED == StatusOf( world.source, "align:a3" ).state );
    }
    GUCEF_TESTFW_TESTCASE_END;
}

/*-------------------------------------------------------------------------*/

void
PerformJobRequestWorkSourceTests( void )
{
    GUCEF_TESTFW_SUITE_SCOPE( "JobRequestWorkSource" );

    RegisterJsTestTaskType();
    CORE::CTaskManager& taskManager = CORE::CCoreGlobal::Instance()->GetTaskManager();
    taskManager.RegisterTaskConsumerFactory( CJrGateTaskData::TaskType, &g_jrGateTaskFactory );
    taskManager.RegisterTaskDataFactory( CJrGateTaskData::TaskType, &g_jrGateTaskDataFactory );
    PerformCoalescingTests();
    PerformPersistenceTests();
    PerformFailureTests();
    PerformLaneAndIdleTests();
    PerformBoundAndFollowUpTests();
    taskManager.UnregisterTaskConsumerFactory( CJrGateTaskData::TaskType );
    taskManager.UnregisterTaskDataFactory( CJrGateTaskData::TaskType );
    UnregisterJsTestTaskType();
}

/*-------------------------------------------------------------------------*/
