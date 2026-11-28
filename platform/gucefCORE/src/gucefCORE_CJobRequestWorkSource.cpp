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

#include <algorithm>

#ifndef GUCEF_MT_CSCOPEMUTEX_H
#include "gucefMT_CScopeMutex.h"
#define GUCEF_MT_CSCOPEMUTEX_H
#endif /* GUCEF_MT_CSCOPEMUTEX_H ? */

#ifndef GUCEF_CORE_CIJOBSCHEDULERSTATESTORE_H
#include "gucefCORE_CIJobSchedulerStateStore.h"
#define GUCEF_CORE_CIJOBSCHEDULERSTATESTORE_H
#endif /* GUCEF_CORE_CIJOBSCHEDULERSTATESTORE_H ? */

#ifndef GUCEF_CORE_CIJOBWORKITEMSINK_H
#include "gucefCORE_CIJobWorkItemSink.h"
#define GUCEF_CORE_CIJOBWORKITEMSINK_H
#endif /* GUCEF_CORE_CIJOBWORKITEMSINK_H ? */

#ifndef GUCEF_CORE_CRANDOM_H
#include "gucefCORE_CRandom.h"
#define GUCEF_CORE_CRANDOM_H
#endif /* GUCEF_CORE_CRANDOM_H ? */

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#include "gucefCORE_CJobRequestWorkSource.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace CORE {

/*-------------------------------------------------------------------------//
//                                                                         //
//      GLOBAL VARS                                                        //
//                                                                         //
//-------------------------------------------------------------------------*/

const CString CJobRequestWorkSource::ClassTypeName = "GUCEF::CORE::CJobRequestWorkSource";
const CString CJobRequestWorkSource::WithdrawActionName = "withdraw-request";
const CString CJobRequestWorkSource::RetryActionName = "retry-request";

/** A refused dispatch (an unknown lane, a key the scheduler still holds) is tried again after this, never at every cycle */
static const Int64 RefusedDispatchRetryMs = 5000;

/** A failed write of the requests is tried again after this */
static const Int64 FailedSaveRetryMs = 5000;

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

const char*
JobRequestAnswerToString( TJobRequestAnswer answer )
{GUCEF_TRACE;

    switch ( answer )
    {
        case JOBREQUESTANSWER_QUEUED:           return "QUEUED";
        case JOBREQUESTANSWER_COALESCED:        return "COALESCED";
        case JOBREQUESTANSWER_AFTER_RUNNING:    return "AFTER_RUNNING";
        default:                                return "REFUSED";
    }
}

/*-------------------------------------------------------------------------*/

const char*
JobRequestStateToString( TJobRequestState state )
{GUCEF_TRACE;

    switch ( state )
    {
        case JOBREQUESTSTATE_DISPATCHED:    return "DISPATCHED";
        case JOBREQUESTSTATE_PARKED:        return "PARKED";
        default:                            return "QUEUED";
    }
}

/*-------------------------------------------------------------------------*/

TJobRequestState
JobRequestStateFromString( const CString& state )
{GUCEF_TRACE;

    if ( "DISPATCHED" == state )
        return JOBREQUESTSTATE_DISPATCHED;
    if ( "PARKED" == state )
        return JOBREQUESTSTATE_PARKED;
    return JOBREQUESTSTATE_QUEUED;
}

/*-------------------------------------------------------------------------*/

const char*
JobRequestOutcomeToString( TJobRequestOutcome outcome )
{GUCEF_TRACE;

    switch ( outcome )
    {
        case JOBREQUESTOUTCOME_DONE:    return "DONE";
        case JOBREQUESTOUTCOME_RETRY:   return "RETRY";
        case JOBREQUESTOUTCOME_FAILED:  return "FAILED";
        case JOBREQUESTOUTCOME_INTERRUPTED: return "INTERRUPTED";
        default:                        return "UNSPECIFIED";
    }
}

/*-------------------------------------------------------------------------*/

namespace {

/** The run order of the queue: priority (lower first), then the order the requests were queued in */
struct SEntryOrder
{
    typedef std::pair< UInt32, UInt64 > TOrderKey;

    bool operator()( const std::pair< TOrderKey, CString >& a, const std::pair< TOrderKey, CString >& b ) const
    {
        return a.first < b.first;
    }
};

typedef std::pair< SEntryOrder::TOrderKey, CString > TOrderedKey;
typedef GUCEF::vector< TOrderedKey > TOrderedKeyVector;

/*-------------------------------------------------------------------------*/

void
AddStrings( CDataNode& parent, const char* name, const CString::StringVector& values )
{
    CDataNode* array = parent.AddChild( name, GUCEF_DATATYPE_ARRAY );
    for ( size_t i=0; i<values.size(); ++i )
        array->AddValueAsChild( values[ i ] );
}

/*-------------------------------------------------------------------------*/

void
ReadStrings( const CDataNode& parent, const char* name, CString::StringVector& values )
{
    values.clear();
    const CDataNode* array = parent.FindChild( name );
    if ( GUCEF_NULL == array )
        return;
    for ( CDataNode::const_iterator i = array->ConstBegin(); i != array->ConstEnd(); ++i )
        values.push_back( (*i)->GetValue().AsString( CString::Empty, true ) );
}

/*-------------------------------------------------------------------------*/

CString
Bounded( const CString& text, UInt32 maxBytes )
{
    return text.Length() > maxBytes ? text.SubstrToIndex( maxBytes, true ) : text;
}

}; /* anonymous namespace */

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

SJobRequest::SJobRequest( void )
    : key()
    , reason()
    , publicLabel()
    , laneName()
    , priority( 1 )
    , estimatedCost( 1 )
    , taskTypeName()
    , payload()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

