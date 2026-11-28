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

#ifndef GUCEF_PRODMAN_CUPDATETARGET_H
#define GUCEF_PRODMAN_CUPDATETARGET_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_MT_CMUTEX_H
#include "gucefMT_CMutex.h"
#define GUCEF_MT_CMUTEX_H
#endif /* GUCEF_MT_CMUTEX_H ? */

#ifndef GUCEF_CORE_CTSGNOTIFIER_H
#include "CTSGNotifier.h"
#define GUCEF_CORE_CTSGNOTIFIER_H
#endif /* GUCEF_CORE_CTSGNOTIFIER_H ? */

#ifndef GUCEF_CORE_CTCLONEABLEOBJ_H
#include "CTCloneableObj.h"
#define GUCEF_CORE_CTCLONEABLEOBJ_H
#endif /* GUCEF_CORE_CTCLONEABLEOBJ_H ? */

#ifndef GUCEF_CORE_CFUTURERESULT_H
#include "gucefCORE_CFutureResult.h"
#define GUCEF_CORE_CFUTURERESULT_H
#endif /* GUCEF_CORE_CFUTURERESULT_H ? */

#ifndef GUCEF_PATCHER_CPRODUCTUPDATER_H
#include "gucefPATCHER_CProductUpdater.h"
#define GUCEF_PATCHER_CPRODUCTUPDATER_H
#endif /* GUCEF_PATCHER_CPRODUCTUPDATER_H ? */

#ifndef GUCEF_PRODMAN_CSERVICETARGETCONTROL_H
#include "gucefPRODMAN_CServiceTargetControl.h"
#define GUCEF_PRODMAN_CSERVICETARGETCONTROL_H
#endif /* GUCEF_PRODMAN_CSERVICETARGETCONTROL_H ? */

#ifndef GUCEF_PRODMAN_IUPDATEHEALTHPROBEFACTORY_H
#include "gucefPRODMAN_IUpdateHealthProbeFactory.h"
#define GUCEF_PRODMAN_IUPDATEHEALTHPROBEFACTORY_H
#endif /* GUCEF_PRODMAN_IUPDATEHEALTHPROBEFACTORY_H ? */

#ifndef GUCEF_PRODMAN_CINSTALLUPDATELOCK_H
#include "gucefPRODMAN_CInstallUpdateLock.h"
#define GUCEF_PRODMAN_CINSTALLUPDATELOCK_H
#endif /* GUCEF_PRODMAN_CINSTALLUPDATELOCK_H ? */

#ifndef GUCEF_PRODMAN_CSELFUPDATEHELPER_H
#include "gucefPRODMAN_CSelfUpdateHelper.h"
#define GUCEF_PRODMAN_CSELFUPDATEHELPER_H
#endif /* GUCEF_PRODMAN_CSELFUPDATEHELPER_H ? */

