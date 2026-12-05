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

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_MT_CSCOPEMUTEX_H
#include "gucefMT_CScopeMutex.h"
#define GUCEF_MT_CSCOPEMUTEX_H
#endif /* GUCEF_MT_CSCOPEMUTEX_H ? */

#ifndef GUCEF_CORE_CCOREGLOBAL_H
#include "gucefCORE_CCoreGlobal.h"
#define GUCEF_CORE_CCOREGLOBAL_H
#endif /* GUCEF_CORE_CCOREGLOBAL_H ? */

#ifndef GUCEF_CORE_CTASKMANAGER_H
#include "gucefCORE_CTaskManager.h"
#define GUCEF_CORE_CTASKMANAGER_H
#endif /* GUCEF_CORE_CTASKMANAGER_H ? */

#ifndef GUCEF_CORE_CASYNC_H
#include "gucefCORE_CASync.h"
#define GUCEF_CORE_CASYNC_H
#endif /* GUCEF_CORE_CASYNC_H ? */

#ifndef GUCEF_CORE_CLONEABLES_H
#include "cloneables.h"
#define GUCEF_CORE_CLONEABLES_H
#endif /* GUCEF_CORE_CLONEABLES_H ? */

#ifndef GUCEF_CORE_DVCPPOSWRAP_H
#include "DVCPPOSWRAP.h"
#define GUCEF_CORE_DVCPPOSWRAP_H
#endif /* GUCEF_CORE_DVCPPOSWRAP_H ? */

#ifndef GUCEF_CORE_DVCPPFILEUTILS_H
#include "dvcppfileutils.h"
#define GUCEF_CORE_DVCPPFILEUTILS_H
#endif /* GUCEF_CORE_DVCPPFILEUTILS_H ? */

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_PATCHER_CRELEASEREPOSITORY_H
#include "gucefPATCHER_CReleaseRepository.h"
#define GUCEF_PATCHER_CRELEASEREPOSITORY_H
#endif /* GUCEF_PATCHER_CRELEASEREPOSITORY_H ? */

#ifndef GUCEF_PRODMAN_CPRODUCTDOCUMENTRULES_H
#include "gucefPRODMAN_CProductDocumentRules.h"
#define GUCEF_PRODMAN_CPRODUCTDOCUMENTRULES_H
#endif /* GUCEF_PRODMAN_CPRODUCTDOCUMENTRULES_H ? */

#ifndef GUCEF_PRODMAN_CPRODMANGLOBAL_H
#include "gucefPRODMAN_CProdManGlobal.h"
#define GUCEF_PRODMAN_CPRODMANGLOBAL_H
#endif /* GUCEF_PRODMAN_CPRODMANGLOBAL_H ? */

#include "gucefPRODMAN_CProductManager.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace PRODMAN {

/*-------------------------------------------------------------------------//
//                                                                         //
//      GLOBAL VARS                                                        //
//                                                                         //
//-------------------------------------------------------------------------*/

const CORE::CEvent CProductManager::ProductStatusChangedEvent = "GUCEF::PRODMAN::CProductManager::ProductStatusChangedEvent";
const CORE::CEvent CProductManager::ProductListChangedEvent = "GUCEF::PRODMAN::CProductManager::ProductListChangedEvent";
const CORE::CEvent CProductManager::CatalogueRefreshedEvent = "GUCEF::PRODMAN::CProductManager::CatalogueRefreshedEvent";
const CORE::CEvent CProductManager::CatalogueRefreshFailedEvent = "GUCEF::PRODMAN::CProductManager::CatalogueRefreshFailedEvent";
const CORE::CEvent CProductManager::ProductLaunchedEvent = "GUCEF::PRODMAN::CProductManager::ProductLaunchedEvent";
const CORE::CEvent CProductManager::ProductLaunchFailedEvent = "GUCEF::PRODMAN::CProductManager::ProductLaunchFailedEvent";
const UInt64 CProductManager::DefaultCheckIntervalMs;
const UInt64 CProductManager::DefaultRunningCheckIntervalMs;

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

CORE::CString
JoinPath( const CORE::CString& base, const CORE::CString& name )
{GUCEF_TRACE;

    return PATCHER::CReleaseRepository::JoinVfsPath( base, name );
}

/** The text with the characters a log or a status line cannot carry replaced by blanks */
CORE::CString
Sanitise( const CORE::CString& text )
{GUCEF_TRACE;

    CORE::CString clean = text;
    if ( CProductDocumentRules::ByteLength( clean ) > 1024 )
        clean = clean.SubstrToIndex( 1000, true );
    return clean;
}

}

/*-------------------------------------------------------------------------*/

void
CProductManager::RegisterEvents( void )
{GUCEF_TRACE;

    ProductStatusChangedEvent.Initialize();
    ProductListChangedEvent.Initialize();
    CatalogueRefreshedEvent.Initialize();
    CatalogueRefreshFailedEvent.Initialize();
    ProductLaunchedEvent.Initialize();
    ProductLaunchFailedEvent.Initialize();
}

/*-------------------------------------------------------------------------*/

CProductManager::CProductManager( VFS::CVFS& vfs )
    : CORE::CTSGNotifier( CORE::CCoreGlobal::Instance()->GetPulseGenerator(), true, false )
    , CORE::CGloballyConfigurable()
    , m_vfs( &vfs )
    , m_installed( GUCEF_NULL )
    , m_coordinator( GUCEF_NULL )
    , m_stores( GUCEF_NULL )
    , m_entitlements( GUCEF_NULL )
    , m_feeds( GUCEF_NULL )
    , m_selectors( GUCEF_NULL )
    , m_telemetry( GUCEF_NULL )
    , m_catalogueProviders( GUCEF_NULL )
    , m_probe( GUCEF_NULL )
    , m_systemProbe( vfs )
    , m_keys()
    , m_targetDefaults()
    , m_installBase( "installs" )
    , m_contentBase( "content" )
    , m_customMountPrefix( "custom-installs" )
    , m_storeContext()
    , m_activeStore( CStoreIntegrationRegistry::DirectStoreId )
    , m_launcherVersion()
    , m_serviceVersion()
    , m_defaultUpdatePolicy( "manual" )
    , m_checkIntervalMs( DefaultCheckIntervalMs )
    , m_runningCheckIntervalMs( DefaultRunningCheckIntervalMs )
    , m_sweepIntervalMs( 100 )
    , m_retryMinimumMs( CProductState::DefaultRetryMinimumMs )
    , m_retryMaximumMs( CProductState::DefaultRetryMaximumMs )
    , m_catalogueProvider( "signed" )
    , m_catalogueLocation()
    , m_initialized( false )
    , m_catalogue()
    , m_hasCatalogue( false )
    , m_states()
    , m_order()
    , m_detections()
    , m_targets()
    , m_probeRunning()
    , m_wasRunning()
    , m_resumed()
    , m_retarget()
    , m_lastRunningCheckMs()
    , m_lastRunningSweepMs( 0 )
    , m_launchers()
    , m_launches()
    , m_entitlementRevision( 0 )
    , m_telemetrySerial( 0 )
    , m_lastFeedRevision( 0 )
    , m_nowMs( 0 )
    , m_nextSweepMs( 0 )
    , m_factsDirty( true )
    , m_statuses()
    , m_revision( 1 )
    , m_refreshStatus( CProductDocumentLoader::LOAD_NOT_FOUND )
    , m_refreshDetail( "no refresh was made yet" )
    , m_refreshRunning( false )
    , m_refreshReady( false )
    , m_refreshed()
    , m_refreshFuture( CORE::TASKSTATUS_UNDEFINED )
    , m_refreshUtcMs( 0 )
    , m_productList()
    , m_lock()
{GUCEF_TRACE;

    RegisterEvents();
    m_targetDefaults.applyMode = PATCHER::CApplyJournal::MODE_IN_PLACE;
    m_targetDefaults.kind = CUpdateTargetSettings::TARGETKIND_NONE;
}

/*-------------------------------------------------------------------------*/

