/*
 *  gucefPRODMAN: GUCEF module providing product management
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

#ifndef GUCEF_PRODMAN_CUPDATECOORDINATOR_H
#define GUCEF_PRODMAN_CUPDATECOORDINATOR_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CSCHEDULE_H
#include "gucefCORE_CSchedule.h"
#define GUCEF_CORE_CSCHEDULE_H
#endif /* GUCEF_CORE_CSCHEDULE_H ? */

#ifndef GUCEF_PRODMAN_CUPDATETARGET_H
#include "gucefPRODMAN_CUpdateTarget.h"
#define GUCEF_PRODMAN_CUPDATETARGET_H
#endif /* GUCEF_PRODMAN_CUPDATETARGET_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace PRODMAN {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  The update coordinator (gucefPRODMAN design section 7): the shared brain of the launcher and GUPPatchingService.
 *  It owns the targets of a machine (CUpdateTarget) and decides which job of which target runs when.
 *
 *  - The set of targets is validated as a whole: ids unique, every dependency known, no cycle (the error names it).
 *    The stop order (a target after every target that depends on it) and the start order (a target before them) are
 *    topological orders with ties broken by id, so they are the same on every run.
 *  - Requests (check, prepare, apply, update = prepare then apply) are queued from any thread and started on the
 *    owner's pulse by Update(), in the order they came, as soon as their target is free. Prepares run at most
 *    GetMaxParallelPrepares() at once over all targets. An apply waits while a target it depends on, or one that
 *    depends on it (directly or not), runs any job: two related targets never apply at the same time, and an apply
 *    stops and starts its dependents in the stop and start orders. An apply that is not forced also waits for the
 *    policy of its target (AUTOMATIC) and its maintenance window; a forced one (an explicit command, a force push
 *    order) does not.
 *  - Verify and repair are requests of the same queue and the same state machine. A verify rehashes the install against
 *    the release it holds and changes nothing; a repair restores what differs, stopping the target and its dependents
 *    before and starting them after, in the stop and start orders, and so waits as an apply does while a related target
 *    runs any job and for the lock of the install. Both are explicit commands: the policy and the maintenance window do
 *    not hold them back. They scan the install and are capped together: at most GetMaxParallelScans() run at once over
 *    all targets. A repair that is under way is not stopped by CancelRequest(), as an apply is not, and Shutdown() waits
 *    for it. Their job ends carry the files that differed (CUpdateTarget::SJobEnd::damagedFiles).
 *  - The schedule of a target (a UTC cron expression) is evaluated on the time given to Update(), as the job
 *    scheduler of gucefCORE evaluates its schedules (CORE::CSchedule): occurrences that were missed while the
 *    process was not looking are coalesced into one run; a clock that goes back before the latest occurrence handled
 *    plans the schedule again from the new time. A run is a check for MANUAL targets, a prepare for
 *    DOWNLOAD_ONLY targets, and an update for AUTOMATIC targets, whose apply then waits for the window. A run is
 *    not queued for a target that is busy or has a request queued already.
 *  - Recover() finishes or undoes what interrupted applies left, at start-up, in the start order.
 *  - Every job end is kept in a journal with a serial (GetJobEndsSince()) and raised as TargetJobEndedEvent.
 *  - Shutdown() takes no new requests, cancels the checks and prepares that run (the engine leaves no partial files),
 *    waits for an apply that runs up to the time given and cancels it after that (the engine rolls it back), and
 *    waits until every job has ended.
 *
 *  The coordinator has no threads of its own: jobs run on the pools of the engine, everything else on Update().
 *
 *  Threading: SetTargets(), Recover(), Update() and Shutdown() are for the owner's thread. The requests,
 *  CancelRequest(), the queries and the targets' own queries are safe from any thread. Events are delivered on the
 *  pulse generator given. The target pointers handed out stay valid until the next SetTargets() or the destruction.
 *  The service control and the probe factory are not owned and outlive the coordinator.
 */
class GUCEF_PRODMAN_PUBLIC_CPP CUpdateCoordinator : public CORE::CTSGNotifier
{
    public:

    static const CORE::CEvent TargetJobEndedEvent;      /**< CUpdateTarget::TJobEndData, with the serial of the journal */

    static void RegisterEvents( void );

