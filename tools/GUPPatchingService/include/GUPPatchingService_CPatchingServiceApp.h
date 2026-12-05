/*
 *  GUPPatchingService: headless updater of the products of a machine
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

#ifndef GUPPATCHINGSERVICE_CPATCHINGSERVICEAPP_H
#define GUPPATCHINGSERVICE_CPATCHINGSERVICEAPP_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_COBSERVINGNOTIFIER_H
#include "CObservingNotifier.h"
#define GUCEF_CORE_COBSERVINGNOTIFIER_H
#endif /* GUCEF_CORE_COBSERVINGNOTIFIER_H ? */

#ifndef GUCEF_CORE_CTEVENTHANDLERFUNCTOR_H
#include "gucefCORE_CTEventHandlerFunctor.h"
#define GUCEF_CORE_CTEVENTHANDLERFUNCTOR_H
#endif /* GUCEF_CORE_CTEVENTHANDLERFUNCTOR_H ? */

#ifndef GUCEF_CORE_CGLOBALLYCONFIGURABLE_H
#include "gucefCORE_CGloballyConfigurable.h"
#define GUCEF_CORE_CGLOBALLYCONFIGURABLE_H
#endif /* GUCEF_CORE_CGLOBALLYCONFIGURABLE_H ? */

#ifndef GUCEF_CORE_CEVENTAGGREGATETRIGGER_H
#include "gucefCORE_CEventAggregateTrigger.h"
#define GUCEF_CORE_CEVENTAGGREGATETRIGGER_H
#endif /* GUCEF_CORE_CEVENTAGGREGATETRIGGER_H ? */

#ifndef GUCEF_CORE_CTIMER_H
#include "CTimer.h"
#define GUCEF_CORE_CTIMER_H
#endif /* GUCEF_CORE_CTIMER_H ? */

#ifndef GUCEF_CORE_CFUTURERESULT_H
#include "gucefCORE_CFutureResult.h"
#define GUCEF_CORE_CFUTURERESULT_H
#endif /* GUCEF_CORE_CFUTURERESULT_H ? */

#ifndef GUCEF_CORE_CSYSTEMSERVICECONTROL_H
#include "gucefCORE_CSystemServiceControl.h"
#define GUCEF_CORE_CSYSTEMSERVICECONTROL_H
#endif /* GUCEF_CORE_CSYSTEMSERVICECONTROL_H ? */

#ifndef GUCEF_CORE_CSERVICESTOPSIGNALS_H
#include "gucefCORE_CServiceStopSignals.h"
#define GUCEF_CORE_CSERVICESTOPSIGNALS_H
#endif /* GUCEF_CORE_CSERVICESTOPSIGNALS_H ? */

#ifndef GUCEF_CORE_CSERVICELIFECYCLE_H
#include "gucefCORE_CServiceLifecycle.h"
#define GUCEF_CORE_CSERVICELIFECYCLE_H
#endif /* GUCEF_CORE_CSERVICELIFECYCLE_H ? */

#ifndef GUCEF_PRODMAN_CUPDATECOORDINATOR_H
#include "gucefPRODMAN_CUpdateCoordinator.h"
#define GUCEF_PRODMAN_CUPDATECOORDINATOR_H
#endif /* GUCEF_PRODMAN_CUPDATECOORDINATOR_H ? */

#ifndef GUCEF_PRODMAN_CUPDATESERVICESETTINGS_H
#include "gucefPRODMAN_CUpdateServiceSettings.h"
#define GUCEF_PRODMAN_CUPDATESERVICESETTINGS_H
#endif /* GUCEF_PRODMAN_CUPDATESERVICESETTINGS_H ? */

#ifndef GUCEF_PRODMAN_CUPDATECOORDINATORFLEETHANDLER_H
#include "gucefPRODMAN_CUpdateCoordinatorFleetHandler.h"
#define GUCEF_PRODMAN_CUPDATECOORDINATORFLEETHANDLER_H
#endif /* GUCEF_PRODMAN_CUPDATECOORDINATORFLEETHANDLER_H ? */

#ifndef GUCEF_PRODMAN_CSELFUPDATEHELPER_H
#include "gucefPRODMAN_CSelfUpdateHelper.h"
#define GUCEF_PRODMAN_CSELFUPDATEHELPER_H
#endif /* GUCEF_PRODMAN_CSELFUPDATEHELPER_H ? */

#ifndef GUCEF_PRODMAN_CFLEETHUBLINK_H
#include "gucefPRODMAN_CFleetHubLink.h"
#define GUCEF_PRODMAN_CFLEETHUBLINK_H
#endif /* GUCEF_PRODMAN_CFLEETHUBLINK_H ? */