SJobRequestStatus::SJobRequestStatus( void )
    : key()
    , publicLabel()
    , laneName()
    , state( JOBREQUESTSTATE_QUEUED )
    , reasons()
    , nextReasons()
    , runAgain( false )
    , droppedReasons( 0 )
    , coalesced( 0 )
    , attempts( 0 )
    , firstRequestedUtcMs( 0 )
    , lastRequestedUtcMs( 0 )
    , notBeforeUtcMs( 0 )
    , runId( 0 )
    , lastFailure()
    , payload()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CJobRequestWorkSource::SEntry::SEntry( void )
    : request()
    , state( JOBREQUESTSTATE_QUEUED )
    , reasons()
    , nextReasons()
    , runAgain( false )
    , droppedReasons( 0 )
    , coalesced( 0 )
    , attempts( 0 )
    , firstRequestedUtcMs( 0 )
    , lastRequestedUtcMs( 0 )
    , notBeforeUtcMs( 0 )
    , sequence( 0 )
    , runId( 0 )
    , lastFailure()
    , reportedOutcome( JOBREQUESTOUTCOME_UNSPECIFIED )
    , reportedMessage()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CJobRequestWorkSource::CJobRequestWorkSource( void )
    : CIJobWorkSource()
    , m_lock()
    , m_saveLock()
    , m_entries()
    , m_followUps()
    , m_store( GUCEF_NULL )
    , m_systemClock()
    , m_clock( &m_systemClock )
    , m_scheduler()
    , m_jobId()
    , m_jobLane()
    , m_retry()
    , m_maxRequests( DefaultMaxRequests )
    , m_maxReasons( DefaultMaxReasonsPerRequest )
    , m_nextSequence( 1 )
    , m_changeVersion( 0 )
    , m_savedVersion( 0 )
    , m_saveFailed( false )
    , m_saveRetryAtUtcMs( 0 )
    , m_requests( 0 )
    , m_coalescedTotal( 0 )
    , m_afterRunningTotal( 0 )
    , m_refusedTotal( 0 )
    , m_runsTotal( 0 )
    , m_doneTotal( 0 )
    , m_retriesTotal( 0 )
    , m_parkedTotal( 0 )
    , m_interruptedTotal( 0 )
    , m_saveFailures( 0 )
    , m_evaluations( 0 )
{GUCEF_TRACE;

    m_retry.SetMaxAttempts( 5 );
    m_retry.SetBackoffInitialMs( 60000 );
    m_retry.SetBackoffMaxMs( 3600000 );
    m_retry.SetJitterPercent( 0 );
}

/*-------------------------------------------------------------------------*/

CJobRequestWorkSource::~CJobRequestWorkSource()
{GUCEF_TRACE;

    Detach();
}

/*-------------------------------------------------------------------------*/

void
CJobRequestWorkSource::SetStateStore( CIJobSchedulerStateStore* store )
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_lock );
    m_store = store;
}

/*-------------------------------------------------------------------------*/

void
CJobRequestWorkSource::SetClock( const CIUtcClock* utcClock )
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_lock );
    m_clock = GUCEF_NULL != utcClock ? utcClock : &m_systemClock;
}

/*-------------------------------------------------------------------------*/

void
CJobRequestWorkSource::SetRetryPolicy( const CJobRetryPolicy& policy )
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_lock );
    m_retry = policy;
}

/*-------------------------------------------------------------------------*/

CJobRetryPolicy
CJobRequestWorkSource::GetRetryPolicy( void ) const
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_lock );
    return m_retry;
}

/*-------------------------------------------------------------------------*/

void
CJobRequestWorkSource::SetMaxRequests( UInt32 maxRequests )
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_lock );
    m_maxRequests = maxRequests;
}

/*-------------------------------------------------------------------------*/

UInt32
CJobRequestWorkSource::GetMaxRequests( void ) const
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_lock );
    return m_maxRequests;
}

/*-------------------------------------------------------------------------*/

void
CJobRequestWorkSource::SetMaxReasonsPerRequest( UInt32 maxReasons )
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_lock );
    m_maxReasons = maxReasons;
}

/*-------------------------------------------------------------------------*/

UInt32
CJobRequestWorkSource::GetMaxReasonsPerRequest( void ) const
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_lock );
    return m_maxReasons;
}

/*-------------------------------------------------------------------------*/

void
CJobRequestWorkSource::AddFollowUp( const CString& finishedKeyPrefix, const SJobRequest& followUp )
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_lock );
    SFollowUp rule;
    rule.prefix = finishedKeyPrefix;
    rule.request = followUp;
    m_followUps.push_back( rule );
}

/*-------------------------------------------------------------------------*/

bool
CJobRequestWorkSource::Attach( const JobSchedulerPtr& scheduler, const CJobDefinition& job, CString& error )
{GUCEF_TRACE;

    if ( scheduler.IsNULL() )
    {
        error = "no scheduler";
        return false;
    }
    if ( JOBTRIGGER_WORK_SOURCE != job.GetTrigger().GetKind() )
    {
        error = "the job of a request source has the trigger WORK_SOURCE";
        return false;
    }
    {
        MT::CScopeMutex lock( m_lock );
        m_scheduler = scheduler;
        m_jobId = job.GetId();
        m_jobLane = job.GetLaneName();
    }
    // the lanes limit the runs of the requests, not the job: a job that is not PARALLEL would run one key at a time across all lanes
    CJobDefinition definition( job );
    if ( JOBCONCURRENCY_PARALLEL != definition.GetConcurrency() )
    {
        definition.SetConcurrency( JOBCONCURRENCY_PARALLEL );
        definition.SetMaxParallelRuns( DefaultMaxParallelRuns );
    }
    JobSchedulerPtr target = scheduler;
    if ( target->AddWorkSourceJob( definition, this, error ) )
        return true;
    MT::CScopeMutex lock( m_lock );
    m_scheduler.Unlink();
    return false;
}

/*-------------------------------------------------------------------------*/

void
CJobRequestWorkSource::Detach( void )
{GUCEF_TRACE;

    JobSchedulerPtr scheduler;
    {
        MT::CScopeMutex lock( m_lock );
        scheduler = m_scheduler;
        m_scheduler.Unlink();
    }
    scheduler.Unlink();
}

/*-------------------------------------------------------------------------*/

CString
CJobRequestWorkSource::GetJobId( void ) const
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_lock );
    return m_jobId;
}

/*-------------------------------------------------------------------------*/

void
CJobRequestWorkSource::AddReason( CString::StringVector& reasons, UInt32& dropped, const CString& reason ) const
{GUCEF_TRACE;

    if ( reason.IsNULLOrEmpty() )
        return;
    const CString kept = Bounded( reason, SJobRequest::MaxReasonBytes );
    for ( size_t i=0; i<reasons.size(); ++i )
        if ( reasons[ i ] == kept )
            return;
    // the first reasons are kept, the ones beyond the bound are counted: a storm of requests writes the state a bounded number of times
    if ( 0 != m_maxReasons && reasons.size() >= (size_t) m_maxReasons )
    {
        ++dropped;
        return;
    }
    reasons.push_back( kept );
}

/*-------------------------------------------------------------------------*/