    static const UInt32 DefaultMaxParallelPrepares = 2;
    static const UInt32 DefaultMaxParallelScans = 2;
    static const UInt32 MaxJournalEntries = 256;
    static const UInt32 DefaultShutdownApplyWaitMs = 60000;

    enum ERequestKind
    {
        REQUEST_CHECK = 0   ,
        REQUEST_PREPARE     ,
        REQUEST_APPLY       ,
        REQUEST_UPDATE      ,
        REQUEST_VERIFY      ,
        REQUEST_REPAIR
    };
    typedef enum ERequestKind TRequestKind;

    /** Where the schedule of a target stands */
    struct GUCEF_PRODMAN_PUBLIC_CPP SScheduleInfo
    {
        bool hasSchedule;
        UInt64 nextDueUtcMs;                /**< 0 until the first Update(), or when the schedule has no further occurrence */
        UInt64 lastOccurrenceUtcMs;         /**< the latest occurrence a run was queued for */
        UInt64 runs;                        /**< runs queued for the schedule */
        UInt64 coalesced;                   /**< missed occurrences folded into a run */
        UInt64 skipped;                     /**< runs not queued because the target was busy or had a request */

        SScheduleInfo( void );
    };

    typedef CUpdateTarget::SJobEnd SJobEnd;
    typedef CUpdateTarget::TJobEndVector TJobEndVector;
    typedef GUCEF::vector< CUpdateTarget::SStatus > TStatusVector;

    CUpdateCoordinator( CORE::CIServiceControl* serviceControl = GUCEF_NULL, IUpdateHealthProbeFactory* probeFactory = GUCEF_NULL );

    CUpdateCoordinator( CORE::PulseGeneratorPtr pulseGenerator          ,
                        CORE::CIServiceControl* serviceControl          ,
                        IUpdateHealthProbeFactory* probeFactory         );

    /** Shutdown() and the end of the targets */
    virtual ~CUpdateCoordinator();

    /**
     *  Whether the targets can work together: each valid on its own, unique ids, known dependencies and no cycle.
     *
     *  @param error receives the first reason why not; a cycle is named "a -> b -> a"
     */
    static bool ValidateTargets( const TUpdateTargetSettingsVector& targets, CORE::CString& error );

    /**
     *  The stop order (every target after the ones that depend on it) and the start order (every target before them)
     *  of a valid set of targets; ties go by id. False with the error for an invalid set
     */
    static bool ComputeOrders( const TUpdateTargetSettingsVector& targets   ,
                               CORE::CString::StringVector& stopOrder       ,
                               CORE::CString::StringVector& startOrder      ,
                               CORE::CString& error                         );

    /** Replaces the targets: only while none of the current ones runs a job; false with the error for an invalid set */
    bool SetTargets( const TUpdateTargetSettingsVector& targets, CORE::CString& error );

    /**
     *  Adds one target to the targets the coordinator has, while the others keep running their jobs: what a launcher needs
     *  to install a product while another one downloads. The target has no dependencies (a product of a launcher stands on
     *  its own) and its id is not one of a target that is there. The stop and start orders are computed again; the target
     *  pointers that were handed out stay valid, their indexes may change. False with the error otherwise, after Shutdown()
     *  too
     */
    bool AddTarget( const CUpdateTargetSettings& target, CORE::CString& error );

    /**
     *  Removes a target that runs no job, has no request queued and that no other target depends on; the pointers of the
     *  other targets stay valid. False with the error otherwise
     */
    bool RemoveTarget( const CORE::CString& targetId, CORE::CString& error );

    /** The most prepares that run at once over all targets; at least 1 */
    void SetMaxParallelPrepares( UInt32 maxPrepares );

    UInt32 GetMaxParallelPrepares( void ) const;

    /** The most verifies and repairs that run at once over all targets; at least 1 */
    void SetMaxParallelScans( UInt32 maxScans );

    UInt32 GetMaxParallelScans( void ) const;

    UInt32 GetTargetCount( void ) const;

    CUpdateTarget* GetTarget( UInt32 index ) const;

    CUpdateTarget* FindTarget( const CORE::CString& targetId ) const;

    /**
     *  How long an apply that an install script holds back (it has the lock of the install, see CInstallUpdateLock) is
     *  tried again on every tick before the request ends with a failed job end that says why. 0, the default, is a
     *  failure at once: what a one-shot verb wants. A resident service waits for the script to be done
     */
    void SetApplyLockWaitMs( UInt64 waitMs );

