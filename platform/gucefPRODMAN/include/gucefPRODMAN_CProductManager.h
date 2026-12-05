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

#ifndef GUCEF_PRODMAN_CPRODUCTMANAGER_H
#define GUCEF_PRODMAN_CPRODUCTMANAGER_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_MT_CMUTEX_H
#include "gucefMT_CMutex.h"
#define GUCEF_MT_CMUTEX_H
#endif /* GUCEF_MT_CMUTEX_H ? */

#ifndef GUCEF_CORE_CGLOBALLYCONFIGURABLE_H
#include "gucefCORE_CGloballyConfigurable.h"
#define GUCEF_CORE_CGLOBALLYCONFIGURABLE_H
#endif /* GUCEF_CORE_CGLOBALLYCONFIGURABLE_H ? */

#ifndef GUCEF_CORE_CTSGNOTIFIER_H
#include "CTSGNotifier.h"
#define GUCEF_CORE_CTSGNOTIFIER_H
#endif /* GUCEF_CORE_CTSGNOTIFIER_H ? */

#ifndef GUCEF_CORE_CFUTURERESULT_H
#include "gucefCORE_CFutureResult.h"
#define GUCEF_CORE_CFUTURERESULT_H
#endif /* GUCEF_CORE_CFUTURERESULT_H ? */

#ifndef GUCEF_VFS_CVFS_H
#include "gucefVFS_CVFS.h"
#define GUCEF_VFS_CVFS_H
#endif /* GUCEF_VFS_CVFS_H ? */

#ifndef GUCEF_PRODMAN_CPRODUCTINFOLIST_H
#include "gucefPRODMAN_CProductInfoList.h"
#define GUCEF_PRODMAN_CPRODUCTINFOLIST_H
#endif /* GUCEF_PRODMAN_CPRODUCTINFOLIST_H ? */

#ifndef GUCEF_PRODMAN_CPRODUCTCATALOGUE_H
#include "gucefPRODMAN_CProductCatalogue.h"
#define GUCEF_PRODMAN_CPRODUCTCATALOGUE_H
#endif /* GUCEF_PRODMAN_CPRODUCTCATALOGUE_H ? */

#ifndef GUCEF_PRODMAN_CINSTALLEDPRODUCTS_H
#include "gucefPRODMAN_CInstalledProducts.h"
#define GUCEF_PRODMAN_CINSTALLEDPRODUCTS_H
#endif /* GUCEF_PRODMAN_CINSTALLEDPRODUCTS_H ? */

#ifndef GUCEF_PRODMAN_CUPDATECOORDINATOR_H
#include "gucefPRODMAN_CUpdateCoordinator.h"
#define GUCEF_PRODMAN_CUPDATECOORDINATOR_H
#endif /* GUCEF_PRODMAN_CUPDATECOORDINATOR_H ? */

#ifndef GUCEF_PRODMAN_CPRODUCTSTATE_H
#include "gucefPRODMAN_CProductState.h"
#define GUCEF_PRODMAN_CPRODUCTSTATE_H
#endif /* GUCEF_PRODMAN_CPRODUCTSTATE_H ? */

#ifndef GUCEF_PRODMAN_CPRODUCTLAUNCHER_H
#include "gucefPRODMAN_CProductLauncher.h"
#define GUCEF_PRODMAN_CPRODUCTLAUNCHER_H
#endif /* GUCEF_PRODMAN_CPRODUCTLAUNCHER_H ? */

#ifndef GUCEF_PRODMAN_CIPRODUCTRUNNINGPROBE_H
#include "gucefPRODMAN_CIProductRunningProbe.h"
#define GUCEF_PRODMAN_CIPRODUCTRUNNINGPROBE_H
#endif /* GUCEF_PRODMAN_CIPRODUCTRUNNINGPROBE_H ? */

