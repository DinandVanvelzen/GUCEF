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

#ifndef GUCEF_PATCHER_CPRODUCTUPDATER_H
#define GUCEF_PATCHER_CPRODUCTUPDATER_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CTSGNOTIFIER_H
#include "CTSGNotifier.h"
#define GUCEF_CORE_CTSGNOTIFIER_H
#endif /* GUCEF_CORE_CTSGNOTIFIER_H ? */

#ifndef GUCEF_CORE_CFUTURERESULTGROUP_H
#include "gucefCORE_CFutureResultGroup.h"
#define GUCEF_CORE_CFUTURERESULTGROUP_H
#endif /* GUCEF_CORE_CFUTURERESULTGROUP_H ? */

#ifndef GUCEF_CORE_CIMONOTONICCLOCK_H
#include "gucefCORE_CIMonotonicClock.h"
#define GUCEF_CORE_CIMONOTONICCLOCK_H
#endif /* GUCEF_CORE_CIMONOTONICCLOCK_H ? */

#ifndef GUCEF_PATCHER_CPRODUCTUPDATERSETTINGS_H
#include "gucefPATCHER_CProductUpdaterSettings.h"
#define GUCEF_PATCHER_CPRODUCTUPDATERSETTINGS_H
#endif /* GUCEF_PATCHER_CPRODUCTUPDATERSETTINGS_H ? */

#ifndef GUCEF_PATCHER_CPRODUCTUPDATEREVENTS_H
#include "gucefPATCHER_CProductUpdaterEvents.h"
#define GUCEF_PATCHER_CPRODUCTUPDATEREVENTS_H
#endif /* GUCEF_PATCHER_CPRODUCTUPDATEREVENTS_H ? */

#ifndef GUCEF_PATCHER_CAPPLYTRANSACTION_H
#include "gucefPATCHER_CApplyTransaction.h"
#define GUCEF_PATCHER_CAPPLYTRANSACTION_H
#endif /* GUCEF_PATCHER_CAPPLYTRANSACTION_H ? */

#ifndef GUCEF_PATCHER_CHEALTHGATE_H
#include "gucefPATCHER_CHealthGate.h"
#define GUCEF_PATCHER_CHEALTHGATE_H
#endif /* GUCEF_PATCHER_CHEALTHGATE_H ? */

#ifndef GUCEF_PATCHER_IUPDATETARGETCONTROL_H
#include "gucefPATCHER_IUpdateTargetControl.h"
#define GUCEF_PATCHER_IUPDATETARGETCONTROL_H
#endif /* GUCEF_PATCHER_IUPDATETARGETCONTROL_H ? */

