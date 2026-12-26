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

#include "CDataNode.h"
#include "gucefMT_CScopeMutex.h"
#include "gucefCORE_Logging.h"
#include "gucefCOMCORE_CComCoreGlobal.h"
#include "gucefAUTH_CMemoryCredentialStore.h"
#include "gucefVFS_CVfsGlobal.h"
#include "gucefVFS_CVFS.h"
#include "dvcppfileutils.h"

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

#ifndef GUCEF_ASSETSTORE_CASSETSERVICEOPERATIONS_H
#include "gucefASSETSTORE_CAssetServiceOperations.h"
#define GUCEF_ASSETSTORE_CASSETSERVICEOPERATIONS_H
#endif /* GUCEF_ASSETSTORE_CASSETSERVICEOPERATIONS_H ? */

#ifndef GUCEF_ASSETSTORE_CASSETCATALOGUECURATION_H
#include "gucefASSETSTORE_CAssetCatalogueCuration.h"
#define GUCEF_ASSETSTORE_CASSETCATALOGUECURATION_H
#endif /* GUCEF_ASSETSTORE_CASSETCATALOGUECURATION_H ? */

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

#ifndef TESTASSETSTORESUPPORT_H
#include "TestAssetStoreSupport.h"
#define TESTASSETSTORESUPPORT_H
#endif /* TESTASSETSTORESUPPORT_H ? */

#ifndef TESTFAKEASSETSTORESERVICE_H
#include "TestFakeAssetStoreService.h"
#define TESTFAKEASSETSTORESERVICE_H
#endif /* TESTFAKEASSETSTORESERVICE_H ? */

#ifndef TESTASSETSTOREREMOTEWORLD_H
#include "TestAssetStoreRemoteWorld.h"
#define TESTASSETSTOREREMOTEWORLD_H
#endif /* TESTASSETSTOREREMOTEWORLD_H ? */

#include "TestCurationService.h"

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

struct SCurationFixture
{
    CString label;
    CString base;
    COMCORE::CDatabaseClientSettings database;
    AUTH::ICredentialStore* credentials;
    SCurationFixture( void ) : label(), base(), database(), credentials( GUCEF_NULL ) {}
};

/** What the local suite saw of the curation, for the comparison with the same sequence over the wire */
CString g_localSignature;

CAssetStoreServiceConfig
MakeConfig( const SCurationFixture& fixture )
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
    return config;
}

bool
WritePackFolder( const CString& folder )
{
    return WriteVfsFile( folder + "/pack.json", "{ \"title\": \"Curated Trees\", \"author\": \"Test Seller\", \"tags\": [ \"forest\" ], \"licence\": { \"name\": \"CC0 1.0\" } }" ) &&
           WriteVfsFile( folder + "/SM_Tree_01.fbx", "a tree" ) &&
           WriteVfsFile( folder + "/SM_Rock_01.fbx", "a rock" );
}

CString
AssetIdOf( CIAssetStoreService& service, const CString& packId, const CString& name )
{
    CAssetRecordPage assets;
    if ( ASSETSTORE_STATUS_OK != service.GetAssets( packId, CString::Empty, 0, assets ) )
        return CString::Empty;
    for ( size_t a=0; a<assets.entries.size(); ++a )
        if ( assets.entries[ a ].m_name == name )
            return assets.entries[ a ].m_assetId;
    return CString::Empty;
}