#ifndef GUCEF_PRODMAN_CFLEETNODETARGET_H
#include "gucefPRODMAN_CFleetNodeTarget.h"
#define GUCEF_PRODMAN_CFLEETNODETARGET_H
#endif /* GUCEF_PRODMAN_CFLEETNODETARGET_H ? */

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
 *  One managed install (GUPPatchingService design sections 4 and 5, gucefPRODMAN design 3.3): the engine
 *  (PATCHER::CProductUpdater) made from the settings, the control of what runs from it (CServiceTargetControl), the
 *  health probe of the settings, and the state of the install as the coordinator and the fleet report it.
 *
 *  States: NOT_INSTALLED, UPDATE_AVAILABLE (a check found a newer release), PREPARING (the release is fetched and
 *  staged while the target keeps running), PREPARED (staged and verified), APPLYING (stop, switch, start), VERIFYING
 *  (the health gate of the applied release), READY (installed, nothing newer known), FAILED (the install needs
 *  attention: its state cannot be read, or an interrupted apply is left), UNAVAILABLE (no source holds a sound
 *  release). A job that fails for a reason that may pass (a source, a stop that timed out) leaves the state of the
 *  install with the reason as the last error: an apply that was rolled back ends READY on the old release, with the
 *  sequence recorded bad by the engine when the release was not healthy.
 *
 *  The apply stops the targets that depend on this one first, in the order the coordinator gives (SetDependents()),
 *  then this target, switches, starts this target and then the dependents in the reverse order. It does so as the
 *  control the engine calls (PATCHER::IUpdateTargetControl), so a rollback by the engine stops and starts them in the
 *  same order. A dependent that does not stop makes the stop fail, the dependents stopped so far are started again
 *  and nothing is switched; a dependent that does not start after the switch makes the start fail, which the engine
 *  treats as an unhealthy release and rolls back. Which targets may apply at the same time is the coordinator's job.
 *
 *  Others may change the same install (the install script of a package): an apply and a recovery of an interrupted
 *  apply take the advisory lock of the install (installLockPath, CInstallUpdateLock) for their whole length and are
 *  not started while another holds it (IsApplyHeldBackByLock(); the coordinator tries again, see SetApplyLockWaitMs()).
 *  The install of others is the baseline of the engine (external in the status): see PATCHER::CExternalInstall.
 *  A target with selfUpdate is the update service itself: its apply is handed to a helper process (SetSelfUpdateLauncher()).
 *
 *  A job carries a tag of the caller (the fleet puts the order id there); every job ends in one JobEndedEvent with an
 *  SJobEnd, which is also kept as the latest (GetLastJobEnd()).
 *
 *  Threading: the operations (the jobs, Update(), Recover(), SetDependents()) are for the owner's thread, Update() on
 *  its pulse; the jobs run on the engine's pools. GetStatus(), IsBusy(), GetLastJobEnd(), GetFleetTarget() and
 *  RequestCancellation() are safe from any thread. Events are mailed to the pulse generator given, so observers run
 *  on the owner's pulse. The service control and the probe factory are not owned and outlive the object.
 */