UInt64
CJobRequestWorkSource::BackoffMs( UInt32 attempts ) const
{GUCEF_TRACE;

    return m_retry.GetBackoffMs( attempts );
}

/*-------------------------------------------------------------------------*/

void
CJobRequestWorkSource::Queue( SEntry& entry, Int64 notBeforeUtcMs )
{GUCEF_TRACE;

    entry.state = JOBREQUESTSTATE_QUEUED;
    entry.notBeforeUtcMs = notBeforeUtcMs;
    entry.runId = 0;
    entry.sequence = m_nextSequence++;
    entry.reportedOutcome = JOBREQUESTOUTCOME_UNSPECIFIED;
    entry.reportedMessage.Clear();
}

/*-------------------------------------------------------------------------*/

const CString&
CJobRequestWorkSource::EffectiveLane( const SEntry& entry ) const
{GUCEF_TRACE;

    return entry.request.laneName.IsNULLOrEmpty() ? m_jobLane : entry.request.laneName;
}

/*-------------------------------------------------------------------------*/

void
CJobRequestWorkSource::Changed( void )
{GUCEF_TRACE;

    ++m_changeVersion;
}

/*-------------------------------------------------------------------------*/

TJobRequestAnswer
CJobRequestWorkSource::Request( const SJobRequest& request, CString& refusal )
{GUCEF_TRACE;

    refusal.Clear();
    if ( request.key.IsNULLOrEmpty() || request.key.Length() > SJobRequest::MaxKeyBytes )
    {
        refusal = "a request needs a key of 1 to " + ToString( SJobRequest::MaxKeyBytes ) + " bytes";
        MT::CScopeMutex lock( m_lock );
        ++m_refusedTotal;
        return JOBREQUESTANSWER_REFUSED;
    }

    // a key whose run is in the scheduler: whether that run has started decides between "covered by it" and "one run after it".
    // The run is looked up without the source's lock (the scheduler's lock is taken by GetRun())
    UInt64 runId = 0;
    JobSchedulerPtr scheduler;
    {
        MT::CScopeMutex lock( m_lock );
        TEntryMap::iterator found = m_entries.find( request.key );
        if ( found != m_entries.end() && JOBREQUESTSTATE_DISPATCHED == (*found).second.state && !(*found).second.runAgain )
        {
            runId = (*found).second.runId;
            scheduler = m_scheduler;
        }
    }
    bool runNotStarted = false;
    if ( 0 != runId && !scheduler.IsNULL() )
    {
        SJobRunRecord run;
        if ( scheduler->GetRun( runId, run ) )
            runNotStarted = JOBRUNSTATE_QUEUED == run.state || JOBRUNSTATE_WAITING == run.state;
    }
    scheduler.Unlink();

    TJobRequestAnswer answer = JOBREQUESTANSWER_REFUSED;
    bool changed = false;
    {
        MT::CScopeMutex lock( m_lock );
        const Int64 nowUtcMs = m_clock->GetUtcTimeInMs();
        ++m_requests;
        TEntryMap::iterator found = m_entries.find( request.key );
        if ( found == m_entries.end() )
        {
            if ( 0 != m_maxRequests && m_entries.size() >= (size_t) m_maxRequests )
            {
                refusal = "the source holds its maximum of " + ToString( m_maxRequests ) + " requests";
                ++m_refusedTotal;
                GUCEF_WARNING_LOG( LOGLEVEL_NORMAL, "JobRequestWorkSource(" << m_jobId << "): a request is refused: " << refusal );
                return JOBREQUESTANSWER_REFUSED;
            }
            SEntry& entry = m_entries[ request.key ];
            entry.request = request;
            entry.request.reason.Clear();
            entry.firstRequestedUtcMs = nowUtcMs;
            entry.lastRequestedUtcMs = nowUtcMs;
            AddReason( entry.reasons, entry.droppedReasons, request.reason );
            Queue( entry, 0 );
            answer = JOBREQUESTANSWER_QUEUED;
            changed = true;
        }
        else
        {
            SEntry& entry = (*found).second;
            const UInt64 versionBefore = m_changeVersion;
            const UInt32 reasonsBefore = (UInt32) ( entry.reasons.size() + entry.nextReasons.size() );
            const bool wasRunAgain = entry.runAgain;
            const TJobRequestState stateBefore = entry.state;
            entry.lastRequestedUtcMs = nowUtcMs;
            ++entry.coalesced;
            switch ( entry.state )
            {
                case JOBREQUESTSTATE_PARKED:
                {
                    // a new request of parked work: it is tried again from the first attempt
                    entry.request = request;
                    entry.request.reason.Clear();
                    AddReason( entry.reasons, entry.droppedReasons, request.reason );
                    entry.attempts = 0;
                    entry.lastFailure.Clear();
                    Queue( entry, 0 );
                    answer = JOBREQUESTANSWER_QUEUED;
                    break;
                }
                case JOBREQUESTSTATE_DISPATCHED:
                {
                    if ( runNotStarted && runId == entry.runId && !entry.runAgain )
                    {
                        // the run waits in the scheduler and reads the data when it starts: it covers this request
                        AddReason( entry.reasons, entry.droppedReasons, request.reason );
                        answer = JOBREQUESTANSWER_COALESCED;
                    }
                    else
                    {
                        // the run is under way: exactly one run follows it, with the newest request's payload
                        entry.request = request;
                        entry.request.reason.Clear();
                        entry.runAgain = true;
                        AddReason( entry.nextReasons, entry.droppedReasons, request.reason );
                        answer = JOBREQUESTANSWER_AFTER_RUNNING;
                    }
                    break;
                }
                default:
                {
                    // queued (or waiting for its backoff): the queued run covers it; its attempts and backoff stay
                    entry.request = request;
                    entry.request.reason.Clear();
                    AddReason( entry.reasons, entry.droppedReasons, request.reason );
                    answer = JOBREQUESTANSWER_COALESCED;
                    break;
                }
            }
            changed = versionBefore != m_changeVersion || stateBefore != entry.state || wasRunAgain != entry.runAgain ||
                      reasonsBefore != (UInt32) ( entry.reasons.size() + entry.nextReasons.size() );
        }
        if ( JOBREQUESTANSWER_COALESCED == answer )
            ++m_coalescedTotal;
        else
        if ( JOBREQUESTANSWER_AFTER_RUNNING == answer )
            ++m_afterRunningTotal;
        if ( changed )
            Changed();
    }
    if ( changed )
    {
        SaveIfChanged();
        Wake();
    }
    return answer;
}

/*-------------------------------------------------------------------------*/

