/*
 *  gucefPRODMANGUI_TestApp: GUCEF test application for the gucefPRODMANGUI module
 *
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

#ifndef GUCEF_PRODMANGUI_TESTAPP_TESTPMGUIRIG_H
#define GUCEF_PRODMANGUI_TESTAPP_TESTPMGUIRIG_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_TEST_UNIQUE_H
#include "gucef_test_unique.h"
#define GUCEF_TEST_UNIQUE_H
#endif /* GUCEF_TEST_UNIQUE_H ? */

#ifndef GUCEF_MT_CMUTEX_H
#include "gucefMT_CMutex.h"
#define GUCEF_MT_CMUTEX_H
#endif /* GUCEF_MT_CMUTEX_H ? */

#ifndef GUCEF_CORE_CIMONOTONICCLOCK_H
#include "gucefCORE_CIMonotonicClock.h"
#define GUCEF_CORE_CIMONOTONICCLOCK_H
#endif /* GUCEF_CORE_CIMONOTONICCLOCK_H ? */

#ifndef GUCEF_CORE_CPULSEGENERATOR_H
#include "gucefCORE_CPulseGenerator.h"
#define GUCEF_CORE_CPULSEGENERATOR_H
#endif /* GUCEF_CORE_CPULSEGENERATOR_H ? */

#ifndef GUCEF_PATCHER_ITRANSFERREADHOOK_H
#include "gucefPATCHER_ITransferReadHook.h"
#define GUCEF_PATCHER_ITRANSFERREADHOOK_H
#endif /* GUCEF_PATCHER_ITRANSFERREADHOOK_H ? */

#ifndef GUCEF_PRODMAN_CPRODUCTMANAGER_H
#include "gucefPRODMAN_CProductManager.h"
#define GUCEF_PRODMAN_CPRODUCTMANAGER_H
#endif /* GUCEF_PRODMAN_CPRODUCTMANAGER_H ? */

#ifndef GUCEF_PRODMAN_CDIRECTSTOREINTEGRATION_H
#include "gucefPRODMAN_CDirectStoreIntegration.h"
#define GUCEF_PRODMAN_CDIRECTSTOREINTEGRATION_H
#endif /* GUCEF_PRODMAN_CDIRECTSTOREINTEGRATION_H ? */

#ifndef GUCEF_PRODMAN_CNULLENTITLEMENTPROVIDER_H
#include "gucefPRODMAN_CNullEntitlementProvider.h"
#define GUCEF_PRODMAN_CNULLENTITLEMENTPROVIDER_H
#endif /* GUCEF_PRODMAN_CNULLENTITLEMENTPROVIDER_H ? */

#ifndef GUCEF_PRODMAN_CSTATICREPOSITORYSELECTOR_H
#include "gucefPRODMAN_CStaticRepositorySelector.h"
#define GUCEF_PRODMAN_CSTATICREPOSITORYSELECTOR_H
#endif /* GUCEF_PRODMAN_CSTATICREPOSITORYSELECTOR_H ? */

#ifndef GUCEF_PRODMAN_CNULLUPDATETELEMETRYSINK_H
#include "gucefPRODMAN_CNullUpdateTelemetrySink.h"
#define GUCEF_PRODMAN_CNULLUPDATETELEMETRYSINK_H
#endif /* GUCEF_PRODMAN_CNULLUPDATETELEMETRYSINK_H ? */

#ifndef GUCEF_PRODMAN_CSIGNEDCATALOGUEPROVIDER_H
#include "gucefPRODMAN_CSignedCatalogueProvider.h"
#define GUCEF_PRODMAN_CSIGNEDCATALOGUEPROVIDER_H
#endif /* GUCEF_PRODMAN_CSIGNEDCATALOGUEPROVIDER_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  The rig the end to end tests of the forms use: a real product manager and update coordinator over scratch directories
 *  mounted in the VFS, a release source with published releases, a running probe the test controls and helpers that pump.
 *  It follows the rig of the tests of gucefPRODMAN in what it does and holds the least of it that these tests need.
 */
namespace PmRig {

using namespace GUCEF;

/** Loads the JSON codec the engine documents are written with; false when it is not there */
bool PrepareCodecs( void );

/** A scratch directory mounted writeable in the global VFS under a unique mount path */
class CScratchDir
{
    public:

    explicit CScratchDir( const CORE::CString& name );

    ~CScratchDir();

    bool IsMounted( void ) const;

    /** The VFS path of the mount */
    const CORE::CString& GetRoot( void ) const;

    /** The file system path of a relative path, the directory itself for empty */
    CORE::CString DiskPath( const CORE::CString& relativePath = CORE::CString::Empty ) const;

    bool WriteFile( const CORE::CString& relativePath, const CORE::CString& content );

    bool FileExists( const CORE::CString& relativePath ) const;

    private:

    CScratchDir( const CScratchDir& src );
    CScratchDir& operator=( const CScratchDir& src );

    TESTFW::CScopedTestDir m_dir;
    CORE::CString m_archiveName;
    CORE::CString m_root;
    bool m_mounted;
};

/** A file of a release */
class CReleaseFile
{
    public:

    CORE::CString path;
    CORE::CString content;
    bool executable;

    CReleaseFile( void ) : path(), content(), executable( false ) {}
    CReleaseFile( const CORE::CString& p, const CORE::CString& c, bool x = false ) : path( p ), content( c ), executable( x ) {}
};
typedef GUCEF::vector< CReleaseFile > TReleaseFileVector;

/** A release of the given sequence: a script that runs and tells the sequence, a configuration, and files of the size given */
TReleaseFileVector MakeReleaseFiles( UInt64 sequence, UInt32 extraFiles = 0, UInt32 extraFileSize = 0 );

/** A release source: a plain directory in the VFS that holds one release, the newest published */
class CReleaseSourceDir
{
    public:

    explicit CReleaseSourceDir( const CORE::CString& name );

    const CORE::CString& GetPrefix( void ) const;

    /** Writes the files and the documents of a release */
    bool Publish( const CORE::CString& product, const CORE::CString& channel, UInt64 sequence, const TReleaseFileVector& files );

    private:

    CScratchDir m_dir;
};

/** Makes every read from a source take a while, so a transfer can be seen in the middle */
class CSlowReadHook : public PATCHER::ITransferReadHook
{
    public:

    explicit CSlowReadHook( UInt32 delayMs ) : PATCHER::ITransferReadHook(), m_delayMs( delayMs ) {}

    virtual bool OnSourceRead( const CORE::CString& sourcePrefix, const CORE::CString& path, UInt64 offset, UInt32 bytes ) GUCEF_VIRTUAL_OVERRIDE;

    private:

    UInt32 m_delayMs;
};

/** A running probe the test controls: a product runs when it was told so */
class CFakeRunningProbe : public PRODMAN::CIProductRunningProbe
{
    public:

    CFakeRunningProbe( void ) : PRODMAN::CIProductRunningProbe(), m_running(), m_lock() {}

    void SetRunning( const CORE::CString& productId, bool running );

    virtual bool IsRunning( const PRODMAN::CProductDefinition& product, const PRODMAN::CInstalledProduct& install ) GUCEF_VIRTUAL_OVERRIDE;

    private:

    GUCEF::map< CORE::CString, bool > m_running;
    mutable MT::CMutex m_lock;
};

/** UTC milliseconds now */
UInt64 NowUtcMs( void );

/** The monotonic clock in milliseconds */
UInt64 MonotonicMs( void );

/** The rig: see the namespace description */
class CProductRig
{
    public:

    CORE::PulseGeneratorPtr pulse;
    CScratchDir app;                    /**< the appdata mount: the registry */
    CScratchDir installs;               /**< the install base: "<mount>/<product id>" is an install */
    CScratchDir content;                /**< the content base of store-managed installs */
    CReleaseSourceDir source;           /**< the release of "mygame" */
    CReleaseSourceDir dlcSource;        /**< the release of "mygame-dlc" */
    CReleaseSourceDir otherSource;      /**< the release of "other" */
    CFakeRunningProbe running;
    PRODMAN::CStoreIntegrationRegistry stores;
    PRODMAN::CEntitlementProviderRegistry entitlements;
    PRODMAN::CContentFeedRegistry feeds;
    PRODMAN::CRepositorySelectorRegistry selectors;
    PRODMAN::CUpdateTelemetrySinkRegistry telemetry;
    PRODMAN::CProductCatalogueProviderRegistry catalogueProviders;
    PRODMAN::CInstalledProducts* installed;
    PRODMAN::CUpdateCoordinator* coordinator;
    PRODMAN::CProductManager* manager;

    explicit CProductRig( const CORE::CString& name );

    ~CProductRig();

    /** A catalogue of the products: "mygame" (that can be played), its add-on "mygame-dlc" and "other" (whose program, bad.sh, has to be in its release and cannot run: it cannot be started); every one has its release in the source of the rig */
    PRODMAN::CProductCatalogue MakeCatalogue( UInt64 sequence = 1 ) const;

    /** Initializes the manager and gives it the catalogue; false with the reason */
    bool Start( const PRODMAN::CProductCatalogue& catalogue, CORE::CString& reason );

    /** Runs the pulse and the manager once */
    void Pump( void );

    /** Pumps for a while */
    void PumpFor( UInt32 milliseconds );

    PRODMAN::CProductStatus StatusOf( const CORE::CString& productId ) const;

    /** Pumps until the product is in the state; false on the time out */
    bool PumpUntilState( const CORE::CString& productId, PRODMAN::CProductStatus::TProductState state, UInt32 timeoutMs = 30000 );

    /** Pumps until the installed sequence of the product is the given one and the product is ready; false on the time out */
    bool PumpUntilInstalled( const CORE::CString& productId, UInt64 sequence, UInt32 timeoutMs = 30000 );

    /** Takes the manager, the coordinator and the registry down; the files stay */
    void Teardown( void );

    private:

    CProductRig( const CProductRig& src );
    CProductRig& operator=( const CProductRig& src );

    CORE::CString m_registryPath;
};

} /* namespace PmRig */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_PRODMANGUI_TESTAPP_TESTPMGUIRIG_H ? */
