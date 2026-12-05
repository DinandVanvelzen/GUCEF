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


/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_CORE_CLONEABLES_H
#include "cloneables.h"
#define GUCEF_CORE_CLONEABLES_H
#endif /* GUCEF_CORE_CLONEABLES_H ? */

#ifndef GUCEF_CORE_DVCPPFILEUTILS_H
#include "dvcppfileutils.h"
#define GUCEF_CORE_DVCPPFILEUTILS_H
#endif /* GUCEF_CORE_DVCPPFILEUTILS_H ? */

#ifndef GUCEF_CORE_DVCPPOSWRAP_H
#include "DVCPPOSWRAP.h"
#define GUCEF_CORE_DVCPPOSWRAP_H
#endif /* GUCEF_CORE_DVCPPOSWRAP_H ? */

#ifndef GUCEF_CORE_CIMONOTONICCLOCK_H
#include "gucefCORE_CIMonotonicClock.h"
#define GUCEF_CORE_CIMONOTONICCLOCK_H
#endif /* GUCEF_CORE_CIMONOTONICCLOCK_H ? */

#ifndef GUCEF_PRODMAN_CPACKCONTENTFEED_H
#include "gucefPRODMAN_CPackContentFeed.h"
#define GUCEF_PRODMAN_CPACKCONTENTFEED_H
#endif /* GUCEF_PRODMAN_CPACKCONTENTFEED_H ? */

#ifndef GUCEF_PRODMAN_CPRODMANGLOBAL_H
#include "gucefPRODMAN_CProdManGlobal.h"
#define GUCEF_PRODMAN_CPRODMANGLOBAL_H
#endif /* GUCEF_PRODMAN_CPRODMANGLOBAL_H ? */

#ifndef GUCEF_PRODMAN_CSTOREINFO_H
#include "gucefPRODMAN_CStoreInfo.h"
#define GUCEF_PRODMAN_CSTOREINFO_H
#endif /* GUCEF_PRODMAN_CSTOREINFO_H ? */

#ifndef GUCEF_PRODMAN_CSTOREINSTALLCONTEXT_H
#include "gucefPRODMAN_CStoreInstallContext.h"
#define GUCEF_PRODMAN_CSTOREINSTALLCONTEXT_H
#endif /* GUCEF_PRODMAN_CSTOREINSTALLCONTEXT_H ? */

#ifndef GUCEF_PRODMAN_CSTOREDETECTION_H
#include "gucefPRODMAN_CStoreDetection.h"
#define GUCEF_PRODMAN_CSTOREDETECTION_H
#endif /* GUCEF_PRODMAN_CSTOREDETECTION_H ? */

#ifndef GUCEF_PRODMAN_CPRODUCTDEFINITION_H
#include "gucefPRODMAN_CProductDefinition.h"
#define GUCEF_PRODMAN_CPRODUCTDEFINITION_H
#endif /* GUCEF_PRODMAN_CPRODUCTDEFINITION_H ? */

#ifndef GUCEF_PRODMAN_CUPDATETARGETSETTINGS_H
#include "gucefPRODMAN_CUpdateTargetSettings.h"
#define GUCEF_PRODMAN_CUPDATETARGETSETTINGS_H
#endif /* GUCEF_PRODMAN_CUPDATETARGETSETTINGS_H ? */

#ifndef GUCEF_PRODMAN_CPRODUCTCATALOGUE_H
#include "gucefPRODMAN_CProductCatalogue.h"
#define GUCEF_PRODMAN_CPRODUCTCATALOGUE_H
#endif /* GUCEF_PRODMAN_CPRODUCTCATALOGUE_H ? */

#ifndef GUCEF_PATCHER_CVFSDOCUMENTFILE_H
#include "gucefPATCHER_CVfsDocumentFile.h"
#define GUCEF_PATCHER_CVFSDOCUMENTFILE_H
#endif /* GUCEF_PATCHER_CVFSDOCUMENTFILE_H ? */

#ifndef GUCEF_PATCHER_CAPPLYJOURNAL_H
#include "gucefPATCHER_CApplyJournal.h"
#define GUCEF_PATCHER_CAPPLYJOURNAL_H
#endif /* GUCEF_PATCHER_CAPPLYJOURNAL_H ? */

#include "Launcher_CLauncherEngine.h"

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

