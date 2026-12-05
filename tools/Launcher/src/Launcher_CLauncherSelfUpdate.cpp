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

#ifndef GUCEF_MT_DVMTOSWRAP_H
#include "gucefMT_dvmtoswrap.h"
#define GUCEF_MT_DVMTOSWRAP_H
#endif /* GUCEF_MT_DVMTOSWRAP_H ? */

#ifndef GUCEF_CORE_CCOREGLOBAL_H
#include "gucefCORE_CCoreGlobal.h"
#define GUCEF_CORE_CCOREGLOBAL_H
#endif /* GUCEF_CORE_CCOREGLOBAL_H ? */

#ifndef GUCEF_CORE_CDATETIME_H
#include "gucefCORE_CDateTime.h"
#define GUCEF_CORE_CDATETIME_H
#endif /* GUCEF_CORE_CDATETIME_H ? */

#ifndef GUCEF_CORE_CIMONOTONICCLOCK_H
#include "gucefCORE_CIMonotonicClock.h"
#define GUCEF_CORE_CIMONOTONICCLOCK_H
#endif /* GUCEF_CORE_CIMONOTONICCLOCK_H ? */

#ifndef GUCEF_CORE_CPROCESS_H
#include "gucefCORE_CProcess.h"
#define GUCEF_CORE_CPROCESS_H
#endif /* GUCEF_CORE_CPROCESS_H ? */

#ifndef GUCEF_CORE_DVCPPFILEUTILS_H
#include "dvcppfileutils.h"
#define GUCEF_CORE_DVCPPFILEUTILS_H
#endif /* GUCEF_CORE_DVCPPFILEUTILS_H ? */

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_VFS_CVFSGLOBAL_H
#include "gucefVFS_CVfsGlobal.h"
#define GUCEF_VFS_CVFSGLOBAL_H
#endif /* GUCEF_VFS_CVFSGLOBAL_H ? */

#ifndef GUCEF_PATCHER_IUPDATEHEALTHPROBE_H
#include "gucefPATCHER_IUpdateHealthProbe.h"
#define GUCEF_PATCHER_IUPDATEHEALTHPROBE_H
#endif /* GUCEF_PATCHER_IUPDATEHEALTHPROBE_H ? */

#ifndef GUCEF_PATCHER_CAPPLYTRANSACTION_H
#include "gucefPATCHER_CApplyTransaction.h"
#define GUCEF_PATCHER_CAPPLYTRANSACTION_H
#endif /* GUCEF_PATCHER_CAPPLYTRANSACTION_H ? */

#ifndef GUCEF_PATCHER_CRELEASEREPOSITORY_H
#include "gucefPATCHER_CReleaseRepository.h"
#define GUCEF_PATCHER_CRELEASEREPOSITORY_H
#endif /* GUCEF_PATCHER_CRELEASEREPOSITORY_H ? */

#ifndef GUCEF_PRODMAN_IUPDATEHEALTHPROBEFACTORY_H
#include "gucefPRODMAN_IUpdateHealthProbeFactory.h"
#define GUCEF_PRODMAN_IUPDATEHEALTHPROBEFACTORY_H
#endif /* GUCEF_PRODMAN_IUPDATEHEALTHPROBEFACTORY_H ? */

#ifndef GUCEF_PRODMAN_CUPDATESERVICEMOUNTS_H
#include "gucefPRODMAN_CUpdateServiceMounts.h"
#define GUCEF_PRODMAN_CUPDATESERVICEMOUNTS_H
#endif /* GUCEF_PRODMAN_CUPDATESERVICEMOUNTS_H ? */

#include "Launcher_CLauncherSelfUpdate.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace LAUNCHER {

/*-------------------------------------------------------------------------//
//                                                                         //
//      GLOBAL VARS                                                        //
//                                                                         //
//-------------------------------------------------------------------------*/

const CORE::CEvent CLauncherSelfUpdate::StateChangedEvent = "GUCEF::LAUNCHER::CLauncherSelfUpdate::StateChangedEvent";
const CORE::CEvent CLauncherSelfUpdate::CloseRequestedEvent = "GUCEF::LAUNCHER::CLauncherSelfUpdate::CloseRequestedEvent";
const CORE::CString CLauncherSelfUpdate::TargetId = "launcher";

/** The tag the requests of the helper carry */
static const char* const HelperTag = "apply-self-update";

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