class GUCEF_PRODMAN_PUBLIC_CPP CUpdateTarget : public CORE::CTSGNotifier                 ,
                                               private PATCHER::IUpdateTargetControl
{
    public:

    static const CORE::CEvent StateChangedEvent;    /**< TStatusData: the state or the progress changed */
    static const CORE::CEvent JobEndedEvent;        /**< TJobEndData: a job ended, once per job */
    static const UInt64 DefaultSelfUpdateHandOverTimeoutMs = 900000;
    static const UInt32 MaxReportedDamagedFiles = 64;   /**< the most paths of damaged files a job end names; the count is complete */

    static void RegisterEvents( void );

    enum EState
    {
        TARGETSTATE_NOT_INSTALLED = 0   ,
        TARGETSTATE_UPDATE_AVAILABLE    ,
        TARGETSTATE_PREPARING           ,
        TARGETSTATE_PREPARED            ,
        TARGETSTATE_APPLYING            ,
        TARGETSTATE_VERIFYING           ,
        TARGETSTATE_READY               ,
        TARGETSTATE_FAILED              ,
        TARGETSTATE_UNAVAILABLE
    };
    typedef enum EState TState;

    enum EJob
    {
        TARGETJOB_NONE = 0      ,
        TARGETJOB_CHECK         ,
        TARGETJOB_PREPARE       ,
        TARGETJOB_APPLY         ,
        TARGETJOB_RECOVER       ,
        TARGETJOB_VERIFY        ,
        TARGETJOB_REPAIR
    };
    typedef enum EJob TJob;

    /**
     *  What the delivery of packs by deltas did (notes of the delta packs, section 12.9): in a status since the target was
     *  made, in a job end for that job. The policy is the child "packDelta" of the "engine" settings of the target
     */
    struct GUCEF_PRODMAN_PUBLIC_CPP SPackDeltaSummary
    {
        bool enabled;                           /**< the policy of the target uses deltas */
        UInt32 packsApplied;                    /**< packs made from a chain of deltas */
        UInt32 packsFellBack;                   /**< packs that a chain was decided on or that had no chain, and that were fetched whole */
        UInt64 bytesSaved;                      /**< what the chains saved against the bases */
        UInt32 packsMaintained;                 /**< packs that the strategy maintained after an update (a compaction) */
        CORE::CString lastFallbackDetail;       /**< why the latest pack was fetched whole */
        SPackDeltaSummary( void );
    };

    /** What the target is, for reports and the GUI */
    struct GUCEF_PRODMAN_PUBLIC_CPP SStatus
    {
        CORE::CString id;
        CORE::CString product;
        CORE::CString channel;
        TState state;
        bool busy;                              /**< a job runs */
        TJob job;                               /**< the job that runs, NONE when idle */
        CORE::CString jobTag;
        PATCHER::CProductUpdaterEvents::TPhase phase;
        UInt64 installedSequence;               /**< 0 when nothing is installed, or the install is one of others (external) */
        CORE::CString installedVersion;
        CORE::CString installedManifestSha256;  /**< of the manifest of the installed release; empty when nothing is installed or the install is one of others */
        bool external;                          /**< the install is one the engine did not make (a package): it is the baseline, nothing of it is deleted */
        bool handedOver;                        /**< the apply was handed to the helper of a self update: this process ends when the helper stops it */
        UInt64 preparedSequence;                /**< of the release staged by this object, 0 for none */
        UInt64 availableSequence;               /**< of the release the latest check or prepare found, 0 when unknown */
        CORE::CString availableVersion;
        CORE::CString lastError;                /**< of the latest job that failed; empty after one that succeeded */
        UInt64 bytesDone;                       /**< of the transfer of the running or latest prepare */
        UInt64 bytesTotal;
        UInt64 jobsEnded;
        TFleetForcePushPolicy forcePush;
        SPackDeltaSummary packDeltas;           /**< since the target was made */

        SStatus( void );
    };
    typedef CORE::CTCloneableObj< SStatus > TStatusData;

    /** How a job ended */
    struct GUCEF_PRODMAN_PUBLIC_CPP SJobEnd
    {
        UInt64 serial;                          /**< given by the coordinator's journal; 0 on the target itself */
        CORE::CString targetId;
        TJob job;
        CORE::CString tag;
        bool success;
        bool cancelled;
        PATCHER::CProductUpdaterEvents::TOutcome outcome;
        PATCHER::CProductUpdaterEvents::TPhase phase;
        CORE::CString error;
        UInt64 targetSequence;                  /**< of the release the job worked on, 0 for none */
        CORE::CString targetVersion;
        CORE::CString manifestSha256;           /**< a prepare that staged a release: the SHA-256 of the manifest bytes it verified */
        UInt64 installedSequence;               /**< after the job */
        TState state;                           /**< after the job */
        UInt32 damagedFileCount;                /**< verify and repair: the files that differed from the installed release; with outcome VERIFIED_DAMAGED the verify found them, with REPAIRED the repair restored them */
        CORE::CString::StringVector damagedFiles;   /**< the paths of the first MaxReportedDamagedFiles of them */
        SPackDeltaSummary packDeltas;           /**< what the job did for the packs of the release */

        SJobEnd( void );
    };
    typedef CORE::CTCloneableObj< SJobEnd > TJobEndData;
    typedef GUCEF::vector< SJobEnd > TJobEndVector;
    typedef GUCEF::vector< CUpdateTarget* > TUpdateTargetPtrVector;

    /**
     *  @param settings         the target; valid (CUpdateTargetSettings::IsValid())
     *  @param serviceControl   for a SERVICE target; may be GUCEF_NULL for the other kinds
     *  @param probeFactory     for a health type EXTERNAL; may be GUCEF_NULL for the others
     *  @param pulseGenerator   where the events of this object and of its engine are delivered
     */
    CUpdateTarget( const CUpdateTargetSettings& settings      ,
                   CORE::CIServiceControl* serviceControl     ,
                   IUpdateHealthProbeFactory* probeFactory    ,
                   CORE::PulseGeneratorPtr pulseGenerator     );

    /** Cancels a running job and waits for it */
    virtual ~CUpdateTarget();

    const CUpdateTargetSettings& GetSettings( void ) const;

    const CORE::CString& GetId( void ) const;

    /** Is there a newer release: the state becomes UPDATE_AVAILABLE, READY or UNAVAILABLE. False when a job runs */
    bool CheckAsync( const CORE::CString& tag = CORE::CString::Empty, CORE::CString* reason = GUCEF_NULL );

    /** Check, fetch, verify and stage the release of the sources while the target keeps running. False when a job runs */
    bool PrepareAsync( const CORE::CString& tag = CORE::CString::Empty, CORE::CString* reason = GUCEF_NULL );

    /**
     *  Stop the dependents and the target, switch to the prepared release (prepared now when this object did not
     *  prepare one), start, health gate, commit or roll back. False when a job runs or no health probe can be made
     */
    bool ApplyAsync( const CORE::CString& tag = CORE::CString::Empty, CORE::CString* reason = GUCEF_NULL );

    /**
     *  Prepare, then apply when IsApplyAllowedNow() says so: Update() starts the apply once the release is prepared
     *  and the policy and the maintenance window allow it. With SetAutoApply( false ) (the coordinator) the apply
     *  waits for StartPendingApply() instead
     */
    bool UpdateAsync( const CORE::CString& tag = CORE::CString::Empty, CORE::CString* reason = GUCEF_NULL );

    /**
     *  Rehashes the install against the release it holds and reports the files that differ (the job end has them, the
     *  outcome is VERIFIED_INTACT or VERIFIED_DAMAGED). The target keeps running and nothing is changed. False when a job runs
     */
    bool VerifyAsync( const CORE::CString& tag = CORE::CString::Empty, CORE::CString* reason = GUCEF_NULL );

    /**
     *  Verify, then restore what differs from the sources, without a health gate: the target and its dependents stop
     *  before the files change and start again after (the control of this target), and the install lock is held as for an
     *  apply. The outcome is VERIFIED_INTACT when nothing differed, else REPAIRED. A target that is the update service
     *  itself (selfUpdate) is not repaired while it runs: false with the reason. False when a job runs
     */
    bool RepairAsync( const CORE::CString& tag = CORE::CString::Empty, CORE::CString* reason = GUCEF_NULL );

    /** Whether UpdateAsync() prepared a release whose apply has not started yet */
    bool IsApplyPending( void ) const;

    /** Starts the pending apply of UpdateAsync(); false when there is none or a job runs */
    bool StartPendingApply( CORE::CString* reason = GUCEF_NULL );

    /** Forgets the pending apply of UpdateAsync() */
    void ClearPendingApply( void );

    /** Whether Update() starts the pending apply by itself; true by default */
    void SetAutoApply( bool autoApply );

    /**
     *  Finishes or undoes what an interrupted apply left (the engine's journal), on the calling thread, as a start
     *  does before anything else. The health gate decides an apply that awaited a decision; the target is started
     *  for it. A recovery that rolled back, finished or discarded an apply starts the target and its dependents
     *  (the interrupted apply had stopped them). False when a job runs or the recovery failed
     */
    bool Recover( CORE::CString* reason = GUCEF_NULL );

    /**
     *  The helper that applies the update of a target of the kind selfUpdate (not owned; it outlives the object). Without
     *  one such a target refuses to apply. With one, the apply is handed to the helper (CSelfUpdateHelper): the job ends
     *  at once with the target in the state APPLYING until the helper stops this process, or until the hand over timeout
     *  passes without it (the helper did not come: the state is read again)
     */
    void SetSelfUpdateLauncher( ISelfUpdateLauncher* launcher );

    /** How long a hand over to the helper may go without the helper stopping this process; DefaultSelfUpdateHandOverTimeoutMs by default */
    void SetSelfUpdateHandOverTimeoutMs( UInt64 timeoutMs );

    /**
     *  The strategies that deliver packs by deltas (not owned; it outlives the object), given to the engine of the target.
     *  Without one, or with the policy of the target off, every pack is fetched whole
     */
    void SetContentUpdateRegistry( const PATCHER::CContentUpdateRegistry* registry );

    /** Asks the running job to stop: a prepare is cancelled; an apply is rolled back unless the health gate decided */
    void RequestCancellation( void );

    /** Waits for the running job to end, up to the time given (milliseconds, -1 for no limit); true when no job runs */
    bool AwaitJob( Int32 timeoutMs );

    /**
     *  On the owner's pulse: follows the running job (state, progress) and ends it when it is done; starts the pending
     *  apply when auto apply is on and it is allowed
     */
    void Update( UInt64 nowUtcMs );

    /** The policy is AUTOMATIC and the time is inside the maintenance window (UTC; a window may wrap over midnight) */
    bool IsApplyAllowedNow( UInt64 nowUtcMs ) const;

    /** Whether the latest start of an apply was refused because another updater (an install script) holds the lock of the install */
    bool IsApplyHeldBackByLock( void ) const;

    /** Whether a job runs */
    bool IsBusy( void ) const;

    SStatus GetStatus( void ) const;

    TState GetState( void ) const;

    /** The latest job end; false when no job ended yet */
    bool GetLastJobEnd( SJobEnd& jobEnd ) const;

    /** What the node announces of this target to a fleet hub */
    CFleetNodeTarget GetFleetTarget( void ) const;

    /** The targets that depend on this one, directly or not, in the order they stop; only while no job runs */
    void SetDependents( const TUpdateTargetPtrVector& dependentsInStopOrder );

    const TUpdateTargetPtrVector& GetDependents( void ) const;

    /** The engine, for its events and its diagnostics; its settings and controls are this object's */
    PATCHER::CProductUpdater& GetUpdater( void );

    /** What stops and starts this target alone */
    CServiceTargetControl& GetControl( void );

    /** Reads the install state again, for a target whose install was changed by others; only while no job runs */
    void Refresh( void );

    static const char* StateToString( TState state );

    static const char* JobToString( TJob job );

    virtual const CORE::CString& GetClassTypeName( void ) const GUCEF_VIRTUAL_OVERRIDE;

    private:

    bool StartJob( TJob job, const CORE::CString& tag, CORE::CString* reason );
    bool StartSelfUpdate( const CORE::CString& tag, CORE::CString* reason );
    bool TakeInstallLock( CORE::CString* reason );
    void ReleaseInstallLock( void );
    bool BuildHealthProbe( UInt64 nowUtcMs, CORE::CString& error );
    void ReleaseHealthProbe( void );
    void FinishJob( const PATCHER::CProductUpdater::SJobResult& result );
    void RefreshBaseState( const PATCHER::CProductUpdater::SJobResult* result );
    void RaiseStateChanged( void );

    virtual bool StopTarget( CORE::CString& reason ) GUCEF_VIRTUAL_OVERRIDE;
    virtual bool StartTarget( CORE::CString& reason ) GUCEF_VIRTUAL_OVERRIDE;

    CUpdateTarget( const CUpdateTarget& src );              /**< not implemented */
    CUpdateTarget& operator=( const CUpdateTarget& src );   /**< not implemented */

    CUpdateTargetSettings m_settings;
    CServiceTargetControl m_control;
    IUpdateHealthProbeFactory* m_probeFactory;
    PATCHER::IUpdateHealthProbe* m_probe;
    bool m_probeFromFactory;
    TUpdateTargetPtrVector m_dependents;
    CORE::CFutureResult m_future;
    bool m_hasJob;
    TJob m_job;
    CORE::CString m_jobTag;
    bool m_applyPending;
    CORE::CString m_applyPendingTag;
    bool m_autoApply;
    SStatus m_status;
    bool m_hasJobEnd;
    SJobEnd m_lastJobEnd;
    CInstallUpdateLock m_installLock;
    bool m_lockBusyLogged;
    bool m_lockBusy;
    ISelfUpdateLauncher* m_selfUpdateLauncher;
    bool m_handedOver;
    UInt64 m_handedOverMs;
    UInt64 m_handOverTimeoutMs;
    PATCHER::CProductUpdater m_updater;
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

#endif /* GUCEF_PRODMAN_CUPDATETARGET_H ? */