const char* const CLauncherEngine::LauncherVersion = "0.1.0.0";
const char* const CLauncherEngine::AppMountPath = "launcher-app";
const char* const CLauncherEngine::InstallsMountPath = "launcher-installs";
const char* const CLauncherEngine::ContentMountPath = "launcher-content";
const char* const CLauncherEngine::CatalogueCacheName = "catalogue-cache.json";

/** The codec the documents of the launcher are kept with */
static const char* const DocumentCodec = "json";

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CLauncherEngine::CLauncherEngine( VFS::CVFS& vfs )
    : CORE::CObservingNotifier()
    , m_vfs( &vfs )
    , m_settings()
    , m_pulse()
    , m_initialized( false )
    , m_installed( GUCEF_NULL )
    , m_contentRegistry()
    , m_coordinator( GUCEF_NULL )
    , m_manager( GUCEF_NULL )
    , m_mounts( GUCEF_NULL )
    , m_selfUpdate( GUCEF_NULL )
    , m_sink( GUCEF_NULL )
    , m_feed()
    , m_keys()
    , m_mountedArchives()
    , m_artMountPath()
    , m_storeId( "direct" )
    , m_storeName()
    , m_storeManaged( false )
    , m_fromCache( false )
    , m_refreshFailed( false )
    , m_failureReason()
    , m_nextSelfUpdateCheckMs( 0 )
    , m_nextCatalogueRefreshMs( 0 )
    , m_retryMinimumMs( 5000 )
    , m_retryMaximumMs( 300000 )
    , m_backoffMs( 0 )
    , m_selfUpdateStarted( false )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CLauncherEngine::~CLauncherEngine()
{GUCEF_TRACE;

    Shutdown();
}

/*-------------------------------------------------------------------------*/