CProductManager::CProductManager( VFS::CVFS& vfs, CORE::PulseGeneratorPtr pulseGenerator )
    : CORE::CTSGNotifier( pulseGenerator, true, false )
    , CORE::CGloballyConfigurable()
    , m_vfs( &vfs )
    , m_installed( GUCEF_NULL )
    , m_coordinator( GUCEF_NULL )
    , m_stores( GUCEF_NULL )
    , m_entitlements( GUCEF_NULL )
    , m_feeds( GUCEF_NULL )
    , m_selectors( GUCEF_NULL )
    , m_telemetry( GUCEF_NULL )
    , m_catalogueProviders( GUCEF_NULL )
    , m_probe( GUCEF_NULL )
    , m_systemProbe( vfs )
    , m_keys()
    , m_targetDefaults()
    , m_installBase( "installs" )
    , m_contentBase( "content" )
    , m_customMountPrefix( "custom-installs" )
    , m_storeContext()
    , m_activeStore( CStoreIntegrationRegistry::DirectStoreId )
    , m_launcherVersion()
    , m_serviceVersion()
    , m_defaultUpdatePolicy( "manual" )
    , m_checkIntervalMs( DefaultCheckIntervalMs )
    , m_runningCheckIntervalMs( DefaultRunningCheckIntervalMs )
    , m_sweepIntervalMs( 100 )
    , m_retryMinimumMs( CProductState::DefaultRetryMinimumMs )
    , m_retryMaximumMs( CProductState::DefaultRetryMaximumMs )
    , m_catalogueProvider( "signed" )
    , m_catalogueLocation()
    , m_initialized( false )
    , m_catalogue()
    , m_hasCatalogue( false )
    , m_states()
    , m_order()
    , m_detections()
    , m_targets()
    , m_probeRunning()
    , m_wasRunning()
    , m_resumed()
    , m_retarget()
    , m_lastRunningCheckMs()
    , m_lastRunningSweepMs( 0 )
    , m_launchers()
    , m_launches()
    , m_entitlementRevision( 0 )
    , m_telemetrySerial( 0 )
    , m_lastFeedRevision( 0 )
    , m_nowMs( 0 )
    , m_nextSweepMs( 0 )
    , m_factsDirty( true )
    , m_statuses()
    , m_revision( 1 )
    , m_refreshStatus( CProductDocumentLoader::LOAD_NOT_FOUND )
    , m_refreshDetail( "no refresh was made yet" )
    , m_refreshRunning( false )
    , m_refreshReady( false )
    , m_refreshed()
    , m_refreshFuture( CORE::TASKSTATUS_UNDEFINED )
    , m_refreshUtcMs( 0 )
    , m_productList()
    , m_lock()
{GUCEF_TRACE;

    RegisterEvents();
    m_targetDefaults.applyMode = PATCHER::CApplyJournal::MODE_IN_PLACE;
    m_targetDefaults.kind = CUpdateTargetSettings::TARGETKIND_NONE;
}

/*-------------------------------------------------------------------------*/

CProductManager::~CProductManager()
{GUCEF_TRACE;

    SignalUpcomingDestruction();
    UnregisterFromConfigStore();

    // a refresh of the catalogue on a pool uses this object
    while ( IsCatalogueRefreshRunning() )
        MT::PrecisionDelay( 1 );

    for ( TLauncherMap::iterator l = m_launchers.begin(); l != m_launchers.end(); ++l )
    {
        (*l).second->RequestCancellation();
        (*l).second->Await( 5000 );
        GUCEF_DELETE (*l).second;
    }
    m_launchers.clear();
    for ( TStateMap::iterator s = m_states.begin(); s != m_states.end(); ++s )
        GUCEF_DELETE (*s).second;
    m_states.clear();
}

/*-------------------------------------------------------------------------*/

CStoreIntegrationRegistry&
CProductManager::Stores( void ) const
{GUCEF_TRACE;

    return GUCEF_NULL != m_stores ? *m_stores : CProdManGlobal::Instance()->GetStoreIntegrationRegistry();
}

/*-------------------------------------------------------------------------*/

CEntitlementProviderRegistry&
CProductManager::Entitlements( void ) const
{GUCEF_TRACE;

    return GUCEF_NULL != m_entitlements ? *m_entitlements : CProdManGlobal::Instance()->GetEntitlementProviderRegistry();
}

/*-------------------------------------------------------------------------*/

CContentFeedRegistry&
CProductManager::Feeds( void ) const
{GUCEF_TRACE;

    return GUCEF_NULL != m_feeds ? *m_feeds : CProdManGlobal::Instance()->GetContentFeedRegistry();
}

/*-------------------------------------------------------------------------*/

CRepositorySelectorRegistry&
CProductManager::Selectors( void ) const
{GUCEF_TRACE;

    return GUCEF_NULL != m_selectors ? *m_selectors : CProdManGlobal::Instance()->GetRepositorySelectorRegistry();
}

/*-------------------------------------------------------------------------*/

CUpdateTelemetrySinkRegistry&
CProductManager::Telemetry( void ) const
{GUCEF_TRACE;

    return GUCEF_NULL != m_telemetry ? *m_telemetry : CProdManGlobal::Instance()->GetUpdateTelemetrySinkRegistry();
}

/*-------------------------------------------------------------------------*/

CProductCatalogueProviderRegistry&
CProductManager::CatalogueProviders( void ) const
{GUCEF_TRACE;

    return GUCEF_NULL != m_catalogueProviders ? *m_catalogueProviders : CProdManGlobal::Instance()->GetProductCatalogueProviderRegistry();
}

/*-------------------------------------------------------------------------*/

void CProductManager::SetInstalledProducts( CInstalledProducts* installed ) {GUCEF_TRACE; m_installed = installed; }
void CProductManager::SetCoordinator( CUpdateCoordinator* coordinator ) {GUCEF_TRACE; m_coordinator = coordinator; }
void CProductManager::SetTrustedKeys( const PATCHER::CTrustedKeySet& keys ) {GUCEF_TRACE; m_keys = keys; }
void CProductManager::SetTargetDefaults( const CUpdateTargetSettings& defaults ) {GUCEF_TRACE; m_targetDefaults = defaults; }
void CProductManager::SetInstallBase( const CORE::CString& installBaseVfsPath ) {GUCEF_TRACE; m_installBase = PATCHER::CReleaseRepository::NormaliseVfsPath( installBaseVfsPath ); }
const CORE::CString& CProductManager::GetInstallBase( void ) const {GUCEF_TRACE; return m_installBase; }
void CProductManager::SetContentBase( const CORE::CString& contentBaseVfsPath ) {GUCEF_TRACE; m_contentBase = PATCHER::CReleaseRepository::NormaliseVfsPath( contentBaseVfsPath ); }
const CORE::CString& CProductManager::GetContentBase( void ) const {GUCEF_TRACE; return m_contentBase; }
void CProductManager::SetCustomMountPrefix( const CORE::CString& mountPrefix ) {GUCEF_TRACE; m_customMountPrefix = PATCHER::CReleaseRepository::NormaliseVfsPath( mountPrefix ); }
void CProductManager::SetStoreContext( const CStoreInstallContext& context ) {GUCEF_TRACE; m_storeContext = context; }
void CProductManager::SetActiveStore( const CORE::CString& storeId ) {GUCEF_TRACE; m_activeStore = storeId.IsNULLOrEmpty() ? CStoreIntegrationRegistry::DirectStoreId : storeId; }
const CORE::CString& CProductManager::GetActiveStore( void ) const {GUCEF_TRACE; return m_activeStore; }
void CProductManager::SetProgramVersions( const CORE::CString& launcherVersion, const CORE::CString& serviceVersion ) {GUCEF_TRACE; m_launcherVersion = launcherVersion; m_serviceVersion = serviceVersion; m_factsDirty = true; }
void CProductManager::SetDefaultUpdatePolicy( const CORE::CString& updatePolicy ) {GUCEF_TRACE; if ( CInstalledProduct::IsValidUpdatePolicy( updatePolicy ) ) m_defaultUpdatePolicy = updatePolicy; }
void CProductManager::SetCheckIntervalMs( UInt64 intervalMs ) {GUCEF_TRACE; m_checkIntervalMs = intervalMs; }
void CProductManager::SetRunningCheckIntervalMs( UInt64 intervalMs ) {GUCEF_TRACE; m_runningCheckIntervalMs = intervalMs; }
void CProductManager::SetSweepIntervalMs( UInt64 intervalMs ) {GUCEF_TRACE; m_sweepIntervalMs = intervalMs > 0 ? intervalMs : 1; }
void CProductManager::SetRunningProbe( CIProductRunningProbe* probe ) {GUCEF_TRACE; m_probe = probe; }
void CProductManager::SetCatalogueSource( const CORE::CString& providerId, const CORE::CString& location ) {GUCEF_TRACE; m_catalogueProvider = providerId; m_catalogueLocation = location; }
void CProductManager::SetStoreIntegrations( CStoreIntegrationRegistry* registry ) {GUCEF_TRACE; m_stores = registry; }
void CProductManager::SetEntitlementProviders( CEntitlementProviderRegistry* registry ) {GUCEF_TRACE; m_entitlements = registry; m_factsDirty = true; }
void CProductManager::SetContentFeeds( CContentFeedRegistry* registry ) {GUCEF_TRACE; m_feeds = registry; }
void CProductManager::SetRepositorySelectors( CRepositorySelectorRegistry* registry ) {GUCEF_TRACE; m_selectors = registry; }
void CProductManager::SetTelemetrySinks( CUpdateTelemetrySinkRegistry* registry ) {GUCEF_TRACE; m_telemetry = registry; }
void CProductManager::SetCatalogueProviders( CProductCatalogueProviderRegistry* registry ) {GUCEF_TRACE; m_catalogueProviders = registry; }

/*-------------------------------------------------------------------------*/

void
CProductManager::SetRetryBackoff( UInt64 minimumMs, UInt64 maximumMs )
{GUCEF_TRACE;

    m_retryMinimumMs = minimumMs > 0 ? minimumMs : 1;
    m_retryMaximumMs = maximumMs >= m_retryMinimumMs ? maximumMs : m_retryMinimumMs;
    for ( TStateMap::iterator s = m_states.begin(); s != m_states.end(); ++s )
        (*s).second->SetRetryBackoff( m_retryMinimumMs, m_retryMaximumMs );
}

/*-------------------------------------------------------------------------*/

void
CProductManager::MarkChanged( void )
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_lock );
    ++m_revision;
}

