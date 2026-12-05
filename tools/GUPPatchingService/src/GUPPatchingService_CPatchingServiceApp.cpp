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

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CCOREGLOBAL_H
#include "gucefCORE_CCoreGlobal.h"
#define GUCEF_CORE_CCOREGLOBAL_H
#endif /* GUCEF_CORE_CCOREGLOBAL_H ? */

#ifndef GUCEF_CORE_CGUCEFAPPLICATION_H
#include "CGUCEFApplication.h"
#define GUCEF_CORE_CGUCEFAPPLICATION_H
#endif /* GUCEF_CORE_CGUCEFAPPLICATION_H ? */

#ifndef GUCEF_CORE_CDATETIME_H
#include "gucefCORE_CDateTime.h"
#define GUCEF_CORE_CDATETIME_H
#endif /* GUCEF_CORE_CDATETIME_H ? */

#ifndef GUCEF_CORE_CIMONOTONICCLOCK_H
#include "gucefCORE_CIMonotonicClock.h"
#define GUCEF_CORE_CIMONOTONICCLOCK_H
#endif /* GUCEF_CORE_CIMONOTONICCLOCK_H ? */

#ifndef GUCEF_CORE_CSERVICEHEALTHREGISTRY_H
#include "gucefCORE_CServiceHealthRegistry.h"
#define GUCEF_CORE_CSERVICEHEALTHREGISTRY_H
#endif /* GUCEF_CORE_CSERVICEHEALTHREGISTRY_H ? */

#ifndef GUCEF_CORE_CVALUELIST_H
#include "CValueList.h"
#define GUCEF_CORE_CVALUELIST_H
#endif /* GUCEF_CORE_CVALUELIST_H ? */

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_VFS_CVFSGLOBAL_H
#include "gucefVFS_CVfsGlobal.h"
#define GUCEF_VFS_CVFSGLOBAL_H
#endif /* GUCEF_VFS_CVFSGLOBAL_H ? */

#ifndef GUCEF_WEB_CHTTPSERVER_H
#include "gucefWEB_CHTTPServer.h"
#define GUCEF_WEB_CHTTPSERVER_H
#endif /* GUCEF_WEB_CHTTPSERVER_H ? */

#ifndef GUCEF_WEB_CSERVICEHEALTHHTTPENDPOINTS_H
#include "gucefWEB_CServiceHealthHttpEndpoints.h"
#define GUCEF_WEB_CSERVICEHEALTHHTTPENDPOINTS_H
#endif /* GUCEF_WEB_CSERVICEHEALTHHTTPENDPOINTS_H ? */

#ifndef GUCEF_PATCHER_CINSTALLSTATESTORE_H
#include "gucefPATCHER_CInstallStateStore.h"
#define GUCEF_PATCHER_CINSTALLSTATESTORE_H
#endif /* GUCEF_PATCHER_CINSTALLSTATESTORE_H ? */

#ifndef GUCEF_PATCHER_CRELEASEREPOSITORY_H
#include "gucefPATCHER_CReleaseRepository.h"
#define GUCEF_PATCHER_CRELEASEREPOSITORY_H
#endif /* GUCEF_PATCHER_CRELEASEREPOSITORY_H ? */

#ifndef GUCEF_PATCHER_CVFSDOCUMENTFILE_H
#include "gucefPATCHER_CVfsDocumentFile.h"
#define GUCEF_PATCHER_CVFSDOCUMENTFILE_H
#endif /* GUCEF_PATCHER_CVFSDOCUMENTFILE_H ? */

#ifndef GUCEF_DRNUTILS_CDEVICEPAIRINGCRYPTO_H
#include "gucefDRNUTILS_CDevicePairingCrypto.h"
#define GUCEF_DRNUTILS_CDEVICEPAIRINGCRYPTO_H
#endif /* GUCEF_DRNUTILS_CDEVICEPAIRINGCRYPTO_H ? */

#ifndef GUCEF_GUPPACK_CGUPPACKGLOBAL_H
#include "gucefGUPPACK_CGupPackGlobal.h"
#define GUCEF_GUPPACK_CGUPPACKGLOBAL_H
#endif /* GUCEF_GUPPACK_CGUPPACKGLOBAL_H ? */

#include "GUPPatchingService_CPatchingServiceApp.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace GUPPATCHINGSERVICE {

/*-------------------------------------------------------------------------//
//                                                                         //
//      GLOBAL VARS                                                        //
//                                                                         //
//-------------------------------------------------------------------------*/

const Int32 CPatchingServiceApp::ExitOk;
const Int32 CPatchingServiceApp::ExitFailure;
const Int32 CPatchingServiceApp::ExitUsage;
const UInt32 CPatchingServiceApp::VerbLinkWaitMs;
const char* CPatchingServiceApp::AppName = "GUPPatchingService";
const CORE::CString CPatchingServiceApp::ConfigSectionName = "GUPPatchingService";
const CORE::CString CPatchingServiceApp::ConfigMountPath = "config";
const CORE::CString CPatchingServiceApp::CommandTag = "cli";

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

typedef PRODMAN::CUpdateTarget TTarget;
typedef PATCHER::CProductUpdaterEvents TEngineEvents;

const char* const ConfigArchiveName = "gup-config";

/*-------------------------------------------------------------------------*/

CORE::CString
VersionText( UInt64 sequence, const CORE::CString& version )
{GUCEF_TRACE;

    return "sequence " + CORE::ToString( sequence ) + ( version.IsNULLOrEmpty() ? CORE::CString::Empty : " (version " + version + ")" );
}

/*-------------------------------------------------------------------------*/