static UInt64
NowMonotonicMs( void )
{
    return CORE::CSystemMonotonicClock::Instance().GetMonotonicTimeInMs();
}

/*-------------------------------------------------------------------------*/

static UInt64
NowUtcMs( void )
{
    return CORE::CDateTime::NowUTCDateTime().ToUnixEpochBasedTicksInMillisecs();
}

/*-------------------------------------------------------------------------*/

namespace {

/**
 *  The health of the new launcher, in the helper: the first look starts it (detached, so it outlives the helper) from the
 *  release that was switched in, and from then on it is healthy when it has run for the time given without a break and
 *  unhealthy when it ended before: a launcher that cannot start is rolled back by the engine. The process is known by the
 *  handle this probe holds, not by its image (a launcher may be a script).
 */
class CLauncherHealthProbe : public PATCHER::IUpdateHealthProbe
{
    public:

    CLauncherHealthProbe( VFS::CVFS& vfs, const CORE::CString& executableVfsPath, const CORE::CString::StringVector& arguments, UInt64 minimumRunningMs )
        : PATCHER::IUpdateHealthProbe()
        , m_vfs( vfs )
        , m_executableVfsPath( executableVfsPath )
        , m_arguments( arguments )
        , m_minimumRunningMs( minimumRunningMs )
        , m_process()
        , m_launched( false )
        , m_startedMs( 0 )
    {GUCEF_TRACE;

    }

    virtual ~CLauncherHealthProbe() GUCEF_VIRTUAL_OVERRIDE
    {GUCEF_TRACE;

    }

    virtual THealth Check( UInt64 nowMs, CORE::CString& detail ) GUCEF_VIRTUAL_OVERRIDE
    {GUCEF_TRACE;

        if ( !m_launched )
        {
            CORE::CString executable;
            if ( !m_vfs.GetActualFilePath( m_executableVfsPath, executable ) || executable.IsNULLOrEmpty() || !CORE::FileExists( executable ) )
            {
                detail = "the program of the new launcher \"" + m_executableVfsPath + "\" is not in the release that was switched in";
                return HEALTH_UNHEALTHY;
            }
            CORE::CProcess::TStringVector arguments;
            for ( size_t i=0; i<m_arguments.size(); ++i )
                arguments.push_back( m_arguments[ i ] );
            if ( !m_process.Launch( executable, arguments, CORE::StripFilename( executable ), CORE::CProcess::TStringMap(), true ) )
            {
                detail = "the new launcher \"" + executable + "\" cannot be started";
                return HEALTH_UNHEALTHY;
            }
            m_launched = true;
            m_startedMs = nowMs;
            GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "LauncherSelfUpdate: The new launcher \"" << executable << "\" was started" );
            detail = "the new launcher was started";
            return HEALTH_PENDING;
        }

        if ( !m_process.IsRunning() )
        {
            detail = "the new launcher ended before it had run for " + CORE::ToString( m_minimumRunningMs ) + " ms";
            return HEALTH_UNHEALTHY;
        }
        if ( nowMs >= m_startedMs && nowMs - m_startedMs >= m_minimumRunningMs )
        {
            detail = "the new launcher runs";
            return HEALTH_HEALTHY;
        }
        detail = "the new launcher runs, not for long enough yet";
        return HEALTH_PENDING;
    }

    private:

    VFS::CVFS& m_vfs;
    CORE::CString m_executableVfsPath;
    CORE::CString::StringVector m_arguments;
    UInt64 m_minimumRunningMs;
    CORE::CProcess m_process;
    bool m_launched;
    UInt64 m_startedMs;
};

/*-------------------------------------------------------------------------*/

/** Makes the health probe of the target of the launcher for the apply of the helper */
class CLauncherHealthProbeFactory : public PRODMAN::IUpdateHealthProbeFactory
{
    public:

    explicit CLauncherHealthProbeFactory( VFS::CVFS& vfs )
        : PRODMAN::IUpdateHealthProbeFactory()
        , m_vfs( vfs )
    {GUCEF_TRACE;

    }