/*-------------------------------------------------------------------------*/

bool
CProductManager::FindState( const CORE::CString& productId, CProductState*& state ) const
{GUCEF_TRACE;

    TStateMap::const_iterator i = m_states.find( productId );
    if ( i == m_states.end() )
        return false;
    state = (*i).second;
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CProductManager::IsInitialized( void ) const
{GUCEF_TRACE;

    return m_initialized;
}

/*-------------------------------------------------------------------------*/

void
CProductManager::RetireTargets( void )
{GUCEF_TRACE;

    TFlagMap::iterator i = m_goneTargets.begin();
    while ( i != m_goneTargets.end() )
    {
        CORE::CString error;
        if ( GUCEF_NULL == m_coordinator->FindTarget( (*i).first ) || m_coordinator->RemoveTarget( (*i).first, error ) )
            m_goneTargets.erase( i++ );
        else
            ++i;
    }
}

/*-------------------------------------------------------------------------*/

bool
CProductManager::IsProductInstalled( const CORE::CString& productId ) const
{GUCEF_TRACE;

    CInstalledProduct record;
    if ( GUCEF_NULL == m_installed || !m_installed->Find( productId, record ) )
        return false;
    return record.IsInstalled() || record.GetStoreManaged();
}

/*-------------------------------------------------------------------------*/

CORE::CString
CProductManager::MakeInstallRoot( const CORE::CString& productId ) const
{GUCEF_TRACE;

    return JoinPath( m_installBase, productId );
}

/*-------------------------------------------------------------------------*/

CStoreInstallContext
CProductManager::MakeContext( const CInstalledProduct& record ) const
{GUCEF_TRACE;

    CStoreInstallContext context( m_storeContext );
    context.SetInstallRoot( record.GetInstallRoot() );
    CORE::CString native;
    if ( m_vfs->GetNativePath( record.GetInstallRoot(), native, false ) )
        context.SetNativeInstallRoot( native );
    else
        context.SetNativeInstallRoot( record.GetNativePath() );
    if ( context.GetPlatform().IsNULLOrEmpty() )
        context.SetPlatform( CORE::GetPlatformName() );
    if ( context.GetArchitecture().IsNULLOrEmpty() )
        context.SetArchitecture( CORE::GetArchitectureName() );
    return context;
}

/*-------------------------------------------------------------------------*/

CORE::CString
CProductManager::RequirementsError( const CProductDefinition& product ) const
{GUCEF_TRACE;

    CORE::CString reason;
    product.GetRequires().IsMetBy( CORE::GetPlatformName(), CORE::GetArchitectureName(), m_launcherVersion, m_serviceVersion, reason );
    return reason;
}

/*-------------------------------------------------------------------------*/

bool
CProductManager::CheckInstallable( const CProductDefinition& product, CORE::CString& reason ) const
{GUCEF_TRACE;

    reason = RequirementsError( product );
    if ( !reason.IsNULLOrEmpty() )
        return false;
    if ( CIEntitlementProvider::ENTITLEMENT_OWNED != Entitlements().Evaluate( product ) )
    {
        reason = "the player has no right to \"" + product.GetId() + "\"";
        return false;
    }
    if ( product.IsChild() && !IsProductInstalled( product.GetParent() ) )
    {
        reason = "the parent \"" + product.GetParent() + "\" of \"" + product.GetId() + "\" is not installed";
        return false;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CProductManager::Initialize( CORE::CString& error )
{GUCEF_TRACE;

    error.Clear();
    if ( GUCEF_NULL == m_installed )
    {
        error = "the registry of installed products is not set";
        return false;
    }
    if ( GUCEF_NULL == m_coordinator )
    {
        error = "the update coordinator is not set";
        return false;
    }

    CORE::CString::StringVector bases;
    if ( !m_installBase.IsNULLOrEmpty() )
        bases.push_back( m_installBase );
    CInstalledProducts::TLoadSource source = CInstalledProducts::LOADED_NONE;
    UInt32 recovered = 0;
    m_installed->LoadOrReconstruct( bases, m_hasCatalogue ? &m_catalogue : GUCEF_NULL, source, recovered );
    GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "ProductManager: The registry of installed products has " << m_installed->GetCount() << " products, " << recovered << " of them recovered from the install roots" );

    m_telemetrySerial = m_coordinator->GetLastJobEndSerial();
    m_initialized = true;
    m_factsDirty = true;
    m_nextSweepMs = 0;
    SyncProducts();
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CProductManager::AcceptCatalogue( const CProductCatalogue& catalogue, CORE::CString& reason )
{GUCEF_TRACE;

    CORE::CString problems;
    if ( !catalogue.IsValid( problems ) )
    {
        reason = "the catalogue is not valid: " + problems;
        return false;
    }
    if ( GUCEF_NULL != m_installed && catalogue.GetSequence() < m_installed->GetCatalogueSequence() )
    {
        reason = "the catalogue has the sequence " + CORE::ToString( catalogue.GetSequence() ) + ", below the " + CORE::ToString( m_installed->GetCatalogueSequence() ) + " that was accepted before";
        return false;
    }
    m_catalogue = catalogue;
    m_hasCatalogue = true;
    if ( GUCEF_NULL != m_installed )
        m_installed->RecordCatalogueSequence( catalogue.GetSequence() );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CProductManager::SetCatalogue( const CProductCatalogue& catalogue, CORE::CString& reason )
{GUCEF_TRACE;

    reason.Clear();
    {
        MT::CScopeMutex lock( m_lock );
        if ( !AcceptCatalogue( catalogue, reason ) )
        {
            GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "ProductManager: " << reason );
            return false;
        }
    }
    GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "ProductManager: Accepted the catalogue of sequence " << catalogue.GetSequence() << " with " << catalogue.GetProductCount() << " products" );
    if ( m_initialized )
        SyncProducts();
    NotifyObserversFromThread( CatalogueRefreshedEvent );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CProductManager::HasCatalogue( void ) const
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_lock );
    return m_hasCatalogue;
}

/*-------------------------------------------------------------------------*/

bool
CProductManager::GetCatalogue( CProductCatalogue& catalogue ) const
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_lock );
    if ( !m_hasCatalogue )
        return false;
    catalogue = m_catalogue;
    return true;
}

/*-------------------------------------------------------------------------*/

void
CProductManager::SyncProducts( void )
{GUCEF_TRACE;

    TProductDefinitionVector products;
    CProductCatalogue catalogue;
    {
        MT::CScopeMutex lock( m_lock );
        if ( !m_hasCatalogue )
            return;
        catalogue = m_catalogue;
    }
    products = catalogue.GetProducts();

    // products that are gone leave the model; their installs stay where they are
    CORE::CString::StringVector gone;
    for ( TStateMap::iterator s = m_states.begin(); s != m_states.end(); ++s )
        if ( !catalogue.HasProduct( (*s).first ) )
            gone.push_back( (*s).first );
    for ( size_t g=0; g<gone.size(); ++g )
    {
        // the product leaves the model at once; the target of one that is busy is taken away when it is idle
        CORE::CString error;
        CUpdateTarget* target = m_coordinator->FindTarget( gone[ g ] );
        if ( GUCEF_NULL != target )
        {
            m_coordinator->CancelRequest( gone[ g ], CProductState::RequestTag );
            if ( !m_coordinator->RemoveTarget( gone[ g ], error ) )
            {
                GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "ProductManager: The product \"" << gone[ g ] << "\" left the catalogue, its target goes when it is idle: " << error );
                target->RequestCancellation();
                m_goneTargets[ gone[ g ] ] = true;
            }
        }
        GUCEF_DELETE m_states[ gone[ g ] ];
        m_states.erase( gone[ g ] );
        m_detections.erase( gone[ g ] );
        m_targets.erase( gone[ g ] );
        m_resumed.erase( gone[ g ] );
        MT::CScopeMutex lock( m_lock );
        m_statuses.erase( gone[ g ] );
    }

    // a product that came back keeps the target it has
    for ( size_t p=0; p<products.size(); ++p )
        m_goneTargets.erase( products[ p ].GetId() );

    // the summary list follows the catalogue: it is rebuilt from it
    m_productList = CProductInfoList();
    CORE::CString::StringVector order;
    for ( size_t p=0; p<products.size(); ++p )
    {
        const CProductDefinition& product = products[ p ];
        order.push_back( product.GetId() );
        CProductState* state = GUCEF_NULL;
        if ( !FindState( product.GetId(), state ) )
        {
            state = GUCEF_NEW CProductState( product.GetId(), *m_coordinator, *m_installed );
            state->SetRetryBackoff( m_retryMinimumMs, m_retryMaximumMs );
            m_states[ product.GetId() ] = state;
        }
        state->SetDefinition( product );
        CProductInfo summary = product.ToProductInfo();
        if ( m_installed->Contains( product.GetId() ) )
            summary.SetDeploymentState( CProductInfo::DEPLOYMENTSTATE_INSTALLED );
        m_productList.MergeProduct( summary );

        if ( m_installed->Contains( product.GetId() ) )
        {
            CORE::CString error;
            if ( !EnsureTarget( product, error ) )
                GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "ProductManager: " << error );
        }
    }
    {
        MT::CScopeMutex lock( m_lock );
        m_order = order;
        ++m_revision;
    }
    m_factsDirty = true;
    m_nextSweepMs = 0;
    NotifyObserversFromThread( ProductListChangedEvent );
}

