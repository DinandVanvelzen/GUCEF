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

#ifndef LAUNCHER_CLAUNCHERENGINE_H
#define LAUNCHER_CLAUNCHERENGINE_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_COBSERVINGNOTIFIER_H
#include "CObservingNotifier.h"
#define GUCEF_CORE_COBSERVINGNOTIFIER_H
#endif /* GUCEF_CORE_COBSERVINGNOTIFIER_H ? */

#ifndef GUCEF_VFS_CVFS_H
#include "gucefVFS_CVFS.h"
#define GUCEF_VFS_CVFS_H
#endif /* GUCEF_VFS_CVFS_H ? */

#ifndef GUCEF_PATCHER_CCONTENTUPDATEREGISTRY_H
#include "gucefPATCHER_CContentUpdateRegistry.h"
#define GUCEF_PATCHER_CCONTENTUPDATEREGISTRY_H
#endif /* GUCEF_PATCHER_CCONTENTUPDATEREGISTRY_H ? */

#ifndef GUCEF_PRODMAN_CPRODUCTMANAGER_H
#include "gucefPRODMAN_CProductManager.h"
#define GUCEF_PRODMAN_CPRODUCTMANAGER_H
#endif /* GUCEF_PRODMAN_CPRODUCTMANAGER_H ? */

#ifndef GUCEF_PRODMAN_CUPDATECOORDINATOR_H
#include "gucefPRODMAN_CUpdateCoordinator.h"
#define GUCEF_PRODMAN_CUPDATECOORDINATOR_H
#endif /* GUCEF_PRODMAN_CUPDATECOORDINATOR_H ? */

#ifndef GUCEF_PRODMAN_CINSTALLEDPRODUCTS_H
#include "gucefPRODMAN_CInstalledProducts.h"
#define GUCEF_PRODMAN_CINSTALLEDPRODUCTS_H
#endif /* GUCEF_PRODMAN_CINSTALLEDPRODUCTS_H ? */

#ifndef GUCEF_PRODMAN_CUPDATESERVICEMOUNTS_H
#include "gucefPRODMAN_CUpdateServiceMounts.h"
#define GUCEF_PRODMAN_CUPDATESERVICEMOUNTS_H
#endif /* GUCEF_PRODMAN_CUPDATESERVICEMOUNTS_H ? */

#ifndef LAUNCHER_CLAUNCHERSETTINGS_H
#include "Launcher_CLauncherSettings.h"
#define LAUNCHER_CLAUNCHERSETTINGS_H
#endif /* LAUNCHER_CLAUNCHERSETTINGS_H ? */

#ifndef LAUNCHER_CLAUNCHERCOMMANDLINE_H
#include "Launcher_CLauncherCommandLine.h"
#define LAUNCHER_CLAUNCHERCOMMANDLINE_H
#endif /* LAUNCHER_CLAUNCHERCOMMANDLINE_H ? */

#ifndef LAUNCHER_CLAUNCHERSELFUPDATE_H
#include "Launcher_CLauncherSelfUpdate.h"
#define LAUNCHER_CLAUNCHERSELFUPDATE_H
#endif /* LAUNCHER_CLAUNCHERSELFUPDATE_H ? */

#ifndef LAUNCHER_CLAUNCHERACTIONSINK_H
#include "Launcher_CLauncherActionSink.h"
#define LAUNCHER_CLAUNCHERACTIONSINK_H
#endif /* LAUNCHER_CLAUNCHERACTIONSINK_H ? */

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
 *  What the launcher needs of the product layer, without a window (PatcherLauncher design sections 4, 6, 7 and 9): the
 *  mounts of the VFS (the registry and the data of the launcher, the installs, the content roots of store-managed installs,
 *  the art, the repositories), the registry of the installs, the update coordinator, the product manager, the content feed, the
 *  action sink, the update of the launcher itself and the store mode. The application and the tests compose it; it holds no
 *  update logic of its own, only the wiring of gucefPRODMAN with the settings.
 *
 *  Start: Initialize() mounts and wires everything and starts nothing that waits: the last known catalogue is taken from the cache
 *  of the data directory at once (an offline start shows the last known state), then StartRefresh() asks for the catalogue and
 *  the content on pools; Pump() is called on every pulse of the owner (the manager, the content feed and the repository
 *  mounts are pumped, never blocked on).
 *
 *  Store mode (section 9): the registered store integrations are asked, with the install directory of the launcher, whether a
 *  store owns this install (CStoreIntegrationRegistry::DetectOwner()); the setting Stores.active names the store the program
 *  runs under when it is not detected (a build for a store). In store mode the launcher never updates itself (the self update
 *  says so and does not exist), the news and links of other stores are not shown, and what the store owns is never written
 *  (the engine of gucefPATCHER leaves it out).
 *
 *  For the thread of the owner's pulse.
 */
class CLauncherEngine : public CORE::CObservingNotifier
{
    public:

    /** The version of the launcher as the update of the launcher and the requirements of products see it */
    static const char* const LauncherVersion;

    /** The prefixes of the mounts of the VFS the engine makes */
    static const char* const AppMountPath;          /**< "launcher-app": the data directory (registry, catalogue cache) */
    static const char* const InstallsMountPath;     /**< "launcher-installs": the install base */
    static const char* const ContentMountPath;      /**< "launcher-content": the content roots of store-managed installs */
    static const char* const CatalogueCacheName;    /**< the file of the last known catalogue in the data directory */

    explicit CLauncherEngine( VFS::CVFS& vfs );

    virtual ~CLauncherEngine() GUCEF_VIRTUAL_OVERRIDE;