/** The bad sequences the install state of the target records, in any product and channel */
void
GetBadSequences( const TTarget& target, CORE::CString::StringVector& sequences )
{GUCEF_TRACE;

    sequences.clear();
    const PRODMAN::CUpdateTargetSettings& settings = target.GetSettings();
    CORE::CString codec = settings.engine.documentCodec;
    if ( codec.IsNULLOrEmpty() )
        codec = PATCHER::CProductUpdaterSettings::DefaultDocumentCodec;
    PATCHER::CInstallStateStore store( PATCHER::CReleaseRepository::NormaliseVfsPath( settings.installRoot ), codec );
    PATCHER::CInstallState state;
    PATCHER::CInstallStateStore::TLoadSource source = PATCHER::CInstallStateStore::LOADED_NONE;
    if ( !store.Load( state, source ) )
        return;
    const PATCHER::CInstallState::TBadSequenceMap& bad = state.GetBadSequences();
    for ( PATCHER::CInstallState::TBadSequenceMap::const_iterator i = bad.begin(); i != bad.end(); ++i )
    {
        const PATCHER::CInstallState::TSequenceSet& set = (*i).second;
        for ( PATCHER::CInstallState::TSequenceSet::const_iterator s = set.begin(); s != set.end(); ++s )
            sequences.push_back( CORE::ToString( (*s) ) );
    }
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CPatchingServiceApp::CPatchingServiceApp( const CCommandLine& commandLine, const CORE::CString& configFilePath )
    : CORE::CObservingNotifier()
    , CORE::CGloballyConfigurable( false )
    , m_commandLine( commandLine )
    , m_configFilePath( configFilePath )
    , m_settings()
    , m_configLoaded( false )
    , m_configError( "the settings file has no section \"" + ConfigSectionName + "\"" )
    , m_workStartTrigger()
    , m_timer( CORE::CCoreGlobal::Instance()->GetPulseGenerator(), PRODMAN::CUpdateServiceSettings::DefaultPulseIntervalMs )
    , m_stopSignals( CORE::CCoreGlobal::Instance()->GetPulseGenerator() )
    , m_lifecycle( CORE::CCoreGlobal::Instance()->GetPulseGenerator() )
    , m_serviceControl()
    , m_probeFactory()
    , m_contentUpdateSettings()
    , m_contentRegistry()
    , m_contentStrategyRegistered( false )
    , m_mounts( VFS::CVfsGlobal::Instance()->GetVfs() )
    , m_coordinator( GUCEF_NULL )
    , m_fleetHandler( GUCEF_NULL )
    , m_hubLink( GUCEF_NULL )
    , m_hubShares( GUCEF_NULL )
    , m_credentialStore( GUCEF_NULL )
    , m_hubCheck( *this, CServiceHealthCheck::KIND_HUB )
    , m_hubCheckRegistered( false )
    , m_configMounted( false )
    , m_livenessCheck( *this, CServiceHealthCheck::KIND_LIVENESS )
    , m_readinessCheck( *this, CServiceHealthCheck::KIND_READINESS )
    , m_targetChecks()
    , m_healthRegistered( false )
    , m_healthServer( GUCEF_NULL )
    , m_healthEndpoints( GUCEF_NULL )
    , m_workStarted( false )
    , m_recovered( false )
    , m_stopRequested( false )
    , m_stopReason()
    , m_stopping( false )
    , m_coordinatorShutDown( false )
    , m_finished( false )
    , m_exitCode( ExitOk )
    , m_lastInfoMs( 0 )
    , m_verbRunning( false )
    , m_verbLinkWaiting( false )
    , m_verbLinkDeadlineMs( 0 )
    , m_verbTargets()
    , m_verbQueued()
    , m_verbSerial( 0 )
    , m_launcher()
    , m_verbFuture( CORE::TASKSTATUS_UNDEFINED )
    , m_verbFutureActive( false )
    , m_verbFailures( 0 )
{GUCEF_TRACE;

    // the work starts once the application cycles and the VFS has its configuration (it comes with the global config)
    CORE::CGUCEFApplication& application = CORE::CCoreGlobal::Instance()->GetApplication();
    VFS::CVFS& vfs = VFS::CVfsGlobal::Instance()->GetVfs();
    m_workStartTrigger.SubscribeAndAddEventToTriggerCriterea( &application, CORE::CGUCEFApplication::FirstCycleEvent );
    m_workStartTrigger.SubscribeAndAddEventToTriggerCriterea( &vfs, VFS::CVFS::VfsInitializationCompletedEvent );

    TEventCallback onWorkStart( this, &CPatchingServiceApp::OnWorkStart );
    SubscribeTo( &m_workStartTrigger, CORE::CEventAggregateTrigger::AggregateTriggerEvent, onWorkStart );
    TEventCallback onTick( this, &CPatchingServiceApp::OnTick );
    SubscribeTo( &m_timer, CORE::CTimer::TimerUpdateEvent, onTick );
    TEventCallback onStop( this, &CPatchingServiceApp::OnStopRequested );
    SubscribeTo( &m_stopSignals, CORE::CServiceStopSignals::StopRequestedEvent, onStop );
    TEventCallback onAvailable( this, &CPatchingServiceApp::OnRepositoryAvailable );
    SubscribeTo( &m_mounts, PRODMAN::CUpdateServiceMounts::RepositoryMountedEvent, onAvailable );
    SubscribeTo( &m_mounts, PRODMAN::CUpdateServiceMounts::RepositoryRefreshedEvent, onAvailable );
}

/*-------------------------------------------------------------------------*/

CPatchingServiceApp::~CPatchingServiceApp()
{GUCEF_TRACE;

    Finish();
    UnsubscribeAllFromObserver();
}

/*-------------------------------------------------------------------------*/

bool
CPatchingServiceApp::SaveConfig( CORE::CDataNode& globalConfig ) const
{GUCEF_TRACE;

    CORE::CDataNode* section = globalConfig.AddChild( ConfigSectionName, GUCEF_DATATYPE_OBJECT );
    return GUCEF_NULL != section && m_settings.SaveConfig( *section );
}

/*-------------------------------------------------------------------------*/

bool
CPatchingServiceApp::LoadConfig( const CORE::CDataNode& globalConfig )
{GUCEF_TRACE;

    const CORE::CDataNode* section = globalConfig.FindChild( ConfigSectionName );
    if ( GUCEF_NULL == section )
    {
        m_configLoaded = false;
        m_configError = "the settings file has no section \"" + ConfigSectionName + "\"";
        return false;
    }

    PRODMAN::CUpdateServiceSettings settings;
    CORE::CString error;
    if ( !settings.Load( *section, error ) || !settings.IsValid( error ) )
    {
        m_configLoaded = false;
        m_configError = "the settings are refused: " + error;
        return false;
    }
    for ( size_t i=0; i<settings.targets.size(); ++i )
    {
        const PRODMAN::CUpdateTargetSettings& target = settings.targets[ i ].target;
        if ( PRODMAN::CUpdateTargetSettings::HEALTHTYPE_EXTERNAL == target.healthType && !CHttpHealthProbeFactory::AreParametersValid( target, error ) )
        {
            m_configLoaded = false;
            m_configError = "the settings are refused: " + error;
            return false;
        }
    }

    // what the guppack strategy trusts; absent: no key is trusted, and a pack that needs one is fetched whole
    PATCHER::CGupPackContentUpdateSettings contentUpdate;
    if ( settings.hasContentUpdate && !contentUpdate.LoadConfig( settings.contentUpdate ) )
    {
        m_configLoaded = false;
        m_configError = "the settings are refused: the section \"contentUpdate\" holds a pack key that is not 64 hex digits";
        return false;
    }

    m_settings = settings;
    m_contentUpdateSettings = contentUpdate;
    m_configLoaded = true;
    m_configError.Clear();
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CPatchingServiceApp::IsConfigured( CORE::CString& error ) const
{GUCEF_TRACE;

    error = m_configError;
    return m_configLoaded;
}

/*-------------------------------------------------------------------------*/

const PRODMAN::CUpdateServiceSettings&
CPatchingServiceApp::GetSettings( void ) const
{GUCEF_TRACE;

    return m_settings;
}

/*-------------------------------------------------------------------------*/

PRODMAN::CUpdateCoordinator*
CPatchingServiceApp::GetCoordinator( void )
{GUCEF_TRACE;

    return m_coordinator;
}

/*-------------------------------------------------------------------------*/

PRODMAN::CUpdateServiceMounts&
CPatchingServiceApp::GetMounts( void )
{GUCEF_TRACE;

    return m_mounts;
}

/*-------------------------------------------------------------------------*/

PRODMAN::CFleetHubLink*
CPatchingServiceApp::GetHubLink( void )
{GUCEF_TRACE;

    return m_hubLink;
}

/*-------------------------------------------------------------------------*/

PRODMAN::CFleetHubShareMounts*
CPatchingServiceApp::GetHubShares( void )
{GUCEF_TRACE;

    return m_hubShares;
}

/*-------------------------------------------------------------------------*/

AUTH::CFileCredentialStore&
CPatchingServiceApp::GetCredentialStore( void )
{GUCEF_TRACE;

    if ( GUCEF_NULL == m_credentialStore )
    {
        // the store of the section Hub, else the one of the application in its data directory (owner only, encrypted)
        CORE::CString directory = m_settings.hub.credentialDirectory;
        if ( directory.IsNULLOrEmpty() )
            directory = CORE::CombinePath( CORE::CombinePath( "$APPDATADIR$", AppName ), "Auth" );
        m_credentialStore = GUCEF_NEW AUTH::CFileCredentialStore( directory );
    }
    return *m_credentialStore;
}

/*-------------------------------------------------------------------------*/

bool
CPatchingServiceApp::IsRecovered( void ) const
{GUCEF_TRACE;

    return m_recovered;
}

/*-------------------------------------------------------------------------*/

Int32
CPatchingServiceApp::GetExitCode( void ) const
{GUCEF_TRACE;

    return m_exitCode;
}

/*-------------------------------------------------------------------------*/

UInt64
CPatchingServiceApp::NowUtcMs( void )
{GUCEF_TRACE;

    return CORE::CDateTime::NowUTCDateTime().ToUnixEpochBasedTicksInMillisecs();
}

/*-------------------------------------------------------------------------*/

UInt64
CPatchingServiceApp::NowMonotonicMs( void )
{GUCEF_TRACE;

    return CORE::CSystemMonotonicClock::Instance().GetMonotonicTimeInMs();
}

/*-------------------------------------------------------------------------*/

void
CPatchingServiceApp::Say( const CORE::CString& line )
{GUCEF_TRACE;

    GUCEF_CONSOLE_LOG( CORE::LOGLEVEL_IMPORTANT, line );
    GUCEF_LOG( CORE::LOGLEVEL_NORMAL, AppName << ": " << line );
}

/*-------------------------------------------------------------------------*/

Int32
CPatchingServiceApp::RunValidate( void )
{GUCEF_TRACE;

    CORE::CString error;
    if ( !IsConfigured( error ) )
    {
        Say( "validate: " + error );
        return ExitFailure;
    }
    Say( "validate: the settings are valid: " + CORE::ToString( (UInt32) m_settings.repositories.size() ) + " repositories, " +
         CORE::ToString( (UInt32) m_settings.targets.size() ) + " targets" );
    PRODMAN::TUpdateTargetSettingsVector targets;
    m_settings.GetCoordinatorTargets( targets, error );
    CORE::CString::StringVector stopOrder;
    CORE::CString::StringVector startOrder;
    if ( PRODMAN::CUpdateCoordinator::ComputeOrders( targets, stopOrder, startOrder, error ) )
    {
        CORE::CString order;
        for ( size_t i=0; i<startOrder.size(); ++i )
            order += ( 0 == i ? "" : ", " ) + startOrder[ i ];
        Say( "validate: start order " + ( order.IsNULLOrEmpty() ? CORE::CString( "(none)" ) : order ) );
    }
    for ( size_t i=0; i<targets.size(); ++i )
    {
        const PRODMAN::CUpdateServiceTargetSettings* target = m_settings.FindTarget( targets[ i ].id );
        Say( "validate: target " + targets[ i ].id + ": " + targets[ i ].product + ( targets[ i ].channel.IsNULLOrEmpty() ? CORE::CString::Empty : "/" + targets[ i ].channel ) +
             ", installed in " + ( GUCEF_NULL != target ? target->installPath : CORE::CString::Empty ) + ", kind " +
             PRODMAN::CUpdateTargetSettings::TargetKindToString( targets[ i ].kind ) + ", policy " + PRODMAN::CUpdateTargetSettings::UpdatePolicyToString( targets[ i ].policy ) );
        if ( !targets[ i ].launch.IsEmpty() )
        {
            // the plan is valid (the settings are); what it starts on this platform is what the verb launch runs
            PRODMAN::CLaunchDescriptor::SPlan plan;
            CORE::CString planError;
            if ( targets[ i ].launch.Resolve( plan, planError ) )
                Say( "validate: target " + targets[ i ].id + ": launch plan: " + plan.executable + ( plan.arguments.empty() ? CORE::CString::Empty : " with " + CORE::ToString( (UInt32) plan.arguments.size() ) + " arguments" ) +
                     ( plan.waitForExit ? ", waits for the exit" : "" ) + ( plan.detach ? ", detached" : "" ) );
            else
                Say( "validate: target " + targets[ i ].id + ": launch plan: none for this platform: " + planError );
        }
    }
    if ( m_settings.hub.enabled )
    {
        Say( "validate: the hub link is enabled: discovery " + m_settings.hub.discovery + ", " + CORE::ToString( (UInt32) m_settings.hub.addresses.size() ) +
             " addresses, the credentials in the slot \"" + m_settings.hub.credentials + "\"" );
    }
    return ExitOk;
}

/*-------------------------------------------------------------------------*/

void
CPatchingServiceApp::OnWorkStart( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData )
{GUCEF_TRACE;

    if ( m_workStarted )
        return;
    m_workStarted = true;

    CORE::PulseGeneratorPtr pulse = CORE::CCoreGlobal::Instance()->GetPulseGenerator();
    pulse->RequestPulseInterval( m_settings.pulseIntervalMs < 25 ? m_settings.pulseIntervalMs : 25 );
    m_timer.SetInterval( m_settings.pulseIntervalMs );
    m_timer.SetEnabled( true );

    // pairing needs neither the mounts nor the coordinator
    if ( CCommandLine::VERB_PAIR == m_commandLine.verb )
    {
        RunPair();
        return;
    }

    CORE::CString error;
    if ( !StartWork( error ) )
    {
        if ( CCommandLine::VERB_NONE == m_commandLine.verb )
        {
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_CRITICAL, AppName << ": The service does not start: " << error );
            m_lifecycle.Fail( error );
        }
        Say( CORE::CString( CCommandLine::VerbToString( m_commandLine.verb ) ) + ": " + error );
        m_exitCode = ExitFailure;
        BeginStop( "the start failed" );
        return;
    }

    if ( CCommandLine::VERB_NONE == m_commandLine.verb )
    {
        if ( !StartResident( error ) )
        {
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_CRITICAL, AppName << ": The service does not start: " << error );
            m_lifecycle.Fail( error );
            m_exitCode = ExitFailure;
            BeginStop( "the start failed" );
        }
        return;
    }

    // a verb that reads a repository of the source hubShare needs a link to the hub for the share: a short-lived one
    if ( ( CCommandLine::VERB_CHECK == m_commandLine.verb || CCommandLine::VERB_UPDATE == m_commandLine.verb ||
           CCommandLine::VERB_REPAIR == m_commandLine.verb ) && m_settings.hub.enabled )
    {
        CORE::CString linkError;
        if ( StartVerbHubLink( linkError ) )
        {
            m_verbLinkWaiting = true;
            m_verbLinkDeadlineMs = NowMonotonicMs() + VerbLinkWaitMs;
            return;
        }
        if ( !linkError.IsNULLOrEmpty() )
            Say( CORE::CString( CCommandLine::VerbToString( m_commandLine.verb ) ) + ": the link to the hub does not start: " + linkError );
    }
    StartVerb();
}