/*-------------------------------------------------------------------------*/

bool
CProductManager::DetectStore( const CProductDefinition& product, CInstalledProduct& record, CStoreDetection& detection )
{GUCEF_TRACE;

    const CStoreInstallContext context = MakeContext( record );
    CStoreIntegrationPtr owner;
    Stores().DetectOwner( product, context, detection, &owner );
    CORE::CString::StringVector problems;
    detection.Validate( "store detection of " + product.GetId(), problems );
    if ( !problems.empty() )
    {
        GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "ProductManager: The store detection of \"" << product.GetId() << "\" is not usable and a direct install is assumed: " << CProductDocumentRules::JoinProblems( problems, 2 ) );
        detection = CStoreDetection();
        detection.SetStoreId( CStoreIntegrationRegistry::DirectStoreId );
    }

    CORE::CString applicationId = detection.GetApplicationId();
    if ( applicationId.IsNULLOrEmpty() )
    {
        const CProductStoreEntry* entry = product.FindStore( detection.GetStoreId() );
        if ( GUCEF_NULL != entry )
            applicationId = entry->GetApplicationId();
    }
    const CORE::CString contentRoot = detection.GetManaged() ? JoinPath( m_contentBase, product.GetId() ) : CORE::CString::Empty;
    if ( record.GetStoreId() != detection.GetStoreId() || record.GetStoreApplicationId() != applicationId ||
         record.GetStoreManaged() != detection.GetManaged() || record.GetContentRoot() != contentRoot )
    {
        record.SetStoreId( detection.GetStoreId() );
        record.SetStoreApplicationId( applicationId );
        record.SetStoreManaged( detection.GetManaged() );
        record.SetContentRoot( contentRoot );
        if ( !m_installed->Set( record ) )
            return false;
        GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "ProductManager: The install of \"" << product.GetId() << "\" is " << ( detection.GetManaged() ? "managed by the store \"" + detection.GetStoreId() + "\"" : CORE::CString( "a direct install" ) ) );
    }
    m_detections[ product.GetId() ] = detection;
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CProductManager::EnsureTarget( const CProductDefinition& product, CORE::CString& error )
{GUCEF_TRACE;

    CInstalledProduct record;
    if ( !m_installed->Find( product.GetId(), record ) )
    {
        error = "the product \"" + product.GetId() + "\" has no install record";
        return false;
    }
    CStoreDetection detection;
    if ( !DetectStore( product, record, detection ) )
    {
        error = "the install record of \"" + product.GetId() + "\" cannot be updated";
        return false;
    }
    m_installed->Find( product.GetId(), record );

    CORE::CString::StringVector sources;
    CRepositorySelectorPtr selector = Selectors().GetActiveProvider();
    if ( selector.IsNULL() || !selector->SelectSources( product, record.GetChannel(), sources ) || sources.empty() )
        product.GetSourcePrefixes( sources );

    CUpdateTargetSettings desired;
    const CUpdateTargetBuilder::TBuildResult built = CUpdateTargetBuilder::Build( product, record, detection, sources, m_targetDefaults, desired, error );
    CUpdateTarget* existing = m_coordinator->FindTarget( product.GetId() );
    if ( CUpdateTargetBuilder::BUILD_OK != built )
    {
        GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "ProductManager: No update target for \"" << product.GetId() << "\": " << error );
        if ( GUCEF_NULL != existing )
        {
            CORE::CString removeError;
            if ( m_coordinator->RemoveTarget( product.GetId(), removeError ) )
                m_targets.erase( product.GetId() );
        }
        return CUpdateTargetBuilder::BUILD_SELF_UPDATE_REFUSED == built;
    }

    if ( GUCEF_NULL != existing )
    {
        const CUpdateTargetSettings& have = existing->GetSettings();
        if ( have.installRoot == desired.installRoot && have.channel == desired.channel && have.sources == desired.sources &&
             have.engine.excludeStoreOwnedComponents == desired.engine.excludeStoreOwnedComponents &&
             have.engine.excludedComponents == desired.engine.excludedComponents && have.launch == desired.launch )
        {
            m_retarget.erase( product.GetId() );
            return true;
        }
        CORE::CString removeError;
        if ( !m_coordinator->RemoveTarget( product.GetId(), removeError ) )
        {
            // the target works: it is made again when it is idle
            m_retarget[ product.GetId() ] = true;
            return true;
        }
        m_retarget.erase( product.GetId() );
    }
    if ( !m_coordinator->AddTarget( desired, error ) )
        return false;
    m_targets[ product.GetId() ] = desired;
    CUpdateTarget* target = m_coordinator->FindTarget( product.GetId() );
    if ( GUCEF_NULL != target )
    {
        CORE::CString recoverReason;
        if ( !target->Recover( &recoverReason ) )
            GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "ProductManager: The install of \"" << product.GetId() << "\" could not be recovered: " << recoverReason );
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CProductManager::RefreshCatalogueAsync( UInt64 nowUtcMs, CORE::CString* reason )
{GUCEF_TRACE;

    CORE::CString poolName = "gucefPRODMAN.Catalogue";
    {
        MT::CScopeMutex lock( m_lock );
        if ( m_refreshRunning )
        {
            if ( GUCEF_NULL != reason )
                *reason = "a refresh of the catalogue runs";
            return false;
        }
        if ( m_catalogueProvider.IsNULLOrEmpty() || m_catalogueLocation.IsNULLOrEmpty() )
        {
            if ( GUCEF_NULL != reason )
                *reason = "no catalogue source is set";
            return false;
        }
        m_refreshRunning = true;
        m_refreshReady = false;
        m_refreshUtcMs = nowUtcMs;
    }

    CORE::ThreadPoolPtr pool = CORE::CCoreGlobal::Instance()->GetTaskManager().GetOrCreateThreadPool( poolName, true );
    CORE::CFutureResult queued( CORE::TASKSTATUS_QUEUEING_FAILED );
    if ( !pool.IsNULL() )
    {
        CORE::CASync async( pool );
        queued = async.QueueMemberCallback( this, &CProductManager::RunCatalogueRefresh );
    }
    if ( queued.HasNoFuture() )
    {
        MT::CScopeMutex lock( m_lock );
        m_refreshRunning = false;
        if ( GUCEF_NULL != reason )
            *reason = "the refresh cannot be queued on the thread pool \"" + poolName + "\"";
        return false;
    }
    MT::CScopeMutex lock( m_lock );
    m_refreshFuture = queued;
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CProductManager::RunCatalogueRefresh( void )
{GUCEF_TRACE;

    CORE::CString providerId;
    CORE::CString location;
    PATCHER::CTrustedKeySet keys;
    UInt64 nowUtc = 0;
    {
        MT::CScopeMutex lock( m_lock );
        providerId = m_catalogueProvider;
        location = m_catalogueLocation;
        keys = m_keys;
        nowUtc = m_refreshUtcMs;
    }

    CProductCatalogue catalogue;
    CORE::CString detail;
    CProductDocumentLoader::TLoadStatus status = CProductDocumentLoader::LOAD_UNREADABLE;
    CProductCatalogueProviderPtr provider;
    if ( !CatalogueProviders().TryGetProvider( providerId, provider ) || provider.IsNULL() )
        detail = "no catalogue provider \"" + providerId + "\" is registered";
    else
        status = provider->RetrieveCatalogue( location, keys, nowUtc, catalogue, detail );

    MT::CScopeMutex lock( m_lock );
    m_refreshStatus = status;
    m_refreshDetail = detail;
    if ( CProductDocumentLoader::LOAD_OK == status )
        m_refreshed = catalogue;
    m_refreshReady = true;
    m_refreshRunning = false;
    return true;
}

/*-------------------------------------------------------------------------*/

void
CProductManager::AcceptRefreshedCatalogue( void )
{GUCEF_TRACE;

    CProductCatalogue catalogue;
    CProductDocumentLoader::TLoadStatus status = CProductDocumentLoader::LOAD_OK;
    CORE::CString detail;
    {
        MT::CScopeMutex lock( m_lock );
        if ( !m_refreshReady )
            return;
        m_refreshReady = false;
        status = m_refreshStatus;
        detail = m_refreshDetail;
        catalogue = m_refreshed;
    }
    if ( CProductDocumentLoader::LOAD_OK == status )
    {
        CORE::CString reason;
        if ( SetCatalogue( catalogue, reason ) )
            return;
        detail = reason;
        MT::CScopeMutex lock( m_lock );
        m_refreshStatus = CProductDocumentLoader::LOAD_INVALID;
        m_refreshDetail = reason;
    }
    GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "ProductManager: The catalogue was not refreshed: " << detail );
    CORE::TCloneableString data( detail );
    NotifyObserversFromThread( CatalogueRefreshFailedEvent, &data );
}

/*-------------------------------------------------------------------------*/

bool
CProductManager::IsCatalogueRefreshRunning( void ) const
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_lock );
    return m_refreshRunning;
}

/*-------------------------------------------------------------------------*/

