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

#ifndef GUCEF_CORE_CZONEDCRONWORKSOURCE_H
#define GUCEF_CORE_CZONEDCRONWORKSOURCE_H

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

#ifndef GUCEF_CORE_CCRONSCHEDULE_H
#include "gucefCORE_CCronSchedule.h"
#define GUCEF_CORE_CCRONSCHEDULE_H
#endif /* GUCEF_CORE_CCRONSCHEDULE_H ? */

#ifndef GUCEF_CORE_CTIMEZONERULES_H
#include "gucefCORE_CTimeZoneRules.h"
#define GUCEF_CORE_CTIMEZONERULES_H
#endif /* GUCEF_CORE_CTIMEZONERULES_H ? */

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

/**
 *  A cron schedule that is read in the wall clock time of a time zone, as the work source of a CJobScheduler job (trigger WORK_SOURCE).
 *  The trigger SCHEDULE of a job matches its cron expression in UTC only; this source matches it against the local time of a zone of a
 *  CTimeZoneRules, so "30 20 * * 1-5" in America/New_York is 20:30 on the weekdays of New York, also across the changes to and from
 *  daylight saving time. Evaluate() hands the scheduler the next due instant as UTC; nothing runs or wakes between occurrences.
 *
 *  - Local times that are not one instant: a local time that does not occur (the clocks go forward) runs at the first valid minute
 *    after the gap, once, however many occurrences of the schedule fall in the gap. A local time that occurs twice (the clocks go back)
 *    runs once, at its first occurrence.
 *  - Never a guess: a zone the rules do not know, or a year the rules of the zone do not cover, makes the source unavailable
 *    (IsAvailable() and GetStatus() give the reason); nothing is dispatched for an occurrence that cannot be placed on the UTC time line.
 *    It is available again after the rules, zone or schedule change so that the occurrences can be placed.
 *  - An empty zone name is UTC and needs no rules.
 *  - State: the last handled occurrence (SaveState(), LoadState()), so a restart repeats no occurrence. What happened while the process
 *    was down follows the missed run policy of the source (SetMissedRunPolicy(), the same policy values as a job; set the policy of
 *    the job on both). A schedule or zone that differs from the one the kept state belongs to starts from the time of the first
 *    evaluation: occurrences before it are not caught up.
 *  - Items: each occurrence is one work item, with the key "<prefix>@<UTC seconds of the occurrence>", of the template of
 *    SetWorkItemTemplate().
 *
 *  Threads: SetSchedule(), SetRules(), the other setters and the views from any thread; Evaluate() and OnItemFinished() as
 *  CIJobWorkSource says. The source's lock is a leaf: the scheduler is called without it.
 */
class GUCEF_CORE_PUBLIC_CPP CZonedCronWorkSource : public CIJobWorkSource
{
    public:

    static const CString ClassTypeName;
    static const CString DefaultKeyPrefix;                  /**< "cron" */
    static const UInt32 StateVersion = 1;

    CZonedCronWorkSource( void );

    virtual ~CZonedCronWorkSource() GUCEF_VIRTUAL_OVERRIDE;

    /** The zone data the source reads (copied). Without rules only the empty zone name (UTC) can be placed */
    void SetRules( const CTimeZoneRules& rules );

    /**
     *  Replaces the cron expression and the zone, also while the source is attached and running. False with the reason when the
     *  expression is not a valid cron expression (the schedule is then as it was). A zone that the rules do not know is accepted:
     *  the source reports unavailable instead. An occurrence of the new schedule that lies before this call is not caught up
     */
    bool SetSchedule( const CString& cronExpression, const CString& zoneName, CString& error );
    bool SetSchedule( const CCronSchedule& schedule, const CString& zoneName, CString& error );

    CString GetCronExpression( void ) const;
    CString GetZoneName( void ) const;

    /** The work item of every occurrence: the key is the prefix of the keys, the rest is copied into every item. Default: no payload, the lane and task type of the job */
    void SetWorkItemTemplate( const SJobWorkItem& item );

    /** What happens with occurrences missed while the process was down or the dispatcher was late. Default: as a job, RUN_ONCE, 3 catch up runs, no maximum lateness */
    void SetMissedRunPolicy( TJobMissedRunPolicy policy, UInt32 maxCatchUpRuns, UInt64 maxLatenessMs );

    /** False with the reason when the source cannot place its occurrences on the UTC time line (also when no schedule is set) */
    bool IsAvailable( CString& reason ) const;