    virtual PATCHER::IUpdateHealthProbe* CreateHealthProbe( const PRODMAN::CUpdateTargetSettings& target ,
                                                            UInt64 applyStartUtcMs                       ,
                                                            CORE::CString& error                         ) GUCEF_VIRTUAL_OVERRIDE
    {GUCEF_TRACE;

        if ( target.launch.executable.IsNULLOrEmpty() )
        {
            error = "the target \"" + target.id + "\" has no program to start: SelfUpdate.launchExecutable";
            return GUCEF_NULL;
        }
        const CORE::CString root = PATCHER::CReleaseRepository::NormaliseVfsPath( target.installRoot );
        const CORE::CString content = PATCHER::CApplyTransaction::GetContentRoot( root, target.applyMode );
        const CORE::CString executable = PATCHER::CReleaseRepository::JoinVfsPath( content, target.launch.executable );

        UInt64 minimumRunningMs = 10000;
        CORE::CString::StringMap::const_iterator i = target.healthParams.find( "minimumRunningMs" );
        if ( i != target.healthParams.end() )
            minimumRunningMs = CORE::StringToUInt64( (*i).second, minimumRunningMs );
        return GUCEF_NEW CLauncherHealthProbe( m_vfs, executable, target.launch.arguments, minimumRunningMs );
    }

    virtual void DestroyHealthProbe( PATCHER::IUpdateHealthProbe* probe ) GUCEF_VIRTUAL_OVERRIDE
    {GUCEF_TRACE;

        GUCEF_DELETE probe;
    }

    private:

    VFS::CVFS& m_vfs;
};

}; /* anonymous namespace */

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

void
CLauncherSelfUpdate::RegisterEvents( void )
{GUCEF_TRACE;

    StateChangedEvent.Initialize();
    CloseRequestedEvent.Initialize();
}

/*-------------------------------------------------------------------------*/

CLauncherSelfUpdate::CLauncherSelfUpdate( PRODMAN::CUpdateCoordinator& coordinator, VFS::CVFS& vfs )
    : CORE::CObservingNotifier()
    , m_coordinator( coordinator )
    , m_vfs( vfs )
    , m_settings()
    , m_storeManaged( false )
    , m_storeId()
    , m_runningVersion()
    , m_configPath()
    , m_bootstrapPath()
    , m_logFile()
    , m_helper()
    , m_helperOverride( GUCEF_NULL )
    , m_autoStage( true )
    , m_handOverTimeoutMs( 0 )
    , m_started( false )
    , m_stagingRequested( false )
    , m_closeRaised( false )
    , m_state( SELFUPDATE_DISABLED )
    , m_stateReason( "the self update is not started" )
    , m_installArchive()
    , m_target( GUCEF_NULL )
    , m_lastStatus()
{GUCEF_TRACE;

    RegisterEvents();
}

/*-------------------------------------------------------------------------*/

CLauncherSelfUpdate::~CLauncherSelfUpdate()
{GUCEF_TRACE;

    Stop();
}

/*-------------------------------------------------------------------------*/

void
CLauncherSelfUpdate::SetSettings( const CLauncherSettings& settings )
{GUCEF_TRACE;

    m_settings = settings;
}

/*-------------------------------------------------------------------------*/

void
CLauncherSelfUpdate::SetStoreManaged( bool storeManaged, const CORE::CString& storeId )
{GUCEF_TRACE;

    m_storeManaged = storeManaged;
    m_storeId = storeId;
}

/*-------------------------------------------------------------------------*/

void
CLauncherSelfUpdate::SetRunningVersion( const CORE::CString& version )
{GUCEF_TRACE;

    m_runningVersion = version;
}

/*-------------------------------------------------------------------------*/

void
CLauncherSelfUpdate::SetHelperContext( const CORE::CString& configPath, const CORE::CString& bootstrapConfigPath, const CORE::CString& logFile )
{GUCEF_TRACE;

    m_configPath = configPath;
    m_bootstrapPath = bootstrapConfigPath;
    m_logFile = logFile;
    if ( m_started )
        ConfigureHelper();
}

/*-------------------------------------------------------------------------*/

void
CLauncherSelfUpdate::SetHelperLauncher( PRODMAN::ISelfUpdateLauncher* launcher )
{GUCEF_TRACE;

    m_helperOverride = launcher;
    if ( m_started )
        m_coordinator.SetSelfUpdateLauncher( GUCEF_NULL != launcher ? launcher : &m_helper );
}

/*-------------------------------------------------------------------------*/

void
CLauncherSelfUpdate::SetHandOverTimeoutMs( UInt64 timeoutMs )
{GUCEF_TRACE;

    m_handOverTimeoutMs = timeoutMs;
}