bool
CLauncherEngine::MountDirectory( const CORE::CString& nativeDirectory, const CORE::CString& archiveName, const CORE::CString& mountPath, bool writeable, CORE::CString& error )
{GUCEF_TRACE;

    if ( nativeDirectory.IsNULLOrEmpty() )
    {
        error = "the directory of \"" + archiveName + "\" is not set";
        return false;
    }
    if ( !CORE::DirExists( nativeDirectory ) && !CORE::CreateDirs( nativeDirectory ) )
    {
        error = "the directory \"" + nativeDirectory + "\" cannot be made";
        return false;
    }
    // a mount of this name that an earlier run left is taken away first
    m_vfs->UnmountArchiveByName( archiveName );
    if ( !m_vfs->AddRoot( nativeDirectory, archiveName, writeable, false, mountPath ) )
    {
        error = "the directory \"" + nativeDirectory + "\" cannot be mounted at \"" + mountPath + "\"";
        return false;
    }
    m_mountedArchives.push_back( archiveName );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CLauncherEngine::Initialize( const CLauncherSettings& settings, CORE::PulseGeneratorPtr pulse, const CORE::CString& configPath, const CORE::CString& bootstrapPath, const CORE::CString& logFile, CORE::CString& error )
{GUCEF_TRACE;

    if ( m_initialized )
        return true;
    m_settings = settings;
    m_pulse = pulse;

    // the data of the launcher, the installs and the content roots of the installs that a store manages
    const CORE::CString dataDirectory = CORE::RelativePath( CORE::ResolveVars( m_settings.GetDataDirectory() ) );
    const CORE::CString installBase = CORE::RelativePath( CORE::ResolveVars( m_settings.GetInstallBase() ) );
    if ( !MountDirectory( dataDirectory, "launcher-data", AppMountPath, true, error ) ||
         !MountDirectory( installBase, "launcher-installs", InstallsMountPath, true, error ) ||
         !MountDirectory( CORE::CombinePath( dataDirectory, "content" ), "launcher-content", ContentMountPath, true, error ) )
        return false;

    // the art: the folder the pack is in, and the data files shipped next to the program (translations, the bundled pack)
    m_artMountPath = m_settings.GetArtMount();
    CORE::CString mountError;
    const CORE::CString artDirectory = m_settings.GetArtDirectory().IsNULLOrEmpty() ? CORE::CString::Empty : CORE::RelativePath( CORE::ResolveVars( m_settings.GetArtDirectory() ) );
    if ( !artDirectory.IsNULLOrEmpty() && CORE::DirExists( artDirectory ) )
    {
        if ( !MountDirectory( artDirectory, "launcher-art", m_artMountPath, false, mountError ) )
        {
            GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "Launcher: There is no art: " << mountError );
        }
    }
    const CORE::CString moduleData = CORE::RelativePath( CORE::ResolveVars( "$MODULEDIR$/../data/Launcher" ) );
    if ( CORE::DirExists( moduleData ) )
        m_vfs->MountModuleData( "Launcher" );

    // the repositories the products and the content come from
    PRODMAN::CUpdateServiceSettings serviceSettings;
    PRODMAN::TUpdateRepositorySettingsVector repositories;
    m_settings.GetEffectiveRepositories( repositories );
    for ( size_t i=0; i<repositories.size(); ++i )
        serviceSettings.repositories.push_back( repositories[ i ] );
    m_mounts = GUCEF_NEW PRODMAN::CUpdateServiceMounts( *m_vfs );
    CORE::CString mountsError;
    if ( !m_mounts->SetSettings( serviceSettings, mountsError ) )
    {
        // a repository with settings that are refused: the launcher runs without it, the reason is in the log
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, "Launcher: The repositories are refused: " << mountsError );
    }
    else
        m_mounts->MountRepositories( CORE::CSystemMonotonicClock::Instance().GetMonotonicTimeInMs() );

    // the keys that every signature is checked with
    CORE::CString keysReason;
    if ( !m_settings.GetTrustedKeys( m_keys, &keysReason ) )
    {
        GUCEF_WARNING_LOG( CORE::LOGLEVEL_IMPORTANT, "Launcher: The trusted keys are incomplete: " << keysReason );
    }

    // the product layer
    m_installed = GUCEF_NEW PRODMAN::CInstalledProducts( *m_vfs, CORE::CString( AppMountPath ) + "/installed.json", m_pulse );
    m_coordinator = GUCEF_NEW PRODMAN::CUpdateCoordinator( m_pulse, GUCEF_NULL, GUCEF_NULL );

    // the delivery of packs by deltas: the guppack strategy of the engine, trusting the pack keys of the settings; no key, no strategy that can verify a delta
    // and the products are fetched whole as before
    const PATCHER::CGupPackContentUpdateSettings& contentUpdate = m_settings.GetContentUpdate();
    const bool packDeltas = !contentUpdate.trustedPackKeys.empty() && PATCHER::CContentUpdateRegistry::RegisterGupPackStrategy( m_contentRegistry, contentUpdate );
    m_coordinator->SetContentUpdateRegistry( &m_contentRegistry );
    m_manager = GUCEF_NEW PRODMAN::CProductManager( *m_vfs, m_pulse );
    m_manager->SetInstalledProducts( m_installed );
    m_manager->SetCoordinator( m_coordinator );
    m_manager->SetTrustedKeys( m_keys );
    m_manager->SetInstallBase( InstallsMountPath );
    m_manager->SetContentBase( ContentMountPath );
    m_manager->SetProgramVersions( LauncherVersion, CORE::CString::Empty );
    m_manager->SetDefaultUpdatePolicy( m_settings.GetDefaultUpdatePolicy() );
    m_manager->SetCheckIntervalMs( (UInt64) m_settings.GetCheckIntervalMinutes() * 60000 );
    m_manager->SetCatalogueSource( m_settings.GetCatalogueProvider(), m_settings.GetCatalogueLocation() );

    // what every product starts from: files are replaced in place (a game is large, a second copy is not wanted) with the journal of the engine
    PRODMAN::CUpdateTargetSettings defaults;
    defaults.kind = PRODMAN::CUpdateTargetSettings::TARGETKIND_NONE;
    defaults.applyMode = PATCHER::CApplyJournal::MODE_IN_PLACE;
    defaults.engine.cpuThreadPoolName = "launcher.cpu";
    defaults.engine.ioThreadPoolName = "launcher.io";
    defaults.engine.jobThreadPoolName = "launcher.job";
    defaults.engine.documentCodec = DocumentCodec;
    defaults.engine.packDelta.enabled = packDeltas;
    defaults.bandwidthLimitBytesPerSecond = (UInt64) m_settings.GetDownloadLimitKiBPerSecond() * 1024;
    defaults.maxParallelFiles = m_settings.GetParallelDownloads();
    m_manager->SetTargetDefaults( defaults );

    // the store: the context of the detection, then the mode of this install of the launcher
    PRODMAN::CStoreInstallContext context;
    context.SetArguments( m_settings.GetStoreArguments() );
    m_manager->SetStoreContext( context );
    DetectStoreMode();
    m_manager->SetActiveStore( m_storeId );

    // the content feed: the one in use (a private plugin may have put its own there), configured when it is the pack of the public repository
    m_feed = m_manager->GetContentFeed();
    PRODMAN::CPackContentFeed* packFeed = m_feed.IsNULL() ? GUCEF_NULL : dynamic_cast< PRODMAN::CPackContentFeed* >( m_feed.GetPointerAlways() );
    if ( GUCEF_NULL != packFeed )
    {
        packFeed->SetPackPath( m_settings.GetPackPath() );
        packFeed->SetBundledPackPath( m_settings.GetBundledPackPath() );
        packFeed->SetTrustedKeys( m_keys );
        packFeed->SetCodec( DocumentCodec );
        packFeed->SetRefreshIntervalMs( (UInt64) m_settings.GetContentRefreshIntervalMinutes() * 60000 );
        packFeed->SetThreadPoolName( "launcher.content" );
    }

    if ( !m_manager->Initialize( error ) )
    {
        Shutdown();     // a later Initialize() starts from nothing
        return false;
    }

    // the update of the launcher itself and the sink of the buttons
    m_selfUpdate = GUCEF_NEW CLauncherSelfUpdate( *m_coordinator, *m_vfs );
    m_selfUpdate->SetSettings( m_settings );
    m_selfUpdate->SetStoreManaged( m_storeManaged, m_storeId );
    m_selfUpdate->SetRunningVersion( LauncherVersion );
    m_selfUpdate->SetHelperContext( configPath, bootstrapPath, logFile );
    m_sink = GUCEF_NEW CLauncherActionSink( m_manager, m_installed, *m_vfs, &m_settings );
    m_sink->SetCoordinator( m_coordinator );

    // an offline start shows what was known last time
    m_fromCache = LoadCatalogueCache();

    TEventCallback refreshed( this, &CLauncherEngine::OnCatalogueRefreshed );
    SubscribeTo( m_manager, PRODMAN::CProductManager::CatalogueRefreshedEvent, refreshed );
    TEventCallback failed( this, &CLauncherEngine::OnCatalogueRefreshFailed );
    SubscribeTo( m_manager, PRODMAN::CProductManager::CatalogueRefreshFailedEvent, failed );

    m_initialized = true;
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CLauncherEngine::IsInitialized( void ) const
{GUCEF_TRACE;

    return m_initialized;
}

