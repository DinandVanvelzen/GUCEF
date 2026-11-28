/*
 *  gucefPATCHER: GUCEF module providing release distribution and update services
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

#ifndef GUCEF_PATCHER_CPRODUCTUPDATEREVENTS_H
#define GUCEF_PATCHER_CPRODUCTUPDATEREVENTS_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CEVENT_H
#include "CEvent.h"
#define GUCEF_CORE_CEVENT_H
#endif /* GUCEF_CORE_CEVENT_H ? */

#ifndef GUCEF_CORE_CTCLONEABLEOBJ_H
#include "CTCloneableObj.h"
#define GUCEF_CORE_CTCLONEABLEOBJ_H
#endif /* GUCEF_CORE_CTCLONEABLEOBJ_H ? */

#ifndef GUCEF_PATCHER_CRELEASEPLANNER_H
#include "gucefPATCHER_CReleasePlanner.h"
#define GUCEF_PATCHER_CRELEASEPLANNER_H
#endif /* GUCEF_PATCHER_CRELEASEPLANNER_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace PATCHER {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  The events of CProductUpdater (design section 9) and their payloads. Every payload is a CORE::CTCloneableObj of
 *  one of the structures below; the event says which:
 *
 *  | stage    | event                                                   | payload        |
 *  |----------|---------------------------------------------------------|----------------|
 *  | check    | CheckStarted, CheckCompleted, CheckFailed               | TCheckData     |
 *  | scan     | ScanProgress                                            | TProgressData  |
 *  | scan     | LocalFileIsOk, LocalFileHashMismatch, LocalFileNotFound | TFileData      |
 *  | plan     | PlanReady                                               | TPlanData      |
 *  | transfer | BlobStarted, BlobProgress, BlobVerified, BlobFailed     | TFileData      |
 *  | transfer | SourceDemoted                                           | TFileData      |
 *  | apply    | ApplyStarted, ApplyCompleted, RolledBack                | TApplyData     |
 *  | apply    | FileReplaced, FileReplacementFailed                     | TFileData      |
 *  | job      | UpdateStarted, UpdateCompleted, UpdateFailed, UpdateCancelled | TJobData |
 *  | job      | UpdateProgress                                          | TProgressData  |
 *  | transfer | PackDeltaPlanned, PackDeltaApplied, PackDeltaFellBack   | TPackDeltaData |
 *
 *  Every job raises UpdateStarted first and exactly one of UpdateCompleted, UpdateFailed or UpdateCancelled last,
 *  whatever happens in between. A blob is named by the path of the file it is staged for: the engine reads the files
 *  of a release view, not blobs.
 */
class GUCEF_PATCHER_EXPORT_CPP CProductUpdaterEvents
{
    public:

    static const CORE::CEvent CheckStartedEvent;
    static const CORE::CEvent CheckCompletedEvent;
    static const CORE::CEvent CheckFailedEvent;
    static const CORE::CEvent ScanProgressEvent;
    static const CORE::CEvent LocalFileIsOkEvent;
    static const CORE::CEvent LocalFileHashMismatchEvent;
    static const CORE::CEvent LocalFileNotFoundEvent;
    static const CORE::CEvent PlanReadyEvent;
    static const CORE::CEvent BlobStartedEvent;
    static const CORE::CEvent BlobProgressEvent;
    static const CORE::CEvent BlobVerifiedEvent;
    static const CORE::CEvent BlobFailedEvent;
    static const CORE::CEvent SourceDemotedEvent;
    static const CORE::CEvent PackDeltaPlannedEvent;    /**< a pack is to be made from a chain of deltas */
    static const CORE::CEvent PackDeltaAppliedEvent;    /**< the chain made the pack, verified */
    static const CORE::CEvent PackDeltaFellBackEvent;   /**< the chain failed, or none was used: the base is fetched; the detail says why */
    static const CORE::CEvent ApplyStartedEvent;
    static const CORE::CEvent FileReplacedEvent;
    static const CORE::CEvent FileReplacementFailedEvent;
    static const CORE::CEvent ApplyCompletedEvent;
    static const CORE::CEvent RolledBackEvent;
    static const CORE::CEvent UpdateStartedEvent;
    static const CORE::CEvent UpdateProgressEvent;
    static const CORE::CEvent UpdateCompletedEvent;
    static const CORE::CEvent UpdateFailedEvent;
    static const CORE::CEvent UpdateCancelledEvent;

    static void RegisterEvents( void );

    /** What a job is */
    enum TJobKind
    {
        JOB_NONE = 0        ,
        JOB_CHECK           ,   /**< is there a newer release */
        JOB_PLAN            ,   /**< check, scan, plan */
        JOB_PREPARE         ,   /**< check, scan, plan, transfer into the stage: the target keeps running */
        JOB_APPLY           ,   /**< the prepared release: stop, apply, start, health, commit or roll back */
        JOB_COMMIT          ,   /**< the caller's decision on an apply that awaits one: keep it */
        JOB_ROLLBACK        ,   /**< the caller's decision on an apply that awaits one: undo it */
        JOB_UPDATE          ,   /**< every phase in order */
        JOB_VERIFY          ,   /**< rehash the install against the installed release */
        JOB_REPAIR          ,   /**< verify, then bring back what differs */
        JOB_RECOVER             /**< finish or undo what an interrupted apply left */
    };

    /** Where a job is */
    enum TPhase
    {
        PHASE_IDLE = 0      ,
        PHASE_RECOVER       ,
        PHASE_CHECK         ,
        PHASE_SCAN          ,
        PHASE_PLAN          ,
        PHASE_TRANSFER      ,
        PHASE_APPLY         ,
        PHASE_HEALTH        ,
        PHASE_COMMIT        ,
        PHASE_DONE
    };