/*-------------------------------------------------------------------------*/

bool
CLauncherSelfUpdate::IsHandedOver( void ) const
{GUCEF_TRACE;

    return m_started && SELFUPDATE_HANDED_OVER == m_state;
}

/*-------------------------------------------------------------------------*/

void
CLauncherSelfUpdate::SetAutoStage( bool autoStage )
{GUCEF_TRACE;

    m_autoStage = autoStage;
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CLauncherSelfUpdate::GetClassTypeName( void ) const
{GUCEF_TRACE;

    static const CORE::CString typeName = "GUCEF::LAUNCHER::CLauncherSelfUpdate";
    return typeName;
}

/*-------------------------------------------------------------------------*/

void
CLauncherSelfUpdate::ConfigureHelper( void )
{GUCEF_TRACE;

    PRODMAN::CSelfUpdateHelper::SSettings helper;
    helper.arguments.push_back( "--apply-self-update" );
    helper.arguments.push_back( "{target}" );
    if ( !m_configPath.IsNULLOrEmpty() )
        helper.arguments.push_back( "configPath=" + CORE::RelativePath( m_configPath ) );
    if ( !m_bootstrapPath.IsNULLOrEmpty() )
        helper.arguments.push_back( "bootstrapConfigPath=" + CORE::RelativePath( m_bootstrapPath ) );
    if ( !m_logFile.IsNULLOrEmpty() )
        helper.arguments.push_back( "logFile=" + CORE::RelativePath( m_logFile ) );

    // a launcher is a program of the session of the user: the helper starts detached by default; a launch command (systemd-run) is a choice of the settings
    CORE::CString command = m_settings.GetSelfUpdateLaunchCommand();
    if ( command.Equals( "none", false ) )
        command.Clear();
    helper.launchCommand = command;
    helper.launchOptions = m_settings.GetSelfUpdateLaunchOptions();
    helper.copyToHelperDirectory = true;
    helper.keepCopies = m_settings.GetSelfUpdateKeepCopies();
    m_helper.SetSettings( helper );
}

/*-------------------------------------------------------------------------*/

bool
CLauncherSelfUpdate::BuildServiceSettings( const CLauncherSettings& settings, PRODMAN::CUpdateServiceSettings& serviceSettings, CORE::CString& reason )
{GUCEF_TRACE;

    reason.Clear();
    if ( !settings.GetSelfUpdateEnabled() )
    {
        reason = "the self update is switched off";
        return false;
    }
    if ( settings.GetSelfUpdateInstallPath().IsNULLOrEmpty() )
    {
        reason = "this is not an installed launcher: SelfUpdate.installPath is empty";
        return false;
    }
    if ( settings.GetSelfUpdateLaunchExecutable().IsNULLOrEmpty() )
    {
        reason = "SelfUpdate.launchExecutable is empty: the helper cannot start the new launcher";
        return false;
    }
    PRODMAN::TUpdateRepositorySettingsVector effective;
    settings.GetEffectiveRepositories( effective );
    const PRODMAN::CUpdateRepositorySettings* repository = GUCEF_NULL;
    for ( size_t i=0; i<effective.size(); ++i )
        if ( effective[ i ].id == settings.GetSelfUpdateRepository() )
            repository = &effective[ i ];
    if ( GUCEF_NULL == repository )
    {
        reason = "SelfUpdate.repository \"" + settings.GetSelfUpdateRepository() + "\" is not one of the Repositories";
        return false;
    }

    serviceSettings = PRODMAN::CUpdateServiceSettings();
    serviceSettings.repositories.push_back( *repository );
    serviceSettings.selfUpdate.launchCommand = settings.GetSelfUpdateLaunchCommand();
    serviceSettings.selfUpdate.launchOptions = settings.GetSelfUpdateLaunchOptions();
    serviceSettings.selfUpdate.keepCopies = settings.GetSelfUpdateKeepCopies();

    const CORE::CString installPath = CORE::RelativePath( settings.GetSelfUpdateInstallPath() );
    PRODMAN::CUpdateServiceTargetSettings target;
    target.installPath = installPath;
    target.repositories.push_back( repository->id );
    target.updateOnStart = false;
    target.installLock = true;

    PRODMAN::CUpdateTargetSettings& engine = target.target;
    engine.id = TargetId;
    engine.product = !settings.GetSelfUpdateProduct().IsNULLOrEmpty() ? settings.GetSelfUpdateProduct() : repository->GetProduct();
    if ( engine.product.IsNULLOrEmpty() )
        engine.product = "launcher";
    engine.channel = !settings.GetSelfUpdateChannel().IsNULLOrEmpty() ? settings.GetSelfUpdateChannel() : repository->GetChannel();
    engine.kind = PRODMAN::CUpdateTargetSettings::TARGETKIND_PROCESS;
    engine.processImageDirectory = installPath;
    engine.healthType = PRODMAN::CUpdateTargetSettings::HEALTHTYPE_EXTERNAL;
    engine.healthParams[ "minimumRunningMs" ] = CORE::ToString( settings.GetSelfUpdateHealthMinimumRunningMs() );
    engine.healthSettleMs = 0;
    engine.healthTimeoutMs = (UInt64) settings.GetSelfUpdateHealthMinimumRunningMs() + 60000;
    engine.policy = PRODMAN::CUpdateTargetSettings::UPDATEPOLICY_MANUAL;
    engine.applyMode = PATCHER::CApplyJournal::MODE_SIDE_BY_SIDE;
    engine.selfUpdate = false;
    engine.launch.executable = settings.GetSelfUpdateLaunchExecutable();
    serviceSettings.targets.push_back( target );

    return serviceSettings.IsValid( reason );
}

/*-------------------------------------------------------------------------*/

bool
CLauncherSelfUpdate::Start( CORE::CString& reason )
{GUCEF_TRACE;

    reason.Clear();
    if ( m_started )
        return true;

    m_stagingRequested = false;
    m_closeRaised = false;
    if ( m_storeManaged )
    {
        const CORE::CString who = m_storeId.IsNULLOrEmpty() ? CORE::CString( "a store" ) : "the store \"" + m_storeId + "\"";
        reason = "the launcher is managed by " + who + ", which updates it: the launcher does not update itself here";
        SetState( SELFUPDATE_REFUSED_STORE_MANAGED, reason );
        return false;
    }

    PRODMAN::CUpdateServiceSettings serviceSettings;
    if ( !BuildServiceSettings( m_settings, serviceSettings, reason ) )
    {
        SetState( SELFUPDATE_DISABLED, reason );
        return false;
    }

    PRODMAN::CUpdateTargetSettings engine;
    if ( serviceSettings.targets.empty() || !serviceSettings.GetCoordinatorTarget( TargetId, engine ) )
    {
        reason = "the target of the launcher cannot be made from the settings";
        SetState( SELFUPDATE_DISABLED, reason );
        return false;
    }
    engine.selfUpdate = true;

    // the install directory: the helper replaces the files in it, the launcher stages the release in it
    const PRODMAN::CUpdateServiceTargetSettings& target = serviceSettings.targets[ 0 ];
    if ( !CORE::DirExists( target.installPath ) && !CORE::CreateDirs( target.installPath ) )
    {
        reason = "the install directory \"" + target.installPath + "\" of the launcher cannot be made";
        SetState( SELFUPDATE_DISABLED, reason );
        return false;
    }
    m_installArchive = target.GetInstallArchiveName();
    if ( !m_vfs.AddRoot( target.installPath, m_installArchive, true, false, target.GetEffectiveInstallRoot() ) )
    {
        reason = "the install directory \"" + target.installPath + "\" of the launcher cannot be mounted";
        m_installArchive.Clear();
        SetState( SELFUPDATE_DISABLED, reason );
        return false;
    }

    CORE::CString error;
    if ( !m_coordinator.AddTarget( engine, error ) )
    {
        reason = "the coordinator refuses the target of the launcher: " + error;
        m_vfs.UnmountArchiveByName( m_installArchive );
        m_installArchive.Clear();
        SetState( SELFUPDATE_DISABLED, reason );
        return false;
    }
    m_target = m_coordinator.FindTarget( TargetId );
    if ( GUCEF_NULL == m_target )
    {
        reason = "the coordinator does not know the target of the launcher";
        SetState( SELFUPDATE_DISABLED, reason );
        return false;
    }

    if ( m_handOverTimeoutMs > 0 )
        m_target->SetSelfUpdateHandOverTimeoutMs( m_handOverTimeoutMs );
    ConfigureHelper();
    m_coordinator.SetSelfUpdateLauncher( GUCEF_NULL != m_helperOverride ? m_helperOverride : static_cast< PRODMAN::ISelfUpdateLauncher* >( &m_helper ) );

    TEventCallback callback( this, &CLauncherSelfUpdate::OnTargetEvent );
    SubscribeTo( m_target, PRODMAN::CUpdateTarget::StateChangedEvent, callback );
    SubscribeTo( m_target, PRODMAN::CUpdateTarget::JobEndedEvent, callback );

    m_started = true;
    SetState( SELFUPDATE_IDLE, CORE::CString::Empty );
    m_coordinator.RequestCheck( TargetId, CORE::CString::Empty, &error );
    Refresh();
    GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "LauncherSelfUpdate: The launcher updates itself from the repository \"" << m_settings.GetSelfUpdateRepository() << "\" into \"" << target.installPath << "\"" );
    return true;
}