#ifndef GUCEF_PRODMAN_CFLEETHUBSHAREMOUNTS_H
#include "gucefPRODMAN_CFleetHubShareMounts.h"
#define GUCEF_PRODMAN_CFLEETHUBSHAREMOUNTS_H
#endif /* GUCEF_PRODMAN_CFLEETHUBSHAREMOUNTS_H ? */

#ifndef GUCEF_PRODMAN_CUPDATESERVICEMOUNTS_H
#include "gucefPRODMAN_CUpdateServiceMounts.h"
#define GUCEF_PRODMAN_CUPDATESERVICEMOUNTS_H
#endif /* GUCEF_PRODMAN_CUPDATESERVICEMOUNTS_H ? */

#ifndef GUCEF_PRODMAN_CPRODUCTLAUNCHER_H
#include "gucefPRODMAN_CProductLauncher.h"
#define GUCEF_PRODMAN_CPRODUCTLAUNCHER_H
#endif /* GUCEF_PRODMAN_CPRODUCTLAUNCHER_H ? */

#ifndef GUCEF_AUTH_CFILECREDENTIALSTORE_H
#include "gucefAUTH_CFileCredentialStore.h"
#define GUCEF_AUTH_CFILECREDENTIALSTORE_H
#endif /* GUCEF_AUTH_CFILECREDENTIALSTORE_H ? */

#include "GUPPatchingService_CCommandLine.h"
#include "GUPPatchingService_CHttpHealthProbeFactory.h"
#include "GUPPatchingService_CServiceHealthCheck.h"

#ifndef GUCEF_PATCHER_CGUPPACKCONTENTUPDATESETTINGS_H
#include "gucefPATCHER_CGupPackContentUpdateSettings.h"
#define GUCEF_PATCHER_CGUPPACKCONTENTUPDATESETTINGS_H
#endif /* GUCEF_PATCHER_CGUPPACKCONTENTUPDATESETTINGS_H ? */

#ifndef GUCEF_PATCHER_CCONTENTUPDATEREGISTRY_H
#include "gucefPATCHER_CContentUpdateRegistry.h"
#define GUCEF_PATCHER_CCONTENTUPDATEREGISTRY_H
#endif /* GUCEF_PATCHER_CCONTENTUPDATEREGISTRY_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {

namespace WEB {
class CHTTPServer;
class CServiceHealthHttpEndpoints;
}