/*-------------------------------------------------------------------------*/

bool
CPatchingServiceApp::StartWork( CORE::CString& error )
{GUCEF_TRACE;

    error.Clear();
    VFS::CVFS& vfs = VFS::CVfsGlobal::Instance()->GetVfs();
    m_lifecycle.Transition( CORE::SERVICELIFECYCLE_LOADING, "the settings are read" );

    // the files that come with the settings, such as a key file, are reached at "config/..."
    const CORE::CString configDir = CORE::StripFilename( m_configFilePath );
    if ( !configDir.IsNULLOrEmpty() && CORE::DirExists( configDir ) )
    {
        m_configMounted = vfs.AddRoot( configDir, ConfigArchiveName, false, false, ConfigMountPath );
        if ( !m_configMounted )
            GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, AppName << ": The directory of the settings \"" << configDir << "\" cannot be mounted at \"" << ConfigMountPath << "\"" );
    }

    // how services are stopped and started
    if ( !m_settings.serviceControl.command.IsNULLOrEmpty() )
        m_serviceControl.SetControlCommand( m_settings.serviceControl.command );
    m_serviceControl.SetScope( m_settings.serviceControl.IsUserScope() ? CORE::CSystemServiceControl::SCOPE_USER : CORE::CSystemServiceControl::SCOPE_SYSTEM );

    // the mounts: the installs are needed, a repository that is not there now is tried again
    if ( !m_mounts.SetSettings( m_settings, error ) || !m_mounts.MountInstallRoots( error ) )
        return false;
    m_mounts.MountRepositories( NowMonotonicMs() );

    PRODMAN::TUpdateTargetSettingsVector targets;
    if ( !m_settings.GetCoordinatorTargets( targets, error ) )
        return false;
    // a verb is a process of its own, never the service: a target with selfUpdate applies in it (the helper of a self update is that verb)
    if ( CCommandLine::VERB_NONE != m_commandLine.verb )
    {
        for ( size_t i=0; i<targets.size(); ++i )
            targets[ i ].selfUpdate = false;
    }
    m_coordinator = GUCEF_NEW PRODMAN::CUpdateCoordinator( CORE::CCoreGlobal::Instance()->GetPulseGenerator(), &m_serviceControl, &m_probeFactory );
    m_coordinator->SetMaxParallelPrepares( m_settings.pools.maxParallelPrepares );
    if ( !m_coordinator->SetTargets( targets, error ) )
        return false;
    ConfigureSelfUpdate();
    m_coordinator->SetSelfUpdateLauncher( &m_selfUpdateHelper );

    // the delivery of packs by deltas: the strategy of the pack library, for the targets whose policy asks for it
    if ( !m_contentStrategyRegistered )
        m_contentStrategyRegistered = PATCHER::CContentUpdateRegistry::RegisterGupPackStrategy( m_contentRegistry, m_contentUpdateSettings );
    m_coordinator->SetContentUpdateRegistry( &m_contentRegistry );
    // the service waits for an install script that has the install (up to an hour); a verb fails at once and says why
    m_coordinator->SetApplyLockWaitMs( CCommandLine::VERB_NONE == m_commandLine.verb ? 3600000 : 0 );
    return true;
}

/*-------------------------------------------------------------------------*/

void
CPatchingServiceApp::ConfigureSelfUpdate( void )
{GUCEF_TRACE;

    // the helper is this executable with the settings of this run: the same settings file and plugin file
    PRODMAN::CSelfUpdateHelper::SSettings helper;
    helper.arguments.push_back( "apply-self-update" );
    helper.arguments.push_back( "{target}" );
    helper.arguments.push_back( "configPath=" + CORE::RelativePath( m_configFilePath ) );
    if ( !m_commandLine.bootstrapConfigPath.IsNULLOrEmpty() )
        helper.arguments.push_back( "bootstrapConfigPath=" + CORE::RelativePath( m_commandLine.bootstrapConfigPath ) );
    CORE::CString logFile = m_settings.logging.logFile;
    if ( logFile.IsNULLOrEmpty() )
        logFile = CORE::CombinePath( CORE::StripFilename( CORE::RelativePath( m_configFilePath ) ), CORE::CString( AppName ) + "_apply-self-update_log.txt" );
    else
        logFile = CORE::RelativePath( logFile ) + ".apply-self-update.txt";
    helper.arguments.push_back( "logFile=" + logFile );

    CORE::CString command = m_settings.selfUpdate.launchCommand;
    #if ( GUCEF_PLATFORM == GUCEF_PLATFORM_LINUX )
    if ( command.IsNULLOrEmpty() )
        command = "systemd-run";
    #endif
    if ( command.Equals( "none", false ) )
        command.Clear();
    helper.launchCommand = command;
    helper.launchOptions = m_settings.selfUpdate.launchOptions;
    if ( !command.IsNULLOrEmpty() && m_settings.serviceControl.IsUserScope() && helper.launchOptions.empty() )
        helper.launchOptions.push_back( "--user" );
    helper.copyToHelperDirectory = m_settings.selfUpdate.copyToHelperDirectory;
    helper.keepCopies = m_settings.selfUpdate.keepCopies;
    m_selfUpdateHelper.SetSettings( helper );
}

/*-------------------------------------------------------------------------*/

PRODMAN::CSelfUpdateHelper&
CPatchingServiceApp::GetSelfUpdateHelper( void )
{GUCEF_TRACE;

    return m_selfUpdateHelper;
}

/*-------------------------------------------------------------------------*/

bool
CPatchingServiceApp::StartResident( CORE::CString& error )
{GUCEF_TRACE;

    CORE::CServiceHealthRegistry& registry = CORE::CCoreGlobal::Instance()->GetServiceHealthRegistry();
    registry.SetPulseGenerator( CORE::CCoreGlobal::Instance()->GetPulseGenerator() );
    registry.SetCheckIntervalInMs( m_settings.health.checkIntervalMs );
    registry.SetStalenessInMs( m_settings.health.stalenessMs );
    registry.SetStarted( false );
    RegisterHealthChecks();
    if ( m_settings.health.httpEnabled && !StartHealthEndpoints( error ) )
        return false;

    // what interrupted applies left is finished or undone first, in the start order
    CORE::CString::StringVector errors;
    if ( !m_coordinator->Recover( &errors ) )
    {
        for ( size_t i=0; i<errors.size(); ++i )
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, AppName << ": A recovery failed, the target needs attention: " << errors[ i ] );
    }
    m_recovered = true;

    // the copies of the helper of an earlier self update are of no use any more (the newest stays: its helper may still be deciding)
    for ( size_t i=0; i<m_settings.targets.size(); ++i )
    {
        if ( m_settings.targets[ i ].target.selfUpdate )
            PRODMAN::CSelfUpdateHelper::PruneHelperCopies( m_settings.targets[ i ].GetEffectiveInstallRoot(), m_settings.selfUpdate.keepCopies );
    }

    // the hub link after the recovery: the fleet handler resumes the orders that were under way from what it left
    if ( m_settings.hub.enabled && !StartHubLink( error ) )
    {
        GUCEF_WARNING_LOG( CORE::LOGLEVEL_IMPORTANT, AppName << ": The link to the fleet hub does not start: " << error << "; the targets follow their own policies" );
        StopHubLink();
    }
    registry.SetStarted( true );

    CORE::CString::StringVector onStart;
    for ( size_t i=0; i<m_settings.targets.size(); ++i )
        if ( m_settings.targets[ i ].updateOnStart )
            onStart.push_back( m_settings.targets[ i ].target.id );
    RequestPolicyRuns( onStart, "the start of the service" );

    UpdateLifecycle();
    if ( CORE::SERVICELIFECYCLE_LOADING == m_lifecycle.GetState() )
        m_lifecycle.Transition( m_lifecycle.GetConditions().empty() ? CORE::SERVICELIFECYCLE_READY : CORE::SERVICELIFECYCLE_DEGRADED, "the targets are recovered" );
    registry.EvaluateChecks();
    GUCEF_LOG( CORE::LOGLEVEL_IMPORTANT, AppName << ": " << CORE::ServiceLifecycleStateToString( m_lifecycle.GetState() ) << ", " <<
        m_coordinator->GetTargetCount() << " targets" << ( GUCEF_NULL != m_healthServer ? ", health on port " + CORE::ToString( m_healthServer->GetBoundPort() ) : CORE::CString::Empty ) );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CPatchingServiceApp::StartHealthEndpoints( CORE::CString& error )
{GUCEF_TRACE;

    WEB::CHttpServerSettings serverSettings;
    serverSettings.bindAddress = m_settings.health.bindAddress;
    m_healthServer = GUCEF_NEW WEB::CHTTPServer( CORE::CCoreGlobal::Instance()->GetPulseGenerator(), GUCEF_NULL, &serverSettings );
    m_healthEndpoints = GUCEF_NEW WEB::CServiceHealthHttpEndpoints( CORE::CCoreGlobal::Instance()->GetServiceHealthRegistry() );
    if ( m_settings.health.checkDetails.Equals( "included", false ) )
        m_healthEndpoints->SetCheckDetails( WEB::CServiceHealthHttpEndpoints::CHECKDETAILS_INCLUDED );
    else
    if ( m_settings.health.checkDetails.Equals( "omitted", false ) )
        m_healthEndpoints->SetCheckDetails( WEB::CServiceHealthHttpEndpoints::CHECKDETAILS_OMITTED );
    if ( !m_healthEndpoints->RegisterWith( *m_healthServer ) || !m_healthServer->ListenOnPort( m_settings.health.port ) )
    {
        error = "the health endpoints cannot listen on " + m_settings.health.bindAddress + ":" + CORE::ToString( (UInt32) m_settings.health.port );
        return false;
    }
    GUCEF_LOG( CORE::LOGLEVEL_NORMAL, AppName << ": The health endpoints listen on " << m_settings.health.bindAddress << ":" << m_healthServer->GetBoundPort() );
    return true;
}