/*-------------------------------------------------------------------------*/

void
CLauncherSelfUpdate::Stop( void )
{GUCEF_TRACE;

    UnsubscribeAllFromObserver();
    if ( m_started || !m_installArchive.IsNULLOrEmpty() )
    {
        CORE::CString error;
        if ( !m_coordinator.IsShutDown() )
            m_coordinator.RemoveTarget( TargetId, error );
        if ( !m_installArchive.IsNULLOrEmpty() )
            m_vfs.UnmountArchiveByName( m_installArchive );
    }
    m_installArchive.Clear();
    m_target = GUCEF_NULL;
    m_started = false;
}

/*-------------------------------------------------------------------------*/

bool
CLauncherSelfUpdate::IsStarted( void ) const
{GUCEF_TRACE;

    return m_started;
}

/*-------------------------------------------------------------------------*/

const char*
CLauncherSelfUpdate::StateToString( TState state )
{GUCEF_TRACE;

    switch ( state )
    {
        case SELFUPDATE_DISABLED: return "disabled";
        case SELFUPDATE_REFUSED_STORE_MANAGED: return "refused-store-managed";
        case SELFUPDATE_IDLE: return "idle";
        case SELFUPDATE_CHECKING: return "checking";
        case SELFUPDATE_AVAILABLE: return "available";
        case SELFUPDATE_PREPARING: return "preparing";
        case SELFUPDATE_STAGED: return "staged";
        case SELFUPDATE_HANDED_OVER: return "handed-over";
        case SELFUPDATE_FAILED: return "failed";
        default: return "unknown";
    }
}

