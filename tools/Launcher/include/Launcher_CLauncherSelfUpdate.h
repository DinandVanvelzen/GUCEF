/*
 *  Launcher: product launcher and updater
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

#ifndef LAUNCHER_LAUNCHERSELFUPDATE_H
#define LAUNCHER_LAUNCHERSELFUPDATE_H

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

#ifndef GUCEF_VFS_CVFS_H
#include "gucefVFS_CVFS.h"
#define GUCEF_VFS_CVFS_H
#endif /* GUCEF_VFS_CVFS_H ? */

#ifndef GUCEF_PRODMAN_CUPDATECOORDINATOR_H
#include "gucefPRODMAN_CUpdateCoordinator.h"
#define GUCEF_PRODMAN_CUPDATECOORDINATOR_H
#endif /* GUCEF_PRODMAN_CUPDATECOORDINATOR_H ? */

#ifndef GUCEF_PRODMAN_CSELFUPDATEHELPER_H
#include "gucefPRODMAN_CSelfUpdateHelper.h"
#define GUCEF_PRODMAN_CSELFUPDATEHELPER_H
#endif /* GUCEF_PRODMAN_CSELFUPDATEHELPER_H ? */

#ifndef GUCEF_PRODMAN_CUPDATESERVICESETTINGS_H
#include "gucefPRODMAN_CUpdateServiceSettings.h"
#define GUCEF_PRODMAN_CUPDATESERVICESETTINGS_H
#endif /* GUCEF_PRODMAN_CUPDATESERVICESETTINGS_H ? */

#ifndef LAUNCHER_LAUNCHERSETTINGS_H
#include "Launcher_CLauncherSettings.h"
#define LAUNCHER_LAUNCHERSETTINGS_H
#endif /* LAUNCHER_LAUNCHERSETTINGS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace LAUNCHER {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  The update of the launcher itself (PatcherLauncher design section 7): the launcher is a product of its own with
 *  ownership launcher, updated by the engine that updates every product, with the one thing that a program cannot do:
 *  replace the files it runs from. So the launcher stages the new release while it runs (check, then prepare), and applies
 *  it by handing over to a helper: this program in the mode --apply-self-update (CSelfUpdateHelper copies the tree it runs from
 *  to <install>/.patch/helper/<time>/ and starts the copy detached). The launcher then raises CloseRequestedEvent, closes
 *  on a pulse, and the helper (RunApplyHelper()) stops what is left of it, switches the release (side by side:
 *  <install>/current), starts the new launcher and decides: a new launcher that runs for the time of
 *  SelfUpdate.healthMinimumRunningMs without a break is kept, one that ends sooner is rolled back (the engine switches
 *  back and records the sequence as bad, so it is not tried again). Stage, helper, switch and rollback are the engine's
 *  (CUpdateTarget with selfUpdate, CSelfUpdateHelper, CApplyTransaction): this class only wires them.
 *
 *  It never exists in a store-managed install: the store updates the launcher there (SetStoreManaged() makes Start()
 *  refuse with the reason, and the builder of the update targets of the product manager refuses a self update in such an
 *  install as well).
 *
 *  The coordinator is the one that the product manager uses: the target of the launcher (id TargetId) is added to it and
 *  the manager pumps it. The repository that SelfUpdate.repository names has to be mounted by the application (for example with
 *  PRODMAN::CUpdateServiceMounts) before Start(); the install directory is mounted by this class, writeable.
 *
 *  Threading: for the thread of the GUI that pumps the coordinator; the events are raised there.
 */
class CLauncherSelfUpdate : public CORE::CObservingNotifier
{
    public:

    static const CORE::CEvent StateChangedEvent;        /**< no data: GetState() or what the availability says changed */
    static const CORE::CEvent CloseRequestedEvent;      /**< no data: the apply is handed to the helper; the application closes on a pulse */

    static void RegisterEvents( void );

    /** The id of the target of the launcher in the coordinator and in the settings of the helper */
    static const CORE::CString TargetId;

    enum EState
    {
        SELFUPDATE_DISABLED = 0         ,   /**< switched off, not an installed launcher, or no repository: GetStateReason() says which */
        SELFUPDATE_REFUSED_STORE_MANAGED,   /**< the store updates the launcher */
        SELFUPDATE_IDLE                 ,   /**< up to date, or not looked yet */
        SELFUPDATE_CHECKING             ,
        SELFUPDATE_AVAILABLE            ,   /**< a newer release is known, nothing is staged yet */
        SELFUPDATE_PREPARING            ,   /**< the release is fetched and verified while the launcher runs */
        SELFUPDATE_STAGED               ,   /**< ready to apply: Restart now */
        SELFUPDATE_HANDED_OVER          ,   /**< the helper has the apply: the launcher closes */
        SELFUPDATE_FAILED
    };
    typedef enum EState TState;

    CLauncherSelfUpdate( PRODMAN::CUpdateCoordinator& coordinator, VFS::CVFS& vfs );

    /** Stop() */
    virtual ~CLauncherSelfUpdate();

    /** The settings (sections SelfUpdate and Repositories, the keys of TrustedKeys): before Start() */
    void SetSettings( const CLauncherSettings& settings );

    /** Whether the install is managed by a store (and which): the self update is refused there; before Start() */
    void SetStoreManaged( bool storeManaged, const CORE::CString& storeId );

    /** The version of the launcher that runs, for the display; without it the installed version of the target is shown */
    void SetRunningVersion( const CORE::CString& version );

    /**
     *  What the helper is started with: the settings file and the plugin list of this run and the log file of the helper, the
     *  key=value arguments of the command line of the helper (configPath=, bootstrapConfigPath=, logFile=). Empty values are left out
     */
    void SetHelperContext( const CORE::CString& configPath, const CORE::CString& bootstrapConfigPath, const CORE::CString& logFile );