/*-------------------------------------------------------------------------*/

void
CLauncherEngine::DetectStoreMode( void )
{GUCEF_TRACE;

    m_storeId = m_settings.GetActiveStore().IsNULLOrEmpty() ? CORE::CString( "direct" ) : m_settings.GetActiveStore();
    m_storeName.Clear();
    m_storeManaged = false;

    // does a store own the install this launcher runs from? The integrations know their store's marks (a folder of the store, an application manifest)
    const CORE::CString installPath = m_settings.GetSelfUpdateInstallPath();
    if ( !installPath.IsNULLOrEmpty() )
    {
        PRODMAN::CProductDefinition self;
        self.SetId( m_settings.GetSelfUpdateProduct().IsNULLOrEmpty() ? CORE::CString( "launcher" ) : m_settings.GetSelfUpdateProduct() );
        self.SetName( "Launcher" );
        // every store integration that is registered is asked whether it owns this install: the registry only asks the stores a product lists
        CORE::CString::StringVector storeNames;
        PRODMAN::CProdManGlobal::Instance()->GetStoreIntegrationRegistry().GetProviderNames( storeNames );
        for ( size_t i=0; i<storeNames.size(); ++i )
        {
            if ( PRODMAN::CStoreIntegrationRegistry::DirectStoreId == storeNames[ i ] )
                continue;
            PRODMAN::CProductStoreEntry entry;
            entry.SetStoreId( storeNames[ i ] );
            entry.SetApplicationId( self.GetId() );
            self.AddStore( entry );
        }
        PRODMAN::CStoreInstallContext context;
        context.SetArguments( m_settings.GetStoreArguments() );
        context.SetNativeInstallRoot( CORE::RelativePath( CORE::ResolveVars( installPath ) ) );
        context.SetPlatform( CORE::GetPlatformName() );
        context.SetArchitecture( CORE::GetArchitectureName() );
        PRODMAN::CStoreDetection detection;
        PRODMAN::CStoreIntegrationPtr owner;
        UInt32 claimants = 0;
        if ( PRODMAN::CProdManGlobal::Instance()->GetStoreIntegrationRegistry().DetectOwner( self, context, detection, &owner, &claimants ) && !owner.IsNULL() )
        {
            m_storeId = owner->GetStoreId();
            m_storeManaged = true;
        }
    }
    if ( !m_storeManaged && !CORE::CString( "direct" ).Equals( m_storeId, false ) )
        m_storeManaged = true;

    if ( m_storeManaged )
    {
        PRODMAN::CStoreIntegrationPtr integration = PRODMAN::CProdManGlobal::Instance()->GetStoreIntegrationRegistry().GetOrDirect( m_storeId );
        PRODMAN::CStoreInfo info;
        if ( !integration.IsNULL() && integration->GetStoreInfo( info ) )
            m_storeName = info.GetDisplayName();
        if ( m_storeName.IsNULLOrEmpty() )
            m_storeName = m_storeId;
        GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "Launcher: Store-managed install: the store \"" << m_storeId << "\" updates the launcher" );
    }
}

