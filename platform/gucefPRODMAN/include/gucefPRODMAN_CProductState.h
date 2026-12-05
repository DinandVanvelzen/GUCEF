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

#ifndef GUCEF_PRODMAN_CPRODUCTSTATE_H
#define GUCEF_PRODMAN_CPRODUCTSTATE_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_PRODMAN_CUPDATECOORDINATOR_H
#include "gucefPRODMAN_CUpdateCoordinator.h"
#define GUCEF_PRODMAN_CUPDATECOORDINATOR_H
#endif /* GUCEF_PRODMAN_CUPDATECOORDINATOR_H ? */

#ifndef GUCEF_PRODMAN_CINSTALLEDPRODUCTS_H
#include "gucefPRODMAN_CInstalledProducts.h"
#define GUCEF_PRODMAN_CINSTALLEDPRODUCTS_H
#endif /* GUCEF_PRODMAN_CINSTALLEDPRODUCTS_H ? */

#ifndef GUCEF_PRODMAN_CPRODUCTSTATUS_H
#include "gucefPRODMAN_CProductStatus.h"
#define GUCEF_PRODMAN_CPRODUCTSTATUS_H
#endif /* GUCEF_PRODMAN_CPRODUCTSTATUS_H ? */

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
 *  The state machine of one product (gucefPRODMAN design section 3.3): it combines what the installed registry
 *  (CInstalledProducts) knows, the state of the product's update target in the coordinator (CUpdateTarget, through
 *  CUpdateCoordinator) and the facts the product manager gives it (is the product running, may the player have it, is
 *  its parent installed, does the machine meet its requirements) into one CProductStatus: the state, the progress with
 *  rate and time left, the last error and the actions that make sense.
 *
 *  Transitions follow the engine and the process: a request that waits is QUEUED; a prepare is VERIFYING while it
 *  checks, scans and plans and DOWNLOADING while it transfers; an apply is APPLYING and, at its health gate, VERIFYING;
 *  a repair is REPAIRING; an installed product at rest is READY, or UPDATE_AVAILABLE when a check found a newer
 *  release (or one is staged and waits for the product to stop), and RUNNING while its process runs.
 *
 *  Failures heal by themselves, as a service must. A job that failed for a reason that may pass (no source reachable,
 *  a transfer that broke, a stop that timed out) leaves the product UNAVAILABLE with the state it was in as the last known
 *  state; the job is tried again after a delay that doubles from the retry minimum to the retry maximum, until it works,
 *  nobody has to press anything. A condition that does not pass makes the product FAILED and nothing is retried: a
 *  signature that does not verify, a platform or a version the product does not run on, a disk that is full, a release
 *  that conflicts with a protected component. FAILED ends with RETRY, or REPAIR for an install that is there. An apply that
 *  was rolled back because the release was not healthy leaves the product READY on the old release with the reason as
 *  the last error: the engine does not try that release again.
 *
 *  A pause is a cancellation that is remembered (the registry keeps it, so it survives a restart), a resume takes the
 *  work up again. Updates are applied only while the product does not run: a staged update waits and is applied when the
 *  process ends.
 *
 *  All requests of the machine carry the tag "prodman", so a pause drops exactly the work of this layer.
 *
 *  Threading: for the owner's thread, the one that pumps CProductManager::Update(). No locks.
 */
class GUCEF_PRODMAN_PUBLIC_CPP CProductState
{
    public:

    static const CORE::CString RequestTag;                  /**< "prodman": the tag of every request this layer makes */
    static const UInt64 DefaultRetryMinimumMs = 2000;
    static const UInt64 DefaultRetryMaximumMs = 300000;
    static const UInt64 DefaultLaunchGraceMs = 10000;       /**< a product that was just started counts as running for this long without a process being seen */
    static const UInt64 RateSampleMs = 250;

    CProductState( const CORE::CString& productId, CUpdateCoordinator& coordinator, CInstalledProducts& installed );

    ~CProductState();

    const CORE::CString& GetProductId( void ) const;

    /** What the product is, for the display texts and the launch check */
    void SetDefinition( const CProductDefinition& product );

    /** Whether a process of the product's family runs now */
    void SetProcessRunning( bool running );

    /** The right of the player to the product, and for a purchasable one the price text of the store; `canBuy` when a store integration can sell it */
    void SetEntitlement( CIEntitlementProvider::TEntitlementState entitlement, const CORE::CString& priceText, bool canBuy );

    /** Whether the parent product of a child is installed; a product that has no parent is always ready */
    void SetParentReady( bool parentReady );

    /** Why the machine or the programs do not meet the requirements of the product; empty when they do. Makes the state FAILED */
    void SetRequirementsError( const CORE::CString& error );

    /** Whether the product can be started: installed and a launch plan on it or an ancestor */
    void SetLaunchable( bool launchable );

    void SetRetryBackoff( UInt64 minimumMs, UInt64 maximumMs );

    /** The product was started now: it counts as running until a process is seen, or the grace period is over */
    void NoteLaunched( UInt64 nowMonotonicMs );

    /** Starts the install or the update of the product: prepare, then apply as soon as the product does not run. False with the reason when no target is there, the entitlement or the parent forbids it, or the state does not allow it */
    bool RequestInstall( UInt64 nowMonotonicMs, CORE::CString* reason );

    /** The same for an installed product, with the check that finds the release first */
    bool RequestUpdate( UInt64 nowMonotonicMs, CORE::CString* reason );