bool
CJobRequestWorkSource::Withdraw( const CString& key )
{GUCEF_TRACE;

    {
        MT::CScopeMutex lock( m_lock );
        TEntryMap::iterator found = m_entries.find( key );
        if ( found == m_entries.end() )
            return false;
        SEntry& entry = (*found).second;
        if ( JOBREQUESTSTATE_DISPATCHED == entry.state )
        {
            if ( !entry.runAgain )
                return false;
            entry.runAgain = false;
            entry.nextReasons.clear();
        }
        else
            m_entries.erase( found );
        Changed();
    }
    SaveIfChanged();
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CJobRequestWorkSource::Retry( const CString& key )
{GUCEF_TRACE;

    {
        MT::CScopeMutex lock( m_lock );
        TEntryMap::iterator found = m_entries.find( key );
        if ( found == m_entries.end() || JOBREQUESTSTATE_DISPATCHED == (*found).second.state )
            return false;
        SEntry& entry = (*found).second;
        if ( JOBREQUESTSTATE_QUEUED == entry.state && 0 == entry.notBeforeUtcMs )
            return false;
        entry.attempts = 0;
        Queue( entry, 0 );
        Changed();
    }
    SaveIfChanged();
    Wake();
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CJobRequestWorkSource::SetRunOutcome( const CString& key, TJobRequestOutcome outcome, const CString& message )
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_lock );
    TEntryMap::iterator found = m_entries.find( key );
    if ( found == m_entries.end() || JOBREQUESTSTATE_DISPATCHED != (*found).second.state )
        return false;
    (*found).second.reportedOutcome = outcome;
    (*found).second.reportedMessage = Bounded( message, SJobRunRecord::MaxNoteBytes );
    return true;
}

/*-------------------------------------------------------------------------*/

void
CJobRequestWorkSource::FillStatus( const SEntry& entry, SJobRequestStatus& status ) const
{GUCEF_TRACE;

    status.key = entry.request.key;
    status.publicLabel = entry.request.publicLabel;
    status.laneName = EffectiveLane( entry );
    status.state = entry.state;
    status.reasons = entry.reasons;
    status.nextReasons = entry.nextReasons;
    status.runAgain = entry.runAgain;
    status.droppedReasons = entry.droppedReasons;
    status.coalesced = entry.coalesced;
    status.attempts = entry.attempts;
    status.firstRequestedUtcMs = entry.firstRequestedUtcMs;
    status.lastRequestedUtcMs = entry.lastRequestedUtcMs;
    status.notBeforeUtcMs = entry.notBeforeUtcMs;
    status.runId = entry.runId;
    status.lastFailure = entry.lastFailure;
    status.payload = entry.request.payload;
}

/*-------------------------------------------------------------------------*/

bool
CJobRequestWorkSource::GetRequest( const CString& key, SJobRequestStatus& status ) const
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_lock );
    TEntryMap::const_iterator found = m_entries.find( key );
    if ( found == m_entries.end() )
        return false;
    FillStatus( (*found).second, status );
    return true;
}

/*-------------------------------------------------------------------------*/

void
CJobRequestWorkSource::GetRequests( TJobRequestStatusVector& requests ) const
{GUCEF_TRACE;

    requests.clear();
    MT::CScopeMutex lock( m_lock );
    TOrderedKeyVector order;
    for ( TEntryMap::const_iterator i = m_entries.begin(); i != m_entries.end(); ++i )
        order.push_back( TOrderedKey( SEntryOrder::TOrderKey( (*i).second.request.priority, (*i).second.sequence ), (*i).first ) );
    std::sort( order.begin(), order.end(), SEntryOrder() );
    for ( size_t o=0; o<order.size(); ++o )
    {
        SJobRequestStatus status;
        FillStatus( m_entries.find( order[ o ].second )->second, status );
        requests.push_back( status );
    }
}

/*-------------------------------------------------------------------------*/

UInt32
CJobRequestWorkSource::GetRequestCount( void ) const
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_lock );
    return (UInt32) m_entries.size();
}

/*-------------------------------------------------------------------------*/

bool
CJobRequestWorkSource::IsSaved( void ) const
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_lock );
    return GUCEF_NULL == m_store || m_savedVersion == m_changeVersion;
}

/*-------------------------------------------------------------------------*/