    /** How a job ended */
    enum TOutcome
    {
        OUTCOME_NONE = 0                    ,
        OUTCOME_UP_TO_DATE                  ,   /**< the sources hold what is installed */
        OUTCOME_UPDATE_AVAILABLE            ,   /**< the sources hold a newer release */
        OUTCOME_SEQUENCE_KNOWN_BAD          ,   /**< the newer release is one whose apply was rolled back here: not tried again */
        OUTCOME_SOURCE_BEHIND               ,   /**< the sources hold an older release than is installed: nothing to do */
        OUTCOME_PLANNED                     ,
        OUTCOME_PREPARED                    ,   /**< the release is in the stage, verified */
        OUTCOME_AWAITING_DECISION           ,   /**< the release is applied, the caller decides with Commit() or Rollback() */
        OUTCOME_COMMITTED                   ,   /**< the release is installed */
        OUTCOME_ROLLED_BACK                 ,   /**< the install is as it was before the apply */
        OUTCOME_VERIFIED_INTACT             ,
        OUTCOME_VERIFIED_DAMAGED            ,
        OUTCOME_REPAIRED                    ,
        OUTCOME_NOTHING_TO_RECOVER          ,
        OUTCOME_RECOVERED_DISCARDED_STAGE   ,
        OUTCOME_RECOVERED_ROLLED_BACK       ,
        OUTCOME_RECOVERED_COMMITTED         ,
        OUTCOME_FAILED                      ,
        OUTCOME_CANCELLED
    };

    struct GUCEF_PATCHER_EXPORT_CPP SJobData
    {
        UInt64 jobId;
        TJobKind kind;
        TPhase phase;                       /**< where the job was when it ended, for the terminal events */
        TOutcome outcome;
        CORE::CString product;
        CORE::CString channel;
        UInt64 installedSequence;           /**< before the job */
        UInt64 targetSequence;              /**< of the release the job worked on, 0 for none */
        CORE::CString error;

        SJobData( void );
    };
    typedef CORE::CTCloneableObj< SJobData > TJobData;

    struct GUCEF_PATCHER_EXPORT_CPP SProgressData
    {
        UInt64 jobId;
        TJobKind kind;
        TPhase phase;
        UInt64 bytesDone;                   /**< of the phase: hashed while scanning, staged while transferring */
        UInt64 bytesTotal;
        Float64 bytesPerSecond;
        Int64 etaMs;                        /**< -1 when it cannot be told */
        UInt32 filesDone;
        UInt32 filesTotal;
        bool running;

        SProgressData( void );
    };
    typedef CORE::CTCloneableObj< SProgressData > TProgressData;

    struct GUCEF_PATCHER_EXPORT_CPP SCheckData
    {
        UInt64 jobId;
        TOutcome verdict;                   /**< CheckCompleted: up to date, update available, known bad or source behind */
        CORE::CString product;
        CORE::CString channel;
        UInt64 installedSequence;
        UInt64 availableSequence;
        CORE::CString availableVersion;
        CORE::CString source;               /**< the prefix the release was read from */
        CORE::CString error;                /**< CheckFailed */

        SCheckData( void );
    };
    typedef CORE::CTCloneableObj< SCheckData > TCheckData;

    struct GUCEF_PATCHER_EXPORT_CPP SFileData
    {
        UInt64 jobId;
        CORE::CString path;
        CORE::CString source;
        UInt64 bytesDone;
        UInt64 bytesTotal;
        CORE::CString expectedSha256;
        CORE::CString actualSha256;         /**< empty when unknown */
        CORE::CString detail;

        SFileData( void );
    };
    typedef CORE::CTCloneableObj< SFileData > TFileData;

    struct GUCEF_PATCHER_EXPORT_CPP SPlanData
    {
        UInt64 jobId;
        UInt64 targetSequence;
        CReleasePlanner::STotals totals;
        UInt32 conflictCount;
        UInt32 noticeCount;

        SPlanData( void );
    };
    typedef CORE::CTCloneableObj< SPlanData > TPlanData;

    struct GUCEF_PATCHER_EXPORT_CPP SPackDeltaData
    {
        UInt64 jobId;
        CORE::CString component;
        CORE::CString target;
        CORE::CString kind;
        CORE::CString installedVersion;     /**< empty when not known */
        CORE::CString targetVersion;
        UInt32 links;                       /**< the length of the chain that was decided on */
        UInt64 chainBytes;
        UInt64 baseBytes;
        UInt64 savedBytes;                  /**< PackDeltaApplied: what the chain saved against the base */
        CORE::CString detail;               /**< PackDeltaFellBack: why */
        SPackDeltaData( void );
    };
    typedef CORE::CTCloneableObj< SPackDeltaData > TPackDeltaData;

    struct GUCEF_PATCHER_EXPORT_CPP SApplyData
    {
        UInt64 jobId;
        UInt64 previousSequence;
        UInt64 targetSequence;
        UInt32 actionCount;
        CORE::CString detail;               /**< RolledBack: why */

        SApplyData( void );
    };
    typedef CORE::CTCloneableObj< SApplyData > TApplyData;

    static const char* JobKindToString( TJobKind kind );
    static const char* PhaseToString( TPhase phase );
    static const char* OutcomeToString( TOutcome outcome );

    protected:

    CProductUpdaterEvents( void );
    virtual ~CProductUpdaterEvents();
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace PATCHER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_PATCHER_CPRODUCTUPDATEREVENTS_H ? */