CProductDocumentLoader::TLoadStatus
CProductManager::GetCatalogueRefreshStatus( CORE::CString* detail ) const
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_lock );
    if ( GUCEF_NULL != detail )
        *detail = m_refreshDetail;
    return m_refreshStatus;
}

/*-------------------------------------------------------------------------*/

UInt64
CProductManager::GetRevision( void ) const
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_lock );
    return m_revision;
}

/*-------------------------------------------------------------------------*/

void
CProductManager::GetRootProductIds( CORE::CString::StringVector& productIds ) const
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_lock );
    m_catalogue.GetRootProducts( productIds );
}

/*-------------------------------------------------------------------------*/

void
CProductManager::GetChildProductIds( const CORE::CString& productId, CORE::CString::StringVector& childIds ) const
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_lock );
    m_catalogue.GetChildren( productId, childIds );
}

/*-------------------------------------------------------------------------*/

void
CProductManager::GetProductIds( CORE::CString::StringVector& productIds ) const
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_lock );
    productIds = m_order;
}

/*-------------------------------------------------------------------------*/

bool
CProductManager::GetStatus( const CORE::CString& productId, CProductStatus& status ) const
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_lock );
    TStatusMap::const_iterator i = m_statuses.find( productId );
    if ( i == m_statuses.end() )
        return false;
    status = (*i).second;
    return true;
}

/*-------------------------------------------------------------------------*/

void
CProductManager::GetAllStatus( CProductStatus::TVector& statuses ) const
{GUCEF_TRACE;

    statuses.clear();
    MT::CScopeMutex lock( m_lock );
    for ( size_t i=0; i<m_order.size(); ++i )
    {
        TStatusMap::const_iterator found = m_statuses.find( m_order[ i ] );
        if ( found != m_statuses.end() )
            statuses.push_back( (*found).second );
    }
}

/*-------------------------------------------------------------------------*/

bool
CProductManager::GetProductDefinition( const CORE::CString& productId, CProductDefinition& product ) const
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_lock );
    const CProductDefinition* found = m_catalogue.FindProduct( productId );
    if ( GUCEF_NULL == found )
        return false;
    product = *found;
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CProductManager::GetInstalledProduct( const CORE::CString& productId, CInstalledProduct& record ) const
{GUCEF_TRACE;

    return GUCEF_NULL != m_installed && m_installed->Find( productId, record );
}

/*-------------------------------------------------------------------------*/

CContentFeedPtr
CProductManager::GetContentFeed( void ) const
{GUCEF_TRACE;

    return Feeds().GetActiveProvider();
}

/*-------------------------------------------------------------------------*/

void
CProductManager::RefreshRunning( UInt64 nowMonotonicMs )
{GUCEF_TRACE;

    if ( m_lastRunningSweepMs != 0 && nowMonotonicMs < m_lastRunningSweepMs + m_runningCheckIntervalMs )
        return;
    m_lastRunningSweepMs = nowMonotonicMs;

    CIProductRunningProbe* probe = GUCEF_NULL != m_probe ? m_probe : &m_systemProbe;
    for ( TStateMap::iterator s = m_states.begin(); s != m_states.end(); ++s )
    {
        const CORE::CString& productId = (*s).first;
        CInstalledProduct record;
        bool running = false;
        if ( m_installed->Find( productId, record ) && ( record.IsInstalled() || record.GetStoreManaged() ) )
        {
            CProductDefinition product;
            if ( GetProductDefinition( productId, product ) )
                running = probe->IsRunning( product, record );
        }
        const bool was = m_wasRunning[ productId ];
        m_probeRunning[ productId ] = running;
        // a process that was seen and is gone ends the grace period of a launch
        if ( was && !running )
            (*s).second->ClearLaunched();
        m_wasRunning[ productId ] = running;
    }
}

/*-------------------------------------------------------------------------*/

void
CProductManager::ApplyFacts( UInt64 nowMonotonicMs )
{GUCEF_TRACE;

    CProductCatalogue catalogue;
    {
        MT::CScopeMutex lock( m_lock );
        catalogue = m_catalogue;
    }

    // the rights are asked again when the provider says its answers changed, or the products did
    const UInt64 revision = Entitlements().GetRevision();
    const bool refreshRights = m_factsDirty || revision != m_entitlementRevision;
    m_entitlementRevision = revision;

    CStoreIntegrationPtr buyer = Stores().GetOrDirect( m_activeStore );
    for ( size_t i=0; i<catalogue.GetProducts().size(); ++i )
    {
        const CProductDefinition& product = catalogue.GetProducts()[ i ];
        CProductState* state = GUCEF_NULL;
        if ( !FindState( product.GetId(), state ) )
            continue;

        if ( refreshRights )
        {
            const CIEntitlementProvider::TEntitlementState entitlement = Entitlements().Evaluate( product );
            CORE::CString price;
            bool canBuy = false;
            if ( CIEntitlementProvider::ENTITLEMENT_PURCHASABLE == entitlement && !buyer.IsNULL() )
            {
                CStorePurchaseAction action;
                if ( buyer->GetPurchaseAction( product, action ) && action.GetPurchasable() )
                {
                    canBuy = true;
                    price = action.GetPriceText();
                }
            }
            state->SetEntitlement( entitlement, price, canBuy );
            state->SetRequirementsError( RequirementsError( product ) );
        }
        state->SetParentReady( !product.IsChild() || IsProductInstalled( product.GetParent() ) );

        // running: the process of the product or of any ancestor
        bool running = m_probeRunning[ product.GetId() ];
        CORE::CString::StringVector ancestors;
        catalogue.GetAncestors( product.GetId(), ancestors );
        for ( size_t a=0; a<ancestors.size() && !running; ++a )
            running = m_probeRunning[ ancestors[ a ] ];
        state->SetProcessRunning( running );

        const CProductDefinition* launchProduct = catalogue.FindLaunchProduct( product.GetId() );
        state->SetLaunchable( GUCEF_NULL != launchProduct && IsProductInstalled( product.GetId() ) && IsProductInstalled( launchProduct->GetId() ) );
    }
    m_factsDirty = false;
}

/*-------------------------------------------------------------------------*/

void
CProductManager::ApplyPolicy( UInt64 nowMonotonicMs )
{GUCEF_TRACE;

    for ( TStateMap::iterator s = m_states.begin(); s != m_states.end(); ++s )
    {
        const CORE::CString& productId = (*s).first;
        CProductState* state = (*s).second;
        CUpdateTarget* target = m_coordinator->FindTarget( productId );
        if ( GUCEF_NULL == target )
            continue;
        CInstalledProduct record;
        if ( !m_installed->Find( productId, record ) )
            continue;

        // the target of a product whose definition or install changed while it was busy is made again once it is idle
        if ( m_retarget.find( productId ) != m_retarget.end() && !target->IsBusy() )
        {
            CProductDefinition product;
            CORE::CString error;
            if ( GetProductDefinition( productId, product ) && !EnsureTarget( product, error ) )
                GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "ProductManager: " << error );
            continue;
        }

        const CProductStatus& status = state->GetStatus();
        if ( state->IsPermanentlyFailed() || record.GetPaused() )
            continue;

        // an install that was interrupted (a crash, a restart) goes on by itself
        if ( !record.IsInstalled() && !record.GetStoreManaged() )
        {
            if ( m_resumed.find( productId ) == m_resumed.end() && CProductStatus::PRODUCTSTATE_NOT_INSTALLED == status.GetState() && status.HasAction( CProductStatus::PRODUCTACTION_INSTALL ) )
            {
                m_resumed[ productId ] = true;
                CORE::CString reason;
                if ( state->RequestInstall( nowMonotonicMs, &reason ) )
                    GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "ProductManager: Resuming the install of \"" << productId << "\"" );
            }
            continue;
        }

        // checks: at start and at the interval, for a product at rest
        if ( CProductStatus::PRODUCTSTATE_READY == status.GetState() || CProductStatus::PRODUCTSTATE_UPDATE_AVAILABLE == status.GetState() ||
             CProductStatus::PRODUCTSTATE_RUNNING == status.GetState() )
        {
            const UInt64 last = state->GetLastCheckMs();
            if ( ( 0 == last || nowMonotonicMs >= last + m_checkIntervalMs ) && m_checkIntervalMs > 0 )
            {
                state->RequestCheck( nowMonotonicMs );
            }
        }

        // what a check found: by the policy of the install
        // (a product that is played shows as running, the release it has waiting is still prepared)
        if ( ( CProductStatus::PRODUCTSTATE_UPDATE_AVAILABLE == status.GetState() || CProductStatus::PRODUCTSTATE_RUNNING == status.GetState() ) &&
             !state->WantsUpdate() && !target->IsBusy() && ( CUpdateTarget::TARGETSTATE_UPDATE_AVAILABLE == target->GetState() || CUpdateTarget::TARGETSTATE_PREPARED == target->GetState() ) )
        {
            if ( record.GetUpdatePolicy() == "automatic" )
                state->RequestAutomaticUpdate( nowMonotonicMs );
            else
            if ( record.GetUpdatePolicy() == "download-only" && CUpdateTarget::TARGETSTATE_UPDATE_AVAILABLE == target->GetState() )
                state->RequestPrepareOnly();
        }
    }
}

/*-------------------------------------------------------------------------*/