void
CJobRequestWorkSource::Evaluate( Int64 nowUtcMs, UInt64 nowMonotonicMs, CIJobWorkItemSink& dispatch, Int64& nextWakeUtcMs )
{GUCEF_TRACE;

    nextWakeUtcMs = 0;
    TJobWorkItemVector items;
    JobSchedulerPtr scheduler;
    bool retrySave = false;
    {
        MT::CScopeMutex lock( m_lock );
        ++m_evaluations;
        scheduler = m_scheduler;
        retrySave = m_saveFailed && nowUtcMs >= m_saveRetryAtUtcMs;
        TOrderedKeyVector order;
        for ( TEntryMap::iterator i = m_entries.begin(); i != m_entries.end(); ++i )
        {
            const SEntry& entry = (*i).second;
            if ( JOBREQUESTSTATE_QUEUED != entry.state )
                continue;
            if ( entry.notBeforeUtcMs > nowUtcMs )
            {
                if ( 0 == nextWakeUtcMs || entry.notBeforeUtcMs < nextWakeUtcMs )
                    nextWakeUtcMs = entry.notBeforeUtcMs;
                continue;
            }
            order.push_back( TOrderedKey( SEntryOrder::TOrderKey( entry.request.priority, entry.sequence ), (*i).first ) );
        }
        std::sort( order.begin(), order.end(), SEntryOrder() );
        for ( size_t o=0; o<order.size(); ++o )
        {
            SEntry& entry = m_entries[ order[ o ].second ];
            SJobWorkItem item;
            item.key = entry.request.key;
            item.publicLabel = entry.request.publicLabel;
            item.laneName = entry.request.laneName;
            item.priority = entry.request.priority;
            item.estimatedCost = entry.request.estimatedCost;
            item.taskTypeName = entry.request.taskTypeName;
            item.payload = entry.request.payload;
            items.push_back( item );
            // handed over before the sink is called: an end of the run that is reported at once finds the entry dispatched
            entry.state = JOBREQUESTSTATE_DISPATCHED;
            entry.runId = 0;
            entry.reportedOutcome = JOBREQUESTOUTCOME_UNSPECIFIED;
            entry.reportedMessage.Clear();
        }
    }

    const UInt64 revisionBefore = scheduler.IsNULL() ? 0 : scheduler->GetRevision();
    bool anyDispatched = false;
    bool changed = !items.empty();
    for ( size_t i=0; i<items.size(); ++i )
    {
        const bool accepted = dispatch.Dispatch( items[ i ] );
        MT::CScopeMutex lock( m_lock );
        TEntryMap::iterator found = m_entries.find( items[ i ].key );
        if ( found == m_entries.end() )
            continue;
        SEntry& entry = (*found).second;
        if ( accepted )
        {
            anyDispatched = true;
            ++m_runsTotal;
            continue;
        }
        if ( JOBREQUESTSTATE_DISPATCHED == entry.state )
        {
            // refused (draining, an unknown lane, a key the scheduler still holds): queued again, tried again after a while, never in a loop
            GUCEF_WARNING_LOG( LOGLEVEL_NORMAL, "JobRequestWorkSource(" << m_jobId << "): the scheduler refused the run of a request; it is tried again in " << RefusedDispatchRetryMs << " ms" );
            const UInt64 sequence = entry.sequence;
            Queue( entry, nowUtcMs + RefusedDispatchRetryMs );
            entry.sequence = sequence;
            if ( 0 == nextWakeUtcMs || entry.notBeforeUtcMs < nextWakeUtcMs )
                nextWakeUtcMs = entry.notBeforeUtcMs;
        }
    }

    // the run ids of what was handed over: the runs of the job the scheduler queued since the revision before the hand-over
    if ( anyDispatched && !scheduler.IsNULL() )
    {
        CJobSchedulerSnapshot snapshot;
        scheduler->GetSnapshot( snapshot, revisionBefore );
        MT::CScopeMutex lock( m_lock );
        const TJobRunRecordVector& runs = snapshot.GetRuns();
        for ( size_t r=0; r<runs.size(); ++r )
        {
            const SJobRunRecord& run = runs[ r ];
            if ( run.jobId != m_jobId || JobRunStateIsAnEndState( run.state ) )
                continue;
            TEntryMap::iterator found = m_entries.find( run.itemKey );
            if ( found != m_entries.end() && JOBREQUESTSTATE_DISPATCHED == (*found).second.state && run.runId > (*found).second.runId )
                (*found).second.runId = run.runId;
        }
    }
    scheduler.Unlink();

    if ( changed )
    {
        MT::CScopeMutex lock( m_lock );
        Changed();
    }
    if ( changed || retrySave )
        SaveIfChanged();

    MT::CScopeMutex lock( m_lock );
    if ( m_saveFailed && ( 0 == nextWakeUtcMs || m_saveRetryAtUtcMs < nextWakeUtcMs ) )
        nextWakeUtcMs = m_saveRetryAtUtcMs;
}

/*-------------------------------------------------------------------------*/

void
CJobRequestWorkSource::OnItemFinished( const SJobWorkItem& item, const SJobRunRecord& run, Int64 nowUtcMs )
{GUCEF_TRACE;

    // what the run came to; the follow-ups are asked before the entry changes, so the requests never look empty between a run and its follow-up
    TJobRequestOutcome outcome = JOBREQUESTOUTCOME_UNSPECIFIED;
    CString message;
    bool cancelled = false;
    TJobRequestVector followUps;
    {
        MT::CScopeMutex lock( m_lock );
        TEntryMap::iterator found = m_entries.find( item.key );
        if ( found == m_entries.end() || JOBREQUESTSTATE_DISPATCHED != (*found).second.state )
        {
            GUCEF_DEBUG_LOG( LOGLEVEL_NORMAL, "JobRequestWorkSource(" << m_jobId << "): the end of a run of a request that is not under way is ignored (run " << run.runId << ")" );
            return;
        }
        const SEntry& entry = (*found).second;

        // the outcome the work stated, else the end state of the run
        outcome = entry.reportedOutcome;
        message = entry.reportedMessage;
        if ( message.IsNULLOrEmpty() )
            message = run.note.IsNULLOrEmpty() ? run.outcomeMessage : run.note;
        cancelled = JOBREQUESTOUTCOME_INTERRUPTED == outcome;
        if ( JOBREQUESTOUTCOME_UNSPECIFIED == outcome )
        {
            switch ( run.state )
            {
                case JOBRUNSTATE_SUCCEEDED: outcome = JOBREQUESTOUTCOME_DONE; break;
                case JOBRUNSTATE_FAILED:
                case JOBRUNSTATE_TIMED_OUT: outcome = JOBREQUESTOUTCOME_RETRY; break;
                default:                    cancelled = true; break;
            }
        }
        else
        if ( !cancelled && ( JOBRUNSTATE_CANCELLED == run.state || JOBRUNSTATE_SKIPPED == run.state ) )
        {
            // a stated outcome of a run that was cancelled: done stays done, a failure becomes a cancel (no attempt is counted)
            cancelled = JOBREQUESTOUTCOME_DONE != outcome;
        }
        if ( !cancelled && JOBREQUESTOUTCOME_DONE == outcome )
        {
            for ( size_t f=0; f<m_followUps.size(); ++f )
            {
                const SFollowUp& rule = m_followUps[ f ];
                if ( rule.request.key != item.key && ( rule.prefix.IsNULLOrEmpty() || 0 == item.key.HasSubstr( rule.prefix, 0, true ) ) )
                {
                    SJobRequest followUp = rule.request;
                    followUp.reason = item.key;
                    followUps.push_back( followUp );
                }
            }
        }
    }
    for ( size_t f=0; f<followUps.size(); ++f )
    {
        CString refusal;
        if ( JOBREQUESTANSWER_REFUSED == Request( followUps[ f ], refusal ) )
            GUCEF_ERROR_LOG( LOGLEVEL_NORMAL, "JobRequestWorkSource: a follow-up request is refused: " << refusal );
    }

    bool requeued = false;
    {
        MT::CScopeMutex lock( m_lock );
        TEntryMap::iterator found = m_entries.find( item.key );
        if ( found == m_entries.end() || JOBREQUESTSTATE_DISPATCHED != (*found).second.state )
            return;
        SEntry& entry = (*found).second;

        // the reasons of the requests that came while it ran belong to the run after it
        const CString::StringVector nextReasons = entry.nextReasons;
        const bool runAgain = entry.runAgain;
        entry.runAgain = false;
        entry.nextReasons.clear();

        if ( cancelled )
        {
            // drain, admin cancel or a skip: queued again without an attempt, after the first backoff step (never in a loop)
            ++m_interruptedTotal;
            for ( size_t r=0; r<nextReasons.size(); ++r )
                AddReason( entry.reasons, entry.droppedReasons, nextReasons[ r ] );
            Queue( entry, runAgain ? 0 : nowUtcMs + (Int64) BackoffMs( 1 ) );
            requeued = true;
        }
        else
        if ( JOBREQUESTOUTCOME_DONE == outcome )
        {
            ++m_doneTotal;
            if ( runAgain )
            {
                // the requests that came while it ran: one more run, from the first attempt; the reasons of the run that ended go with it
                entry.reasons.clear();
                entry.droppedReasons = 0;
                for ( size_t r=0; r<nextReasons.size(); ++r )
                    AddReason( entry.reasons, entry.droppedReasons, nextReasons[ r ] );
                entry.attempts = 0;
                entry.lastFailure.Clear();
                Queue( entry, 0 );
                requeued = true;
            }
            else
                m_entries.erase( found );
        }
        else
        {
            entry.lastFailure = message;
            for ( size_t r=0; r<nextReasons.size(); ++r )
                AddReason( entry.reasons, entry.droppedReasons, nextReasons[ r ] );
            // a request that came while the attempt ran is new work: the attempts start again, the backoff of the first step still applies
            entry.attempts = runAgain ? 1 : entry.attempts + 1;
            if ( JOBREQUESTOUTCOME_FAILED == outcome && !runAgain )
            {
                entry.state = JOBREQUESTSTATE_PARKED;
                entry.runId = 0;
                ++m_parkedTotal;
                GUCEF_WARNING_LOG( LOGLEVEL_NORMAL, "JobRequestWorkSource(" << m_jobId << "): a request is parked after a failure that does not pass by waiting: " << message );
            }
            else
            if ( entry.attempts >= m_retry.GetMaxAttempts() && !runAgain )
            {
                entry.state = JOBREQUESTSTATE_PARKED;
                entry.runId = 0;
                ++m_parkedTotal;
                GUCEF_WARNING_LOG( LOGLEVEL_NORMAL, "JobRequestWorkSource(" << m_jobId << "): a request is parked after " << entry.attempts << " failed attempts: " << message );
            }
            else
            {
                ++m_retriesTotal;
                Queue( entry, nowUtcMs + (Int64) BackoffMs( entry.attempts ) );
                requeued = true;
            }
        }
        Changed();
    }
    SaveIfChanged();
    if ( requeued )
        Wake();
}