#ifndef GUCEF_PRODMAN_CSYSTEMPRODUCTRUNNINGPROBE_H
#include "gucefPRODMAN_CSystemProductRunningProbe.h"
#define GUCEF_PRODMAN_CSYSTEMPRODUCTRUNNINGPROBE_H
#endif /* GUCEF_PRODMAN_CSYSTEMPRODUCTRUNNINGPROBE_H ? */

#ifndef GUCEF_PRODMAN_CSTOREINTEGRATIONREGISTRY_H
#include "gucefPRODMAN_CStoreIntegrationRegistry.h"
#define GUCEF_PRODMAN_CSTOREINTEGRATIONREGISTRY_H
#endif /* GUCEF_PRODMAN_CSTOREINTEGRATIONREGISTRY_H ? */

#ifndef GUCEF_PRODMAN_CENTITLEMENTPROVIDERREGISTRY_H
#include "gucefPRODMAN_CEntitlementProviderRegistry.h"
#define GUCEF_PRODMAN_CENTITLEMENTPROVIDERREGISTRY_H
#endif /* GUCEF_PRODMAN_CENTITLEMENTPROVIDERREGISTRY_H ? */

#ifndef GUCEF_PRODMAN_CCONTENTFEEDREGISTRY_H
#include "gucefPRODMAN_CContentFeedRegistry.h"
#define GUCEF_PRODMAN_CCONTENTFEEDREGISTRY_H
#endif /* GUCEF_PRODMAN_CCONTENTFEEDREGISTRY_H ? */

#ifndef GUCEF_PRODMAN_CIREPOSITORYSELECTOR_H
#include "gucefPRODMAN_CIRepositorySelector.h"
#define GUCEF_PRODMAN_CIREPOSITORYSELECTOR_H
#endif /* GUCEF_PRODMAN_CIREPOSITORYSELECTOR_H ? */

#ifndef GUCEF_PRODMAN_CIUPDATETELEMETRYSINK_H
#include "gucefPRODMAN_CIUpdateTelemetrySink.h"
#define GUCEF_PRODMAN_CIUPDATETELEMETRYSINK_H
#endif /* GUCEF_PRODMAN_CIUPDATETELEMETRYSINK_H ? */

#ifndef GUCEF_PRODMAN_CIPRODUCTCATALOGUEPROVIDER_H
#include "gucefPRODMAN_CIProductCatalogueProvider.h"
#define GUCEF_PRODMAN_CIPRODUCTCATALOGUEPROVIDER_H
#endif /* GUCEF_PRODMAN_CIPRODUCTCATALOGUEPROVIDER_H ? */

