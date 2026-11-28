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

#ifndef GUCEF_CORE_CJOBREQUESTWORKSOURCE_H
#define GUCEF_CORE_CJOBREQUESTWORKSOURCE_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_MT_CMUTEX_H
#include "gucefMT_CMutex.h"
#define GUCEF_MT_CMUTEX_H
#endif /* GUCEF_MT_CMUTEX_H ? */

#ifndef GUCEF_CORE_CIJOBWORKSOURCE_H
#include "gucefCORE_CIJobWorkSource.h"
#define GUCEF_CORE_CIJOBWORKSOURCE_H
#endif /* GUCEF_CORE_CIJOBWORKSOURCE_H ? */

#ifndef GUCEF_CORE_CJOBSCHEDULER_H
#include "gucefCORE_CJobScheduler.h"
#define GUCEF_CORE_CJOBSCHEDULER_H
#endif /* GUCEF_CORE_CJOBSCHEDULER_H ? */

#ifndef GUCEF_CORE_CJOBRETRYPOLICY_H
#include "gucefCORE_CJobRetryPolicy.h"
#define GUCEF_CORE_CJOBRETRYPOLICY_H
#endif /* GUCEF_CORE_CJOBRETRYPOLICY_H ? */

#ifndef GUCEF_CORE_CJOBREQUESTSTATUS_H
#include "gucefCORE_CJobRequestStatus.h"
#define GUCEF_CORE_CJOBREQUESTSTATUS_H
#endif /* GUCEF_CORE_CJOBREQUESTSTATUS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace CORE {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

class CIJobSchedulerStateStore;
class CIUtcClock;

/*-------------------------------------------------------------------------*/

/**
 *  Keyed requests for work as the work source of a CJobScheduler job (trigger WORK_SOURCE): anyone asks for a piece of work by its key
 *  (Request()), and the scheduler runs it as a work item on the lane of the request, within the lane's limits.
 *
 *  - Coalescing: a request for a key that is queued adds its reason and queues no second run; a request while the key's run is under way
 *    queues exactly one run after it (with the reasons that came meanwhile); a request while the run waits in the scheduler (queued, not
 *    started) is covered by that run.
 *  - Persistence: with a state store (SetStateStore(), for example a CJobSchedulerFileStateStore of its own file) every change of the requests
 *    is written before Request() returns (on the calling thread, outside the source's lock); Load() reads them back after a restart. A run that
 *    was under way when the process ended counts as a failed attempt and is queued again after the backoff, so work that ends the process is
 *    parked after the attempts of the retry policy instead of looping.
 *  - Failures: a failed attempt is retried after the doubling backoff of the retry policy (SetRetryPolicy(), measured on the clock of the
 *    scheduler and kept across restarts); after the last attempt the request is parked (kept, shown, not run) until a new request of the key,
 *    a run-now of its lane or the custom action "retry-request". The work of a run may state its outcome (SetRunOutcome()); otherwise the end
 *    state of the run decides (SUCCEEDED done, FAILED and TIMED_OUT retried, CANCELLED and SKIPPED queued again without counting an attempt).
 *  - Follow-ups: AddFollowUp() requests a key after every successful run of the keys with a prefix (the reason is the finished key).
 *  - Bounds: at most MaxRequests keys (0 = no maximum) and MaxReasonsPerRequest reasons per key (0 = no maximum; reasons beyond it are counted,
 *    never silently dropped); nothing runs, wakes or writes while there is nothing to do (Evaluate() asks for a wake only for a backoff or a
 *    failed save).
 *
 *  Threads: Request(), Withdraw(), SetRunOutcome() and the views from any thread; Evaluate() and OnItemFinished() as CIJobWorkSource says.
 *  The source's lock is a leaf: the scheduler and the store are called without it.
 */
class GUCEF_CORE_PUBLIC_CPP CJobRequestWorkSource : public CIJobWorkSource
{
    public:

    static const CString ClassTypeName;
    static const CString WithdrawActionName;    /**< "withdraw-request": argument "key" */
    static const CString RetryActionName;       /**< "retry-request": argument "key"; a parked request is queued again */

    static const UInt32 DefaultMaxRequests = 1024;
    static const UInt32 DefaultMaxReasonsPerRequest = 16;
    static const UInt32 DefaultMaxParallelRuns = 16;    /**< of a job that Attach() makes PARALLEL */
    static const UInt32 StateVersion = 1;

    CJobRequestWorkSource( void );

    virtual ~CJobRequestWorkSource() GUCEF_VIRTUAL_OVERRIDE;

    /** Before Load(); not owned. NULL = the requests live in memory only */
    void SetStateStore( CIJobSchedulerStateStore* store );

    /** The clock of the instants of Request() (the scheduler's clocks pass theirs to Evaluate()); not owned, NULL = the system clock */
    void SetClock( const CIUtcClock* utcClock );

    /** Attempts, doubling backoff and jitter of failed runs. Default: 5 attempts, 60 s doubling to 1 hour, no jitter */
    void SetRetryPolicy( const CJobRetryPolicy& policy );
    CJobRetryPolicy GetRetryPolicy( void ) const;

    void SetMaxRequests( UInt32 maxRequests );
    UInt32 GetMaxRequests( void ) const;

    void SetMaxReasonsPerRequest( UInt32 maxReasons );
    UInt32 GetMaxReasonsPerRequest( void ) const;

    /** After every successful run of a key that starts with the prefix, 'followUp' is requested with the finished key as its reason */
    void AddFollowUp( const CString& finishedKeyPrefix, const SJobRequest& followUp );

    /** Reads the kept requests (merged with any made before); false with the reason when the store cannot be read (the source then starts empty) */
    bool Load( CString& error );

    /**
     *  Adds the job of the source to the scheduler (CJobScheduler::AddWorkSourceJob(): trigger WORK_SOURCE) and keeps the scheduler to wake it
     *  when a request comes. The lanes of the requests limit their runs: a job whose concurrency is not PARALLEL is added as PARALLEL with
     *  DefaultMaxParallelRuns (a job runs one run at a time otherwise, whatever the lanes allow). The source must outlive the job
     */
    bool Attach( const JobSchedulerPtr& scheduler, const CJobDefinition& job, CString& error );

    /** Forgets the scheduler (before it stops or goes); the requests stay */
    void Detach( void );

    /** The job id given to Attach() */
    CString GetJobId( void ) const;

    /** Asks for the work of the key; any thread. The refusal says why when the answer is JOBREQUESTANSWER_REFUSED */
    TJobRequestAnswer Request( const SJobRequest& request, CString& refusal );

    /** A queued or parked request is removed; for a run under way only the run after it is; false when there was nothing to withdraw */
    bool Withdraw( const CString& key );

    /** A parked request (or one waiting for its backoff) is queued now with its attempts cleared; false when there is none */
    bool Retry( const CString& key );

    /** The outcome of the run of the key under way, from the work itself before its task ends; false when the key has no run under way */
    bool SetRunOutcome( const CString& key, TJobRequestOutcome outcome, const CString& message );

    bool GetRequest( const CString& key, SJobRequestStatus& status ) const;

    /** Every request, in the order they would run */
    void GetRequests( TJobRequestStatusVector& requests ) const;

    UInt32 GetRequestCount( void ) const;

    /** Whether the last change of the requests is written (always true without a store) */
    bool IsSaved( void ) const;