/*-------------------------------------------------------------------------*/

void
CJobRequestWorkSource::OnRunNow( const CString& laneName, Int64 nowUtcMs )
{GUCEF_TRACE;

    bool changed = false;
    {
        MT::CScopeMutex lock( m_lock );
        for ( TEntryMap::iterator i = m_entries.begin(); i != m_entries.end(); ++i )
        {
            SEntry& entry = (*i).second;
            const CString& lane = EffectiveLane( entry );
            if ( !lane.IsNULLOrEmpty() && lane != laneName )
                continue;
            if ( JOBREQUESTSTATE_PARKED == entry.state || ( JOBREQUESTSTATE_QUEUED == entry.state && 0 != entry.notBeforeUtcMs ) )
            {
                entry.attempts = 0;
                Queue( entry, 0 );
                changed = true;
            }
        }
        if ( changed )
            Changed();
    }
    if ( changed )
        SaveIfChanged();
}

/*-------------------------------------------------------------------------*/

void
CJobRequestWorkSource::GetStatus( CDataNode& status, Int64 nowUtcMs, bool includeQueue ) const
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_lock );
    status.SetNodeType( GUCEF_DATATYPE_OBJECT );
    UInt32 queued = 0, dispatched = 0, parked = 0, waiting = 0;
    for ( TEntryMap::const_iterator i = m_entries.begin(); i != m_entries.end(); ++i )
    {
        switch ( (*i).second.state )
        {
            case JOBREQUESTSTATE_DISPATCHED:    ++dispatched; break;
            case JOBREQUESTSTATE_PARKED:        ++parked; break;
            default:
            {
                ++queued;
                if ( (*i).second.notBeforeUtcMs > nowUtcMs )
                    ++waiting;
                break;
            }
        }
    }
    status.SetAttribute( "requests", (UInt32) m_entries.size() );
    status.SetAttribute( "queued", queued );
    status.SetAttribute( "waitingForBackoff", waiting );
    status.SetAttribute( "dispatched", dispatched );
    status.SetAttribute( "parked", parked );
    status.SetAttribute( "requestsTotal", m_requests );
    status.SetAttribute( "coalescedTotal", m_coalescedTotal );
    status.SetAttribute( "afterRunningTotal", m_afterRunningTotal );
    status.SetAttribute( "refusedTotal", m_refusedTotal );
    status.SetAttribute( "runsTotal", m_runsTotal );
    status.SetAttribute( "doneTotal", m_doneTotal );
    status.SetAttribute( "retriesTotal", m_retriesTotal );
    status.SetAttribute( "parkedTotal", m_parkedTotal );
    status.SetAttribute( "interruptedTotal", m_interruptedTotal );
    status.SetAttribute( "saved", GUCEF_NULL == m_store || m_savedVersion == m_changeVersion );
    status.SetAttribute( "saveFailures", m_saveFailures );
    status.SetAttribute( "evaluations", m_evaluations );
    if ( !includeQueue )
        return;
    CDataNode* queue = status.AddChild( "queue", GUCEF_DATATYPE_ARRAY );
    for ( TEntryMap::const_iterator i = m_entries.begin(); i != m_entries.end(); ++i )
    {
        const SEntry& entry = (*i).second;
        CDataNode* row = queue->AddChild( "request", GUCEF_DATATYPE_OBJECT );
        // the key may be private: views see the public label only
        row->SetAttribute( "label", entry.request.publicLabel );
        row->SetAttribute( "lane", EffectiveLane( entry ) );
        row->SetAttribute( "state", JobRequestStateToString( entry.state ) );
        row->SetAttribute( "runAgain", entry.runAgain );
        row->SetAttribute( "reasons", (UInt32) ( entry.reasons.size() + entry.nextReasons.size() ) );
        row->SetAttribute( "attempts", entry.attempts );
        row->SetAttribute( "notBeforeUtcMs", entry.notBeforeUtcMs );
    }
}

/*-------------------------------------------------------------------------*/