    /** The helper that applies the update of the targets of the kind selfUpdate (not owned), given to every target now and later */
    void SetSelfUpdateLauncher( ISelfUpdateLauncher* launcher );

    /** The strategies that deliver packs by deltas (not owned), given to the engine of every target now and later; GUCEF_NULL for none */
    void SetContentUpdateRegistry( const PATCHER::CContentUpdateRegistry* registry );

    /** The target of the product on the channel (a target without a channel takes any); GUCEF_NULL for none */
    CUpdateTarget* FindTargetFor( const CORE::CString& product, const CORE::CString& channel ) const;

    const CORE::CString::StringVector& GetStopOrder( void ) const;

    const CORE::CString::StringVector& GetStartOrder( void ) const;

    /** Whether one of the targets depends on the other, directly or not */
    bool AreRelated( const CORE::CString& targetA, const CORE::CString& targetB ) const;

    /**
     *  Queues a request for a target; any thread. False for an unknown target or after Shutdown().
     *
     *  @param tag      carried by the job and its end (the fleet puts the order id there)
     *  @param force    an apply that does not wait for the policy and the maintenance window; without it an apply
     *                  waits until they allow it, which for DOWNLOAD_ONLY and MANUAL targets is never
     */
    bool RequestCheck( const CORE::CString& targetId, const CORE::CString& tag = CORE::CString::Empty, CORE::CString* reason = GUCEF_NULL );
    bool RequestPrepare( const CORE::CString& targetId, const CORE::CString& tag = CORE::CString::Empty, CORE::CString* reason = GUCEF_NULL );
    bool RequestApply( const CORE::CString& targetId, const CORE::CString& tag = CORE::CString::Empty, bool force = false, CORE::CString* reason = GUCEF_NULL );
    bool RequestUpdate( const CORE::CString& targetId, const CORE::CString& tag = CORE::CString::Empty, bool force = false, CORE::CString* reason = GUCEF_NULL );

    /** A verify of the install of the target, see the class description; always an explicit command */
    bool RequestVerify( const CORE::CString& targetId, const CORE::CString& tag = CORE::CString::Empty, CORE::CString* reason = GUCEF_NULL );

    /** A repair of the install of the target, see the class description; always an explicit command */
    bool RequestRepair( const CORE::CString& targetId, const CORE::CString& tag = CORE::CString::Empty, CORE::CString* reason = GUCEF_NULL );

    /**
     *  Queues what a run of the target's schedule queues, by its policy: a check (MANUAL), a prepare (DOWNLOAD_ONLY) or
     *  an update whose apply waits for the maintenance window (AUTOMATIC); for a run that is not due to the clock, such
     *  as the start of the service or a newer release noticed by a refresh of its repository. Any thread. False, and
     *  nothing queued, for an unknown target, after Shutdown(), and while the target runs a job or has a request queued
     *  (the run would find what that job finds)
     */
    bool RequestPolicyRun( const CORE::CString& targetId, const CORE::CString& tag = CORE::CString::Empty, CORE::CString* reason = GUCEF_NULL );

    /**
     *  Drops the queued requests of the target with the tag and cancels its running job when it carries the tag and is
     *  not an apply (an apply under way is not stopped); any thread. True when something was dropped or cancelled
     */
    bool CancelRequest( const CORE::CString& targetId, const CORE::CString& tag );

    /** Whether a request for the target waits in the queue (an update whose prepare runs counts too); any thread */
    bool HasPendingRequest( const CORE::CString& targetId ) const;

    /** The number of requests that wait */
    UInt32 GetPendingRequestCount( void ) const;

    /**
     *  Recovers every target from what an interrupted apply left, in the start order, on the calling thread; for the
     *  start-up, before the first Update(). False when one of them could not be recovered
     *
     *  @param errors receives the reasons, one per target that failed
     */
    bool Recover( CORE::CString::StringVector* errors = GUCEF_NULL );

    /** The pulse of the coordinator: follows the jobs, evaluates the schedules, starts what may start. UTC milliseconds */
    void Update( UInt64 nowUtcMs );