    /** Drops the work: queued requests and a running prepare or repair; an apply under way is not stopped. The pause is remembered */
    bool RequestPause( CORE::CString* reason );

    /** Takes the work up again after a pause */
    bool RequestResume( UInt64 nowMonotonicMs, CORE::CString* reason );

    /** Tries again after a failure or while a source is unreachable, now */
    bool RequestRetry( UInt64 nowMonotonicMs, CORE::CString* reason );

    /** Verifies the install and restores what differs */
    bool RequestRepair( CORE::CString* reason );

    /** A check against the sources; true when it was queued (nothing is queued while the product is busy, has a request waiting, is paused or failed) */
    bool RequestCheck( UInt64 nowMonotonicMs );

    /** A staged or available update is prepared now, and applied when the product stops: what the update policy "automatic" does after a check found one */
    bool RequestAutomaticUpdate( UInt64 nowMonotonicMs );

    /** A prepare only, what the policy "download-only" does */
    bool RequestPrepareOnly( void );

    /** The pump: follows the target, ends jobs, retries what failed. True when the status changed */
    bool Update( UInt64 nowMonotonicMs, UInt64 nowUtcMs );

    /** The status as of the latest Update() */
    const CProductStatus& GetStatus( void ) const;

    /** Whether the state is one of an update that is staged and waits for the product to stop */
    bool IsApplyWaiting( void ) const;

    /** The product was started and a process of it has been seen and is gone: the launch grace period is over */
    void ClearLaunched( void );

    /** Whether an install or update was asked for (by the player or by the policy) that is not finished yet */
    bool WantsUpdate( void ) const;

    /** Whether the work is only to prepare the release (the policy "download-only") */
    bool IsPrepareOnly( void ) const;

    /** Whether a failure that does not pass was found: the state is FAILED until RequestRetry() or RequestRepair() */
    bool IsPermanentlyFailed( void ) const;

    /** The monotonic time of the latest check that worked or was asked for, 0 for never: the interval of the periodic checks counts from it */
    UInt64 GetLastCheckMs( void ) const;

    /** Whether the reason is one of a condition that does not pass (see the class description) */
    static bool IsPermanentError( const CORE::CString& error );

    /** Whether the reason is the one of an apply that was rolled back because the release was not healthy */
    static bool IsRolledBackError( const CORE::CString& error );

    private:

    enum ERetryKind
    {
        RETRY_NONE = 0  ,
        RETRY_CHECK     ,
        RETRY_UPDATE    ,
        RETRY_APPLY     ,
        RETRY_VERIFY    ,
        RETRY_REPAIR
    };
    typedef enum ERetryKind TRetryKind;

    void OnJobEnded( const CUpdateTarget::SJobEnd& end, UInt64 nowMonotonicMs, UInt64 nowUtcMs );
    CProductStatus::TProductState ComputeState( const CInstalledProduct* record, bool hasTarget, const CUpdateTarget::SStatus& ts, bool pending, CProductStatus::TProductState& lastKnown ) const;
    void ComputeProgress( const CUpdateTarget::SStatus& ts, bool busy, UInt64 nowMonotonicMs );
    void ComputeActions( CProductStatus& status, bool installed ) const;
    void SyncRegistry( const CInstalledProduct* record, bool hasTarget, const CUpdateTarget::SStatus& ts, CProductStatus::TProductState state, UInt64 nowUtcMs );
    UInt64 BackoffMs( UInt32 retryCount ) const;
    bool IsPlaying( void ) const;

    bool IsInstalledEffective( const CInstalledProduct* record, const CUpdateTarget::SStatus* ts ) const;
    bool Refuse( CORE::CString* reason, const CORE::CString& text ) const;

    CProductState( const CProductState& src );                  /**< not implemented */
    CProductState& operator=( const CProductState& src );       /**< not implemented */

    CORE::CString m_productId;
    CUpdateCoordinator* m_coordinator;
    CInstalledProducts* m_installed;
    CProductDefinition m_definition;

    // the facts of the world
    bool m_processRunning;
    CIEntitlementProvider::TEntitlementState m_entitlement;
    CORE::CString m_priceText;
    bool m_canBuy;
    bool m_parentReady;
    CORE::CString m_requirementsError;
    bool m_launchable;
    UInt64 m_launchedAtMs;
    UInt64 m_nowMs;                 /**< the monotonic time of the latest Update() */

    // what the player and the policy want
    bool m_paused;
    bool m_wantsUpdate;             /**< prepare and apply: an install or update was asked for or policy decided */
    bool m_requestQueued;           /**< an install or update was queued and has not been seen to run and end yet: a second one is refused */
    bool m_prepareOnly;

    // failures
    bool m_permanent;
    CORE::CString m_lastError;
    UInt32 m_retryCount;
    UInt64 m_nextRetryMs;
    bool m_retryDue;
    TRetryKind m_retryKind;
    UInt64 m_retryMinimumMs;
    UInt64 m_retryMaximumMs;
    UInt64 m_seenJobEnds;
    UInt64 m_lastCheckMs;
    UInt64 m_lastCheckAttemptMs;

    // progress
    UInt64 m_lastBytes;
    UInt64 m_lastSampleMs;
    Float64 m_rate;
    bool m_sampling;

    bool m_applyWaiting;
    CProductStatus m_status;
    bool m_hasStatus;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace PRODMAN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_PRODMAN_CPRODUCTSTATE_H ? */