    /** The next due instant as of the last evaluation, UTC milliseconds; 0 = none */
    Int64 GetNextDueUtcMs( void ) const;

    /** The last handled occurrence, UTC milliseconds; false when there is none yet */
    bool GetLastHandledUtcMs( Int64& utcMs ) const;

    /**
     *  Adds the job of the source to the scheduler (CJobScheduler::AddWorkSourceJob(): trigger WORK_SOURCE) and keeps the scheduler
     *  to wake it when the schedule changes. The source must outlive the job
     */
    bool Attach( const JobSchedulerPtr& scheduler, const CJobDefinition& job, CString& error );

    /** Forgets the scheduler (before it stops or goes) */
    void Detach( void );

    /** The job id given to Attach() */
    CString GetJobId( void ) const;

    /** @name CIJobWorkSource */
    ///@{
    virtual void Evaluate( Int64 nowUtcMs, UInt64 nowMonotonicMs, CIJobWorkItemSink& dispatch, Int64& nextWakeUtcMs ) GUCEF_VIRTUAL_OVERRIDE;
    virtual void OnItemFinished( const SJobWorkItem& item, const SJobRunRecord& run, Int64 nowUtcMs ) GUCEF_VIRTUAL_OVERRIDE;
    virtual void GetStatus( CDataNode& status, Int64 nowUtcMs, bool includeQueue ) const GUCEF_VIRTUAL_OVERRIDE;
    virtual bool SaveState( CDataNode& state ) const GUCEF_VIRTUAL_OVERRIDE;
    virtual bool LoadState( const CDataNode& state, CString& error ) GUCEF_VIRTUAL_OVERRIDE;
    ///@}

    private:

    CZonedCronWorkSource( const CZonedCronWorkSource& src );                /**< not implemented */
    CZonedCronWorkSource& operator=( const CZonedCronWorkSource& src );     /**< not implemented */

    typedef GUCEF::vector< Int64 > TInstantVector;

    // under m_lock
    CString ScheduleKey( void ) const;
    void SetUnavailable( const CString& reason );
    bool UnixEpochUtcSecondsToLocalUnixEpochSeconds( Int64 utcSeconds, Int64& localSeconds, CString& reason ) const;
    bool LocalUnixEpochSecondsToUtcUnixEpochSeconds( Int64 localSeconds, Int64& utcSeconds, CString& reason ) const;
    bool FindNext( Int64 afterUtcSeconds, Int64& nextUtcSeconds, bool& found, CString& reason ) const;
    bool FindLatest( Int64 nowUtcSeconds, Int64 afterUtcSeconds, UInt32 maxCount, TInstantVector& latestFirst, CString& reason ) const;
    void Invalidate( void );
    void Wake( void );

    private:

    mutable MT::CMutex m_lock;              /**< a leaf: everything below */
    CCronSchedule m_cron;
    CString m_zoneName;
    CTimeZoneRules m_rules;
    bool m_hasSchedule;
    SJobWorkItem m_itemTemplate;
    TJobMissedRunPolicy m_missedRunPolicy;
    UInt32 m_maxCatchUpRuns;
    UInt64 m_maxLatenessMs;
    bool m_started;
    Int64 m_startUtcSeconds;                /**< the first evaluation: occurrences before it were missed */
    bool m_hasLastHandled;
    Int64 m_lastHandledUtcSeconds;
    CString m_handledScheduleKey;           /**< the schedule and zone that handled the occurrences up to m_lastHandledUtcSeconds */
    bool m_nextKnown;
    Int64 m_nextDueUtcSeconds;              /**< 0 = none */
    Int64 m_wakeUtcMs;                      /**< what Evaluate() reported as the next wake; 0 = none */
    bool m_wakeKnown;
    Int64 m_retryAtUtcMs;                   /**< a refused dispatch is tried again then; 0 = none */
    Int64 m_refusedUtcSeconds;              /**< the occurrence whose refusal was logged last */
    bool m_available;
    CString m_unavailableReason;
    TInstantVector m_occurrences;           /**< scratch of the evaluation */
    TInstantVector m_plan;                  /**< scratch of the evaluation */
    JobSchedulerPtr m_scheduler;
    CString m_jobId;
    UInt64 m_evaluations;
    UInt64 m_dispatchedTotal;
    UInt64 m_skippedTotal;
    UInt64 m_refusedTotal;
    UInt64 m_finishedTotal;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace CORE */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_CORE_CZONEDCRONWORKSOURCE_H ? */