/*-------------------------------------------------------------------------*/

CLauncherSelfUpdate::TState
CLauncherSelfUpdate::GetState( void ) const
{GUCEF_TRACE;

    return m_state;
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CLauncherSelfUpdate::GetStateReason( void ) const
{GUCEF_TRACE;

    return m_stateReason;
}

/*-------------------------------------------------------------------------*/

CORE::CString
CLauncherSelfUpdate::GetAvailableVersion( void ) const
{GUCEF_TRACE;

    if ( !m_started )
        return CORE::CString::Empty;
    switch ( m_state )
    {
        case SELFUPDATE_AVAILABLE:
        case SELFUPDATE_PREPARING:
        case SELFUPDATE_STAGED:
        case SELFUPDATE_HANDED_OVER:
            return m_lastStatus.availableVersion;
        default:
            return CORE::CString::Empty;
    }
}

/*-------------------------------------------------------------------------*/

CORE::CString
CLauncherSelfUpdate::GetRunningVersion( void ) const
{GUCEF_TRACE;

    return !m_runningVersion.IsNULLOrEmpty() ? m_runningVersion : m_lastStatus.installedVersion;
}

/*-------------------------------------------------------------------------*/

CLauncherSelfUpdate::TState
CLauncherSelfUpdate::StateOfTarget( const PRODMAN::CUpdateTarget::SStatus& status, const CORE::CString& previousError )
{GUCEF_TRACE;

    if ( status.handedOver )
        return SELFUPDATE_HANDED_OVER;
    if ( status.busy )
    {
        switch ( status.job )
        {
            case PRODMAN::CUpdateTarget::TARGETJOB_PREPARE: return SELFUPDATE_PREPARING;
            case PRODMAN::CUpdateTarget::TARGETJOB_APPLY: return SELFUPDATE_HANDED_OVER;
            default: return SELFUPDATE_CHECKING;
        }
    }
    switch ( status.state )
    {
        case PRODMAN::CUpdateTarget::TARGETSTATE_UPDATE_AVAILABLE: return SELFUPDATE_AVAILABLE;
        case PRODMAN::CUpdateTarget::TARGETSTATE_PREPARING: return SELFUPDATE_PREPARING;
        case PRODMAN::CUpdateTarget::TARGETSTATE_PREPARED: return SELFUPDATE_STAGED;
        case PRODMAN::CUpdateTarget::TARGETSTATE_APPLYING:
        case PRODMAN::CUpdateTarget::TARGETSTATE_VERIFYING: return SELFUPDATE_HANDED_OVER;
        case PRODMAN::CUpdateTarget::TARGETSTATE_FAILED: return SELFUPDATE_FAILED;
        default: return SELFUPDATE_IDLE;
    }
}

/*-------------------------------------------------------------------------*/

void
CLauncherSelfUpdate::SetState( TState state, const CORE::CString& reason )
{GUCEF_TRACE;

    const bool changed = m_state != state || m_stateReason != reason;
    m_state = state;
    m_stateReason = reason;
    if ( !changed )
        return;
    if ( SELFUPDATE_HANDED_OVER != state )
        m_closeRaised = false;
    NotifyObservers( StateChangedEvent );
    if ( SELFUPDATE_HANDED_OVER == state && !m_closeRaised )
    {
        m_closeRaised = true;
        GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "LauncherSelfUpdate: The apply is with the helper, the launcher closes" );
        NotifyObservers( CloseRequestedEvent );
    }
}

