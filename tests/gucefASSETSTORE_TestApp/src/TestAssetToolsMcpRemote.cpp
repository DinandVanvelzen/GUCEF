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
#include <algorithm>
#include "dvcppstringutils.h"
#include "dvcppfileutils.h"
#include "CDataNode.h"
#include "gucefMT_CScopeMutex.h"
#include "gucefMT_CTAtomic.h"
#include "gucefCORE_CCoreGlobal.h"
#include "gucefCORE_CASync.h"
#include "gucefCORE_Logging.h"
#include "gucefCOMCORE_CComCoreGlobal.h"
#include "gucefCOM_CJsonRpcEndpoint.h"
#include "gucefAUTH_CMemoryCredentialStore.h"
#include "gucefDRNUTILS_RemoteServiceTypes.h"
#include "gucefASSETSTORE_CAssetStoreGlobal.h"
#include "gucefASSETSTORE_CAssetServiceOperations.h"
#include "gucefASSETSTORE_CAssetServiceNotice.h"
#include "gucefASSETSTORE_CAssetToolCatalogue.h"
#include "gucefASSETSTORE_CAssetToolSet.h"
#include "gucefASSETSTORE_CAssetStoreServiceKeeper.h"
#include "gucefASSETSTORE_CRemoteAssetStoreService.h"
#include "gucefASSETSTORE_CPrimaryAssetStore.h"
#include "dbpluginPOSTGRESQL_CPostgreSqlClient.h"
#include "dbpluginPOSTGRESQL_CPostgreSqlConnection.h"
#include "dbpluginPOSTGRESQL_CPostgreSqlSql.h"
#include "dbpluginPOSTGRESQL_CPostgreSqlSettings.h"
#include "TestAssetStoreSupport.h"
#include "TestAssetStoreRemoteWorld.h"
#include "TestToolsFixture.h"
#include "TestToolsFakeService.h"
#include "TestToolsConverterHook.h"
#include "TestAssetToolsMcpRemote.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

using namespace GUCEF;
using namespace GUCEF::CORE;
using namespace GUCEF::ASSETSTORE;
using namespace ASSETSTORETEST;

namespace {

/** A backend of the side by side runs */
struct SToolsRemoteFixture
{
    CString label;
    CString base;
    COMCORE::CDatabaseClientSettings database;
    AUTH::ICredentialStore* credentials;

