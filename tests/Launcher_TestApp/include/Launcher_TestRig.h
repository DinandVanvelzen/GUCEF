/*
 *  Launcher_TestApp: GUCEF test application for the Launcher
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

#ifndef GUCEF_LAUNCHER_TESTAPP_LAUNCHERRIG_H
#define GUCEF_LAUNCHER_TESTAPP_LAUNCHERRIG_H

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

#ifndef GUCEF_PATCHER_CSIGNEDDOCUMENT_H
#include "gucefPATCHER_CSignedDocument.h"
#define GUCEF_PATCHER_CSIGNEDDOCUMENT_H
#endif /* GUCEF_PATCHER_CSIGNEDDOCUMENT_H ? */

#ifndef GUCEF_PRODMAN_CISTOREINTEGRATION_H
#include "gucefPRODMAN_CIStoreIntegration.h"
#define GUCEF_PRODMAN_CISTOREINTEGRATION_H
#endif /* GUCEF_PRODMAN_CISTOREINTEGRATION_H ? */

#ifndef GUCEF_PRODMAN_CSTOREINFO_H
#include "gucefPRODMAN_CStoreInfo.h"
#define GUCEF_PRODMAN_CSTOREINFO_H
#endif /* GUCEF_PRODMAN_CSTOREINFO_H ? */

#ifndef GUCEF_PRODMAN_CSTORELAUNCHPLAN_H
#include "gucefPRODMAN_CStoreLaunchPlan.h"
#define GUCEF_PRODMAN_CSTORELAUNCHPLAN_H
#endif /* GUCEF_PRODMAN_CSTORELAUNCHPLAN_H ? */

#ifndef GUCEF_PRODMAN_CSTOREDETECTION_H
#include "gucefPRODMAN_CStoreDetection.h"
#define GUCEF_PRODMAN_CSTOREDETECTION_H
#endif /* GUCEF_PRODMAN_CSTOREDETECTION_H ? */

#ifndef LAUNCHER_CLAUNCHERSETTINGS_H
#include "Launcher_CLauncherSettings.h"
#define LAUNCHER_CLAUNCHERSETTINGS_H
#endif /* LAUNCHER_CLAUNCHERSETTINGS_H ? */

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
 *  What the tests of the launcher build on: scratch directories mounted in the VFS, release sources with published releases, a
 *  running probe and a signing key the tests control, signed documents (the catalogue and the content pack) and the settings that
 *  make a launcher over all of it. It is a copy of the pieces of the rig of the tests of gucefPRODMANGUI that these tests need: the
 *  test applications do not depend on each other.
 */
namespace LauncherRig {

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
    bool Publish( const CORE::CString& product, const CORE::CString& channel, UInt64 sequence, const TReleaseFileVector& files, const TReleaseFileVector* storeOwnedFiles = GUCEF_NULL );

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

/** Loads the plugins the launcher tests need: JSON, the signatures, compression, the image codecs, the font; false with the plugin that is not there */
bool PrepareLauncherCodecs( CORE::CString& missing );

/** A signing key of a fixed seed: signs documents and makes the key set that trusts it */
class CTestKey
{
    public:

    explicit CTestKey( UInt8 fill );

    const UInt8* GetSeed( void ) const;

    const CORE::CString& GetPublicKeyHex( void ) const;

    private:

    UInt8 m_seed[ PATCHER::CSignedDocument::PrivateKeySeedSize ];
    CORE::CString m_publicKeyHex;
};

/** Writes the document and, when a key is given, its signature file ("<path>.sig"), atomically, at a VFS path */
bool WriteSignedDocument( const CORE::CString& vfsPath, const CORE::CIDataNodeSerializable& document, PATCHER::CSignedDocument::TDocumentKind kind, const CTestKey* key );

/**
 *  A store integration of the tests: it owns an install when a marker file is in it (a VFS install root, or the native directory of the
 *  launcher itself), says which components its store owns, and plans the launch as it is told
 */
class CFakeStoreIntegration : public PRODMAN::CIStoreIntegration
{
    public:

    CORE::CString id;
    CORE::CString marker;
    CORE::CString::StringVector owned;
    UInt32 detects;

    CFakeStoreIntegration( const CORE::CString& storeId, const CORE::CString& markerFile );

    virtual const CORE::CString& GetStoreId( void ) const GUCEF_VIRTUAL_OVERRIDE;
    virtual bool Detect( const PRODMAN::CProductDefinition& product, const PRODMAN::CStoreInstallContext& install, PRODMAN::CStoreDetection& result ) GUCEF_VIRTUAL_OVERRIDE;
    virtual void GetOwnedComponents( const PRODMAN::CProductDefinition& product, CORE::CString::StringVector& components ) const GUCEF_VIRTUAL_OVERRIDE;
    virtual bool GetLaunchPlan( const PRODMAN::CProductDefinition& product, const PRODMAN::CStoreInstallContext& install, const PRODMAN::CStoreDetection& detection, PRODMAN::CStoreLaunchPlan& plan ) GUCEF_VIRTUAL_OVERRIDE;
    virtual bool GetStoreInfo( PRODMAN::CStoreInfo& info ) GUCEF_VIRTUAL_OVERRIDE;
};

/**
 *  Everything a launcher needs to run over scratch directories: the data directory and the install base the engine mounts, the art
 *  directory, the sources of the releases of the products, a signing key, the signed catalogue and the signed content pack of the art and the
 *  news, and the settings that point at all of it. The products are those of the captures (LAUNCHER::CLauncherShots::ProductNebula
 *  and the others): "nebula-run" (a program that can be started), its add-on "nebula-run-frontier" and "iron-harbor" (a program that cannot).
 */
class CLauncherEnv
{
    public:

    CScratchDir data;                   /**< the data directory of the launcher: the registry, the cache of the catalogue, the settings */
    CScratchDir installs;               /**< the install base */
    CScratchDir art;                    /**< the art directory: the content pack and its images */
    CScratchDir catalogueDir;           /**< the catalogue */
    CScratchDir instances;              /**< where the single instance lock and the command file are */
    CReleaseSourceDir source;           /**< the release of "nebula-run" */
    CReleaseSourceDir dlcSource;        /**< the release of "nebula-run-frontier" */
    CReleaseSourceDir harborSource;     /**< the release of "iron-harbor" */
    CTestKey key;
    CORE::CString storeId;              /**< the store the first product lists, empty for none: what lets a store integration claim its install */

    explicit CLauncherEnv( const CORE::CString& name );

    /** The VFS path of the signed catalogue, and of the content pack */
    CORE::CString GetCataloguePath( void ) const;
    CORE::CString GetPackPath( void ) const;

    /** The mount path the engine reads the art from: a VFS path the settings name */
    static const char* const ArtMountPath;

    /** The catalogue of the three products: with 'withHarbor' false only the first two */
    PRODMAN::CProductCatalogue MakeCatalogue( UInt64 sequence, bool withHarbor = true ) const;

    /** Signs and writes the catalogue and publishes the releases of the products (sequence 1 of each) */
    bool PublishCatalogue( UInt64 sequence, bool withHarbor = true );
    bool PublishReleases( UInt64 sequence, UInt32 extraFiles = 0, UInt32 extraFileSize = 0 );

    /** Writes the PNG art of the made up products into the art directory */
    bool WriteArt( void );

    /**
     *  Signs and writes the content pack. variant 0 is the art as the captures have it; variant 1 points the first product at the art of
     *  another product and gives it another accent colour (a refresh that changes what the window shows). 'news' tells which news items
     *  the pack has: the ones of the captures
     */
    bool PublishPack( UInt64 sequence, UInt32 variant = 0, bool news = true );

    /** Settings for a launcher on the null driver over these directories, with the catalogue and the pack above and the key trusted */
    LAUNCHER::CLauncherSettings MakeSettings( void ) const;

    /** The native path of a file of the data directory, for the files the test looks at */
    CORE::CString DataPath( const CORE::CString& relativePath ) const;
};


} /* namespace LauncherRig */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_LAUNCHER_TESTAPP_LAUNCHERRIG_H ? */