UInt32
CountHits( CIAssetStoreService& service, const CString& text, const CString& resultKind )
{
    CAssetSearchQuery query;
    query.m_text = text;
    query.m_resultKind = resultKind;
    CAssetSearchResultPage page;
    if ( ASSETSTORE_STATUS_OK != service.Search( query, page ) )
        return 0;
    return (UInt32) page.m_hits.size();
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

/** The curated state of the pack and its assets as text: title, tags, categories, themes; the category and tags per asset */
CString
SignatureOf( CIAssetStoreService& service, const CString& packId )
{
    CAssetPackRecord pack;
    if ( ASSETSTORE_STATUS_OK != service.GetPack( packId, pack ) )
        return CString::Empty;
    CString text = pack.m_title + "|" + CAssetCatalogue::JoinLines( pack.m_sourceTags ) + "|" + CAssetCatalogue::JoinSet( pack.m_categories ) + "|" +
                   CAssetCatalogue::JoinSet( pack.m_themes ) + "|";
    const char* const names[] = { "SM_Tree_01", "SM_Rock_01" };
    for ( UInt32 n=0; n<2; ++n )
    {
        CAssetRecord asset;
        if ( ASSETSTORE_STATUS_OK != service.GetAsset( AssetIdOf( service, packId, names[ n ] ), asset ) )
            return CString::Empty;
        text += asset.m_name + "=" + asset.m_categoryId + ":";
        for ( size_t k=0; k<asset.m_keywords.size(); ++k )
            if ( "tag" == asset.m_keywords[ k ].field )
                text += asset.m_keywords[ k ].original + ",";
        text += ";";
    }
    return text;
}

/** The curation sequence on a service; the problem, empty when every step did as it should */
CString
RunCuration( CIAssetStoreService& service, const CString& packId, const CString& label )
{
    const CString treeId = AssetIdOf( service, packId, "SM_Tree_01" );
    const CString rockId = AssetIdOf( service, packId, "SM_Rock_01" );
    if ( treeId.IsNULLOrEmpty() || rockId.IsNULLOrEmpty() )
        return "the assets are not there";

    // tags of an asset: searchable at once
    CString::StringSet add;
    add.insert( "Mossy" );
    add.insert( " walk cycle " );
    CAssetServiceDocument tagged;
    if ( ASSETSTORE_STATUS_OK != service.SetAssetTags( label + "-tags-1", treeId, add, CString::StringSet(), tagged ) )
        return "SetAssetTags: " + tagged.message;
    CString::StringVector tags;
    tagged.document.GetValuesOfChildByName( "tags", tags );
    if ( 2 != tags.size() || "Mossy" != tags[ 0 ] || "walk cycle" != tags[ 1 ] )
        return "SetAssetTags answered other tags";
    if ( 1 != CountHits( service, "mossy", "assets" ) )
        return "a tag is not searchable";
    CString::StringSet both;
    both.insert( "x" );
    CAssetServiceDocument refused;
    if ( ASSETSTORE_STATUS_INVALID_ARGUMENT != service.SetAssetTags( CString::Empty, treeId, both, both, refused ) )
        return "a tag both added and removed was not refused";
    CString::StringSet remove;
    remove.insert( "Mossy" );
    if ( ASSETSTORE_STATUS_OK != service.SetAssetTags( label + "-tags-2", treeId, CString::StringSet(), remove, tagged ) || 0 != CountHits( service, "mossy", "assets" ) )
        return "a removed tag is still found";

    // the metadata of the pack, at the revision the caller read
    CAssetRecordPage page;
    service.GetAssets( packId, CString::Empty, 1, page );
    CAssetPackRecord pack;
    if ( ASSETSTORE_STATUS_OK != service.GetPack( packId, pack ) )
        return "GetPack";
    pack.m_title = "Ancient Grove";
    pack.m_sourceTags.clear();
    pack.m_sourceTags.push_back( "woodland" );
    CAssetServiceResult outcome;
    if ( ASSETSTORE_STATUS_REFUSED != service.UpdatePackMetadata( CString::Empty, pack, page.revision + 1000, outcome ) || 0 != outcome.message.HasSubstr( "conflict" ) )
        return "a stale revision was not a conflict: " + outcome.message;
    CAssetPackRecord licensed( pack );
    licensed.m_licence.m_licenceClass = "owned";
    if ( ASSETSTORE_STATUS_REFUSED != service.UpdatePackMetadata( CString::Empty, licensed, 0, outcome ) )
        return "a change of the licence class was not refused";
    if ( ASSETSTORE_STATUS_OK != service.UpdatePackMetadata( label + "-meta", pack, page.revision, outcome ) || 0 == outcome.revision )
        return "UpdatePackMetadata: " + outcome.message;
    if ( 1 != CountHits( service, "woodland", "packs" ) || 1 != CountHits( service, "grove", "packs" ) || 0 != CountHits( service, "forest", "packs" ) )
        return "the keywords of the pack do not follow its metadata";
    if ( 0 == CountHits( service, "tree", "assets" ) )
        return "the name of the asset is no longer found";

    // the classification of the pack and of an asset; the asset that had the category of the pack follows it
    CAssetClassification classification;
    classification.categories.insert( "vehicles" );
    classification.themes.insert( "fantasy" );
    if ( ASSETSTORE_STATUS_OK != service.SetClassification( label + "-class-1", packId, classification, "person", outcome ) )
        return "SetClassification of the pack: " + outcome.message;
    CAssetClassification assetClass;
    assetClass.categories.insert( "creatures" );
    if ( ASSETSTORE_STATUS_OK != service.SetClassification( label + "-class-2", rockId, assetClass, "llm-assisted", outcome ) )
        return "SetClassification of the asset: " + outcome.message;
    CAssetClassification unknown;
    unknown.categories.insert( "no-such-category" );
    if ( ASSETSTORE_STATUS_INVALID_ARGUMENT != service.SetClassification( CString::Empty, packId, unknown, "person", outcome ) )
        return "an unknown category was not refused";

    // rules: one is added, applied again, and removed; the classified pack and asset keep their classification
    CAssetCategoryRule rule;
    rule.ruleId = "cur-rule-tree";
    rule.matchOn = "name";
    rule.pattern = "*tree*";
    rule.categoryId = "weapons";
    rule.priority = 1000;
    if ( ASSETSTORE_STATUS_OK != service.SetCategoryRule( CString::Empty, rule, outcome ) )
        return "SetCategoryRule: " + outcome.message;
    CString::StringVector packIds;
    packIds.push_back( packId );
    if ( ASSETSTORE_STATUS_OK != service.Reclassify( label + "-reclassify", packIds, outcome ) || outcome.id.IsNULLOrEmpty() )
        return "Reclassify: " + outcome.message;
    CAssetJobEntry job;
    if ( !WaitForJob( service, outcome.id, job ) || ASSETJOB_STATE_DONE != job.state )
        return "the reclassification did not end done: " + job.message;
    if ( ASSETSTORE_STATUS_OK != service.RemoveCategoryRule( label + "-rule-off", rule.ruleId, outcome ) )
        return "RemoveCategoryRule: " + outcome.message;
    if ( ASSETSTORE_STATUS_NOT_FOUND != service.RemoveCategoryRule( CString::Empty, rule.ruleId, outcome ) )
        return "a rule that is gone was removed again";
    if ( ASSETSTORE_STATUS_OK != service.SetCategoryMapping( CString::Empty, "disk", "Nature/Trees", "creatures", CString::Empty, CString::Empty, outcome ) ||
         ASSETSTORE_STATUS_OK != service.RemoveCategoryMapping( CString::Empty, "disk", "Nature/Trees", outcome ) ||
         ASSETSTORE_STATUS_NOT_FOUND != service.RemoveCategoryMapping( CString::Empty, "disk", "Nature/Trees", outcome ) )
        return "the removal of a mapping";
    return CString::Empty;
}

void
RunLocalSuite( SCurationFixture& fixture )
{
    MountFreshDirectory( fixture.label + "_main", fixture.base + "/main" );
    MountFreshDirectory( fixture.label + "_incoming", fixture.base + "/incoming" );
    CString error;
    TAssetStoreServicePtr servicePtr = CAssetStoreGlobal::Instance()->CreateService( MakeConfig( fixture ), error );
    const bool opened = !servicePtr.IsNULL() && ASSETSTORE_STATUS_OK == servicePtr->Open();
    CString packId;
    if ( opened && WritePackFolder( fixture.base + "/incoming/Cur_Trees" ) )
    {
        CAssetIngestRequest ingest;
        ingest.sourceId = "disk";
        ingest.contentPath = fixture.base + "/incoming/Cur_Trees";
        CAssetIngestResult ingested;
        if ( ASSETSTORE_STATUS_OK == servicePtr->Ingest( CString::Empty, ingest, ingested ) )
            packId = ingested.packId;
    }
    GUCEF_TESTFW_TESTCASE( ( fixture.label + ": the service opens and a pack from the disk is ingested" ).C_String() )
        ASSERT_TRUE( opened && !packId.IsNULLOrEmpty() );
    GUCEF_TESTFW_TESTCASE_END;
    if ( !opened || packId.IsNULLOrEmpty() )
    {
        if ( opened )
            servicePtr->Close();
        return;
    }
    CIAssetStoreService& service = *servicePtr;

    GUCEF_TESTFW_TESTCASE( ( fixture.label + ": the service information says version 1.2.0, the curation capabilities and SetAssetTags" ).C_String() )
        try
        {
            CAssetServiceInfo info;
            ASSERT_TRUE( ASSETSTORE_STATUS_OK == service.GetServiceInfo( info ) );
            ASSERT_TRUE( "1.2.0" == info.version && info.HasOperation( CAssetServiceOperations::SetAssetTags ) );
            ASSERT_TRUE( info.HasCapability( "curation.tags" ) && info.HasCapability( "curation.metadata" ) && info.HasCapability( "curation.classification" ) && info.HasCapability( "curation.reclassify" ) );
            CString refusal;
            ASSERT_TRUE( info.CanUseOperation( CAssetServiceOperations::SetAssetTags, refusal ) && refusal.IsNULLOrEmpty() );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END;

    GUCEF_TESTFW_TESTCASE( ( fixture.label + ": tags, metadata, classification, rules and the reclassification change the catalogue at once and keep what a person or agent classified" ).C_String() )
        try
        {
            const CString problem = RunCuration( service, packId, fixture.label );
            ASSERT_TRUE( problem.IsNULLOrEmpty() );
            if ( !problem.IsNULLOrEmpty() )
                GUCEF_ERROR_LOG( LOGLEVEL_IMPORTANT, "CurationService: " << problem );
            const CString signature = SignatureOf( service, packId );
            // the pack: its new title and tags, the category and theme of the person; the rules classified the tree again, the rock kept its own
            ASSERT_TRUE( 0 == signature.HasSubstr( "Ancient Grove|woodland|vehicles|fantasy|" ) );
            ASSERT_TRUE( 0 <= signature.HasSubstr( "SM_Tree_01=weapons:walk cycle,;" ) && 0 <= signature.HasSubstr( "SM_Rock_01=creatures:;" ) );
            g_localSignature = signature;
            // a repeat of a command answers its first outcome
            CString::StringSet add;
            add.insert( "Again" );
            CAssetServiceDocument repeated;
            ASSERT_TRUE( ASSETSTORE_STATUS_OK == service.SetAssetTags( fixture.label + "-tags-1", AssetIdOf( service, packId, "SM_Tree_01" ), add, CString::StringSet(), repeated ) );
            ASSERT_TRUE( signature == SignatureOf( service, packId ) );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END;

    servicePtr->Close();
}

/*-------------------------------------------------------------------------*/

void
RunRemoteSuite( SCurationFixture& fixture )
{
    MountFreshDirectory( fixture.label + "_main", fixture.base + "/main" );
    MountFreshDirectory( fixture.label + "_incoming", fixture.base + "/incoming" );
    CRemoteAssetStoreWorld world( "curation_" + fixture.label );
    CString error;
    const bool started = world.StartServer( MakeConfig( fixture ), error );
    TAssetStoreServicePtr ownerPtr;
    if ( started )
        ownerPtr = world.MakeClient( "cu-owner", error );
    const bool connected = started && !ownerPtr.IsNULL() && ASSETSTORE_STATUS_OK == ownerPtr->Open();
    CString packId;
    if ( connected && WritePackFolder( fixture.base + "/incoming/Cur_Trees" ) )
    {
        CAssetIngestRequest ingest;
        ingest.sourceId = "disk";
        ingest.contentPath = fixture.base + "/incoming/Cur_Trees";
        CAssetIngestResult ingested;
        if ( ASSETSTORE_STATUS_OK == world.serverService->Ingest( CString::Empty, ingest, ingested ) )
            packId = ingested.packId;
    }
    GUCEF_TESTFW_TESTCASE( ( fixture.label + ": remote: the server with an ingested pack and an owner device connect" ).C_String() )
        ASSERT_TRUE( connected && !packId.IsNULLOrEmpty() );
    GUCEF_TESTFW_TESTCASE_END;
    if ( !connected || packId.IsNULLOrEmpty() )
    {
        world.StopServer();
        return;
    }

    GUCEF_TESTFW_TESTCASE( ( fixture.label + ": remote: the curation over the wire answers as the local service does and leaves the same catalogue" ).C_String() )
        try
        {
            CAssetServiceInfo info;
            CString refusal;
            ASSERT_TRUE( ASSETSTORE_STATUS_OK == ownerPtr->GetServiceInfo( info ) && "1.2.0" == info.version && info.CanUseOperation( CAssetServiceOperations::SetAssetTags, refusal ) );
            const CString problem = RunCuration( *ownerPtr, packId, fixture.label );
            ASSERT_TRUE( problem.IsNULLOrEmpty() );
            if ( !problem.IsNULLOrEmpty() )
                GUCEF_ERROR_LOG( LOGLEVEL_IMPORTANT, "CurationService: " << problem );
            const CString signature = SignatureOf( *world.serverService, packId );
            ASSERT_TRUE( signature == SignatureOf( *ownerPtr, packId ) );
            if ( !g_localSignature.IsNULLOrEmpty() )
                ASSERT_TRUE( g_localSignature == signature );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END;

    ownerPtr->Close();
    world.StopServer();
}

/*-------------------------------------------------------------------------*/

void
DropSchema( const SCurationFixture& fixture, const CString& schema )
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

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

void
PerformCurationServiceUnitTests( void )
{
    GUCEF_TESTFW_SUITE_SCOPE( "CurationServiceUnit" );

    GUCEF_TESTFW_TESTCASE( "Service information: a service of a version before SetAssetTags, or without the list of operations, is too old for it and says so; a newer one that does not list it does not carry it out for the device" )
        try
        {
            ASSERT_TRUE( CAssetServiceOperations::IsKnown( "Curation/SetAssetTags" ) && CAssetServiceOperations::IsMutation( CAssetServiceOperations::SetAssetTags ) );
            ASSERT_TRUE( CAssetServiceOperations::NeedsListedOperation( CAssetServiceOperations::SetAssetTags ) && !CAssetServiceOperations::NeedsListedOperation( CAssetServiceOperations::SetClassification ) );
            ASSERT_TRUE( CAssetServiceInfo::IsVersionBefore( "1.1.0", "1.2.0" ) && !CAssetServiceInfo::IsVersionBefore( "1.2.0", "1.2.0" ) && !CAssetServiceInfo::IsVersionBefore( "1.10", "1.2.0" ) );
            ASSERT_TRUE( CAssetServiceInfo::IsVersionBefore( "", "1.2.0" ) && CAssetServiceInfo::IsVersionBefore( "1.1", "1.1.1" ) && !CAssetServiceInfo::IsVersionBefore( "2", "1.9.9" ) );

            // what a server of version 1.1.0 answers: the list of operations without SetAssetTags
            CAssetServiceInfo old;
            old.version = "1.1.0";
            old.hasOperations = true;
            CAssetServiceOperations::GetKnown( old.operations );
            old.operations.erase( CAssetServiceOperations::SetAssetTags );
            CString refusal;
            ASSERT_TRUE( !old.CanUseOperation( CAssetServiceOperations::SetAssetTags, refusal ) && 0 <= refusal.HasSubstr( "1.1.0) is too old for Curation/SetAssetTags" ) );
            ASSERT_TRUE( old.CanUseOperation( CAssetServiceOperations::SetClassification, refusal ) && refusal.IsNULLOrEmpty() );
            ASSERT_TRUE( old.CanUseOperation( CAssetServiceOperations::PublishRevision, refusal ) );
            CAssetServiceInfo none;
            none.version = "1.0.0";
            ASSERT_TRUE( !none.CanUseOperation( CAssetServiceOperations::SetAssetTags, refusal ) && 0 <= refusal.HasSubstr( "too old" ) );
            ASSERT_TRUE( !none.CanUseOperation( CAssetServiceOperations::PublishRevision, refusal ) && 0 <= refusal.HasSubstr( "too old for revisions" ) );
            CAssetServiceInfo filtered( old );
            filtered.version = "1.2.0";
            ASSERT_TRUE( !filtered.CanUseOperation( CAssetServiceOperations::SetAssetTags, refusal ) && 0 <= refusal.HasSubstr( "does not carry out" ) );

            // a service without asset tags answers UNSUPPORTED, the interface by default
            CFakeAssetStoreService fake;
            CAssetServiceDocument unsupported;
            ASSERT_TRUE( ASSETSTORE_STATUS_UNSUPPORTED == fake.SetAssetTags( CString::Empty, "as1", CString::StringSet(), CString::StringSet(), unsupported ) );

            // the tags of the interface: trimmed, bounded, no control characters
            CString normalized;
            CString problem;
            ASSERT_TRUE( CAssetCatalogueCuration::NormalizeTag( "  walk cycle ", normalized, problem ) && "walk cycle" == normalized );
            ASSERT_TRUE( !CAssetCatalogueCuration::NormalizeTag( "   ", normalized, problem ) && !CAssetCatalogueCuration::NormalizeTag( "a\tb", normalized, problem ) );
            CString longTag;
            for ( UInt32 i=0; i<64; ++i )
                longTag += "x";
            ASSERT_TRUE( CAssetCatalogueCuration::NormalizeTag( longTag, normalized, problem ) && !CAssetCatalogueCuration::NormalizeTag( longTag + "y", normalized, problem ) );

            // the follow-up job and the machine caller of a download go over the wire and back
            CAssetJobEntry entry;
            entry.jobId = "dl1";
            entry.followJobId = "ingest:i1";
            CDataNode node( "job", GUCEF_DATATYPE_OBJECT );
            ASSERT_TRUE( entry.Serialize( node, CDataNodeSerializableSettings() ) );
            CAssetJobEntry back;
            ASSERT_TRUE( back.Deserialize( node, CDataNodeSerializableSettings() ) && "ingest:i1" == back.followJobId );
            CAssetDownloadRequest download;
            download.machineCaller = true;
            CDataNode downloadNode( "request", GUCEF_DATATYPE_OBJECT );
            ASSERT_TRUE( download.Serialize( downloadNode, CDataNodeSerializableSettings() ) );
            CAssetDownloadRequest downloadBack;
            ASSERT_TRUE( downloadBack.Deserialize( downloadNode, CDataNodeSerializableSettings() ) && downloadBack.machineCaller );
            CAssetIngestRequest ingest;
            ingest.licenceClass = "owned";
            CDataNode ingestNode( "request", GUCEF_DATATYPE_OBJECT );
            ASSERT_TRUE( ingest.Serialize( ingestNode, CDataNodeSerializableSettings() ) );
            CAssetIngestRequest ingestBack;
            ASSERT_TRUE( ingestBack.Deserialize( ingestNode, CDataNodeSerializableSettings() ) && "owned" == ingestBack.licenceClass );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END;
}

/*-------------------------------------------------------------------------*/

void
PerformCurationServiceVfsTablesTests( void )
{
    GUCEF_TESTFW_SUITE_SCOPE( "CurationServiceVfsTables" );

    SCurationFixture fixture;
    fixture.label = "cu_vfstables";
    fixture.base = "astest/cu_vfstables";
    MountFreshDirectory( "cu_vfstables_catalogue", "astest/cu_vfstables/catalogue" );
    fixture.database.backendName = "vfstables";
    fixture.database.database = "astest/cu_vfstables/catalogue/db";
    fixture.database.backendOptions.SetAllowMultipleValues( false );
    fixture.database.backendOptions.Set( "syncWrites", CVariant( "false" ) );
    g_localSignature.Clear();
    RunLocalSuite( fixture );
    UnmountDirectory( "cu_vfstables_catalogue" );
    UnmountDirectory( "cu_vfstables_main" );
    UnmountDirectory( "cu_vfstables_incoming" );

    SCurationFixture remote( fixture );
    remote.label = "cu_vfstables_remote";
    remote.base = "astest/cu_vfstables_remote";
    MountFreshDirectory( "cu_vfstables_remote_catalogue", "astest/cu_vfstables_remote/catalogue" );
    remote.database.database = "astest/cu_vfstables_remote/catalogue/db";
    RunRemoteSuite( remote );
    UnmountDirectory( "cu_vfstables_remote_catalogue" );
    UnmountDirectory( "cu_vfstables_remote_main" );
    UnmountDirectory( "cu_vfstables_remote_incoming" );
}

/*-------------------------------------------------------------------------*/

void
PerformCurationServicePostgreSqlTests( void )
{
    GUCEF_TESTFW_SUITE_SCOPE( "CurationServicePostgreSql" );

    CString connectionString;
    if ( !GetPostgreSqlConnectionString( connectionString ) )
    {
        GUCEF_LOG( LOGLEVEL_IMPORTANT, "CurationServicePostgreSql: GUCEF_TEST_POSTGRESQL is not set, the PostgreSQL tests are skipped" );
        GUCEF_TESTFW_TESTCASE( "PostgreSQL: the curation of the catalogue against a PostgreSQL test database" )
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
    const char* const labels[] = { "cu_postgresql", "cu_postgresql_remote" };
    g_localSignature.Clear();
    for ( UInt32 run=0; run<2; ++run )
    {
        SCurationFixture fixture;
        fixture.label = labels[ run ];
        fixture.base = CString( "astest/" ) + labels[ run ];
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
        if ( 0 == run )
            RunLocalSuite( fixture );
        else
            RunRemoteSuite( fixture );
        DropSchema( fixture, schema );
        UnmountDirectory( CString( labels[ run ] ) + "_main" );
        UnmountDirectory( CString( labels[ run ] ) + "_incoming" );
    }
}