    /** @name CIJobWorkSource */
    ///@{
    virtual void Evaluate( Int64 nowUtcMs, UInt64 nowMonotonicMs, CIJobWorkItemSink& dispatch, Int64& nextWakeUtcMs ) GUCEF_VIRTUAL_OVERRIDE;
    virtual void OnItemFinished( const SJobWorkItem& item, const SJobRunRecord& run, Int64 nowUtcMs ) GUCEF_VIRTUAL_OVERRIDE;
    virtual void OnRunNow( const CString& laneName, Int64 nowUtcMs ) GUCEF_VIRTUAL_OVERRIDE;
    virtual void GetStatus( CDataNode& status, Int64 nowUtcMs, bool includeQueue ) const GUCEF_VIRTUAL_OVERRIDE;
    virtual void GetCustomActions( TJobCustomActionVector& actions ) const GUCEF_VIRTUAL_OVERRIDE;
    virtual TJobControlStatus ApplyCustomAction( const SJobControlCommand& command, CDataNode& detail, CString& message ) GUCEF_VIRTUAL_OVERRIDE;
    ///@}

    private:

    CJobRequestWorkSource( const CJobRequestWorkSource& src );              /**< not implemented */
    CJobRequestWorkSource& operator=( const CJobRequestWorkSource& src );   /**< not implemented */

    struct SEntry
    {
        SJobRequest request;                /**< the newest request of the key (its reason is in 'reasons') */
        TJobRequestState state;
        CString::StringVector reasons;
        CString::StringVector nextReasons;
        bool runAgain;
        UInt32 droppedReasons;
        UInt32 coalesced;
        UInt32 attempts;
        Int64 firstRequestedUtcMs;
        Int64 lastRequestedUtcMs;
        Int64 notBeforeUtcMs;
        UInt64 sequence;                    /**< queue order */
        UInt64 runId;
        CString lastFailure;
        TJobRequestOutcome reportedOutcome;
        CString reportedMessage;

        SEntry( void );
    };
    typedef GUCEF::map< CString, SEntry > TEntryMap;

    struct SFollowUp
    {
        CString prefix;
        SJobRequest request;
    };
    typedef GUCEF::vector< SFollowUp > TFollowUpVector;

    // under m_lock
    void AddReason( CString::StringVector& reasons, UInt32& dropped, const CString& reason ) const;
    UInt64 BackoffMs( UInt32 attempts ) const;
    void Queue( SEntry& entry, Int64 notBeforeUtcMs );
    const CString& EffectiveLane( const SEntry& entry ) const;
    void FillStatus( const SEntry& entry, SJobRequestStatus& status ) const;
    void Changed( void );
    void BuildState( CDataNode& state ) const;
    bool ApplyState( const CDataNode& state, Int64 nowUtcMs, CString& error );

    /** Writes the state when it changed since the last write; no lock held when called */
    void SaveIfChanged( void );
    void Wake( void );

    private:

    mutable MT::CMutex m_lock;              /**< a leaf: everything below */
    MT::CMutex m_saveLock;                  /**< orders the writes of the store; never taken with m_lock held */
    TEntryMap m_entries;
    TFollowUpVector m_followUps;
    CIJobSchedulerStateStore* m_store;
    CSystemUtcClock m_systemClock;
    const CIUtcClock* m_clock;
    JobSchedulerPtr m_scheduler;
    CString m_jobId;
    CString m_jobLane;
    CJobRetryPolicy m_retry;
    UInt32 m_maxRequests;
    UInt32 m_maxReasons;
    UInt64 m_nextSequence;
    UInt64 m_changeVersion;                 /**< every change of what is kept */
    UInt64 m_savedVersion;
    bool m_saveFailed;
    Int64 m_saveRetryAtUtcMs;
    UInt64 m_requests;
    UInt64 m_coalescedTotal;
    UInt64 m_afterRunningTotal;
    UInt64 m_refusedTotal;
    UInt64 m_runsTotal;
    UInt64 m_doneTotal;
    UInt64 m_retriesTotal;
    UInt64 m_parkedTotal;
    UInt64 m_interruptedTotal;
    UInt64 m_saveFailures;
    UInt64 m_evaluations;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace CORE */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_CORE_CJOBREQUESTWORKSOURCE_H ? */