    SToolsRemoteFixture( void ) : label(), base(), database(), credentials( GUCEF_NULL ) {}
};

/** The members of a result that differ per call by nature: tokens, ids of jobs and sets, times */
void
StripVolatile( CDataNode& node )
{
    static const char* const volatileNames[] = { "changeToken", "expiresUtc", "expiresUtcMs", "requestKey", "jobId", "serviceJobId", "setId",
                                                 "commandId", "createdUtc", "startedUtc", "endedUtc", "resultUri", "uploadId", "readAtUtc" };
    const UInt32 count = (UInt32) ( sizeof( volatileNames ) / sizeof( volatileNames[ 0 ] ) );
    for ( UInt32 i=0; i<count; ++i )
    {
        node.DelAttribute( volatileNames[ i ] );
        while ( node.DelChild( volatileNames[ i ] ) ) {}
    }
    CDataNode::iterator c = node.Begin();
    while ( c != node.End() )
    {
        StripVolatile( *(*c) );
        ++c;
    }
}

/** The result of a call as text without its volatile members: the structured content, else the error */
CString
Normalised( const CDataNode& response )
{
    const CDataNode* structured = CToolsFixture::Structured( response );
    CDataNode copy;
    if ( GUCEF_NULL != structured )
        copy.Copy( *structured );
    else
    if ( GUCEF_NULL != response.FindChild( "error" ) )
        copy.Copy( *response.FindChild( "error" ) );
    StripVolatile( copy );
    CString text;
    COM::CJsonRpcEndpoint::ToJsonText( copy, text );
    return text;
}

/** Calls the tool on both fixtures; true when both answer and the answers are the same apart from their volatile members */
bool
SameOnBoth( CToolsFixture& local, CToolsFixture& remote, const CString& tool, const CString& arguments, CDataNode& remoteResponse, UInt32 timeoutMs = 30000 )
{
    CDataNode localResponse;
    if ( !local.Call( tool, arguments, localResponse, timeoutMs ) || !remote.Call( tool, arguments, remoteResponse, timeoutMs ) )
    {
        GUCEF_ERROR_LOG( LOGLEVEL_IMPORTANT, "AssetToolsMcpRemote: " << tool << " was not answered" );
        return false;
    }
    // a protocol error (an output that does not match the schema of the tool) is no answer
    if ( 0 != CToolsFixture::ProtocolError( localResponse ) || 0 != CToolsFixture::ProtocolError( remoteResponse ) )
    {
        GUCEF_ERROR_LOG( LOGLEVEL_IMPORTANT, "AssetToolsMcpRemote: " << tool << " was answered with a protocol error" );
        return false;
    }
    const CString inProcess = Normalised( localResponse );
    const CString overTheWire = Normalised( remoteResponse );
    if ( inProcess == overTheWire )
    {
        GUCEF_LOG( LOGLEVEL_NORMAL, "AssetToolsMcpRemote: " << tool << " answers the same in process and remotely (" << ( overTheWire.ByteSize() - 1 ) << " bytes)" );
        return true;
    }
    GUCEF_ERROR_LOG( LOGLEVEL_IMPORTANT, "AssetToolsMcpRemote: " << tool << " differs:\n in process: " << inProcess << "\n remote:     " << overTheWire );
    return false;
}

CAssetStoreServiceConfig
MakeConfig( const SToolsRemoteFixture& fixture, CIAssetConverterHook* hook )
{
    CAssetStoreServiceConfig config;
    config.primaryStore.locations.clear();
    CAssetStorageLocation main;
    main.locationId = "main";
    main.name = "Main";
    main.vfsRoot = fixture.base + "/main";
    config.primaryStore.locations.push_back( main );
    config.primaryStore.defaultLocationId = "main";
    config.primaryStore.analysisConcurrency = 1;
    config.primaryStore.database = fixture.database;
    config.credentialStore = fixture.credentials;
    if ( GUCEF_NULL != fixture.credentials )
    {
        config.primaryStore.credentialProvider = "gucefASSETSTORE.test";
        config.primaryStore.credentialAccount = "catalogue";
    }
    CAssetSourcePolicy disk;
    disk.sourceId = "disk";
    disk.mode = ASSETINGEST_MODE_MANUAL;
    disk.keep = ASSETKEEP_ORIGINAL;
    config.primaryStore.SetPolicy( disk );
    config.loadDownloadQueue = false;
    config.converterHook = hook;
    return config;
}

CAssetToolSetSettings
MakeToolSettings( const CString& name, const CString& base )
{
    CAssetToolSetSettings settings;
    settings.name = name;
    settings.confirmWrites = CAssetToolSetSettings::ConfirmNever;
    settings.jobPollIntervalMs = 10;
    settings.defaultWaitMs = 0;
    settings.exposureCheckIntervalMs = 100;
    CAssetToolRoot work;
    work.id = "work";
    work.kind = CAssetToolRoot::KindWork;
    work.vfsPath = base + "/work";
    work.writable = true;
    settings.roots.push_back( work );
    return settings;
}

CAssetToolsExposure
EverythingUnattended( void )
{
    CAssetToolsExposure exposure;
    exposure.m_convertEnabled = true;
    exposure.m_authorEnabled = true;
    exposure.m_storeEnabled = true;
    exposure.m_catalogEnabled = true;
    exposure.m_publishEnabled = true;
    exposure.m_unattendedPublish = true;
    exposure.m_origin = "test";
    return exposure;
}

bool
WaitForJobEnd( CIAssetStoreService& service, const CString& jobId, CToolsFixture& fixture, UInt32 timeoutMs )
{
    CAssetJobEntry job;
    for ( UInt32 waited=0; waited<timeoutMs; waited+=10 )
    {
        if ( ASSETSTORE_STATUS_OK == service.GetJob( jobId, job ) && job.IsEnded() )
            return true;
        fixture.Pump( 10 );
    }
    return false;
}

void
DropSchema( const SToolsRemoteFixture& fixture, const CString& schema )
{
    CPrimaryAssetStoreSettings settings;
    settings.database = fixture.database;
    if ( GUCEF_NULL != fixture.credentials )
    {
        settings.credentialProvider = "gucefASSETSTORE.test";
        settings.credentialAccount = "catalogue";
    }
    COMCORE::CDatabaseClientSettings databaseSettings;
    CString error;
    if ( !settings.GetDatabaseSettingsWithCredentials( fixture.credentials, databaseSettings, error ) )
        return;
    COMCORE::CIDatabaseClientPtr client = COMCORE::CComCoreGlobal::Instance()->GetDatabaseClientFactory().Create( "postgresql" );
    if ( client.IsNULL() || !client->Open( databaseSettings ) )
        return;
    DBPLUGIN::POSTGRESQL::CPostgreSqlConnectionPtr connection = static_cast< DBPLUGIN::POSTGRESQL::CPostgreSqlClient* >( client.GetPointerAlways() )->GetConnection();
    if ( !connection.IsNULL() )
    {
        MT::CScopeMutex lock( connection->GetLock(), GUCEF_MT_INFINITE_LOCK_TIMEOUT );
        CString dropError;
        connection->Execute( "DROP SCHEMA " + DBPLUGIN::POSTGRESQL::CPostgreSqlSql::QuoteIdentifier( schema ) + " CASCADE", dropError );
    }
    client->Close();
}

/** Sends calls on a thread of the pool, as the tools do, without waiting for their answers */
class CCallSender
{
    public:

    TAssetStoreServicePtr service;
    MT::CTAtomic< UInt32 > sent;

    CCallSender( void ) : service(), sent( 0 ) {}