/*-------------------------------------------------------------------------*/

void
CPatchingServiceApp::RegisterHealthChecks( void )
{GUCEF_TRACE;

    if ( m_healthRegistered )
        return;
    CORE::CServiceHealthRegistry& registry = CORE::CCoreGlobal::Instance()->GetServiceHealthRegistry();
    registry.RegisterLivenessCheck( &m_livenessCheck );
    registry.RegisterReadinessCheck( &m_readinessCheck );
    for ( size_t i=0; i<m_settings.targets.size(); ++i )
    {
        CServiceHealthCheck* check = GUCEF_NEW CServiceHealthCheck( *this, CServiceHealthCheck::KIND_TARGET, m_settings.targets[ i ].target.id );
        m_targetChecks.push_back( check );
        registry.RegisterReadinessCheck( check );
    }
    if ( m_settings.hub.enabled )
    {
        // a readiness check that warns at worst: without a hub the targets still update by their schedules
        registry.RegisterReadinessCheck( &m_hubCheck );
        m_hubCheckRegistered = true;
    }
    m_healthRegistered = true;
}

/*-------------------------------------------------------------------------*/

void
CPatchingServiceApp::UnregisterHealthChecks( void )
{GUCEF_TRACE;

    if ( !m_healthRegistered )
        return;
    CORE::CServiceHealthRegistry& registry = CORE::CCoreGlobal::Instance()->GetServiceHealthRegistry();
    registry.SetStarted( false );
    registry.UnregisterLivenessCheck( &m_livenessCheck );
    registry.UnregisterReadinessCheck( &m_readinessCheck );
    for ( size_t i=0; i<m_targetChecks.size(); ++i )
    {
        registry.UnregisterReadinessCheck( m_targetChecks[ i ] );
        GUCEF_DELETE m_targetChecks[ i ];
    }
    m_targetChecks.clear();
    if ( m_hubCheckRegistered )
    {
        registry.UnregisterReadinessCheck( &m_hubCheck );
        m_hubCheckRegistered = false;
    }
    m_healthRegistered = false;
}

/*-------------------------------------------------------------------------*/

CORE::TServiceHealthState
CPatchingServiceApp::EvaluateHealth( CServiceHealthCheck::TKind kind, const CORE::CString& targetId, CORE::CString& detail )
{GUCEF_TRACE;

    switch ( kind )
    {
        case CServiceHealthCheck::KIND_LIVENESS:
        {
            if ( CORE::SERVICELIFECYCLE_FAILED == m_lifecycle.GetState() )
            {
                detail = "the service failed: " + m_lifecycle.GetReason();
                return CORE::HEALTH_FAIL;
            }
            detail = GUCEF_NULL != m_coordinator ? "the coordinator runs" : "the service starts";
            return CORE::HEALTH_PASS;
        }
        case CServiceHealthCheck::KIND_READINESS:
        {
            if ( m_stopping )
            {
                detail = "the service stops";
                return CORE::HEALTH_FAIL;
            }
            if ( !m_recovered || GUCEF_NULL == m_coordinator )
            {
                detail = "the targets are being recovered";
                return CORE::HEALTH_FAIL;
            }
            PRODMAN::CUpdateCoordinator::TStatusVector statuses;
            m_coordinator->GetStatus( statuses );
            for ( size_t i=0; i<statuses.size(); ++i )
            {
                if ( TTarget::TARGETSTATE_APPLYING == statuses[ i ].state || TTarget::TARGETSTATE_VERIFYING == statuses[ i ].state )
                {
                    detail = "the target \"" + statuses[ i ].id + "\" applies a release";
                    return CORE::HEALTH_WARN;
                }
            }
            detail = "every target is recovered";
            return CORE::HEALTH_PASS;
        }
        case CServiceHealthCheck::KIND_HUB:
        {
            if ( GUCEF_NULL == m_hubLink )
            {
                detail = m_settings.hub.enabled ? "the link to the hub did not start (the log has the reason)" : "off";
                return m_settings.hub.enabled ? CORE::HEALTH_WARN : CORE::HEALTH_PASS;
            }
            const PRODMAN::CFleetHubLink::TLinkState state = m_hubLink->GetState();
            const CORE::CString lastError = m_hubLink->GetLastError();
            switch ( state )
            {
                case PRODMAN::CFleetHubLink::LINKSTATE_LINKED:
                {
                    detail = "linked to the hub as the device " + m_hubLink->GetDeviceId();
                    return CORE::HEALTH_PASS;
                }
                case PRODMAN::CFleetHubLink::LINKSTATE_UNPAIRED:
                {
                    detail = "not paired with a hub (the verb pair): " + lastError;
                    return CORE::HEALTH_WARN;
                }
                case PRODMAN::CFleetHubLink::LINKSTATE_UNSUPPORTED:
                {
                    detail = "the hub has no fleet support; tried again later";
                    return CORE::HEALTH_WARN;
                }
                case PRODMAN::CFleetHubLink::LINKSTATE_REFUSED:
                {
                    detail = "refused by the hub: " + lastError;
                    return CORE::HEALTH_WARN;
                }
                default:
                {
                    detail = "the hub is not reached (" + CORE::CString( PRODMAN::CFleetHubLink::LinkStateToString( state ) ) + ")" +
                             ( lastError.IsNULLOrEmpty() ? CORE::CString::Empty : ": " + lastError );
                    return CORE::HEALTH_WARN;
                }
            }
        }
        case CServiceHealthCheck::KIND_TARGET:
        default:
        {
            if ( !m_mounts.IsTargetAvailable( targetId ) )
            {
                detail = "unavailable: " + m_mounts.DescribeUnavailability( targetId );
                return CORE::HEALTH_WARN;
            }
            TTarget* target = GUCEF_NULL != m_coordinator ? m_coordinator->FindTarget( targetId ) : GUCEF_NULL;
            if ( GUCEF_NULL == target )
            {
                detail = "not known to the coordinator";
                return CORE::HEALTH_WARN;
            }
            const TTarget::SStatus status = target->GetStatus();
            if ( TTarget::TARGETSTATE_UNAVAILABLE == status.state || TTarget::TARGETSTATE_FAILED == status.state )
            {
                detail = CORE::CString( TTarget::StateToString( status.state ) ) + ": " + status.lastError;
                return CORE::HEALTH_WARN;
            }
            detail = CORE::CString( TTarget::StateToString( status.state ) ) + ", " + VersionText( status.installedSequence, status.installedVersion );
            return CORE::HEALTH_PASS;
        }
    }
}

/*-------------------------------------------------------------------------*/

void
CPatchingServiceApp::UpdateLifecycle( void )
{GUCEF_TRACE;

    for ( size_t i=0; i<m_settings.targets.size(); ++i )
    {
        const CORE::CString& id = m_settings.targets[ i ].target.id;
        const CORE::CString condition = "TARGET_UNAVAILABLE:" + id;
        if ( m_mounts.IsTargetAvailable( id ) )
            m_lifecycle.ClearCondition( condition );
        else
            m_lifecycle.SetCondition( condition, m_mounts.DescribeUnavailability( id ) );
    }

    const UInt64 now = NowMonotonicMs();
    if ( 0 == m_lastInfoMs || now - m_lastInfoMs >= 5000 )
    {
        m_lastInfoMs = now;
        CORE::CValueList info;
        info.Set( "service", AppName );
        info.Set( "state", CORE::ServiceLifecycleStateToString( m_lifecycle.GetState() ) );
        info.Set( "targets", CORE::ToString( (UInt32) m_settings.targets.size() ) );
        CORE::CString::StringVector unavailable;
        m_mounts.GetUnavailableTargets( unavailable );
        info.Set( "unavailableTargets", CORE::ToString( (UInt32) unavailable.size() ) );
        info.Set( "hub", GUCEF_NULL != m_hubLink ? CORE::CString( PRODMAN::CFleetHubLink::LinkStateToString( m_hubLink->GetState() ) ) :
                                                   CORE::CString( m_settings.hub.enabled ? "not started" : "off" ) );
        CORE::CCoreGlobal::Instance()->GetServiceHealthRegistry().SetInfo( info );
    }
}

/*-------------------------------------------------------------------------*/

void
CPatchingServiceApp::RequestPolicyRuns( const CORE::CString::StringVector& targetIds, const CORE::CString& why )
{GUCEF_TRACE;

    if ( GUCEF_NULL == m_coordinator )
        return;
    for ( size_t i=0; i<targetIds.size(); ++i )
    {
        CORE::CString reason;
        if ( m_coordinator->RequestPolicyRun( targetIds[ i ], CORE::CString::Empty, &reason ) )
        {
            GUCEF_LOG( CORE::LOGLEVEL_NORMAL, AppName << ": The target \"" << targetIds[ i ] << "\" runs its policy for " << why );
        }
        else
        {
            GUCEF_LOG( CORE::LOGLEVEL_NORMAL, AppName << ": The target \"" << targetIds[ i ] << "\" does not run its policy for " << why << ": " << reason );
        }
    }
}