/*-------------------------------------------------------------------------*/

void
CLauncherSelfUpdate::Refresh( void )
{GUCEF_TRACE;

    if ( GUCEF_NULL == m_target )
        return;
    m_lastStatus = m_target->GetStatus();
    const TState state = StateOfTarget( m_lastStatus, m_stateReason );
    SetState( state, m_lastStatus.lastError );

    if ( SELFUPDATE_AVAILABLE == state && m_autoStage && !m_stagingRequested )
    {
        m_stagingRequested = true;
        CORE::CString reason;
        if ( !m_coordinator.RequestPrepare( TargetId, CORE::CString::Empty, &reason ) )
            m_stagingRequested = false;
    }
    else
    if ( SELFUPDATE_IDLE == state || SELFUPDATE_FAILED == state )
        m_stagingRequested = false;
}

/*-------------------------------------------------------------------------*/

void
CLauncherSelfUpdate::OnTargetEvent( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData )
{GUCEF_TRACE;

    Refresh();
}

/*-------------------------------------------------------------------------*/

bool
CLauncherSelfUpdate::CheckNow( CORE::CString& reason )
{GUCEF_TRACE;

    if ( !m_started )
    {
        reason = m_stateReason;
        return false;
    }
    return m_coordinator.RequestCheck( TargetId, CORE::CString::Empty, &reason );
}

/*-------------------------------------------------------------------------*/

bool
CLauncherSelfUpdate::PrepareNow( CORE::CString& reason )
{GUCEF_TRACE;

    if ( !m_started )
    {
        reason = m_stateReason;
        return false;
    }
    m_stagingRequested = true;
    return m_coordinator.RequestPrepare( TargetId, CORE::CString::Empty, &reason );
}

/*-------------------------------------------------------------------------*/

bool
CLauncherSelfUpdate::ApplyNow( CORE::CString& reason )
{GUCEF_TRACE;

    if ( !m_started )
    {
        reason = m_stateReason;
        return false;
    }
    Refresh();
    if ( SELFUPDATE_AVAILABLE != m_state && SELFUPDATE_STAGED != m_state )
    {
        reason = CORE::CString( "there is no newer release to apply (the self update is " ) + StateToString( m_state ) + ")";
        return false;
    }
    // an explicit command of the player: the apply does not wait for the policy
    return m_coordinator.RequestApply( TargetId, CORE::CString::Empty, true, &reason );
}

/*-------------------------------------------------------------------------*/

