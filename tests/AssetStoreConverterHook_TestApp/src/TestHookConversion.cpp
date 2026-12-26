/*
 *  AssetStoreConverterHook_TestApp: Test application for the converter hook of the primary asset store (AssetStoreConverterHook)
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

#ifndef GUCEF_CORE_CDATANODE_H
#include "CDataNode.h"
#define GUCEF_CORE_CDATANODE_H
#endif /* GUCEF_CORE_CDATANODE_H ? */

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#ifndef GUCEF_MT_CSCOPEMUTEX_H
#include "gucefMT_CScopeMutex.h"
#define GUCEF_MT_CSCOPEMUTEX_H
#endif /* GUCEF_MT_CSCOPEMUTEX_H ? */

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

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

#ifndef GUCEF_ASSETSTORE_H
#include "gucefASSETSTORE.h"
#define GUCEF_ASSETSTORE_H
#endif /* GUCEF_ASSETSTORE_H ? */

#ifndef GUCEF_ASSETSTORE_CPRIMARYASSETSTORE_H
#include "gucefASSETSTORE_CPrimaryAssetStore.h"
#define GUCEF_ASSETSTORE_CPRIMARYASSETSTORE_H
#endif /* GUCEF_ASSETSTORE_CPRIMARYASSETSTORE_H ? */

#ifndef ASSETCONVERTERLIB_H
#include "AssetConverterLib.h"
#define ASSETCONVERTERLIB_H
#endif /* ASSETCONVERTERLIB_H ? */

#ifndef ASSETSTORECONVERTERHOOK_H
#include "AssetStoreConverterHook.h"
#define ASSETSTORECONVERTERHOOK_H
#endif /* ASSETSTORECONVERTERHOOK_H ? */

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

#ifndef TESTHOOKSUPPORT_H
#include "TestHookSupport.h"
#define TESTHOOKSUPPORT_H
#endif /* TESTHOOKSUPPORT_H ? */

#ifndef GUCEF_ASSETSTORE_CASSETSTORAGESCAN_H
#include "gucefASSETSTORE_CAssetStorageScan.h"
#define GUCEF_ASSETSTORE_CASSETSTORAGESCAN_H
#endif /* GUCEF_ASSETSTORE_CASSETSTORAGESCAN_H ? */

#include "TestHookConversion.h"

using namespace GUCEF;
using namespace GUCEF::CORE;
using namespace GUCEF::ASSETSTORE;
using namespace GUCEF::ASSETSTORECONVERTER;
using namespace HOOKTEST;

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

/** The observer of a conversion of the tests: counts the progress, and asks to stop at once or after some assets */
class CTestObserver : public CIAssetConversionObserver
{
    public:

    UInt32 progress;
    Int32 cancelAfter;                  /**< -1 never, 0 from the start, n after n assets are done */

    explicit CTestObserver( Int32 stopAfter ) : CIAssetConversionObserver(), progress( 0 ), cancelAfter( stopAfter ) {}

    virtual bool IsCancelRequested( void ) const GUCEF_VIRTUAL_OVERRIDE
    {
        return cancelAfter >= 0 && progress >= (UInt32) cancelAfter;
    }

    virtual void OnConversionProgress( UInt32 done, UInt32 total, const CString& assetPath ) GUCEF_VIRTUAL_OVERRIDE
    {
        ++progress;
    }
};

CAssetRecord
MakeModelAsset( const CString& name, const CString& path )
{
    CAssetRecord asset;
    asset.m_assetId = "as" + name;
    asset.m_packId = "pkDirect";
    asset.m_name = name;
    asset.m_kind = "static-model";
    asset.m_sourceFormat = "gltf";
    asset.m_originalPath = path;
    return asset;
}

CAssetPackRecord
MakePackWithLicence( const CString& licenceClass, const CString& licenceName, const CString& restriction )
{
    CAssetPackRecord pack;
    pack.m_packId = "pkDirect";
    pack.m_sourceId = "disk";
    pack.m_title = "Direct pack";
    pack.m_licence.m_licenceClass = licenceClass;
    pack.m_licence.m_name = licenceName;
    if ( !restriction.IsNULLOrEmpty() )
        pack.m_licence.m_restrictions.insert( restriction );
    return pack;
}

bool
HasConverter( const CAssetConversionRecord& record, const CString& key )
{
    for ( CString::StringSet::const_iterator e=record.converters.begin(); e!=record.converters.end(); ++e )
        if ( 0 == (*e).HasSubstr( key + "/", true ) )
            return true;
    return false;
}

bool
HasProblemWith( const CString::StringVector& problems, const CString& part )
{
    for ( size_t p=0; p<problems.size(); ++p )
        if ( problems[ p ].HasSubstr( part ) >= 0 )
            return true;
    return false;
}

const CAssetRecord*
FindAsset( const TAssetRecordVector& assets, const CString& name )
{
    for ( size_t a=0; a<assets.size(); ++a )
        if ( assets[ a ].m_name == name )
            return &assets[ a ];
    return GUCEF_NULL;
}

/** What one run of the suite works with */
struct SHookFixture
{
    CString label;
    CString base;                               /**< VFS root of the folders of the run */
    COMCORE::CDatabaseClientSettings database;
    AUTH::ICredentialStore* credentials;

    SHookFixture( void ) : label(), base(), database(), credentials( GUCEF_NULL ) {}
};

CPrimaryAssetStoreSettings
MakeSettings( const SHookFixture& fixture )
{
    CPrimaryAssetStoreSettings settings;
    settings.locations.clear();
    CAssetStorageLocation main;
    main.locationId = "main";
    main.name = "Main";
    main.vfsRoot = fixture.base + "/main";
    settings.locations.push_back( main );
    settings.defaultLocationId = "main";
    settings.database = fixture.database;
    settings.analysisConcurrency = 2;
    if ( GUCEF_NULL != fixture.credentials )
    {
        settings.credentialProvider = "gucefASSETSTORE.test";
        settings.credentialAccount = "catalogue";
    }
    return settings;
}

TAssetStoreStatus
IngestPack( CPrimaryAssetStore& store, const CString& folder, const CString& keep, CAssetIngestResult& result )
{
    CAssetIngestRequest request;
    request.sourceId = "disk";
    request.contentPath = folder;
    request.keep = keep;
    return store.Ingest( request, result );
}