/*-------------------------------------------------------------------------*/

void
CPatchingServiceApp::OnRepositoryAvailable( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData )
{GUCEF_TRACE;

    // only the resident service acts on it, and only once it recovered: the start runs what it runs itself
    if ( CCommandLine::VERB_NONE != m_commandLine.verb || !m_recovered || m_stopping || GUCEF_NULL == eventData )
        return;
    const CORE::CString& repositoryId = static_cast< CORE::TCloneableString* >( eventData )->GetData();
    CORE::CString::StringVector targetIds;
    m_settings.GetTargetsOfRepository( repositoryId, targetIds );
    const bool newer = PRODMAN::CUpdateServiceMounts::RepositoryRefreshedEvent == eventId;
    RequestPolicyRuns( targetIds, newer ? "a newer release in the repository \"" + repositoryId + "\"" : "the repository \"" + repositoryId + "\" that is available again" );
}

/*-------------------------------------------------------------------------*/

void
CPatchingServiceApp::OnStopRequested( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData )
{GUCEF_TRACE;

    // acted on at the next tick, not inside this notification
    BeginStop( "a stop signal" );
}

/*-------------------------------------------------------------------------*/

void
CPatchingServiceApp::BeginStop( const CORE::CString& reason )
{GUCEF_TRACE;

    if ( m_stopRequested )
        return;
    m_stopRequested = true;
    m_stopReason = reason;
    if ( !m_timer.GetEnabled() )
        m_timer.SetEnabled( true );
}

/*-------------------------------------------------------------------------*/

void
CPatchingServiceApp::OnTick( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData )
{GUCEF_TRACE;

    if ( m_stopping )
        return;
    if ( m_stopRequested )
    {
        StopNow();
        return;
    }
    if ( GUCEF_NULL == m_coordinator )
        return;

    if ( CCommandLine::VERB_NONE == m_commandLine.verb )
    {
        m_mounts.Update( NowMonotonicMs() );
        m_coordinator->Update( NowUtcMs() );
        if ( GUCEF_NULL != m_fleetHandler )
            m_fleetHandler->Update( NowUtcMs() );
        if ( GUCEF_NULL != m_hubLink )
            m_hubLink->Update( NowMonotonicMs() );
        UpdateLifecycle();
        return;
    }

    m_coordinator->Update( NowUtcMs() );
    if ( GUCEF_NULL != m_hubLink )
    {
        // the share of the hub comes online and goes with the link; the repositories follow it
        m_hubLink->Update( NowMonotonicMs() );
        m_mounts.Update( NowMonotonicMs() );
    }
    if ( m_verbLinkWaiting )
    {
        UpdateVerbHubLink();
        return;
    }
    if ( !m_verbRunning )
        return;
    switch ( m_commandLine.verb )
    {
        case CCommandLine::VERB_CHECK:
        case CCommandLine::VERB_UPDATE: UpdateCheckOrUpdate(); break;
        case CCommandLine::VERB_VERIFY:
        case CCommandLine::VERB_REPAIR: UpdateVerifyOrRepair(); break;
        case CCommandLine::VERB_LAUNCH: UpdateLaunch(); break;
        default: break;
    }
}

/*-------------------------------------------------------------------------*/

void
CPatchingServiceApp::StopNow( void )
{GUCEF_TRACE;

    m_stopping = true;
    GUCEF_LOG( CORE::LOGLEVEL_IMPORTANT, AppName << ": Stopping (" << m_stopReason << ")" );
    if ( m_lifecycle.IsServing() || CORE::SERVICELIFECYCLE_LOADING == m_lifecycle.GetState() )
        m_lifecycle.BeginDrain( m_stopReason, m_settings.shutdownApplyWaitMs );
    if ( m_healthRegistered )
        CORE::CCoreGlobal::Instance()->GetServiceHealthRegistry().EvaluateChecks();
    ShutdownCoordinator();
    if ( GUCEF_NULL != m_fleetHandler )
        m_fleetHandler->Update( NowUtcMs() );   // the outcomes of what the shutdown ended, while the hub may still hear them
    StopHubLink();
    m_timer.SetEnabled( false );
    if ( CORE::SERVICELIFECYCLE_DRAINING == m_lifecycle.GetState() )
        m_lifecycle.Transition( CORE::SERVICELIFECYCLE_STOPPED, "stopped in order" );
    CORE::CCoreGlobal::Instance()->GetApplication().Stop();
}

/*-------------------------------------------------------------------------*/

void
CPatchingServiceApp::ShutdownCoordinator( void )
{GUCEF_TRACE;

    if ( GUCEF_NULL == m_coordinator || m_coordinatorShutDown )
        return;
    m_coordinatorShutDown = true;
    m_coordinator->Shutdown( m_settings.shutdownApplyWaitMs );
    m_coordinator->Update( NowUtcMs() );
    if ( m_verbFutureActive )
    {
        m_launcher.RequestCancellation();
        m_launcher.Await( (Int32) m_settings.shutdownApplyWaitMs + 1000 );
        m_verbFutureActive = false;
    }
}

/*-------------------------------------------------------------------------*/

void
CPatchingServiceApp::Finish( void )
{GUCEF_TRACE;

    if ( m_finished )
        return;
    m_finished = true;
    m_timer.SetEnabled( false );

    // the stop of a Windows service comes as a stop of the application: the coordinator is shut down here then
    ShutdownCoordinator();
    UnregisterHealthChecks();
    if ( GUCEF_NULL != m_healthEndpoints )
        m_healthEndpoints->Unregister();
    if ( GUCEF_NULL != m_healthServer )
        m_healthServer->Close();
    GUCEF_DELETE m_healthEndpoints;
    m_healthEndpoints = GUCEF_NULL;
    GUCEF_DELETE m_healthServer;
    m_healthServer = GUCEF_NULL;

    // the link and its handler go before the coordinator they use
    StopHubLink();
    GUCEF_DELETE m_coordinator;
    m_coordinator = GUCEF_NULL;
    if ( m_contentStrategyRegistered )
    {
        // the threads of the pack library end before the application does
        m_contentRegistry.Clear();
        m_contentStrategyRegistered = false;
        GUPPACK::CGupPackGlobal::Deinstance();
    }
    GUCEF_DELETE m_credentialStore;
    m_credentialStore = GUCEF_NULL;
    m_mounts.UnmountAll();
    if ( m_configMounted )
    {
        VFS::CVfsGlobal::Instance()->GetVfs().UnmountArchiveByName( ConfigArchiveName );
        m_configMounted = false;
    }
}

/*-------------------------------------------------------------------------*/

bool
CPatchingServiceApp::SelectTargets( CORE::CString::StringVector& targetIds, CORE::CString& error ) const
{GUCEF_TRACE;

    targetIds.clear();
    if ( m_commandLine.IsAllTargets() )
    {
        // in the start order, so the answers come as the targets depend on each other
        const CORE::CString::StringVector& order = m_coordinator->GetStartOrder();
        targetIds = order;
        return true;
    }
    if ( GUCEF_NULL == m_coordinator->FindTarget( m_commandLine.target ) )
    {
        error = "there is no target \"" + m_commandLine.target + "\"";
        return false;
    }
    targetIds.push_back( m_commandLine.target );
    return true;
}

/*-------------------------------------------------------------------------*/

void
CPatchingServiceApp::StartVerb( void )
{GUCEF_TRACE;

    CORE::CString error;
    if ( !SelectTargets( m_verbTargets, error ) )
    {
        Say( CORE::CString( CCommandLine::VerbToString( m_commandLine.verb ) ) + ": " + error );
        EndVerb( ExitUsage );
        return;
    }
    m_verbRunning = true;
    m_verbFailures = 0;

    // the verbs that change an install finish or undo what an interrupted apply left first
    if ( CCommandLine::VERB_UPDATE == m_commandLine.verb || CCommandLine::VERB_REPAIR == m_commandLine.verb )
    {
        CORE::CString::StringVector errors;
        if ( !m_coordinator->Recover( &errors ) )
        {
            for ( size_t i=0; i<errors.size(); ++i )
                Say( "recover: " + errors[ i ] );
        }
    }

    switch ( m_commandLine.verb )
    {
        case CCommandLine::VERB_CHECK:
        case CCommandLine::VERB_UPDATE: StartCheckOrUpdate(); break;
        case CCommandLine::VERB_VERIFY:
        case CCommandLine::VERB_REPAIR: StartVerifyOrRepair(); break;
        case CCommandLine::VERB_LAUNCH: StartLaunch(); break;
        case CCommandLine::VERB_STATUS: ReportStatus(); break;
        default:
        {
            Say( CORE::CString( CCommandLine::VerbToString( m_commandLine.verb ) ) + ": not available" );
            EndVerb( ExitUsage );
            break;
        }
    }
}

/*-------------------------------------------------------------------------*/

void
CPatchingServiceApp::EndVerb( Int32 exitCode )
{GUCEF_TRACE;

    m_verbRunning = false;
    m_exitCode = exitCode;
    BeginStop( "the verb " + CORE::CString( CCommandLine::VerbToString( m_commandLine.verb ) ) + " is done" );
}

/*-------------------------------------------------------------------------*/