int
CLauncherSelfUpdate::RunApplyHelper( const CLauncherSettings& settings, const CORE::CString& targetId, CORE::CString& report, UInt32 timeoutMs )
{GUCEF_TRACE;

    report.Clear();
    if ( targetId != TargetId )
    {
        report = "the target \"" + targetId + "\" is not the target of the launcher (" + TargetId + ")";
        return 2;
    }
    PRODMAN::CUpdateServiceSettings serviceSettings;
    CORE::CString reason;
    if ( !BuildServiceSettings( settings, serviceSettings, reason ) )
    {
        report = "the self update cannot run: " + reason;
        return 2;
    }

    VFS::CVFS& vfs = VFS::CVfsGlobal::Instance()->GetVfs();
    PRODMAN::CUpdateServiceMounts mounts( vfs );
    if ( !mounts.SetSettings( serviceSettings, reason ) || !mounts.MountInstallRoots( reason ) )
    {
        report = "the install of the launcher cannot be mounted: " + reason;
        return 2;
    }
    mounts.MountRepositories( NowMonotonicMs() );

    PRODMAN::TUpdateTargetSettingsVector targets;
    if ( !serviceSettings.GetCoordinatorTargets( targets, reason ) )
    {
        report = "the target of the launcher is not valid: " + reason;
        return 2;
    }
    for ( size_t i=0; i<targets.size(); ++i )
        targets[ i ].selfUpdate = false;

    CLauncherHealthProbeFactory factory( vfs );
    PRODMAN::CUpdateCoordinator coordinator( CORE::CCoreGlobal::Instance()->GetPulseGenerator(), GUCEF_NULL, &factory );
    coordinator.SetApplyLockWaitMs( 60000 );
    if ( !coordinator.SetTargets( targets, reason ) )
    {
        report = "the coordinator refuses the target of the launcher: " + reason;
        return 2;
    }

    // what an interrupted apply of an earlier helper left is finished or undone first
    CORE::CString::StringVector errors;
    if ( !coordinator.Recover( &errors ) )
    {
        for ( size_t i=0; i<errors.size(); ++i )
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, "LauncherSelfUpdate: A recovery failed: " << errors[ i ] );
    }

    if ( !mounts.IsTargetAvailable( targetId ) )
    {
        report = "the repository of the launcher is not available: " + mounts.DescribeUnavailability( targetId );
        coordinator.Shutdown( 0 );
        return 1;
    }

    const UInt64 serial = coordinator.GetLastJobEndSerial();
    if ( !coordinator.RequestUpdate( targetId, HelperTag, true, &reason ) )
    {
        report = "the update of the launcher cannot be queued: " + reason;
        coordinator.Shutdown( 0 );
        return 1;
    }

    CORE::PulseGeneratorPtr pulse = CORE::CCoreGlobal::Instance()->GetPulseGenerator();
    const UInt64 deadline = NowMonotonicMs() + timeoutMs;
    for ( ;; )
    {
        pulse->ForceDirectPulse();
        mounts.Update( NowMonotonicMs() );
        coordinator.Update( NowUtcMs() );
        PRODMAN::CUpdateTarget* target = coordinator.FindTarget( targetId );
        if ( GUCEF_NULL == target || ( !target->IsBusy() && !coordinator.HasPendingRequest( targetId ) ) )
            break;
        if ( NowMonotonicMs() >= deadline )
        {
            report = "the update of the launcher did not finish in " + CORE::ToString( timeoutMs ) + " ms";
            coordinator.Shutdown( 0 );
            return 1;
        }
        MT::PrecisionDelay( 10 );
    }

    PRODMAN::CUpdateCoordinator::TJobEndVector ends;
    coordinator.GetJobEndsSince( serial, ends );
    PRODMAN::CUpdateTarget* target = coordinator.FindTarget( targetId );
    PRODMAN::CUpdateTarget::SStatus status;
    if ( GUCEF_NULL != target )
        status = target->GetStatus();

    int exitCode = 0;
    for ( size_t i=0; i<ends.size(); ++i )
    {
        if ( ends[ i ].targetId != targetId || ends[ i ].success )
            continue;
        report = "the update of the launcher failed: " + ends[ i ].error;
        if ( PATCHER::CProductUpdaterEvents::OUTCOME_ROLLED_BACK == ends[ i ].outcome )
            report += " (rolled back; release " + CORE::ToString( status.installedSequence ) + " stays installed)";
        exitCode = 1;
        break;
    }
    if ( 0 == exitCode )
        report = "the launcher is at release " + CORE::ToString( status.installedSequence ) + ( status.installedVersion.IsNULLOrEmpty() ? CORE::CString::Empty : " (" + status.installedVersion + ")" );
    coordinator.Shutdown( 0 );
    GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "LauncherSelfUpdate: " << report );
    return exitCode;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace LAUNCHER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