void
CProductManager::Aggregate( CProductStatus::TVector& statuses ) const
{GUCEF_TRACE;

    GUCEF::map< CORE::CString, size_t > index;
    for ( size_t i=0; i<statuses.size(); ++i )
        index[ statuses[ i ].GetProductId() ] = i;

    for ( size_t i=0; i<statuses.size(); ++i )
    {
        CProductStatus& status = statuses[ i ];
        CORE::CString::StringVector descendants;
        m_catalogue.GetDescendants( status.GetProductId(), descendants );

        UInt32 withUpdate = 0;
        UInt32 busy = 0;
        UInt32 failed = 0;
        UInt64 done = CProductStatus::IsBusyState( status.GetState() ) ? status.GetBytesDone() : 0;
        UInt64 total = CProductStatus::IsBusyState( status.GetState() ) ? status.GetBytesTotal() : 0;
        CProductStatus::TProductState aggregate = status.GetState();
        bool aggregateBusy = CProductStatus::IsBusyState( aggregate );
        for ( size_t d=0; d<descendants.size(); ++d )
        {
            GUCEF::map< CORE::CString, size_t >::const_iterator found = index.find( descendants[ d ] );
            if ( found == index.end() )
                continue;
            const CProductStatus& child = statuses[ (*found).second ];
            if ( CProductStatus::PRODUCTSTATE_UPDATE_AVAILABLE == child.GetState() )
                ++withUpdate;
            if ( CProductStatus::PRODUCTSTATE_FAILED == child.GetState() )
                ++failed;
            if ( CProductStatus::IsBusyState( child.GetState() ) )
            {
                ++busy;
                done += child.GetBytesDone();
                total += child.GetBytesTotal();
                if ( !aggregateBusy )
                {
                    aggregate = child.GetState();
                    aggregateBusy = true;
                }
            }
            else
            if ( !aggregateBusy && CProductStatus::PRODUCTSTATE_FAILED == child.GetState() && CProductStatus::PRODUCTSTATE_FAILED != aggregate )
                aggregate = child.GetState();
            else
            if ( !aggregateBusy && CProductStatus::PRODUCTSTATE_UPDATE_AVAILABLE == child.GetState() && CProductStatus::PRODUCTSTATE_READY == aggregate )
                aggregate = child.GetState();
        }
        status.SetChildCount( (UInt32) descendants.size() );
        status.SetChildrenWithUpdate( withUpdate );
        status.SetChildrenBusy( busy );
        status.SetChildrenFailed( failed );
        status.SetAggregateState( aggregate );
        status.SetAggregateBytesDone( done );
        status.SetAggregateBytesTotal( total );
    }
}

/*-------------------------------------------------------------------------*/

bool
CProductManager::PublishStatuses( UInt64 nowMonotonicMs, UInt64 nowUtcMs )
{GUCEF_TRACE;

    CORE::CString::StringVector order;
    {
        MT::CScopeMutex lock( m_lock );
        order = m_order;
    }
    CProductStatus::TVector statuses;
    for ( size_t i=0; i<order.size(); ++i )
    {
        CProductState* state = GUCEF_NULL;
        if ( !FindState( order[ i ], state ) )
            continue;
        state->Update( nowMonotonicMs, nowUtcMs );
        statuses.push_back( state->GetStatus() );
    }

    CORE::CString::StringVector changed;
    {
        MT::CScopeMutex lock( m_lock );
        Aggregate( statuses );
        for ( size_t i=0; i<statuses.size(); ++i )
        {
            TStatusMap::iterator found = m_statuses.find( statuses[ i ].GetProductId() );
            if ( found == m_statuses.end() || !( (*found).second == statuses[ i ] ) )
            {
                m_statuses[ statuses[ i ].GetProductId() ] = statuses[ i ];
                changed.push_back( statuses[ i ].GetProductId() );
            }
        }
        if ( !changed.empty() )
            ++m_revision;
    }
    for ( size_t c=0; c<changed.size(); ++c )
    {
        CORE::TCloneableString data( changed[ c ] );
        NotifyObserversFromThread( ProductStatusChangedEvent, &data );
    }
    return !changed.empty();
}

/*-------------------------------------------------------------------------*/

void
CProductManager::ReportJobEnds( void )
{GUCEF_TRACE;

    CUpdateCoordinator::TJobEndVector ends;
    if ( 0 == m_coordinator->GetJobEndsSince( m_telemetrySerial, ends ) )
        return;
    CUpdateTelemetrySinkPtr sink = Telemetry().GetActiveProvider();
    for ( size_t i=0; i<ends.size(); ++i )
    {
        const CUpdateCoordinator::SJobEnd& end = ends[ i ];
        if ( end.serial > m_telemetrySerial )
            m_telemetrySerial = end.serial;
        if ( sink.IsNULL() )
            continue;
        CUpdateOutcomeReport report;
        report.SetProductId( end.targetId );
        CUpdateTarget* target = m_coordinator->FindTarget( end.targetId );
        if ( GUCEF_NULL != target )
            report.SetChannel( target->GetSettings().channel );
        report.SetJobKind( CUpdateTarget::JobToString( end.job ) );
        report.SetSuccess( end.success );
        report.SetCancelled( end.cancelled );
        report.SetOutcome( PATCHER::CProductUpdaterEvents::OutcomeToString( end.outcome ) );
        report.SetError( Sanitise( end.error ) );
        report.SetFromSequence( end.installedSequence );
        report.SetToSequence( end.targetSequence );
        sink->ReportOutcome( report );
    }
}

/*-------------------------------------------------------------------------*/

void
CProductManager::FollowLaunches( UInt64 nowMonotonicMs )
{GUCEF_TRACE;

    CORE::CString::StringVector done;
    for ( TFutureMap::iterator l = m_launches.begin(); l != m_launches.end(); ++l )
    {
        if ( !(*l).second.IsReady() )
            continue;
        done.push_back( (*l).first );
        CProductLauncher::SResult result;
        TLauncherMap::iterator launcher = m_launchers.find( (*l).first );
        const bool started = launcher != m_launchers.end() && (*launcher).second->GetLastResult( result ) && result.started;
        CORE::TCloneableString data( (*l).first );
        if ( started )
        {
            GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "ProductManager: \"" << (*l).first << "\" runs as the process " << result.processId );
            NotifyObserversFromThread( ProductLaunchedEvent, &data );
        }
        else
        {
            GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "ProductManager: \"" << (*l).first << "\" did not start: " << ( launcher != m_launchers.end() ? result.error : CORE::CString( "no launcher" ) ) );
            NotifyObserversFromThread( ProductLaunchFailedEvent, &data );
        }
    }
    for ( size_t d=0; d<done.size(); ++d )
        m_launches.erase( done[ d ] );
}

/*-------------------------------------------------------------------------*/

void
CProductManager::Update( UInt64 nowMonotonicMs, UInt64 nowUtcMs )
{GUCEF_TRACE;

    m_nowMs = nowMonotonicMs;
    if ( !m_initialized || GUCEF_NULL == m_coordinator )
        return;

    m_coordinator->Update( nowUtcMs );
    if ( !m_goneTargets.empty() )
        RetireTargets();
    AcceptRefreshedCatalogue();
    FollowLaunches( nowMonotonicMs );

    CContentFeedPtr feed = Feeds().GetActiveProvider();
    if ( !feed.IsNULL() )
        feed->Update( nowMonotonicMs, nowUtcMs );

    // the model is looked at as often as the sweep interval, and less often while nothing happens
    if ( nowMonotonicMs < m_nextSweepMs )
        return;
    bool anyBusy = false;
    {
        MT::CScopeMutex lock( m_lock );
        for ( TStatusMap::const_iterator s = m_statuses.begin(); s != m_statuses.end(); ++s )
            if ( (*s).second.IsBusy() || (*s).second.GetRetryInMs() > 0 )
                anyBusy = true;
    }
    m_nextSweepMs = nowMonotonicMs + ( anyBusy ? m_sweepIntervalMs : 5 * m_sweepIntervalMs );

    RefreshRunning( nowMonotonicMs );
    ApplyFacts( nowMonotonicMs );
    if ( PublishStatuses( nowMonotonicMs, nowUtcMs ) )
    {
        // what a product is allowed to do follows from what the others are: facts and statuses settle in the same sweep
        ApplyFacts( nowMonotonicMs );
        PublishStatuses( nowMonotonicMs, nowUtcMs );
    }
    ApplyPolicy( nowMonotonicMs );
    ReportJobEnds();
}

/*-------------------------------------------------------------------------*/

CProductLauncher*
CProductManager::GetLauncher( const CORE::CString& productId )
{GUCEF_TRACE;

    TLauncherMap::iterator i = m_launchers.find( productId );
    if ( i != m_launchers.end() )
        return (*i).second;
    CProductLauncher* launcher = GUCEF_NEW CProductLauncher();
    m_launchers[ productId ] = launcher;
    return launcher;
}

/*-------------------------------------------------------------------------*/