    /** See the class description; after it the coordinator takes no requests and its schedules stop */
    void Shutdown( UInt32 applyWaitMs = DefaultShutdownApplyWaitMs );

    bool IsShutDown( void ) const;

    /** The status of every target, in the start order */
    void GetStatus( TStatusVector& status ) const;

    /** The targets as a node announces them to a fleet hub, in the start order */
    void GetFleetTargets( TFleetNodeTargetVector& targets ) const;

    /** The job ends with a serial above the one given, oldest first; the journal keeps the latest MaxJournalEntries */
    UInt32 GetJobEndsSince( UInt64 serial, TJobEndVector& ends ) const;

    UInt64 GetLastJobEndSerial( void ) const;

    bool GetScheduleInfo( const CORE::CString& targetId, SScheduleInfo& info ) const;

    /** Diagnostics: prepares that run now, the most that ran at once, and how often two related targets were busy while one applied */
    UInt32 GetRunningPrepareCount( void ) const;
    UInt32 GetPeakParallelPrepares( void ) const;
    UInt32 GetRelatedApplyOverlapCount( void ) const;

    static const char* RequestKindToString( TRequestKind kind );

    virtual const CORE::CString& GetClassTypeName( void ) const GUCEF_VIRTUAL_OVERRIDE;

    private:

    enum ERequestStage
    {
        STAGE_QUEUED = 0        ,
        STAGE_PREPARING         ,   /**< an update whose prepare runs */
        STAGE_AWAITING_APPLY        /**< an update whose prepare staged a release */
    };

    struct SRequest
    {
        TRequestKind kind;
        CORE::CString targetId;
        CORE::CString tag;
        bool force;
        ERequestStage stage;
        UInt64 number;
        UInt64 heldBackSinceUtcMs;      /**< the first time its apply was refused because an install script had the install, 0 for never */

        SRequest( void );
    };
    typedef GUCEF::vector< SRequest > TRequestVector;

    struct SScheduleEntry
    {
        CORE::CSchedule schedule;
        SScheduleInfo info;
        bool planned;
    };
    typedef GUCEF::map< CORE::CString, SScheduleEntry > TScheduleMap;
    typedef GUCEF::map< CORE::CString, CORE::CString::StringSet > TRelationMap;
    typedef GUCEF::vector< CUpdateTarget* > TTargetVector;

    void Initialize( void );
    void DeleteTargets( void );
    bool QueueRequest( TRequestKind kind, const CORE::CString& targetId, const CORE::CString& tag, bool force, CORE::CString* reason );
    void PollTargets( UInt64 nowUtcMs );
    void Journal( CUpdateTarget& target, SJobEnd& end );
    void EvaluateSchedules( UInt64 nowUtcMs );
    void StartRequests( UInt64 nowUtcMs );
    bool IsRelatedBusy( const CORE::CString& targetId ) const;
    UInt32 CountRunningPrepares( void ) const;
    UInt32 CountRunningScans( void ) const;
    bool HasRequestFor( const CORE::CString& targetId ) const;

    CUpdateCoordinator( const CUpdateCoordinator& src );                /**< not implemented */
    CUpdateCoordinator& operator=( const CUpdateCoordinator& src );     /**< not implemented */

    CORE::PulseGeneratorPtr m_pulseGenerator;
    CORE::CIServiceControl* m_serviceControl;
    IUpdateHealthProbeFactory* m_probeFactory;
    ISelfUpdateLauncher* m_selfUpdateLauncher;
    const PATCHER::CContentUpdateRegistry* m_contentRegistry;
    TTargetVector m_targets;                    /**< in the start order */
    CORE::CString::StringVector m_stopOrder;
    CORE::CString::StringVector m_startOrder;
    TRelationMap m_related;
    TScheduleMap m_schedules;
    TRequestVector m_requests;
    UInt64 m_nextRequestNumber;
    TJobEndVector m_journal;
    UInt64 m_nextSerial;
    UInt32 m_maxParallelPrepares;
    UInt32 m_maxParallelScans;
    UInt64 m_applyLockWaitMs;
    UInt32 m_peakParallelPrepares;
    UInt32 m_relatedApplyOverlaps;
    bool m_shutDown;
    mutable MT::CMutex m_lock;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace PRODMAN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_PRODMAN_CUPDATECOORDINATOR_H ? */
