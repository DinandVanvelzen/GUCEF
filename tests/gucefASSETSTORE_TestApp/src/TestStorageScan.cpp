/*
 *  gucefASSETSTORE_TestApp: tests of the gucefASSETSTORE module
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

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#include <stdlib.h>

#ifndef GUCEF_MT_DVMTOSWRAP_H
#include "gucefMT_dvmtoswrap.h"
#define GUCEF_MT_DVMTOSWRAP_H
#endif /* GUCEF_MT_DVMTOSWRAP_H ? */

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#ifndef GUCEF_CORE_DVCPPFILEUTILS_H
#include "dvcppfileutils.h"
#define GUCEF_CORE_DVCPPFILEUTILS_H
#endif /* GUCEF_CORE_DVCPPFILEUTILS_H ? */

#ifndef GUCEF_CORE_CJOBSCHEDULER_H
#include "gucefCORE_CJobScheduler.h"
#define GUCEF_CORE_CJOBSCHEDULER_H
#endif /* GUCEF_CORE_CJOBSCHEDULER_H ? */

#ifndef GUCEF_COMCORE_CCOMCOREGLOBAL_H
#include "gucefCOMCORE_CComCoreGlobal.h"
#define GUCEF_COMCORE_CCOMCOREGLOBAL_H
#endif /* GUCEF_COMCORE_CCOMCOREGLOBAL_H ? */

#ifndef GUCEF_AUTH_CMEMORYCREDENTIALSTORE_H
#include "gucefAUTH_CMemoryCredentialStore.h"
#define GUCEF_AUTH_CMEMORYCREDENTIALSTORE_H
#endif /* GUCEF_AUTH_CMEMORYCREDENTIALSTORE_H ? */

#ifndef GUCEF_VFS_CVFSGLOBAL_H
#include "gucefVFS_CVfsGlobal.h"
#define GUCEF_VFS_CVFSGLOBAL_H
#endif /* GUCEF_VFS_CVFSGLOBAL_H ? */

#ifndef GUCEF_VFS_CVFS_H
#include "gucefVFS_CVFS.h"
#define GUCEF_VFS_CVFS_H
#endif /* GUCEF_VFS_CVFS_H ? */

#ifndef GUCEF_ASSETSTORE_CASSETSTOREGLOBAL_H
#include "gucefASSETSTORE_CAssetStoreGlobal.h"
#define GUCEF_ASSETSTORE_CASSETSTOREGLOBAL_H
#endif /* GUCEF_ASSETSTORE_CASSETSTOREGLOBAL_H ? */

#ifndef GUCEF_ASSETSTORE_CPRIMARYASSETSTORE_H
#include "gucefASSETSTORE_CPrimaryAssetStore.h"
#define GUCEF_ASSETSTORE_CPRIMARYASSETSTORE_H
#endif /* GUCEF_ASSETSTORE_CPRIMARYASSETSTORE_H ? */

#ifndef GUCEF_ASSETSTORE_CLOCALASSETSTORESERVICE_H
#include "gucefASSETSTORE_CLocalAssetStoreService.h"
#define GUCEF_ASSETSTORE_CLOCALASSETSTORESERVICE_H
#endif /* GUCEF_ASSETSTORE_CLOCALASSETSTORESERVICE_H ? */

#ifndef GUCEF_ASSETSTORE_CASSETPIPELINEOPERATIONS_H
#include "gucefASSETSTORE_CAssetPipelineOperations.h"
#define GUCEF_ASSETSTORE_CASSETPIPELINEOPERATIONS_H
#endif /* GUCEF_ASSETSTORE_CASSETPIPELINEOPERATIONS_H ? */

#ifndef GUCEF_ASSETSTORE_CASSETREPROCESSREQUEST_H
#include "gucefASSETSTORE_CAssetReprocessRequest.h"
#define GUCEF_ASSETSTORE_CASSETREPROCESSREQUEST_H
#endif /* GUCEF_ASSETSTORE_CASSETREPROCESSREQUEST_H ? */

#ifndef GUCEF_ASSETSTORE_CPACKSTORAGELAYOUT_H
#include "gucefASSETSTORE_CPackStorageLayout.h"
#define GUCEF_ASSETSTORE_CPACKSTORAGELAYOUT_H
#endif /* GUCEF_ASSETSTORE_CPACKSTORAGELAYOUT_H ? */

#ifndef GUCEF_ASSETSTORE_CASSETINGESTJOB_H
#include "gucefASSETSTORE_CAssetIngestJob.h"
#define GUCEF_ASSETSTORE_CASSETINGESTJOB_H
#endif /* GUCEF_ASSETSTORE_CASSETINGESTJOB_H ? */

#ifndef GUCEF_ASSETSTORE_CASSETSTOREJSON_H
#include "gucefASSETSTORE_CAssetStoreJson.h"
#define GUCEF_ASSETSTORE_CASSETSTOREJSON_H
#endif /* GUCEF_ASSETSTORE_CASSETSTOREJSON_H ? */

#ifndef GUCEF_ASSETSTORE_CASSETSTORAGESCAN_H
#include "gucefASSETSTORE_CAssetStorageScan.h"
#define GUCEF_ASSETSTORE_CASSETSTORAGESCAN_H
#endif /* GUCEF_ASSETSTORE_CASSETSTORAGESCAN_H ? */

#ifndef GUCEF_ASSETSTORE_CASSETCONTENTANALYZERREGISTRY_H
#include "gucefASSETSTORE_CAssetContentAnalyzerRegistry.h"
#define GUCEF_ASSETSTORE_CASSETCONTENTANALYZERREGISTRY_H
#endif /* GUCEF_ASSETSTORE_CASSETCONTENTANALYZERREGISTRY_H ? */

#ifndef GUCEF_ASSETSTORE_CIASSETCONTENTANALYZER_H
#include "gucefASSETSTORE_CIAssetContentAnalyzer.h"
#define GUCEF_ASSETSTORE_CIASSETCONTENTANALYZER_H
#endif /* GUCEF_ASSETSTORE_CIASSETCONTENTANALYZER_H ? */

#ifndef DBPLUGIN_POSTGRESQL_CPOSTGRESQLCLIENT_H
#include "dbpluginPOSTGRESQL_CPostgreSqlClient.h"
#define DBPLUGIN_POSTGRESQL_CPOSTGRESQLCLIENT_H
#endif /* DBPLUGIN_POSTGRESQL_CPOSTGRESQLCLIENT_H ? */

#ifndef DBPLUGIN_POSTGRESQL_CPOSTGRESQLCONNECTION_H
#include "dbpluginPOSTGRESQL_CPostgreSqlConnection.h"
#define DBPLUGIN_POSTGRESQL_CPOSTGRESQLCONNECTION_H
#endif /* DBPLUGIN_POSTGRESQL_CPOSTGRESQLCONNECTION_H ? */

#ifndef DBPLUGIN_POSTGRESQL_CPOSTGRESQLSQL_H
#include "dbpluginPOSTGRESQL_CPostgreSqlSql.h"
#define DBPLUGIN_POSTGRESQL_CPOSTGRESQLSQL_H
#endif /* DBPLUGIN_POSTGRESQL_CPOSTGRESQLSQL_H ? */

#ifndef DBPLUGIN_POSTGRESQL_CPOSTGRESQLSETTINGS_H
#include "dbpluginPOSTGRESQL_CPostgreSqlSettings.h"
#define DBPLUGIN_POSTGRESQL_CPOSTGRESQLSETTINGS_H
#endif /* DBPLUGIN_POSTGRESQL_CPOSTGRESQLSETTINGS_H ? */

#ifndef GUCEF_CORE_CTASKCONSUMER_H
#include "gucefCORE_CTaskConsumer.h"
#define GUCEF_CORE_CTASKCONSUMER_H
#endif /* GUCEF_CORE_CTASKCONSUMER_H ? */

#ifndef GUCEF_CORE_CCOREGLOBAL_H
#include "gucefCORE_CCoreGlobal.h"
#define GUCEF_CORE_CCOREGLOBAL_H
#endif /* GUCEF_CORE_CCOREGLOBAL_H ? */

#ifndef GUCEF_CORE_CTASKMANAGER_H
#include "gucefCORE_CTaskManager.h"
#define GUCEF_CORE_CTASKMANAGER_H
#endif /* GUCEF_CORE_CTASKMANAGER_H ? */

#ifndef TESTASSETSTORESUPPORT_H
#include "TestAssetStoreSupport.h"
#define TESTASSETSTORESUPPORT_H
#endif /* TESTASSETSTORESUPPORT_H ? */

#ifndef TESTFAKECONVERTERHOOK_H
#include "TestFakeConverterHook.h"
#define TESTFAKECONVERTERHOOK_H
#endif /* TESTFAKECONVERTERHOOK_H ? */

#ifndef TESTASSETSTOREREMOTEWORLD_H
#include "TestAssetStoreRemoteWorld.h"
#define TESTASSETSTOREREMOTEWORLD_H
#endif /* TESTASSETSTOREREMOTEWORLD_H ? */

#include "TestStorageScan.h"

using namespace GUCEF;
using namespace GUCEF::CORE;
using namespace GUCEF::ASSETSTORE;
using namespace ASSETSTORETEST;

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

struct SScanFixture
{
    CString label;
    CString base;                               /**< VFS root of the folders of the run */
    COMCORE::CDatabaseClientSettings database;
    AUTH::ICredentialStore* credentials;

    SScanFixture( void ) : label(), base(), database(), credentials( GUCEF_NULL ) {}
};

/**
 *  An analyser of the files whose name starts with "probe": it can fail, ask a future to be cancelled while a step of a
 *  scan runs, or take its time, so a run can be stopped in the middle
 */
class CScanProbeAnalyzer : public CIAssetContentAnalyzer
{
    public:

    CScanProbeAnalyzer( void )
        : CIAssetContentAnalyzer(), m_failNext( 0 ), m_delayMs( 0 ), m_analysed( 0 ), m_hold( false ), m_cancel( GUCEF_NULL ), m_lock()
    {
    }

    void FailNext( UInt32 count ) { MT::CScopeMutex lock( m_lock ); m_failNext = count; }
    void SetDelayMs( UInt32 delay ) { MT::CScopeMutex lock( m_lock ); m_delayMs = delay; }
    void SetHold( bool hold ) { MT::CScopeMutex lock( m_lock ); m_hold = hold; }
    void SetCancel( CFutureResultSource* cancel ) { MT::CScopeMutex lock( m_lock ); m_cancel = cancel; }
    UInt32 GetAnalysedCount( void ) const { MT::CScopeMutex lock( m_lock ); return m_analysed; }

    virtual CString GetName( void ) const GUCEF_VIRTUAL_OVERRIDE { return "scanprobe"; }
    virtual CString GetVersion( void ) const GUCEF_VIRTUAL_OVERRIDE { return "1"; }

    virtual bool CanAnalyze( const CAssetRecord& asset ) const GUCEF_VIRTUAL_OVERRIDE
    {
        return 0 == asset.m_name.Lowercase().HasSubstr( "probe", true );
    }

    virtual TAssetStoreStatus Analyze( const CString& vfsPath, CAssetRecord& asset ) GUCEF_VIRTUAL_OVERRIDE
    {
        UInt32 delay = 0;
        {
            MT::CScopeMutex lock( m_lock );
            ++m_analysed;
            delay = m_delayMs;
            if ( GUCEF_NULL != m_cancel )
                m_cancel->GetFuture().RequestCancellation();
            if ( m_failNext > 0 )
            {
                --m_failNext;
                return ASSETSTORE_STATUS_IO_ERROR;
            }
        }
        if ( delay > 0 )
            MT::ThreadDelay( delay );
        for ( UInt32 waited=0; waited<20000; waited+=5 )
        {
            {
                MT::CScopeMutex lock( m_lock );
                if ( !m_hold )
                    break;
            }
            MT::ThreadDelay( 5 );
        }
        return ASSETSTORE_STATUS_OK;
    }

    private:

    UInt32 m_failNext;
    UInt32 m_delayMs;
    UInt32 m_analysed;
    bool m_hold;
    CFutureResultSource* m_cancel;
    mutable MT::CMutex m_lock;
};

/** Registers the analyser for the time of a suite */
class CScopedProbeAnalyzer
{
    public:

    CScopedProbeAnalyzer( void )
        : analyzer( GUCEF_NEW CScanProbeAnalyzer() ), pointer( analyzer )
    {
        CAssetStoreGlobal::Instance()->GetContentAnalyzerRegistry().Register( pointer );
    }

    ~CScopedProbeAnalyzer()
    {
        CAssetStoreGlobal::Instance()->GetContentAnalyzerRegistry().Unregister( analyzer->GetName() );
    }

    CScanProbeAnalyzer* analyzer;
    TAssetContentAnalyzerPtr pointer;
};

CAssetStorageLocation
MakeLocation( const CString& id, const CString& root )
{
    CAssetStorageLocation location;
    location.locationId = id;
    location.name = id;
    location.vfsRoot = root;
    return location;
}

CPrimaryAssetStoreSettings
MakeSettings( const SScanFixture& fixture, const CString& area )
{
    CPrimaryAssetStoreSettings settings;
    settings.locations.clear();
    settings.locations.push_back( MakeLocation( "main", fixture.base + "/" + area ) );
    settings.defaultLocationId = "main";
    settings.database = fixture.database;
    if ( "vfstables" == fixture.database.backendName )
        settings.database.database = fixture.database.database + "_" + area;
    else
        settings.database.backendOptions.Set( "schema", CVariant( fixture.database.backendOptions.GetValueAlways( CString( "schema" ) ).AsString() + "_" + area ) );
    settings.analysisConcurrency = 2;
    if ( GUCEF_NULL != fixture.credentials )
    {
        settings.credentialProvider = "gucefASSETSTORE.test";
        settings.credentialAccount = "catalogue";
    }
    return settings;
}

CAssetStorageScanSettings
NoSettle( void )
{
    CAssetStorageScanSettings settings;
    settings.settleSeconds = 0;
    return settings;
}

/** A primary store on a fresh location folder "<base>/<area>" with a catalogue of its own */
class CScanStore
{
    public:

    CString root;
    CString directory;
    CPrimaryAssetStore store;
    CTestConverterHook hook;
    bool opened;

    CScanStore( SScanFixture& fixture, const CString& area, bool withHook = true )
        : root( fixture.base + "/" + area ), directory(), store(), hook(), opened( false ), m_name( fixture.label + "_" + area )
    {
        directory = MountFreshDirectory( m_name, root );
        store.SetSettings( MakeSettings( fixture, area ) );
        store.SetCredentialStore( fixture.credentials );
        store.SetStorageScanSettings( NoSettle() );
        hook.SetIndexMode( CTestConverterHook::INDEX_BUILD );
        if ( withHook )
            store.SetConverterHook( &hook );
        opened = ASSETSTORE_STATUS_OK == store.Open();
    }

    ~CScanStore()
    {
        store.Close();
        UnmountDirectory( m_name );
    }

    TAssetStoreStatus Scan( CAssetStorageScanReport& report, const CFutureResultSource* cancel = GUCEF_NULL )
    {
        CAssetStorageScan scan( store, GUCEF_NULL, cancel );
        return scan.Run( report );
    }

    CString Original( const CString& path ) const { return root + "/original/" + path; }

    private:

    CString m_name;
};

bool
WriteText( const CString& path, const CString& text )
{
    VFS::CVFS& vfs = VFS::CVfsGlobal::Instance()->GetVfs();
    const Int32 slash = path.HasChar( '/', false );
    if ( slash > 0 )
    {
        const CString parent = path.SubstrToIndex( (UInt32) slash, true );
        if ( !vfs.DirExists( parent ) )
            vfs.CreateDir( parent );
    }
    return WriteVfsFile( path, text );
}

CString
ReadText( const CString& vfsPath )
{
    CDynamicBuffer content;
    if ( !ReadVfsFile( vfsPath, content ) || 0 == content.GetDataSize() )
        return CString::Empty;
    return CString( static_cast< const char* >( content.GetConstBufferPtr() ), content.GetDataSize() );
}

/** A folder "original/<packFolder>" of the location with a model and, below intermediate, the documents of an earlier life that name it as bought in a store with a licence for one engine only */
bool
WriteStorePack( const CString& root, const CString& packFolder, const CString& packId )
{
    const CString inter = root + "/intermediate/" + packFolder;
    return WriteText( root + "/original/" + packFolder + "/SM_Bought_01.fbx", "triangles=10;vertices=8" ) &&
           WriteText( inter + "/pack.assetpack.json", "{ \"id\": \"" + packId + "\", \"title\": \"Bought Pack " + packId + "\", \"store\": \"somestore\", \"licenceRecord\": \"lic-bought\" }" ) &&
           WriteText( inter + "/licence/lic-bought.licence.json",
                      "{ \"id\": \"lic-bought\", \"store\": \"somestore\", \"product\": \"Bought Pack\", \"licence\": \"Standard License\", \"ueOnly\": true, "
                      "\"notes\": \"made from the licence of the pack in the catalogue of the primary store (licence class royalty-free)\" }" );
}

CString
LastName( const CString& path )
{
    CString text = path.ReplaceChar( '\\', '/' );
    while ( !text.IsNULLOrEmpty() && '/' == text.C_String()[ text.ByteSize() - 2 ] )
        text = text.CutChars( 1, false );
    const Int32 slash = text.HasChar( '/', false );
    return slash >= 0 ? text.CutChars( (UInt32) slash + 1, true ) : text;
}

/** Copies the files below a VFS folder to another VFS folder */
bool
CopyFolder( const CString& from, const CString& to )
{
    VFS::CVFS& vfs = VFS::CVfsGlobal::Instance()->GetVfs();
    if ( !vfs.DirExists( to ) )
        vfs.CreateDir( to );
    bool ok = true;
    VFS::CVFS::TStringVector files;
    vfs.GetFileList( files, from, false, false, CString::Empty );
    for ( size_t f=0; f<files.size(); ++f )
        ok = vfs.CopyFile( from + "/" + LastName( files[ f ] ), to + "/" + LastName( files[ f ] ), true ) && ok;
    VFS::CVFS::TStringVector folders;
    vfs.GetDirList( folders, from, false, false, CString::Empty );
    for ( size_t d=0; d<folders.size(); ++d )
        ok = CopyFolder( from + "/" + LastName( folders[ d ] ), to + "/" + LastName( folders[ d ] ) ) && ok;
    return ok;
}

typedef GUCEF::map< CString, CString > TSnapshot;

/** Every folder and file below a VFS folder with the size, the modification time and the digest of the files */
void
TakeSnapshot( const CString& folder, const CString& relative, TSnapshot& snapshot )
{
    VFS::CVFS& vfs = VFS::CVfsGlobal::Instance()->GetVfs();
    VFS::CVFS::TStringVector files;
    vfs.GetFileList( files, folder, false, false, CString::Empty );
    for ( size_t f=0; f<files.size(); ++f )
    {
        const CString path = folder + "/" + LastName( files[ f ] );
        CDynamicBuffer content;
        ReadVfsFile( path, content );
        snapshot[ relative + LastName( files[ f ] ) ] = UInt64ToString( vfs.GetFileSize( path ) ) + ":" +
            UInt64ToString( vfs.GetFileModificationTime( path ).ToUnixEpochBasedTicksInMillisecs() ) + ":" + Sha256Of( content );
    }
    VFS::CVFS::TStringVector folders;
    vfs.GetDirList( folders, folder, false, false, CString::Empty );
    for ( size_t d=0; d<folders.size(); ++d )
    {
        const CString name = LastName( folders[ d ] );
        snapshot[ relative + name + "/" ] = "folder";
        TakeSnapshot( folder + "/" + name, relative + name + "/", snapshot );
    }
}

TSnapshot
Snapshot( const CString& folder )
{
    TSnapshot snapshot;
    TakeSnapshot( folder, CString::Empty, snapshot );
    return snapshot;
}

const CAssetRecord*
FindAssetByPath( const TAssetRecordVector& assets, const CString& path )
{
    for ( size_t a=0; a<assets.size(); ++a )
        if ( assets[ a ].m_originalPath == path )
            return &assets[ a ];
    return GUCEF_NULL;
}

/** The pack of the folder "<vendor>/<pack>" of the location "main"; an empty id when the catalogue has none */
CAssetPackRecord
PackOfFolder( CPrimaryAssetStore& store, const CString& packFolder )
{
    CDataTableQuery query;
    query.WhereEquals( "root_path", CVariant( CPackStorageLayout::MakeRootPath( packFolder ) ) );
    CAssetCatalogue::TRowVector rows;
    CAssetPackRecord pack;
    if ( ASSETSTORE_STATUS_OK == store.GetCatalogue().Select( "packs", query, rows ) && 1 == rows.size() )
        store.GetPack( CAssetCatalogue::GetText( rows[ 0 ], "pack_id" ), pack );
    return pack;
}

CAssetPackRecord
PackOfId( CPrimaryAssetStore& store, const CString& packId )
{
    CAssetPackRecord pack;
    store.GetPack( packId, pack );
    return pack;
}

UInt64
CountRows( CPrimaryAssetStore& store, const CString& table )
{
    CAssetCatalogue::TRowVector rows;
    store.GetCatalogue().SelectAll( table, rows );
    return rows.size();
}

/** A pack folder with two models, a note and a texture, and a file that is directly in the vendor folder */
void
MakeCratePack( const CString& original )
{
    WriteText( original + "/VendorA/PackOne/Meshes/probe_Crate_01.fbx", "triangles=1200;vertices=900" );
    WriteText( original + "/VendorA/PackOne/Meshes/SM_Barrel_01.fbx", "triangles=400;vertices=300" );
    WriteText( original + "/VendorA/PackOne/readme.txt", "made by the owner" );
    CDynamicBuffer png;
    MakePng( 32, 32, false, png );
    VFS::CVFS& vfs = VFS::CVfsGlobal::Instance()->GetVfs();
    vfs.CreateDir( original + "/VendorA/PackOne/Textures" );
    WriteVfsFile( original + "/VendorA/PackOne/Textures/T_Crate_D.png", png );
}