bool
CProductManager::Install( const CORE::CString& productId, const CORE::CString& channel, const CORE::CString& nativeDirectory, CORE::CString& reason )
{GUCEF_TRACE;

    reason.Clear();
    if ( !m_initialized )
    {
        reason = "the product manager is not initialized";
        return false;
    }
    CProductDefinition product;
    if ( !GetProductDefinition( productId, product ) )
    {
        reason = "the catalogue has no product \"" + productId + "\"";
        return false;
    }
    if ( !CheckInstallable( product, reason ) )
        return false;
    CProductState* state = GUCEF_NULL;
    if ( !FindState( productId, state ) )
    {
        reason = "the product \"" + productId + "\" is not in the model";
        return false;
    }
    CInstalledProduct record;
    const bool known = m_installed->Find( productId, record );
    if ( known && ( record.IsInstalled() || record.GetStoreManaged() ) )
    {
        reason = "\"" + productId + "\" is installed already: update it";
        return false;
    }
    if ( state->GetStatus().IsBusy() )
    {
        reason = "\"" + productId + "\" is busy";
        return false;
    }

    CORE::CString chosenChannel = channel;
    if ( chosenChannel.IsNULLOrEmpty() )
    {
        const CProductCatalogueChannel* defaultChannel = product.GetDefaultChannel();
        if ( GUCEF_NULL != defaultChannel )
            chosenChannel = defaultChannel->GetName();
    }
    if ( GUCEF_NULL == product.FindChannel( chosenChannel ) )
    {
        reason = "the product \"" + productId + "\" has no channel \"" + chosenChannel + "\"";
        return false;
    }

    CORE::CString root = MakeInstallRoot( productId );
    CORE::CString nativePath;
    if ( !nativeDirectory.IsNULLOrEmpty() )
    {
        // a directory the player chose is a mount of its own
        const CORE::CString directory = CORE::RelativePath( nativeDirectory );
        if ( !CORE::DirExists( directory ) && !CORE::CreateDirs( directory ) )
        {
            reason = "the directory \"" + directory + "\" cannot be made";
            return false;
        }
        root = JoinPath( m_customMountPrefix, productId );
        const CORE::CString archiveName = "prodman-install-" + productId;
        if ( !m_vfs->IsMountedArchive( archiveName ) && !m_vfs->AddRoot( directory, archiveName, true, false, root ) )
        {
            reason = "the directory \"" + directory + "\" cannot be mounted at \"" + root + "\"";
            return false;
        }
        nativePath = directory;
    }

    record = CInstalledProduct();
    record.SetProductId( productId );
    record.SetInstallRoot( root );
    record.SetNativePath( nativePath );
    record.SetChannel( chosenChannel );
    record.SetState( CProductStatus::StateToString( CProductStatus::PRODUCTSTATE_NOT_INSTALLED ) );
    record.SetUpdatePolicy( m_defaultUpdatePolicy );
    if ( !m_installed->Set( record ) )
    {
        reason = "the install of \"" + productId + "\" cannot be recorded";
        return false;
    }
    m_resumed[ productId ] = true;
    if ( !EnsureTarget( product, reason ) )
        return false;
    m_factsDirty = true;
    ApplyFacts( m_nowMs );
    if ( !state->RequestInstall( m_nowMs, &reason ) )
        return false;
    m_nextSweepMs = 0;
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CProductManager::RegisterExistingInstall( const CORE::CString& productId, const CORE::CString& installRootVfsPath, const CORE::CString& nativePath, CORE::CString& reason )
{GUCEF_TRACE;

    reason.Clear();
    if ( !m_initialized )
    {
        reason = "the product manager is not initialized";
        return false;
    }
    CProductDefinition product;
    if ( !GetProductDefinition( productId, product ) )
    {
        reason = "the catalogue has no product \"" + productId + "\"";
        return false;
    }
    CInstalledProduct record;
    if ( !m_installed->Find( productId, record ) )
    {
        record.SetProductId( productId );
        record.SetUpdatePolicy( m_defaultUpdatePolicy );
        record.SetState( CProductStatus::StateToString( CProductStatus::PRODUCTSTATE_NOT_INSTALLED ) );
    }
    const CProductCatalogueChannel* defaultChannel = product.GetDefaultChannel();
    if ( record.GetChannel().IsNULLOrEmpty() && GUCEF_NULL != defaultChannel )
        record.SetChannel( defaultChannel->GetName() );
    record.SetInstallRoot( PATCHER::CReleaseRepository::NormaliseVfsPath( installRootVfsPath ) );
    record.SetNativePath( nativePath );
    if ( !m_installed->Set( record ) )
    {
        reason = "the install of \"" + productId + "\" cannot be recorded";
        return false;
    }
    m_resumed[ productId ] = true;
    if ( !EnsureTarget( product, reason ) )
        return false;
    m_installed->Find( productId, record );
    CProductState* state = GUCEF_NULL;
    if ( FindState( productId, state ) )
        state->RequestCheck( m_nowMs );
    m_factsDirty = true;
    m_nextSweepMs = 0;
    MarkChanged();
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CProductManager::UpdateProduct( const CORE::CString& productId, CORE::CString& reason )
{GUCEF_TRACE;

    reason.Clear();
    CProductState* state = GUCEF_NULL;
    if ( !FindState( productId, state ) )
    {
        reason = "unknown product \"" + productId + "\"";
        return false;
    }
    if ( !IsProductInstalled( productId ) )
    {
        reason = "\"" + productId + "\" is not installed";
        return false;
    }
    if ( !state->RequestUpdate( m_nowMs, &reason ) )
        return false;
    m_nextSweepMs = 0;
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CProductManager::Play( const CORE::CString& productId, CStoreLaunchPlan& plan, CORE::CString& reason )
{GUCEF_TRACE;

    reason.Clear();
    plan = CStoreLaunchPlan();
    if ( !m_initialized )
    {
        reason = "the product manager is not initialized";
        return false;
    }
    CProductCatalogue catalogue;
    if ( !GetCatalogue( catalogue ) || !catalogue.HasProduct( productId ) )
    {
        reason = "the catalogue has no product \"" + productId + "\"";
        return false;
    }
    const CProductDefinition* launchProduct = catalogue.FindLaunchProduct( productId );
    if ( GUCEF_NULL == launchProduct )
    {
        reason = "neither \"" + productId + "\" nor a parent has a launch plan";
        return false;
    }
    if ( !IsProductInstalled( productId ) || !IsProductInstalled( launchProduct->GetId() ) )
    {
        reason = "\"" + productId + "\" is not installed";
        return false;
    }
    CProductState* state = GUCEF_NULL;
    if ( FindState( productId, state ) && CProductStatus::PRODUCTSTATE_RUNNING == state->GetStatus().GetState() )
    {
        reason = "\"" + productId + "\" runs already";
        return false;
    }

    CInstalledProduct record;
    m_installed->Find( launchProduct->GetId(), record );
    CStoreDetection detection;
    TDetectionMap::const_iterator detected = m_detections.find( launchProduct->GetId() );
    if ( detected == m_detections.end() )
        DetectStore( *launchProduct, record, detection );
    else
        detection = (*detected).second;
    m_installed->Find( launchProduct->GetId(), record );

    CStoreIntegrationPtr integration = Stores().GetOrDirect( detection.GetStoreId() );
    if ( integration.IsNULL() )
    {
        reason = "no store integration \"" + detection.GetStoreId() + "\" is registered";
        return false;
    }
    if ( !integration->GetLaunchPlan( *launchProduct, MakeContext( record ), detection, plan ) )
    {
        reason = plan.GetDetail().IsNULLOrEmpty() ? CORE::CString( "the store integration \"" + detection.GetStoreId() + "\" has no launch plan" ) : plan.GetDetail();
        return false;
    }
    CORE::CString::StringVector problems;
    plan.Validate( "launch plan", problems );
    if ( !problems.empty() )
    {
        reason = "the launch plan of the store integration is not valid: " + CProductDocumentRules::JoinProblems( problems, 2 );
        return false;
    }
    if ( plan.IsStoreUri() )
    {
        GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "ProductManager: \"" << productId << "\" is started through the store: the caller opens the URI" );
        return true;
    }

    // the files of the product are where the install is, whoever owns them: the content root holds the launcher's own components only
    CUpdateTargetSettings settings;
    TTargetMap::const_iterator built = m_targets.find( launchProduct->GetId() );
    if ( built != m_targets.end() )
        settings = (*built).second;
    else
        settings = m_targetDefaults;
    settings.id = launchProduct->GetId();
    settings.product = launchProduct->GetId();
    settings.installRoot = record.GetInstallRoot();
    settings.launch = launchProduct->GetLaunch();
    if ( record.GetStoreManaged() )
        settings.applyMode = PATCHER::CApplyJournal::MODE_IN_PLACE;
    if ( plan.IsChildProcess() )
    {
        // what the store started the launcher with goes on to the product, after what the plan itself passes
        for ( size_t a=0; a<plan.GetArguments().size(); ++a )
            settings.launch.arguments.push_back( plan.GetArguments()[ a ] );
        for ( CORE::CString::StringMap::const_iterator e = plan.GetEnvironment().begin(); e != plan.GetEnvironment().end(); ++e )
            settings.launch.environment[ (*e).first ] = (*e).second;
    }

    CProductLauncher* launcher = GetLauncher( launchProduct->GetId() );
    CORE::CString launchReason;
    CORE::CFutureResult future = launcher->LaunchAsync( settings, &launchReason, true );
    if ( future.HasNoFuture() && !launchReason.IsNULLOrEmpty() )
    {
        reason = launchReason;
        return false;
    }
    CProductLauncher::SResult result;
    if ( future.IsReady() && launcher->GetLastResult( result ) && !result.started )
    {
        reason = result.error;
        return false;
    }
    m_launches.erase( launchProduct->GetId() );
    m_launches.insert( TFutureMap::value_type( launchProduct->GetId(), future ) );
    CProductState* launchedState = GUCEF_NULL;
    if ( FindState( launchProduct->GetId(), launchedState ) )
        launchedState->NoteLaunched( m_nowMs );
    if ( FindState( productId, launchedState ) )
        launchedState->NoteLaunched( m_nowMs );
    m_nextSweepMs = 0;
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CProductManager::Pause( const CORE::CString& productId, CORE::CString& reason )
{GUCEF_TRACE;

    reason.Clear();
    CProductState* state = GUCEF_NULL;
    if ( !FindState( productId, state ) )
    {
        reason = "unknown product \"" + productId + "\"";
        return false;
    }
    if ( !state->RequestPause( &reason ) )
        return false;
    m_nextSweepMs = 0;
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CProductManager::Resume( const CORE::CString& productId, CORE::CString& reason )
{GUCEF_TRACE;

    reason.Clear();
    CProductState* state = GUCEF_NULL;
    if ( !FindState( productId, state ) )
    {
        reason = "unknown product \"" + productId + "\"";
        return false;
    }
    if ( !state->RequestResume( m_nowMs, &reason ) )
        return false;
    m_nextSweepMs = 0;
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CProductManager::Retry( const CORE::CString& productId, CORE::CString& reason )
{GUCEF_TRACE;

    reason.Clear();
    CProductState* state = GUCEF_NULL;
    if ( !FindState( productId, state ) )
    {
        reason = "unknown product \"" + productId + "\"";
        return false;
    }
    if ( !state->RequestRetry( m_nowMs, &reason ) )
        return false;
    m_nextSweepMs = 0;
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CProductManager::Repair( const CORE::CString& productId, CORE::CString& reason )
{GUCEF_TRACE;

    reason.Clear();
    CProductState* state = GUCEF_NULL;
    if ( !FindState( productId, state ) )
    {
        reason = "unknown product \"" + productId + "\"";
        return false;
    }
    if ( !state->RequestRepair( &reason ) )
        return false;
    m_nextSweepMs = 0;
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CProductManager::Buy( const CORE::CString& productId, CORE::CString& openUri, CORE::CString& reason )
{GUCEF_TRACE;

    reason.Clear();
    openUri.Clear();
    CProductDefinition product;
    if ( !GetProductDefinition( productId, product ) )
    {
        reason = "the catalogue has no product \"" + productId + "\"";
        return false;
    }
    if ( CIEntitlementProvider::ENTITLEMENT_PURCHASABLE != Entitlements().Evaluate( product ) )
    {
        reason = "\"" + productId + "\" cannot be bought";
        return false;
    }
    CStoreIntegrationPtr integration = Stores().GetOrDirect( m_activeStore );
    if ( integration.IsNULL() )
    {
        reason = "no store integration \"" + m_activeStore + "\" is registered";
        return false;
    }
    return integration->BeginPurchase( product, openUri, reason );
}

/*-------------------------------------------------------------------------*/

bool
CProductManager::SetUpdatePolicy( const CORE::CString& productId, const CORE::CString& updatePolicy, CORE::CString& reason )
{GUCEF_TRACE;

    reason.Clear();
    if ( !CInstalledProduct::IsValidUpdatePolicy( updatePolicy ) )
    {
        reason = "the update policy \"" + updatePolicy + "\" is not known";
        return false;
    }
    CInstalledProduct record;
    if ( !m_installed->Find( productId, record ) )
    {
        reason = "\"" + productId + "\" has no install";
        return false;
    }
    record.SetUpdatePolicy( updatePolicy );
    if ( !m_installed->Set( record ) )
    {
        reason = "the policy cannot be recorded";
        return false;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CProductManager::RetrieveProductInfo( const CORE::CString& combinedProductName, CProductInfo& productInfo ) const
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_lock );
    const CProductInfo* foundProductInfo = m_productList.RetrieveProductInfo( combinedProductName );
    if ( GUCEF_NULL != foundProductInfo )
    {
        productInfo = *foundProductInfo;
        return true;
    }
    return false;
}

/*-------------------------------------------------------------------------*/

void
CProductManager::RetrieveProductList( CProductInfoList& productList ) const
{GUCEF_TRACE;

    RetrieveProductList( CProductInfo::DEPLOYMENTSTATE_UNKNOWN, CProductInfo::PRODUCTTYPE_UNKNOWN, productList );
}

/*-------------------------------------------------------------------------*/

void
CProductManager::RetrieveProductList( const TDeploymentStatus deploymentState ,
                                      const TProductType productType          ,
                                      CProductInfoList& productList           ) const
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_lock );
    m_productList.RetrieveListSubSet( deploymentState, productType, productList );
}

/*-------------------------------------------------------------------------*/

bool
CProductManager::MergeProductList( const CProductInfoList& productList )
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_lock );
    return m_productList.MergeProductList( productList );
}

/*-------------------------------------------------------------------------*/

bool
CProductManager::MergeProduct( const CProductInfo& productInfo )
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_lock );
    return m_productList.MergeProduct( productInfo );
}

/*-------------------------------------------------------------------------*/

bool
CProductManager::SaveConfig( GUCEF::CORE::CDataNode& node ) const
{GUCEF_TRACE;

    GUCEF_SYSTEM_LOG( CORE::LOGLEVEL_NORMAL, "Saving the product manager configuration" );

    GUCEF::CORE::CDataNode* n = node.Structure( "GUCEF%PRODMAN%CProductManager", '%' );
    n->SetAttribute( "InstallBase", m_installBase );
    n->SetAttribute( "ContentBase", m_contentBase );
    n->SetAttribute( "CustomMountPrefix", m_customMountPrefix );
    n->SetAttribute( "CatalogueProvider", m_catalogueProvider );
    n->SetAttribute( "CatalogueLocation", m_catalogueLocation );
    n->SetAttribute( "ActiveStore", m_activeStore );
    n->SetAttribute( "DefaultUpdatePolicy", m_defaultUpdatePolicy );
    n->SetAttribute( "CheckIntervalMs", m_checkIntervalMs );
    n->SetAttribute( "RunningCheckIntervalMs", m_runningCheckIntervalMs );
    n->SetAttribute( "RetryMinimumMs", m_retryMinimumMs );
    n->SetAttribute( "RetryMaximumMs", m_retryMaximumMs );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CProductManager::LoadConfig( const GUCEF::CORE::CDataNode& node )
{GUCEF_TRACE;

    GUCEF_SYSTEM_LOG( GUCEF::CORE::LOGLEVEL_NORMAL, "CProductManager: Loading the configuration" );

    const GUCEF::CORE::CDataNode* n = node.Search( "GUCEF%PRODMAN%CProductManager", '%', false );
    if ( GUCEF_NULL == n )
    {
        // an application that uses no product layer has no section: the defaults stay, which is no failure
        GUCEF_SYSTEM_LOG( GUCEF::CORE::LOGLEVEL_BELOW_NORMAL, "CProductManager: The configuration has no section GUCEF%PRODMAN%CProductManager, the defaults stay" );
        return true;
    }
    SetInstallBase( n->GetAttributeValueOrChildValueByName( "InstallBase" ).AsString( m_installBase, true ) );
    SetContentBase( n->GetAttributeValueOrChildValueByName( "ContentBase" ).AsString( m_contentBase, true ) );
    SetCustomMountPrefix( n->GetAttributeValueOrChildValueByName( "CustomMountPrefix" ).AsString( m_customMountPrefix, true ) );
    m_catalogueProvider = n->GetAttributeValueOrChildValueByName( "CatalogueProvider" ).AsString( m_catalogueProvider, true );
    m_catalogueLocation = n->GetAttributeValueOrChildValueByName( "CatalogueLocation" ).AsString( m_catalogueLocation, true );
    SetActiveStore( n->GetAttributeValueOrChildValueByName( "ActiveStore" ).AsString( m_activeStore, true ) );
    SetDefaultUpdatePolicy( n->GetAttributeValueOrChildValueByName( "DefaultUpdatePolicy" ).AsString( m_defaultUpdatePolicy, true ) );
    m_checkIntervalMs = n->GetAttributeValueOrChildValueByName( "CheckIntervalMs" ).AsUInt64( m_checkIntervalMs, true );
    m_runningCheckIntervalMs = n->GetAttributeValueOrChildValueByName( "RunningCheckIntervalMs" ).AsUInt64( m_runningCheckIntervalMs, true );
    SetRetryBackoff( n->GetAttributeValueOrChildValueByName( "RetryMinimumMs" ).AsUInt64( m_retryMinimumMs, true ),
                     n->GetAttributeValueOrChildValueByName( "RetryMaximumMs" ).AsUInt64( m_retryMaximumMs, true ) );
    return true;
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CProductManager::GetClassTypeName( void ) const
{GUCEF_TRACE;

    static const CORE::CString classTypeName = "GUCEF::PRODMAN::CProductManager";
    return classTypeName;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace PRODMAN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