    /**
     *  Mounts and wires everything for the settings. False with the reason when the data directory cannot be used or the
     *  registry or the manager refuse; a repository that cannot be mounted is not an error (it is tried again)
     *  @param configPath       the settings file of this run, for the helper of the self update
     *  @param bootstrapPath    the plugin file of this run, for the helper of the self update
     *  @param logFile          the log file of this run
     */
    bool Initialize( const CLauncherSettings& settings, CORE::PulseGeneratorPtr pulse, const CORE::CString& configPath, const CORE::CString& bootstrapPath, const CORE::CString& logFile, CORE::CString& error );

    bool IsInitialized( void ) const;

    /**
     *  Asks for the catalogue and the content on pools and starts the update of the launcher. Never blocks. False when there is
     *  no catalogue source in the settings: the products are then those of the last known catalogue
     */
    bool StartRefresh( UInt64 nowUtcMs );

    /**
     *  The delay after the first catalogue refresh that failed and the most it grows to (doubling): a source that is down is not
     *  hammered, and the launcher takes it up again by itself when it is back. 5 seconds and 5 minutes by default
     */
    void SetRetryBackoff( UInt64 minimumMs, UInt64 maximumMs );

    /** On every pulse of the owner: the mounts, the manager, the content feed, the schedule of the catalogue and the schedule of the self update */
    void Pump( UInt64 nowMonotonicMs, UInt64 nowUtcMs );

    /** Stops the work: waits for what runs (not for a hand over to the helper of the self update), takes the objects down, unmounts */
    void Shutdown( void );

    const CLauncherSettings& GetSettings( void ) const;

    PRODMAN::CProductManager& GetManager( void );

    PRODMAN::CInstalledProducts& GetInstalled( void );

    PRODMAN::CUpdateCoordinator& GetCoordinator( void );

    /** The content update strategies of the engine: the guppack kind is in it when the settings trust a pack key */
    const PATCHER::CContentUpdateRegistry& GetContentRegistry( void ) const;

    PRODMAN::CUpdateServiceMounts& GetMounts( void );

    /** The content feed in use, empty before Initialize() */
    PRODMAN::CContentFeedPtr GetContentFeed( void ) const;

    CLauncherSelfUpdate& GetSelfUpdate( void );

    CLauncherActionSink& GetActionSink( void );

    /** The VFS folder the paths of the content pack are relative to (the art mount) */
    const CORE::CString& GetArtMountPath( void ) const;

    /** The store the program runs under: "direct" when none; and whether a store manages this install of the launcher */
    const CORE::CString& GetStoreId( void ) const;

    const CORE::CString& GetStoreName( void ) const;

    bool IsStoreManaged( void ) const;

    /** Whether the catalogue was taken from the cache of the last run (and no newer one has been accepted yet) */
    bool IsCatalogueFromCache( void ) const;

    /** Whether the latest refresh of the catalogue failed and no catalogue is accepted since */
    bool IsCatalogueRefreshFailed( void ) const;

    const CORE::CString& GetCatalogueFailureReason( void ) const;

    /** The VFS path of the file of the last known catalogue */
    CORE::CString GetCatalogueCachePath( void ) const;

    /** The pulse of the owner, for the forms that follow the manager */
    CORE::PulseGeneratorPtr GetPulseGenerator( void ) const;

    virtual const CORE::CString& GetClassTypeName( void ) const GUCEF_VIRTUAL_OVERRIDE;

    private:

    typedef CORE::CTEventHandlerFunctor< CLauncherEngine > TEventCallback;

    bool MountDirectory( const CORE::CString& nativeDirectory, const CORE::CString& archiveName, const CORE::CString& mountPath, bool writeable, CORE::CString& error );
    void DetectStoreMode( void );
    bool LoadCatalogueCache( void );
    void StoreCatalogueCache( void );
    void OnCatalogueRefreshed( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData );
    void OnCatalogueRefreshFailed( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData );

    CLauncherEngine( const CLauncherEngine& src );                  /**< not implemented */
    CLauncherEngine& operator=( const CLauncherEngine& src );       /**< not implemented */

    VFS::CVFS* m_vfs;
    CLauncherSettings m_settings;
    CORE::PulseGeneratorPtr m_pulse;
    bool m_initialized;
    PRODMAN::CInstalledProducts* m_installed;
    PATCHER::CContentUpdateRegistry m_contentRegistry;      /**< the content update strategies of the engine (the guppack kind) that the coordinator hands to its targets */
    PRODMAN::CUpdateCoordinator* m_coordinator;
    PRODMAN::CProductManager* m_manager;
    PRODMAN::CUpdateServiceMounts* m_mounts;
    CLauncherSelfUpdate* m_selfUpdate;
    CLauncherActionSink* m_sink;
    PRODMAN::CContentFeedPtr m_feed;
    PATCHER::CTrustedKeySet m_keys;
    CORE::CString::StringVector m_mountedArchives;
    CORE::CString m_artMountPath;
    CORE::CString m_storeId;
    CORE::CString m_storeName;
    bool m_storeManaged;
    bool m_fromCache;
    bool m_refreshFailed;
    CORE::CString m_failureReason;
    UInt64 m_nextSelfUpdateCheckMs;
    UInt64 m_nextCatalogueRefreshMs;
    UInt64 m_retryMinimumMs;
    UInt64 m_retryMaximumMs;
    UInt64 m_backoffMs;
    bool m_selfUpdateStarted;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace LAUNCHER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* LAUNCHER_CLAUNCHERENGINE_H ? */