bool
MakeZip( const CString& fileSystemPath, const CString& first, const CString& second )
{
    CString::StringVector names;
    GUCEF::vector< CDynamicBuffer > contents;
    const CString members[] = { first, second };
    for ( UInt32 m=0; m<2; ++m )
    {
        if ( members[ m ].IsNULLOrEmpty() )
            continue;
        names.push_back( members[ m ] );
        CDynamicBuffer content;
        const CString text = "content of " + members[ m ];
        content.Append( text.C_String(), text.Length() );
        contents.push_back( content );
    }
    return WriteZipFile( fileSystemPath, names, contents );
}

/*-------------------------------------------------------------------------*/

void
RunAreaTests( SScanFixture& fixture )
{
    VFS::CVFS& vfs = VFS::CVfsGlobal::Instance()->GetVfs();

    GUCEF_TESTFW_TESTCASE( ( fixture.label + ": missing folders: a location makes its area folders when it opens and when it is scanned; with all of them gone a scan reports nothing and makes them again" ).C_String() )
        try
        {
            CScanStore s( fixture, "areas" );
            ASSERT_TRUE( s.opened );
            static const char* const areas[] = { "original", "intermediate", "gucef-ogre3d", "staging", "generations" };
            for ( UInt32 a=0; a<5; ++a )
            {
                ASSERT_TRUE( vfs.DirExists( s.root + "/" + areas[ a ] ) );
                vfs.DeleteDir( s.root + "/" + areas[ a ], true );
                ASSERT_TRUE( !vfs.DirExists( s.root + "/" + areas[ a ] ) );
            }
            // readers take an absent folder as empty
            CString::StringVector pending;
            s.store.GetPendingIngests( pending );
            ASSERT_TRUE( pending.empty() );
            CAssetPackIndexReport reindexed;
            ASSERT_TRUE( ASSETSTORE_STATUS_OK == s.store.ReindexFromStorage( false, CAssetPackIndexOptions(), reindexed ) );
            CAssetStorageScanReport report;
            ASSERT_TRUE( ASSETSTORE_STATUS_OK == s.Scan( report ) );
            ASSERT_TRUE( 1 == report.locations && 0 == report.offline && 0 == report.packs && 0 == report.missing && 0 == report.failed && report.entries.empty() );
            for ( UInt32 a=0; a<5; ++a )
                ASSERT_TRUE( vfs.DirExists( s.root + "/" + areas[ a ] ) );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END;

    GUCEF_TESTFW_TESTCASE( ( fixture.label + ": a location whose root cannot be reached is offline: nothing is made there and no pack of it is reported missing; an absent original area makes its packs missing" ).C_String() )
        try
        {
            CScanStore s( fixture, "offline" );
            ASSERT_TRUE( s.opened );
            MakeCratePack( s.root + "/original" );
            CAssetStorageScanReport report;
            ASSERT_TRUE( ASSETSTORE_STATUS_OK == s.Scan( report ) && 1 == report.adopted );
            const CString packId = PackOfFolder( s.store, "VendorA/PackOne" ).m_packId;
            ASSERT_TRUE( !packId.IsNULLOrEmpty() );
            ASSERT_TRUE( ASSETSTORE_STATUS_OK == s.store.RelocateLocation( "main", s.root + "/nowhere", CString::Empty ) );
            ASSERT_TRUE( ASSETSTORE_STATUS_OK == s.Scan( report ) );
            CAssetPackRecord pack;
            ASSERT_TRUE( 1 == report.offline && 0 == report.locations && 0 == report.missing && 0 == report.packs );
            ASSERT_TRUE( !vfs.DirExists( s.root + "/nowhere" ) );
            ASSERT_TRUE( ASSETSTORE_STATUS_OK == s.store.GetPack( packId, pack ) && ASSETPACK_STATE_CONVERSION_PENDING == pack.m_state );
            ASSERT_TRUE( ASSETSTORE_STATUS_OK == s.store.RelocateLocation( "main", s.root, CString::Empty ) );
            vfs.DeleteDir( s.root + "/original", true );
            ASSERT_TRUE( ASSETSTORE_STATUS_OK == s.Scan( report ) && 1 == report.missing && 0 == report.failed );
            ASSERT_TRUE( ASSETSTORE_STATUS_OK == s.store.GetPack( packId, pack ) && ASSETPACK_STATE_MISSING == pack.m_state );
            ASSERT_TRUE( vfs.DirExists( s.root + "/original" ) );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END;
}

/*-------------------------------------------------------------------------*/

void
RunAdoptionTests( SScanFixture& fixture, CScanProbeAnalyzer& probe )
{
    VFS::CVFS& vfs = VFS::CVfsGlobal::Instance()->GetVfs();
    const bool zips = LoadZipPlugin();
    CScanStore s( fixture, "adopt" );
    GUCEF_TESTFW_TESTCASE( ( fixture.label + ": the store of the adoption cases opens and the zip plugin loads" ).C_String() )
        ASSERT_TRUE( s.opened && zips );
    GUCEF_TESTFW_TESTCASE_END;
    if ( !s.opened || !zips )
        return;
    const CString original = s.root + "/original";
    MakeCratePack( original );
    vfs.CreateDir( original + "/VendorA/PackOne/Species" );
    MakeZip( s.directory + "/original/VendorA/PackOne/Species/Creatures.zip", "SM_Alien_01.fbx", "SM_Beast_01.fbx" );
    WriteText( original + "/VendorA/loose.fbx", "triangles=10;vertices=8" );
    const TSnapshot before = Snapshot( original );
    CString packId;

    GUCEF_TESTFW_TESTCASE( ( fixture.label + ": adopt in place: a folder original/<vendor>/<pack> is registered where it is, with its files, the members of its zip, digests, metadata and index; nothing below original changes; a file in the vendor folder is named with the reason" ).C_String() )
        try
        {
            CAssetStorageScanReport report;
            ASSERT_TRUE( ASSETSTORE_STATUS_OK == s.Scan( report ) );
            ASSERT_TRUE( 1 == report.adopted && 1 == report.packs && 0 == report.failed && 1 == report.notPacks && report.filesHashed >= 5 );
            ASSERT_TRUE( GUCEF_NULL != report.Find( "VendorA/loose.fbx", CAssetStorageScanEntry::ActionNotAPack ) );
            ASSERT_TRUE( before == Snapshot( original ) );
            const CAssetPackRecord pack = PackOfFolder( s.store, "VendorA/PackOne" );
            packId = pack.m_packId;
            ASSERT_TRUE( !packId.IsNULLOrEmpty() && "layout2:VendorA/PackOne" == pack.m_rootPath && "main" == pack.m_locationId );
            ASSERT_TRUE( "disk" == pack.m_sourceId && "PackOne" == pack.m_title && "VendorA" == pack.m_seller );
            ASSERT_TRUE( ASSETKEEP_BOTH == pack.m_keep && ASSETPACK_STATE_CONVERSION_PENDING == pack.m_state );
            ASSERT_TRUE( "owned" == pack.m_licence.m_licenceClass && pack.m_licence.m_restrictions.empty() );
            TAssetRecordVector assets;
            ASSERT_TRUE( ASSETSTORE_STATUS_OK == s.store.GetAssets( packId, assets ) && 7 == assets.size() );
            const CAssetRecord* crate = FindAssetByPath( assets, "original/Meshes/probe_Crate_01.fbx" );
            const CAssetRecord* alien = FindAssetByPath( assets, "original/Species/Creatures.zip/SM_Alien_01.fbx" );
            ASSERT_TRUE( GUCEF_NULL != crate && GUCEF_NULL != alien );
            if ( GUCEF_NULL != crate )
            {
                CDynamicBuffer content;
                ASSERT_TRUE( ReadVfsFile( s.Original( "VendorA/PackOne/Meshes/probe_Crate_01.fbx" ), content ) && Sha256Of( content ) == crate->m_digest && 1 == crate->m_files.size() );
                CString vfsPath;
                CString message;
                ASSERT_TRUE( ASSETSTORE_STATUS_OK == s.store.GetAssetVfsPath( crate->m_assetId, vfsPath, message ) && vfs.FileExists( vfsPath ) );
            }
            CAssetPackRecord found;
            CString assetPath;
            ASSERT_TRUE( ASSETSTORE_STATUS_OK == s.store.FindPackOfVfsPath( s.Original( "VendorA/PackOne/readme.txt" ), found, assetPath ) && found.m_packId == packId && "readme.txt" == assetPath );
            CAssetPackIndexInfo info;
            ASSERT_TRUE( ASSETSTORE_STATUS_OK == s.store.GetPackIndexInfo( packId, false, info ) && !info.documentPath.IsNULLOrEmpty() );
            CAssetSearchQuery query;
            query.m_text = "crate";
            CAssetSearchResultPage page;
            ASSERT_TRUE( ASSETSTORE_STATUS_OK == s.store.Search( query, page ) && !page.m_hits.empty() );
            CString::StringVector pending;
            s.store.GetPendingIngests( pending );
            ASSERT_TRUE( pending.empty() );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END;
    if ( packId.IsNULLOrEmpty() )
        return;

    GUCEF_TESTFW_TESTCASE( ( fixture.label + ": a second run reads no content: nothing is hashed, analysed, adopted or updated" ).C_String() )
        try
        {
            const UInt32 analysed = probe.GetAnalysedCount();
            CAssetStorageScanReport report;
            ASSERT_TRUE( ASSETSTORE_STATUS_OK == s.Scan( report ) );
            ASSERT_TRUE( 0 == report.filesHashed && 0 == report.adopted && 0 == report.updated && 1 == report.unchanged && 0 == report.failed );
            ASSERT_TRUE( analysed == probe.GetAnalysedCount() );
            ASSERT_TRUE( before == Snapshot( original ) );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END;

    GUCEF_TESTFW_CLASSIFIED_TESTCASE( ( fixture.label + ": added, changed and removed files are found, only the new and changed ones are read; a removed file is marked missing and recovers; a touched file changes nothing; the members of a changed zip follow" ).C_String(), ASSETSTORETEST::VfsTablesTraits( fixture.label ) )
        try
        {
            TAssetRecordVector assets;
            ASSERT_TRUE( ASSETSTORE_STATUS_OK == s.store.GetAssets( packId, assets ) );
            const CAssetRecord* crate = FindAssetByPath( assets, "original/Meshes/probe_Crate_01.fbx" );
            ASSERT_TRUE( GUCEF_NULL != crate );
            const CString crateId = GUCEF_NULL != crate ? crate->m_assetId : CString::Empty;
            const CString readme = ReadText( s.Original( "VendorA/PackOne/readme.txt" ) );
            WriteText( s.Original( "VendorA/PackOne/Meshes/SM_Ladder_01.fbx" ), "triangles=90;vertices=60" );
            WriteText( s.Original( "VendorA/PackOne/Meshes/probe_Crate_01.fbx" ), "triangles=5000;vertices=4000;rigged=0" );
            ASSERT_TRUE( vfs.DeleteFile( s.Original( "VendorA/PackOne/readme.txt" ), true ) );
            const UInt32 indexCalls = s.hook.GetIndexCallCount();
            CAssetStorageScanReport report;
            ASSERT_TRUE( ASSETSTORE_STATUS_OK == s.Scan( report ) );
            ASSERT_TRUE( 1 == report.updated && 1 == report.filesAdded && 1 == report.filesChanged && 1 == report.filesMissing && 2 == report.filesHashed && 0 == report.failed );
            ASSERT_TRUE( s.hook.GetIndexCallCount() > indexCalls );
            ASSERT_TRUE( ASSETSTORE_STATUS_OK == s.store.GetAssets( packId, assets ) && 8 == assets.size() );
            crate = FindAssetByPath( assets, "original/Meshes/probe_Crate_01.fbx" );
            const CAssetRecord* ladder = FindAssetByPath( assets, "original/Meshes/SM_Ladder_01.fbx" );
            const CAssetRecord* note = FindAssetByPath( assets, "original/readme.txt" );
            ASSERT_TRUE( GUCEF_NULL != crate && GUCEF_NULL != ladder && GUCEF_NULL != note );
            if ( GUCEF_NULL != crate && GUCEF_NULL != ladder && GUCEF_NULL != note )
            {
                CDynamicBuffer content;
                ASSERT_TRUE( crate->m_assetId == crateId && ReadVfsFile( s.Original( "VendorA/PackOne/Meshes/probe_Crate_01.fbx" ), content ) && Sha256Of( content ) == crate->m_digest );
                ASSERT_TRUE( 1 == crate->m_files.size() && Sha256Of( content ) == crate->m_files[ 0 ].digest );
                ASSERT_TRUE( 1 == note->m_files.size() && "missing" == note->m_files[ 0 ].role );
                ASSERT_TRUE( 1 == ladder->m_files.size() && "main" == ladder->m_files[ 0 ].role );
            }
            CAssetPackRecord pack;
            ASSERT_TRUE( ASSETSTORE_STATUS_OK == s.store.GetPack( packId, pack ) && pack.m_stateReason.HasSubstr( "missing" ) >= 0 && 8 == pack.m_assetCount );
            CAssetSearchQuery query;
            query.m_text = "ladder";
            CAssetSearchResultPage page;
            ASSERT_TRUE( ASSETSTORE_STATUS_OK == s.store.Search( query, page ) && !page.m_hits.empty() );

            // the file returns, and a file is written again with the same content: read, nothing changes
            MT::ThreadDelay( 1100 );
            WriteText( s.Original( "VendorA/PackOne/readme.txt" ), readme );
            WriteText( s.Original( "VendorA/PackOne/Meshes/SM_Ladder_01.fbx" ), "triangles=90;vertices=60" );
            ASSERT_TRUE( ASSETSTORE_STATUS_OK == s.Scan( report ) );
            ASSERT_TRUE( 1 == report.updated && 1 == report.filesReturned && 0 == report.filesChanged && 0 == report.filesAdded && 2 == report.filesHashed );
            ASSERT_TRUE( ASSETSTORE_STATUS_OK == s.store.GetAssets( packId, assets ) );
            note = FindAssetByPath( assets, "original/readme.txt" );
            ASSERT_TRUE( GUCEF_NULL != note && "main" == note->m_files[ 0 ].role );
            ASSERT_TRUE( ASSETSTORE_STATUS_OK == s.store.GetPack( packId, pack ) && pack.m_stateReason.IsNULLOrEmpty() );

            // another zip in its place: the member that is new is taken in, the one that is gone is missing
            MakeZip( s.directory + "/original/VendorA/PackOne/Species/Creatures.zip", "SM_Alien_01.fbx", "SM_Newcomer_01.fbx" );
            MT::ThreadDelay( 1100 );
            MakeZip( s.directory + "/original/VendorA/PackOne/Species/Creatures.zip", "SM_Alien_01.fbx", "SM_Newcomer_01.fbx" );
            ASSERT_TRUE( ASSETSTORE_STATUS_OK == s.Scan( report ) );
            ASSERT_TRUE( 1 == report.updated && 1 == report.filesAdded && 1 == report.filesMissing );
            ASSERT_TRUE( ASSETSTORE_STATUS_OK == s.store.GetAssets( packId, assets ) );
            const CAssetRecord* newcomer = FindAssetByPath( assets, "original/Species/Creatures.zip/SM_Newcomer_01.fbx" );
            const CAssetRecord* beast = FindAssetByPath( assets, "original/Species/Creatures.zip/SM_Beast_01.fbx" );
            const CAssetRecord* alien = FindAssetByPath( assets, "original/Species/Creatures.zip/SM_Alien_01.fbx" );
            ASSERT_TRUE( GUCEF_NULL != newcomer && GUCEF_NULL != beast && "missing" == beast->m_files[ 0 ].role && GUCEF_NULL != alien && "main" == alien->m_files[ 0 ].role );
            ASSERT_TRUE( ASSETSTORE_STATUS_OK == s.Scan( report ) && 0 == report.filesHashed && 1 == report.unchanged );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END;

    GUCEF_TESTFW_TESTCASE( ( fixture.label + ": a pack whose folder is gone is marked missing and kept; it recovers with its state when the folder returns" ).C_String() )
        try
        {
            TAssetRecordVector assets;
            ASSERT_TRUE( ASSETSTORE_STATUS_OK == s.store.GetAssets( packId, assets ) && !assets.empty() );
            const size_t assetCount = assets.size();
            vfs.CreateDir( s.root + "/away" );
            ASSERT_TRUE( vfs.MoveDir( s.Original( "VendorA/PackOne" ), s.root + "/away/PackOne" ) );
            CAssetStorageScanReport report;
            ASSERT_TRUE( ASSETSTORE_STATUS_OK == s.Scan( report ) && 1 == report.missing && 0 == report.adopted );
            CAssetPackRecord pack;
            ASSERT_TRUE( ASSETSTORE_STATUS_OK == s.store.GetPack( packId, pack ) && ASSETPACK_STATE_MISSING == pack.m_state && !pack.m_stateReason.IsNULLOrEmpty() );
            ASSERT_TRUE( ASSETSTORE_STATUS_OK == s.store.GetAssets( packId, assets ) && assetCount == assets.size() );
            ASSERT_TRUE( ASSETSTORE_STATUS_OK == s.Scan( report ) && 0 == report.missing && 1 == report.unchanged );
            ASSERT_TRUE( vfs.MoveDir( s.root + "/away/PackOne", s.Original( "VendorA/PackOne" ) ) );
            ASSERT_TRUE( ASSETSTORE_STATUS_OK == s.Scan( report ) && 1 == report.recovered && 0 == report.adopted && 0 == report.filesAdded );
            ASSERT_TRUE( ASSETSTORE_STATUS_OK == s.store.GetPack( packId, pack ) && ASSETPACK_STATE_CONVERSION_PENDING == pack.m_state && pack.m_stateReason.IsNULLOrEmpty() );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END;

    GUCEF_TESTFW_TESTCASE( ( fixture.label + ": a folder with the files of another pack is registered and reported as a duplicate, nothing is removed" ).C_String() )
        try
        {
            vfs.CreateDir( original + "/VendorB" );
            ASSERT_TRUE( CopyFolder( s.Original( "VendorA/PackOne" ), s.Original( "VendorB/Copy" ) ) );
            const TSnapshot all = Snapshot( original );
            CAssetStorageScanReport report;
            ASSERT_TRUE( ASSETSTORE_STATUS_OK == s.Scan( report ) );
            ASSERT_TRUE( 1 == report.adopted && 1 == report.duplicates );
            const CAssetStorageScanEntry* entry = report.Find( "VendorB/Copy", CAssetStorageScanEntry::ActionAdopted );
            ASSERT_TRUE( GUCEF_NULL != entry && entry->duplicateOfPackId == packId );
            const CAssetPackRecord copy = PackOfFolder( s.store, "VendorB/Copy" );
            ASSERT_TRUE( !copy.m_packId.IsNULLOrEmpty() && copy.m_packId != packId && ASSETPACK_STATE_CONVERSION_PENDING == copy.m_state );
            CAssetPackRecord first;
            ASSERT_TRUE( ASSETSTORE_STATUS_OK == s.store.GetPack( packId, first ) );
            ASSERT_TRUE( all == Snapshot( original ) );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END;

    GUCEF_TESTFW_TESTCASE( ( fixture.label + ": a step of an adoption that fails or is cancelled takes only the rows away: nothing below original changes, nothing is staged, and the next run adopts the folder" ).C_String() )
        try
        {
            WriteText( s.Original( "VendorC/Failing/probe_Thing.fbx" ), "triangles=7;vertices=6" );
            WriteText( s.Original( "VendorC/Failing/other.txt" ), "x" );
            const TSnapshot all = Snapshot( original );
            const UInt64 packRows = CountRows( s.store, "packs" );
            const UInt64 assetRows = CountRows( s.store, "assets" );
            probe.FailNext( 1 );
            CAssetStorageScanReport report;
            ASSERT_TRUE( ASSETSTORE_STATUS_OK == s.Scan( report ) );
            ASSERT_TRUE( 1 == report.failed && 0 == report.adopted && GUCEF_NULL != report.Find( "VendorC/Failing", CAssetStorageScanEntry::ActionFailed ) );
            ASSERT_TRUE( all == Snapshot( original ) );
            ASSERT_TRUE( packRows == CountRows( s.store, "packs" ) && assetRows == CountRows( s.store, "assets" ) );
            ASSERT_TRUE( Snapshot( s.root + "/staging" ).empty() );

            CFutureResultSource cancel( TASKSTATUS_RUNNING );
            probe.SetCancel( &cancel );
            const TAssetStoreStatus cancelled = s.Scan( report, &cancel );
            probe.SetCancel( GUCEF_NULL );
            ASSERT_TRUE( ASSETSTORE_STATUS_CANCELLED == cancelled && 0 == report.adopted && 0 == report.failed );
            ASSERT_TRUE( all == Snapshot( original ) && packRows == CountRows( s.store, "packs" ) && assetRows == CountRows( s.store, "assets" ) );

            ASSERT_TRUE( ASSETSTORE_STATUS_OK == s.Scan( report ) && 1 == report.adopted && 0 == report.failed );
            ASSERT_TRUE( all == Snapshot( original ) );

            // a change of a known pack that fails is taken up again by the next run
            const CString failingId = PackOfFolder( s.store, "VendorC/Failing" ).m_packId;
            TAssetRecordVector assets;
            ASSERT_TRUE( ASSETSTORE_STATUS_OK == s.store.GetAssets( failingId, assets ) );
            const CAssetRecord* thing = FindAssetByPath( assets, "original/probe_Thing.fbx" );
            const CString oldDigest = GUCEF_NULL != thing ? thing->m_digest : CString::Empty;
            WriteText( s.Original( "VendorC/Failing/probe_Thing.fbx" ), "triangles=70;vertices=60;rigged=1" );
            probe.FailNext( 1 );
            ASSERT_TRUE( ASSETSTORE_STATUS_OK == s.Scan( report ) && 1 == report.failed && 0 == report.updated );
            ASSERT_TRUE( ASSETSTORE_STATUS_OK == s.store.GetAssets( failingId, assets ) );
            thing = FindAssetByPath( assets, "original/probe_Thing.fbx" );
            ASSERT_TRUE( GUCEF_NULL != thing && thing->m_digest == oldDigest );
            ASSERT_TRUE( ASSETSTORE_STATUS_OK == s.Scan( report ) && 1 == report.updated && 1 == report.filesChanged );
            ASSERT_TRUE( ASSETSTORE_STATUS_OK == s.store.GetAssets( failingId, assets ) );
            thing = FindAssetByPath( assets, "original/probe_Thing.fbx" );
            ASSERT_TRUE( GUCEF_NULL != thing && thing->m_digest != oldDigest );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END;

    GUCEF_TESTFW_TESTCASE( ( fixture.label + ": rows that an interrupted registration left are made again for the same pack" ).C_String() )
        try
        {
            CDataTableQuery query;
            query.WhereEquals( "pack_id", CVariant( packId ) );
            CAssetCatalogue::TRowVector rows;
            ASSERT_TRUE( ASSETSTORE_STATUS_OK == s.store.GetCatalogue().Select( "packs", query, rows ) && 1 == rows.size() );
            // what a process that ends while an adoption writes its rows leaves without transactions: repaired at the next open
            rows[ 0 ][ "state" ] = CVariant( CString( "indexing" ) );
            ASSERT_TRUE( ASSETSTORE_STATUS_OK == s.store.GetCatalogue().Write( "packs", rows ) );
            CAssetCatalogue::TRowVector scans;
            ASSERT_TRUE( ASSETSTORE_STATUS_OK == s.store.GetCatalogue().Select( "pack_scans", query, scans ) && 1 == scans.size() );
            scans[ 0 ][ "adopting" ] = CVariant( true );
            ASSERT_TRUE( ASSETSTORE_STATUS_OK == s.store.GetCatalogue().Write( "pack_scans", scans ) );
            s.store.Close();
            ASSERT_TRUE( ASSETSTORE_STATUS_OK == s.store.Open() );
            ASSERT_TRUE( ASSETPACK_STATE_FAILED == PackOfFolder( s.store, "VendorA/PackOne" ).m_state );
            CAssetStorageScanReport report;
            ASSERT_TRUE( ASSETSTORE_STATUS_OK == s.Scan( report ) && 1 == report.adopted );
            ASSERT_TRUE( PackOfFolder( s.store, "VendorA/PackOne" ).m_packId == packId && ASSETPACK_STATE_CONVERSION_PENDING == PackOfFolder( s.store, "VendorA/PackOne" ).m_state );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END;
}

/*-------------------------------------------------------------------------*/

void
RunSettleTests( SScanFixture& fixture )
{
    GUCEF_TESTFW_CLASSIFIED_TESTCASE( ( fixture.label + ": a pack with a file that changed within the settle time is left for the next run, new packs and known ones; the default is 60 seconds" ).C_String(), ASSETSTORETEST::VfsTablesTraits( fixture.label ) )
        try
        {
            ASSERT_TRUE( 60 == CAssetStorageScanSettings().settleSeconds );
            CScanStore s( fixture, "settle" );
            ASSERT_TRUE( s.opened );
            CAssetStorageScanSettings settle;
            settle.settleSeconds = 3;
            s.store.SetStorageScanSettings( settle );
            WriteText( s.Original( "V/Fresh/a.txt" ), "a" );
            CAssetStorageScanReport report;
            ASSERT_TRUE( ASSETSTORE_STATUS_OK == s.Scan( report ) && 1 == report.settling && 0 == report.adopted && 0 == report.filesHashed );
            ASSERT_TRUE( GUCEF_NULL != report.Find( "V/Fresh", CAssetStorageScanEntry::ActionSettling ) );
            MT::ThreadDelay( 4100 );
            ASSERT_TRUE( ASSETSTORE_STATUS_OK == s.Scan( report ) && 0 == report.settling && 1 == report.adopted );
            // a file that is being copied (a part file) holds the known pack as well
            WriteText( s.Original( "V/Fresh/b.txt" ), "b" );
            ASSERT_TRUE( ASSETSTORE_STATUS_OK == s.Scan( report ) && 1 == report.settling && 0 == report.updated );
            MT::ThreadDelay( 4100 );
            WriteText( s.Original( "V/Fresh/c.bin.part" ), "c" );
            ASSERT_TRUE( ASSETSTORE_STATUS_OK == s.Scan( report ) && 1 == report.settling && 0 == report.updated );
            MT::ThreadDelay( 4100 );
            ASSERT_TRUE( ASSETSTORE_STATUS_OK == s.Scan( report ) && 0 == report.settling && 1 == report.updated && 1 == report.filesAdded );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END;
}

/*-------------------------------------------------------------------------*/

void
RunDocumentTests( SScanFixture& fixture )
{
    GUCEF_TESTFW_TESTCASE( ( fixture.label + ": the documents that an earlier life of a pack left in its intermediate folder are taken over: its id, store and licence, which a licence file with the content does not replace" ).C_String() )
        try
        {
            CScanStore s( fixture, "documents" );
            ASSERT_TRUE( s.opened );
            WriteText( s.Original( "somestore.example/Old Pack/SM_Old_01.fbx" ), "triangles=10;vertices=8" );
            WriteText( s.Original( "somestore.example/Old Pack/licence.json" ), "{ \"name\": \"CC0\", \"class\": \"public-domain\" }" );
            const CString inter = s.root + "/intermediate/somestore.example/Old Pack";
            VFS::CVFS& vfs = VFS::CVfsGlobal::Instance()->GetVfs();
            vfs.CreateDir( s.root + "/intermediate/somestore.example" );
            vfs.CreateDir( inter );
            vfs.CreateDir( inter + "/licence" );
            ASSERT_TRUE( WriteText( inter + "/pack.assetpack.json", "{ \"id\": \"pkearlier0001\", \"title\": \"The Old Pack\", \"store\": \"somestore\", \"licenceRecord\": \"lic-earlier\" }" ) );
            ASSERT_TRUE( WriteText( inter + "/licence/lic-earlier.licence.json",
                                    "{ \"id\": \"lic-earlier\", \"store\": \"somestore\", \"product\": \"The Old Pack\", \"licence\": \"Standard License\", \"ueOnly\": true, "
                                    "\"restrictions\": [ \"noMachineLearning\" ], \"notes\": \"made from the licence of the pack in the catalogue of the primary store (licence class royalty-free)\" }" ) );
            CAssetStorageScanReport report;
            ASSERT_TRUE( ASSETSTORE_STATUS_OK == s.Scan( report ) && 1 == report.adopted );
            const CAssetPackRecord pack = PackOfFolder( s.store, "somestore.example/Old Pack" );
            ASSERT_TRUE( "pkearlier0001" == pack.m_packId && "somestore" == pack.m_sourceId && "The Old Pack" == pack.m_title );
            ASSERT_TRUE( "royalty-free" == pack.m_licence.m_licenceClass && "Standard License" == pack.m_licence.m_name );
            ASSERT_TRUE( pack.m_licence.HasRestriction( "ueOnly" ) && pack.m_licence.HasRestriction( "noMachineLearning" ) && pack.m_licence.HasRestriction( "noRedistribution" ) );
            ASSERT_TRUE( ASSETSTORE_STATUS_OK == s.Scan( report ) && 0 == report.licenceChanges && "royalty-free" == PackOfFolder( s.store, "somestore.example/Old Pack" ).m_licence.m_licenceClass );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END;
}

/*-------------------------------------------------------------------------*/

/** A folder of a pack of an online store whose catalogue row, to be adopted, records a noncommercial licence of this name */
bool
WriteNonCommercialPack( const CString& root, const CString& packFolder, const CString& packId, const CString& licenceName, const CString& restrictions )
{
    const CString inter = root + "/intermediate/" + packFolder;
    return WriteText( root + "/original/" + packFolder + "/SM_" + packId + ".fbx", "triangles=10;vertices=8;id=" + packId ) &&
           WriteText( inter + "/pack.assetpack.json", "{ \"id\": \"" + packId + "\", \"title\": \"Bought Pack " + packId + "\", \"store\": \"somestore\", \"licenceRecord\": \"lic-" + packId + "\" }" ) &&
           WriteText( inter + "/licence/lic-" + packId + ".licence.json",
                      "{ \"id\": \"lic-" + packId + "\", \"store\": \"somestore\", \"product\": \"Bought Pack\", \"licence\": \"" + licenceName + "\", "
                      "\"restrictions\": [ " + restrictions + " ], \"notes\": \"made from the licence of the pack in the catalogue of the primary store (licence class noncommercial)\" }" );
}

/*-------------------------------------------------------------------------*/

void
RunAcquisitionTests( SScanFixture& fixture )
{
    VFS::CVFS& vfs = VFS::CVfsGlobal::Instance()->GetVfs();

    GUCEF_TESTFW_TESTCASE( ( fixture.label + ": a recorded noncommercial licence of content of an online store is judged again by the rules as they are; what they say still, and content placed by hand, stay" ).C_String() )
        try
        {
            CScanStore s( fixture, "acquisition" );
            ASSERT_TRUE( s.opened );
            ASSERT_TRUE( WriteNonCommercialPack( s.root, "somestore.example/Stale", "pkstale00001", "Standard License", "\"noCommercialUse\", \"noMachineLearning\"" ) );
            ASSERT_TRUE( WriteNonCommercialPack( s.root, "somestore.example/Free", "pkfree000001", "CC BY-NC 4.0", "\"noCommercialUse\"" ) );
            ASSERT_TRUE( WriteText( s.Original( "V/ByHand/SM_Hand_01.fbx" ), "triangles=1;vertices=3" ) );
            ASSERT_TRUE( WriteText( s.Original( "V/ByHand/licence.json" ), "{ \"name\": \"CC BY-NC 4.0\" }" ) );
            CAssetStorageScanReport report;
            ASSERT_TRUE( ASSETSTORE_STATUS_OK == s.Scan( report ) && 3 == report.adopted );
            ASSERT_TRUE( "noncommercial" == PackOfFolder( s.store, "somestore.example/Stale" ).m_licence.m_licenceClass );

            ASSERT_TRUE( ASSETSTORE_STATUS_OK == s.Scan( report ) && 1 == report.licenceChanges );
            const CAssetPackRecord stale = PackOfFolder( s.store, "somestore.example/Stale" );
            ASSERT_TRUE( "royalty-free" == stale.m_licence.m_licenceClass && "Standard License" == stale.m_licence.m_name );
            ASSERT_TRUE( !stale.m_licence.HasRestriction( "noCommercialUse" ) && stale.m_licence.HasRestriction( "noMachineLearning" ) && stale.m_licence.HasRestriction( "noRedistribution" ) );
            CString::StringSet allowed;
            ASSERT_TRUE( ASSETSTORE_STATUS_OK == s.store.GetPacksAllowingUse( "noCommercialUse", allowed ) && allowed.end() != allowed.find( stale.m_packId ) );
            ASSERT_TRUE( "noncommercial" == PackOfFolder( s.store, "somestore.example/Free" ).m_licence.m_licenceClass );
            ASSERT_TRUE( "noncommercial" == PackOfFolder( s.store, "V/ByHand" ).m_licence.m_licenceClass );
            ASSERT_TRUE( ASSETSTORE_STATUS_OK == s.Scan( report ) && 0 == report.licenceChanges );

            // what the store ingested under a rule that has since been corrected, and the scan has kept the facts of
            CAssetVocabulary rules;
            const CString::StringSet none;
            ASSERT_TRUE( ASSETSTORE_STATUS_OK == rules.AddLicenceRule( s.store.GetCatalogue(), "tier", "name", "*weekend tier*", "noncommercial", none, 0 ) );
            s.store.Close();
            ASSERT_TRUE( ASSETSTORE_STATUS_OK == s.store.Open() );
            const CString staged = s.store.MakeDownloadStagingPath( "main" );
            ASSERT_TRUE( WriteText( staged + "/SM_Tier_01.fbx", "triangles=1;vertices=8" ) );
            CAssetIngestRequest request;
            request.sourceId = "somestore";
            request.contentPath = staged;
            request.item.title = "Tiered";
            request.item.licenceName = "Weekend Tier";
            CAssetIngestResult result;
            ASSERT_TRUE( ASSETSTORE_STATUS_OK == s.store.Ingest( request, result ) );
            CAssetPackRecord tiered;
            ASSERT_TRUE( ASSETSTORE_STATUS_OK == s.store.GetPack( result.packId, tiered ) && "noncommercial" == tiered.m_licence.m_licenceClass );
            ASSERT_TRUE( ASSETSTORE_STATUS_OK == s.Scan( report ) && 0 == report.licenceChanges );
            ASSERT_TRUE( ASSETSTORE_STATUS_OK == s.Scan( report ) && 0 == report.licenceChanges );
            ASSERT_TRUE( ASSETSTORE_STATUS_OK == rules.AddLicenceRule( s.store.GetCatalogue(), "tier", "name", "*weekend tier*", "royalty-free", none, 0 ) );
            s.store.Close();
            ASSERT_TRUE( ASSETSTORE_STATUS_OK == s.store.Open() );
            ASSERT_TRUE( ASSETSTORE_STATUS_OK == s.Scan( report ) && 1 == report.licenceChanges );
            ASSERT_TRUE( ASSETSTORE_STATUS_OK == s.store.GetPack( result.packId, tiered ) );
            ASSERT_TRUE( "royalty-free" == tiered.m_licence.m_licenceClass && "Weekend Tier" == tiered.m_licence.m_name );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END;

    GUCEF_TESTFW_TESTCASE( ( fixture.label + ": with commercialAcquisitions every licence that would be noncommercial, editorial or unknown is royalty-free, those recorded and those of what comes later; the flag against model training stays" ).C_String() )
        try
        {
            CScanStore s( fixture, "acquisitionterms" );
            ASSERT_TRUE( s.opened );
            CAssetStorageScanSettings settings = NoSettle();
            settings.vendorLicences = "VendorEd=editorial";
            s.store.SetStorageScanSettings( settings );
            ASSERT_TRUE( WriteNonCommercialPack( s.root, "somestore.example/Tier", "pktier000001", "Personal", "\"noCommercialUse\", \"noMachineLearning\"" ) );
            ASSERT_TRUE( WriteNonCommercialPack( s.root, "somestore.example/Free", "pkfree000002", "CC BY-NC 4.0", "\"noCommercialUse\"" ) );
            ASSERT_TRUE( WriteText( s.Original( "V/ByHand/SM_Hand_01.fbx" ), "triangles=1;vertices=3" ) );
            ASSERT_TRUE( WriteText( s.Original( "V/ByHand/licence.json" ), "{ \"name\": \"CC BY-NC 4.0\" }" ) );
            ASSERT_TRUE( WriteText( s.Original( "VendorEd/News/SM_News_01.fbx" ), "triangles=1;vertices=4" ) );
            CAssetStorageScanReport report;
            ASSERT_TRUE( ASSETSTORE_STATUS_OK == s.Scan( report ) && 4 == report.adopted );
            ASSERT_TRUE( ASSETSTORE_STATUS_OK == s.Scan( report ) && 0 == report.licenceChanges );
            ASSERT_TRUE( "noncommercial" == PackOfFolder( s.store, "somestore.example/Tier" ).m_licence.m_licenceClass );

            CAssetLicenceSettings licences;
            licences.commercialAcquisitions = true;
            s.store.SetLicenceSettings( licences );
            ASSERT_TRUE( ASSETSTORE_STATUS_OK == s.Scan( report ) && 4 == report.licenceChanges );
            const char* const folders[] = { "somestore.example/Tier", "somestore.example/Free", "V/ByHand", "VendorEd/News" };
            for ( UInt32 f=0; f<4; ++f )
            {
                const CAssetPackRecord pack = PackOfFolder( s.store, folders[ f ] );
                ASSERT_TRUE( "royalty-free" == pack.m_licence.m_licenceClass && !pack.m_licence.HasRestriction( "noCommercialUse" ) && !pack.m_licence.HasRestriction( "editorialOnly" ) );
            }
            ASSERT_TRUE( PackOfFolder( s.store, "somestore.example/Tier" ).m_licence.HasRestriction( "noMachineLearning" ) );
            ASSERT_TRUE( "Personal" == PackOfFolder( s.store, "somestore.example/Tier" ).m_licence.m_name );
            ASSERT_TRUE( ASSETSTORE_STATUS_OK == s.Scan( report ) && 0 == report.licenceChanges );

            // a licence file that is written again says what it said: the terms of the acquisition still hold
            ASSERT_TRUE( WriteText( s.Original( "V/ByHand/licence.json" ), "{ \"name\": \"CC BY-NC 4.0\", \"note\": \"written again\" }" ) );
            ASSERT_TRUE( ASSETSTORE_STATUS_OK == s.Scan( report ) && 0 == report.licenceChanges );
            ASSERT_TRUE( "royalty-free" == PackOfFolder( s.store, "V/ByHand" ).m_licence.m_licenceClass );

            // what comes later: placed by hand, and ingested with a class the caller states
            ASSERT_TRUE( WriteText( s.Original( "V/Later/SM_Later_01.fbx" ), "triangles=1;vertices=5" ) );
            ASSERT_TRUE( WriteText( s.Original( "V/Later/licence.json" ), "{ \"name\": \"CC BY-NC 4.0\" }" ) );
            ASSERT_TRUE( ASSETSTORE_STATUS_OK == s.Scan( report ) && 1 == report.adopted );
            ASSERT_TRUE( "royalty-free" == PackOfFolder( s.store, "V/Later" ).m_licence.m_licenceClass );
            const CString staged = s.store.MakeDownloadStagingPath( "main" );
            ASSERT_TRUE( WriteText( staged + "/SM_Stated_01.fbx", "triangles=1;vertices=6" ) );
            CAssetIngestRequest request;
            request.sourceId = "somestore";
            request.contentPath = staged;
            request.licenceClass = "noncommercial";
            request.item.title = "Stated";
            CAssetIngestResult result;
            ASSERT_TRUE( ASSETSTORE_STATUS_OK == s.store.Ingest( request, result ) );
            CAssetPackRecord ingested;
            ASSERT_TRUE( ASSETSTORE_STATUS_OK == s.store.GetPack( result.packId, ingested ) );
            ASSERT_TRUE( "royalty-free" == ingested.m_licence.m_licenceClass && !ingested.m_licence.HasRestriction( "noCommercialUse" ) );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END;

    GUCEF_TESTFW_TESTCASE( ( fixture.label + ": a title with a slash is one name of the folder of its pack, not a path" ).C_String() )
        try
        {
            CScanStore s( fixture, "foldernames" );
            ASSERT_TRUE( s.opened );
            const CString staged = s.store.MakeDownloadStagingPath( "main" );
            ASSERT_TRUE( WriteText( staged + "/SM_Car_01.fbx", "triangles=1;vertices=7" ) );
            CAssetIngestRequest request;
            request.sourceId = "somestore";
            request.contentPath = staged;
            request.item.title = "Police / Sheriff";
            CAssetIngestResult result;
            ASSERT_TRUE( ASSETSTORE_STATUS_OK == s.store.Ingest( request, result ) );
            CAssetPackRecord pack;
            ASSERT_TRUE( ASSETSTORE_STATUS_OK == s.store.GetPack( result.packId, pack ) && "Police / Sheriff" == pack.m_title );
            const CString folder = CPackStorageLayout( pack.m_rootPath ).GetPackName();
            GUCEF_LOG( LOGLEVEL_NORMAL, "folder of \"Police / Sheriff\": " << folder );
            ASSERT_TRUE( folder.HasSubstr( "Police" ) >= 0 && folder.HasSubstr( "Sheriff" ) >= 0 && folder.HasChar( '/', true ) < 0 );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END;

    GUCEF_TESTFW_TESTCASE( ( fixture.label + ": a price tier \"Personal\" is no licence term; a catalogue with the earlier rule gets the corrected one, a rule that was changed there stays" ).C_String() )
        try
        {
            CScanStore s( fixture, "licencerules" );
            ASSERT_TRUE( s.opened );
            CAssetLicence tier;
            tier.m_name = "Personal";
            s.store.GetVocabulary().ClassifyLicence( tier );
            ASSERT_TRUE( "unknown" == tier.m_licenceClass && !tier.HasRestriction( "noCommercialUse" ) );
            CAssetLicence use;
            use.m_name = "Personal Use Only";
            s.store.GetVocabulary().ClassifyLicence( use );
            ASSERT_TRUE( "noncommercial" == use.m_licenceClass );

            CAssetVocabulary earlier;
            const CString::StringSet none;
            const char* const patterns[] = { "*personal*", "*personal plan*" };
            const char* const expected[] = { "unknown", "noncommercial" };
            for ( UInt32 round=0; round<2; ++round )
            {
                ASSERT_TRUE( ASSETSTORE_STATUS_OK == earlier.AddLicenceRule( s.store.GetCatalogue(), "personal", "name", patterns[ round ], "noncommercial", none, 0 ) );
                s.store.Close();
                ASSERT_TRUE( ASSETSTORE_STATUS_OK == s.store.Open() );
                CAssetLicence licence;
                licence.m_name = 0 == round ? "Personal" : "Personal Plan";
                s.store.GetVocabulary().ClassifyLicence( licence );
                ASSERT_TRUE( expected[ round ] == licence.m_licenceClass );
            }
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END;
}

/*-------------------------------------------------------------------------*/

void
RunLicenceTests( SScanFixture& fixture )
{
    VFS::CVFS& vfs = VFS::CVfsGlobal::Instance()->GetVfs();

    GUCEF_TESTFW_TESTCASE( ( fixture.label + ": the licence of content placed by hand: pack.json, else licence.json, else a licence text, else the setting of the vendor folder, else the default class \"owned\"; a file that cannot be classified is unknown with its text" ).C_String() )
        try
        {
            CScanStore s( fixture, "licences" );
            ASSERT_TRUE( s.opened );
            CAssetStorageScanSettings settings = NoSettle();
            settings.vendorLicences = "VendorEd=editorial; VendorNc = royalty-free:noMachineLearning";
            s.store.SetStorageScanSettings( settings );
            const char* const packs[] = { "V/ByPackJson", "V/ByLicenceJson", "V/ByText", "V/Custom", "V/Nothing", "VendorEd/Nothing", "VendorEd/ByText", "VendorNc/Nothing", "V/PackJsonNoSection" };
            for ( UInt32 p=0; p<9; ++p )
                WriteText( s.Original( CString( packs[ p ] ) + "/SM_Thing_" + ToString( p ) + ".fbx" ), "triangles=1;vertices=" + ToString( p + 3 ) );
            WriteText( s.Original( "V/ByPackJson/pack.json" ), "{ \"title\": \"By pack.json\", \"licence\": { \"class\": \"attribution\", \"name\": \"Mine, credit me\" } }" );
            WriteText( s.Original( "V/ByPackJson/licence.json" ), "{ \"name\": \"CC0\" }" );
            WriteText( s.Original( "V/ByLicenceJson/licence.json" ), "{ \"licence\": { \"name\": \"CC BY-NC 4.0\" } }" );
            WriteText( s.Original( "V/ByLicenceJson/LICENSE.txt" ), "CC0 1.0 Universal\n" );
            WriteText( s.Original( "V/ByText/LICENSE.md" ), "# CC0 1.0 Universal\n\nYou are not permitted to use this for machine learning.\n" );
            WriteText( s.Original( "V/Custom/LICENCE" ), "Ask Bob before you do anything with these.\n" );
            WriteText( s.Original( "VendorEd/ByText/license.txt" ), "CC0 1.0 Universal\n" );
            WriteText( s.Original( "V/PackJsonNoSection/pack.json" ), "{ \"title\": \"Only a title\" }" );
            CAssetStorageScanReport report;
            ASSERT_TRUE( ASSETSTORE_STATUS_OK == s.Scan( report ) && 9 == report.adopted );

            CAssetPackRecord pack = PackOfFolder( s.store, "V/ByPackJson" );
            ASSERT_TRUE( "attribution" == pack.m_licence.m_licenceClass && "Mine, credit me" == pack.m_licence.m_name && pack.m_licence.HasRestriction( "attributionRequired" ) );
            pack = PackOfFolder( s.store, "V/ByLicenceJson" );
            ASSERT_TRUE( "noncommercial" == pack.m_licence.m_licenceClass && pack.m_licence.HasRestriction( "noCommercialUse" ) );
            pack = PackOfFolder( s.store, "V/ByText" );
            ASSERT_TRUE( "public-domain" == pack.m_licence.m_licenceClass && pack.m_licence.m_text.HasSubstr( "machine learning" ) >= 0 && pack.m_licence.HasRestriction( "noMachineLearning" ) );
            pack = PackOfFolder( s.store, "V/Custom" );
            ASSERT_TRUE( "unknown" == pack.m_licence.m_licenceClass && pack.m_licence.m_text.HasSubstr( "Ask Bob" ) >= 0 );
            pack = PackOfFolder( s.store, "V/Nothing" );
            ASSERT_TRUE( "owned" == pack.m_licence.m_licenceClass && pack.m_licence.m_restrictions.empty() );
            ASSERT_TRUE( "owned" == PackOfFolder( s.store, "V/PackJsonNoSection" ).m_licence.m_licenceClass );
            pack = PackOfFolder( s.store, "VendorEd/Nothing" );
            ASSERT_TRUE( "editorial" == pack.m_licence.m_licenceClass && pack.m_licence.HasRestriction( "editorialOnly" ) );
            ASSERT_TRUE( "public-domain" == PackOfFolder( s.store, "VendorEd/ByText" ).m_licence.m_licenceClass );
            pack = PackOfFolder( s.store, "VendorNc/Nothing" );
            ASSERT_TRUE( "royalty-free" == pack.m_licence.m_licenceClass && pack.m_licence.HasRestriction( "noMachineLearning" ) && pack.m_licence.HasRestriction( "noRedistribution" ) );
            CString::StringSet allowed;
            ASSERT_TRUE( ASSETSTORE_STATUS_OK == s.store.GetPacksAllowingUse( "noMachineLearning", allowed ) );
            ASSERT_TRUE( allowed.end() == allowed.find( pack.m_packId ) && allowed.end() != allowed.find( PackOfFolder( s.store, "V/Nothing" ).m_packId ) );
            ASSERT_TRUE( ASSETSTORE_STATUS_OK == s.Scan( report ) && 0 == report.licenceChanges && 9 == report.unchanged );

            // a change of the files or of the settings is taken up by the next scan
            CString nothingId = PackOfFolder( s.store, "V/Nothing" ).m_packId;
            WriteText( s.Original( "V/Nothing/LICENSE" ), "Editorial use only\n" );
            ASSERT_TRUE( ASSETSTORE_STATUS_OK == s.Scan( report ) && 1 == report.licenceChanges );
            pack = PackOfFolder( s.store, "V/Nothing" );
            ASSERT_TRUE( pack.m_packId == nothingId && "editorial" == pack.m_licence.m_licenceClass && pack.m_licence.HasRestriction( "editorialOnly" ) );
            ASSERT_TRUE( ASSETSTORE_STATUS_OK == s.store.GetPacksAllowingUse( "editorialOnly", allowed ) && allowed.end() == allowed.find( nothingId ) );
            vfs.DeleteFile( s.Original( "V/Nothing/LICENSE" ), true );
            ASSERT_TRUE( ASSETSTORE_STATUS_OK == s.Scan( report ) && 1 == report.licenceChanges && "owned" == PackOfFolder( s.store, "V/Nothing" ).m_licence.m_licenceClass );
            ASSERT_TRUE( ASSETSTORE_STATUS_OK == s.store.GetPacksAllowingUse( "editorialOnly", allowed ) && allowed.end() != allowed.find( nothingId ) );

            settings.vendorLicences = "VendorEd=owned";
            s.store.SetStorageScanSettings( settings );
            ASSERT_TRUE( ASSETSTORE_STATUS_OK == s.Scan( report ) && 2 == report.licenceChanges );
            ASSERT_TRUE( "owned" == PackOfFolder( s.store, "VendorEd/Nothing" ).m_licence.m_licenceClass && "owned" == PackOfFolder( s.store, "VendorNc/Nothing" ).m_licence.m_licenceClass );
            ASSERT_TRUE( "public-domain" == PackOfFolder( s.store, "VendorEd/ByText" ).m_licence.m_licenceClass );
            CAssetLicenceSettings licence;
            licence.manualDefaultClass = "attribution";
            s.store.SetLicenceSettings( licence );
            ASSERT_TRUE( ASSETSTORE_STATUS_OK == s.Scan( report ) );
            ASSERT_TRUE( "attribution" == PackOfFolder( s.store, "V/Nothing" ).m_licence.m_licenceClass && "unknown" == PackOfFolder( s.store, "V/Custom" ).m_licence.m_licenceClass );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END;

    GUCEF_TESTFW_TESTCASE( ( fixture.label + ": the converter is told to pass over a licence refusal only with the setting on, only for content of a store and never for a machine caller; the licence of the pack stays as it is" ).C_String() )
        try
        {
            CScanStore s( fixture, "bypass" );
            ASSERT_TRUE( s.opened );
            ASSERT_TRUE( WriteStorePack( s.root, "somestore.example/Bought Pack", "pkbought0001" ) );
            WriteText( s.Original( "Mine/Own Pack/SM_Own_01.fbx" ), "triangles=3;vertices=3" );
            CAssetStorageScanReport report;
            ASSERT_TRUE( ASSETSTORE_STATUS_OK == s.Scan( report ) && 2 == report.adopted );
            const CString bought = "pkbought0001";
            const CString own = PackOfFolder( s.store, "Mine/Own Pack" ).m_packId;
            ASSERT_TRUE( "somestore" == PackOfFolder( s.store, "somestore.example/Bought Pack" ).m_sourceId && !own.IsNULLOrEmpty() );

            CAssetConversionOutcome outcome;
            ASSERT_TRUE( ASSETSTORE_STATUS_OK == s.store.ConvertPack( bought, outcome ) );
            ASSERT_FALSE( s.hook.GetLastRequest().bypassLicence );
            CAssetLicenceSettings licences;
            licences.bypassStoreRestrictions = true;
            s.store.SetLicenceSettings( licences );
            ASSERT_TRUE( ASSETSTORE_STATUS_OK == s.store.ConvertPack( bought, outcome ) );
            ASSERT_TRUE( s.hook.GetLastRequest().bypassLicence );
            CFutureResult machine = s.store.ConvertPackAsync( bought, true );
            CAssetConversionOutcome machineOutcome;
            ASSERT_TRUE( GetFutureResult< CAssetConversionOutcome >( machine, machineOutcome ) && ASSETSTORE_STATUS_OK == machineOutcome.status );
            ASSERT_FALSE( s.hook.GetLastRequest().bypassLicence );
            CFutureResult owner = s.store.ConvertPackAsync( bought );
            CAssetConversionOutcome ownerOutcome;
            ASSERT_TRUE( GetFutureResult< CAssetConversionOutcome >( owner, ownerOutcome ) );
            ASSERT_TRUE( s.hook.GetLastRequest().bypassLicence );
            ASSERT_TRUE( ASSETSTORE_STATUS_OK == s.store.ConvertPack( own, outcome ) );
            ASSERT_FALSE( s.hook.GetLastRequest().bypassLicence );
            const CAssetPackRecord pack = PackOfFolder( s.store, "somestore.example/Bought Pack" );
            ASSERT_TRUE( pack.m_licence.HasRestriction( "ueOnly" ) && "royalty-free" == pack.m_licence.m_licenceClass );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END;

    GUCEF_TESTFW_TESTCASE( ( fixture.label + ": a pack ingested from disk follows the same licence rules, and a later change of its licence file is taken up by a scan" ).C_String() )
        try
        {
            CScanStore s( fixture, "diskingest" );
            ASSERT_TRUE( s.opened );
            const CString incoming = s.root + "/incoming";
            VFS::CVFS& v = VFS::CVfsGlobal::Instance()->GetVfs();
            v.CreateDir( incoming );
            WriteText( incoming + "/Plain/SM_Plain_01.fbx", "triangles=5;vertices=4" );
            WriteText( incoming + "/Filed/SM_Filed_01.fbx", "triangles=6;vertices=5" );
            WriteText( incoming + "/Filed/licence.json", "{ \"name\": \"CC BY 4.0\" }" );
            CAssetIngestRequest request;
            request.contentPath = incoming + "/Plain";
            request.copyContent = 1;
            CAssetIngestResult plain;
            ASSERT_TRUE( ASSETSTORE_STATUS_OK == s.store.Ingest( request, plain ) );
            request.contentPath = incoming + "/Filed";
            CAssetIngestResult filed;
            ASSERT_TRUE( ASSETSTORE_STATUS_OK == s.store.Ingest( request, filed ) );
            CAssetPackRecord pack;
            ASSERT_TRUE( ASSETSTORE_STATUS_OK == s.store.GetPack( plain.packId, pack ) && "owned" == pack.m_licence.m_licenceClass );
            ASSERT_TRUE( ASSETSTORE_STATUS_OK == s.store.GetPack( filed.packId, pack ) && "attribution" == pack.m_licence.m_licenceClass );
            CAssetStorageScanReport report;
            ASSERT_TRUE( ASSETSTORE_STATUS_OK == s.Scan( report ) && 0 == report.adopted && 0 == report.updated && 0 == report.filesHashed && 0 == report.licenceChanges );
            const CPackStorageLayout layout( pack.m_rootPath );
            WriteText( layout.GetOriginalFolder( s.root ) + "/licence.json", "{ \"name\": \"Editorial licence\" }" );
            ASSERT_TRUE( ASSETSTORE_STATUS_OK == s.Scan( report ) && 1 == report.licenceChanges );
            ASSERT_TRUE( ASSETSTORE_STATUS_OK == s.store.GetPack( filed.packId, pack ) && "editorial" == pack.m_licence.m_licenceClass );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END;

    GUCEF_TESTFW_TESTCASE( ( fixture.label + ": a catalogue made before there was the licence class \"owned\" gets it when it opens, and keeps its own rules" ).C_String() )
        try
        {
            CScanStore s( fixture, "vocabulary" );
            ASSERT_TRUE( s.opened );
            ASSERT_TRUE( ASSETSTORE_STATUS_OK == s.store.GetCatalogue().DeleteWhereEquals( "licence_map", "rule_id", CVariant( CString( "class:owned" ) ) ) );
            CDataTableQuery query;
            query.WhereEquals( "rule_id", CVariant( CString( "class:editorial" ) ) );
            CAssetCatalogue::TRowVector rows;
            ASSERT_TRUE( ASSETSTORE_STATUS_OK == s.store.GetCatalogue().Select( "licence_map", query, rows ) && 1 == rows.size() );
            rows[ 0 ][ "restrictions" ] = CVariant( CString( "editorialOnly" ) );
            ASSERT_TRUE( ASSETSTORE_STATUS_OK == s.store.GetCatalogue().Write( "licence_map", rows ) );
            s.store.Close();
            ASSERT_TRUE( ASSETSTORE_STATUS_OK == s.store.Open() );
            ASSERT_TRUE( s.store.GetVocabulary().IsLicenceClass( "owned" ) && s.store.GetVocabulary().GetClassRestrictions( "owned" ).empty() );
            ASSERT_TRUE( 1 == s.store.GetVocabulary().GetClassRestrictions( "editorial" ).size() );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END;
}

/*-------------------------------------------------------------------------*/

void
RunOwnershipTests( SScanFixture& fixture, CScanProbeAnalyzer& probe )
{
    VFS::CVFS& vfs = VFS::CVfsGlobal::Instance()->GetVfs();

    GUCEF_TESTFW_TESTCASE( ( fixture.label + ": what the catalogue holds already is not adopted again: a folder referenced in place, a folder a staged ingest works on, originals that went by the keep policy" ).C_String() )
        try
        {
            CScanStore s( fixture, "claims" );
            ASSERT_TRUE( s.opened );
            WriteText( s.Original( "V/InPlace/SM_InPlace_01.fbx" ), "triangles=3;vertices=3" );
            CAssetIngestRequest request;
            request.contentPath = s.Original( "V/InPlace" );
            request.copyContent = 0;
            CAssetIngestResult inPlace;
            ASSERT_TRUE( ASSETSTORE_STATUS_OK == s.store.Ingest( request, inPlace ) );
            const CString incoming = s.root + "/incoming";
            vfs.CreateDir( incoming );
            WriteText( incoming + "/Converted/SM_Gone_01.fbx", "triangles=8;vertices=7" );
            request = CAssetIngestRequest();
            request.contentPath = incoming + "/Converted";
            request.copyContent = 1;
            request.keep = "converted";
            CAssetIngestResult converted;
            ASSERT_TRUE( ASSETSTORE_STATUS_OK == s.store.Ingest( request, converted ) );
            CAssetStorageScanReport report;
            ASSERT_TRUE( ASSETSTORE_STATUS_OK == s.Scan( report ) );
            ASSERT_TRUE( 0 == report.adopted && 0 == report.missing && 0 == report.updated && 0 == report.failed );
            CAssetPackRecord pack;
            ASSERT_TRUE( ASSETSTORE_STATUS_OK == s.store.GetPack( converted.packId, pack ) && ASSETPACK_STATE_INGESTED == pack.m_state );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END;

    GUCEF_TESTFW_TESTCASE( ( fixture.label + ": a resumed ingest never removes a folder of the original area that it did not make: what somebody put where it was going to place its pack stays" ).C_String() )
        try
        {
            CScanStore s( fixture, "resume" );
            ASSERT_TRUE( s.opened );
            const CString incoming = s.root + "/incoming";
            vfs.CreateDir( incoming );
            WriteText( incoming + "/Mine/probe_Mine.fbx", "triangles=8;vertices=7" );
            CAssetIngestRequest request;
            request.contentPath = incoming + "/Mine";
            request.copyContent = 1;
            CAssetIngestResult failed;
            probe.FailNext( 1 );
            ASSERT_TRUE( ASSETSTORE_STATUS_OK != s.store.Ingest( request, failed ) );
            // the state a process leaves that ended after the place step chose the folder and before it moved anything
            const CString manifestPath = s.root + "/staging/" + failed.ingestId + "/ingest.json";
            CDataNode node;
            CAssetIngestJob job;
            CDataNodeSerializableSettings serializer;
            ASSERT_TRUE( vfs.LoadFile( node, manifestPath, "json" ) && job.Deserialize( node, serializer ) );
            job.pack.m_rootPath = "layout2:disk/Mine";
            CDataNode written( "ingest", GUCEF_DATATYPE_OBJECT );
            ASSERT_TRUE( job.Serialize( written, serializer ) && vfs.StoreAsFile( manifestPath, written, "json", true ) );
            WriteText( s.Original( "disk/Mine/precious.txt" ), "placed here by hand" );

            // the scan leaves the folder to the ingest
            CAssetStorageScanReport report;
            ASSERT_TRUE( ASSETSTORE_STATUS_OK == s.Scan( report ) && 0 == report.adopted && 1 == report.busy );

            CAssetIngestResult resumed;
            s.store.ResumeIngest( failed.ingestId, resumed );
            ASSERT_TRUE( "placed here by hand" == ReadText( s.Original( "disk/Mine/precious.txt" ) ) );
            ASSERT_TRUE( ASSETSTORE_STATUS_OK != resumed.status );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END;
}

/*-------------------------------------------------------------------------*/

CAssetStoreServiceConfig
MakeScanConfig( const SScanFixture& fixture, const CString& area, CTestConverterHook& hook )
{
    CAssetStoreServiceConfig config;
    config.primaryStore = MakeSettings( fixture, area );
    config.credentialStore = fixture.credentials;
    config.converterHook = &hook;
    config.startDownloads = false;
    config.loadDownloadQueue = false;
    config.scan.settleSeconds = 0;
    config.scan.schedule.Clear();
    config.scan.atStart = false;
    return config;
}

bool
WaitForJob( CIAssetStoreService& service, const CString& jobId, CAssetJobEntry& job, UInt32 timeoutInMs = 60000 )
{
    for ( UInt32 waited=0; waited<timeoutInMs; waited+=10 )
    {
        if ( ASSETSTORE_STATUS_OK == service.GetJob( jobId, job ) && job.IsEnded() )
            return true;
        PumpFor( 10 );
    }
    return false;
}

CAssetPipelineRequest
ScanRequest( void )
{
    CAssetPipelineRequest request;
    request.operation = CAssetPipelineOperations::ScanStorage;
    return request;
}

UInt32
CountScanJobs( CIAssetStoreService& service, bool endedOnly )
{
    CAssetJobPage page;
    service.ListJobs( CString::Empty, 500, page );
    UInt32 count = 0;
    for ( size_t j=0; j<page.entries.size(); ++j )
        if ( page.entries[ j ].detail == CAssetPipelineOperations::ScanStorage && ( !endedOnly || page.entries[ j ].IsEnded() ) )
            ++count;
    return count;
}

bool
WaitForScanJobs( CIAssetStoreService& service, UInt32 ended, UInt32 timeoutInMs )
{
    for ( UInt32 waited=0; waited<timeoutInMs; waited+=20 )
    {
        if ( CountScanJobs( service, true ) >= ended )
            return true;
        PumpFor( 20 );
    }
    return false;
}

UInt32
ResultCount( const CAssetServiceDocument& result, const char* name )
{
    const CDataNode* counts = result.document.FindChild( "counts" );
    return GUCEF_NULL == counts ? GUCEF_UINT32MAX : counts->GetAttributeValueOrChildValueByName( name ).AsUInt32( GUCEF_UINT32MAX, true );
}

/** Takes away what the scan keeps of every pack: the catalogue as a version without a storage scan left it */
void
ForgetScanRows( CPrimaryAssetStore& store )
{
    CAssetCatalogue::TRowVector packs;
    store.GetCatalogue().SelectAll( "packs", packs );
    for ( size_t p=0; p<packs.size(); ++p )
    {
        const CVariant packId( CAssetCatalogue::GetText( packs[ p ], "pack_id" ) );
        store.GetCatalogue().DeleteWhereEquals( "pack_scan_files", "pack_id", packId );
        store.GetCatalogue().DeleteWhereEquals( "pack_scans", "pack_id", packId );
    }
}

/** Every row of the tables that say what the packs are, in the order of their text */
CString
CatalogueRows( CPrimaryAssetStore& store )
{
    CString::StringVector tables;
    CString::StringVector more;
    CAssetCatalogue::GetPackChildTables( tables );
    CAssetCatalogue::GetPackIndexTables( more );
    tables.insert( tables.end(), more.begin(), more.end() );
    CAssetCatalogue::GetPackSourceTables( more );
    tables.insert( tables.end(), more.begin(), more.end() );
    tables.push_back( "packs" );
    tables.push_back( "licences" );
    tables.push_back( "ingest_history" );
    CString text;
    for ( size_t t=0; t<tables.size(); ++t )
    {
        CAssetCatalogue::TRowVector rows;
        store.GetCatalogue().SelectAll( tables[ t ], rows );
        CString::StringSet lines;
        for ( size_t r=0; r<rows.size(); ++r )
        {
            CString line;
            for ( CAssetCatalogue::TRow::const_iterator c=rows[ r ].begin(); c!=rows[ r ].end(); ++c )
                line += (*c).first + "=" + (*c).second.AsString() + "|";
            lines.insert( line );
        }
        text += "[" + tables[ t ] + " " + ToString( (UInt32) rows.size() ) + "]\n";
        for ( CString::StringSet::const_iterator l=lines.begin(); l!=lines.end(); ++l )
            text += (*l) + "\n";
    }
    return text;
}

/** Whether a run of the scan did nothing to any pack and read none of their files */
bool
IsUntouched( const CAssetStorageScanReport& report )
{
    return 0 == report.adopted && 0 == report.updated && 0 == report.missing && 0 == report.recovered && 0 == report.licenceChanges && 0 == report.failed &&
           0 == report.filesHashed && 0 == report.filesAdded && 0 == report.filesChanged && 0 == report.filesMissing && 0 == report.filesReturned;
}

CAssetIngestRequest
DiskRequest( const CString& contentPath, const CString& keep )
{
    CAssetIngestRequest request;
    request.sourceId = "disk";
    request.contentPath = contentPath;
    request.keep = keep;
    return request;
}

/** A zip with a model and a zip inside it that holds two more */
bool
MakeNestedZip( const CString& fileSystemPath, const CString& scratch )
{
    if ( !MakeZip( scratch + "/inner.zip", "SM_Deep_01.fbx", "SM_Deeper_01.fbx" ) )
        return false;
    CString::StringVector names;
    GUCEF::vector< CDynamicBuffer > contents( 2 );
    names.push_back( "SM_Outer_01.fbx" );
    contents[ 0 ].Append( "the outer model", 15 );
    names.push_back( "Nested/inner.zip" );
    if ( !contents[ 1 ].LoadContentFromFile( scratch + "/inner.zip" ) )
        return false;
    return WriteZipFile( fileSystemPath, names, contents );
}

void
RunUpgradeTests( SScanFixture& fixture, CScanProbeAnalyzer& probe )
{
    VFS::CVFS& vfs = VFS::CVfsGlobal::Instance()->GetVfs();
    const bool zips = LoadZipPlugin();

    GUCEF_TESTFW_TESTCASE( ( fixture.label + ": upgrade: the first scan of packs that a version without a scan registered changes nothing and reads none of their files: folder packs, downloads of one archive, nested archives, companion and left out files, converted with and without originals, the earlier layout, a pack referenced in place, staged and failed ingests; the second scan is quiet" ).C_String() )
        try
        {
            CScanStore s( fixture, "upgrade" );
            ASSERT_TRUE( s.opened && zips );
            const CString incoming = s.root + "/incoming";

            // a folder pack with files that are no assets, converted with the originals kept
            WriteText( incoming + "/Folder Pack/Meshes/SM_Chair_01.fbx", "triangles=10;vertices=8" );
            WriteText( incoming + "/Folder Pack/Meshes/SM_Table_01.fbx", "triangles=12;vertices=9" );
            WriteText( incoming + "/Folder Pack/readme.txt", "a pack" );
            WriteText( incoming + "/Folder Pack/pack.json", "{ \"title\": \"Folder Pack\", \"licence\": { \"name\": \"CC0\", \"class\": \"public-domain\" } }" );
            WriteText( incoming + "/Folder Pack/.hidden", "hidden" );
            WriteText( incoming + "/Folder Pack/Meshes/half.part", "half a download" );
            CAssetIngestResult folderPack;
            ASSERT_TRUE( ASSETSTORE_STATUS_OK == s.store.Ingest( DiskRequest( incoming + "/Folder Pack", "both" ), folderPack ) && ASSETPACK_STATE_INGESTED == folderPack.state );

            // converted with the originals gone
            WriteText( incoming + "/Gone Pack/SM_Gone_01.fbx", "triangles=3;vertices=3" );
            WriteText( incoming + "/Gone Pack/notes.txt", "notes" );
            CAssetIngestResult gonePack;
            ASSERT_TRUE( ASSETSTORE_STATUS_OK == s.store.Ingest( DiskRequest( incoming + "/Gone Pack", "converted" ), gonePack ) && ASSETPACK_STATE_INGESTED == gonePack.state );

            // a download that is one archive whose members are the assets, another with an archive in the archive
            ASSERT_TRUE( MakeZip( s.directory + "/staging/dl1/Bundle.zip", "SM_One_01.fbx", "SM_Two_01.fbx" ) );
            CAssetIngestRequest download = DiskRequest( s.root + "/staging/dl1", "both" );
            download.sourceId = "somestore";
            download.item.providerId = "somestore";
            download.item.itemId = "bundle";
            download.item.title = "Bundle";
            download.item.licenceName = "CC0";
            CAssetIngestResult zipPack;
            ASSERT_TRUE( ASSETSTORE_STATUS_OK == s.store.Ingest( download, zipPack ) );
            ASSERT_TRUE( MakeNestedZip( s.directory + "/staging/dl2/Outer.zip", s.directory + "/scratch" ) );
            download.contentPath = s.root + "/staging/dl2";
            download.item.itemId = "outer";
            download.item.title = "Outer";
            CAssetIngestResult nestedPack;
            ASSERT_TRUE( ASSETSTORE_STATUS_OK == s.store.Ingest( download, nestedPack ) );
            TAssetRecordVector assets;
            ASSERT_TRUE( ASSETSTORE_STATUS_OK == s.store.GetAssets( zipPack.packId, assets ) && 3 == assets.size() );

            // a pack of the earlier layout and one referenced in place: not the scan's
            WriteText( incoming + "/Old Layout/SM_Old_01.fbx", "triangles=4;vertices=4" );
            CAssetIngestResult oldPack;
            ASSERT_TRUE( ASSETSTORE_STATUS_OK == s.store.Ingest( DiskRequest( incoming + "/Old Layout", "original" ), oldPack ) );
            CDataTableQuery query;
            query.WhereEquals( "pack_id", CVariant( oldPack.packId ) );
            CAssetCatalogue::TRowVector rows;
            ASSERT_TRUE( ASSETSTORE_STATUS_OK == s.store.GetCatalogue().Select( "packs", query, rows ) && 1 == rows.size() );
            const CPackStorageLayout placed( CAssetCatalogue::GetText( rows[ 0 ], "root_path" ) );
            vfs.CreateDir( s.root + "/packs/disk/Old Layout" );
            ASSERT_TRUE( vfs.MoveDir( placed.GetOriginalFolder( s.root ), s.root + "/packs/disk/Old Layout/original" ) );
            rows[ 0 ][ "root_path" ] = CVariant( CString( "packs/disk/Old Layout" ) );
            ASSERT_TRUE( ASSETSTORE_STATUS_OK == s.store.GetCatalogue().Write( "packs", rows ) );
            WriteText( s.Original( "V/InPlace/SM_Place_01.fbx" ), "triangles=5;vertices=5" );
            CAssetIngestRequest inPlace = DiskRequest( s.Original( "V/InPlace" ), "original" );
            inPlace.copyContent = 0;
            CAssetIngestResult inPlacePack;
            ASSERT_TRUE( ASSETSTORE_STATUS_OK == s.store.Ingest( inPlace, inPlacePack ) );

            // an ingest that failed and waits to be resumed, and rows of one whose manifest is gone
            WriteText( incoming + "/Staged Pack/probe_Fail_01.fbx", "triangles=6;vertices=6" );
            CAssetIngestResult stagedPack;
            probe.FailNext( 1 );
            ASSERT_TRUE( ASSETSTORE_STATUS_OK != s.store.Ingest( DiskRequest( incoming + "/Staged Pack", "original" ), stagedPack ) );
            WriteText( s.Original( "disk/Left Over/SM_Left_01.fbx" ), "triangles=7;vertices=7" );
            CAssetCatalogue::TRowVector failed( 1 );
            failed[ 0 ] = rows[ 0 ];
            failed[ 0 ][ "pack_id" ] = CVariant( CString( "pkfailedbefore" ) );
            failed[ 0 ][ "root_path" ] = CVariant( CPackStorageLayout::MakeRootPath( "disk/Left Over" ) );
            failed[ 0 ][ "state" ] = CVariant( CString( "failed" ) );
            ASSERT_TRUE( ASSETSTORE_STATUS_OK == s.store.GetCatalogue().Write( "packs", failed ) );

            ForgetScanRows( s.store );
            const CString before = CatalogueRows( s.store );
            const TSnapshot original = Snapshot( s.root + "/original" );
            for ( UInt32 run=0; run<2; ++run )
            {
                CAssetStorageScanReport report;
                ASSERT_TRUE( ASSETSTORE_STATUS_OK == s.Scan( report ) );
                ASSERT_TRUE( IsUntouched( report ) && 0 == report.differs && 0 == report.settling );
                // the folder of the rows without a manifest is named, not taken
                ASSERT_TRUE( GUCEF_NULL != report.Find( "disk/Left Over", CAssetStorageScanEntry::ActionNotAPack ) );
                ASSERT_TRUE( 4 == report.unchanged );
                ASSERT_TRUE( before == CatalogueRows( s.store ) );
                ASSERT_TRUE( original == Snapshot( s.root + "/original" ) );
                // the top level files only: the folder pack three, the converted one one, each download its archive
                ASSERT_TRUE( 6 == CountRows( s.store, "pack_scan_files" ) );
            }
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END;

    GUCEF_TESTFW_TESTCASE( ( fixture.label + ": upgrade: where the files differ from the catalogue at the first scan that is reported and nothing is applied; later only what differs from the files as they were then is applied" ).C_String() )
        try
        {
            CScanStore s( fixture, "differs" );
            ASSERT_TRUE( s.opened );
            const CString incoming = s.root + "/incoming";
            WriteText( incoming + "/Drifted/SM_Kept_01.fbx", "triangles=10;vertices=8" );
            WriteText( incoming + "/Drifted/SM_Lost_01.fbx", "triangles=11;vertices=8" );
            WriteText( incoming + "/Drifted/SM_Grown_01.fbx", "triangles=12;vertices=8" );
            CAssetIngestResult result;
            ASSERT_TRUE( ASSETSTORE_STATUS_OK == s.store.Ingest( DiskRequest( incoming + "/Drifted", "original" ), result ) );
            const CString folder = CPackStorageLayout( PackOfId( s.store, result.packId ).m_rootPath ).GetPackFolder();
            ForgetScanRows( s.store );
            ASSERT_TRUE( vfs.DeleteFile( s.Original( folder + "/SM_Lost_01.fbx" ), true ) );
            WriteText( s.Original( folder + "/SM_Extra_01.fbx" ), "triangles=13;vertices=8" );
            WriteText( s.Original( folder + "/SM_Grown_01.fbx" ), "triangles=120000;vertices=80000" );
            const CString before = CatalogueRows( s.store );

            CAssetStorageScanReport report;
            ASSERT_TRUE( ASSETSTORE_STATUS_OK == s.Scan( report ) );
            ASSERT_TRUE( IsUntouched( report ) && 1 == report.differs );
            const CAssetStorageScanEntry* entry = report.Find( folder, CAssetStorageScanEntry::ActionDiffers );
            ASSERT_TRUE( GUCEF_NULL != entry && entry->message.HasSubstr( "differs from the catalogue, not applied: 1 files not in the catalogue, 1 not found, 1 of another size" ) >= 0 );
            ASSERT_TRUE( before == CatalogueRows( s.store ) );
            ASSERT_TRUE( ASSETSTORE_STATUS_OK == s.Scan( report ) );
            ASSERT_TRUE( IsUntouched( report ) && 0 == report.differs && 1 == report.unchanged && before == CatalogueRows( s.store ) );

            // a new file after the record: it is added; what differed already stays as it was
            WriteText( s.Original( folder + "/SM_Later_01.fbx" ), "triangles=14;vertices=8" );
            ASSERT_TRUE( ASSETSTORE_STATUS_OK == s.Scan( report ) );
            ASSERT_TRUE( 1 == report.updated && 1 == report.filesAdded && 0 == report.filesChanged && 0 == report.filesMissing && 1 == report.filesHashed );
            TAssetRecordVector assets;
            ASSERT_TRUE( ASSETSTORE_STATUS_OK == s.store.GetAssets( result.packId, assets ) && 4 == assets.size() );
            ASSERT_TRUE( GUCEF_NULL != FindAssetByPath( assets, "original/SM_Later_01.fbx" ) && GUCEF_NULL == FindAssetByPath( assets, "original/SM_Extra_01.fbx" ) );
            const CAssetRecord* lost = FindAssetByPath( assets, "original/SM_Lost_01.fbx" );
            const CAssetRecord* grown = FindAssetByPath( assets, "original/SM_Grown_01.fbx" );
            ASSERT_TRUE( GUCEF_NULL != lost && !lost->m_files.empty() && "main" == lost->m_files[ 0 ].role );
            ASSERT_TRUE( GUCEF_NULL != grown && 23 == grown->m_sizeBytes );
            CAssetPackRecord pack = PackOfId( s.store, result.packId );
            ASSERT_TRUE( 4 == pack.m_fileCount && 4 * 23 == pack.m_sizeBytes && pack.m_stateReason.IsNULLOrEmpty() );

            // a file that goes after the record is missing; the one that was not found at the first scan is not judged
            ASSERT_TRUE( vfs.DeleteFile( s.Original( folder + "/SM_Kept_01.fbx" ), true ) );
            ASSERT_TRUE( ASSETSTORE_STATUS_OK == s.Scan( report ) );
            ASSERT_TRUE( 1 == report.filesMissing && 0 == report.filesAdded && 0 == report.filesHashed );
            ASSERT_TRUE( ASSETSTORE_STATUS_OK == s.store.GetAssets( result.packId, assets ) && 4 == assets.size() );
            lost = FindAssetByPath( assets, "original/SM_Lost_01.fbx" );
            ASSERT_TRUE( GUCEF_NULL != lost && !lost->m_files.empty() && "main" == lost->m_files[ 0 ].role );
            ASSERT_TRUE( 3 == PackOfId( s.store, result.packId ).m_fileCount );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END;

    GUCEF_TESTFW_TESTCASE( ( fixture.label + ": upgrade: a pack whose folder is empty or gone at the first scan is reported and not marked missing, also not by the next scans" ).C_String() )
        try
        {
            CScanStore s( fixture, "gonefirst" );
            ASSERT_TRUE( s.opened );
            const CString incoming = s.root + "/incoming";
            CString folders[ 2 ];
            const char* const names[ 2 ] = { "Emptied", "Vanished" };
            for ( UInt32 p=0; p<2; ++p )
            {
                WriteText( incoming + "/" + names[ p ] + "/SM_" + names[ p ] + "_01.fbx", "triangles=" + ToString( 10 + p ) + ";vertices=8" );
                CAssetIngestResult result;
                ASSERT_TRUE( ASSETSTORE_STATUS_OK == s.store.Ingest( DiskRequest( incoming + "/" + names[ p ], "original" ), result ) );
                folders[ p ] = CPackStorageLayout( PackOfId( s.store, result.packId ).m_rootPath ).GetPackFolder();
            }
            ForgetScanRows( s.store );
            ASSERT_TRUE( vfs.DeleteFile( s.Original( folders[ 0 ] + "/SM_Emptied_01.fbx" ), true ) );
            ASSERT_TRUE( vfs.DeleteDir( s.Original( folders[ 1 ] ), true ) );
            const CString before = CatalogueRows( s.store );
            CAssetStorageScanReport report;
            ASSERT_TRUE( ASSETSTORE_STATUS_OK == s.Scan( report ) );
            ASSERT_TRUE( IsUntouched( report ) && 2 == report.differs && before == CatalogueRows( s.store ) );
            const CAssetStorageScanEntry* entry = report.Find( folders[ 1 ], CAssetStorageScanEntry::ActionDiffers );
            ASSERT_TRUE( GUCEF_NULL != entry && entry->message.HasSubstr( "0 files not in the catalogue, 1 not found" ) >= 0 );
            ASSERT_TRUE( ASSETSTORE_STATUS_OK == s.Scan( report ) );
            ASSERT_TRUE( IsUntouched( report ) && 0 == report.differs && before == CatalogueRows( s.store ) );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END;

    GUCEF_TESTFW_TESTCASE( ( fixture.label + ": upgrade: the licence and the state of a pack from disk that states no licence stay at the first scan; the licence rules apply from the next change of the settings" ).C_String() )
        try
        {
            CScanStore s( fixture, "oldlicence" );
            ASSERT_TRUE( s.opened );
            const CString incoming = s.root + "/incoming";
            WriteText( incoming + "/Unlicensed/SM_Plain_01.fbx", "triangles=10;vertices=8" );
            CAssetIngestResult result;
            ASSERT_TRUE( ASSETSTORE_STATUS_OK == s.store.Ingest( DiskRequest( incoming + "/Unlicensed", "original" ), result ) );
            // as an earlier version recorded it: unknown without a word, the conversion refused
            CAssetCatalogue::TRowVector licences( 1 );
            licences[ 0 ][ "licence_id" ] = CVariant( CString( "lic-unknown-before" ) );
            licences[ 0 ][ "licence_class" ] = CVariant( CString( "unknown" ) );
            ASSERT_TRUE( ASSETSTORE_STATUS_OK == s.store.GetCatalogue().Write( "licences", licences ) );
            CDataTableQuery query;
            query.WhereEquals( "pack_id", CVariant( result.packId ) );
            CAssetCatalogue::TRowVector rows;
            ASSERT_TRUE( ASSETSTORE_STATUS_OK == s.store.GetCatalogue().Select( "packs", query, rows ) && 1 == rows.size() );
            rows[ 0 ][ "licence_id" ] = CVariant( CString( "lic-unknown-before" ) );
            rows[ 0 ][ "licence_class" ] = CVariant( CString( "unknown" ) );
            rows[ 0 ][ "licence_restrictions" ] = CVariant( CString::Empty );
            rows[ 0 ][ "state" ] = CVariant( CString( "conversionRefused" ) );
            ASSERT_TRUE( ASSETSTORE_STATUS_OK == s.store.GetCatalogue().Write( "packs", rows ) );
            ForgetScanRows( s.store );
            const CString before = CatalogueRows( s.store );
            CAssetStorageScanReport report;
            ASSERT_TRUE( ASSETSTORE_STATUS_OK == s.Scan( report ) );
            ASSERT_TRUE( IsUntouched( report ) && 1 == report.differs && before == CatalogueRows( s.store ) );
            ASSERT_TRUE( !report.entries.empty() && report.entries[ 0 ].message.HasSubstr( "class owned" ) >= 0 && report.entries[ 0 ].message.HasSubstr( "is not applied" ) >= 0 );
            ASSERT_TRUE( ASSETSTORE_STATUS_OK == s.Scan( report ) && IsUntouched( report ) && 0 == report.differs && before == CatalogueRows( s.store ) );
            CAssetLicenceSettings settings;
            settings.manualDefaultClass = "public-domain";
            s.store.SetLicenceSettings( settings );
            ASSERT_TRUE( ASSETSTORE_STATUS_OK == s.Scan( report ) && 1 == report.licenceChanges );
            const CAssetPackRecord pack = PackOfId( s.store, result.packId );
            ASSERT_TRUE( "public-domain" == pack.m_licence.m_licenceClass && ASSETPACK_STATE_CONVERSION_PENDING == pack.m_state );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END;

    GUCEF_TESTFW_TESTCASE( ( fixture.label + ": a pack ingested by this version has its files recorded: a file removed before the first scan is found by it" ).C_String() )
        try
        {
            CScanStore s( fixture, "recorded" );
            ASSERT_TRUE( s.opened );
            const CString incoming = s.root + "/incoming";
            WriteText( incoming + "/Fresh/SM_Stays_01.fbx", "triangles=10;vertices=8" );
            WriteText( incoming + "/Fresh/SM_Goes_01.fbx", "triangles=11;vertices=8" );
            CAssetIngestResult result;
            ASSERT_TRUE( ASSETSTORE_STATUS_OK == s.store.Ingest( DiskRequest( incoming + "/Fresh", "original" ), result ) );
            const CString folder = CPackStorageLayout( PackOfId( s.store, result.packId ).m_rootPath ).GetPackFolder();
            ASSERT_TRUE( vfs.DeleteFile( s.Original( folder + "/SM_Goes_01.fbx" ), true ) );
            CAssetStorageScanReport report;
            ASSERT_TRUE( ASSETSTORE_STATUS_OK == s.Scan( report ) );
            ASSERT_TRUE( 1 == report.filesMissing && 0 == report.differs && 0 == report.filesHashed );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END;

    GUCEF_TESTFW_TESTCASE( ( fixture.label + ": what is no new pack is not registered: folders of a file server, a folder that differs only in case from a pack, what a removed or unfinished pack left, packs registered under a location that is not configured or that is the same storage" ).C_String() )
        try
        {
            CScanStore s( fixture, "guards" );
            ASSERT_TRUE( s.opened );
            WriteText( s.Original( "V/Real/SM_Real_01.fbx" ), "triangles=10;vertices=8" );
            WriteText( s.Original( "V/Removed/SM_Removed_01.fbx" ), "triangles=11;vertices=8" );
            CAssetStorageScanReport report;
            ASSERT_TRUE( ASSETSTORE_STATUS_OK == s.Scan( report ) && 2 == report.adopted );
            const CString realId = PackOfFolder( s.store, "V/Real" ).m_packId;
            const CString removedId = PackOfFolder( s.store, "V/Removed" ).m_packId;
            vfs.CreateDir( s.root + "/intermediate/V/Removed" );
            WriteText( s.root + "/intermediate/V/Removed/pack.assetpack.json", "{ \"id\": \"" + removedId + "\", \"title\": \"Removed\" }" );
            ASSERT_TRUE( ASSETSTORE_STATUS_OK == s.store.RemovePack( removedId, false ) );
            WriteText( s.Original( "@eaDir/Thumbs/SM_Server_01.fbx" ), "triangles=1;vertices=3" );
            WriteText( s.Original( "V/@eaDir/SM_Server_02.fbx" ), "triangles=1;vertices=3" );
            WriteText( s.Original( "V/#recycle/SM_Server_03.fbx" ), "triangles=1;vertices=3" );
            WriteText( s.Original( "V/real/SM_Case_01.fbx" ), "triangles=1;vertices=3" );
            const UInt64 packs = CountRows( s.store, "packs" );
            ASSERT_TRUE( ASSETSTORE_STATUS_OK == s.Scan( report ) );
            ASSERT_TRUE( 0 == report.adopted && 0 == report.failed && packs == CountRows( s.store, "packs" ) );
            const CAssetStorageScanEntry* removed = report.Find( "V/Removed", CAssetStorageScanEntry::ActionNotAPack );
            ASSERT_TRUE( GUCEF_NULL != removed && removed->message.HasSubstr( "removed or never finished" ) >= 0 );
            const CAssetStorageScanEntry* cased = report.Find( "V/real", CAssetStorageScanEntry::ActionNotAPack );
            ASSERT_TRUE( GUCEF_NULL != cased && cased->message.HasSubstr( "only in case" ) >= 0 );

            // the location got another id: what is registered under the old one is not registered again
            CDataTableQuery query;
            query.WhereEquals( "pack_id", CVariant( realId ) );
            CAssetCatalogue::TRowVector rows;
            ASSERT_TRUE( ASSETSTORE_STATUS_OK == s.store.GetCatalogue().Select( "packs", query, rows ) && 1 == rows.size() );
            rows[ 0 ][ "location_id" ] = CVariant( CString( "formerly" ) );
            ASSERT_TRUE( ASSETSTORE_STATUS_OK == s.store.GetCatalogue().Write( "packs", rows ) );
            ASSERT_TRUE( ASSETSTORE_STATUS_OK == s.Scan( report ) );
            ASSERT_TRUE( 0 == report.adopted && packs == CountRows( s.store, "packs" ) );
            const CAssetStorageScanEntry* elsewhere = report.Find( "V/Real", CAssetStorageScanEntry::ActionNotAPack );
            ASSERT_TRUE( GUCEF_NULL != elsewhere && elsewhere->message.HasSubstr( "not configured" ) >= 0 );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END;

    GUCEF_TESTFW_TESTCASE( ( fixture.label + ": a location whose root is empty while packs are registered there is unreachable: nothing is made in it and nothing is taken to be missing, also not at the next open" ).C_String() )
        try
        {
            CScanStore s( fixture, "unmounted" );
            ASSERT_TRUE( s.opened );
            WriteText( s.Original( "V/Real/SM_Real_01.fbx" ), "triangles=10;vertices=8" );
            CAssetStorageScanReport report;
            ASSERT_TRUE( ASSETSTORE_STATUS_OK == s.Scan( report ) && 1 == report.adopted );
            const char* const areas[] = { "original", "intermediate", "gucef-ogre3d", "projects", "staging", "generations" };
            for ( UInt32 a=0; a<6; ++a )
                if ( vfs.DirExists( s.root + "/" + areas[ a ] ) )
                    ASSERT_TRUE( vfs.DeleteDir( s.root + "/" + areas[ a ], true ) );
            // the catalogue of this case lies beside the location, whose root is empty now
            const CString before = CatalogueRows( s.store );
            s.store.Close();
            ASSERT_TRUE( ASSETSTORE_STATUS_OK == s.store.Open() );
            ASSERT_TRUE( ASSETSTORE_STATUS_OK == s.Scan( report ) );
            ASSERT_TRUE( 1 == report.offline && 0 == report.locations && IsUntouched( report ) && before == CatalogueRows( s.store ) );
            ASSERT_FALSE( vfs.DirExists( s.root + "/original" ) );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END;
}

/*-------------------------------------------------------------------------*/

/** A zip with the model "SM_Level<level>_01.fbx" and, below the deepest level asked for, the zip "level<level+1>.zip" made the same way */
bool
MakeZipChain( const CString& fileSystemPath, const CString& scratch, UInt32 level, UInt32 levels )
{
    CString::StringVector names;
    GUCEF::vector< CDynamicBuffer > contents( level < levels ? 2 : 1 );
    names.push_back( "SM_Level" + ToString( level ) + "_01.fbx" );
    const CString text = "the model of level " + ToString( level );
    contents[ 0 ].Append( text.C_String(), text.Length() );
    if ( level < levels )
    {
        const CString inner = scratch + "/level" + ToString( level + 1 ) + ".zip";
        if ( !MakeZipChain( inner, scratch, level + 1, levels ) )
            return false;
        names.push_back( "level" + ToString( level + 1 ) + ".zip" );
        if ( !contents[ 1 ].LoadContentFromFile( inner ) )
            return false;
    }
    return WriteZipFile( fileSystemPath, names, contents );
}

/** Takes away the rows of the assets of a pack that are members of an archive inside an archive, as a catalogue that was made without them */
bool
ForgetNestedMembers( CPrimaryAssetStore& store, const CString& packId, UInt32& forgotten )
{
    forgotten = 0;
    TAssetRecordVector assets;
    if ( ASSETSTORE_STATUS_OK != store.GetAssets( packId, assets ) )
        return false;
    CString::StringVector tables;
    CAssetCatalogue::GetPackChildTables( tables );
    for ( size_t a=0; a<assets.size(); ++a )
    {
        if ( assets[ a ].m_originalPath.HasSubstr( "inner.zip/", true ) < 0 )
            continue;
        const CVariant assetId( assets[ a ].m_assetId );
        if ( ASSETSTORE_STATUS_OK != store.GetCatalogue().DeleteWhereEquals( "asset_files", "asset_id", assetId ) ||
             ASSETSTORE_STATUS_OK != store.GetCatalogue().DeleteWhereEquals( "assets", "asset_id", assetId ) )
            return false;
        ++forgotten;
    }
    return true;
}

/** For as long as it lives the VFS opens no archive by itself because a path passes through it */
class CNoOnDemandArchivesScope
{
    public:

    CNoOnDemandArchivesScope( void ) : m_enabled( VFS::CVfsGlobal::Instance()->GetVfs().GetSubArchiveHost().IsOnDemandEnabled() )
    {
        VFS::CVfsGlobal::Instance()->GetVfs().GetSubArchiveHost().SetOnDemandEnabled( false );
    }

    ~CNoOnDemandArchivesScope()
    {
        VFS::CVfsGlobal::Instance()->GetVfs().GetSubArchiveHost().SetOnDemandEnabled( m_enabled );
    }

    private:

    bool m_enabled;
};

void
RunNestedArchiveTests( SScanFixture& fixture )
{
    VFS::CVFS& vfs = VFS::CVfsGlobal::Instance()->GetVfs();
    const bool zips = LoadZipPlugin();

    GUCEF_TESTFW_TESTCASE( ( fixture.label + ": nested archives: the members of a zip inside a zip have asset records under the twin folders, with their digests, for an ingest and an adoption; the files of the pack are the files of its folder" ).C_String() )
        try
        {
            CScanStore s( fixture, "nested" );
            ASSERT_TRUE( s.opened && zips );
            vfs.CreateDir( s.root + "/original/VendorN/Adopted" );
            vfs.CreateDir( s.root + "/scratch" );
            ASSERT_TRUE( MakeNestedZip( s.directory + "/original/VendorN/Adopted/Outer.zip", s.directory + "/scratch" ) );
            CAssetStorageScanReport report;
            ASSERT_TRUE( ASSETSTORE_STATUS_OK == s.Scan( report ) && 1 == report.adopted && 0 == report.failed );
            const CAssetPackRecord adopted = PackOfFolder( s.store, "VendorN/Adopted" );
            TAssetRecordVector assets;
            ASSERT_TRUE( ASSETSTORE_STATUS_OK == s.store.GetAssets( adopted.m_packId, assets ) && 5 == assets.size() );
            ASSERT_TRUE( 1 == adopted.m_fileCount );
            const CAssetRecord* deep = FindAssetByPath( assets, "original/Outer.zip/Nested/inner.zip/SM_Deep_01.fbx" );
            ASSERT_TRUE( GUCEF_NULL != deep && GUCEF_NULL != FindAssetByPath( assets, "original/Outer.zip/Nested/inner.zip/SM_Deeper_01.fbx" ) );
            CDynamicBuffer content;
            content.Append( "content of SM_Deep_01.fbx", 25 );
            ASSERT_TRUE( GUCEF_NULL != deep && Sha256Of( content ) == deep->m_digest && 25 == deep->m_sizeBytes );

            // an ingest of a download with the same archive: placed, the same paths
            vfs.CreateDir( s.root + "/staging/dl" );
            ASSERT_TRUE( MakeNestedZip( s.directory + "/staging/dl/Bundle.zip", s.directory + "/scratch" ) );
            CAssetIngestRequest download = DiskRequest( s.root + "/staging/dl", "original" );
            download.sourceId = "somestore";
            download.item.providerId = "somestore";
            download.item.itemId = "bundle";
            download.item.title = "Bundle";
            download.item.licenceName = "CC0";
            download.duplicatePolicy = "keep";
            CAssetIngestResult ingested;
            ASSERT_TRUE( ASSETSTORE_STATUS_OK == s.store.Ingest( download, ingested ) );
            ASSERT_TRUE( ASSETSTORE_STATUS_OK == s.store.GetAssets( ingested.packId, assets ) && 5 == assets.size() );
            deep = FindAssetByPath( assets, "original/Bundle.zip/Nested/inner.zip/SM_Deep_01.fbx" );
            ASSERT_TRUE( GUCEF_NULL != deep && Sha256Of( content ) == deep->m_digest );
            ASSERT_TRUE( ASSETSTORE_STATUS_OK == s.Scan( report ) && IsUntouched( report ) );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END;

    GUCEF_TESTFW_TESTCASE( ( fixture.label + ": nested archives: the first scan of a catalogue without records for the members of inner archives changes nothing; they come when the outer archive changes" ).C_String() )
        try
        {
            CScanStore s( fixture, "nestedupgrade" );
            ASSERT_TRUE( s.opened && zips );
            vfs.CreateDir( s.root + "/original/VendorN/Older" );
            vfs.CreateDir( s.root + "/scratch" );
            const CString outer = s.directory + "/original/VendorN/Older/Outer.zip";
            ASSERT_TRUE( MakeNestedZip( outer, s.directory + "/scratch" ) );
            WriteText( s.Original( "VendorN/Older/readme.txt" ), "notes" );
            CAssetStorageScanReport report;
            ASSERT_TRUE( ASSETSTORE_STATUS_OK == s.Scan( report ) && 1 == report.adopted );
            const CString packId = PackOfFolder( s.store, "VendorN/Older" ).m_packId;
            UInt32 forgotten = 0;
            ASSERT_TRUE( ForgetNestedMembers( s.store, packId, forgotten ) && 2 == forgotten );
            ForgetScanRows( s.store );
            const CString before = CatalogueRows( s.store );
            for ( UInt32 run=0; run<2; ++run )
            {
                ASSERT_TRUE( ASSETSTORE_STATUS_OK == s.Scan( report ) );
                ASSERT_TRUE( IsUntouched( report ) && 0 == report.differs && before == CatalogueRows( s.store ) );
            }

            // another file of the pack changes: the archive is not opened, nothing comes of its members
            WriteText( s.Original( "VendorN/Older/readme.txt" ), "longer notes" );
            ASSERT_TRUE( ASSETSTORE_STATUS_OK == s.Scan( report ) && 1 == report.updated && 1 == report.filesChanged && 1 == report.filesHashed );
            TAssetRecordVector assets;
            ASSERT_TRUE( ASSETSTORE_STATUS_OK == s.store.GetAssets( packId, assets ) && 4 == assets.size() );

            // the outer archive is another one: what is in it at every level is taken in
            MT::ThreadDelay( 1100 );
            ASSERT_TRUE( MakeZip( s.directory + "/scratch/inner.zip", "SM_Deep_01.fbx", "SM_Newest_01.fbx" ) );
            CString::StringVector names;
            GUCEF::vector< CDynamicBuffer > contents( 1 );
            names.push_back( "Nested/inner.zip" );
            ASSERT_TRUE( contents[ 0 ].LoadContentFromFile( s.directory + "/scratch/inner.zip" ) );
            ASSERT_TRUE( WriteZipFile( outer, names, contents ) );
            ASSERT_TRUE( ASSETSTORE_STATUS_OK == s.Scan( report ) && 1 == report.updated && 0 == report.failed );
            ASSERT_TRUE( ASSETSTORE_STATUS_OK == s.store.GetAssets( packId, assets ) && 6 == assets.size() );
            const CAssetRecord* newest = FindAssetByPath( assets, "original/Outer.zip/Nested/inner.zip/SM_Newest_01.fbx" );
            const CAssetRecord* gone = FindAssetByPath( assets, "original/Outer.zip/SM_Outer_01.fbx" );
            ASSERT_TRUE( GUCEF_NULL != newest && GUCEF_NULL != FindAssetByPath( assets, "original/Outer.zip/Nested/inner.zip/SM_Deep_01.fbx" ) );
            ASSERT_TRUE( GUCEF_NULL != gone && !gone->m_files.empty() && "missing" == gone->m_files[ 0 ].role );
            ASSERT_TRUE( 2 == PackOfId( s.store, packId ).m_fileCount );
            ASSERT_TRUE( ASSETSTORE_STATUS_OK == s.Scan( report ) && IsUntouched( report ) );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END;

    GUCEF_TESTFW_TESTCASE( ( fixture.label + ": nested archives: archives are opened to a depth of eight inside each other; a deeper one is an asset that is not opened, and the pack says so" ).C_String() )
        try
        {
            CScanStore s( fixture, "nesteddepth" );
            ASSERT_TRUE( s.opened && zips );
            const CString incoming = s.root + "/incoming/Deep";
            vfs.CreateDir( incoming );
            vfs.CreateDir( s.root + "/scratch" );
            ASSERT_TRUE( MakeZipChain( s.directory + "/incoming/Deep/level1.zip", s.directory + "/scratch", 1, 10 ) );
            // the members are reached through the mounts of the archives around them, also where the VFS opens none by itself
            CNoOnDemandArchivesScope noOnDemand;
            CAssetIngestResult result;
            ASSERT_TRUE( ASSETSTORE_STATUS_OK == s.store.Ingest( DiskRequest( incoming, "original" ), result ) );
            TAssetRecordVector assets;
            ASSERT_TRUE( ASSETSTORE_STATUS_OK == s.store.GetAssets( result.packId, assets ) );
            // level1.zip, the model of each of the eight archives that are opened and the zip inside each of them
            ASSERT_TRUE( 17 == assets.size() );
            CString path = "original/level1.zip";
            for ( UInt32 level=2; level<=9; ++level )
                path += "/level" + ToString( level ) + ".zip";
            const CString::StringVector problems = result.problems;
            ASSERT_TRUE( GUCEF_NULL != FindAssetByPath( assets, path ) && GUCEF_NULL == FindAssetByPath( assets, path + "/SM_Level9_01.fbx" ) );
            const CAssetRecord* deepest = FindAssetByPath( assets, path.CutChars( CString( "/level9.zip" ).Length(), false ) + "/SM_Level8_01.fbx" );
            CDynamicBuffer content;
            content.Append( "the model of level 8", 20 );
            ASSERT_TRUE( GUCEF_NULL != deepest && Sha256Of( content ) == deepest->m_digest );
            bool told = false;
            for ( size_t p=0; p<problems.size(); ++p )
                told = told || problems[ p ].HasSubstr( "level9.zip is not opened: archives are opened to a depth of 8", true ) >= 0;
            ASSERT_TRUE( told );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END;
}

void
RunServiceTests( SScanFixture& fixture, CScanProbeAnalyzer& probe )
{
    VFS::CVFS& vfs = VFS::CVfsGlobal::Instance()->GetVfs();
    const CString area = "service";
    const CString root = fixture.base + "/" + area;
    MountFreshDirectory( fixture.label + "_" + area, root );
    CTestConverterHook hook;
    hook.SetIndexMode( CTestConverterHook::INDEX_BUILD );
    CString error;
    TAssetStoreServicePtr servicePtr = CAssetStoreGlobal::Instance()->CreateService( MakeScanConfig( fixture, area, hook ), error );
    const bool opened = !servicePtr.IsNULL() && ASSETSTORE_STATUS_OK == servicePtr->Open();
    GUCEF_TESTFW_TESTCASE( ( fixture.label + ": service: the service of the scan cases opens; without a schedule and a scan at the start it has no scheduler of scans" ).C_String() )
        ASSERT_TRUE( opened );
        ASSERT_TRUE( opened && static_cast< CLocalAssetStoreService& >( *servicePtr ).GetScanScheduler().IsNULL() );
    GUCEF_TESTFW_TESTCASE_END;
    if ( !opened )
        return;
    CIAssetStoreService& service = *servicePtr;
    CLocalAssetStoreService& local = static_cast< CLocalAssetStoreService& >( service );
    CPrimaryAssetStore& store = *local.GetPrimaryStore();
    CString packId;

    GUCEF_TESTFW_TESTCASE( ( fixture.label + ": service: a scan started by hand is a job with a report; the catalogue journal says the pack was added; only one scan runs at a time" ).C_String() )
        try
        {
            WriteText( root + "/original/V/First/probe_First.fbx", "triangles=1;vertices=3" );
            const UInt64 revision = local.GetCatalogueRevision();
            probe.SetHold( true );
            CAssetServiceResult started;
            const TAssetStoreStatus status = service.StartPipelineJob( CString::Empty, ScanRequest(), started );
            CAssetServiceResult second;
            const TAssetStoreStatus again = service.StartPipelineJob( CString::Empty, ScanRequest(), second );
            probe.SetHold( false );
            ASSERT_TRUE( ASSETSTORE_STATUS_OK == status && ASSETSTORE_STATUS_ALREADY_EXISTS == again && second.id == started.id );
            CAssetJobEntry job;
            ASSERT_TRUE( WaitForJob( service, started.id, job ) && ASSETJOB_STATE_DONE == job.state && "scan" == job.subKind );
            CAssetServiceDocument result;
            ASSERT_TRUE( ASSETSTORE_STATUS_OK == service.GetJobResult( started.id, CString::Empty, CString::Empty, 0, result ) );
            ASSERT_TRUE( 1 == ResultCount( result, "adopted" ) && 0 == ResultCount( result, "failed" ) && GUCEF_NULL != result.document.FindChild( "items" ) );
            packId = PackOfFolder( store, "V/First" ).m_packId;
            ASSERT_TRUE( !packId.IsNULLOrEmpty() );
            CAssetCatalogueChangePage changes;
            ASSERT_TRUE( ASSETSTORE_STATUS_OK == service.GetCatalogueChanges( revision, 100, changes ) );
            bool added = false;
            for ( size_t c=0; c<changes.entries.size(); ++c )
                for ( size_t i=0; ASSETCHANGE_PACK_ADDED == changes.entries[ c ].kind && i<changes.entries[ c ].ids.size(); ++i )
                    added = added || changes.entries[ c ].ids[ i ] == packId;
            ASSERT_TRUE( added );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END;

    GUCEF_TESTFW_TESTCASE( ( fixture.label + ": service: a scan can be cancelled and resumed; the pack it was adopting leaves nothing half done" ).C_String() )
        try
        {
            WriteText( root + "/original/V/Second/probe_Second.fbx", "triangles=2;vertices=4" );
            WriteText( root + "/original/V/Third/probe_Third.fbx", "triangles=3;vertices=5" );
            const TSnapshot before = Snapshot( root + "/original" );
            const UInt32 analysed = probe.GetAnalysedCount();
            probe.SetHold( true );
            CAssetServiceResult started;
            ASSERT_TRUE( ASSETSTORE_STATUS_OK == service.StartPipelineJob( CString::Empty, ScanRequest(), started ) );
            for ( UInt32 waited=0; waited<20000 && probe.GetAnalysedCount() == analysed; waited+=10 )
                PumpFor( 10 );
            CAssetServiceResult control;
            const TAssetStoreStatus cancel = service.ControlJob( CString::Empty, started.id, ASSETJOB_ACTION_CANCEL, control );
            probe.SetHold( false );
            CAssetJobEntry job;
            ASSERT_TRUE( ASSETSTORE_STATUS_OK == cancel && WaitForJob( service, started.id, job ) && ASSETJOB_STATE_CANCELLED == job.state );
            ASSERT_TRUE( PackOfFolder( store, "V/Second" ).m_packId.IsNULLOrEmpty() && PackOfFolder( store, "V/Third" ).m_packId.IsNULLOrEmpty() );
            ASSERT_TRUE( before == Snapshot( root + "/original" ) );
            ASSERT_TRUE( job.IsActionAvailable( ASSETJOB_ACTION_RESUME ) );
            ASSERT_TRUE( ASSETSTORE_STATUS_OK == service.ControlJob( CString::Empty, started.id, ASSETJOB_ACTION_RESUME, control ) );
            ASSERT_TRUE( WaitForJob( service, control.id, job ) && ASSETJOB_STATE_DONE == job.state );
            ASSERT_TRUE( !PackOfFolder( store, "V/Second" ).m_packId.IsNULLOrEmpty() && !PackOfFolder( store, "V/Third" ).m_packId.IsNULLOrEmpty() );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END;

    GUCEF_TESTFW_TESTCASE( ( fixture.label + ": service: a scan and the reprocessing jobs of a pack take turns: a job waits for the pack the scan holds, the scan waits for a job that runs" ).C_String() )
        try
        {
            ASSERT_TRUE( !packId.IsNULLOrEmpty() );
            ASSERT_TRUE( CIAssetStorageScanObserver::PACK_HELD == local.TryHoldPackForScan( packId ) );
            CAssetReprocessRequest spec;
            spec.operation = CAssetPipelineOperations::PackRegenerateIntermediate;
            spec.packId = packId;
            CAssetPipelineRequest request;
            spec.ToRequest( request );
            CAssetServiceResult started;
            const TAssetStoreStatus status = service.StartPipelineJob( CString::Empty, request, started );
            CAssetJobEntry job;
            PumpFor( 200 );
            const bool waited = ASSETSTORE_STATUS_OK == service.GetJob( started.id, job ) && !job.IsEnded() && job.stateText == "waiting for pack";
            local.ReleasePackFromScan( packId );
            ASSERT_TRUE( ASSETSTORE_STATUS_OK == status && waited );
            ASSERT_TRUE( WaitForJob( service, started.id, job ) && ASSETJOB_STATE_DONE == job.state );

            hook.SetHold( true );
            const bool second = ASSETSTORE_STATUS_OK == service.StartPipelineJob( CString::Empty, request, started );
            for ( UInt32 w=0; w<20000 && 0 == hook.GetActiveCount(); w+=10 )
                PumpFor( 10 );
            const bool busy = CIAssetStorageScanObserver::PACK_BUSY_RUNNING == local.TryHoldPackForScan( packId );
            CAssetServiceResult scanStarted;
            const bool scanning = ASSETSTORE_STATUS_OK == service.StartPipelineJob( CString::Empty, ScanRequest(), scanStarted );
            PumpFor( 500 );
            CAssetJobEntry scanJob;
            const bool scanWaits = ASSETSTORE_STATUS_OK == service.GetJob( scanStarted.id, scanJob ) && !scanJob.IsEnded();
            hook.SetHold( false );
            ASSERT_TRUE( second && busy && scanning && scanWaits );
            ASSERT_TRUE( WaitForJob( service, started.id, job ) && WaitForJob( service, scanStarted.id, scanJob ) && ASSETJOB_STATE_DONE == scanJob.state );
            CAssetServiceDocument result;
            ASSERT_TRUE( ASSETSTORE_STATUS_OK == service.GetJobResult( scanStarted.id, CString::Empty, CString::Empty, 0, result ) );
            ASSERT_TRUE( 0 == ResultCount( result, "busy" ) && 3 == ResultCount( result, "packs" ) && 0 == ResultCount( result, "failed" ) );
        }
        catch ( ... )
        {
            hook.SetHold( false );
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END;

    GUCEF_TESTFW_TESTCASE( ( fixture.label + ": service: the settings of the scan and the licences change at run time and are audited; the schedule is a cron expression whose job starts a scan; the bypass is off by default" ).C_String() )
        try
        {
            CString value;
            ASSERT_TRUE( local.GetSettingValue( "licence.bypassStoreRestrictions", value ) && "false" == value );
            ASSERT_TRUE( local.GetSettingValue( "licence.manualDefaultClass", value ) && "owned" == value );
            ASSERT_TRUE( local.GetSettingValue( "scan.settleSeconds", value ) && "0" == value );
            ASSERT_TRUE( "0 * * * *" == CAssetStorageScanSettings().schedule && CAssetStorageScanSettings().atStart );
            CAssetSettingsRequest request;
            CAssetSettingsChangeResult changed;
            request.values[ "scan.schedule" ] = "not a schedule";
            ASSERT_TRUE( ASSETSTORE_STATUS_INVALID_ARGUMENT == service.SetSettings( CString::Empty, request, changed ) );
            request.values.clear();
            request.values[ "licence.manualDefaultClass" ] = "no-such-class";
            ASSERT_TRUE( ASSETSTORE_STATUS_INVALID_ARGUMENT == service.SetSettings( CString::Empty, request, changed ) );
            request.values.clear();
            request.values[ "scan.schedule" ] = "0 3 * * *";
            request.values[ "licence.bypassStoreRestrictions" ] = "true";
            ASSERT_TRUE( ASSETSTORE_STATUS_OK == service.SetSettings( CString::Empty, request, changed ) );
            ASSERT_TRUE( store.GetLicenceSettings().bypassStoreRestrictions && store.IsLicenceBypassed( "somestore" ) && !store.IsLicenceBypassed( "disk" ) );
            CAssetServiceDocument audit;
            ASSERT_TRUE( ASSETSTORE_STATUS_OK == service.GetAuditRecords( CString::Empty, 100, audit ) );
            CString auditText;
            ASSERT_TRUE( CAssetStoreJson::ToText( audit.document, auditText ) && auditText.HasSubstr( "licence.bypassStoreRestrictions" ) >= 0 );
            JobSchedulerPtr scheduler = local.GetScanScheduler();
            ASSERT_TRUE( !scheduler.IsNULL() );
            CJobDefinition definition;
            ASSERT_TRUE( !scheduler.IsNULL() && scheduler->GetJobDefinition( CLocalAssetStoreService::ScanScheduleJobId, definition ) );
            if ( !scheduler.IsNULL() )
            {
                WriteText( root + "/original/V/Scheduled/probe_Scheduled.fbx", "triangles=4;vertices=6" );
                const UInt32 ended = CountScanJobs( service, true );
                scheduler->RunNowAsync( CLocalAssetStoreService::ScanScheduleJobId, "test" );
                ASSERT_TRUE( WaitForScanJobs( service, ended + 1, 30000 ) );
                ASSERT_TRUE( !PackOfFolder( store, "V/Scheduled" ).m_packId.IsNULLOrEmpty() );
            }
            request.values.clear();
            request.values[ "scan.schedule" ] = CString::Empty;
            ASSERT_TRUE( ASSETSTORE_STATUS_OK == service.SetSettings( CString::Empty, request, changed ) );
            ASSERT_TRUE( !scheduler.IsNULL() && !scheduler->GetJobDefinition( CLocalAssetStoreService::ScanScheduleJobId, definition ) );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END;
    service.Close();

    GUCEF_TESTFW_CLASSIFIED_TESTCASE( ( fixture.label + ": service: a service that closes while a scan runs stops it without half done packs; the next start scans by itself shortly after it opens and finishes the work" ).C_String(), ASSETSTORETEST::VfsTablesTraits( fixture.label ) )
        try
        {
            for ( UInt32 p=0; p<6; ++p )
                WriteText( root + "/original/Restart/Pack" + ToString( p ) + "/probe_Restart" + ToString( p ) + ".fbx", "triangles=9;vertices=" + ToString( p + 3 ) );
            const TSnapshot before = Snapshot( root + "/original" );
            TAssetStoreServicePtr first = CAssetStoreGlobal::Instance()->CreateService( MakeScanConfig( fixture, area, hook ), error );
            ASSERT_TRUE( !first.IsNULL() && ASSETSTORE_STATUS_OK == first->Open() );
            const UInt32 analysed = probe.GetAnalysedCount();
            probe.SetDelayMs( 150 );
            CAssetServiceResult started;
            const bool running = ASSETSTORE_STATUS_OK == first->StartPipelineJob( CString::Empty, ScanRequest(), started );
            for ( UInt32 waited=0; waited<20000 && probe.GetAnalysedCount() < analysed + 2; waited+=5 )
                PumpFor( 5 );
            first->Close();
            probe.SetDelayMs( 0 );
            ASSERT_TRUE( running && probe.GetAnalysedCount() < analysed + 6 );

            CAssetStoreServiceConfig config = MakeScanConfig( fixture, area, hook );
            config.scan.atStart = true;
            TAssetStoreServicePtr second = CAssetStoreGlobal::Instance()->CreateService( config, error );
            ASSERT_TRUE( !second.IsNULL() && ASSETSTORE_STATUS_OK == second->Open() );
            CLocalAssetStoreService& reopened = static_cast< CLocalAssetStoreService& >( *second );
            CPrimaryAssetStore& after = *reopened.GetPrimaryStore();
            UInt32 half = 0;
            UInt32 adopted = 0;
            CDataTableQuery query;
            CAssetCatalogue::TRowVector rows;
            ASSERT_TRUE( ASSETSTORE_STATUS_OK == after.GetCatalogue().SelectAll( "packs", rows ) );
            for ( size_t r=0; r<rows.size(); ++r )
            {
                if ( CAssetCatalogue::GetText( rows[ r ], "root_path" ).HasSubstr( "layout2:Restart/" ) < 0 )
                    continue;
                ++adopted;
                if ( !AssetPackStateIsIngested( CAssetCatalogue::GetText( rows[ r ], "state" ) ) )
                    ++half;
            }
            ASSERT_TRUE( 0 == half && adopted < 6 );
            ASSERT_TRUE( WaitForScanJobs( *second, 1, CLocalAssetStoreService::ScanAtStartDelayMs + 30000 ) );
            for ( UInt32 p=0; p<6; ++p )
                ASSERT_TRUE( AssetPackStateIsIngested( PackOfFolder( after, "Restart/Pack" + ToString( p ) ).m_state ) && !PackOfFolder( after, "Restart/Pack" + ToString( p ) ).m_packId.IsNULLOrEmpty() );
            ASSERT_TRUE( before == Snapshot( root + "/original" ) );
            second->Close();
        }
        catch ( ... )
        {
            probe.SetDelayMs( 0 );
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END;
    UnmountDirectory( fixture.label + "_" + area );
}

/*-------------------------------------------------------------------------*/

void
RunRemoteTests( SScanFixture& fixture )
{
    const CString area = "remote";
    const CString root = fixture.base + "/" + area;
    MountFreshDirectory( fixture.label + "_" + area, root );
    CTestConverterHook hook;
    {
        CRemoteAssetStoreWorld world( "scan_" + fixture.label );
        world.bindingSettings.roles.insert( "mcp" );
        world.bindingSettings.roles.insert( "viewer" );
        CString error;
        const bool started = world.StartServer( MakeScanConfig( fixture, area, hook ), error );
        TAssetStoreServicePtr ownerPtr;
        TAssetStoreServicePtr mcpPtr;
        TAssetStoreServicePtr viewerPtr;
        if ( started )
        {
            ownerPtr = world.MakeClient( "scan-owner", error );
            CString::StringSet mcpRoles;
            mcpRoles.insert( "mcp" );
            mcpPtr = world.MakeClient( "scan-mcp", error, &mcpRoles, false );
            CString::StringSet viewerRoles;
            viewerRoles.insert( "viewer" );
            viewerPtr = world.MakeClient( "scan-viewer", error, &viewerRoles, false );
        }
        const bool connected = started && !ownerPtr.IsNULL() && !mcpPtr.IsNULL() && !viewerPtr.IsNULL() &&
                               ASSETSTORE_STATUS_OK == ownerPtr->Open() && ASSETSTORE_STATUS_OK == mcpPtr->Open() && ASSETSTORE_STATUS_OK == viewerPtr->Open();

        GUCEF_TESTFW_TESTCASE( ( fixture.label + ": remote: the owner device scans the storage of the server and gets the report; a machine device and a viewer device may not start or control a scan" ).C_String() )
            try
            {
                ASSERT_TRUE( connected );
                if ( connected )
                {
                    WriteText( root + "/original/V/Remote/SM_Remote_01.fbx", "triangles=2;vertices=3" );
                    ASSERT_TRUE( WriteStorePack( root, "somestore.example/Remote Bought", "pkremote0001" ) );
                    CAssetServiceResult denied;
                    ASSERT_TRUE( ASSETSTORE_STATUS_OK != mcpPtr->StartPipelineJob( CString::Empty, ScanRequest(), denied ) );
                    ASSERT_TRUE( ASSETSTORE_STATUS_OK != viewerPtr->StartPipelineJob( CString::Empty, ScanRequest(), denied ) );
                    CAssetServiceResult result;
                    ASSERT_TRUE( ASSETSTORE_STATUS_OK == ownerPtr->StartPipelineJob( CString::Empty, ScanRequest(), result ) );
                    CAssetJobEntry job;
                    ASSERT_TRUE( WaitForJob( *ownerPtr, result.id, job ) && ASSETJOB_STATE_DONE == job.state );
                    CAssetServiceDocument report;
                    ASSERT_TRUE( ASSETSTORE_STATUS_OK == ownerPtr->GetJobResult( result.id, CString::Empty, CString::Empty, 0, report ) && 2 == ResultCount( report, "adopted" ) );
                    CAssetServiceResult control;
                    ASSERT_TRUE( ASSETSTORE_STATUS_OK != mcpPtr->ControlJob( CString::Empty, result.id, ASSETJOB_ACTION_REMOVE, control ) );
                    CAssetSettingsRequest change;
                    change.values[ "licence.bypassStoreRestrictions" ] = "true";
                    CAssetSettingsChangeResult changed;
                    ASSERT_TRUE( ASSETSTORE_STATUS_OK != mcpPtr->SetSettings( CString::Empty, change, changed ) );
                    ASSERT_TRUE( ASSETSTORE_STATUS_OK == ownerPtr->SetSettings( CString::Empty, change, changed ) );

                    // with the setting on, what the owner asks for passes over a licence refusal; what a machine asks for does not
                    CAssetConversionJobRequest conversion;
                    conversion.packId = "pkremote0001";
                    conversion.force = true;
                    CAssetServiceResult queued;
                    ASSERT_TRUE( ASSETSTORE_STATUS_OK == ownerPtr->RequestConversion( CString::Empty, conversion, queued ) );
                    CAssetJobEntry converted;
                    ASSERT_TRUE( WaitForJob( *ownerPtr, queued.id, converted ) && ASSETJOB_STATE_DONE == converted.state );
                    ASSERT_TRUE( hook.GetLastRequest().bypassLicence );
                    CAssetServiceResult byMachine;
                    if ( ASSETSTORE_STATUS_OK == mcpPtr->RequestConversion( CString::Empty, conversion, byMachine ) )
                    {
                        CAssetJobEntry machineJob;
                        ASSERT_TRUE( WaitForJob( *ownerPtr, byMachine.id, machineJob ) && ASSETJOB_STATE_DONE == machineJob.state );
                        ASSERT_FALSE( hook.GetLastRequest().bypassLicence );
                    }
                }
            }
            catch ( ... )
            {
                ERRORHERE;
            }
        GUCEF_TESTFW_TESTCASE_END;
        if ( !ownerPtr.IsNULL() )
            ownerPtr->Close();
        if ( !mcpPtr.IsNULL() )
            mcpPtr->Close();
        if ( !viewerPtr.IsNULL() )
            viewerPtr->Close();
        world.StopServer();
    }
    UnmountDirectory( fixture.label + "_" + area );
}

/*-------------------------------------------------------------------------*/

/**
 *  A task of the task manager that takes a lock and holds it until it is told to let go: another thread that stalls while
 *  it holds a lock the scan needs (a main thread that is busy for a minute, a long write)
 */
class CLockHolderTask : public CTaskConsumer
{
    public:

    static const CString TaskType;

    explicit CLockHolderTask( MT::CMutex& heldLock )
        : CTaskConsumer()
        , m_heldLock( heldLock )
        , m_stateLock()
        , m_holding( false )
        , m_release( false )
        , m_ended( false )
    {
    }

    virtual ~CLockHolderTask() GUCEF_VIRTUAL_OVERRIDE {}

    virtual CString GetType( void ) const GUCEF_VIRTUAL_OVERRIDE { return TaskType; }
    virtual const CString& GetClassTypeName( void ) const GUCEF_VIRTUAL_OVERRIDE { return TaskType; }

    virtual bool OnTaskCycle( CTaskPtr task ) GUCEF_VIRTUAL_OVERRIDE
    {
        bool holding = false;
        bool release = false;
        {
            MT::CScopeMutex lock( m_stateLock );
            holding = m_holding;
            release = m_release;
        }
        if ( !holding && !release )
        {
            m_heldLock.Lock( GUCEF_MT_INFINITE_LOCK_TIMEOUT );
            MT::CScopeMutex lock( m_stateLock );
            m_holding = true;
            return false;
        }
        if ( release )
            return true;                // let go of in OnTaskEnded(), on this thread
        RequestTaskCycleDelayInMs( 2 );
        return false;
    }

    virtual void OnTaskEnded( CTaskPtr task, bool wasForced ) GUCEF_VIRTUAL_OVERRIDE
    {
        {
            MT::CScopeMutex lock( m_stateLock );
            if ( m_holding )
                m_heldLock.Unlock();
            m_holding = false;
            m_ended = true;
        }
        CTaskConsumer::OnTaskEnded( task, wasForced );
    }

    bool IsHolding( void ) const { MT::CScopeMutex lock( m_stateLock ); return m_holding; }
    bool HasEnded( void ) const { MT::CScopeMutex lock( m_stateLock ); return m_ended; }
    void Release( void ) { MT::CScopeMutex lock( m_stateLock ); m_release = true; }

    private:

    MT::CMutex& m_heldLock;
    MT::CMutex m_stateLock;
    bool m_holding;
    bool m_release;
    bool m_ended;
};

const CString CLockHolderTask::TaskType = "AssetStoreTestLockHolder";

typedef CTSharedPtr< CLockHolderTask, MT::CMutex > TLockHolderTaskPtr;

/** Starts a task that holds the lock; true once it holds it */
bool
StartLockHolder( MT::CMutex& heldLock, TLockHolderTaskPtr& holder )
{
    ThreadPoolPtr pool = CCoreGlobal::Instance()->GetTaskManager().GetOrCreateThreadPool( "AssetStoreScanLockHolder" );
    if ( pool.IsNULL() )
        return false;
    holder = TLockHolderTaskPtr( GUCEF_NEW CLockHolderTask( heldLock ) );
    if ( pool->StartTaskWithConsumer( holder ).HasNoFuture() )
        return false;
    for ( UInt32 waited=0; waited<20000 && !holder->IsHolding(); waited+=2 )
        MT::ThreadDelay( 2 );
    return holder->IsHolding();
}

/** Lets go of the lock and waits for the task to end */
bool
StopLockHolder( TLockHolderTaskPtr& holder )
{
    if ( holder.IsNULL() )
        return true;
    holder->Release();
    for ( UInt32 waited=0; waited<20000 && !holder->HasEnded(); waited+=2 )
        MT::ThreadDelay( 2 );
    return holder->HasEnded();
}

/** Waits, pumping, until the job says it waits for a busy lock or ends */
bool
WaitForLockRetry( CIAssetStoreService& service, const CString& jobId, CAssetJobEntry& job )
{
    for ( UInt32 waited=0; waited<30000; waited+=5 )
    {
        if ( ASSETSTORE_STATUS_OK == service.GetJob( jobId, job ) && ( job.IsEnded() || job.message.HasSubstr( "runs again" ) >= 0 ) )
            return !job.IsEnded();
        PumpFor( 5 );
    }
    return false;
}

/**
 *  A converter that has jobs of the pipeline and stalls in them: an operation waits a short while for a lock that a test
 *  holds. Its index build can have the index lock of the store taken, once, so that the write after it stalls
 */
class CStallingConverterHook : public CTestConverterHook
{
    public:

    CStallingConverterHook( void )
        : CTestConverterHook()
        , operationLock()
        , operationCalls( 0 )
        , lockToTake( GUCEF_NULL )
        , holder()
        , taken( false )
    {
    }

    virtual bool SupportsPipelineOperation( const CString& operation ) const GUCEF_VIRTUAL_OVERRIDE
    {
        return CAssetPipelineOperations::ConvertPack == operation || CAssetPipelineOperations::ConvertFile == operation;
    }

    virtual TAssetStoreStatus RunPipelineOperation( const CAssetPipelineRequest& request, CIAssetConversionObserver* observer, CAssetServiceDocument& result ) GUCEF_VIRTUAL_OVERRIDE
    {
        ++operationCalls;
        MT::CScopeMutex lock( operationLock, 50 );
        result.message = "the operation ran";
        return ASSETSTORE_STATUS_OK;
    }

    virtual TAssetStoreStatus BuildPackIndex( const CAssetPackIndexRequest& request, CAssetPackIndexOutcome& outcome ) GUCEF_VIRTUAL_OVERRIDE
    {
        const TAssetStoreStatus status = CTestConverterHook::BuildPackIndex( request, outcome );
        if ( GUCEF_NULL != lockToTake && !taken )
            taken = StartLockHolder( *lockToTake, holder );
        return status;
    }

    MT::CMutex operationLock;
    UInt32 operationCalls;
    MT::CMutex* lockToTake;     /**< GUCEF_NULL: the index build takes no lock */
    TLockHolderTaskPtr holder;
    bool taken;
};

CAssetPipelineRequest
IndexRequest( const CString& packId, const char* argument )
{
    CAssetPipelineRequest request;
    request.operation = CAssetPipelineOperations::IndexPack;
    request.packId = packId;
    if ( GUCEF_NULL != argument )
        request.arguments.SetAttribute( argument, true );
    return request;
}

CAssetPipelineRequest
ReprocessJobRequest( const CString& operation, const CString& packId )
{
    CAssetReprocessRequest spec;
    spec.operation = operation;
    spec.packId = packId;
    CAssetPipelineRequest request;
    spec.ToRequest( request );
    return request;
}

/** Starts the job while the lock is held, sees it wait to run again, lets go of the lock and waits for its end */
bool
RunThroughStall( CIAssetStoreService& service, const CAssetPipelineRequest& request, MT::CMutex& heldLock, CAssetJobEntry& job )
{
    TLockHolderTaskPtr holder;
    if ( !StartLockHolder( heldLock, holder ) )
        return false;
    CAssetServiceResult started;
    const bool queued = ASSETSTORE_STATUS_OK == service.StartPipelineJob( CString::Empty, request, started );
    const bool waits = queued && WaitForLockRetry( service, started.id, job );
    if ( !StopLockHolder( holder ) || !waits )
        return false;
    return WaitForJob( service, started.id, job, 30000 );
}

/** Starts the job while the lock is held and waits for its end, then lets go of the lock */
bool
RunIntoStall( CIAssetStoreService& service, const CAssetPipelineRequest& request, MT::CMutex& heldLock, CAssetJobEntry& job )
{
    TLockHolderTaskPtr holder;
    if ( !StartLockHolder( heldLock, holder ) )
        return false;
    CAssetServiceResult started;
    const bool queued = ASSETSTORE_STATUS_OK == service.StartPipelineJob( CString::Empty, request, started );
    const bool ended = queued && WaitForJob( service, started.id, job, 30000 );
    return StopLockHolder( holder ) && ended;
}

void
RunLockStallTests( SScanFixture& fixture )
{
    const CString area = "stall";
    const CString root = fixture.base + "/" + area;
    const CString directory = MountFreshDirectory( fixture.label + "_" + area, root );
    CStallingConverterHook hook;
    hook.SetIndexMode( CTestConverterHook::INDEX_BUILD );
    CAssetStoreServiceConfig config = MakeScanConfig( fixture, area, hook );
    config.scan.lockWaitMs = 100;           // the wait of the test: a lock held for longer is a stall
    config.scan.lockRetries = 3;
    config.scan.lockRetryDelayMs = 200;
    CString error;
    TAssetStoreServicePtr servicePtr = CAssetStoreGlobal::Instance()->CreateService( config, error );
    const bool opened = !servicePtr.IsNULL() && ASSETSTORE_STATUS_OK == servicePtr->Open();
    CString packId;
    GUCEF_TESTFW_TESTCASE( ( fixture.label + ": lock stall: the service of the cases opens and a first scan registers the pack" ).C_String() )
        try
        {
            ASSERT_TRUE( opened );
            if ( opened )
            {
                WriteText( root + "/original/V/Held/probe_Held.fbx", "triangles=1;vertices=3" );
                CAssetServiceResult started;
                ASSERT_TRUE( ASSETSTORE_STATUS_OK == servicePtr->StartPipelineJob( CString::Empty, ScanRequest(), started ) );
                CAssetJobEntry job;
                ASSERT_TRUE( WaitForJob( *servicePtr, started.id, job ) && ASSETJOB_STATE_DONE == job.state );
                packId = PackOfFolder( *static_cast< CLocalAssetStoreService& >( *servicePtr ).GetPrimaryStore(), "V/Held" ).m_packId;
                ASSERT_TRUE( !packId.IsNULLOrEmpty() );
            }
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END;
    if ( !opened || packId.IsNULLOrEmpty() )
    {
        if ( opened )
            servicePtr->Close();
        UnmountDirectory( fixture.label + "_" + area );
        return;
    }
    CIAssetStoreService& service = *servicePtr;
    CLocalAssetStoreService& local = static_cast< CLocalAssetStoreService& >( service );
    CPrimaryAssetStore& store = *local.GetPrimaryStore();

    GUCEF_TESTFW_TESTCASE( ( fixture.label + ": lock stall: a lock that another thread holds for longer than the wait of the scan delays the scan job: it pauses, says so, runs again and finishes once the lock is let go of" ).C_String() )
        TLockHolderTaskPtr holder;
        try
        {
            ForgetScanRows( store );            // the scan takes the record of the files again, under the index lock
            ASSERT_TRUE( StartLockHolder( store.GetIndexLock(), holder ) );
            CAssetServiceResult started;
            ASSERT_TRUE( ASSETSTORE_STATUS_OK == service.StartPipelineJob( CString::Empty, ScanRequest(), started ) );
            CAssetJobEntry job;
            const bool waits = WaitForLockRetry( service, started.id, job );
            ASSERT_TRUE( StopLockHolder( holder ) );
            ASSERT_TRUE( waits );
            ASSERT_TRUE( WaitForJob( service, started.id, job ) && ASSETJOB_STATE_DONE == job.state );
            CAssetServiceDocument result;
            ASSERT_TRUE( ASSETSTORE_STATUS_OK == service.GetJobResult( started.id, CString::Empty, CString::Empty, 0, result ) );
            ASSERT_TRUE( 0 == ResultCount( result, "failed" ) );
            CAssetCatalogue::TRowVector rows;
            ASSERT_TRUE( ASSETSTORE_STATUS_OK == store.GetCatalogue().SelectAll( "pack_scans", rows ) && !rows.empty() );
        }
        catch ( ... )
        {
            StopLockHolder( holder );
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END;

    GUCEF_TESTFW_CLASSIFIED_TESTCASE( ( fixture.label + ": lock stall: a lock that stays busy ends the scan job after the bounded runs again, with a message; the pack the scan held is let go of, so a job of the pack runs" ).C_String(), ASSETSTORETEST::VfsTablesTraits( fixture.label ) )
        TLockHolderTaskPtr holder;
        try
        {
            ForgetScanRows( store );
            ASSERT_TRUE( StartLockHolder( store.GetIndexLock(), holder ) );
            CAssetServiceResult started;
            ASSERT_TRUE( ASSETSTORE_STATUS_OK == service.StartPipelineJob( CString::Empty, ScanRequest(), started ) );
            CAssetJobEntry job;
            const bool ended = WaitForJob( service, started.id, job );
            ASSERT_TRUE( StopLockHolder( holder ) );
            ASSERT_TRUE( ended && ASSETJOB_STATE_FAILED == job.state && job.message.HasSubstr( "stayed busy" ) >= 0 );

            CAssetReprocessRequest spec;
            spec.operation = CAssetPipelineOperations::PackRegenerateIntermediate;
            spec.packId = packId;
            CAssetPipelineRequest request;
            spec.ToRequest( request );
            CAssetServiceResult reprocess;
            ASSERT_TRUE( ASSETSTORE_STATUS_OK == service.StartPipelineJob( CString::Empty, request, reprocess ) );
            ASSERT_TRUE( WaitForJob( service, reprocess.id, job, 30000 ) && ASSETJOB_STATE_DONE == job.state );
        }
        catch ( ... )
        {
            StopLockHolder( holder );
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END;

    GUCEF_TESTFW_TESTCASE( ( fixture.label + ": lock stall: a scan job that waits to run again after a busy lock can be cancelled" ).C_String() )
        TLockHolderTaskPtr holder;
        try
        {
            ForgetScanRows( store );
            ASSERT_TRUE( StartLockHolder( store.GetIndexLock(), holder ) );
            CAssetServiceResult started;
            ASSERT_TRUE( ASSETSTORE_STATUS_OK == service.StartPipelineJob( CString::Empty, ScanRequest(), started ) );
            CAssetJobEntry job;
            const bool waits = WaitForLockRetry( service, started.id, job );
            CAssetServiceResult control;
            const TAssetStoreStatus cancel = service.ControlJob( CString::Empty, started.id, ASSETJOB_ACTION_CANCEL, control );
            const bool ended = WaitForJob( service, started.id, job );
            ASSERT_TRUE( StopLockHolder( holder ) );
            ASSERT_TRUE( waits && ASSETSTORE_STATUS_OK == cancel );
            ASSERT_TRUE( ended && ASSETJOB_STATE_CANCELLED == job.state );
        }
        catch ( ... )
        {
            StopLockHolder( holder );
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END;

    GUCEF_TESTFW_CLASSIFIED_TESTCASE( ( fixture.label + ": lock stall: an index job waits out a busy lock and finishes, for one pack and for the packs of the storage; a lock that stays busy ends it with a message" ).C_String(), ASSETSTORETEST::VfsTablesTraits( fixture.label ) )
        try
        {
            CAssetJobEntry job;
            ASSERT_TRUE( RunThroughStall( service, IndexRequest( packId, GUCEF_NULL ), store.GetIndexLock(), job ) && ASSETJOB_STATE_DONE == job.state );
            ASSERT_TRUE( RunThroughStall( service, IndexRequest( CString::Empty, "missing" ), store.GetIndexLock(), job ) && ASSETJOB_STATE_DONE == job.state );
            ASSERT_TRUE( RunThroughStall( service, IndexRequest( CString::Empty, "fromStorage" ), store.GetIndexLock(), job ) && ASSETJOB_STATE_DONE == job.state );
            ASSERT_TRUE( RunIntoStall( service, IndexRequest( packId, GUCEF_NULL ), store.GetIndexLock(), job ) );
            ASSERT_TRUE( ASSETJOB_STATE_FAILED == job.state && job.message.HasSubstr( "stayed busy" ) >= 0 );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END;

    GUCEF_TESTFW_TESTCASE( ( fixture.label + ": lock stall: a reindex that adds members of archive files waits out a busy lock, before and after the members are written: they are added once and counted once" ).C_String() )
        try
        {
            ASSERT_TRUE( LoadZipPlugin() );
            VFS::CVFS& vfs = VFS::CVfsGlobal::Instance()->GetVfs();
            vfs.CreateDir( root + "/original/V/Zipped" );
            vfs.CreateDir( root + "/scratch" );
            ASSERT_TRUE( MakeNestedZip( directory + "/original/V/Zipped/Outer.zip", directory + "/scratch" ) );
            CAssetServiceResult started;
            ASSERT_TRUE( ASSETSTORE_STATUS_OK == service.StartPipelineJob( CString::Empty, ScanRequest(), started ) );
            CAssetJobEntry job;
            ASSERT_TRUE( WaitForJob( service, started.id, job ) && ASSETJOB_STATE_DONE == job.state );
            const CString zipped = PackOfFolder( store, "V/Zipped" ).m_packId;
            TAssetRecordVector assets;
            ASSERT_TRUE( !zipped.IsNULLOrEmpty() && ASSETSTORE_STATUS_OK == store.GetAssets( zipped, assets ) );
            const size_t all = assets.size();
            for ( UInt32 pass=0; pass<2; ++pass )
            {
                UInt32 forgotten = 0;
                ASSERT_TRUE( ForgetNestedMembers( store, zipped, forgotten ) && 2 == forgotten );
                if ( 0 == pass )
                {
                    // the lock is busy as the members are written
                    ASSERT_TRUE( RunThroughStall( service, IndexRequest( zipped, "reindex" ), store.GetIndexLock(), job ) );
                }
                else
                {
                    // the lock turns busy while the index is made, after the members are written
                    hook.lockToTake = &store.GetIndexLock();
                    ASSERT_TRUE( ASSETSTORE_STATUS_OK == service.StartPipelineJob( CString::Empty, IndexRequest( zipped, "reindex" ), started ) );
                    const bool waits = WaitForLockRetry( service, started.id, job );
                    hook.lockToTake = GUCEF_NULL;
                    ASSERT_TRUE( StopLockHolder( hook.holder ) );
                    ASSERT_TRUE( hook.taken && waits && WaitForJob( service, started.id, job, 30000 ) );
                }
                ASSERT_TRUE( ASSETJOB_STATE_DONE == job.state );
                CAssetServiceDocument result;
                ASSERT_TRUE( ASSETSTORE_STATUS_OK == service.GetJobResult( job.jobId, CString::Empty, CString::Empty, 0, result ) );
                ASSERT_TRUE( 2 == result.document.GetAttributeValueOrChildValueByName( "assetsAdded" ).AsUInt32( 0, true ) );
                ASSERT_TRUE( ASSETSTORE_STATUS_OK == store.GetAssets( zipped, assets ) && all == assets.size() );
            }
        }
        catch ( ... )
        {
            hook.lockToTake = GUCEF_NULL;
            StopLockHolder( hook.holder );
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END;

    GUCEF_TESTFW_CLASSIFIED_TESTCASE( ( fixture.label + ": lock stall: the commit of a regeneration and of a rollback waits out a busy lock without converting again: one generation is replaced, the authored inputs stay; a lock that stays busy leaves the outputs as they were" ).C_String(), ASSETSTORETEST::VfsTablesTraits( fixture.label ) )
        try
        {
            VFS::CVFS& vfs = VFS::CVfsGlobal::Instance()->GetVfs();
            const CPackStorageLayout layout( PackOfId( store, packId ).m_rootPath );
            const CString locationRoot = store.GetLocationRoot( PackOfId( store, packId ).m_locationId );
            const CString intermediate = layout.GetIntermediateFolder( locationRoot, CString::Empty );
            const CString generations = layout.GetGenerationsFolder( locationRoot );
            const CAssetPipelineRequest regenerate = ReprocessJobRequest( CAssetPipelineOperations::PackRegenerateIntermediate, packId );
            const CString output = "/probe_Held.gltf";
            const CString rigEdit = "{ \"format\": \"gucef.rigedit\", \"version\": 1, \"operations\": [] }";
            CAssetJobEntry job;
            CAssetServiceResult started;
            hook.SetVersion( 5 );
            ASSERT_TRUE( ASSETSTORE_STATUS_OK == service.StartPipelineJob( CString::Empty, regenerate, started ) );
            ASSERT_TRUE( WaitForJob( service, started.id, job, 30000 ) && ASSETJOB_STATE_DONE == job.state );
            const CString five = ReadText( intermediate + output );
            ASSERT_TRUE( !five.IsNULLOrEmpty() && WriteText( intermediate + "/probe_Held.rigedit.json", rigEdit ) );

            hook.SetVersion( 6 );
            const UInt32 calls = hook.GetCallCount();
            ASSERT_TRUE( RunThroughStall( service, regenerate, store.GetIndexLock(), job ) && ASSETJOB_STATE_DONE == job.state );
            const CString six = ReadText( intermediate + output );
            ASSERT_TRUE( calls + 1 == hook.GetCallCount() );
            ASSERT_TRUE( six != five && five == ReadText( generations + "/previous/intermediate" + output ) );
            ASSERT_TRUE( rigEdit == ReadText( intermediate + "/probe_Held.rigedit.json" ) && !vfs.FileExists( generations + "/swap.json" ) );

            ASSERT_TRUE( RunThroughStall( service, ReprocessJobRequest( CAssetPipelineOperations::ReprocessRollback, packId ), store.GetIndexLock(), job ) && ASSETJOB_STATE_DONE == job.state );
            ASSERT_TRUE( five == ReadText( intermediate + output ) && six == ReadText( generations + "/previous/intermediate" + output ) );

            hook.SetVersion( 7 );
            ASSERT_TRUE( RunIntoStall( service, regenerate, store.GetIndexLock(), job ) );
            ASSERT_TRUE( ASSETJOB_STATE_FAILED == job.state && job.message.HasSubstr( "stayed busy" ) >= 0 );
            ASSERT_TRUE( five == ReadText( intermediate + output ) && six == ReadText( generations + "/previous/intermediate" + output ) );
            ASSERT_TRUE( rigEdit == ReadText( intermediate + "/probe_Held.rigedit.json" ) && !vfs.FileExists( generations + "/swap.json" ) );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END;

    GUCEF_TESTFW_TESTCASE( ( fixture.label + ": lock stall: a job of the converter runs again after a busy lock; convert_file without a jobKey does not and says why" ).C_String() )
        try
        {
            CAssetPipelineRequest convert;
            convert.operation = CAssetPipelineOperations::ConvertPack;
            convert.packId = packId;
            CAssetJobEntry job;
            UInt32 calls = hook.operationCalls;
            ASSERT_TRUE( RunThroughStall( service, convert, hook.operationLock, job ) && ASSETJOB_STATE_DONE == job.state );
            ASSERT_TRUE( hook.operationCalls >= calls + 2 );

            CAssetPipelineRequest file;
            file.operation = CAssetPipelineOperations::ConvertFile;
            file.sourcePath = "source:probe_Held.fbx";
            calls = hook.operationCalls;
            ASSERT_TRUE( RunIntoStall( service, file, hook.operationLock, job ) );
            ASSERT_TRUE( ASSETJOB_STATE_FAILED == job.state && job.message.HasSubstr( "not run again" ) >= 0 && calls + 1 == hook.operationCalls );
            file.arguments.SetAttribute( "jobKey", "stall" );
            ASSERT_TRUE( RunThroughStall( service, file, hook.operationLock, job ) && ASSETJOB_STATE_DONE == job.state );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END;

    GUCEF_TESTFW_TESTCASE( ( fixture.label + ": lock stall: Close() ends the pause before a job runs again" ).C_String() )
        TLockHolderTaskPtr holder;
        try
        {
            CAssetStorageScanSettings patient = store.GetStorageScanSettings();
            patient.lockRetryDelayMs = 60000;
            store.SetStorageScanSettings( patient );
            ASSERT_TRUE( StartLockHolder( store.GetIndexLock(), holder ) );
            CAssetServiceResult started;
            ASSERT_TRUE( ASSETSTORE_STATUS_OK == service.StartPipelineJob( CString::Empty, IndexRequest( packId, GUCEF_NULL ), started ) );
            CAssetJobEntry job;
            const bool waits = WaitForLockRetry( service, started.id, job );
            ASSERT_TRUE( StopLockHolder( holder ) );
            ASSERT_TRUE( waits );
            const Int64 before = (Int64) CDateTime::NowUTCDateTime().ToUnixEpochBasedTicksInMillisecs();
            service.Close();
            ASSERT_TRUE( (Int64) CDateTime::NowUTCDateTime().ToUnixEpochBasedTicksInMillisecs() - before < 20000 );
        }
        catch ( ... )
        {
            StopLockHolder( holder );
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END;

    service.Close();
    UnmountDirectory( fixture.label + "_" + area );
}

void
RunStorageScanSuite( SScanFixture& fixture, bool withRemote )
{
    CScopedProbeAnalyzer probe;
    RunAreaTests( fixture );
    RunAdoptionTests( fixture, *probe.analyzer );
    RunSettleTests( fixture );
    RunDocumentTests( fixture );
    RunLicenceTests( fixture );
    RunAcquisitionTests( fixture );
    RunOwnershipTests( fixture, *probe.analyzer );
    RunUpgradeTests( fixture, *probe.analyzer );
    RunNestedArchiveTests( fixture );
    RunServiceTests( fixture, *probe.analyzer );
    RunLockStallTests( fixture );
    if ( withRemote )
        RunRemoteTests( fixture );
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

void
PerformStorageScanVfsTablesTests( void )
{
    GUCEF_TESTFW_SUITE_SCOPE( "StorageScanVfsTables" );

    SScanFixture fixture;
    fixture.label = "scan_vfstables";
    fixture.base = "astest/scan_vfstables";
    MountFreshDirectory( "scan_vfstables_catalogue", "astest/scan_vfstables/catalogue" );
    fixture.database.backendName = "vfstables";
    fixture.database.database = "astest/scan_vfstables/catalogue/db";
    fixture.database.backendOptions.SetAllowMultipleValues( false );
    fixture.database.backendOptions.Set( "syncWrites", CVariant( "false" ) );
    RunStorageScanSuite( fixture, true );
    UnmountDirectory( "scan_vfstables_catalogue" );
}

/*-------------------------------------------------------------------------*/

void
PerformStorageScanPostgreSqlTests( void )
{
    GUCEF_TESTFW_SUITE_SCOPE( "StorageScanPostgreSql" );

    CString connectionString;
    CString reason;
    if ( !GetPostgreSqlConnectionString( connectionString ) || !IsPostgreSqlReachable( connectionString, reason ) )
    {
        GUCEF_TESTFW_TESTCASE( "PostgreSQL: the storage scan against a PostgreSQL test database" )
            GUCEF_TESTFW_SKIP( "GUCEF_TEST_POSTGRESQL is not set or the database cannot be reached" );
        GUCEF_TESTFW_TESTCASE_END;
        return;
    }

    SScanFixture fixture;
    fixture.label = "scan_postgresql";
    fixture.base = "astest/scan_postgresql";
    const CString schema = MakeTestSchemaName();
    fixture.database.backendName = "postgresql";
    CValueList parsed;
    CString error;
    if ( DBPLUGIN::POSTGRESQL::CPostgreSqlSettings::ParseConnectionString( connectionString, parsed, error ) )
        fixture.database.database = parsed.GetValueAlways( CString( "dbname" ) ).AsString();
    fixture.database.backendOptions.SetAllowMultipleValues( false );
    fixture.database.backendOptions.Set( "connectionString", CVariant( connectionString ) );
    fixture.database.backendOptions.Set( "schema", CVariant( schema ) );
    fixture.database.backendOptions.Set( "createSchema", CVariant( "true" ) );
    fixture.database.backendOptions.Set( "applicationName", CVariant( "gucefASSETSTORE_TestApp" ) );
    fixture.database.backendOptions.Set( "connectTimeout", CVariant( "10" ) );
    fixture.database.backendOptions.Set( "maxRowsPerStatement", CVariant( "500" ) );
    AUTH::CMemoryCredentialStore credentials;
    const char* password = getenv( "PGPASSWORD" );
    if ( GUCEF_NULL != password && '\0' != password[ 0 ] )
    {
        AUTH::CSecretString secret( ( CString( password ) ) );
        credentials.Store( "gucefASSETSTORE.test", "catalogue", secret );
        fixture.credentials = &credentials;
    }
    RunStorageScanSuite( fixture, false );

    // the schemas of this run go: one per area of the suite
    GUCEF_TESTFW_TESTCASE( "PostgreSQL: the schemas of the storage scan run are dropped" )
        try
        {
            CPrimaryAssetStoreSettings settings;
            settings.database = fixture.database;
            if ( GUCEF_NULL != fixture.credentials )
            {
                settings.credentialProvider = "gucefASSETSTORE.test";
                settings.credentialAccount = "catalogue";
            }
            COMCORE::CDatabaseClientSettings databaseSettings;
            ASSERT_TRUE( settings.GetDatabaseSettingsWithCredentials( fixture.credentials, databaseSettings, error ) );
            COMCORE::CIDatabaseClientPtr client = COMCORE::CComCoreGlobal::Instance()->GetDatabaseClientFactory().Create( "postgresql" );
            ASSERT_TRUE( !client.IsNULL() && client->Open( databaseSettings ) );
            if ( !client.IsNULL() && client->IsOpen() )
            {
                DBPLUGIN::POSTGRESQL::CPostgreSqlConnectionPtr connection = static_cast< DBPLUGIN::POSTGRESQL::CPostgreSqlClient* >( client.GetPointerAlways() )->GetConnection();
                ASSERT_TRUE( !connection.IsNULL() );
                if ( !connection.IsNULL() )
                {
                    MT::CScopeMutex lock( connection->GetLock(), GUCEF_MT_INFINITE_LOCK_TIMEOUT );
                    static const char* const areas[] = { "areas", "offline", "adopt", "settle", "documents", "licences", "diskingest", "vocabulary", "claims", "resume", "service", "remote",
                                                  "acquisition", "acquisitionterms", "foldernames", "licencerules" };
                    for ( UInt32 a=0; a<sizeof( areas ) / sizeof( areas[ 0 ] ); ++a )
                    {
                        CString dropError;
                        ASSERT_TRUE( DATATABLE_STATUS_OK == connection->Execute( "DROP SCHEMA IF EXISTS " + DBPLUGIN::POSTGRESQL::CPostgreSqlSql::QuoteIdentifier( schema + "_" + areas[ a ] ) + " CASCADE", dropError ) );
                    }
                }
                client->Close();
            }
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END;
}