void
CJobRequestWorkSource::GetCustomActions( TJobCustomActionVector& actions ) const
{GUCEF_TRACE;

    actions.clear();
    SJobCustomAction withdraw;
    withdraw.name = WithdrawActionName;
    withdraw.title = "Withdraw a request";
    withdraw.targetKind = JOBCONTROLTARGET_JOB;
    withdraw.argumentNames.push_back( "key" );
    withdraw.privileged = true;
    actions.push_back( withdraw );
    SJobCustomAction retry;
    retry.name = RetryActionName;
    retry.title = "Retry a parked request now";
    retry.targetKind = JOBCONTROLTARGET_JOB;
    retry.argumentNames.push_back( "key" );
    retry.privileged = true;
    actions.push_back( retry );
}

/*-------------------------------------------------------------------------*/

TJobControlStatus
CJobRequestWorkSource::ApplyCustomAction( const SJobControlCommand& command, CDataNode& detail, CString& message )
{GUCEF_TRACE;

    const bool withdraw = WithdrawActionName == command.customName;
    if ( !withdraw && RetryActionName != command.customName )
    {
        message = "the custom action " + command.customName + " is not known";
        return JOBCONTROLSTATUS_UNIMPLEMENTED;
    }
    SJobControlCommand::TArgumentMap::const_iterator key = command.arguments.find( "key" );
    if ( key == command.arguments.end() || (*key).second.IsNULLOrEmpty() )
    {
        message = "the action needs the argument key";
        return JOBCONTROLSTATUS_INVALID_ARGUMENT;
    }
    SJobRequestStatus status;
    if ( !GetRequest( (*key).second, status ) )
    {
        message = "no request of that key";
        return JOBCONTROLSTATUS_NOT_FOUND;
    }
    if ( command.dryRun )
    {
        message = "dry run: the request would be " + CString( withdraw ? "withdrawn" : "retried" );
        return JOBCONTROLSTATUS_OK;
    }
    const bool done = withdraw ? Withdraw( (*key).second ) : Retry( (*key).second );
    if ( !done )
    {
        message = withdraw ? "the request runs now and nothing follows it" : "the request is not parked or waiting";
        return JOBCONTROLSTATUS_FAILED_PRECONDITION;
    }
    detail.SetAttribute( "state", withdraw ? "WITHDRAWN" : "QUEUED" );
    message = withdraw ? "withdrawn" : "queued";
    return JOBCONTROLSTATUS_OK;
}

/*-------------------------------------------------------------------------*/

void
CJobRequestWorkSource::BuildState( CDataNode& state ) const
{GUCEF_TRACE;

    state.Clear();
    state.SetName( "jobRequests" );
    state.SetNodeType( GUCEF_DATATYPE_OBJECT );
    state.SetAttribute( "version", StateVersion );
    CDataNode* requests = state.AddChild( "requests", GUCEF_DATATYPE_ARRAY );
    for ( TEntryMap::const_iterator i = m_entries.begin(); i != m_entries.end(); ++i )
    {
        const SEntry& entry = (*i).second;
        CDataNode* row = requests->AddChild( "request", GUCEF_DATATYPE_OBJECT );
        row->SetAttribute( "key", entry.request.key );
        row->SetAttribute( "label", entry.request.publicLabel );
        row->SetAttribute( "lane", entry.request.laneName );
        row->SetAttribute( "priority", entry.request.priority );
        row->SetAttribute( "cost", entry.request.estimatedCost );
        row->SetAttribute( "taskType", entry.request.taskTypeName );
        row->SetAttribute( "state", JobRequestStateToString( entry.state ) );
        row->SetAttribute( "runAgain", entry.runAgain );
        row->SetAttribute( "droppedReasons", entry.droppedReasons );
        row->SetAttribute( "coalesced", entry.coalesced );
        row->SetAttribute( "attempts", entry.attempts );
        row->SetAttribute( "firstRequestedUtcMs", entry.firstRequestedUtcMs );
        row->SetAttribute( "lastRequestedUtcMs", entry.lastRequestedUtcMs );
        row->SetAttribute( "notBeforeUtcMs", entry.notBeforeUtcMs );
        row->SetAttribute( "sequence", entry.sequence );
        row->SetAttribute( "lastFailure", entry.lastFailure );
        AddStrings( *row, "reasons", entry.reasons );
        AddStrings( *row, "nextReasons", entry.nextReasons );
        CDataNode payload( entry.request.payload );
        payload.SetName( "payload" );
        if ( GUCEF_DATATYPE_UNKNOWN == payload.GetNodeType() )
            payload.SetNodeType( GUCEF_DATATYPE_OBJECT );
        row->AddChild( payload );
    }
}

/*-------------------------------------------------------------------------*/