/*-------------------------------------------------------------------------*/

CORE::CString
CLauncherEngine::GetCatalogueCachePath( void ) const
{GUCEF_TRACE;

    return CORE::CString( AppMountPath ) + '/' + CatalogueCacheName;
}

/*-------------------------------------------------------------------------*/

bool
CLauncherEngine::LoadCatalogueCache( void )
{GUCEF_TRACE;

    PRODMAN::CProductCatalogue catalogue;
    if ( PATCHER::CVfsDocumentFile::LOAD_OK != PATCHER::CVfsDocumentFile::Load( *m_vfs, GetCatalogueCachePath(), DocumentCodec, catalogue ) )
        return false;
    CORE::CString reason;
    if ( !m_manager->SetCatalogue( catalogue, reason ) )
    {
        GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "Launcher: The catalogue of the last run is not used: " << reason );
        return false;
    }
    GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "Launcher: The catalogue of the last run (sequence " << catalogue.GetSequence() << ") is shown until a newer one arrives" );
    return true;
}

/*-------------------------------------------------------------------------*/

void
CLauncherEngine::StoreCatalogueCache( void )
{GUCEF_TRACE;

    PRODMAN::CProductCatalogue catalogue;
    if ( !m_manager->GetCatalogue( catalogue ) )
        return;
    if ( !PATCHER::CVfsDocumentFile::StoreAtomically( *m_vfs, GetCatalogueCachePath(), catalogue, DocumentCodec ) )
    {
        GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "Launcher: The catalogue cannot be kept for the next start" );
    }
}

/*-------------------------------------------------------------------------*/

void
CLauncherEngine::OnCatalogueRefreshed( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData )
{GUCEF_TRACE;

    m_fromCache = false;
    m_refreshFailed = false;
    m_failureReason.Clear();
    m_backoffMs = 0;
    m_nextCatalogueRefreshMs = 0 == m_settings.GetCatalogueRefreshIntervalMinutes() ? 0 : CORE::CSystemMonotonicClock::Instance().GetMonotonicTimeInMs() + (UInt64) m_settings.GetCatalogueRefreshIntervalMinutes() * 60000;
    StoreCatalogueCache();
}

/*-------------------------------------------------------------------------*/

void
CLauncherEngine::OnCatalogueRefreshFailed( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData )
{GUCEF_TRACE;

    m_refreshFailed = true;
    CORE::TCloneableString* reason = static_cast< CORE::TCloneableString* >( eventData );
    m_failureReason = GUCEF_NULL != reason ? reason->GetData() : CORE::CString::Empty;

    // a source that is down is asked again with a growing delay: no one has to restart the launcher when it is back
    m_backoffMs = 0 == m_backoffMs ? m_retryMinimumMs : ( m_backoffMs * 2 > m_retryMaximumMs ? m_retryMaximumMs : m_backoffMs * 2 );
    m_nextCatalogueRefreshMs = CORE::CSystemMonotonicClock::Instance().GetMonotonicTimeInMs() + m_backoffMs;
}