    bool Run( void )
    {
        for ( UInt32 i=0; i<5000; ++i )
        {
            service->GetServiceInfoAsync();
            ++sent;
            if ( !service->IsOpen() )
                break;
        }
        return true;
    }
};

/** Pumps until the condition of the keeper holds or the time is up */
bool
PumpUntilUsable( CAssetStoreServiceKeeper& keeper, CIAssetStoreService& service, bool usable, UInt32 timeoutMs )
{
    for ( UInt32 waited=0; waited<timeoutMs; waited+=20 )
    {
        if ( usable == ( keeper.IsUsable() && service.IsCatalogueAvailable() ) )
            return true;
        PumpFor( 20 );
    }
    return false;
}

void
RunSideBySide( SToolsRemoteFixture& fixture )
{
    const CString base = fixture.base;
    MountFreshDirectory( fixture.label + "_main", base + "/main" );
    MountFreshDirectory( fixture.label + "_source", base + "/source" );
    MountFreshDirectory( fixture.label + "_work", base + "/work" );
    bool written = WriteVfsFile( base + "/source/Barrels/pack.json", CString( "{ \"title\": \"Barrels\", \"author\": \"Wood Works\", \"tags\": [ \"barrel\" ], \"licence\": { \"name\": \"CC0 1.0\" } }" ) );
    written = WriteVfsFile( base + "/source/Barrels/SM_Barrel_01.fbx", CString( "a barrel" ) ) && written;
    written = WriteVfsFile( base + "/source/Forge_Weapons/pack.json", CString( "{ \"title\": \"Forge Weapons\", \"author\": \"Forge Works\", \"tags\": [ \"sword\" ], "
                                                                               "\"licence\": { \"name\": \"Restricted\", \"restrictions\": [ \"noMachineLearning\" ] } }" ) ) && written;
    written = WriteVfsFile( base + "/source/Forge_Weapons/SM_Wep_Sword_01.fbx", CString( "a sword" ) ) && written;
    const CString rigMap = "{ \"format\": \"gucef.rigmap\", \"bones\": \"remote\" }";
    written = WriteVfsFile( base + "/work/pub/intermediate/SM_Barrel_01.rigmap.json", rigMap ) && written;

    CToolsTestConverterHook hook;
    CRemoteAssetStoreWorld world( "toolsremote_" + fixture.label );
    CString error;
    const bool started = world.StartServer( MakeConfig( fixture, &hook ), error );
    CString barrelPack;
    CString swordPack;
    if ( started )
    {
        const char* const packs[] = { "Barrels", "Forge_Weapons" };
        for ( UInt32 p=0; p<2; ++p )
        {
            CAssetIngestRequest ingest;
            ingest.sourceId = "disk";
            ingest.contentPath = base + "/source/" + packs[ p ];
            CAssetIngestResult ingested;
            if ( ASSETSTORE_STATUS_OK == world.serverService->Ingest( CString::Empty, ingest, ingested ) )
                ( 0 == p ? barrelPack : swordPack ) = ingested.packId;
        }
    }
    // the device of the MCP process: the roles a pairing window for it grants (owner, mcp)
    CString::StringSet roles;
    roles.insert( "mcp" );
    TAssetStoreServicePtr remotePtr = started ? world.MakeClient( "toolsmcp", error, &roles ) : TAssetStoreServicePtr();
    const bool connected = !remotePtr.IsNULL() && ASSETSTORE_STATUS_OK == remotePtr->Open();
    GUCEF_TESTFW_TESTCASE( ( fixture.label + ": tools remote: the server holds two ingested packs and the device of the MCP process connects" ).C_String() )
        ASSERT_TRUE( written && started && !barrelPack.IsNULLOrEmpty() && !swordPack.IsNULLOrEmpty() && connected );
    GUCEF_TESTFW_TESTCASE_END;
    if ( !connected || barrelPack.IsNULLOrEmpty() )
    {
        if ( !remotePtr.IsNULL() )
            remotePtr->Close();
        world.StopServer();
        return;
    }

    GUCEF_TESTFW_CLASSIFIED_TESTCASE( ( fixture.label + ": tools remote: the tools answer through CRemoteAssetStoreService as they do on the in-process service: search, packs, the converter, the reprocessing plan, previews of the catalog and publication writes" ).C_String(), ASSETSTORETEST::VfsTablesTraits( fixture.label ) )
        try
        {
            CToolsFixture local( world.serverService, MakeToolSettings( "tpl-" + fixture.label.ReplaceChar( '_', '-' ), base ) );
            CToolsFixture remote( remotePtr, MakeToolSettings( "tpr-" + fixture.label.ReplaceChar( '_', '-' ), base ) );
            ASSERT_TRUE( local.ok && remote.ok );
            if ( !local.ok || !remote.ok )
                GUCEF_ERROR_LOG( LOGLEVEL_IMPORTANT, "AssetToolsMcpRemote: the tool sets were not registered: " << local.error << " / " << remote.error );
            local.SetExposure( EverythingUnattended() );
            remote.SetExposure( EverythingUnattended() );
            remote.Pump( 200 );

            // the same tool list: the server carries out every operation the tools need
            CString::StringVector localNames;
            CString::StringVector remoteNames;
            ASSERT_TRUE( local.ListTools( localNames ) && remote.ListTools( remoteNames ) && localNames == remoteNames );

            CDataNode response;
            ASSERT_TRUE( SameOnBoth( local, remote, "store_search", "{\"text\":\"barrel\"}", response ) && 1 <= CToolsFixture::CountItems( response ) );
            const CDataNode* items = GUCEF_NULL != CToolsFixture::Structured( response ) ? CToolsFixture::Structured( response )->FindChild( "items" ) : GUCEF_NULL;
            const CString barrelAsset = GUCEF_NULL != items && items->GetNrOfChildNodes() > 0 ? CToolsFixture::Attr( items->GetChildAtIndex( 0 ), "storeAssetId" ) : CString::Empty;
            ASSERT_TRUE( !barrelAsset.IsNULLOrEmpty() );
            if ( barrelAsset.IsNULLOrEmpty() )
                throw 1;
            ASSERT_TRUE( SameOnBoth( local, remote, "store_search", "{\"text\":\"sword\",\"resultKind\":\"packs\"}", response ) && 1 <= CToolsFixture::CountItems( response ) );
            ASSERT_TRUE( SameOnBoth( local, remote, "store_pack", "{\"storePackId\":\"" + barrelPack + "\"}", response ) && !CToolsFixture::IsToolError( response ) );
            const CString catalogueRevision = CToolsFixture::StructuredAttr( response, "catalogueRevision" );
            ASSERT_TRUE( SameOnBoth( local, remote, "store_asset", "{\"storeAssetId\":\"" + barrelAsset + "\"}", response ) && !CToolsFixture::IsToolError( response ) );

            // the converter of the server answers the pipeline tools
            ASSERT_TRUE( SameOnBoth( local, remote, "pack_get", "{\"packId\":\"plain\"}", response ) && !CToolsFixture::IsToolError( response ) );
            ASSERT_TRUE( SameOnBoth( local, remote, "convert_plan", "{\"packId\":\"plain\"}", response ) && 0 == CToolsFixture::ProtocolError( response ) && !CToolsFixture::IsToolError( response ) );
            ASSERT_TRUE( "3" == CToolsFixture::Attr( CToolsFixture::Structured( response )->FindChild( "counts" ), "cook" ) );
            ASSERT_TRUE( SameOnBoth( local, remote, "licence_check", "{\"packId\":\"nml-pack\"}", response ) && "allowed" == CToolsFixture::StructuredAttr( response, "contentExposure" ) );
            ASSERT_TRUE( SameOnBoth( local, remote, "licence_check", "{\"packId\":\"held-pack\"}", response ) && "withheld" == CToolsFixture::StructuredAttr( response, "contentExposure" ) );
            ASSERT_TRUE( SameOnBoth( local, remote, "reprocess_plan", "{\"storePackId\":\"" + barrelPack + "\",\"operation\":\"pack_regenerate_intermediate\"}", response ) );
            ASSERT_TRUE( SameOnBoth( local, remote, "render_sheet", "{\"targets\":[{\"packId\":\"plain\",\"assetPath\":\"a.fbx\"}]}", response ) && "false" == CToolsFixture::StructuredAttr( response, "supported" ) );

            // the history before any publication, and the previews of the writes
            ASSERT_TRUE( SameOnBoth( local, remote, "asset_history", "{\"storeAssetId\":\"" + barrelAsset + "\"}", response ) && !CToolsFixture::IsToolError( response ) );
            const CString metadata = "\"storePackId\":\"" + barrelPack + "\",\"expectedRevision\":" + catalogueRevision + ",\"title\":\"Oak Barrels\"";
            ASSERT_TRUE( SameOnBoth( local, remote, "pack_metadata_set", "{" + metadata + "}", response ) && "false" == CToolsFixture::StructuredAttr( response, "written" ) );
            const CString metadataToken = CToolsFixture::StructuredAttr( response, "changeToken" );
            const CString tags = "\"storeAssetId\":\"" + barrelAsset + "\",\"add\":[\"oak\"]";
            ASSERT_TRUE( SameOnBoth( local, remote, "asset_tags_set", "{" + tags + "}", response ) && "false" == CToolsFixture::StructuredAttr( response, "written" ) );
            const CString tagsToken = CToolsFixture::StructuredAttr( response, "changeToken" );
            const CString publish = "\"storePackId\":\"" + barrelPack + "\",\"notes\":\"a mapping for the barrel\",\"sourceRooted\":\"work:pub\",\"assets\":[{\"storeAssetId\":\"" + barrelAsset +
                                    "\",\"baseRevision\":0,\"files\":[{\"kind\":\"rig-mapping\",\"relativePath\":\"SM_Barrel_01.rigmap.json\"}]}]";
            ASSERT_TRUE( SameOnBoth( local, remote, "revision_publish", "{" + publish + "}", response ) && !CToolsFixture::IsToolError( response ) );
            const CString publishToken = CToolsFixture::StructuredAttr( response, "changeToken" );
            ASSERT_TRUE( !metadataToken.IsNULLOrEmpty() && !tagsToken.IsNULLOrEmpty() && !publishToken.IsNULLOrEmpty() );

            // the writes through the remote tools, then both sides read the same catalogue and history
            ASSERT_TRUE( remote.Call( "pack_metadata_set", "{" + metadata + ",\"apply\":true,\"changeToken\":\"" + metadataToken + "\"}", response ) && "true" == CToolsFixture::StructuredAttr( response, "written" ) );
            ASSERT_TRUE( remote.Call( "asset_tags_set", "{" + tags + ",\"apply\":true,\"changeToken\":\"" + tagsToken + "\"}", response ) && "true" == CToolsFixture::StructuredAttr( response, "written" ) );
            ASSERT_TRUE( remote.Call( "revision_publish", "{" + publish + ",\"apply\":true,\"changeToken\":\"" + publishToken + "\"}", response, 60000 ) && "true" == CToolsFixture::StructuredAttr( response, "written" ) );
            const CString publishJob = CToolsFixture::StructuredAttr( response, "serviceJobId" );
            ASSERT_TRUE( !publishJob.IsNULLOrEmpty() && WaitForJobEnd( *world.serverService, publishJob, remote, 60000 ) );
            remote.Pump( 200 );
            ASSERT_TRUE( SameOnBoth( local, remote, "store_pack", "{\"storePackId\":\"" + barrelPack + "\"}", response ) && 0 <= remote.GetTranscript().HasSubstr( "Oak Barrels" ) );
            ASSERT_TRUE( SameOnBoth( local, remote, "store_search", "{\"text\":\"oak\"}", response ) && 1 <= CToolsFixture::CountItems( response ) );
            ASSERT_TRUE( SameOnBoth( local, remote, "asset_history", "{\"storeAssetId\":\"" + barrelAsset + "\"}", response ) && 1 <= CToolsFixture::CountItems( response ) );
            const CDataNode* history = GUCEF_NULL != CToolsFixture::Structured( response ) ? CToolsFixture::Structured( response )->FindChild( "items" ) : GUCEF_NULL;
            const CDataNode* newest = GUCEF_NULL != history && history->GetNrOfChildNodes() > 0 ? history->GetChildAtIndex( 0 ) : GUCEF_NULL;
            ASSERT_TRUE( "1" == CToolsFixture::Attr( newest, "revision" ) && "agent" == CToolsFixture::Attr( newest, "authorKind" ) );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END;

    GUCEF_TESTFW_CLASSIFIED_TESTCASE( ( fixture.label + ": tools remote: a service that cannot be reached at the start, refuses the link after the device was revoked, and is reachable again after a new pairing is opened again by the keeper without a person; the operations it lists are known without a call" ).C_String(), ASSETSTORETEST::VfsTablesTraits( fixture.label ) )
        try
        {
            // a second device of the MCP process, paired while the host runs, opened while it does not
            TAssetStoreServicePtr keptPtr = world.MakeClient( "toolskeeper", error, &roles );
            ASSERT_TRUE( !keptPtr.IsNULL() );
            world.StopHost();
            ASSERT_TRUE( ASSETSTORE_STATUS_OK != keptPtr->Open() );
            CAssetStoreServiceKeeper keeper( keptPtr, world.pulse, 100, 400 );
            keeper.Start();
            CToolsFixture kept( keptPtr, MakeToolSettings( "tpk-" + fixture.label.ReplaceChar( '_', '-' ), base ) );
            ASSERT_TRUE( kept.ok );
            kept.SetExposure( EverythingUnattended() );
            CDataNode response;
            ASSERT_TRUE( kept.Call( "store_search", "{\"text\":\"barrel\"}", response, 60000 ) && CToolsFixture::IsToolError( response ) );
            // not reachable, to be tried again: not cancelled
            ASSERT_TRUE( "backend-unavailable" == CToolsFixture::ErrorCode( response ) );
            ASSERT_TRUE( "true" == CToolsFixture::Attr( CToolsFixture::Structured( response )->FindChild( "error" ), "retryable" ) );
            PumpFor( 1500 );
            ASSERT_TRUE( kept.Call( "store_search", "{\"text\":\"barrel\"}", response, 60000 ) && "backend-unavailable" == CToolsFixture::ErrorCode( response ) );

            // the host comes back: the service becomes usable by itself
            ASSERT_TRUE( world.StartHost( error ) );
            ASSERT_TRUE( PumpUntilUsable( keeper, *keptPtr, true, 30000 ) );
            PumpFor( 200 );
            // the operations of the server are known from its connection: a listed operation is not refused as too old
            CAssetServiceDocument tagged;
            CString::StringSet add;
            add.insert( "kept" );
            CString::StringSet remove;
            CAssetSearchQuery query;
            query.m_text = "barrel";
            CAssetSearchResultPage page;
            ASSERT_TRUE( ASSETSTORE_STATUS_OK == world.serverService->Search( query, page ) && !page.m_hits.empty() );
            ASSERT_TRUE( ASSETSTORE_STATUS_OK == keptPtr->SetAssetTags( CString::Empty, page.m_hits[ 0 ].m_assetId, add, remove, tagged ) );
            ASSERT_TRUE( kept.Call( "store_search", "{\"text\":\"barrel\"}", response, 60000 ) && !CToolsFixture::IsToolError( response ) && 1 <= CToolsFixture::CountItems( response ) );
            const UInt32 attemptsBefore = keeper.GetAttemptCount();

            // revoked: the link is refused for good; a new pairing under the same slot, and the keeper opens the service again with it
            CRemoteAssetStoreService* keptRemote = static_cast< CRemoteAssetStoreService* >( keptPtr.GetPointerAlways() );
            const CString deviceId = GUCEF_NULL != keptRemote->GetConnection() ? keptRemote->GetConnection()->GetDeviceId() : CString::Empty;
            ASSERT_TRUE( !deviceId.IsNULLOrEmpty() && world.host->RevokeDevice( deviceId, "test", DRNUTILS::CRemoteServiceHost::LocalAdmin, error ) );
            ASSERT_TRUE( PumpUntilUsable( keeper, *keptPtr, false, 30000 ) );
            for ( UInt32 waited=0; waited<30000 && keeper.GetAttemptCount() <= attemptsBefore; waited+=20 )
                PumpFor( 20 );
            ASSERT_TRUE( keeper.GetAttemptCount() > attemptsBefore && !keptPtr->IsCatalogueAvailable() );
            ASSERT_TRUE( world.Pair( "toolskeeper", error, &roles ) );
            ASSERT_TRUE( PumpUntilUsable( keeper, *keptPtr, true, 30000 ) );
            ASSERT_TRUE( kept.Call( "store_search", "{\"text\":\"barrel\"}", response, 60000 ) && !CToolsFixture::IsToolError( response ) && 1 <= CToolsFixture::CountItems( response ) );
            keeper.Stop();
            keptPtr->Close();
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END;

    GUCEF_TESTFW_TESTCASE( ( fixture.label + ": tools remote: local_upload through the remote service, with and without a request key: the command ids of its calls are ones the service takes, and the pack is in the store" ).C_String() )
        try
        {
            MountFreshDirectory( fixture.label + "_upload", base + "/upload" );
            ASSERT_TRUE( WriteVfsFile( base + "/upload/Crate/pack.json", CString( "{ \"title\": \"Crates\" }" ) ) );
            ASSERT_TRUE( WriteVfsFile( base + "/upload/Crate/SM_Crate_01.fbx", CString( "a crate" ) ) );
            ASSERT_TRUE( WriteVfsFile( base + "/upload/Keg/pack.json", CString( "{ \"title\": \"Kegs\" }" ) ) );
            ASSERT_TRUE( WriteVfsFile( base + "/upload/Keg/SM_Keg_01.fbx", CString( "a keg" ) ) );
            CAssetToolSetSettings settings = MakeToolSettings( "tpu-" + fixture.label.ReplaceChar( '_', '-' ), base );
            CAssetToolRoot uploads;
            uploads.id = "uploads";
            uploads.kind = CAssetToolRoot::KindUpload;
            uploads.vfsPath = base + "/upload";
            uploads.licenceClass = "owned";
            settings.roots.push_back( uploads );
            CToolsFixture uploader( remotePtr, settings );
            ASSERT_TRUE( uploader.ok );
            uploader.SetExposure( EverythingUnattended() );
            uploader.Pump( 200 );
            CDataNode response;
            ASSERT_TRUE( uploader.Call( "local_upload", "{\"path\":\"uploads:Crate\",\"name\":\"Crates\",\"waitMs\":60000,\"requestKey\":\"crate-1\"}", response, 90000 ) && !CToolsFixture::IsToolError( response ) );
            ASSERT_TRUE( "completed" == CToolsFixture::StructuredAttr( response, "state" ) );
            ASSERT_TRUE( uploader.Call( "local_upload", "{\"path\":\"uploads:Keg\",\"name\":\"Kegs\",\"waitMs\":60000}", response, 90000 ) && !CToolsFixture::IsToolError( response ) );
            ASSERT_TRUE( "completed" == CToolsFixture::StructuredAttr( response, "state" ) );
            ASSERT_TRUE( 0 > uploader.GetTranscript().HasSubstr( "BAD_COMMAND_ID" ) );
            UnmountDirectory( fixture.label + "_upload" );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END;

    GUCEF_TESTFW_TESTCASE( ( fixture.label + ": tools remote: Close() while threads of the pool send calls waits for their sending, and every call they made ends" ).C_String() )
        try
        {
            CCallSender senders[ 4 ];
            CORE::CFutureResult futures[ 4 ] = { CORE::CFutureResult( CORE::TASKSTATUS_UNDEFINED ), CORE::CFutureResult( CORE::TASKSTATUS_UNDEFINED ),
                                                 CORE::CFutureResult( CORE::TASKSTATUS_UNDEFINED ), CORE::CFutureResult( CORE::TASKSTATUS_UNDEFINED ) };
            for ( UInt32 t=0; t<4; ++t )
            {
                senders[ t ].service = remotePtr;
                CORE::CASync async;
                futures[ t ] = async.QueueMemberCallback( &senders[ t ], &CCallSender::Run );
            }
            // closed while the threads are sending
            for ( UInt32 waited=0; waited<10000 && senders[ 0 ].sent + senders[ 1 ].sent + senders[ 2 ].sent + senders[ 3 ].sent < 40; ++waited )
                MT::ThreadDelay( 1 );
            remotePtr->Close();
            for ( UInt32 t=0; t<4; ++t )
                ASSERT_TRUE( futures[ t ].HasAFuture() && WaitForFuture( futures[ t ], 30000 ) );
            CRemoteAssetStoreService* closed = static_cast< CRemoteAssetStoreService* >( remotePtr.GetPointerAlways() );
            ASSERT_TRUE( 0 == closed->GetPendingCallCount() && GUCEF_NULL == closed->GetConnection() );
            GUCEF_LOG( LOGLEVEL_NORMAL, "AssetToolsMcpRemote: calls sent around Close(): " << ( senders[ 0 ].sent + senders[ 1 ].sent + senders[ 2 ].sent + senders[ 3 ].sent ) );
            // and the service opens again afterwards
            ASSERT_TRUE( ASSETSTORE_STATUS_OK == remotePtr->Open() );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END;

    remotePtr->Close();
    world.StopServer();
    UnmountDirectory( fixture.label + "_main" );
    UnmountDirectory( fixture.label + "_source" );
    UnmountDirectory( fixture.label + "_work" );
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

void
PerformAssetToolsMcpRemoteUnitTests( void )
{
    GUCEF_TESTFW_SUITE_SCOPE( "AssetToolsMcpRemoteUnit" );

    GUCEF_TESTFW_TESTCASE( "Asset tools on a service out of process: the tools whose listed operation the service does not carry out are hidden with its refusal as the reason, and come back with the list change once the service connects in a version that has them" )
        try
        {
            CToolsFakeService* fake = GUCEF_NULL;
            TAssetStoreServicePtr servicePtr( CORE::CTSharedPtr< CIAssetStoreService, MT::CMutex >( fake = GUCEF_NEW CToolsFakeService() ) );
            fake->SetInProcess( false );
            CAssetServiceInfo old;
            old.version = "1.0.0";
            fake->SetServiceInfo( old );
            CAssetToolSetSettings settings;
            settings.name = "tremoteunit";
            settings.confirmWrites = CAssetToolSetSettings::ConfirmNever;
            CToolsFixture fixture( servicePtr, settings );
            ASSERT_TRUE( fixture.ok );
            fixture.SetExposure( EverythingUnattended() );
            fixture.Pump( 200 );
            // a client that listens for the changes of the tool list
            ASSERT_TRUE( fixture.rig.Send( TESTFW::CTestMcpRig::MakeRequest( "\"sub-1\"", "subscriptions/listen", "\"notifications\":{\"toolsListChanged\":true}" ) ) );
            fixture.Pump( 50 );
            TESTFW::CTestMcpChannel::TMessageVector found;
            const UInt32 changesBefore = fixture.rig.GetNotifications( "notifications/tools/list_changed", found );

            ASSERT_TRUE( CAssetServiceOperations::PublishRevision == CAssetToolCatalogue::GetListedServiceOperation( "revision_publish" ) &&
                         CAssetServiceOperations::SetAssetTags == CAssetToolCatalogue::GetListedServiceOperation( "asset_tags_set" ) &&
                         CAssetToolCatalogue::GetListedServiceOperation( "store_search" ).IsNULLOrEmpty() );
            CString::StringVector names;
            ASSERT_TRUE( fixture.ListTools( names ) );
            const char* const hidden[] = { "revision_publish", "revision_make_current", "asset_history", "revision_get", "asset_tags_set" };
            for ( UInt32 h=0; h<5; ++h )
                ASSERT_TRUE( names.end() == std::find( names.begin(), names.end(), CString( hidden[ h ] ) ) );
            ASSERT_TRUE( names.end() != std::find( names.begin(), names.end(), CString( "changes_list" ) ) &&
                         names.end() != std::find( names.begin(), names.end(), CString( "pack_metadata_set" ) ) );
            CDataNode response;
            ASSERT_TRUE( fixture.Call( "revision_publish", "{\"storePackId\":\"pk1\",\"notes\":\"n\",\"sourceRooted\":\"work:x\",\"assets\":[]}", response ) && -32602 == CToolsFixture::ProtocolError( response ) );
            ASSERT_TRUE( 0 <= CToolsFixture::Attr( response.FindChild( "error" ), "message" ).HasSubstr( "Unknown tool: revision_publish (The server (version 1.0.0) is too old for revisions" ) );
            ASSERT_TRUE( fixture.Call( "asset_tags_set", "{\"storeAssetId\":\"a1\",\"add\":[\"x\"]}", response ) && -32602 == CToolsFixture::ProtocolError( response ) );
            ASSERT_TRUE( 0 <= CToolsFixture::Attr( response.FindChild( "error" ), "message" ).HasSubstr( "too old for Curation/SetAssetTags" ) );

            // the service connects again in a version that has every operation
            CAssetServiceInfo current;
            current.version = "1.2.0";
            current.hasOperations = true;
            CAssetServiceOperations::GetKnown( current.operations );
            fake->SetServiceInfo( current );
            CAssetServiceNotice notice;
            notice.code = DRNUTILS::RemoteConnectionStateToString( DRNUTILS::REMOTECONNECTION_CONNECTED );
            notice.level = "info";
            fake->Raise( CIAssetStoreService::ConnectionStateChangedEvent, notice );
            fixture.Pump( 300 );
            ASSERT_TRUE( fixture.ListTools( names ) );
            for ( UInt32 h=0; h<5; ++h )
                ASSERT_TRUE( names.end() != std::find( names.begin(), names.end(), CString( hidden[ h ] ) ) );
            ASSERT_TRUE( fixture.rig.GetNotifications( "notifications/tools/list_changed", found ) > changesBefore );

            // a state that is not a connection changes nothing
            fake->SetServiceInfo( old );
            notice.code = DRNUTILS::RemoteConnectionStateToString( DRNUTILS::REMOTECONNECTION_RECONNECTING );
            fake->Raise( CIAssetStoreService::ConnectionStateChangedEvent, notice );
            fixture.Pump( 300 );
            ASSERT_TRUE( fixture.ListTools( names ) && names.end() != std::find( names.begin(), names.end(), CString( "revision_publish" ) ) );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END;

    GUCEF_TESTFW_TESTCASE( "Asset tools on an in-process service: the operations are not looked up again, every tool stays as the exposure says" )
        try
        {
            CToolsFakeService* fake = GUCEF_NULL;
            TAssetStoreServicePtr servicePtr( CORE::CTSharedPtr< CIAssetStoreService, MT::CMutex >( fake = GUCEF_NEW CToolsFakeService() ) );
            CAssetServiceInfo old;
            old.version = "1.0.0";
            fake->SetServiceInfo( old );
            CAssetToolSetSettings settings;
            settings.name = "tinprocessunit";
            CToolsFixture fixture( servicePtr, settings );
            ASSERT_TRUE( fixture.ok );
            fixture.SetExposure( EverythingUnattended() );
            fixture.Pump( 200 );
            CString::StringVector names;
            ASSERT_TRUE( fixture.ListTools( names ) && names.end() != std::find( names.begin(), names.end(), CString( "revision_publish" ) ) );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END;
}

/*-------------------------------------------------------------------------*/

void
PerformAssetToolsMcpRemoteVfsTablesTests( void )
{
    GUCEF_TESTFW_SUITE_SCOPE( "AssetToolsMcpRemoteVfsTables" );

    SToolsRemoteFixture fixture;
    fixture.label = "tr_vfstables";
    fixture.base = "astest/tr_vfstables";
    MountFreshDirectory( "tr_vfstables_catalogue", "astest/tr_vfstables/catalogue" );
    fixture.database.backendName = "vfstables";
    fixture.database.database = "astest/tr_vfstables/catalogue/db";
    fixture.database.backendOptions.SetAllowMultipleValues( false );
    fixture.database.backendOptions.Set( "syncWrites", CVariant( "false" ) );
    RunSideBySide( fixture );
    UnmountDirectory( "tr_vfstables_catalogue" );
}

/*-------------------------------------------------------------------------*/

void
PerformAssetToolsMcpRemotePostgreSqlTests( void )
{
    GUCEF_TESTFW_SUITE_SCOPE( "AssetToolsMcpRemotePostgreSql" );

    CString connectionString;
    if ( !GetPostgreSqlConnectionString( connectionString ) )
    {
        GUCEF_LOG( LOGLEVEL_IMPORTANT, "AssetToolsMcpRemotePostgreSql: GUCEF_TEST_POSTGRESQL is not set, the PostgreSQL tests are skipped" );
        GUCEF_TESTFW_TESTCASE( "PostgreSQL: the asset tools through the remote service against a PostgreSQL test database" )
            GUCEF_TESTFW_SKIP( "GUCEF_TEST_POSTGRESQL is not set" );
        GUCEF_TESTFW_TESTCASE_END;
        return;
    }
    CString reachReason;
    if ( !IsPostgreSqlReachable( connectionString, reachReason ) )
    {
        GUCEF_TESTFW_TESTCASE( "PostgreSQL: the test database can be reached" )
            ASSERT_TRUE( reachReason.IsNULLOrEmpty() );
        GUCEF_TESTFW_TESTCASE_END;
        return;
    }
    AUTH::CMemoryCredentialStore credentials;
    const char* password = getenv( "PGPASSWORD" );
    SToolsRemoteFixture fixture;
    fixture.label = "tr_postgresql";
    fixture.base = "astest/tr_postgresql";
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
    if ( GUCEF_NULL != password && '\0' != password[ 0 ] )
    {
        AUTH::CSecretString secret( ( CString( password ) ) );
        credentials.Store( "gucefASSETSTORE.test", "catalogue", secret );
        fixture.credentials = &credentials;
    }
    RunSideBySide( fixture );
    DropSchema( fixture, schema );
}

/*-------------------------------------------------------------------------*/