bool
CJobRequestWorkSource::ApplyState( const CDataNode& state, Int64 nowUtcMs, CString& error )
{GUCEF_TRACE;

    const CDataNode* requests = state.FindChild( "requests" );
    if ( GUCEF_NULL == requests )
        return true;
    const UInt32 version = state.GetAttributeValueOrChildValueByName( "version" ).AsUInt32( 0, true );
    if ( version > StateVersion )
    {
        error = "the kept requests are of version " + ToString( version ) + ", this source reads up to " + ToString( StateVersion );
        return false;
    }
    for ( CDataNode::const_iterator i = requests->ConstBegin(); i != requests->ConstEnd(); ++i )
    {
        const CDataNode& row = *(*i);
        const CString key = row.GetAttributeValueOrChildValueByName( "key" ).AsString( CString::Empty, true );
        if ( key.IsNULLOrEmpty() )
            continue;
        SEntry loaded;
        loaded.request.key = key;
        loaded.request.publicLabel = row.GetAttributeValueOrChildValueByName( "label" ).AsString( CString::Empty, true );
        loaded.request.laneName = row.GetAttributeValueOrChildValueByName( "lane" ).AsString( CString::Empty, true );
        loaded.request.priority = row.GetAttributeValueOrChildValueByName( "priority" ).AsUInt32( 1, true );
        loaded.request.estimatedCost = row.GetAttributeValueOrChildValueByName( "cost" ).AsUInt32( 1, true );
        loaded.request.taskTypeName = row.GetAttributeValueOrChildValueByName( "taskType" ).AsString( CString::Empty, true );
        const CDataNode* payload = row.FindChild( "payload" );
        if ( GUCEF_NULL != payload )
            loaded.request.payload.Copy( *payload );
        loaded.state = JobRequestStateFromString( row.GetAttributeValueOrChildValueByName( "state" ).AsString( CString::Empty, true ) );
        loaded.runAgain = row.GetAttributeValueOrChildValueByName( "runAgain" ).AsBool( false, true );
        loaded.droppedReasons = row.GetAttributeValueOrChildValueByName( "droppedReasons" ).AsUInt32( 0, true );
        loaded.coalesced = row.GetAttributeValueOrChildValueByName( "coalesced" ).AsUInt32( 0, true );
        loaded.attempts = row.GetAttributeValueOrChildValueByName( "attempts" ).AsUInt32( 0, true );
        loaded.firstRequestedUtcMs = row.GetAttributeValueOrChildValueByName( "firstRequestedUtcMs" ).AsInt64( nowUtcMs, true );
        loaded.lastRequestedUtcMs = row.GetAttributeValueOrChildValueByName( "lastRequestedUtcMs" ).AsInt64( nowUtcMs, true );
        loaded.notBeforeUtcMs = row.GetAttributeValueOrChildValueByName( "notBeforeUtcMs" ).AsInt64( 0, true );
        loaded.lastFailure = row.GetAttributeValueOrChildValueByName( "lastFailure" ).AsString( CString::Empty, true );
        loaded.sequence = row.GetAttributeValueOrChildValueByName( "sequence" ).AsUInt64( 0, true );
        if ( loaded.sequence >= m_nextSequence )
            m_nextSequence = loaded.sequence + 1;
        ReadStrings( row, "reasons", loaded.reasons );
        ReadStrings( row, "nextReasons", loaded.nextReasons );

        if ( JOBREQUESTSTATE_DISPATCHED == loaded.state )
        {
            // the process ended while the run was under way: a failed attempt (so work that ends the process is parked, not looped);
            // the requests that came meanwhile go with the next run
            ++m_interruptedTotal;
            for ( size_t r=0; r<loaded.nextReasons.size(); ++r )
                AddReason( loaded.reasons, loaded.droppedReasons, loaded.nextReasons[ r ] );
            loaded.nextReasons.clear();
            const bool runAgain = loaded.runAgain;
            loaded.runAgain = false;
            loaded.attempts = runAgain ? 1 : loaded.attempts + 1;
            loaded.lastFailure = "the process ended while the run was under way";
            if ( loaded.attempts >= m_retry.GetMaxAttempts() && !runAgain )
            {
                loaded.state = JOBREQUESTSTATE_PARKED;
                ++m_parkedTotal;
            }
            else
            {
                Queue( loaded, nowUtcMs + (Int64) BackoffMs( loaded.attempts ) );
            }
        }
        if ( JOBREQUESTSTATE_DISPATCHED != loaded.state )
            loaded.runId = 0;

        TEntryMap::iterator existing = m_entries.find( key );
        if ( existing == m_entries.end() )
        {
            if ( 0 != m_maxRequests && m_entries.size() >= (size_t) m_maxRequests )
            {
                error = "the kept requests exceed the maximum of " + ToString( m_maxRequests ) + "; the rest is not loaded";
                ++m_refusedTotal;
                break;
            }
            m_entries[ key ] = loaded;
        }
        else
        {
            // a request made before the load: the kept reasons join it
            for ( size_t r=0; r<loaded.reasons.size(); ++r )
                AddReason( (*existing).second.reasons, (*existing).second.droppedReasons, loaded.reasons[ r ] );
            if ( loaded.firstRequestedUtcMs < (*existing).second.firstRequestedUtcMs )
                (*existing).second.firstRequestedUtcMs = loaded.firstRequestedUtcMs;
        }
    }
    // the queue order after a restart: as kept
    for ( TEntryMap::iterator i = m_entries.begin(); i != m_entries.end(); ++i )
        if ( 0 == (*i).second.sequence )
            (*i).second.sequence = m_nextSequence++;
    return error.IsNULLOrEmpty();
}

/*-------------------------------------------------------------------------*/

bool
CJobRequestWorkSource::Load( CString& error )
{GUCEF_TRACE;

    CIJobSchedulerStateStore* store = GUCEF_NULL;
    {
        MT::CScopeMutex lock( m_lock );
        store = m_store;
    }
    if ( GUCEF_NULL == store )
        return true;
    CDataNode state;
    if ( !store->LoadState( state, error ) )
    {
        GUCEF_ERROR_LOG( LOGLEVEL_NORMAL, "JobRequestWorkSource: the kept requests cannot be read, the source starts without them: " << error );
        return false;
    }
    bool ok = false;
    {
        MT::CScopeMutex lock( m_lock );
        ok = ApplyState( state, m_clock->GetUtcTimeInMs(), error );
        Changed();
    }
    SaveIfChanged();
    Wake();
    if ( !ok )
        GUCEF_ERROR_LOG( LOGLEVEL_NORMAL, "JobRequestWorkSource: the kept requests are read in part: " << error );
    return ok;
}

/*-------------------------------------------------------------------------*/

void
CJobRequestWorkSource::SaveIfChanged( void )
{GUCEF_TRACE;

    // one writer at a time, the newest state wins: a write that finds a newer one already written is skipped
    MT::CScopeMutex saveLock( m_saveLock );
    CIJobSchedulerStateStore* store = GUCEF_NULL;
    CDataNode state;
    UInt64 version = 0;
    {
        MT::CScopeMutex lock( m_lock );
        store = m_store;
        if ( GUCEF_NULL == store || m_savedVersion == m_changeVersion )
            return;
        version = m_changeVersion;
        BuildState( state );
    }
    CString error;
    const bool saved = store->SaveState( state, error );
    MT::CScopeMutex lock( m_lock );
    if ( saved )
    {
        if ( version > m_savedVersion )
            m_savedVersion = version;
        m_saveFailed = false;
        return;
    }
    ++m_saveFailures;
    if ( !m_saveFailed )
        GUCEF_ERROR_LOG( LOGLEVEL_NORMAL, "JobRequestWorkSource(" << m_jobId << "): the requests cannot be written now, it is tried again: " << error );
    m_saveFailed = true;
    m_saveRetryAtUtcMs = m_clock->GetUtcTimeInMs() + FailedSaveRetryMs;
}

/*-------------------------------------------------------------------------*/

void
CJobRequestWorkSource::Wake( void )
{GUCEF_TRACE;

    JobSchedulerPtr scheduler;
    {
        MT::CScopeMutex lock( m_lock );
        scheduler = m_scheduler;
    }
    if ( !scheduler.IsNULL() )
        scheduler->RequestDispatch();
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace CORE */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