#ifndef GUCEF_PRODMAN_CUPDATETARGETBUILDER_H
#include "gucefPRODMAN_CUpdateTargetBuilder.h"
#define GUCEF_PRODMAN_CUPDATETARGETBUILDER_H
#endif /* GUCEF_PRODMAN_CUPDATETARGETBUILDER_H ? */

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
 *  The facade of the product layer (gucefPRODMAN design sections 3 and 7): the catalogue of the products, the registry
 *  of what is installed where, the update coordinator, the store integrations, the entitlements and the launching of
 *  the products behind one model for a GUI or a service. A launcher (tools/Launcher with the widgets of gucefPRODMANGUI)
 *  and an update service compose this class and hold no update logic of their own.
 *
 *  Wiring (all of it before Initialize(); nothing here is owned, the objects outlive the manager): the registry of
 *  installed products (per user for a launcher, per machine for the service: the same class with another path), the
 *  update coordinator, the trusted keys, the defaults of the update targets (engine settings, pools, apply mode, limits:
 *  the manager sets what belongs to a product), the VFS paths where installs and the content roots of store-managed
 *  installs go, the store context (the command line and environment of the program, for the detection of the store that
 *  started it), the active store, the versions of the program for the requirements of a product, and the registries of
 *  the extension points. The registries default to those of CProdManGlobal, so a plugin that registered a store
 *  integration or an entitlement provider there is used without further wiring.
 *
 *  What the model gives a GUI (all safe from any thread; the status values are copies):
 *  - GetRootProductIds(), GetChildProductIds(): the list of products with expansions, modifications and add-ons under
 *    their parent, in the order of the catalogue;
 *  - GetStatus() and GetAllStatus(): per product a CProductStatus: state, progress, rate, time left, last error,
 *    entitlement, store, the aggregate of the children and the available actions;
 *  - ProductStatusChangedEvent (the product id), ProductListChangedEvent, CatalogueRefreshedEvent and the launch events,
 *    mailed to the pulse generator of the manager; GetRevision() rises with each change for a GUI that polls.
 *
 *  The actions are the buttons of CProductStatus: Install(), UpdateProduct(), Play(), Pause(), Resume(), Retry(), Repair(),
 *  Buy(). Each says why in `reason` when it is refused, and none is refused that the status offered as an action.
 *
 *  Store-managed installs: RegisterExistingInstall() takes an install that a store made. The registered store
 *  integrations (CStoreIntegrationRegistry) say whether a store owns it; when one does, the components the store owns are
 *  never written (the engine leaves them out, see CUpdateTargetBuilder), the components of the launcher are patched into
 *  the content root `<content base>/<product>`, a target that updates the launcher itself is refused, and Play() goes the
 *  way the store's launch plan says (a process, a store URI for the caller to open, a child process with the arguments
 *  of the store passed through).
 *
 *  Policy: an installed product is checked for a newer release at start and every check interval; depending on its update
 *  policy ("automatic", "download-only", "manual") the release is then prepared and applied, or only prepared, or only
 *  shown. A release is applied only while the product does not run (CIProductRunningProbe); it waits for the process to end.
 *  A failure that may pass is retried with a growing delay, a failure that does not pass makes the state FAILED
 *  (CProductState).
 *
 *  Threading: Initialize(), SetCatalogue(), Update() and the actions are for the owner's thread (the pulse of the GUI or
 *  the service); the work itself runs on the pools of the engine, of the launcher and of the content feed. The
 *  queries are safe from any thread.
 *
 *  The summary list of CProductInfo (RetrieveProductList() and friends) is the legacy display model, filled from the
 *  catalogue and by MergeProduct(); the facade does not need it.
 */