namespace GUPPATCHINGSERVICE {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  The application: the glue between the settings file, the mounts and the update coordinator of gucefPRODMAN.
 *
 *  - Its settings are the section "GUPPatchingService" of the global configuration (PRODMAN::CUpdateServiceSettings),
 *    delivered by the config store as to every CGloballyConfigurable. They are checked as a whole when they arrive.
 *  - The work starts on a CORE::CEventAggregateTrigger of the application's first cycle and the end of the VFS
 *    initialisation: the directory of the settings file is mounted read only at "config" (a trustedKeysFile names a
 *    file there), the install directories and the repositories are mounted (PRODMAN::CUpdateServiceMounts), the coordinator
 *    gets the targets.
 *  - A target with selfUpdate is the service itself: its apply is handed to the helper (PRODMAN::CSelfUpdateHelper),
 *    this executable as the verb apply-self-update outside the control group of the service, which stops the
 *    service, switches the release, starts it and decides on its health, with a rollback to the old release. The
 *    helper itself runs the target as an ordinary one (a verb never hands over: it is a process of its own).
 *  - Resident (no verb): every target is recovered, the targets with updateOnStart run what their policy says, and
 *    from then on a timer drives the mounts (retries of unavailable repositories, refreshes) and the coordinator
 *    (schedules, requests). A repository that becomes available or serves a newer release starts a policy run of its
 *    targets. The health registry has a liveness check, a readiness check that passes once the recovery ran, and a
 *    check per target that warns (degraded) while the target is unavailable; the HTTP endpoints of the registry are
 *    served when the settings ask for it. A stop signal is handled at the next tick: the coordinator is shut down
 *    (an apply under way gets shutdownApplyWaitMs) and the application stops.
 *  - With the section Hub enabled the resident service also links to a fleet hub (PRODMAN::CFleetHubLink over the
 *    coordinator and a PRODMAN::CUpdateCoordinatorFleetHandler): the hub can force an update of a target whose
 *    forcePush accepts it, and sees the node's targets and outcomes. The link is ticked after the coordinator, has a
 *    health check "hub" that warns while it is not up and never fails, and heals by itself; updating by schedule goes on
 *    whatever the hub does.
 *    Repositories of the source hubShare read the release repository the hub shares: its shares are mounted over the
 *    session of that link (PRODMAN::CFleetHubShareMounts, the share source of the mounts), so such a repository is
 *    available while the hub is there and its targets fail over to their other repositories while it is away.
 *  - A verb (check, update, verify, repair, status, launch) runs once over the same coordinator, without schedules and
 *    without staying: its answers go to the console (GUCEF_CONSOLE_LOG) and its outcome is the exit code. Check,
 *    update, verify and repair are requests of the coordinator, as the orders of a fleet hub are, so they have the same
 *    queue, the same caps, the same order of the stop and start of dependent targets and the same job ends. The verb
 *    launch starts the product of a target with its launch plan (PRODMAN::CProductLauncher) and reports the process
 *    id, and with a plan that waits for the exit, the exit code, which is the exit code of the verb. The verb
 *    pair pairs the node with a hub once (the one-time code of a pairing window of the hub, never logged) and keeps
 *    the device credentials in the credential store of the section Hub.
 *
 *  The hub link uses GetCoordinator() (requests, statuses, job ends, fleet targets) through the fleet handler;
 *  GetHubLink() is the link while the resident service runs with the section Hub enabled.
 *
 *  Threading: everything runs on the application's pulse thread.
 */
class CPatchingServiceApp : public CORE::CObservingNotifier   ,
                            public CORE::CGloballyConfigurable
{
    public:

    static const Int32 ExitOk = 0;
    static const Int32 ExitFailure = 1;
    static const Int32 ExitUsage = 2;

    /** How long a verb that reads a share of the hub waits for the link to the hub before it runs without (milliseconds) */
    static const UInt32 VerbLinkWaitMs = 20000;
    static const char* AppName;                     /**< "GUPPatchingService" */
    static const CORE::CString ConfigSectionName;   /**< "GUPPatchingService" */
    static const CORE::CString ConfigMountPath;     /**< "config" */
    static const CORE::CString CommandTag;          /**< "cli": the tag of the jobs a verb starts */

    /**
     *  @param commandLine      what to do
     *  @param configFilePath   the settings file, whose directory is mounted at "config"
     */
    CPatchingServiceApp( const CCommandLine& commandLine, const CORE::CString& configFilePath );

    virtual ~CPatchingServiceApp();

    virtual bool SaveConfig( CORE::CDataNode& globalConfig ) const GUCEF_VIRTUAL_OVERRIDE;

    /** Takes the section "GUPPatchingService"; the settings are refused as a whole when they are not valid */
    virtual bool LoadConfig( const CORE::CDataNode& globalConfig ) GUCEF_VIRTUAL_OVERRIDE;

    /** Whether the settings arrived and are valid; the reason otherwise */
    bool IsConfigured( CORE::CString& error ) const;

    const PRODMAN::CUpdateServiceSettings& GetSettings( void ) const;

    /** The verb validate: writes what the settings hold to the console; the exit code */
    Int32 RunValidate( void );

    /** After CGUCEFApplication::main() returned: what still runs is stopped, the health endpoints and the mounts go */
    void Finish( void );

    /** The outcome of the run */
    Int32 GetExitCode( void ) const;

    /** The helper that applies the update of a target with selfUpdate (its settings are made from the settings of the service when the work starts) */
    PRODMAN::CSelfUpdateHelper& GetSelfUpdateHelper( void );

    /** The coordinator of the targets, GUCEF_NULL before the work started and after Finish() */
    PRODMAN::CUpdateCoordinator* GetCoordinator( void );

    PRODMAN::CUpdateServiceMounts& GetMounts( void );

    /** Whether the recovery of every target ran (resident mode) */
    bool IsRecovered( void ) const;

    /** The link to the fleet hub (resident, Hub enabled), GUCEF_NULL otherwise */
    PRODMAN::CFleetHubLink* GetHubLink( void );

    /** The shares of the hub the repositories of the source hubShare read (resident, Hub enabled, such a repository), GUCEF_NULL otherwise */
    PRODMAN::CFleetHubShareMounts* GetHubShares( void );

    /** The credential store of the section Hub, made on first use */
    AUTH::CFileCredentialStore& GetCredentialStore( void );

    /** What the health checks answer; see CServiceHealthCheck */
    CORE::TServiceHealthState EvaluateHealth( CServiceHealthCheck::TKind kind, const CORE::CString& targetId, CORE::CString& detail );

    virtual const CORE::CString& GetClassTypeName( void ) const GUCEF_VIRTUAL_OVERRIDE;

    private:

    typedef CORE::CTEventHandlerFunctor< CPatchingServiceApp > TEventCallback;
    typedef GUCEF::vector< CServiceHealthCheck* > THealthCheckVector;

    void OnWorkStart( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData );
    void OnTick( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData );
    void OnStopRequested( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData );
    void OnRepositoryAvailable( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData );

    bool StartWork( CORE::CString& error );
    void ConfigureSelfUpdate( void );
    bool StartResident( CORE::CString& error );
    bool StartHealthEndpoints( CORE::CString& error );
    void RegisterHealthChecks( void );
    void UnregisterHealthChecks( void );
    void UpdateLifecycle( void );
    void RequestPolicyRuns( const CORE::CString::StringVector& targetIds, const CORE::CString& why );

    bool SelectTargets( CORE::CString::StringVector& targetIds, CORE::CString& error ) const;
    void StartVerb( void );
    void StartCheckOrUpdate( void );
    void UpdateCheckOrUpdate( void );
    void ReportCheckOrUpdate( void );
    void StartVerifyOrRepair( void );
    void UpdateVerifyOrRepair( void );
    void ReportVerifyOrRepair( void );
    void StartLaunch( void );
    void UpdateLaunch( void );
    void ReportStatus( void );
    void RunPair( void );
    bool SaveHubSection( const CORE::CString& sessionAddress, const CORE::CString& keyHex, const CORE::CString& name, CORE::CString& error );
    bool StartVerbHubLink( CORE::CString& error );
    void UpdateVerbHubLink( void );
    bool IsVerbHubLinkSettled( void ) const;
    bool StartHubLink( CORE::CString& error );
    void StopHubLink( void );
    void DescribeHub( CORE::CDataNode& hub );
    void EndVerb( Int32 exitCode );
    void Say( const CORE::CString& line );

    void BeginStop( const CORE::CString& reason );
    void StopNow( void );
    void ShutdownCoordinator( void );

    static UInt64 NowUtcMs( void );
    static UInt64 NowMonotonicMs( void );

    CPatchingServiceApp( const CPatchingServiceApp& src );              /**< not implemented */
    CPatchingServiceApp& operator=( const CPatchingServiceApp& src );   /**< not implemented */

    CCommandLine m_commandLine;
    CORE::CString m_configFilePath;
    PRODMAN::CUpdateServiceSettings m_settings;
    bool m_configLoaded;
    CORE::CString m_configError;
    CORE::CEventAggregateTrigger m_workStartTrigger;
    CORE::CTimer m_timer;
    CORE::CServiceStopSignals m_stopSignals;
    CORE::CServiceLifecycle m_lifecycle;
    CORE::CSystemServiceControl m_serviceControl;
    CHttpHealthProbeFactory m_probeFactory;
    PATCHER::CGupPackContentUpdateSettings m_contentUpdateSettings;      /**< the child "contentUpdate" of the settings: what the guppack strategy trusts */
    PATCHER::CContentUpdateRegistry m_contentRegistry;          /**< the strategies that deliver packs by deltas; handed to the coordinator */
    bool m_contentStrategyRegistered;
    PRODMAN::CSelfUpdateHelper m_selfUpdateHelper;
    PRODMAN::CUpdateServiceMounts m_mounts;
    PRODMAN::CUpdateCoordinator* m_coordinator;
    PRODMAN::CUpdateCoordinatorFleetHandler* m_fleetHandler;
    PRODMAN::CFleetHubLink* m_hubLink;
    PRODMAN::CFleetHubShareMounts* m_hubShares;
    AUTH::CFileCredentialStore* m_credentialStore;
    CServiceHealthCheck m_hubCheck;
    bool m_hubCheckRegistered;
    bool m_configMounted;
    CServiceHealthCheck m_livenessCheck;
    CServiceHealthCheck m_readinessCheck;
    THealthCheckVector m_targetChecks;
    bool m_healthRegistered;
    WEB::CHTTPServer* m_healthServer;
    WEB::CServiceHealthHttpEndpoints* m_healthEndpoints;
    bool m_workStarted;
    bool m_recovered;
    bool m_stopRequested;
    CORE::CString m_stopReason;
    bool m_stopping;
    bool m_coordinatorShutDown;
    bool m_finished;
    Int32 m_exitCode;
    UInt64 m_lastInfoMs;

    // the verb that runs
    bool m_verbRunning;
    bool m_verbLinkWaiting;                         /**< check, update, repair: waiting for the shares of the hub before the verb starts */
    UInt64 m_verbLinkDeadlineMs;
    CORE::CString::StringVector m_verbTargets;      /**< the targets the verb works on */
    CORE::CString::StringVector m_verbQueued;       /**< of those, the ones with a request (check, update, verify, repair) */
    UInt64 m_verbSerial;
    PRODMAN::CProductLauncher m_launcher;           /**< the verb launch */
    CORE::CFutureResult m_verbFuture;               /**< the launch of the verb launch */
    bool m_verbFutureActive;
    UInt32 m_verbFailures;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace GUPPATCHINGSERVICE */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUPPATCHINGSERVICE_CPATCHINGSERVICEAPP_H ? */