    /** The launcher of the helper, instead of the CSelfUpdateHelper of this object: a test records the hand over with it. Not owned */
    void SetHelperLauncher( PRODMAN::ISelfUpdateLauncher* launcher );

    /**
     *  How long a hand over to the helper may go without the helper stopping this process before the target reads its state
     *  again (the helper did not come); 0 for the engine's default (15 minutes). The launcher closes itself after the hand
     *  over, so the application does not wait for it: CUpdateCoordinator::Shutdown() waits for a target that is handed over
     *  until this time has passed, which is why an application that ends after a hand over checks IsHandedOver() and ends
     *  without that wait. Before Start()
     */
    void SetHandOverTimeoutMs( UInt64 timeoutMs );

    /** Whether a newer release is fetched at once when it is found (the default); false leaves the staging to PrepareNow() */
    void SetAutoStage( bool autoStage );

    /**
     *  Makes the target and starts the first check. False with the reason, and the state tells why, when the launcher does
     *  not update itself here: switched off (SelfUpdate.enabled, --no-gui-update), a store-managed install, no install
     *  directory, no repository, settings that are not valid or an install directory that cannot be mounted
     */
    bool Start( CORE::CString& reason );

    /** Takes the target out of the coordinator (when it is idle) and unmounts the install directory */
    void Stop( void );

    bool IsStarted( void ) const;

    /** Whether the apply is with the helper (GetState() is SELFUPDATE_HANDED_OVER) */
    bool IsHandedOver( void ) const;

    // ---- what the shell shows ---------------------------------------------------------------------------------------

    TState GetState( void ) const;
    static const char* StateToString( TState state );
    /** Why the state is DISABLED, REFUSED_STORE_MANAGED or FAILED */
    const CORE::CString& GetStateReason( void ) const;
    /** The version of the release that is known to be newer or staged; empty when none */
    CORE::CString GetAvailableVersion( void ) const;
    CORE::CString GetRunningVersion( void ) const;

    // ---- the actions ------------------------------------------------------------------------------------------------

    /** Looks for a newer release again; false with the reason while a job runs or when the self update is not started */
    bool CheckNow( CORE::CString& reason );

    /** Fetches and stages the newer release; false with the reason */
    bool PrepareNow( CORE::CString& reason );

    /**
     *  Hands the apply to the helper (a release that is not staged is prepared by the helper): after it CloseRequestedEvent
     *  follows. False with the reason when no release is known, a job runs or the self update is refused
     */
    bool ApplyNow( CORE::CString& reason );

    // ---- the helper ---------------------------------------------------------------------------------------------------

    /**
     *  The settings of the update service for the self update: the repository SelfUpdate.repository (with the trusted keys
     *  of the launcher) and the one target TargetId over the install directory, the kind process, a health check of the type
     *  external (the new launcher is started and watched, see RunApplyHelper()) and the launch plan of the release.
     *  False with the reason when the settings leave no self update
     */
    static bool BuildServiceSettings( const CLauncherSettings& settings, PRODMAN::CUpdateServiceSettings& serviceSettings, CORE::CString& reason );

    /**
     *  The helper mode of the program, headless (Launcher --apply-self-update <target>): mounts the install and the repository,
     *  recovers what an interrupted apply left, updates the target (apply with the stop, switch, start of the new launcher and
     *  the health gate; the engine rolls back a launcher that does not run) and reports. The new launcher is started by the
     *  health check of this mode, detached, and keeps running when this process ends.
     *
     *  @param report   receives what happened, a few sentences
     *  @param timeoutMs the longest time the whole update may take
     *  @return 0 the target is at the newest release (applied now, or it was); 1 the update failed (rolled back, a source
     *          that does not answer, a lock that stays busy, the time ran out); 2 the settings or the target are not usable
     */
    static int RunApplyHelper( const CLauncherSettings& settings, const CORE::CString& targetId, CORE::CString& report, UInt32 timeoutMs = 1800000 );

    virtual const CORE::CString& GetClassTypeName( void ) const GUCEF_VIRTUAL_OVERRIDE;

    private:

    typedef CORE::CTEventHandlerFunctor< CLauncherSelfUpdate > TEventCallback;

    void OnTargetEvent( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData );
    void Refresh( void );
    void SetState( TState state, const CORE::CString& reason );
    void ConfigureHelper( void );
    static TState StateOfTarget( const PRODMAN::CUpdateTarget::SStatus& status, const CORE::CString& previousError );

    CLauncherSelfUpdate( const CLauncherSelfUpdate& src );              /**< not implemented */
    CLauncherSelfUpdate& operator=( const CLauncherSelfUpdate& src );   /**< not implemented */

    PRODMAN::CUpdateCoordinator& m_coordinator;
    VFS::CVFS& m_vfs;
    CLauncherSettings m_settings;
    bool m_storeManaged;
    CORE::CString m_storeId;
    CORE::CString m_runningVersion;
    CORE::CString m_configPath;
    CORE::CString m_bootstrapPath;
    CORE::CString m_logFile;
    PRODMAN::CSelfUpdateHelper m_helper;
    PRODMAN::ISelfUpdateLauncher* m_helperOverride;
    bool m_autoStage;
    UInt64 m_handOverTimeoutMs;
    bool m_started;
    bool m_stagingRequested;
    bool m_closeRaised;
    TState m_state;
    CORE::CString m_stateReason;
    CORE::CString m_installArchive;
    PRODMAN::CUpdateTarget* m_target;
    PRODMAN::CUpdateTarget::SStatus m_lastStatus;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace LAUNCHER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* LAUNCHER_LAUNCHERSELFUPDATE_H ? */