/*-------------------------------------------------------------------------*/

void
CLauncherEngine::SetRetryBackoff( UInt64 minimumMs, UInt64 maximumMs )
{GUCEF_TRACE;

    m_retryMinimumMs = minimumMs > 0 ? minimumMs : 1;
    m_retryMaximumMs = maximumMs >= m_retryMinimumMs ? maximumMs : m_retryMinimumMs;
}

/*-------------------------------------------------------------------------*/

bool
CLauncherEngine::StartRefresh( UInt64 nowUtcMs )
{GUCEF_TRACE;

    if ( !m_initialized )
        return false;

    PRODMAN::CIContentFeed* feed = m_feed.GetPointerAlways();
    if ( GUCEF_NULL != feed )
        feed->RequestRefresh();

    // the update of the launcher itself starts beside the first checks
    if ( !m_selfUpdateStarted )
    {
        m_selfUpdateStarted = true;
        CORE::CString reason;
        if ( !m_selfUpdate->Start( reason ) )
        {
            GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "Launcher: The launcher does not update itself here: " << reason );
        }
        else
            m_nextSelfUpdateCheckMs = CORE::CSystemMonotonicClock::Instance().GetMonotonicTimeInMs() + (UInt64) m_settings.GetCheckIntervalMinutes() * 60000;
    }

    if ( m_settings.GetCatalogueLocation().IsNULLOrEmpty() )
        return false;
    CORE::CString reason;
    if ( !m_manager->RefreshCatalogueAsync( nowUtcMs, &reason ) && !m_manager->IsCatalogueRefreshRunning() )
    {
        m_refreshFailed = true;
        m_failureReason = reason;
        return false;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

void
CLauncherEngine::Pump( UInt64 nowMonotonicMs, UInt64 nowUtcMs )
{GUCEF_TRACE;

    if ( !m_initialized )
        return;
    if ( GUCEF_NULL != m_mounts )
        m_mounts->Update( nowMonotonicMs );
    m_manager->Update( nowMonotonicMs, nowUtcMs );
    if ( GUCEF_NULL != m_sink )
        m_sink->Update();
    PRODMAN::CIContentFeed* feed = m_feed.GetPointerAlways();
    if ( GUCEF_NULL != feed )
        feed->Update( nowMonotonicMs, nowUtcMs );

    // the catalogue is asked for again at its interval, or after the delay of a failure
    if ( m_nextCatalogueRefreshMs > 0 && nowMonotonicMs >= m_nextCatalogueRefreshMs && !m_settings.GetCatalogueLocation().IsNULLOrEmpty() && !m_manager->IsCatalogueRefreshRunning() )
    {
        m_nextCatalogueRefreshMs = 0;
        CORE::CString refreshReason;
        if ( !m_manager->RefreshCatalogueAsync( nowUtcMs, &refreshReason ) )
        {
            m_nextCatalogueRefreshMs = nowMonotonicMs + m_retryMinimumMs;
        }
    }

    // the launcher looks for a newer release of itself as often as the products are looked at
    if ( m_selfUpdate->IsStarted() && m_nextSelfUpdateCheckMs > 0 && nowMonotonicMs >= m_nextSelfUpdateCheckMs )
    {
        m_nextSelfUpdateCheckMs = nowMonotonicMs + (UInt64) m_settings.GetCheckIntervalMinutes() * 60000;
        CORE::CString reason;
        m_selfUpdate->CheckNow( reason );
    }
}

/*-------------------------------------------------------------------------*/

void
CLauncherEngine::Shutdown( void )
{GUCEF_TRACE;

    if ( GUCEF_NULL == m_manager && GUCEF_NULL == m_coordinator && GUCEF_NULL == m_installed && GUCEF_NULL == m_mounts )
        return;
    m_initialized = false;
    UnsubscribeAllFromObserver();

    const bool handedOver = GUCEF_NULL != m_selfUpdate && m_selfUpdate->IsHandedOver();
    if ( GUCEF_NULL != m_selfUpdate )
        m_selfUpdate->Stop();
    GUCEF_DELETE m_sink;
    m_sink = GUCEF_NULL;
    GUCEF_DELETE m_selfUpdate;
    m_selfUpdate = GUCEF_NULL;
    if ( GUCEF_NULL != m_coordinator )
    {
        // the helper of a self update has the apply: the target of the launcher does not wait for it
        m_coordinator->Shutdown( handedOver ? 100 : 15000 );
    }
    GUCEF_DELETE m_manager;
    m_manager = GUCEF_NULL;
    GUCEF_DELETE m_coordinator;
    m_coordinator = GUCEF_NULL;
    GUCEF_DELETE m_installed;
    m_installed = GUCEF_NULL;
    m_contentRegistry.Clear();
    if ( GUCEF_NULL != m_mounts )
    {
        m_mounts->UnmountAll();
        GUCEF_DELETE m_mounts;
        m_mounts = GUCEF_NULL;
    }
    m_feed.Unlink();
    for ( size_t i=0; i<m_mountedArchives.size(); ++i )
        m_vfs->UnmountArchiveByName( m_mountedArchives[ i ] );
    m_mountedArchives.clear();
}

/*-------------------------------------------------------------------------*/

const CLauncherSettings&
CLauncherEngine::GetSettings( void ) const
{GUCEF_TRACE;

    return m_settings;
}

/*-------------------------------------------------------------------------*/

PRODMAN::CProductManager&
CLauncherEngine::GetManager( void )
{GUCEF_TRACE;

    return *m_manager;
}

/*-------------------------------------------------------------------------*/

PRODMAN::CInstalledProducts&
CLauncherEngine::GetInstalled( void )
{GUCEF_TRACE;

    return *m_installed;
}

/*-------------------------------------------------------------------------*/

PRODMAN::CUpdateCoordinator&
CLauncherEngine::GetCoordinator( void )
{GUCEF_TRACE;

    return *m_coordinator;
}

/*-------------------------------------------------------------------------*/

const PATCHER::CContentUpdateRegistry&
CLauncherEngine::GetContentRegistry( void ) const
{GUCEF_TRACE;

    return m_contentRegistry;
}

/*-------------------------------------------------------------------------*/

PRODMAN::CUpdateServiceMounts&
CLauncherEngine::GetMounts( void )
{GUCEF_TRACE;

    return *m_mounts;
}

/*-------------------------------------------------------------------------*/

PRODMAN::CContentFeedPtr
CLauncherEngine::GetContentFeed( void ) const
{GUCEF_TRACE;

    return m_feed;
}

/*-------------------------------------------------------------------------*/

CLauncherSelfUpdate&
CLauncherEngine::GetSelfUpdate( void )
{GUCEF_TRACE;

    return *m_selfUpdate;
}

/*-------------------------------------------------------------------------*/

CLauncherActionSink&
CLauncherEngine::GetActionSink( void )
{GUCEF_TRACE;

    return *m_sink;
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CLauncherEngine::GetArtMountPath( void ) const
{GUCEF_TRACE;

    return m_artMountPath;
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CLauncherEngine::GetStoreId( void ) const
{GUCEF_TRACE;

    return m_storeId;
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CLauncherEngine::GetStoreName( void ) const
{GUCEF_TRACE;

    return m_storeName;
}

/*-------------------------------------------------------------------------*/

bool
CLauncherEngine::IsStoreManaged( void ) const
{GUCEF_TRACE;

    return m_storeManaged;
}

/*-------------------------------------------------------------------------*/

bool
CLauncherEngine::IsCatalogueFromCache( void ) const
{GUCEF_TRACE;

    return m_fromCache;
}

/*-------------------------------------------------------------------------*/

bool
CLauncherEngine::IsCatalogueRefreshFailed( void ) const
{GUCEF_TRACE;

    return m_refreshFailed;
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CLauncherEngine::GetCatalogueFailureReason( void ) const
{GUCEF_TRACE;

    return m_failureReason;
}

/*-------------------------------------------------------------------------*/

CORE::PulseGeneratorPtr
CLauncherEngine::GetPulseGenerator( void ) const
{GUCEF_TRACE;

    return m_pulse;
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CLauncherEngine::GetClassTypeName( void ) const
{GUCEF_TRACE;

    static const CORE::CString typeName = "GUCEF::LAUNCHER::CLauncherEngine";
    return typeName;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace LAUNCHER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