void
CPatchingServiceApp::StartCheckOrUpdate( void )
{GUCEF_TRACE;

    const bool update = CCommandLine::VERB_UPDATE == m_commandLine.verb;
    const char* verb = CCommandLine::VerbToString( m_commandLine.verb );
    m_verbSerial = m_coordinator->GetLastJobEndSerial();
    m_verbQueued.clear();
    for ( size_t i=0; i<m_verbTargets.size(); ++i )
    {
        const CORE::CString& id = m_verbTargets[ i ];
        if ( !m_mounts.IsTargetAvailable( id ) )
        {
            Say( CORE::CString( verb ) + " " + id + ": failed: unavailable: " + m_mounts.DescribeUnavailability( id ) );
            ++m_verbFailures;
            continue;
        }
        CORE::CString reason;
        // an explicit command: the apply does not wait for the policy or the window, the dependency rules stay
        const bool queued = update ? m_coordinator->RequestUpdate( id, CommandTag, true, &reason ) : m_coordinator->RequestCheck( id, CommandTag, &reason );
        if ( queued )
        {
            m_verbQueued.push_back( id );
        }
        else
        {
            Say( CORE::CString( verb ) + " " + id + ": failed: " + reason );
            ++m_verbFailures;
        }
    }
    if ( m_verbQueued.empty() )
        EndVerb( 0 == m_verbFailures ? ExitOk : ExitFailure );
}

/*-------------------------------------------------------------------------*/

void
CPatchingServiceApp::UpdateCheckOrUpdate( void )
{GUCEF_TRACE;

    for ( size_t i=0; i<m_verbQueued.size(); ++i )
    {
        TTarget* target = m_coordinator->FindTarget( m_verbQueued[ i ] );
        if ( GUCEF_NULL != target && ( target->IsBusy() || m_coordinator->HasPendingRequest( m_verbQueued[ i ] ) ) )
            return;
    }
    ReportCheckOrUpdate();
}

/*-------------------------------------------------------------------------*/

void
CPatchingServiceApp::ReportCheckOrUpdate( void )
{GUCEF_TRACE;

    const bool update = CCommandLine::VERB_UPDATE == m_commandLine.verb;
    const char* verb = CCommandLine::VerbToString( m_commandLine.verb );
    PRODMAN::CUpdateCoordinator::TJobEndVector ends;
    m_coordinator->GetJobEndsSince( m_verbSerial, ends );

    for ( size_t i=0; i<m_verbQueued.size(); ++i )
    {
        const CORE::CString& id = m_verbQueued[ i ];
        TTarget* target = m_coordinator->FindTarget( id );
        if ( GUCEF_NULL == target )
            continue;

        // the job that failed, else the latest one, of this target in this run
        const TTarget::SJobEnd* failed = GUCEF_NULL;
        const TTarget::SJobEnd* latest = GUCEF_NULL;
        for ( size_t e=0; e<ends.size(); ++e )
        {
            if ( ends[ e ].targetId != id )
                continue;
            latest = &ends[ e ];
            if ( !ends[ e ].success && GUCEF_NULL == failed )
                failed = &ends[ e ];
        }

        const TTarget::SStatus status = target->GetStatus();
        if ( GUCEF_NULL == latest )
        {
            Say( CORE::CString( verb ) + " " + id + ": failed: the job did not run" );
            ++m_verbFailures;
            continue;
        }
        if ( GUCEF_NULL != failed )
        {
            CORE::CString line = CORE::CString( verb ) + " " + id + ": failed: " + failed->error;
            if ( TEngineEvents::OUTCOME_ROLLED_BACK == failed->outcome )
                line += " (rolled back; " + VersionText( status.installedSequence, status.installedVersion ) + " stays installed)";
            Say( line );
            ++m_verbFailures;
            continue;
        }

        if ( update )
        {
            if ( TTarget::TARGETJOB_APPLY == latest->job )
            {
                CORE::CString packs;
                if ( status.packDeltas.packsApplied > 0 || status.packDeltas.packsFellBack > 0 )
                {
                    packs = "; packs: " + CORE::ToString( status.packDeltas.packsApplied ) + " made from deltas, " + CORE::ToString( status.packDeltas.bytesSaved ) +
                            " bytes saved, " + CORE::ToString( status.packDeltas.packsFellBack ) + " fetched whole" +
                            ( status.packDeltas.lastFallbackDetail.IsNULLOrEmpty() ? CORE::CString::Empty : " (" + status.packDeltas.lastFallbackDetail + ")" );
                }
                Say( "update " + id + ": installed " + VersionText( status.installedSequence, status.installedVersion ) + packs );
            }
            else
            if ( TEngineEvents::OUTCOME_SEQUENCE_KNOWN_BAD == latest->outcome )
                Say( "update " + id + ": the newer release was rolled back here before and is not tried again; " +
                     VersionText( status.installedSequence, status.installedVersion ) + " stays installed" );
            else
                Say( "update " + id + ": up to date at " + VersionText( status.installedSequence, status.installedVersion ) );
            continue;
        }

        switch ( status.state )
        {
            case TTarget::TARGETSTATE_UPDATE_AVAILABLE:
            {
                Say( "check " + id + ": an update is available: " + VersionText( status.availableSequence, status.availableVersion ) +
                     ( 0 == status.installedSequence ? ( status.external ? CORE::CString( ", an install of a package or script is there (kept as the rollback)" ) : CORE::CString( ", nothing is installed" ) ) : ", installed is " + VersionText( status.installedSequence, status.installedVersion ) ) );
                break;
            }
            case TTarget::TARGETSTATE_READY:
            {
                Say( "check " + id + ": up to date at " + VersionText( status.installedSequence, status.installedVersion ) );
                break;
            }
            default:
            {
                Say( "check " + id + ": " + TTarget::StateToString( status.state ) + ( status.lastError.IsNULLOrEmpty() ? CORE::CString::Empty : ": " + status.lastError ) );
                break;
            }
        }
    }
    EndVerb( 0 == m_verbFailures ? ExitOk : ExitFailure );
}

/*-------------------------------------------------------------------------*/

void
CPatchingServiceApp::StartVerifyOrRepair( void )
{GUCEF_TRACE;

    const bool repair = CCommandLine::VERB_REPAIR == m_commandLine.verb;
    const char* verb = CCommandLine::VerbToString( m_commandLine.verb );
    m_verbSerial = m_coordinator->GetLastJobEndSerial();
    m_verbQueued.clear();
    for ( size_t i=0; i<m_verbTargets.size(); ++i )
    {
        const CORE::CString& id = m_verbTargets[ i ];
        if ( repair && !m_mounts.IsTargetAvailable( id ) )
        {
            Say( "repair " + id + ": failed: unavailable: " + m_mounts.DescribeUnavailability( id ) );
            ++m_verbFailures;
            continue;
        }
        // requests of the coordinator, as the orders of a hub are: its queue and caps decide when they run, a repair never
        // beside a target it depends on or that depends on it, and the target and its dependents stop and start around it
        CORE::CString reason;
        const bool queued = repair ? m_coordinator->RequestRepair( id, CommandTag, &reason ) : m_coordinator->RequestVerify( id, CommandTag, &reason );
        if ( queued )
        {
            m_verbQueued.push_back( id );
        }
        else
        {
            Say( CORE::CString( verb ) + " " + id + ": failed: " + reason );
            ++m_verbFailures;
        }
    }
    if ( m_verbQueued.empty() )
        EndVerb( 0 == m_verbFailures ? ExitOk : ExitFailure );
}

/*-------------------------------------------------------------------------*/

void
CPatchingServiceApp::UpdateVerifyOrRepair( void )
{GUCEF_TRACE;

    for ( size_t i=0; i<m_verbQueued.size(); ++i )
    {
        TTarget* target = m_coordinator->FindTarget( m_verbQueued[ i ] );
        if ( GUCEF_NULL != target && ( target->IsBusy() || m_coordinator->HasPendingRequest( m_verbQueued[ i ] ) ) )
            return;
    }
    ReportVerifyOrRepair();
}

/*-------------------------------------------------------------------------*/

void
CPatchingServiceApp::ReportVerifyOrRepair( void )
{GUCEF_TRACE;

    const bool repair = CCommandLine::VERB_REPAIR == m_commandLine.verb;
    const char* verb = CCommandLine::VerbToString( m_commandLine.verb );
    PRODMAN::CUpdateCoordinator::TJobEndVector ends;
    m_coordinator->GetJobEndsSince( m_verbSerial, ends );

    for ( size_t i=0; i<m_verbQueued.size(); ++i )
    {
        const CORE::CString& id = m_verbQueued[ i ];
        const TTarget::SJobEnd* latest = GUCEF_NULL;
        for ( size_t e=0; e<ends.size(); ++e )
        {
            if ( ends[ e ].targetId == id )
                latest = &ends[ e ];
        }
        if ( GUCEF_NULL == latest )
        {
            Say( CORE::CString( verb ) + " " + id + ": failed: the job did not run" );
            ++m_verbFailures;
            continue;
        }

        CORE::CString files;
        for ( size_t f=0; f<latest->damagedFiles.size() && f<20; ++f )
            files += ( 0 == f ? "" : ", " ) + latest->damagedFiles[ f ];
        if ( latest->damagedFileCount > 20 )
            files += ", ...";

        if ( !latest->success )
        {
            Say( CORE::CString( verb ) + " " + id + ": failed: " + latest->error );
            ++m_verbFailures;
        }
        else
        if ( TEngineEvents::OUTCOME_VERIFIED_INTACT == latest->outcome )
        {
            Say( CORE::CString( verb ) + " " + id + ": intact, " + VersionText( latest->installedSequence, latest->targetVersion ) );
        }
        else
        if ( TEngineEvents::OUTCOME_VERIFIED_DAMAGED == latest->outcome )
        {
            Say( CORE::CString( verb ) + " " + id + ": damaged: " + CORE::ToString( latest->damagedFileCount ) + " files differ from the release: " + files );
            ++m_verbFailures;
        }
        else
        if ( repair && TEngineEvents::OUTCOME_REPAIRED == latest->outcome )
        {
            Say( "repair " + id + ": repaired " + CORE::ToString( latest->damagedFileCount ) + " files: " + files );
        }
        else
        {
            Say( CORE::CString( verb ) + " " + id + ": " + TEngineEvents::OutcomeToString( latest->outcome ) );
        }
    }
    EndVerb( 0 == m_verbFailures ? ExitOk : ExitFailure );
}

/*-------------------------------------------------------------------------*/