#ifndef GUCEF_PATCHER_CPACKDELTASTAGE_H
#include "gucefPATCHER_CPackDeltaStage.h"
#define GUCEF_PATCHER_CPACKDELTASTAGE_H
#endif /* GUCEF_PATCHER_CPACKDELTASTAGE_H ? */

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
 *  The update engine as one object (design section 11): it brings an install from what it is to a verified release
 *  read from release views (VFS path prefixes, see CTransferStage), through the VFS only.
 *
 *  The phases, each also on its own because a service stops its target between prepare and apply
 *  (GUPPatchingService design section 5):
 *  - Check: reads <source>/.release/manifest.json (and pointer.json when there is one) of the first source that has
 *    a sound one, and compares its sequence with the install state: up to date, newer, a sequence whose apply was
 *    rolled back here (not tried again until a higher one is published), or a source that is behind. The release
 *    view verified the signatures already; the engine checks only that the documents parse, validate and agree.
 *  - Plan: check, scan the install (CInstallScanner, stamps trusted), plan (CReleasePlanner).
 *  - Prepare: plan, then transfer into the stage (CTransferStage). The target keeps running. The manifest is kept as
 *    <root>/.patch/target-manifest.json so that a restart or a recovery knows the release.
 *  - Apply: the prepared release (prepared again when this object did not prepare it): stop the target
 *    (IUpdateTargetControl), CApplyTransaction Begin() and Apply(), start the target, then the health gate
 *    (IUpdateHealthProbe, CHealthGate, the timeouts of the settings) decides: keep commits the new install state;
 *    roll back stops the target, rolls back, starts the previous release and records the sequence as bad in the
 *    install state. Without a probe the apply is kept at once. With manualHealthDecision the job ends with the apply
 *    awaiting the caller's Commit() or Rollback().
 *  - Update: every phase in order.
 *  - Verify: rehashes the install against the installed release (the copy kept in .patch at the commit, or a source
 *    that holds that very release). Repair: verify, then transfer and apply only what differs, without health gate.
 *  - Recover: what a start calls: CApplyTransaction::Recover(); an apply that awaits a decision is decided by the
 *    health gate (the target is started for it), or left to the caller with manualHealthDecision.
 *  Prepare, Apply, Update and Repair refuse to start while a journal of an interrupted apply is there: Recover() first.
 *
 *  A side by side install that others made or changed (a package: a link "current" to a version directory) is adopted
 *  at the start of every job (CExternalInstall): it is the baseline, nothing of it is owned or deleted, and a release
 *  the install of others holds file for file is accepted as installed without an apply. The install is looked at once
 *  more right before the target is stopped: a change since the plan ends the apply with nothing changed.
 *
 *  Every operation has a sync form, which runs on the calling thread, and an async form, which runs the same job on
 *  a thread of the job pool and returns a CFutureResult; its result is GetLastResult() once the future is ready
 *  (the future also carries it as CTCloneableObj< SJobResult >). One job at a time: a call while a job runs is
 *  refused without events (a sync form gives false with that reason, an async form a future in
 *  TASKSTATUS_TASK_WITH_TYPE_EXISTS). Cancellation: RequestCancellation(), or RequestCancellation() on the future.
 *  It is honoured until the health gate decides: a cancelled apply is rolled back (not recorded as bad).
 *
 *  Events (CProductUpdaterEvents) are raised by the job on whatever thread it runs and are always mailed to the
 *  pulse generator of this notifier, so observers run on the owner's pulse, never on a thread of a pool. Every job
 *  raises UpdateStarted first and exactly one terminal event last.
 *
 *  Thread safety: the setters are for when no job runs. RequestCancellation(), Pause(), Resume(), IsBusy(),
 *  GetProgress(), GetLastResult() and GetSourceHealth() are safe from any thread. Neither form may be called from a
 *  thread of the CPU or I/O pools. Two updaters share nothing but the named thread pools; they must not work on one
 *  install at the same time. The destructor cancels a running async job and waits for it.
 */