class GUCEF_PRODMAN_PUBLIC_CPP CProductManager : public CORE::CTSGNotifier            ,
                                                 public CORE::CGloballyConfigurable
{
    public:

    static const CORE::CEvent ProductStatusChangedEvent;    /**< CORE::TCloneableString: the product id; the status of the product changed */
    static const CORE::CEvent ProductListChangedEvent;      /**< no data: products came or went, ask for the list again */
    static const CORE::CEvent CatalogueRefreshedEvent;      /**< no data: a catalogue was accepted */
    static const CORE::CEvent CatalogueRefreshFailedEvent;  /**< CORE::TCloneableString: the reason */
    static const CORE::CEvent ProductLaunchedEvent;         /**< CORE::TCloneableString: the product id; the product was started (the moment to honour "close after launch") */
    static const CORE::CEvent ProductLaunchFailedEvent;     /**< CORE::TCloneableString: the product id */

    static void RegisterEvents( void );

    static const UInt64 DefaultCheckIntervalMs = 900000;            /**< 15 minutes */
    static const UInt64 DefaultRunningCheckIntervalMs = 2000;

    /** @param vfs the VFS the installs, the registry and the documents are in */
    explicit CProductManager( VFS::CVFS& vfs );

    CProductManager( VFS::CVFS& vfs, CORE::PulseGeneratorPtr pulseGenerator );

    virtual ~CProductManager();

    // ---- wiring ---------------------------------------------------------------------------------------------------

    void SetInstalledProducts( CInstalledProducts* installed );

    void SetCoordinator( CUpdateCoordinator* coordinator );

    void SetTrustedKeys( const PATCHER::CTrustedKeySet& keys );

    /** The settings every target starts from; the id, the product, the channel, the roots, the sources, the policy, the launch plan and the store-managed rules are the manager's */
    void SetTargetDefaults( const CUpdateTargetSettings& defaults );

    /** The VFS directory where the install of a product goes by default: "<base>/<product id>" */
    void SetInstallBase( const CORE::CString& installBaseVfsPath );

    const CORE::CString& GetInstallBase( void ) const;

    /** The VFS directory where the content roots of store-managed installs go: "<base>/<product id>"; "content" by default */
    void SetContentBase( const CORE::CString& contentBaseVfsPath );

    const CORE::CString& GetContentBase( void ) const;

    /** The VFS prefix where an install directory that the player chose is mounted: "<prefix>/<product id>"; "custom-installs" by default */
    void SetCustomMountPrefix( const CORE::CString& mountPrefix );

    /** The command line arguments and environment of the program (the store detection reads the marks a store leaves there), and optionally its platform and architecture; see CStoreInstallContext. The install root is the manager's */
    void SetStoreContext( const CStoreInstallContext& context );

    /** The store this program runs under ("direct" unless a store started it or the build is for one): the store that Buy() goes to */
    void SetActiveStore( const CORE::CString& storeId );

    const CORE::CString& GetActiveStore( void ) const;

    /** The versions of the launcher and of the update service, for the requirements of the products; empty: not told, requirements on them are met */
    void SetProgramVersions( const CORE::CString& launcherVersion, const CORE::CString& serviceVersion );

    /** "automatic", "download-only" or "manual": what a new install does about newer releases; "manual" by default */
    void SetDefaultUpdatePolicy( const CORE::CString& updatePolicy );

    void SetCheckIntervalMs( UInt64 intervalMs );

    void SetRunningCheckIntervalMs( UInt64 intervalMs );

    /** How often the model is brought up to date while products are busy; an idle model is looked at less often. 100 ms by default */
    void SetSweepIntervalMs( UInt64 intervalMs );

    /** The delay of the first retry of a failure that may pass and the most it grows to */
    void SetRetryBackoff( UInt64 minimumMs, UInt64 maximumMs );

    /** The probe that tells whether a product runs (not owned); GUCEF_NULL for the one that looks at the processes of the system */
    void SetRunningProbe( CIProductRunningProbe* probe );

    /** Which catalogue provider (an id of CProductCatalogueProviderRegistry) is asked, and for what location (a VFS path or a URI for "signed") */
    void SetCatalogueSource( const CORE::CString& providerId, const CORE::CString& location );

    void SetStoreIntegrations( CStoreIntegrationRegistry* registry );

    void SetEntitlementProviders( CEntitlementProviderRegistry* registry );

    void SetContentFeeds( CContentFeedRegistry* registry );

    void SetRepositorySelectors( CRepositorySelectorRegistry* registry );

    void SetTelemetrySinks( CUpdateTelemetrySinkRegistry* registry );

    void SetCatalogueProviders( CProductCatalogueProviderRegistry* registry );

    // ---- start and pump -------------------------------------------------------------------------------------------

    /**
     *  Loads the registry (the file, the previous copy, or a reconstruction from the install roots below the install base,
     *  see CInstalledProducts::LoadOrReconstruct()) and makes the update targets of the products in the catalogue that
     *  are installed. Needs the wiring; false with the error without it. Call it again after the wiring changed
     */
    bool Initialize( CORE::CString& error );

    bool IsInitialized( void ) const;

    /**
     *  The pump, on the owner's pulse: runs the coordinator, looks at the processes, starts the checks and the updates
     *  the policy asks for, retries what failed, brings the model up to date, hands the job ends to the telemetry sink,
     *  reports the launches, accepts a refreshed catalogue and drives the content feed in use. Never blocks.
     *
     *  @param nowMonotonicMs   a monotonic clock in milliseconds (intervals, backoff)
     *  @param nowUtcMs         the time of the day, milliseconds since 1970 UTC (validity of keys and documents)
     */
    void Update( UInt64 nowMonotonicMs, UInt64 nowUtcMs );

    // ---- the catalogue --------------------------------------------------------------------------------------------

    /**
     *  Takes a catalogue that has been verified (CProductCatalogue::LoadFromVfs() and friends): it has to validate and its
     *  sequence may not be lower than the highest one accepted before, which the registry remembers. The products of the
     *  model follow it: new ones appear, installed ones get their update target, ones that are gone leave the model
     *  (their install stays on disk). False with the reason when it is refused; the catalogue in use stays
     */
    bool SetCatalogue( const CProductCatalogue& catalogue, CORE::CString& reason );

    /**
     *  Fetches the catalogue from the provider and location of SetCatalogueSource() on a pool, verifies it with the trusted
     *  keys, and lets Update() accept it. CatalogueRefreshedEvent or CatalogueRefreshFailedEvent follow. False when a
     *  refresh runs or no source is set
     */
    bool RefreshCatalogueAsync( UInt64 nowUtcMs, CORE::CString* reason = GUCEF_NULL );

    bool IsCatalogueRefreshRunning( void ) const;

    /** A copy of the catalogue in use; false when none was accepted yet */
    bool GetCatalogue( CProductCatalogue& catalogue ) const;

    bool HasCatalogue( void ) const;

    /** How the latest refresh went: the status and the detail of the provider; LOAD_NOT_FOUND "no refresh was made yet" before the first */
    CProductDocumentLoader::TLoadStatus GetCatalogueRefreshStatus( CORE::CString* detail = GUCEF_NULL ) const;

    // ---- the model ------------------------------------------------------------------------------------------------

    /** A number that changes with every change of the model */
    UInt64 GetRevision( void ) const;

    /** The products without a parent, in the order of the catalogue */
    void GetRootProductIds( CORE::CString::StringVector& productIds ) const;

    /** The products that name the product as their parent, in the order of the catalogue */
    void GetChildProductIds( const CORE::CString& productId, CORE::CString::StringVector& childIds ) const;

    /** Every product in the order of the catalogue */
    void GetProductIds( CORE::CString::StringVector& productIds ) const;

    /** The status as of the latest Update(); false for an unknown product */
    bool GetStatus( const CORE::CString& productId, CProductStatus& status ) const;

    void GetAllStatus( CProductStatus::TVector& statuses ) const;

    /** The definition of a product of the catalogue in use */
    bool GetProductDefinition( const CORE::CString& productId, CProductDefinition& product ) const;

    /** The record of the registry of a product that has one */
    bool GetInstalledProduct( const CORE::CString& productId, CInstalledProduct& record ) const;

    /** The content feed in use (the active one of the registry); an empty pointer when none is registered */
    CContentFeedPtr GetContentFeed( void ) const;

    // ---- the actions ----------------------------------------------------------------------------------------------

    /**
     *  Installs a product: the registry gets a record, the update target is made, and the release of the channel is
     *  fetched and applied (the work goes on in the background, the status follows). A child product needs its parent
     *  installed first.
     *
     *  @param channel          a channel of the product; empty for its default channel
     *  @param nativeDirectory  the directory of the file system to install in, mounted by the manager under the custom
     *                          mount prefix; empty for "<install base>/<product id>"
     */
    bool Install( const CORE::CString& productId, const CORE::CString& channel, const CORE::CString& nativeDirectory, CORE::CString& reason );

    /**
     *  Takes an install that exists, made by a store or by another program: records it, asks the store integrations
     *  who owns it and, for an install owned by a store, makes the content root for the components of the launcher
     *
     *  @param installRootVfsPath   the VFS path of the install (mounted by the caller)
     *  @param nativePath           the directory it is mounted from; may be empty
     */
    bool RegisterExistingInstall( const CORE::CString& productId, const CORE::CString& installRootVfsPath, const CORE::CString& nativePath, CORE::CString& reason );

    bool UpdateProduct( const CORE::CString& productId, CORE::CString& reason );

    /**
     *  Starts the product (or the ancestor that holds its launch plan) as the store integration that owns the install says.
     *  For a plan that opens a store URI nothing is started: the plan comes back in `plan` for the caller to open. The
     *  start itself is a task of a pool; ProductLaunchedEvent follows once the process runs
     */
    bool Play( const CORE::CString& productId, CStoreLaunchPlan& plan, CORE::CString& reason );

    bool Pause( const CORE::CString& productId, CORE::CString& reason );

    bool Resume( const CORE::CString& productId, CORE::CString& reason );

    bool Retry( const CORE::CString& productId, CORE::CString& reason );

    bool Repair( const CORE::CString& productId, CORE::CString& reason );

    /** Hands the purchase to the store integration of the active store; `openUri` receives an address the caller opens with the system, when the integration asks for it */
    bool Buy( const CORE::CString& productId, CORE::CString& openUri, CORE::CString& reason );

    /** "automatic", "download-only" or "manual" for an installed product; kept in the registry */
    bool SetUpdatePolicy( const CORE::CString& productId, const CORE::CString& updatePolicy, CORE::CString& reason );

    // ---- the legacy summary list ----------------------------------------------------------------------------------

    typedef CProductInfo::TDeploymentStatus  TDeploymentStatus;
    typedef CProductInfo::TProductType       TProductType;

    bool RetrieveProductInfo( const CORE::CString& combinedProductName ,
                              CProductInfo& productInfo                ) const;

    void RetrieveProductList( CProductInfoList& productList ) const;

    void RetrieveProductList( const TDeploymentStatus deploymentState ,
                              const TProductType productType          ,
                              CProductInfoList& productList           ) const;

    bool MergeProductList( const CProductInfoList& productList );

    bool MergeProduct( const CProductInfo& productInfo );

    virtual bool SaveConfig( GUCEF::CORE::CDataNode& node ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual bool LoadConfig( const GUCEF::CORE::CDataNode& node ) GUCEF_VIRTUAL_OVERRIDE;

    virtual const CORE::CString& GetClassTypeName( void ) const GUCEF_VIRTUAL_OVERRIDE;

    private:

    typedef GUCEF::map< CORE::CString, CProductState* > TStateMap;
    typedef GUCEF::map< CORE::CString, CStoreDetection > TDetectionMap;
    typedef GUCEF::map< CORE::CString, CUpdateTargetSettings > TTargetMap;
    typedef GUCEF::map< CORE::CString, bool > TFlagMap;
    typedef GUCEF::map< CORE::CString, UInt64 > TTimeMap;
    typedef GUCEF::map< CORE::CString, CProductLauncher* > TLauncherMap;
    typedef GUCEF::map< CORE::CString, CORE::CFutureResult > TFutureMap;
    typedef GUCEF::map< CORE::CString, CProductStatus > TStatusMap;

    CStoreIntegrationRegistry& Stores( void ) const;
    CEntitlementProviderRegistry& Entitlements( void ) const;
    CContentFeedRegistry& Feeds( void ) const;
    CRepositorySelectorRegistry& Selectors( void ) const;
    CUpdateTelemetrySinkRegistry& Telemetry( void ) const;
    CProductCatalogueProviderRegistry& CatalogueProviders( void ) const;

    bool AcceptCatalogue( const CProductCatalogue& catalogue, CORE::CString& reason );
    void SyncProducts( void );
    void RetireTargets( void );
    bool EnsureTarget( const CProductDefinition& product, CORE::CString& error );
    bool DetectStore( const CProductDefinition& product, CInstalledProduct& record, CStoreDetection& detection );
    CStoreInstallContext MakeContext( const CInstalledProduct& record ) const;
    CORE::CString MakeInstallRoot( const CORE::CString& productId ) const;
    bool CheckInstallable( const CProductDefinition& product, CORE::CString& reason ) const;
    CORE::CString RequirementsError( const CProductDefinition& product ) const;
    void ApplyFacts( UInt64 nowMonotonicMs );
    void ApplyPolicy( UInt64 nowMonotonicMs );
    void RefreshRunning( UInt64 nowMonotonicMs );
    void Aggregate( CProductStatus::TVector& statuses ) const;
    bool PublishStatuses( UInt64 nowMonotonicMs, UInt64 nowUtcMs );
    void ReportJobEnds( void );
    void FollowLaunches( UInt64 nowMonotonicMs );
    void AcceptRefreshedCatalogue( void );
    bool RunCatalogueRefresh( void );
    CProductLauncher* GetLauncher( const CORE::CString& productId );
    bool IsProductInstalled( const CORE::CString& productId ) const;
    void MarkChanged( void );
    bool FindState( const CORE::CString& productId, CProductState*& state ) const;

    CProductManager( const CProductManager& src );              /**< not implemented */
    CProductManager& operator=( const CProductManager& src );   /**< not implemented */

    VFS::CVFS* m_vfs;
    CInstalledProducts* m_installed;
    CUpdateCoordinator* m_coordinator;
    CStoreIntegrationRegistry* m_stores;
    CEntitlementProviderRegistry* m_entitlements;
    CContentFeedRegistry* m_feeds;
    CRepositorySelectorRegistry* m_selectors;
    CUpdateTelemetrySinkRegistry* m_telemetry;
    CProductCatalogueProviderRegistry* m_catalogueProviders;
    CIProductRunningProbe* m_probe;
    CSystemProductRunningProbe m_systemProbe;

    PATCHER::CTrustedKeySet m_keys;
    CUpdateTargetSettings m_targetDefaults;
    CORE::CString m_installBase;
    CORE::CString m_contentBase;
    CORE::CString m_customMountPrefix;
    CStoreInstallContext m_storeContext;
    CORE::CString m_activeStore;
    CORE::CString m_launcherVersion;
    CORE::CString m_serviceVersion;
    CORE::CString m_defaultUpdatePolicy;
    UInt64 m_checkIntervalMs;
    UInt64 m_runningCheckIntervalMs;
    UInt64 m_sweepIntervalMs;
    UInt64 m_retryMinimumMs;
    UInt64 m_retryMaximumMs;
    CORE::CString m_catalogueProvider;
    CORE::CString m_catalogueLocation;

    bool m_initialized;
    CProductCatalogue m_catalogue;
    bool m_hasCatalogue;
    TStateMap m_states;
    CORE::CString::StringVector m_order;
    TDetectionMap m_detections;
    TTargetMap m_targets;
    TFlagMap m_probeRunning;
    TFlagMap m_wasRunning;
    TFlagMap m_resumed;
    TFlagMap m_retarget;
    TFlagMap m_goneTargets;             /**< products that left the catalogue whose target still ran a job: removed once it is idle */
    TTimeMap m_lastRunningCheckMs;
    UInt64 m_lastRunningSweepMs;
    TLauncherMap m_launchers;
    TFutureMap m_launches;
    UInt64 m_entitlementRevision;
    UInt64 m_telemetrySerial;
    UInt64 m_lastFeedRevision;
    UInt64 m_nowMs;
    UInt64 m_nextSweepMs;
    bool m_factsDirty;

    // the model as GUIs read it
    TStatusMap m_statuses;
    UInt64 m_revision;

    // the refresh of the catalogue
    CProductDocumentLoader::TLoadStatus m_refreshStatus;
    CORE::CString m_refreshDetail;
    bool m_refreshRunning;
    bool m_refreshReady;
    CProductCatalogue m_refreshed;
    CORE::CFutureResult m_refreshFuture;
    UInt64 m_refreshUtcMs;

    CProductInfoList m_productList;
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

#endif /* GUCEF_PRODMAN_CPRODUCTMANAGER_H ? */