void
CPatchingServiceApp::StartLaunch( void )
{GUCEF_TRACE;

    // SelectTargets() gave the one target the command line names
    const CORE::CString id = m_verbTargets.empty() ? CORE::CString::Empty : m_verbTargets[ 0 ];
    TTarget* target = m_coordinator->FindTarget( id );
    if ( GUCEF_NULL == target )
    {
        Say( "launch " + id + ": failed: there is no such target" );
        EndVerb( ExitFailure );
        return;
    }
    const PRODMAN::CUpdateTargetSettings& settings = target->GetSettings();
    if ( settings.launch.IsEmpty() )
    {
        Say( "launch " + id + ": the target has no launch plan: the setting \"launch\" names the executable" );
        EndVerb( ExitUsage );
        return;
    }

    // a product the verb does not wait for outlives the verb: it is started detached whatever the plan says
    CORE::CString reason;
    m_verbFuture = m_launcher.LaunchAsync( settings, &reason, true );
    if ( !reason.IsNULLOrEmpty() )
    {
        Say( "launch " + id + ": failed: " + reason );
        EndVerb( ExitFailure );
        return;
    }
    m_verbFutureActive = true;
}

/*-------------------------------------------------------------------------*/

void
CPatchingServiceApp::UpdateLaunch( void )
{GUCEF_TRACE;

    if ( !m_verbFutureActive || m_launcher.IsBusy() )
        return;
    m_verbFutureActive = false;

    const CORE::CString id = m_verbTargets.empty() ? CORE::CString::Empty : m_verbTargets[ 0 ];
    PRODMAN::CProductLauncher::SResult result;
    if ( !m_launcher.GetLastResult( result ) )
    {
        Say( "launch " + id + ": failed: the launch ended without a result" );
        EndVerb( ExitFailure );
        return;
    }
    if ( !result.started )
    {
        Say( "launch " + id + ": failed: " + result.error );
        EndVerb( ExitFailure );
        return;
    }
    if ( !result.exited )
    {
        Say( "launch " + id + ": started " + result.executable + " as the process " + CORE::ToString( result.processId ) );
        EndVerb( ExitOk );
        return;
    }
    if ( !result.error.IsNULLOrEmpty() )
    {
        Say( "launch " + id + ": the process " + CORE::ToString( result.processId ) + " ended with the exit code " + CORE::ToString( result.exitCode ) + ": " + result.error );
        EndVerb( ExitFailure );
        return;
    }
    Say( "launch " + id + ": started " + result.executable + " as the process " + CORE::ToString( result.processId ) +
         ", it ended with the exit code " + CORE::ToString( result.exitCode ) );
    EndVerb( 0 == result.exitCode ? ExitOk : ExitFailure );
}

/*-------------------------------------------------------------------------*/

void
CPatchingServiceApp::ReportStatus( void )
{GUCEF_TRACE;

    CORE::CDataNode root( "status", GUCEF_DATATYPE_OBJECT );
    CORE::CDataNode* targetList = root.AddChild( "targets", GUCEF_DATATYPE_ARRAY );
    for ( size_t i=0; i<m_verbTargets.size() && GUCEF_NULL != targetList; ++i )
    {
        TTarget* target = m_coordinator->FindTarget( m_verbTargets[ i ] );
        if ( GUCEF_NULL == target )
            continue;
        const TTarget::SStatus status = target->GetStatus();
        const bool available = m_mounts.IsTargetAvailable( status.id );
        CORE::CDataNode* node = targetList->AddChild( "target", GUCEF_DATATYPE_OBJECT );
        if ( GUCEF_NULL == node )
            break;

        // a target none of whose repositories can be mounted is unavailable, whatever its install holds
        TTarget::TState state = status.state;
        CORE::CString lastError = status.lastError;
        if ( !available && TTarget::TARGETSTATE_FAILED != state )
        {
            state = TTarget::TARGETSTATE_UNAVAILABLE;
            lastError = m_mounts.DescribeUnavailability( status.id );
        }
        node->SetAttribute( "id", status.id );
        node->SetAttribute( "product", status.product );
        node->SetAttribute( "channel", status.channel );
        node->SetAttribute( "state", TTarget::StateToString( state ) );
        node->SetAttribute( "available", available );
        node->SetAttribute( "installedSequence", status.installedSequence );
        node->SetAttribute( "installedVersion", status.installedVersion );
        node->SetAttribute( "external", status.external );
        node->SetAttribute( "handedOver", status.handedOver );
        node->SetAttribute( "availableSequence", status.availableSequence );
        node->SetAttribute( "lastError", lastError );
        CORE::CDataNode* packDeltas = node->AddChild( "packDeltas", GUCEF_DATATYPE_OBJECT );
        if ( GUCEF_NULL != packDeltas )
        {
            packDeltas->SetAttribute( "enabled", status.packDeltas.enabled );
            packDeltas->SetAttribute( "packsApplied", status.packDeltas.packsApplied );
            packDeltas->SetAttribute( "packsFellBack", status.packDeltas.packsFellBack );
            packDeltas->SetAttribute( "bytesSaved", status.packDeltas.bytesSaved );
            packDeltas->SetAttribute( "packsMaintained", status.packDeltas.packsMaintained );
            packDeltas->SetAttribute( "lastFallbackDetail", status.packDeltas.lastFallbackDetail );
        }
        CORE::CString::StringVector bad;
        GetBadSequences( *target, bad );
        node->SetValuesOfChildByName( "badSequences", bad );
    }
    CORE::CDataNode* repositoryList = root.AddChild( "repositories", GUCEF_DATATYPE_ARRAY );
    PRODMAN::CUpdateServiceMounts::TRepositoryStateVector repositories;
    m_mounts.GetRepositoryStates( repositories );
    for ( size_t i=0; i<repositories.size() && GUCEF_NULL != repositoryList; ++i )
    {
        CORE::CDataNode* node = repositoryList->AddChild( "repository", GUCEF_DATATYPE_OBJECT );
        if ( GUCEF_NULL == node )
            break;
        node->SetAttribute( "id", repositories[ i ].id );
        node->SetAttribute( "mounted", repositories[ i ].mounted );
        node->SetAttribute( "lastError", repositories[ i ].lastError );
    }

    CORE::CDataNode* hubNode = root.AddChild( "hub", GUCEF_DATATYPE_OBJECT );
    if ( GUCEF_NULL != hubNode )
        DescribeHub( *hubNode );
    CORE::CDynamicBuffer bytes;
    if ( !PATCHER::CVfsDocumentFile::NodeToBytes( root, "json", bytes ) )
    {
        Say( "status: the JSON codec is not there" );
        EndVerb( ExitFailure );
        return;
    }
    CORE::CString json;
    json.Set( (const char*) bytes.GetConstBufferPtr(), bytes.GetDataSize() );
    Say( json );
    EndVerb( ExitOk );
}

/*-------------------------------------------------------------------------*/

void
CPatchingServiceApp::DescribeHub( CORE::CDataNode& hub )
{GUCEF_TRACE;

    // what the credential store says of the pairing; nothing secret
    hub.SetAttribute( "enabled", m_settings.hub.enabled );
    hub.SetAttribute( "discovery", m_settings.hub.discovery );
    DRNUTILS::CDeviceCredentials credentials;
    CORE::CString error;
    const bool paired = PRODMAN::CFleetHubLink::LoadCredentials( m_settings.hub, GetCredentialStore(), credentials, error );
    hub.SetAttribute( "paired", paired );
    hub.SetAttribute( "deviceId", paired ? credentials.deviceId : CORE::CString::Empty );
    hub.SetAttribute( "hubKeyFingerprint", paired ? DRNUTILS::CDevicePairingCrypto::FingerprintOfHex( credentials.serverStaticKeyHex ) : CORE::CString::Empty );
    credentials.Wipe();
    if ( GUCEF_NULL != m_hubLink )
    {
        hub.SetAttribute( "state", PRODMAN::CFleetHubLink::LinkStateToString( m_hubLink->GetState() ) );
        hub.SetAttribute( "lastError", m_hubLink->GetLastError() );
    }
    else
    {
        // a verb has no link of its own: the state of the pairing only
        hub.SetAttribute( "state", !m_settings.hub.enabled ? "off" : ( paired ? "paired" : "unpaired" ) );
        hub.SetAttribute( "lastError", paired ? CORE::CString::Empty : error );
    }
}

/*-------------------------------------------------------------------------*/

void
CPatchingServiceApp::RunPair( void )
{GUCEF_TRACE;

    m_verbRunning = true;
    PRODMAN::CFleetHubLink::SPairRequest request;
    request.hub = m_commandLine.hub;
    request.code = m_commandLine.code;
    request.deviceName = m_commandLine.deviceName;
    request.appVersion = AppName;
    m_commandLine.code.Clear();

    // a key given with the pairing is the one the hub has to prove, whatever the settings pin
    PRODMAN::CUpdateServiceSettings::SHub hubSettings = m_settings.hub;
    if ( !m_commandLine.hubKey.IsNULLOrEmpty() )
        hubSettings.key = m_commandLine.hubKey.Lowercase();

    DRNUTILS::CDeviceCredentials credentials;
    DRNUTILS::CDevicePairingClient::TPairingFailure failure = DRNUTILS::CDevicePairingClient::PAIRINGFAILURE_NONE;
    CORE::CString error;
    const bool paired = PRODMAN::CFleetHubLink::Pair( hubSettings, GetCredentialStore(), request, credentials, error, &failure );
    request.code.Clear();
    if ( !paired )
    {
        Say( "pair: failed: " + error );
        EndVerb( DRNUTILS::CDevicePairingClient::PAIRINGFAILURE_BAD_REQUEST == failure ? ExitUsage : ExitFailure );
        return;
    }
    Say( "pair: paired with the hub " + DRNUTILS::CDevicePairingCrypto::FingerprintOfHex( credentials.serverStaticKeyHex ) + " as the device " +
         credentials.deviceId + "; the credentials are in the slot \"" + m_settings.hub.credentials + "\"" +
         ( m_settings.hub.enabled || !m_commandLine.saveHub.IsNULLOrEmpty() ? CORE::CString::Empty : CORE::CString( " (the section Hub is not enabled yet)" ) ) );
    if ( !m_commandLine.saveHub.IsNULLOrEmpty() )
    {
        // the settings follow the pairing: the section Hub is on, with the address the node was told and the key it pinned
        CORE::CString saveError;
        const CORE::CString name = request.deviceName.IsNULLOrEmpty() ? m_settings.hub.name : request.deviceName;
        if ( !SaveHubSection( m_commandLine.saveHub, credentials.serverStaticKeyHex, name, saveError ) )
        {
            Say( "pair: paired, but the settings file " + m_configFilePath + " could not be updated: " + saveError );
            credentials.Wipe();
            EndVerb( ExitFailure );
            return;
        }
        Say( "pair: the section Hub of " + m_configFilePath + " is enabled with the address " + m_commandLine.saveHub );
    }
    credentials.Wipe();
    EndVerb( ExitOk );
}