class GUCEF_PATCHER_EXPORT_CPP CProductUpdater : public CORE::CTSGNotifier          ,
                                                 public CProductUpdaterEvents       ,
                                                 private IUpdateStageListener
{
    public:

    static const CORE::CString ReleaseDocumentDir;          /**< ".release": where a release view keeps its documents */
    static const CORE::CString ManifestFileName;            /**< "manifest.json" */
    static const CORE::CString PointerFileName;             /**< "pointer.json" */
    static const CORE::CString TargetManifestFileName;      /**< "target-manifest.json" in .patch: the release being applied */
    static const CORE::CString InstalledManifestFileName;   /**< "installed-manifest.json" in .patch: the release installed */

    typedef CProductUpdaterEvents::SProgressData SProgress;

    /** What a job did */
    struct GUCEF_PATCHER_EXPORT_CPP SJobResult
    {
        UInt64 jobId;
        TJobKind kind;
        bool success;
        bool cancelled;
        TOutcome outcome;
        TPhase phase;                           /**< where the job ended */
        CORE::CString error;
        CORE::CString product;
        CORE::CString channel;
        UInt64 installedSequence;               /**< when the job started */
        UInt64 targetSequence;                  /**< of the release the job worked on, 0 for none */
        CORE::CString targetVersion;
        CORE::CString source;                   /**< the prefix the release was read from */
        bool hasManifest;
        CReleaseManifest manifest;
        bool hasPlan;
        CReleasePlanner::SPlan plan;
        CInstallScanner::SProgress scan;
        CTransferStage::SProgress transfer;
        CORE::CString::StringVector damagedFiles;       /**< verify and repair: the paths that differ from the release */
        CPackDeltaStage::TPackResultVector packs;       /**< prepare, apply and update: what happened to each pack of the release that the plan fetches (notes of the delta packs, section 12.5) */
        UInt32 packsMaintained;                         /**< after a commit: the packs that the strategy had maintained */
        CApplyTransaction::TRecoverResult recoverResult;

        SJobResult( void );
    };
    typedef CORE::CTCloneableObj< SJobResult > TJobResultData;

    CProductUpdater( void );

    /** Events are delivered on the given pulse generator */
    explicit CProductUpdater( CORE::PulseGeneratorPtr pulseGenerator );

    virtual ~CProductUpdater();

    void SetSettings( const CProductUpdaterSettings& settings );

    CProductUpdaterSettings GetSettings( void ) const;

    /** How the target is stopped and started, not owned; GUCEF_NULL for the default that does nothing */
    void SetTargetControl( IUpdateTargetControl* targetControl );

    /** The health condition of an applied update, not owned; GUCEF_NULL keeps every apply at once */
    void SetHealthProbe( IUpdateHealthProbe* healthProbe );

    /** The clock of the health gate, not owned; GUCEF_NULL for the system clock */
    void SetHealthClock( const CORE::CIMonotonicClock* clock );

    /** A hook before every read from a source (CTransferStage::SetReadHook()), not owned */
    void SetReadHook( ITransferReadHook* readHook );

    /**
     *  The content update strategies by kind (notes of the delta packs, section 12.2), not owned; GUCEF_NULL, the
     *  default, delivers every pack as the whole file of its entry. With a registry and CProductUpdaterSettings::packDelta
     *  enabled, a pack that the plan fetches is made from a chain of deltas where the planner finds one cheaper than the
     *  base; every failure of a delta falls back to the base. A repair never uses deltas
     */
    void SetContentUpdateRegistry( const CContentUpdateRegistry* registry );

    bool Check( SJobResult& result );
    bool Plan( SJobResult& result );
    bool Prepare( SJobResult& result );
    bool Apply( SJobResult& result );
    bool Commit( SJobResult& result );
    bool Rollback( SJobResult& result );
    bool Update( SJobResult& result );
    bool Verify( SJobResult& result );
    bool Repair( SJobResult& result );
    bool Recover( SJobResult& result );

    CORE::CFutureResult CheckAsync( void );
    CORE::CFutureResult PlanAsync( void );
    CORE::CFutureResult PrepareAsync( void );
    CORE::CFutureResult ApplyAsync( void );
    CORE::CFutureResult CommitAsync( void );
    CORE::CFutureResult RollbackAsync( void );
    CORE::CFutureResult UpdateAsync( void );
    CORE::CFutureResult VerifyAsync( void );
    CORE::CFutureResult RepairAsync( void );
    CORE::CFutureResult RecoverAsync( void );

    /** Whether a job runs */
    bool IsBusy( void ) const;

    /** Asks the running job to stop; nothing when no job runs */
    void RequestCancellation( void );

    /** Stops the admission of new files to the transfer; the job goes on when Resume() is called */
    void Pause( void );

    void Resume( void );

    bool IsPaused( void ) const;

    /** The aggregate progress of the running job, or of the latest one */
    SProgress GetProgress( void ) const;

    SJobResult GetLastResult( void ) const;

    /** What the transfers so far learnt of the sources */
    CTransferStage::TSourceHealthVector GetSourceHealth( void ) const;

    /** Whether this object prepared a release that is not applied yet, and its sequence */
    bool HasPreparedRelease( UInt64* sequence = GUCEF_NULL ) const;

    /** Test hook: the apply transaction of the next applies stops as if the process died after this many changes; 0 is off */
    void SetTestApplyCrashAfterSteps( UInt32 steps );

    /** Test hook: a job cancels itself when it enters this phase; PHASE_IDLE is off */
    void SetTestCancelAtPhase( TPhase phase );

    virtual const CORE::CString& GetClassTypeName( void ) const GUCEF_VIRTUAL_OVERRIDE;

    private:

    enum THealthDecision
    {
        HEALTH_KEEP = 0     ,
        HEALTH_ROLLBACK     ,
        HEALTH_CANCELLED
    };

    /** What this object prepared and has not applied yet */
    struct SPrepared
    {
        bool valid;
        UInt64 installedSequence;
        CORE::CString externalFingerprint;      /**< of the install of others the plan was made over, empty for none */
        CReleaseManifest manifest;
        CORE::CDynamicBuffer manifestBytes;
        CORE::CString manifestSha256;
        CORE::CString source;
        CReleasePlanner::SPlan plan;

        SPrepared( void );
    };

    /** The state of the running job; only the thread of the job touches it */
    struct SJob
    {
        CProductUpdaterSettings settings;
        CORE::CString root;
        CORE::CString contentRoot;
        CInstallState state;
        bool hasManifest;
        CReleaseManifest manifest;
        CORE::CDynamicBuffer manifestBytes;
        CORE::CString manifestSha256;
        CORE::CString source;
        CReleasePlanner::TScanResultVector scan;
        CReleasePlanner::SPlan plan;
        SJobResult* result;

        SJob( void );
    };

    CProductUpdater( const CProductUpdater& src );              /**< not implemented */
    CProductUpdater& operator=( const CProductUpdater& src );   /**< not implemented */

    void Initialize( void );
    bool RunJob( TJobKind kind, SJobResult& result );
    CORE::CFutureResult RunJobAsync( TJobKind kind );
    bool RunQueuedJob( void );
    bool BeginJob( TJobKind kind );
    void ExecuteJob( TJobKind kind, SJobResult& result );
    bool DoJob( SJob& job );
    bool JobFail( SJob& job, const CORE::CString& error );
    bool IsCancelled( void );
    void SetPhase( TPhase phase );

    bool StepLoadState( SJob& job );
    bool StepReconcileExternal( SJob& job, CInstallStateStore& store );
    bool PlanIsAlreadyInstalled( const SJob& job ) const;
    bool StepRefuseUnfinishedApply( SJob& job );
    bool StepCheck( SJob& job, bool& newerAvailable );
    bool StepScanAndPlan( SJob& job, bool verifyMode );
    bool StepTransfer( SJob& job );
    bool StepPackDeltas( SJob& job );
    void StepRecoverPacks( SJob& job );
    void StepMaintainPacks( SJob& job );
    bool StepStoreTargetManifest( SJob& job );
    bool StepApply( SJob& job, bool withHealthGate );
    bool StepRecover( SJob& job, bool decide, bool keep );
    bool PrepareJob( SJob& job, bool& newerAvailable );
    bool LoadCurrentManifest( SJob& job );
    bool LoadTargetManifest( SJob& job, UInt64 sequence );
    bool CommitApplied( SJob& job, CApplyTransaction& transaction );
    bool RollbackApplied( SJob& job, CApplyTransaction& transaction, bool recordBad, const CORE::CString& why );
    THealthDecision RunHealthGate( SJob& job, CORE::CString& detail );
    CInstallState BuildCommittedState( const SJob& job ) const;
    bool StopTarget( SJob& job, CORE::CString& reason );
    bool StartTarget( SJob& job, CORE::CString& reason );
    void InvalidatePrepared( void );

    void RaiseJobEvent( const CORE::CEvent& eventId, const SJobResult& result );
    void RaiseFileEvent( const CORE::CEvent& eventId, const CORE::CString& path, const CORE::CString& source, UInt64 bytesDone, UInt64 bytesTotal,
                         const CORE::CString& expected, const CORE::CString& actual, const CORE::CString& detail );
    void RaiseApplyEvent( const CORE::CEvent& eventId, const SJob& job, UInt32 actionCount, const CORE::CString& detail );
    void UpdateProgress( bool force );
    void RaiseLocalFileEvents( const SJob& job );

    virtual void OnStageFileEvent( const SFileEvent& fileEvent ) GUCEF_VIRTUAL_OVERRIDE;
    virtual void OnStageProgress( void ) GUCEF_VIRTUAL_OVERRIDE;

    CProductUpdaterSettings m_settings;
    IUpdateTargetControl m_defaultTargetControl;
    IUpdateTargetControl* m_targetControl;
    IUpdateHealthProbe* m_healthProbe;
    const CORE::CIMonotonicClock* m_healthClock;
    ITransferReadHook* m_readHook;
    const CContentUpdateRegistry* m_contentRegistry;
    CORE::CString::StringSet m_excludedPackBlobs;
    CPackDeltaStage* m_activePackStage;
    UInt32 m_testCrashAfterSteps;
    TPhase m_testCancelAtPhase;
    CTransferStage::TSourceHealthVector m_sourceHealth;
    SPrepared m_prepared;
    SJobResult m_lastResult;
    bool m_busy;
    UInt64 m_nextJobId;
    UInt64 m_jobId;
    TJobKind m_jobKind;
    TJobKind m_asyncKind;
    TPhase m_phase;
    bool m_cancel;
    bool m_paused;
    CORE::CFutureResultSource m_jobSource;
    bool m_hasJobSource;
    CORE::CFutureResultGroup m_queuedJobs;
    CInstallScanner* m_activeScanner;
    CTransferStage* m_activeTransfer;
    SProgress m_progress;
    UInt64 m_lastProgressEventMs;
    mutable MT::CMutex m_lock;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace PATCHER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_PATCHER_CPRODUCTUPDATER_H ? */