/** The suite, against the database of the fixture */
void
RunHookSuite( SHookFixture& fixture )
{
    VFS::CVFS& vfs = VFS::CVfsGlobal::Instance()->GetVfs();
    const CString& base = fixture.base;
    MountFreshDirectory( fixture.label + "_hk_main", base + "/main" );
    MountFreshDirectory( fixture.label + "_hk_source", base + "/source" );

    bool sourcesWritten = WriteGltfPack( base + "/source/Hook_Both", "Hook Both", "{ \"name\": \"CC BY 4.0\" }", 2 );
    sourcesWritten = WriteGltfPack( base + "/source/Hook_Only", "Hook Only", "{ \"name\": \"CC BY 4.0\" }", 2 ) && sourcesWritten;
    sourcesWritten = WriteGltfPack( base + "/source/Hook_NoLicence", "Hook No Licence", CString::Empty, 1 ) && sourcesWritten;
    sourcesWritten = WriteGltfPack( base + "/source/Hook_LicenceText", "Hook Licence Text", CString::Empty, 1 ) && sourcesWritten;
    sourcesWritten = WriteVfsFile( base + "/source/Hook_LicenceText/LICENSE.txt", CString( "Studio Private Terms\nAsk the studio before anything is done with this.\n" ) ) && sourcesWritten;
    sourcesWritten = WriteGltfPack( base + "/source/Hook_LicenceFile", "Hook Licence File", CString::Empty, 1 ) && sourcesWritten;
    sourcesWritten = WriteVfsFile( base + "/source/Hook_LicenceFile/licence.json", CString( "{ \"name\": \"CC0 1.0\", \"class\": \"public-domain\" }" ) ) && sourcesWritten;
    sourcesWritten = WriteGltfPack( base + "/source/Hook_StoreUe", "Hook Store Ue Only", "{ \"name\": \"Standard Licence\", \"restrictions\": [ \"ueOnly\", \"noMachineLearning\" ] }", 1 ) && sourcesWritten;
    sourcesWritten = WriteGltfPack( base + "/source/Hook_Custom", "Hook Custom", "{ \"name\": \"Studio Custom Terms\" }", 1 ) && sourcesWritten;
    sourcesWritten = WriteGltfPack( base + "/source/Hook_Reviewed", "Hook Reviewed", "{ \"name\": \"Studio Custom Terms\", \"restrictions\": [ \"reviewed\" ] }", 1 ) && sourcesWritten;
    sourcesWritten = WriteGltfPack( base + "/source/Hook_UeOnly", "Hook Ue Only", "{ \"name\": \"Standard Licence\", \"restrictions\": [ \"ueOnly\" ] }", 1 ) && sourcesWritten;
    sourcesWritten = WriteGltfPack( base + "/source/Hook_Reference", "Hook Reference", "{ \"name\": \"Standard Licence\", \"restrictions\": [ \"referenceOnly\" ] }", 1 ) && sourcesWritten;
    sourcesWritten = WriteGltfPack( base + "/source/Hook_Broken", "Hook Broken", "{ \"name\": \"CC BY 4.0\" }", 2 ) && sourcesWritten;
    sourcesWritten = WriteVfsFile( base + "/source/Hook_Broken/Models/SM_Tri_02.gltf", CString( "this is not JSON at all" ) ) && sourcesWritten;
    sourcesWritten = WriteGltfPack( base + "/source/Hook_Later", "Hook Later", "{ \"name\": \"CC BY 4.0\" }", 2 ) && sourcesWritten;
    sourcesWritten = WriteGltfPack( base + "/source/Hook_Authored", "Hook Authored", "{ \"name\": \"CC BY 4.0\" }", 2 ) && sourcesWritten;

    CPrimaryAssetStore store;
    store.SetSettings( MakeSettings( fixture ) );
    store.SetCredentialStore( fixture.credentials );
    CPipelineConverterHook hook;
    store.SetConverterHook( &hook );
    CString bothId;
    CString laterId;
    CString licenceTextId;

    GUCEF_TESTFW_TESTCASE( ( fixture.label + ": the store opens with the hook on the pipeline" ).C_String() )
        try
        {
            ASSERT_TRUE( sourcesWritten );
            ASSERT_TRUE( ASSETSTORE_STATUS_OK == store.Open() );
            ASSERT_TRUE( "desktop" == hook.GetProfileName() );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END;

    GUCEF_TESTFW_TESTCASE( ( fixture.label + ": keep both: a pack of glTF files is converted by the pipeline during the ingest, the originals stay" ).C_String() )
        try
        {
            CAssetIngestResult result;
            ASSERT_TRUE( ASSETSTORE_STATUS_OK == IngestPack( store, base + "/source/Hook_Both", "both", result ) );
            ASSERT_TRUE( ASSETPACK_STATE_INGESTED == result.state && 3 == result.assetCount );
            bothId = result.packId;
            CAssetPackRecord pack;
            ASSERT_TRUE( ASSETSTORE_STATUS_OK == store.GetPack( bothId, pack ) );
            ASSERT_TRUE( ASSETPACK_STATE_INGESTED == pack.m_state && pack.m_stateReason.IsNULLOrEmpty() );
            ASSERT_TRUE( pack.m_formatsConverted.end() != pack.m_formatsConverted.find( "gltf" ) );
            ASSERT_TRUE( CAssetConversionRecord::OutcomeConverted == pack.m_conversion.outcome && "desktop" == pack.m_conversion.profile && 2 == pack.m_conversion.convertedCount );
            ASSERT_TRUE( HasConverter( pack.m_conversion, "importer:gltf" ) && HasConverter( pack.m_conversion, "exporter:gltf" ) && HasConverter( pack.m_conversion, "converter:AssetConverterLib" ) );
            ASSERT_TRUE( pack.m_conversion.reportPath == "intermediate/report.json" );

            const CPackStorageLayout layout( pack.m_rootPath );
            const CString root = base + "/main";
            ASSERT_TRUE( vfs.FileExists( layout.Resolve( root, "original/Models/SM_Tri_01.gltf" ) ) && vfs.FileExists( layout.Resolve( root, "original/Models/tex.png" ) ) );
            ASSERT_TRUE( vfs.FileExists( layout.Resolve( root, "intermediate/report.json" ) ) && vfs.FileExists( layout.Resolve( root, "intermediate/report.txt" ) ) );
            ASSERT_TRUE( vfs.FileExists( layout.Resolve( root, "intermediate/pack.assetpack.json" ) ) );
            ASSERT_TRUE( vfs.FileExists( layout.Resolve( root, "intermediate/licence/" + CLicenceRecordBuilder::GetRecordId( pack ) + ".licence.json" ) ) );
            const CString licenceText = ReadVfsText( layout.Resolve( root, "intermediate/licence/" + CLicenceRecordBuilder::GetRecordId( pack ) + ".licence.json" ) );
            ASSERT_TRUE( licenceText.HasSubstr( "\"store\": \"disk\"" ) >= 0 && licenceText.HasSubstr( "CC BY 4.0" ) >= 0 );

            TAssetRecordVector assets;
            ASSERT_TRUE( ASSETSTORE_STATUS_OK == store.GetAssets( bothId, assets ) && 3 == assets.size() );
            const CAssetRecord* model = FindAsset( assets, "SM_Tri_01" );
            const CAssetRecord* texture = FindAsset( assets, "tex" );
            ASSERT_TRUE( GUCEF_NULL != model && GUCEF_NULL != texture );
            if ( GUCEF_NULL != model && GUCEF_NULL != texture )
            {
                ASSERT_TRUE( "gltf" == model->m_convertedFormat && model->m_convertedPath.HasSubstr( "intermediate/" ) == 0 && model->m_convertedPath.HasSubstr( ".gltf" ) > 0 );
                ASSERT_TRUE( texture->m_convertedPath.IsNULLOrEmpty() );

                // the converted file resolves from the catalogue and is a glTF file
                CString vfsPath, message;
                ASSERT_TRUE( ASSETSTORE_STATUS_OK == store.GetAssetConvertedVfsPath( model->m_assetId, vfsPath, message ) );
                ASSERT_TRUE( vfs.FileExists( vfsPath ) && vfsPath == layout.Resolve( root, model->m_convertedPath ) );
                const CString gltf = ReadVfsText( vfsPath );
                ASSERT_TRUE( gltf.HasSubstr( "\"asset\"" ) >= 0 && gltf.HasSubstr( "\"2.0\"" ) >= 0 && gltf.HasSubstr( "SM_Tri_01" ) >= 0 );
            }

            GUCEF::vector< CAssetIngestHistoryEntry > history;
            ASSERT_TRUE( ASSETSTORE_STATUS_OK == store.GetIngestHistory( history, bothId ) && 1 == history.size() && "ingested" == history[ 0 ].outcome );
            CAssetVerificationReport report;
            ASSERT_TRUE( ASSETSTORE_STATUS_OK == store.VerifyLocation( "main", report ) && report.IsIntact() );

            bool stale = true;
            CString reason;
            ASSERT_TRUE( ASSETSTORE_STATUS_OK == store.IsConversionStale( bothId, stale, reason ) && !stale );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END;

    GUCEF_TESTFW_TESTCASE( ( fixture.label + ": regeneration requests: a run of one asset into a staging folder, and a cook only run that leaves the manifest of the intermediate as it is" ).C_String() )
        try
        {
            CAssetPackRecord pack;
            ASSERT_TRUE( ASSETSTORE_STATUS_OK == store.GetPack( bothId, pack ) );
            const CPackStorageLayout layout( pack.m_rootPath );
            const CString root = base + "/main";
            const CString staging = root + "/staging/regen-hooktest";
            TAssetRecordVector assets;
            ASSERT_TRUE( ASSETSTORE_STATUS_OK == store.GetAssets( bothId, assets ) );
            const CString manifestBefore = ReadVfsText( layout.Resolve( root, "intermediate/pack.assetpack.json" ) );

            CAssetConversionRequest request;
            request.pack = pack;
            request.sourceVfsPath = layout.GetOriginalFolder( root );
            request.sourcePrefix = layout.GetOriginalPrefix() + "/";
            request.convertedVfsFolder = staging + "/intermediate";
            request.convertedPathPrefix = "intermediate";
            request.cookedVfsFolder = staging + "/gucef-ogre3d";
            request.cookedPathPrefix = "gucef-ogre3d";
            request.reconvert = true;
            request.assetGlobs.push_back( "Models/SM_Tri_02.gltf" );
            TAssetRecordVector converted = assets;
            CAssetConversionOutcome outcome;
            ASSERT_TRUE( ASSETSTORE_STATUS_OK == hook.ConvertPack( request, converted, outcome ) );
            const CAssetRecord* first = FindAsset( converted, "SM_Tri_01" );
            const CAssetRecord* second = FindAsset( converted, "SM_Tri_02" );
            ASSERT_TRUE( GUCEF_NULL != first && GUCEF_NULL != second && first->m_convertedPath.IsNULLOrEmpty() && !second->m_convertedPath.IsNULLOrEmpty() );
            const CString stagedReport = ReadVfsText( staging + "/intermediate/report.json" );
            ASSERT_TRUE( stagedReport.HasSubstr( "SM_Tri_02" ) >= 0 && stagedReport.HasSubstr( "SM_Tri_01" ) < 0 );
            ASSERT_TRUE( vfs.FileExists( layout.Resolve( root, "original/Models/SM_Tri_02.gltf" ) ) );

            // the cook only run reads the intermediate of the pack and writes its report beside the staged cooked files
            CAssetConversionRequest cook = request;
            cook.assetGlobs.clear();
            cook.reconvert = false;
            cook.cookOnly = true;
            cook.convertedVfsFolder = layout.GetIntermediateFolder( root, CString::Empty );
            cook.reportVfsPath = staging + "/gucef-ogre3d/cook-report.json";
            converted = assets;
            const TAssetStoreStatus cooked = hook.ConvertPack( cook, converted, outcome );
            ASSERT_TRUE( ASSETSTORE_STATUS_OK == cooked || ASSETSTORE_STATUS_FAILED == cooked );
            ASSERT_TRUE( vfs.FileExists( staging + "/gucef-ogre3d/cook-report.json" ) );
            const CString manifestAfter = ReadVfsText( layout.Resolve( root, "intermediate/pack.assetpack.json" ) );
            ASSERT_TRUE( manifestBefore == manifestAfter && manifestAfter.HasSubstr( "regen-hooktest" ) < 0 );
            vfs.DeleteDir( staging, true );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END;

    GUCEF_TESTFW_TESTCASE( ( fixture.label + ": every authored kind of the adjustment kind table is part of the cache key of its asset: a file of each kind written, changed or taken away converts that asset again, the other stays cached" ).C_String() )
        try
        {
            CAssetIngestResult result;
            ASSERT_TRUE( ASSETSTORE_STATUS_OK == IngestPack( store, base + "/source/Hook_Authored", "both", result ) );
            CAssetPackRecord pack;
            TAssetRecordVector assets;
            ASSERT_TRUE( ASSETSTORE_STATUS_OK == store.GetPack( result.packId, pack ) && ASSETSTORE_STATUS_OK == store.GetAssets( result.packId, assets ) );
            ASSERT_TRUE( CAssetConversionRecord::OutcomeConverted == pack.m_conversion.outcome && 2 == pack.m_conversion.convertedCount );
            const CPackStorageLayout layout( pack.m_rootPath );
            const CString root = base + "/main";
            const CString intermediate = layout.GetIntermediateFolder( root, CString::Empty );
            CAssetConversionRequest request;
            request.pack = pack;
            request.sourceVfsPath = layout.GetOriginalFolder( root );
            request.sourcePrefix = layout.GetOriginalPrefix() + "/";
            request.convertedVfsFolder = intermediate;
            request.convertedPathPrefix = layout.GetIntermediatePrefix( CString::Empty );
            request.cookedVfsFolder = layout.GetCookedFolder( root, CString::Empty );
            request.cookedPathPrefix = layout.GetCookedPrefix( CString::Empty );
            request.cookedResourcePath = layout.GetPackFolder();
            request.noCook = true;
            CAssetConversionOutcome outcome;
            TAssetRecordVector converted = assets;
            ASSERT_TRUE( ASSETSTORE_STATUS_OK == hook.ConvertPack( request, converted, outcome ) && 2 == outcome.record.cachedCount );

            // per authored kind: written, changed, taken away; each time only the asset it belongs to converts
            const char* files[] = { "Models/SM_Tri_01.rigmap.json", "Models/SM_Tri_01.material-params.json", "Models/SM_Tri_01.import.json",
                                    "Models/SM_Tri_01.authored-clips/walk.gucanim", "Models/SM_Tri_01.authored-clips/walk.clip.json",
                                    "Models/SM_Tri_01.replace/albedo.png", "Models/SM_Tri_01.replace/SM_Tri_01.glb" };
            for ( UInt32 f=0; f<sizeof( files ) / sizeof( files[ 0 ] ); ++f )
            {
                // content the consumer of the kind takes: the converter refuses material parameters and meshes it cannot read
                const CString path = intermediate + "/" + files[ f ];
                CDynamicBuffer first;
                CDynamicBuffer second;
                if ( path.EndsWith( ".glb" ) )
                {
                    MakeGlb( MakeTriangleGltf( "first", CString::Empty, "replacement" ), first );
                    MakeGlb( MakeTriangleGltf( "second", CString::Empty, "replacement" ), second );
                }
                else
                {
                    const CString document = path.EndsWith( ".material-params.json" ) ? "\"materials\": [], " : "";
                    const CString one = "{ " + document + "\"first\": 1 }";
                    const CString two = "{ " + document + "\"second\": 2 }";
                    first.Append( one.C_String(), one.ByteSize() - 1 );
                    second.Append( two.C_String(), two.ByteSize() - 1 );
                }
                ASSERT_TRUE( WriteVfsFile( path, first ) );
                converted = assets;
                ASSERT_TRUE( ASSETSTORE_STATUS_OK == hook.ConvertPack( request, converted, outcome ) );
                ASSERT_TRUE( 1 == outcome.record.convertedCount && 1 == outcome.record.cachedCount );
                converted = assets;
                ASSERT_TRUE( ASSETSTORE_STATUS_OK == hook.ConvertPack( request, converted, outcome ) && 2 == outcome.record.cachedCount );
                ASSERT_TRUE( WriteVfsFile( path, second ) );
                converted = assets;
                ASSERT_TRUE( ASSETSTORE_STATUS_OK == hook.ConvertPack( request, converted, outcome ) && 1 == outcome.record.convertedCount && 1 == outcome.record.cachedCount );
                ASSERT_TRUE( vfs.DeleteFile( path, false ) );
                converted = assets;
                ASSERT_TRUE( ASSETSTORE_STATUS_OK == hook.ConvertPack( request, converted, outcome ) && 1 == outcome.record.convertedCount && 1 == outcome.record.cachedCount );
                ASSERT_TRUE( vfs.FileExists( intermediate + "/report.json" ) );
            }

            // a file of the converter's own clip folder and a file no kind names are no authored inputs
            ASSERT_TRUE( WriteVfsFile( intermediate + "/Models/SM_Tri_01.clips/derived.gucanim", CString( "derived" ) ) );
            ASSERT_TRUE( WriteVfsFile( intermediate + "/Models/SM_Tri_01.replace/albedo.bmp", CString( "bitmap" ) ) );
            converted = assets;
            ASSERT_TRUE( ASSETSTORE_STATUS_OK == hook.ConvertPack( request, converted, outcome ) && 2 == outcome.record.cachedCount );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END;

    GUCEF_TESTFW_TESTCASE( ( fixture.label + ": keep converted: the glTF originals go after a clean report, the picture stays" ).C_String() )
        try
        {
            CAssetIngestResult result;
            ASSERT_TRUE( ASSETSTORE_STATUS_OK == IngestPack( store, base + "/source/Hook_Only", "converted", result ) );
            ASSERT_TRUE( ASSETPACK_STATE_INGESTED == result.state );
            CAssetPackRecord pack;
            ASSERT_TRUE( ASSETSTORE_STATUS_OK == store.GetPack( result.packId, pack ) );
            const CPackStorageLayout layout( pack.m_rootPath );
            const CString root = base + "/main";
            ASSERT_FALSE( vfs.FileExists( layout.Resolve( root, "original/Models/SM_Tri_01.gltf" ) ) );
            ASSERT_FALSE( vfs.FileExists( layout.Resolve( root, "original/Models/SM_Tri_02.gltf" ) ) );
            ASSERT_TRUE( vfs.FileExists( layout.Resolve( root, "original/Models/tex.png" ) ) );
            TAssetRecordVector assets;
            ASSERT_TRUE( ASSETSTORE_STATUS_OK == store.GetAssets( result.packId, assets ) );
            const CAssetRecord* model = FindAsset( assets, "SM_Tri_02" );
            ASSERT_TRUE( GUCEF_NULL != model && model->m_files.empty() && !model->m_convertedPath.IsNULLOrEmpty() );
            if ( GUCEF_NULL != model )
            {
                CString vfsPath, message;
                ASSERT_TRUE( ASSETSTORE_STATUS_OK == store.GetAssetConvertedVfsPath( model->m_assetId, vfsPath, message ) && vfs.FileExists( vfsPath ) );
            }
            CAssetVerificationReport report;
            ASSERT_TRUE( ASSETSTORE_STATUS_OK == store.VerifyLocation( "main", report ) && report.IsIntact() );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END;

    GUCEF_TESTFW_TESTCASE( ( fixture.label + ": content of the disk without a licence file is content placed by hand and converts as \"owned\"; a licence.json that states a class converts; a licence text that cannot be classified is refused and nothing is converted" ).C_String() )
        try
        {
            const CString root = base + "/main";
            const char* const folders[] = { "Hook_NoLicence", "Hook_LicenceFile" };
            const char* const classes[] = { "owned", "public-domain" };
            for ( UInt32 c=0; c<2; ++c )
            {
                CAssetIngestResult result;
                ASSERT_TRUE( ASSETSTORE_STATUS_OK == IngestPack( store, base + "/source/" + folders[ c ], "both", result ) );
                CAssetPackRecord pack;
                ASSERT_TRUE( ASSETSTORE_STATUS_OK == store.GetPack( result.packId, pack ) );
                ASSERT_TRUE( CString( classes[ c ] ) == pack.m_licence.m_licenceClass );
                ASSERT_TRUE( ASSETPACK_STATE_INGESTED == pack.m_state && !pack.m_formatsConverted.empty() && pack.m_conversion.reason.IsNULLOrEmpty() );
            }
            CAssetIngestResult result;
            ASSERT_TRUE( ASSETSTORE_STATUS_OK == IngestPack( store, base + "/source/Hook_LicenceText", "both", result ) );
            CAssetPackRecord pack;
            ASSERT_TRUE( ASSETSTORE_STATUS_OK == store.GetPack( result.packId, pack ) );
            licenceTextId = result.packId;
            ASSERT_TRUE( "unknown" == pack.m_licence.m_licenceClass && pack.m_licence.m_text.HasSubstr( "Ask the studio" ) >= 0 );
            ASSERT_TRUE( ASSETPACK_STATE_CONVERSION_REFUSED == pack.m_state && pack.m_formatsConverted.empty() );
            ASSERT_TRUE( pack.m_stateReason.HasSubstr( "conversion refused: " ) == 0 );
            const CPackStorageLayout layout( pack.m_rootPath );
            ASSERT_TRUE( vfs.FileExists( layout.Resolve( root, "original/Models/SM_Tri_01.gltf" ) ) && !vfs.DirExists( layout.GetIntermediateFolder( root, "desktop" ) ) );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END;

    GUCEF_TESTFW_TESTCASE( ( fixture.label + ": the licence flags decide: non-standard without review, ueOnly and referenceOnly refuse; reviewed converts" ).C_String() )
        try
        {
            struct SCase { const char* folder; bool refused; const char* part; };
            const SCase cases[] =
            {
                { "Hook_Custom", true, "restricted or non-standard and it is not reviewed" },
                { "Hook_UeOnly", true, "marks the pack ueOnly" },
                { "Hook_Reference", true, "marks the pack referenceOnly" },
                { "Hook_Reviewed", false, "" }
            };
            for ( UInt32 c=0; c<sizeof( cases ) / sizeof( cases[ 0 ] ); ++c )
            {
                CAssetIngestResult result;
                ASSERT_TRUE( ASSETSTORE_STATUS_OK == IngestPack( store, base + "/source/" + cases[ c ].folder, "both", result ) );
                CAssetPackRecord pack;
                ASSERT_TRUE( ASSETSTORE_STATUS_OK == store.GetPack( result.packId, pack ) );
                if ( cases[ c ].refused )
                {
                    ASSERT_TRUE( ASSETPACK_STATE_CONVERSION_REFUSED == pack.m_state && ASSETSTORE_STATUS_OK == result.status );
                    ASSERT_TRUE( pack.m_stateReason.HasSubstr( "conversion refused: " ) == 0 && pack.m_stateReason.HasSubstr( cases[ c ].part ) > 0 );
                    ASSERT_TRUE( pack.m_formatsConverted.empty() );
                }
                else
                {
                    ASSERT_TRUE( ASSETPACK_STATE_INGESTED == pack.m_state && !pack.m_formatsConverted.empty() );
                }
            }
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END;

    GUCEF_TESTFW_TESTCASE( ( fixture.label + ": an asset that fails to convert fails the conversion: the pack stays as original, pending with the reason, and nothing of the run stays" ).C_String() )
        try
        {
            CAssetIngestResult result;
            ASSERT_TRUE( ASSETSTORE_STATUS_OK == IngestPack( store, base + "/source/Hook_Broken", "both", result ) );
            ASSERT_TRUE( ASSETPACK_STATE_CONVERSION_PENDING == result.state && ASSETSTORE_STATUS_OK == result.status );
            CAssetPackRecord pack;
            ASSERT_TRUE( ASSETSTORE_STATUS_OK == store.GetPack( result.packId, pack ) );
            ASSERT_TRUE( pack.m_stateReason.HasSubstr( "conversion failed: " ) == 0 && pack.m_stateReason.HasSubstr( "error(s) in the conversion report" ) > 0 );
            ASSERT_TRUE( CAssetConversionRecord::OutcomeFailed == pack.m_conversion.outcome && pack.m_formatsConverted.empty() && pack.m_conversion.failedCount >= 1 );
            ASSERT_TRUE( HasProblemWith( result.problems, "SM_Tri_02" ) && HasProblemWith( result.problems, "kept as original" ) );
            const CPackStorageLayout layout( pack.m_rootPath );
            const CString root = base + "/main";
            ASSERT_TRUE( vfs.FileExists( layout.Resolve( root, "original/Models/SM_Tri_01.gltf" ) ) && vfs.FileExists( layout.Resolve( root, "original/Models/SM_Tri_02.gltf" ) ) );
            ASSERT_TRUE( vfs.FileExists( layout.Resolve( root, "intermediate/report.json" ) ) );
            ASSERT_FALSE( vfs.DirExists( layout.Resolve( root, "gucef-ogre3d" ) ) );
            CString::StringVector leftFolders;
            vfs.GetDirList( leftFolders, layout.GetIntermediateFolder( root, "desktop" ), false, false, CString::Empty );
            ASSERT_TRUE( leftFolders.size() <= 1 && ( leftFolders.empty() || leftFolders[ 0 ].HasSubstr( "licence" ) >= 0 ) );
            TAssetRecordVector assets;
            ASSERT_TRUE( ASSETSTORE_STATUS_OK == store.GetAssets( result.packId, assets ) );
            for ( size_t a=0; a<assets.size(); ++a )
                ASSERT_TRUE( assets[ a ].m_convertedPath.IsNULLOrEmpty() );

            // the rig edit documents written into the intermediate are authored inputs: a failed run takes its own work away, not them
            const CString intermediate = layout.GetIntermediateFolder( root, "desktop" );
            const CString rigEdit = "{ \"format\": \"gucef.rigedit\", \"version\": 1, \"operations\": [] }";
            ASSERT_TRUE( WriteVfsFile( intermediate + "/Models/SM_Tri_01.rigedit.json", rigEdit ) && WriteVfsFile( intermediate + "/Top.rigedit.json", rigEdit ) );
            CFutureResult again = store.ConvertPackAsync( result.packId );
            CAssetConversionOutcome outcome;
            ASSERT_TRUE( GetFutureResult< CAssetConversionOutcome >( again, outcome ) && ASSETSTORE_STATUS_OK != outcome.status );
            ASSERT_TRUE( rigEdit == ReadVfsText( intermediate + "/Models/SM_Tri_01.rigedit.json" ) && rigEdit == ReadVfsText( intermediate + "/Top.rigedit.json" ) );
            VFS::CVFS::TStringVector leftFiles;
            vfs.GetFileList( leftFiles, intermediate + "/Models", true, false, CString::Empty, GUCEF_UINT32MAX );
            ASSERT_TRUE( 1 == leftFiles.size() );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END;

    GUCEF_TESTFW_TESTCASE( ( fixture.label + ": a pack ingested without the converter is converted later, as the keep policy says" ).C_String() )
        try
        {
            store.SetConverterHook( GUCEF_NULL );
            CAssetIngestResult result;
            ASSERT_TRUE( ASSETSTORE_STATUS_OK == IngestPack( store, base + "/source/Hook_Later", "both", result ) );
            ASSERT_TRUE( ASSETPACK_STATE_CONVERSION_PENDING == result.state );
            laterId = result.packId;
            store.SetConverterHook( &hook );

            CFutureResult future = store.ConvertPackAsync( laterId );
            CAssetConversionOutcome outcome;
            ASSERT_TRUE( GetFutureResult< CAssetConversionOutcome >( future, outcome ) );
            ASSERT_TRUE( ASSETSTORE_STATUS_OK == outcome.status && ASSETPACK_STATE_INGESTED == outcome.state && 2 == outcome.record.convertedCount );
            CAssetPackRecord pack;
            ASSERT_TRUE( ASSETSTORE_STATUS_OK == store.GetPack( laterId, pack ) );
            ASSERT_TRUE( ASSETPACK_STATE_INGESTED == pack.m_state && !pack.m_formatsConverted.empty() && HasConverter( pack.m_conversion, "importer:gltf" ) );
            TAssetRecordVector assets;
            ASSERT_TRUE( ASSETSTORE_STATUS_OK == store.GetAssets( laterId, assets ) );
            const CAssetRecord* model = FindAsset( assets, "SM_Tri_01" );
            ASSERT_TRUE( GUCEF_NULL != model );
            if ( GUCEF_NULL != model )
            {
                CString vfsPath, message;
                ASSERT_TRUE( ASSETSTORE_STATUS_OK == store.GetAssetConvertedVfsPath( model->m_assetId, vfsPath, message ) && vfs.FileExists( vfsPath ) );
            }
            GUCEF::vector< CAssetIngestHistoryEntry > history;
            ASSERT_TRUE( ASSETSTORE_STATUS_OK == store.GetIngestHistory( history, laterId ) && 2 == history.size() && "converted" == history[ 1 ].outcome );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END;

    GUCEF_TESTFW_TESTCASE( ( fixture.label + ": the pending packs of a store are converted in one run: the packs the converter refuses are counted" ).C_String() )
        try
        {
            CAssetConversionOutcome batch;
            ASSERT_TRUE( ASSETSTORE_STATUS_OK == store.ConvertPendingPacks( batch ) );
            // the broken pack is the one pending pack; it fails again, nothing else is pending
            ASSERT_TRUE( 0 == batch.packsConverted && 1 == batch.packsFailed && 0 == batch.packsRefused );
            CString::StringVector pending;
            store.GetPacksPendingConversion( pending );
            ASSERT_TRUE( 1 == pending.size() );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END;

    GUCEF_TESTFW_TESTCASE( ( fixture.label + ": a conversion with other converter settings than the recorded ones is stale; a failed new conversion leaves the earlier one" ).C_String() )
        try
        {
            bool stale = true;
            CString reason;
            ASSERT_TRUE( ASSETSTORE_STATUS_OK == store.IsConversionStale( laterId, stale, reason ) && !stale );
            CConverterHookSettings settings = hook.GetSettings();
            settings.cookTarget = "ogre";
            hook.SetSettings( settings );
            ASSERT_TRUE( ASSETSTORE_STATUS_OK == store.IsConversionStale( laterId, stale, reason ) && stale );
            ASSERT_TRUE( reason.HasSubstr( "cook target ogre" ) >= 0 );
            CString::StringVector stalePacks;
            ASSERT_TRUE( ASSETSTORE_STATUS_OK == store.GetStaleConversions( stalePacks ) && stalePacks.size() >= 3 );

            // the cooker is not loaded here: the new conversion fails, the earlier one stays as it was
            CAssetConversionOutcome outcome;
            ASSERT_TRUE( ASSETSTORE_STATUS_FAILED == store.ConvertPack( laterId, outcome ) );
            ASSERT_TRUE( HasProblemWith( outcome.problems, "no cooker" ) || outcome.message.HasSubstr( "error(s)" ) >= 0 );
            CAssetPackRecord pack;
            ASSERT_TRUE( ASSETSTORE_STATUS_OK == store.GetPack( laterId, pack ) );
            ASSERT_TRUE( ASSETPACK_STATE_INGESTED == pack.m_state && CAssetConversionRecord::OutcomeConverted == pack.m_conversion.outcome && !pack.m_formatsConverted.empty() );
            TAssetRecordVector assets;
            ASSERT_TRUE( ASSETSTORE_STATUS_OK == store.GetAssets( laterId, assets ) );
            for ( size_t a=0; a<assets.size(); ++a )
                if ( assets[ a ].m_kind == "static-model" )
                    ASSERT_TRUE( !assets[ a ].m_convertedPath.IsNULLOrEmpty() );

            settings.cookTarget.Clear();
            hook.SetSettings( settings );
            ASSERT_TRUE( ASSETSTORE_STATUS_OK == store.IsConversionStale( laterId, stale, reason ) && !stale );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END;

    GUCEF_TESTFW_TESTCASE( ( fixture.label + ": the setting that bypasses licence refusals converts a refused pack of a store and notes it, the licence data stays; a machine caller and content of the disk are refused" ).C_String() )
        try
        {
            CAssetIngestRequest ingest;
            ingest.sourceId = "teststore";
            ingest.contentPath = base + "/source/Hook_StoreUe";
            ingest.keep = "both";
            // what the store says of the item that was downloaded
            ingest.item.providerId = "teststore";
            ingest.item.itemId = "item-ue";
            ingest.item.title = "Hook Store Ue Only";
            ingest.item.licenceName = "Standard Licence";
            ingest.item.licenceRestrictions.insert( "ueOnly" );
            ingest.item.licenceRestrictions.insert( "noMachineLearning" );
            CAssetIngestResult result;
            ASSERT_TRUE( ASSETSTORE_STATUS_OK == store.Ingest( ingest, result ) );
            CAssetPackRecord pack;
            ASSERT_TRUE( ASSETSTORE_STATUS_OK == store.GetPack( result.packId, pack ) );
            ASSERT_TRUE( "teststore" == pack.m_sourceId && pack.m_licence.HasRestriction( "ueOnly" ) );
            // off: refused
            ASSERT_TRUE( ASSETPACK_STATE_CONVERSION_REFUSED == pack.m_state && pack.m_formatsConverted.empty() );
            CAssetConversionOutcome outcome;
            ASSERT_TRUE( ASSETSTORE_STATUS_REFUSED == store.ConvertPack( result.packId, outcome ) );
            const CAssetLicence before = pack.m_licence;

            CAssetLicenceSettings licences;
            licences.bypassStoreRestrictions = true;
            store.SetLicenceSettings( licences );

            // a caller that is not the owner is refused whatever the setting says
            CFutureResult machine = store.ConvertPackAsync( result.packId, true );
            CAssetConversionOutcome machineOutcome;
            ASSERT_TRUE( GetFutureResult< CAssetConversionOutcome >( machine, machineOutcome ) );
            ASSERT_TRUE( ASSETSTORE_STATUS_REFUSED == machineOutcome.status && machineOutcome.licenceBypass.IsNULLOrEmpty() );

            ASSERT_TRUE( ASSETSTORE_STATUS_OK == store.ConvertPack( result.packId, outcome ) );
            ASSERT_TRUE( outcome.licenceBypass.HasSubstr( "licence restriction bypassed by setting: " ) == 0 && outcome.licenceBypass.HasSubstr( "ueOnly" ) > 0 );
            ASSERT_TRUE( HasProblemWith( outcome.problems, "licence restriction bypassed by setting: " ) );
            ASSERT_TRUE( ASSETSTORE_STATUS_OK == store.GetPack( result.packId, pack ) );
            ASSERT_TRUE( ASSETPACK_STATE_INGESTED == pack.m_state && !pack.m_formatsConverted.empty() );
            ASSERT_TRUE( outcome.licenceBypass == pack.m_conversion.reason );
            ASSERT_TRUE( before.m_licenceClass == pack.m_licence.m_licenceClass && before.m_name == pack.m_licence.m_name && before.m_restrictions == pack.m_licence.m_restrictions );
            const CString root = base + "/main";
            const CPackStorageLayout layout( pack.m_rootPath );
            const CString report = ReadVfsText( layout.Resolve( root, "intermediate/report.json" ) );
            ASSERT_TRUE( report.HasSubstr( "licence restriction bypassed by setting: " ) >= 0 );
            const CString licenceText = ReadVfsText( layout.Resolve( root, "intermediate/licence/" + CLicenceRecordBuilder::GetRecordId( pack ) + ".licence.json" ) );
            CDataNode licenceNode;
            ASSERT_TRUE( ASSETCONVERTER::CCanonicalJson::Parse( licenceText, licenceNode ) );
            ASSETCONVERTER::CLicenceRecord record;
            ASSERT_TRUE( record.Deserialize( licenceNode ) );
            CString why;
            ASSERT_TRUE( record.m_ueOnly && !record.m_reviewed && !record.AllowsConversion( why ) );
            ASSERT_TRUE( record.m_restrictions.end() != record.m_restrictions.find( ASSETCONVERTER::CLicenceRecord::NoMachineLearning ) );

            // content of the disk is no content of a store: its refusal stays
            CAssetPackRecord diskPack;
            ASSERT_TRUE( ASSETSTORE_STATUS_OK == store.GetPack( licenceTextId, diskPack ) );
            ASSERT_TRUE( "disk" == diskPack.m_sourceId && diskPack.m_formatsConverted.empty() );
            CAssetConversionOutcome diskOutcome;
            ASSERT_TRUE( ASSETSTORE_STATUS_REFUSED == store.ConvertPack( licenceTextId, diskOutcome ) && diskOutcome.licenceBypass.IsNULLOrEmpty() );
            store.SetLicenceSettings( CAssetLicenceSettings() );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END;

    GUCEF_TESTFW_TESTCASE( ( fixture.label + ": a pack that the storage scan adopts converts where it is; a vendor setting that restricts it refuses, and once the setting is gone the next scan lets it convert" ).C_String() )
        try
        {
            const CString root = base + "/main";
            const CString folder = root + "/original/SelfVendor/Made Pack";
            ASSERT_TRUE( WriteGltfPack( folder, "Made Pack", CString::Empty, 1 ) );
            const CString gltfBefore = ReadVfsText( folder + "/Models/SM_Tri_01.gltf" );
            CAssetStorageScanSettings scanSettings;
            scanSettings.settleSeconds = 0;
            scanSettings.vendorLicences = "SelfVendor=royalty-free:ueOnly";
            store.SetStorageScanSettings( scanSettings );
            CAssetStorageScanReport report;
            {
                CAssetStorageScan scan( store );
                ASSERT_TRUE( ASSETSTORE_STATUS_OK == scan.Run( report ) );
            }
            ASSERT_TRUE( 1 == report.adopted );
            CAssetPackRecord pack;
            CString assetPath;
            ASSERT_TRUE( ASSETSTORE_STATUS_OK == store.FindPackOfVfsPath( folder + "/Models/SM_Tri_01.gltf", pack, assetPath ) );
            const CString packId = pack.m_packId;
            CAssetConversionOutcome outcome;
            ASSERT_TRUE( ASSETSTORE_STATUS_REFUSED == store.ConvertPack( packId, outcome ) );

            scanSettings.vendorLicences.Clear();
            store.SetStorageScanSettings( scanSettings );
            {
                CAssetStorageScan scan( store );
                ASSERT_TRUE( ASSETSTORE_STATUS_OK == scan.Run( report ) );
            }
            ASSERT_TRUE( 0 == report.adopted && 1 == report.licenceChanges );
            ASSERT_TRUE( ASSETSTORE_STATUS_OK == store.ConvertPack( packId, outcome ) );
            ASSERT_TRUE( ASSETSTORE_STATUS_OK == store.GetPack( packId, pack ) );
            ASSERT_TRUE( "owned" == pack.m_licence.m_licenceClass && ASSETPACK_STATE_INGESTED == pack.m_state && !pack.m_formatsConverted.empty() );
            const CPackStorageLayout layout( pack.m_rootPath );
            ASSERT_TRUE( "SelfVendor/Made Pack" == layout.GetPackFolder() );
            ASSERT_TRUE( vfs.FileExists( layout.GetIntermediateFolder( root, "desktop" ) + "/pack.assetpack.json" ) );
            ASSERT_TRUE( !gltfBefore.IsNULLOrEmpty() && gltfBefore == ReadVfsText( folder + "/Models/SM_Tri_01.gltf" ) );
            ASSERT_FALSE( vfs.FileExists( folder + "/pack.assetpack.json" ) );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END;

    store.SetConverterHook( GUCEF_NULL );
    store.Close();
}

CString
Text( UInt32 value )
{
    return CORE::ToString( value );
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      TESTS                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

void
PerformHookUnitTests( void )
{
    GUCEF_TESTFW_SUITE_SCOPE( "ConverterHook.Unit" );

    GUCEF_TESTFW_TESTCASE( "Settings: defaults, a round trip through a data tree, and a tree that holds nothing" )
        try
        {
            CConverterHookSettings defaults;
            ASSERT_TRUE( "desktop" == defaults.cookProfile.m_name && "auto" == defaults.importer && "gltf" == defaults.exporter && defaults.cookTarget.IsNULLOrEmpty() );
            ASSERT_TRUE( defaults.convertibleKinds.end() != defaults.convertibleKinds.find( "static-model" ) && defaults.nonStandardLicenceClasses.end() != defaults.nonStandardLicenceClasses.find( "unknown" ) );

            CConverterHookSettings custom;
            custom.cookProfile.m_name = "android";
            custom.cookProfile.m_maxTextureSize = 1024;
            custom.cookTarget = "ogre";
            custom.threads = 3;
            custom.mainExtensions.clear();
            custom.mainExtensions.push_back( "mesh" );
            custom.nonStandardLicenceClasses.clear();
            CDataNode node( "conversion", GUCEF_DATATYPE_OBJECT );
            CDataNodeSerializableSettings serializerSettings;
            ASSERT_TRUE( custom.Serialize( node, serializerSettings ) );
            CConverterHookSettings back;
            ASSERT_TRUE( back.Deserialize( node, serializerSettings ) );
            ASSERT_TRUE( "android" == back.cookProfile.m_name && 1024 == back.cookProfile.m_maxTextureSize && "ogre" == back.cookTarget && 3 == back.threads );
            ASSERT_TRUE( 1 == back.mainExtensions.size() && "mesh" == back.mainExtensions[ 0 ] );

            CDataNode empty( "conversion", GUCEF_DATATYPE_OBJECT );
            CConverterHookSettings kept;
            ASSERT_TRUE( kept.Deserialize( empty, serializerSettings ) );
            ASSERT_TRUE( "desktop" == kept.cookProfile.m_name && "auto" == kept.importer && kept.mainExtensions.size() == defaults.mainExtensions.size() );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END;

    GUCEF_TESTFW_TESTCASE( "Licence record: made from the licence of the pack, the flags map, the converter applies its rules" )
        try
        {
            CConverterHookSettings settings;
            ASSETCONVERTER::CLicenceRecord record;
            CString problem;

            // no licence at all
            ASSERT_TRUE( !CLicenceRecordBuilder::Build( MakePackWithLicence( "unknown", CString::Empty, CString::Empty ), settings, record, problem ) );
            ASSERT_TRUE( "the pack has no licence record in the catalogue" == problem );

            // a licence with a standard class
            ASSERT_TRUE( CLicenceRecordBuilder::Build( MakePackWithLicence( "attribution", "CC BY 4.0", CString::Empty ), settings, record, problem ) );
            ASSERT_TRUE( !record.m_ueOnly && !record.m_referenceOnly && !record.m_restrictedOrNonStandard && !record.m_reviewed && 1 == record.m_seats );
            ASSERT_TRUE( "CC BY 4.0" == record.m_licenceName && "disk" == record.m_store && "Direct pack" == record.m_product && !record.m_id.IsNULLOrEmpty() );
            CString reason;
            ASSERT_TRUE( record.AllowsConversion( reason ) );

            // the flags
            ASSERT_TRUE( CLicenceRecordBuilder::Build( MakePackWithLicence( "attribution", "CC BY 4.0", "ueOnly" ), settings, record, problem ) && record.m_ueOnly && !record.AllowsConversion( reason ) );
            ASSERT_TRUE( CLicenceRecordBuilder::Build( MakePackWithLicence( "attribution", "CC BY 4.0", "referenceOnly" ), settings, record, problem ) && record.m_referenceOnly && !record.AllowsConversion( reason ) );
            ASSERT_TRUE( CLicenceRecordBuilder::Build( MakePackWithLicence( "attribution", "CC BY 4.0", "restrictedOrNonStandard" ), settings, record, problem ) && record.m_restrictedOrNonStandard && !record.AllowsConversion( reason ) );
            ASSERT_TRUE( CLicenceRecordBuilder::Build( MakePackWithLicence( "attribution", "CC BY 4.0", "humbleOneSeat" ), settings, record, problem ) && record.m_humbleOneSeat && record.AllowsConversion( reason ) );
            ASSERT_TRUE( record.m_restrictions.empty() );

            // the other flags of the store's licence reach the record by name, without changing the conversion
            ASSERT_TRUE( CLicenceRecordBuilder::Build( MakePackWithLicence( "attribution", "CC BY 4.0", "noMachineLearning" ), settings, record, problem ) );
            ASSERT_TRUE( record.HasRestriction( ASSETCONVERTER::CLicenceRecord::NoMachineLearning ) && 1 == record.m_restrictions.size() && record.AllowsConversion( reason ) );

            // a class that is non-standard until it is reviewed
            ASSERT_TRUE( CLicenceRecordBuilder::Build( MakePackWithLicence( "unknown", "Studio Custom Terms", CString::Empty ), settings, record, problem ) );
            ASSERT_TRUE( record.m_restrictedOrNonStandard && !record.m_reviewed && !record.AllowsConversion( reason ) );
            CAssetPackRecord reviewed = MakePackWithLicence( "unknown", "Studio Custom Terms", "reviewed" );
            ASSERT_TRUE( CLicenceRecordBuilder::Build( reviewed, settings, record, problem ) && record.m_restrictedOrNonStandard && record.m_reviewed && record.AllowsConversion( reason ) );

            // the classes that count as non-standard are a setting
            settings.nonStandardLicenceClasses.clear();
            ASSERT_TRUE( CLicenceRecordBuilder::Build( MakePackWithLicence( "unknown", "Studio Custom Terms", CString::Empty ), settings, record, problem ) && !record.m_restrictedOrNonStandard && record.AllowsConversion( reason ) );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END;

    GUCEF_TESTFW_TESTCASE( "Manifest: the folders of the conversion, the profile as the one cook profile, the cook target when there is one" )
        try
        {
            CPipelineConverterHook hook;
            CAssetConversionRequest request;
            request.pack = MakePackWithLicence( "attribution", "CC BY 4.0", CString::Empty );
            request.sourceVfsPath = "hooktest/pack/original";
            request.convertedVfsFolder = "hooktest/pack/converted/desktop";
            request.convertedPathPrefix = "converted/desktop";
            ASSETCONVERTER::CAssetPackManifest manifest;
            CString problem;
            ASSERT_TRUE( hook.BuildManifest( request, manifest, problem ) );
            ASSERT_TRUE( "pkDirect" == manifest.m_id && "disk" == manifest.m_store && "auto" == manifest.m_importer && "gltf" == manifest.m_exporter );
            ASSERT_TRUE( "hooktest/pack/original" == manifest.GetSourcePath() );
            ASSERT_TRUE( "hooktest/pack/converted/desktop/intermediate" == manifest.GetIntermediatePath() );
            // the folder of the conversion is the folder of the profile: the cooked files of the one profile go into it
            ASSERT_TRUE( "hooktest/pack/converted/desktop" == manifest.GetOutputPath() );
            ASSERT_TRUE( manifest.GetLicenceRecordPath() == "hooktest/pack/converted/desktop/licence/" + CLicenceRecordBuilder::GetRecordId( request.pack ) + ".licence.json" );
            ASSERT_TRUE( manifest.m_cookTargets.empty() && 1 == manifest.m_cookProfiles.size() && "desktop" == manifest.m_cookProfiles[ 0 ].m_name );

            CConverterHookSettings settings = hook.GetSettings();
            settings.cookTarget = "ogre";
            settings.cookProfile.m_name = "web";
            hook.SetSettings( settings );
            ASSERT_TRUE( hook.BuildManifest( request, manifest, problem ) );
            ASSERT_TRUE( 1 == manifest.m_cookTargets.size() && "ogre" == manifest.m_cookTargets[ 0 ] && "web" == manifest.m_cookProfiles[ 0 ].m_name );
            // the folder is not named after the profile: the output is the folder of the profile below it
            ASSERT_TRUE( "hooktest/pack/converted/desktop/web" == manifest.GetOutputPath() );
            request.convertedVfsFolder.Clear();
            ASSERT_FALSE( hook.BuildManifest( request, manifest, problem ) );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END;

    GUCEF_TESTFW_TESTCASE( "Manifest of the three areas: the intermediate folder is the folder of the conversion, the cooked files go to the folder of the cooked area" )
        try
        {
            CPipelineConverterHook hook;
            CAssetConversionRequest request;
            request.pack = MakePackWithLicence( "attribution", "CC BY 4.0", CString::Empty );
            request.sourceVfsPath = "hooktest/loc/original/Pack.zip";
            request.convertedVfsFolder = "hooktest/loc/intermediate/Pack.zip";
            request.convertedPathPrefix = "intermediate";
            request.cookedVfsFolder = "hooktest/loc/gucef-ogre3d/Pack.zip";
            request.cookedPathPrefix = "gucef-ogre3d";
            CConverterHookSettings settings = hook.GetSettings();
            settings.cookTarget = "ogre";
            hook.SetSettings( settings );
            ASSETCONVERTER::CAssetPackManifest manifest;
            CString problem;
            ASSERT_TRUE( hook.BuildManifest( request, manifest, problem ) );
            ASSERT_TRUE( "hooktest/loc/original/Pack.zip" == manifest.GetSourcePath() );
            ASSERT_TRUE( "hooktest/loc/intermediate/Pack.zip" == manifest.GetIntermediatePath() );
            ASSERT_TRUE( "hooktest/loc/gucef-ogre3d/Pack.zip" == manifest.GetOutputPath() );
            ASSERT_TRUE( manifest.GetLicenceRecordPath() == "hooktest/loc/intermediate/Pack.zip/licence/" + CLicenceRecordBuilder::GetRecordId( request.pack ) + ".licence.json" );
            ASSERT_TRUE( 1 == manifest.m_cookTargets.size() && "ogre" == manifest.m_cookTargets[ 0 ] );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END;

    GUCEF_TESTFW_TESTCASE( "Versions: a part with another version, a part that is gone, a cook target that came or went make a conversion stale" )
        try
        {
            CPipelineConverterHook hook;
            UInt32 gltfVersion = 0;
            UInt32 converterVersion = 0;
            ASSERT_TRUE( ASSETCONVERTER::CAssetPipeline::GetCurrentPluginVersion( "importer:gltf", gltfVersion ) );
            ASSERT_TRUE( ASSETCONVERTER::CAssetPipeline::GetCurrentPluginVersion( "converter:AssetConverterLib", converterVersion ) );
            CAssetConversionRecord record;
            record.outcome = CAssetConversionRecord::OutcomeConverted;
            record.converters.insert( CAssetConversionRecord::MakeConverterEntry( "importer:gltf", gltfVersion ) );
            record.converters.insert( CAssetConversionRecord::MakeConverterEntry( "converter:AssetConverterLib", converterVersion ) );
            CString reason;
            ASSERT_TRUE( !hook.IsConversionStale( record, reason ) );

            record.converters.insert( CAssetConversionRecord::MakeConverterEntry( "importer:gltf", gltfVersion + 1 ) );
            record.converters.erase( CAssetConversionRecord::MakeConverterEntry( "importer:gltf", gltfVersion ) );
            ASSERT_TRUE( hook.IsConversionStale( record, reason ) );
            ASSERT_TRUE( reason.HasSubstr( "importer:gltf" ) >= 0 && reason.HasSubstr( "version " + Text( gltfVersion ) ) >= 0 );

            record.converters.clear();
            record.converters.insert( CAssetConversionRecord::MakeConverterEntry( "importer:nosuchformat", 1 ) );
            ASSERT_TRUE( hook.IsConversionStale( record, reason ) && reason.HasSubstr( "is not loaded" ) >= 0 );

            // the cooker of the settings
            record.converters.clear();
            record.converters.insert( CAssetConversionRecord::MakeConverterEntry( "converter:AssetConverterLib", converterVersion ) );
            CConverterHookSettings settings = hook.GetSettings();
            settings.cookTarget = "ogre";
            hook.SetSettings( settings );
            ASSERT_TRUE( hook.IsConversionStale( record, reason ) && reason.HasSubstr( "cook target ogre" ) >= 0 );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END;

    GUCEF_TESTFW_TESTCASE( "Hook: refused packs write nothing, cancel stops the run before and during, a run reports its progress" )
        try
        {
            MountFreshDirectory( "hk_direct", "hooktest/direct" );
            ASSERT_TRUE( WriteGltfPack( "hooktest/direct/src", "Direct", "{ \"name\": \"CC BY 4.0\" }", 4 ) );
            VFS::CVFS& vfs = VFS::CVfsGlobal::Instance()->GetVfs();
            CPipelineConverterHook hook;
            ASSERT_TRUE( hook.CanConvert( MakeModelAsset( "SM_Tri_01", "Models/SM_Tri_01.gltf" ) ) );
            CAssetRecord texture;
            texture.m_kind = "texture";
            ASSERT_FALSE( hook.CanConvert( texture ) );

            // a package of an engine, which the store has no kind of its own for: convertible, an importer reads packages; a note is not
            CAssetRecord package;
            package.m_kind = "other";
            package.m_originalPath = "Characters/Hero/Hero.uasset";
            ASSERT_TRUE( hook.CanConvert( package ) );
            CAssetRecord notes;
            notes.m_kind = "other";
            notes.m_originalPath = "Characters/Hero/readme.txt";
            ASSERT_FALSE( hook.CanConvert( notes ) );
            CAssetRecord unnamed;
            unnamed.m_kind = "other";
            ASSERT_FALSE( hook.CanConvert( unnamed ) );

            TAssetRecordVector assets;
            for ( UInt32 m=1; m<=4; ++m )
                assets.push_back( MakeModelAsset( "SM_Tri_0" + Text( m ), "Models/SM_Tri_0" + Text( m ) + ".gltf" ) );

            CAssetConversionRequest request;
            request.sourceVfsPath = "hooktest/direct/src";
            request.convertedPathPrefix = "converted/desktop";

            // refused: no licence, nothing is written
            request.pack = MakePackWithLicence( "unknown", CString::Empty, CString::Empty );
            request.convertedVfsFolder = "hooktest/direct/refused/converted/desktop";
            CAssetConversionOutcome outcome;
            ASSERT_TRUE( ASSETSTORE_STATUS_REFUSED == hook.ConvertPack( request, assets, outcome ) );
            ASSERT_TRUE( outcome.message == "the pack has no licence record in the catalogue" );
            ASSERT_FALSE( vfs.DirExists( "hooktest/direct/refused" ) );
            for ( size_t a=0; a<assets.size(); ++a )
                ASSERT_TRUE( assets[ a ].m_convertedPath.IsNULLOrEmpty() );

            // asked to stop before it starts
            request.pack = MakePackWithLicence( "attribution", "CC BY 4.0", CString::Empty );
            request.convertedVfsFolder = "hooktest/direct/cancelled/converted/desktop";
            CTestObserver stopped( 0 );
            request.observer = &stopped;
            outcome = CAssetConversionOutcome();
            ASSERT_TRUE( ASSETSTORE_STATUS_CANCELLED == hook.ConvertPack( request, assets, outcome ) );
            for ( size_t a=0; a<assets.size(); ++a )
                ASSERT_TRUE( assets[ a ].m_convertedPath.IsNULLOrEmpty() );
            ASSERT_TRUE( vfs.FileExists( "hooktest/direct/cancelled/converted/desktop/report.json" ) );
            ASSERT_TRUE( ReadVfsText( "hooktest/direct/cancelled/converted/desktop/report.json" ).HasSubstr( "\"cancelled\": true" ) >= 0 );

            // asked to stop after the first asset
            request.convertedVfsFolder = "hooktest/direct/midway/converted/desktop";
            CTestObserver midway( 1 );
            request.observer = &midway;
            outcome = CAssetConversionOutcome();
            ASSERT_TRUE( ASSETSTORE_STATUS_CANCELLED == hook.ConvertPack( request, assets, outcome ) );
            ASSERT_TRUE( midway.progress >= 1 && midway.progress <= 4 );
            for ( size_t a=0; a<assets.size(); ++a )
                ASSERT_TRUE( assets[ a ].m_convertedPath.IsNULLOrEmpty() );

            // not stopped: every asset reports and gets its converted file
            request.convertedVfsFolder = "hooktest/direct/done/converted/desktop";
            CTestObserver watching( -1 );
            request.observer = &watching;
            outcome = CAssetConversionOutcome();
            ASSERT_TRUE( ASSETSTORE_STATUS_OK == hook.ConvertPack( request, assets, outcome ) );
            ASSERT_TRUE( 4 == watching.progress && 4 == outcome.record.convertedCount && 0 == outcome.record.failedCount );
            for ( size_t a=0; a<assets.size(); ++a )
            {
                ASSERT_TRUE( assets[ a ].m_convertedPath.HasSubstr( "converted/desktop/" ) == 0 && "gltf" == assets[ a ].m_convertedFormat );
                ASSERT_TRUE( vfs.FileExists( "hooktest/direct/done/" + assets[ a ].m_convertedPath ) );
            }
            ASSERT_TRUE( outcome.record.reportPath == "converted/desktop/report.json" && HasConverter( outcome.record, "importer:gltf" ) );

            // the same again: the cache of the converter answers
            CAssetConversionOutcome again;
            CTestObserver watchingAgain( -1 );
            request.observer = &watchingAgain;
            ASSERT_TRUE( ASSETSTORE_STATUS_OK == hook.ConvertPack( request, assets, again ) );
            ASSERT_TRUE( 4 == again.record.cachedCount && 0 == again.record.convertedCount );
            for ( size_t a=0; a<assets.size(); ++a )
                ASSERT_TRUE( !assets[ a ].m_convertedPath.IsNULLOrEmpty() );
            UnmountDirectory( "hk_direct" );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END;
}

/*-------------------------------------------------------------------------*/

void
PerformHookPrimaryStoreVfsTablesTests( void )
{
    GUCEF_TESTFW_SUITE_SCOPE( "ConverterHook.VfsTables" );

    SHookFixture fixture;
    fixture.label = "vfstables";
    fixture.base = "hooktest/vfstables";
    MountFreshDirectory( "vfstables_catalogue", "hooktest/vfstables/catalogue" );
    fixture.database.backendName = "vfstables";
    fixture.database.database = "hooktest/vfstables/catalogue/db";
    fixture.database.backendOptions.SetAllowMultipleValues( false );
    fixture.database.backendOptions.Set( "syncWrites", CVariant( "false" ) );
    RunHookSuite( fixture );
    UnmountDirectory( "vfstables_catalogue" );
}

/*-------------------------------------------------------------------------*/

void
PerformHookPrimaryStorePostgreSqlTests( void )
{
    GUCEF_TESTFW_SUITE_SCOPE( "ConverterHook.PostgreSql" );

    CString connectionString;
    if ( !GetPostgreSqlConnectionString( connectionString ) )
    {
        GUCEF_LOG( LOGLEVEL_IMPORTANT, "ConverterHook.PostgreSql: GUCEF_TEST_POSTGRESQL is not set, the PostgreSQL tests are skipped" );
        GUCEF_TESTFW_TESTCASE( "PostgreSQL: the converter hook against a PostgreSQL test database" )
            GUCEF_TESTFW_SKIP( "GUCEF_TEST_POSTGRESQL is not set" );
        GUCEF_TESTFW_TESTCASE_END;
        return;
    }

    SHookFixture fixture;
    fixture.label = "postgresql";
    fixture.base = "hooktest/postgresql";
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
    fixture.database.backendOptions.Set( "applicationName", CVariant( "AssetStoreConverterHook_TestApp" ) );
    fixture.database.backendOptions.Set( "connectTimeout", CVariant( "10" ) );
    fixture.database.backendOptions.Set( "maxRowsPerStatement", CVariant( "500" ) );

    // the password of the environment goes through a credential store, as the settings of an application would have it
    AUTH::CMemoryCredentialStore credentials;
    const char* password = getenv( "PGPASSWORD" );
    if ( GUCEF_NULL != password && '\0' != password[ 0 ] )
    {
        AUTH::CSecretString secret( ( CString( password ) ) );
        credentials.Store( "gucefASSETSTORE.test", "catalogue", secret );
        fixture.credentials = &credentials;
    }
    GUCEF_LOG( LOGLEVEL_NORMAL, "ConverterHook.PostgreSql: testing in schema \"" << schema << "\"" );
    RunHookSuite( fixture );

    // the schema of this run goes
    GUCEF_TESTFW_TESTCASE( "PostgreSQL: the schema of the converter hook run is dropped" )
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
                    CString dropError;
                    ASSERT_TRUE( DATATABLE_STATUS_OK == connection->Execute( "DROP SCHEMA " + DBPLUGIN::POSTGRESQL::CPostgreSqlSql::QuoteIdentifier( schema ) + " CASCADE", dropError ) );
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

/*-------------------------------------------------------------------------*/