/*-------------------------------------------------------------------------*/

bool
CPatchingServiceApp::SaveHubSection( const CORE::CString& sessionAddress, const CORE::CString& keyHex, const CORE::CString& name, CORE::CString& error )
{GUCEF_TRACE;

    // the settings file is read again as a document and only the section Hub of it is changed: nothing else of the file is touched
    VFS::CVFS& vfs = VFS::CVfsGlobal::Instance()->GetVfs();
    const CORE::CString configDir = CORE::StripFilename( m_configFilePath );
    const CORE::CString fileName = m_configFilePath.CutChars( configDir.Length() + 1, true );
    const CORE::CString archiveName = "GUPPatchingServiceConfigWrite";
    const CORE::CString mountPath = "config-write";
    if ( configDir.IsNULLOrEmpty() || !vfs.AddRoot( configDir, archiveName, true, false, mountPath ) )
    {
        error = "the directory of the settings cannot be mounted writeable";
        return false;
    }
    bool saved = false;
    CORE::CDataNode document;
    const CORE::CString vfsPath = mountPath + "/" + fileName;
    if ( PATCHER::CVfsDocumentFile::LOAD_OK != PATCHER::CVfsDocumentFile::LoadNode( vfs, vfsPath, "json", document ) )
    {
        error = "the settings file cannot be read as JSON";
    }
    else
    {
        CORE::CDataNode* section = document.FindChild( ConfigSectionName );
        CORE::CDataNode* hub = GUCEF_NULL == section ? GUCEF_NULL : section->FindOrAddChild( "Hub", GUCEF_DATATYPE_OBJECT );
        if ( GUCEF_NULL == hub )
        {
            error = "the settings file has no section \"" + ConfigSectionName + "\"";
        }
        else
        {
            hub->SetAttribute( "enabled", true );
            hub->SetAttribute( "key", keyHex );
            if ( !name.IsNULLOrEmpty() )
                hub->SetAttribute( "name", name );
            hub->DelChild( "addresses" );
            hub->DelAttribute( "addresses" );
            CORE::CString::StringVector addresses;
            addresses.push_back( sessionAddress );
            hub->SetValuesOfChildByName( "addresses", addresses );

            // refused by the settings as they would be read: nothing is written then
            PRODMAN::CUpdateServiceSettings check;
            if ( !check.Load( *section, error ) || !check.IsValid( error ) )
            {
                error = "the settings would not be valid: " + error;
            }
            else
            {
                CORE::CDynamicBuffer bytes;
                if ( !PATCHER::CVfsDocumentFile::NodeToBytes( document, "json", bytes ) )
                    error = "the JSON codec is not there";
                else
                if ( !PATCHER::CVfsDocumentFile::StoreBytesAtomically( vfs, vfsPath, bytes ) )
                    error = "the file cannot be written";
                else
                    saved = true;
            }
        }
    }
    vfs.UnmountArchiveByName( archiveName );
    return saved;
}

/*-------------------------------------------------------------------------*/

bool
CPatchingServiceApp::StartVerbHubLink( CORE::CString& error )
{GUCEF_TRACE;

    error.Clear();
    CORE::CString::StringVector shares;
    m_settings.GetHubShares( shares );
    if ( shares.empty() )
        return false;

    // the link only carries the shares: the node is not announced, takes no command and reports nothing
    m_fleetHandler = GUCEF_NEW PRODMAN::CUpdateCoordinatorFleetHandler( *m_coordinator );
    m_hubLink = GUCEF_NEW PRODMAN::CFleetHubLink( CORE::CCoreGlobal::Instance()->GetPulseGenerator(), *m_coordinator, *m_fleetHandler );
    m_hubLink->SetShareOnly( true );
    if ( !m_hubLink->SetSettings( m_settings.hub, error ) )
    {
        StopHubLink();
        return false;
    }
    m_hubLink->SetCredentialStore( &GetCredentialStore() );
    m_hubLink->SetAgentVersion( AppName );
    if ( !m_hubLink->Start( error ) )
    {
        StopHubLink();
        return false;
    }
    m_hubShares = GUCEF_NEW PRODMAN::CFleetHubShareMounts( *m_hubLink );
    if ( !m_hubShares->SetShares( shares, error ) || !m_hubShares->Start( error ) )
    {
        StopHubLink();
        return false;
    }
    m_mounts.SetShareSource( m_hubShares );
    GUCEF_LOG( CORE::LOGLEVEL_NORMAL, AppName << ": The link to the hub for its shares runs: " << PRODMAN::CFleetHubLink::LinkStateToString( m_hubLink->GetState() ) );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CPatchingServiceApp::IsVerbHubLinkSettled( void ) const
{GUCEF_TRACE;

    if ( GUCEF_NULL == m_hubLink || GUCEF_NULL == m_hubShares )
        return true;

    // the link cannot come up by itself: not paired, refused, a hub without the service
    switch ( m_hubLink->GetState() )
    {
        case PRODMAN::CFleetHubLink::LINKSTATE_STOPPED:
        case PRODMAN::CFleetHubLink::LINKSTATE_UNPAIRED:
        case PRODMAN::CFleetHubLink::LINKSTATE_REFUSED:
        case PRODMAN::CFleetHubLink::LINKSTATE_UNSUPPORTED:
            return true;
        default:
            break;
    }

    CORE::CString::StringVector shares;
    m_settings.GetHubShares( shares );
    for ( size_t i=0; i<shares.size(); ++i )
    {
        CORE::CString reason;
        if ( !m_hubShares->IsShareOnline( shares[ i ], reason ) )
            return false;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

void
CPatchingServiceApp::UpdateVerbHubLink( void )
{GUCEF_TRACE;

    const UInt64 now = NowMonotonicMs();
    if ( !IsVerbHubLinkSettled() && now < m_verbLinkDeadlineMs )
        return;

    m_verbLinkWaiting = false;
    if ( GUCEF_NULL != m_hubLink && !IsVerbHubLinkSettled() )
    {
        GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, AppName << ": The shares of the hub are not online after " << ( VerbLinkWaitMs / 1000 ) <<
            " seconds (the link is " << PRODMAN::CFleetHubLink::LinkStateToString( m_hubLink->GetState() ) << "): the verb runs without them" );
    }
    StartVerb();
}

/*-------------------------------------------------------------------------*/

bool
CPatchingServiceApp::StartHubLink( CORE::CString& error )
{GUCEF_TRACE;

    m_fleetHandler = GUCEF_NEW PRODMAN::CUpdateCoordinatorFleetHandler( *m_coordinator );
    // a repository that is away (the share of the hub while the hub is away) holds an order back instead of failing it
    m_fleetHandler->SetSourceAvailability( &m_mounts );
    CORE::CString::StringVector errors;
    if ( !m_fleetHandler->LoadOrders( &errors ) )
    {
        for ( size_t i=0; i<errors.size(); ++i )
            GUCEF_WARNING_LOG( CORE::LOGLEVEL_IMPORTANT, AppName << ": An order record of the fleet cannot be read: " << errors[ i ] );
    }
    m_hubLink = GUCEF_NEW PRODMAN::CFleetHubLink( CORE::CCoreGlobal::Instance()->GetPulseGenerator(), *m_coordinator, *m_fleetHandler );
    if ( !m_hubLink->SetSettings( m_settings.hub, error ) )
        return false;
    m_hubLink->SetCredentialStore( &GetCredentialStore() );
    m_hubLink->SetAgentVersion( AppName );
    if ( !m_hubLink->Start( error ) )
        return false;
    GUCEF_LOG( CORE::LOGLEVEL_NORMAL, AppName << ": The link to the fleet hub runs: " << PRODMAN::CFleetHubLink::LinkStateToString( m_hubLink->GetState() ) );

    // the shares of the hub that repositories read, over the session of the link
    CORE::CString::StringVector shares;
    m_settings.GetHubShares( shares );
    if ( !shares.empty() )
    {
        m_hubShares = GUCEF_NEW PRODMAN::CFleetHubShareMounts( *m_hubLink );
        if ( !m_hubShares->SetShares( shares, error ) || !m_hubShares->Start( error ) )
            return false;
        m_mounts.SetShareSource( m_hubShares );
    }
    return true;
}

/*-------------------------------------------------------------------------*/

void
CPatchingServiceApp::StopHubLink( void )
{GUCEF_TRACE;

    // the shares go before the link whose session they are on
    m_mounts.SetShareSource( GUCEF_NULL );
    if ( GUCEF_NULL != m_hubShares )
        m_hubShares->Stop();
    GUCEF_DELETE m_hubShares;
    m_hubShares = GUCEF_NULL;
    if ( GUCEF_NULL != m_hubLink )
    {
        m_hubLink->Stop( 2000 );
        GUCEF_DELETE m_hubLink;
        m_hubLink = GUCEF_NULL;
    }
    GUCEF_DELETE m_fleetHandler;
    m_fleetHandler = GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CPatchingServiceApp::GetClassTypeName( void ) const
{GUCEF_TRACE;

    static const CORE::CString classTypeName = "GUCEF::GUPPATCHINGSERVICE::CPatchingServiceApp";
    return classTypeName;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace GUPPATCHINGSERVICE */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
