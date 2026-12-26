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

#ifndef GUCEF_ASSETSTORE_CASSETREVISIONWRITER_H
#include "gucefASSETSTORE_CAssetRevisionWriter.h"
#define GUCEF_ASSETSTORE_CASSETREVISIONWRITER_H
#endif /* GUCEF_ASSETSTORE_CASSETREVISIONWRITER_H ? */

#ifndef GUCEF_ASSETSTORE_CASSETREVISIONRECORDS_H
#include "gucefASSETSTORE_CAssetRevisionRecords.h"
#define GUCEF_ASSETSTORE_CASSETREVISIONRECORDS_H
#endif /* GUCEF_ASSETSTORE_CASSETREVISIONRECORDS_H ? */

#ifndef GUCEF_ASSETSTORE_CASSETSERVICEOPERATIONS_H
#include "gucefASSETSTORE_CAssetServiceOperations.h"
#define GUCEF_ASSETSTORE_CASSETSERVICEOPERATIONS_H
#endif /* GUCEF_ASSETSTORE_CASSETSERVICEOPERATIONS_H ? */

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

#ifndef TESTFAKECONVERTERHOOK_H
#include "TestFakeConverterHook.h"
#define TESTFAKECONVERTERHOOK_H
#endif /* TESTFAKECONVERTERHOOK_H ? */

#ifndef TESTFAKEASSETSTORESERVICE_H
#include "TestFakeAssetStoreService.h"
#define TESTFAKEASSETSTORESERVICE_H
#endif /* TESTFAKEASSETSTORESERVICE_H ? */

#ifndef TESTASSETSTOREREMOTEWORLD_H
#include "TestAssetStoreRemoteWorld.h"
#define TESTASSETSTOREREMOTEWORLD_H
#endif /* TESTASSETSTOREREMOTEWORLD_H ? */

#include "TestRevisionService.h"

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

struct SRevisionServiceFixture
{
    CString label;
    CString base;
    COMCORE::CDatabaseClientSettings database;
    AUTH::ICredentialStore* credentials;
    SRevisionServiceFixture( void ) : label(), base(), database(), credentials( GUCEF_NULL ) {}
};

/** What the local suite saw of a publication, for the comparison with the same sequence over the wire */
CString g_localSignature;

CAssetStoreServiceConfig
MakeConfig( const SRevisionServiceFixture& fixture, CTestConverterHook& hook )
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
    disk.keep = ASSETKEEP_BOTH;
    config.primaryStore.SetPolicy( disk );
    config.converterHook = &hook;
    config.reprocess.maxConcurrentJobs = 1;
    config.reprocess.maxJobsPerPackPerHour = 1;
    config.reprocess.maxPublishesPerPackPerHour = 1;
    return config;
}

CDynamicBuffer
BytesOf( const CString& text )
{
    CDynamicBuffer bytes;
    bytes.Append( text.C_String(), text.ByteSize() > 0 ? text.ByteSize() - 1 : 0 );
    return bytes;
}

CString
ReadText( const CString& path )
{
    CDynamicBuffer bytes;
    if ( !VFS::CVfsGlobal::Instance()->GetVfs().FileExists( path ) || !ReadVfsFile( path, bytes ) || 0 == bytes.GetDataSize() )
        return CString::Empty;
    return CString( static_cast< const char* >( bytes.GetConstBufferPtr() ), bytes.GetDataSize() );
}

CString
Text( const CDataNode& node, const char* name )
{
    return node.GetAttributeValueOrChildValueByName( name ).AsString( CString::Empty, true );
}

Int64
Number( const CDataNode& node, const char* name )
{
    return node.GetAttributeValueOrChildValueByName( name ).AsInt64( -1, true );
}

/** An entry whose content goes into the folder under its SHA-256 */
CAssetRevisionEntry
MakeEntry( const CString& folder, const CString& kind, const CString& relativePath, const CString& content, const CString& baseDigest = CString::Empty )
{
    CAssetRevisionEntry entry;
    entry.kind = kind;
    const CAssetAdjustmentKind* row = CAssetStoreGlobal::Instance()->GetAdjustmentKindTable().Find( kind );
    entry.tier = GUCEF_NULL != row ? row->tier : CAssetRevisionEntry::TierIntermediate;
    entry.relativePath = relativePath;
    const CDynamicBuffer bytes = BytesOf( content );
    entry.sha256 = Sha256Of( bytes );
    entry.sizeBytes = bytes.GetDataSize();
    if ( CAssetRevisionEntry::TierTarget == entry.tier )
    {
        entry.targetId = "ogre";
        entry.cookerId = "assetcookerOGRE";
        entry.cookerVersion = 6;
        entry.baseDigest = baseDigest;
    }
    WriteVfsFile( folder + "/" + entry.sha256, bytes );
    return entry;
}

CAssetRevisionRequest
MakePublish( const CString& packId, const CString& assetId, Int64 base, const CString& notes )
{
    CAssetRevisionRequest request;
    request.m_packId = packId;
    request.m_notes = notes;
    request.m_caller = "test";
    CAssetRevision item;
    item.assetId = assetId;
    item.parentRevision = base;
    request.m_assets.push_back( item );
    return request;
}

CAssetRevisionRequest
MakeCurrent( const CString& packId, const CString& assetId, Int64 base, Int64 revision, const CString& notes )
{
    CAssetRevisionRequest request = MakePublish( packId, assetId, base, notes );
    request.m_assets[ 0 ].revertsTo = revision;
    return request;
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

/** Preview, then apply with the digest of the preview; the state the job of the set ended in ("" when there was no job) */
CString
PreviewAndApply( CIAssetStoreService& service, CAssetRevisionRequest request, bool makeCurrent, CAssetServiceDocument& applied, CString* setId = GUCEF_NULL )
{
    CAssetServiceDocument preview;
    request.m_mode = CAssetRevisionRequest::ModePreview;
    const TAssetStoreStatus previewed = makeCurrent ? service.SetCurrentRevision( CString::Empty, request, preview ) : service.PublishRevision( CString::Empty, request, preview );
    if ( ASSETSTORE_STATUS_OK != previewed )
    {
        applied = preview;
        return "preview:" + preview.message;
    }
    request.m_mode = CAssetRevisionRequest::ModeApply;
    request.m_previewDigest = Text( preview.document, "previewDigest" );
    const TAssetStoreStatus status = makeCurrent ? service.SetCurrentRevision( CString::Empty, request, applied ) : service.PublishRevision( CString::Empty, request, applied );
    if ( ASSETSTORE_STATUS_OK != status )
        return "apply:" + applied.message;
    if ( GUCEF_NULL != setId )
        *setId = Text( applied.document, "setId" );
    CAssetJobEntry job;
    if ( !WaitForJob( service, applied.jobId, job ) )
        return "timeout";
    CAssetServiceDocument result;
    service.GetJobResult( applied.jobId, CString::Empty, CString::Empty, 0, result );
    const CDataNode* revisions = result.document.FindChild( "revisions" );
    return GUCEF_NULL == revisions ? CString( "no-result:" ) + job.message : Text( *revisions, "state" );
}

/** The revisions of the asset: "<revision>:<state>:<files>;" newest first, the files as "<entry>=<sha256>" */
CString
SignatureOf( CIAssetStoreService& service, const CString& assetId, CPrimaryAssetStore& store )
{
    CAssetServiceDocument revisions;
    if ( ASSETSTORE_STATUS_OK != service.GetAssetRevisions( assetId, 0, 200, revisions ) )
        return CString::Empty;
    CString text;
    const CDataNode* list = revisions.document.FindChild( "revisions" );
    if ( GUCEF_NULL == list )
        return CString::Empty;
    for ( CDataNode::const_iterator i = list->ConstBegin(); i != list->ConstEnd(); ++i )
    {
        text += Text( *(*i), "revision" ) + ":" + Text( *(*i), "state" ) + ":";
        CDataTableQuery query;
        query.WhereEquals( "asset_id", CVariant( assetId ) );
        query.WhereEquals( "revision", CVariant( Number( *(*i), "revision" ) ) );
        CAssetCatalogue::TRowVector files;
        store.GetCatalogue().Select( CAssetRevisionRecords::FilesTable, query, files );
        for ( size_t f=0; f<files.size(); ++f )
            text += CAssetCatalogue::GetText( files[ f ], "entry" ) + "=" + CAssetCatalogue::GetText( files[ f ], "sha256" ) + ",";
        text += ";";
    }
    return text;
}

UInt32
CountHistory( CIAssetStoreService& service, const CString& packId, const CString& origin, const CString& policyPart = CString::Empty )
{
    UInt32 count = 0;
    CString token;
    do
    {
        CAssetIngestHistoryPage page;
        if ( ASSETSTORE_STATUS_OK != service.GetIngestHistory( packId, token, 0, page ) )
            break;
        for ( size_t e=0; e<page.entries.size(); ++e )
            if ( page.entries[ e ].origin == origin && ( policyPart.IsNULLOrEmpty() || page.entries[ e ].policy.HasSubstr( policyPart ) >= 0 ) )
                ++count;
        token = page.nextPageToken;
    }
    while ( !token.IsNULLOrEmpty() );
    return count;
}

/** Ingests a folder from the disk as a pack and makes its outputs: the pack id, empty on a failure */
CString
IngestAndConvert( CIAssetStoreService& service, const CString& folder )
{
    CAssetIngestRequest ingest;
    ingest.sourceId = "disk";
    ingest.contentPath = folder;
    CAssetIngestResult ingested;
    if ( ASSETSTORE_STATUS_OK != service.Ingest( CString::Empty, ingest, ingested ) )
        return CString::Empty;
    CAssetReprocessRequest spec;
    spec.operation = CAssetPipelineOperations::PackRegenerateIntermediate;
    spec.packId = ingested.packId;
    spec.caller = "test-owner";
    CAssetPipelineRequest request;
    spec.ToRequest( request );
    CAssetServiceResult started;
    CAssetJobEntry job;
    if ( ASSETSTORE_STATUS_OK != service.StartPipelineJob( CString::Empty, request, started ) || !WaitForJob( service, started.id, job ) || ASSETJOB_STATE_DONE != job.state )
        return CString::Empty;
    return ingested.packId;
}

CString
AssetIdOf( CPrimaryAssetStore& store, const CString& packId, const CString& name )
{
    TAssetRecordVector assets;
    store.GetAssets( packId, assets );
    for ( size_t a=0; a<assets.size(); ++a )
        if ( assets[ a ].m_name == name )
            return assets[ a ].m_assetId;
    return CString::Empty;
}

bool
WritePackFolder( const CString& folder, const CString& title, bool restricted )
{
    const CString licence = restricted ? "\"licence\": { \"name\": \"CC BY 4.0\", \"restrictions\": [ \"noMachineLearning\" ] }"
                                       : "\"licence\": { \"name\": \"CC BY 4.0\" }";
    return WriteVfsFile( folder + "/pack.json", "{ \"title\": \"" + title + "\", \"author\": \"Test Seller\", " + licence + " }" ) &&
           WriteVfsFile( folder + "/SM_Tree_01.fbx", "a tree of " + title ) &&
           WriteVfsFile( folder + "/SM_Rock_01.fbx", "a rock of " + title );
}

bool
WaitForActive( CTestConverterHook& hook, UInt32 count, UInt32 timeoutInMs = 20000 )
{
    for ( UInt32 waited=0; waited<timeoutInMs; waited+=10 )
    {
        if ( hook.GetActiveCount() == count )
            return true;
        PumpFor( 10 );
    }
    return false;
}

CString
StateTextOf( CIAssetStoreService& service, const CString& jobId )
{
    CAssetJobEntry job;
    if ( ASSETSTORE_STATUS_OK != service.GetJob( jobId, job ) )
        return "unknown";
    return job.stateText;
}

/** Starts a reprocessing job of the owner: its job id, empty when it was refused */
CString
StartReprocess( CIAssetStoreService& service, const CString& operation, const CString& packId )
{
    CAssetReprocessRequest spec;
    spec.operation = operation;
    spec.packId = packId;
    spec.caller = "test-owner";
    CAssetPipelineRequest request;
    spec.ToRequest( request );
    CAssetServiceResult started;
    if ( ASSETSTORE_STATUS_OK != service.StartPipelineJob( CString::Empty, request, started ) )
        return CString::Empty;
    return started.id;
}

/** Preview, then apply with the digest of the preview, without waiting for the job: the job id, empty on a refusal */
CString
ApplyNoWait( CIAssetStoreService& service, CAssetRevisionRequest request, CString* setId = GUCEF_NULL )
{
    CAssetServiceDocument preview;
    request.m_mode = CAssetRevisionRequest::ModePreview;
    if ( ASSETSTORE_STATUS_OK != service.PublishRevision( CString::Empty, request, preview ) )
        return CString::Empty;
    request.m_mode = CAssetRevisionRequest::ModeApply;
    request.m_previewDigest = Text( preview.document, "previewDigest" );
    CAssetServiceDocument applied;
    if ( ASSETSTORE_STATUS_OK != service.PublishRevision( CString::Empty, request, applied ) )
        return CString::Empty;
    if ( GUCEF_NULL != setId )
        *setId = Text( applied.document, "setId" );
    return applied.jobId;
}

/** The state of a change set as the service has it */
CString
SetStateOf( CIAssetStoreService& service, const CString& setId )
{
    CAssetServiceDocument set;
    if ( ASSETSTORE_STATUS_OK != service.GetRevisionSet( setId, set ) || GUCEF_NULL == set.document.FindChild( "set" ) )
        return "unknown";
    return Text( *set.document.FindChild( "set" ), "state" );
}

Int64
CurrentOf( CIAssetStoreService& service, const CString& assetId )
{
    CAssetServiceDocument revisions;
    if ( ASSETSTORE_STATUS_OK != service.GetAssetRevisions( assetId, 0, 0, revisions ) )
        return -1;
    return Number( revisions.document, "currentRevision" );
}

const char* const RigMapA = "{ \"format\": \"gucef.rigmap\", \"bones\": \"A\" }";
const char* const RigMapB = "{ \"format\": \"gucef.rigmap\", \"bones\": \"B\" }";
const char* const RigMapC = "{ \"format\": \"gucef.rigmap\", \"bones\": \"C\" }";

/*-------------------------------------------------------------------------*/

void
RunLocalSuite( SRevisionServiceFixture& fixture )
{
    MountFreshDirectory( fixture.label + "_main", fixture.base + "/main" );
    MountFreshDirectory( fixture.label + "_incoming", fixture.base + "/incoming" );
    MountFreshDirectory( fixture.label + "_work", fixture.base + "/work" );
    VFS::CVFS& vfs = VFS::CVfsGlobal::Instance()->GetVfs();
    const CString work = fixture.base + "/work";
    CTestConverterHook hook;
    CString error;
    TAssetStoreServicePtr servicePtr = CAssetStoreGlobal::Instance()->CreateService( MakeConfig( fixture, hook ), error );
    const bool opened = !servicePtr.IsNULL() && ASSETSTORE_STATUS_OK == servicePtr->Open();
    CString packId;
    CString restrictedId;
    if ( opened && WritePackFolder( fixture.base + "/incoming/Rev_Trees", "Rev Trees", false ) && WritePackFolder( fixture.base + "/incoming/Rev_Closed", "Rev Closed", true ) )
    {
        packId = IngestAndConvert( *servicePtr, fixture.base + "/incoming/Rev_Trees" );
        restrictedId = IngestAndConvert( *servicePtr, fixture.base + "/incoming/Rev_Closed" );
    }
    GUCEF_TESTFW_TESTCASE( ( fixture.label + ": the service opens with the test converter; two packs from the disk are ingested and converted" ).C_String() )
        ASSERT_TRUE( opened && !packId.IsNULLOrEmpty() && !restrictedId.IsNULLOrEmpty() );
    GUCEF_TESTFW_TESTCASE_END;
    if ( !opened || packId.IsNULLOrEmpty() || restrictedId.IsNULLOrEmpty() )
    {
        if ( opened )
            servicePtr->Close();
        return;
    }
    CIAssetStoreService& service = *servicePtr;
    CLocalAssetStoreService& local = static_cast< CLocalAssetStoreService& >( service );
    CPrimaryAssetStore& store = *local.GetPrimaryStore();
    CAssetPackRecord pack;
    store.GetPack( packId, pack );
    const CPackStorageLayout layout( pack.m_rootPath );
    const CString root = store.GetLocationRoot( pack.m_locationId );
    const CString intermediate = layout.GetIntermediateFolder( root, CString::Empty );
    const CString cooked = layout.GetCookedFolder( root, CString::Empty );
    const CString treeId = AssetIdOf( store, packId, "SM_Tree_01" );
    const CString rockId = AssetIdOf( store, packId, "SM_Rock_01" );
    const CString rigMapPath = intermediate + "/SM_Tree_01.rigmap.json";

    GUCEF_TESTFW_TESTCASE( ( fixture.label + ": the service information says version 1.2.0, the capability revisions and the operations it carries out" ).C_String() )
        try
        {
            CAssetServiceInfo info;
            ASSERT_TRUE( ASSETSTORE_STATUS_OK == service.GetServiceInfo( info ) );
            ASSERT_TRUE( "1.2.0" == info.version && info.HasCapability( "revisions" ) && info.hasOperations );
            ASSERT_TRUE( info.HasOperation( CAssetServiceOperations::PublishRevision ) && info.HasOperation( CAssetServiceOperations::GetRevisionFile ) && info.HasOperation( CAssetServiceOperations::Search ) );
            CString refusal;
            ASSERT_TRUE( info.CanUseRevisionOperation( CAssetServiceOperations::SetCurrentRevision, refusal ) && refusal.IsNULLOrEmpty() );
            // the job of a set is started by the service only
            CAssetPipelineRequest job;
            job.operation = CAssetPipelineOperations::RevisionApply;
            job.packId = packId;
            CAssetServiceResult started;
            ASSERT_TRUE( ASSETSTORE_STATUS_INVALID_ARGUMENT == service.StartPipelineJob( CString::Empty, job, started ) );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END;

    GUCEF_TESTFW_TESTCASE( ( fixture.label + ": a preview names the files against the current revision, the content to upload, the job, the inherited licence and a digest, and changes nothing" ).C_String() )
        try
        {
            CAssetRevisionRequest request = MakePublish( packId, treeId, 0, "tail chain mapping" );
            request.m_assets[ 0 ].entries.push_back( MakeEntry( work, "rig-mapping", "SM_Tree_01.rigmap.json", RigMapA ) );
            CAssetServiceDocument preview;
            ASSERT_TRUE( ASSETSTORE_STATUS_OK == service.PublishRevision( CString::Empty, request, preview ) );
            const CDataNode& plan = preview.document;
            ASSERT_TRUE( 64 == Text( plan, "previewDigest" ).Length() );
            ASSERT_TRUE( GUCEF_NULL != plan.FindChild( "missingObjects" ) && 1 == plan.FindChild( "missingObjects" )->GetNrOfDirectChildNodes() );
            ASSERT_TRUE( GUCEF_NULL != plan.FindChild( "plan" ) && "intermediate" == Text( *plan.FindChild( "plan" ), "job" ) );
            ASSERT_TRUE( GUCEF_NULL != plan.FindChild( "licence" ) && "attribution" == Text( *plan.FindChild( "licence" ), "licenceClass" ) );
            const CDataNode* assets = plan.FindChild( "assets" );
            ASSERT_TRUE( GUCEF_NULL != assets && 1 == assets->GetNrOfDirectChildNodes() );
            const CDataNode* entries = ( *assets->ConstBegin() )->FindChild( "entries" );
            ASSERT_TRUE( GUCEF_NULL != entries && "added" == Text( *( *entries->ConstBegin() ), "change" ) && 1 == Number( *( *assets->ConstBegin() ), "revision" ) );
            // the same request gives the same digest; a preview stores nothing
            CAssetServiceDocument again;
            ASSERT_TRUE( ASSETSTORE_STATUS_OK == service.PublishRevision( CString::Empty, request, again ) && Text( plan, "previewDigest" ) == Text( again.document, "previewDigest" ) );
            ASSERT_TRUE( !vfs.FileExists( rigMapPath ) && !vfs.DirExists( layout.GetRevisionsFolder( root ) + "/sets" ) );
            // notes are required, a path into the originals is refused
            CAssetRevisionRequest noNotes( request );
            noNotes.m_notes = "\x01\x02";
            ASSERT_TRUE( ASSETSTORE_STATUS_OK != service.PublishRevision( CString::Empty, noNotes, again ) && "INVALID_NOTES" == Text( again.document, "problemCode" ) );
            CAssetRevisionRequest escape( request );
            escape.m_assets[ 0 ].entries[ 0 ].relativePath = "../../original/SM_Tree_01.rigmap.json";
            ASSERT_TRUE( ASSETSTORE_STATUS_OK != service.PublishRevision( CString::Empty, escape, again ) );
            ASSERT_TRUE( "UNSAFE_PATH" == Text( again.document, "problemCode" ) || "PATH_PATTERN" == Text( again.document, "problemCode" ) );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END;

    GUCEF_TESTFW_TESTCASE( ( fixture.label + ": an apply stores the set and its job makes it current: the file is in the intermediate, the history, the file and the licence of the pack are as published" ).C_String() )
        try
        {
            CAssetRevisionRequest request = MakePublish( packId, treeId, 0, "tail chain mapping" );
            request.m_assets[ 0 ].entries.push_back( MakeEntry( work, "rig-mapping", "SM_Tree_01.rigmap.json", RigMapA ) );
            request.m_sourceVfsFolder = work;
            CAssetServiceDocument applied;
            CString setId;
            ASSERT_TRUE( "applied" == PreviewAndApply( service, request, false, applied, &setId ) );
            ASSERT_TRUE( RigMapA == ReadText( rigMapPath ) );
            CAssetServiceDocument revisions;
            ASSERT_TRUE( ASSETSTORE_STATUS_OK == service.GetAssetRevisions( treeId, 0, 0, revisions ) );
            ASSERT_TRUE( 1 == Number( revisions.document, "currentRevision" ) && "true" == Text( revisions.document, "adjusted" ) );
            const CDataNode* list = revisions.document.FindChild( "revisions" );
            ASSERT_TRUE( GUCEF_NULL != list && 1 == list->GetNrOfDirectChildNodes() && "tail chain mapping" == Text( *( *list->ConstBegin() ), "notes" ) );
            ASSERT_TRUE( "owner" == Text( *( *list->ConstBegin() ), "authorKind" ) );
            CAssetServiceDocument set;
            ASSERT_TRUE( ASSETSTORE_STATUS_OK == service.GetRevisionSet( setId, set ) && GUCEF_NULL != set.document.FindChild( "set" ) );
            ASSERT_TRUE( "applied" == Text( *set.document.FindChild( "set" ), "state" ) && GUCEF_NULL != set.document.FindChild( "job" ) );
            ASSERT_TRUE( 1 == CountHistory( service, packId, CAssetRevisionRecords::OriginPublish, "set=" + setId ) );
            const CString entryKey = "intermediate/SM_Tree_01.rigmap.json";
            CAssetServiceDocument file;
            ASSERT_TRUE( ASSETSTORE_STATUS_OK == service.GetRevisionFile( treeId, 1, entryKey, 0, 0, file ) );
            CDynamicBuffer decoded;
            decoded.CopyAndDecodeBase64From( Text( file.document, "data" ), 0 );
            ASSERT_TRUE( CString( static_cast< const char* >( decoded.GetConstBufferPtr() ), decoded.GetDataSize() ) == RigMapA );
            ASSERT_TRUE( ASSETSTORE_STATUS_OK == service.GetRevisionFile( treeId, 1, entryKey, 10, 5, file ) && 5 == Number( file.document, "length" ) );
            // the revision belongs to its pack: the licence of the pack is what it was, never the owned class of an upload
            CAssetPackRecord after;
            ASSERT_TRUE( ASSETSTORE_STATUS_OK == store.GetPack( packId, after ) && "attribution" == after.m_licence.m_licenceClass );
            g_localSignature = SignatureOf( service, treeId, store );
            ASSERT_TRUE( !g_localSignature.IsNULLOrEmpty() );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END;

    GUCEF_TESTFW_TESTCASE( ( fixture.label + ": a stale base is a conflict at the call and in the job; a stale preview is refused" ).C_String() )
        try
        {
            // the fast check
            CAssetRevisionRequest stale = MakePublish( packId, treeId, 0, "based on the original" );
            stale.m_assets[ 0 ].entries.push_back( MakeEntry( work, "rig-mapping", "SM_Tree_01.rigmap.json", RigMapB ) );
            CAssetServiceDocument refused;
            ASSERT_TRUE( ASSETSTORE_STATUS_OK != service.PublishRevision( CString::Empty, stale, refused ) && "REVISION_CONFLICT" == Text( refused.document, "problemCode" ) );
            // the digest of the preview
            CAssetRevisionRequest request = MakePublish( packId, treeId, 1, "mapping B" );
            request.m_assets[ 0 ].entries.push_back( MakeEntry( work, "rig-mapping", "SM_Tree_01.rigmap.json", RigMapB ) );
            request.m_sourceVfsFolder = work;
            request.m_mode = CAssetRevisionRequest::ModeApply;
            request.m_previewDigest = "0000";
            ASSERT_TRUE( ASSETSTORE_STATUS_OK != service.PublishRevision( CString::Empty, request, refused ) && "PREVIEW_STALE" == Text( refused.document, "problemCode" ) );

            // two publications on the same base: the second waits for the pack and fails at the check under the slot
            hook.SetHold( true );
            CAssetServiceDocument preview;
            request.m_mode = CAssetRevisionRequest::ModePreview;
            ASSERT_TRUE( ASSETSTORE_STATUS_OK == service.PublishRevision( CString::Empty, request, preview ) );
            request.m_mode = CAssetRevisionRequest::ModeApply;
            request.m_previewDigest = Text( preview.document, "previewDigest" );
            CAssetServiceDocument first;
            ASSERT_TRUE( ASSETSTORE_STATUS_OK == service.PublishRevision( CString::Empty, request, first ) );
            CAssetRevisionRequest other = MakePublish( packId, treeId, 1, "mapping C" );
            other.m_assets[ 0 ].entries.push_back( MakeEntry( work, "rig-mapping", "SM_Tree_01.rigmap.json", RigMapC ) );
            other.m_sourceVfsFolder = work;
            other.m_mode = CAssetRevisionRequest::ModePreview;
            ASSERT_TRUE( ASSETSTORE_STATUS_OK == service.PublishRevision( CString::Empty, other, preview ) );
            other.m_mode = CAssetRevisionRequest::ModeApply;
            other.m_previewDigest = Text( preview.document, "previewDigest" );
            CAssetServiceDocument second;
            ASSERT_TRUE( ASSETSTORE_STATUS_OK == service.PublishRevision( CString::Empty, other, second ) );
            hook.SetHold( false );
            CAssetJobEntry job;
            ASSERT_TRUE( WaitForJob( service, first.jobId, job ) && ASSETJOB_STATE_DONE == job.state );
            ASSERT_TRUE( WaitForJob( service, second.jobId, job ) && ASSETJOB_STATE_DONE != job.state );
            CAssetServiceDocument set;
            ASSERT_TRUE( ASSETSTORE_STATUS_OK == service.GetRevisionSet( Text( second.document, "setId" ), set ) && GUCEF_NULL != set.document.FindChild( "set" ) );
            ASSERT_TRUE( "failed" == Text( *set.document.FindChild( "set" ), "state" ) && Text( *set.document.FindChild( "set" ), "problem" ).HasSubstr( "REVISION_CONFLICT" ) >= 0 );
            CAssetServiceDocument revisions;
            ASSERT_TRUE( ASSETSTORE_STATUS_OK == service.GetAssetRevisions( treeId, 0, 0, revisions ) && 2 == Number( revisions.document, "currentRevision" ) );
            ASSERT_TRUE( RigMapB == ReadText( rigMapPath ) );
        }
        catch ( ... )
        {
            hook.SetHold( false );
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END;

    GUCEF_TESTFW_TESTCASE( ( fixture.label + ": a cook that fails leaves the current revision, the files in the tiers and the previous generation as they were" ).C_String() )
        try
        {
            const CString previous = layout.GetGenerationsFolder( root ) + "/previous/generation.json";
            const CString generationBefore = ReadText( previous );
            CString::StringSet failing;
            failing.insert( "SM_Tree_01" );
            hook.SetFailingAssets( failing );
            CAssetRevisionRequest request = MakePublish( packId, treeId, 2, "mapping C" );
            request.m_assets[ 0 ].entries.push_back( MakeEntry( work, "rig-mapping", "SM_Tree_01.rigmap.json", RigMapC ) );
            request.m_sourceVfsFolder = work;
            CAssetServiceDocument applied;
            CString setId;
            ASSERT_TRUE( "failed" == PreviewAndApply( service, request, false, applied, &setId ) );
            hook.SetFailingAssets( CString::StringSet() );
            CAssetServiceDocument revisions;
            ASSERT_TRUE( ASSETSTORE_STATUS_OK == service.GetAssetRevisions( treeId, 0, 0, revisions ) && 2 == Number( revisions.document, "currentRevision" ) );
            ASSERT_TRUE( RigMapB == ReadText( rigMapPath ) && generationBefore == ReadText( previous ) );
            CAssetServiceDocument set;
            ASSERT_TRUE( ASSETSTORE_STATUS_OK == service.GetRevisionSet( setId, set ) && "failed" == Text( *set.document.FindChild( "set" ), "state" ) );
        }
        catch ( ... )
        {
            hook.SetFailingAssets( CString::StringSet() );
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END;

    GUCEF_TESTFW_TESTCASE( ( fixture.label + ": an earlier revision is made current again as a new revision; revision 0 clears adjusted and takes the file away" ).C_String() )
        try
        {
            CAssetServiceDocument revisions;
            ASSERT_TRUE( ASSETSTORE_STATUS_OK == service.GetAssetRevisions( treeId, 0, 0, revisions ) );
            const Int64 latest = Number( revisions.document, "latestRevision" );
            CAssetServiceDocument applied;
            ASSERT_TRUE( "applied" == PreviewAndApply( service, MakeCurrent( packId, treeId, 2, 1, "back to mapping A" ), true, applied ) );
            ASSERT_TRUE( RigMapA == ReadText( rigMapPath ) );
            ASSERT_TRUE( ASSETSTORE_STATUS_OK == service.GetAssetRevisions( treeId, 0, 0, revisions ) && latest + 1 == Number( revisions.document, "currentRevision" ) );
            ASSERT_TRUE( 1 == Number( *( *revisions.document.FindChild( "revisions" )->ConstBegin() ), "revertsTo" ) );
            ASSERT_TRUE( 1 == CountHistory( service, packId, CAssetRevisionRecords::OriginMakeCurrent ) );
            ASSERT_TRUE( "applied" == PreviewAndApply( service, MakeCurrent( packId, treeId, latest + 1, 0, "the original again" ), true, applied ) );
            ASSERT_TRUE( !vfs.FileExists( rigMapPath ) );
            ASSERT_TRUE( ASSETSTORE_STATUS_OK == service.GetAssetRevisions( treeId, 0, 0, revisions ) && latest + 2 == Number( revisions.document, "currentRevision" ) );
            ASSERT_TRUE( "false" == Text( revisions.document, "adjusted" ) );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END;

    GUCEF_TESTFW_TESTCASE( ( fixture.label + ": reprocess_rollback makes the revisions of the previous generation current again with its files" ).C_String() )
        try
        {
            CAssetServiceDocument revisions;
            ASSERT_TRUE( ASSETSTORE_STATUS_OK == service.GetAssetRevisions( treeId, 0, 0, revisions ) );
            const Int64 now = Number( revisions.document, "currentRevision" );
            CAssetReprocessRequest spec;
            spec.operation = CAssetPipelineOperations::ReprocessRollback;
            spec.packId = packId;
            spec.caller = "test-owner";
            CAssetPipelineRequest request;
            spec.ToRequest( request );
            CAssetServiceResult started;
            CAssetJobEntry job;
            ASSERT_TRUE( ASSETSTORE_STATUS_OK == service.StartPipelineJob( CString::Empty, request, started ) && WaitForJob( service, started.id, job ) && ASSETJOB_STATE_DONE == job.state );
            ASSERT_TRUE( RigMapA == ReadText( rigMapPath ) );
            ASSERT_TRUE( ASSETSTORE_STATUS_OK == service.GetAssetRevisions( treeId, 0, 0, revisions ) && now - 1 == Number( revisions.document, "currentRevision" ) );
            ASSERT_TRUE( 1 == CountHistory( service, packId, CAssetRevisionRecords::OriginRollback ) );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END;

    GUCEF_TESTFW_TESTCASE( ( fixture.label + ": a target entry whose cooked base differs is withheld: the asset needs review; an overlay-only publication on a changed base is refused" ).C_String() )
        try
        {
            CAssetServiceDocument revisions;
            ASSERT_TRUE( ASSETSTORE_STATUS_OK == service.GetAssetRevisions( treeId, 0, 0, revisions ) );
            const Int64 now = Number( revisions.document, "currentRevision" );
            const CString script = "material SM_Tree_01_m\n{\n}\n";
            CAssetRevisionRequest request = MakePublish( packId, treeId, now, "material tweak" );
            request.m_assets[ 0 ].entries.push_back( MakeEntry( work, "rig-mapping", "SM_Tree_01.rigmap.json", RigMapC ) );
            request.m_assets[ 0 ].entries.push_back( MakeEntry( work, "ogre-material", "SM_Tree_01_m.material", script, Sha256Of( BytesOf( "another base" ) ) ) );
            request.m_sourceVfsFolder = work;
            CAssetServiceDocument applied;
            ASSERT_TRUE( "applied" == PreviewAndApply( service, request, false, applied ) );
            ASSERT_TRUE( ASSETSTORE_STATUS_OK == service.GetAssetRevisions( treeId, 0, 0, revisions ) && "true" == Text( revisions.document, "needsReview" ) );
            ASSERT_TRUE( !vfs.FileExists( cooked + "/SM_Tree_01/SM_Tree_01_m.material" ) );
            const CDataNode* newest = *revisions.document.FindChild( "revisions" )->ConstBegin();
            ASSERT_TRUE( "needs-review" == Text( *newest, "state" ) );

            CAssetRevisionRequest overlay = MakePublish( packId, rockId, 0, "rock material" );
            overlay.m_assets[ 0 ].entries.push_back( MakeEntry( work, "ogre-material", "SM_Rock_01_m.material", "material SM_Rock_01_m\n{\n}\n", Sha256Of( BytesOf( "no such base" ) ) ) );
            overlay.m_sourceVfsFolder = work;
            CString setId;
            ASSERT_TRUE( "failed" == PreviewAndApply( service, overlay, false, applied, &setId ) );
            CAssetServiceDocument set;
            ASSERT_TRUE( ASSETSTORE_STATUS_OK == service.GetRevisionSet( setId, set ) && Text( *set.document.FindChild( "set" ), "problem" ).HasSubstr( "TARGET_BASE_CHANGED" ) >= 0 );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END;

    GUCEF_TESTFW_TESTCASE( ( fixture.label + ": a machine caller is refused on a pack with noMachineLearning; the licence of the pack stays as it was" ).C_String() )
        try
        {
            const CString closedTree = AssetIdOf( store, restrictedId, "SM_Tree_01" );
            CAssetRevisionRequest request = MakePublish( restrictedId, closedTree, 0, "agent mapping" );
            request.m_assets[ 0 ].entries.push_back( MakeEntry( work, "rig-mapping", "SM_Tree_01.rigmap.json", RigMapA ) );
            request.m_machine = true;
            CAssetServiceDocument refused;
            ASSERT_TRUE( ASSETSTORE_STATUS_REFUSED == service.PublishRevision( CString::Empty, request, refused ) && "LICENCE_RESTRICTED" == Text( refused.document, "problemCode" ) );
            request.m_machine = false;
            request.m_sourceVfsFolder = work;
            CAssetServiceDocument applied;
            ASSERT_TRUE( "applied" == PreviewAndApply( service, request, false, applied ) );
            CAssetPackRecord closed;
            ASSERT_TRUE( ASSETSTORE_STATUS_OK == store.GetPack( restrictedId, closed ) && closed.m_licence.HasRestriction( CAssetLicence::NoMachineLearning ) && "owned" != closed.m_licence.m_licenceClass );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END;

    GUCEF_TESTFW_TESTCASE( ( fixture.label + ": the next job of a pack recovers the sets a crash left: storing removed, stored failed, swapped applied" ).C_String() )
        try
        {
            CAssetRevisionWriter writer( layout, root, CAssetStoreGlobal::Instance()->GetAdjustmentKindTable(), CAssetStoreGlobal::Instance()->GetTargetTable() );
            CAssetRevisionStore& revisionStore = writer.GetStore();
            CAssetServiceDocument revisions;
            ASSERT_TRUE( ASSETSTORE_STATUS_OK == service.GetAssetRevisions( rockId, 0, 0, revisions ) );
            Int64 next = Number( revisions.document, "latestRevision" ) + 1;
            const char* const states[] = { "stored", "swapped", "storing" };
            CString setIds[ 3 ];
            Int64 numbers[ 3 ];
            const Int64 created = 1800000000000LL;
            for ( UInt32 s=0; s<3; ++s )
            {
                CAssetRevisionSet set;
                set.packId = packId;
                set.createdUtcMs = created + s;
                set.setId = CAssetRevisionSet::MakeSetId( packId, set.createdUtcMs );
                set.kind = CAssetRevisionSet::KindPublish;
                set.state = CAssetRevisionSet::StatePending;
                set.authorKind = CAssetRevisionSet::AuthorOwner;
                set.notes = CString( "crash at " ) + states[ s ];
                CAssetRevisionStore::TRevisionVector made( 1 );
                made[ 0 ].assetId = rockId;
                made[ 0 ].assetPath = "SM_Rock_01.fbx";
                made[ 0 ].revision = next;
                made[ 0 ].entries.push_back( MakeEntry( work, "rig-mapping", "SM_Rock_01.rigmap.json", CString( "{ \"crash\": \"" ) + states[ s ] + "\" }" ) );
                CString code, problem;
                ASSERT_TRUE( ASSETSTORE_STATUS_OK == writer.StoreSet( set, made, work, false, code, problem ) );
                if ( 2 != s )
                {
                    MT::CScopeMutex lock( store.GetIndexLock() );
                    ASSERT_TRUE( ASSETSTORE_STATUS_OK == writer.RecordStored( store.GetCatalogue(), set, problem ) );
                }
                if ( 1 == s )
                    ASSERT_TRUE( ASSETSTORE_STATUS_OK == writer.MarkJournal( set, CAssetRevisionStore::JournalSwapped, problem ) );
                setIds[ s ] = set.setId;
                numbers[ s ] = next++;
            }
            // a publication of the tree is the next job of the pack
            CAssetServiceDocument tree;
            ASSERT_TRUE( ASSETSTORE_STATUS_OK == service.GetAssetRevisions( treeId, 0, 0, tree ) );
            CAssetRevisionRequest request = MakePublish( packId, treeId, Number( tree.document, "currentRevision" ), "after the crash" );
            request.m_assets[ 0 ].entries.push_back( MakeEntry( work, "rig-mapping", "SM_Tree_01.rigmap.json", RigMapB ) );
            request.m_sourceVfsFolder = work;
            CAssetServiceDocument applied;
            ASSERT_TRUE( "applied" == PreviewAndApply( service, request, false, applied ) );
            CString::StringVector journal;
            revisionStore.ListJournal( journal );
            ASSERT_TRUE( journal.empty() );
            CAssetRevisionSet set;
            ASSERT_TRUE( ASSETSTORE_STATUS_OK == revisionStore.ReadSet( setIds[ 0 ], set ) && CAssetRevisionSet::StateFailed == set.state );
            ASSERT_TRUE( ASSETSTORE_STATUS_OK == revisionStore.ReadSet( setIds[ 1 ], set ) && CAssetRevisionSet::StateApplied == set.state );
            ASSERT_TRUE( ASSETSTORE_STATUS_OK != revisionStore.ReadSet( setIds[ 2 ], set ) );
            CAssetRevision gone;
            ASSERT_TRUE( ASSETSTORE_STATUS_OK != revisionStore.ReadRevision( "SM_Rock_01.fbx", numbers[ 2 ], gone ) );
            ASSERT_TRUE( ASSETSTORE_STATUS_OK == service.GetAssetRevisions( rockId, 0, 0, revisions ) && numbers[ 1 ] == Number( revisions.document, "currentRevision" ) );
            ASSERT_TRUE( 2 == CountHistory( service, packId, CAssetRevisionRecords::OriginRecover ) );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END;

    GUCEF_TESTFW_TESTCASE( ( fixture.label + ": a publication while a reprocessing job of the pack runs waits for the pack and is applied after it; a reprocessing job behind a revision job waits and keeps the file of the revision" ).C_String() )
        try
        {
            const CString rockMap = intermediate + "/SM_Rock_01.rigmap.json";
            CAssetJobEntry job;
            hook.SetHold( true );
            const CString reprocess = StartReprocess( service, CAssetPipelineOperations::PackRegenerateIntermediate, packId );
            ASSERT_TRUE( !reprocess.IsNULLOrEmpty() && WaitForActive( hook, 1 ) );
            CAssetRevisionRequest request = MakePublish( packId, rockId, CurrentOf( service, rockId ), "rock mapping behind a reprocessing job" );
            request.m_assets[ 0 ].entries.push_back( MakeEntry( work, "rig-mapping", "SM_Rock_01.rigmap.json", RigMapA ) );
            request.m_sourceVfsFolder = work;
            CString setId;
            const CString publish = ApplyNoWait( service, request, &setId );
            ASSERT_TRUE( !publish.IsNULLOrEmpty() && "waiting for pack" == StateTextOf( service, publish ) );
            hook.SetHold( false );
            ASSERT_TRUE( WaitForJob( service, reprocess, job ) && ASSETJOB_STATE_DONE == job.state );
            ASSERT_TRUE( WaitForJob( service, publish, job ) && ASSETJOB_STATE_DONE == job.state && "applied" == SetStateOf( service, setId ) );
            ASSERT_TRUE( RigMapA == ReadText( rockMap ) );

            const Int64 rockNow = CurrentOf( service, rockId );
            hook.SetHold( true );
            CAssetRevisionRequest next = MakePublish( packId, rockId, rockNow, "rock mapping before a reprocessing job" );
            next.m_assets[ 0 ].entries.push_back( MakeEntry( work, "rig-mapping", "SM_Rock_01.rigmap.json", RigMapB ) );
            next.m_sourceVfsFolder = work;
            const CString first = ApplyNoWait( service, next, &setId );
            ASSERT_TRUE( !first.IsNULLOrEmpty() && WaitForActive( hook, 1 ) );
            const CString behind = StartReprocess( service, CAssetPipelineOperations::PackRegenerateIntermediate, packId );
            ASSERT_TRUE( !behind.IsNULLOrEmpty() && "waiting for pack" == StateTextOf( service, behind ) );
            hook.SetHold( false );
            ASSERT_TRUE( WaitForJob( service, first, job ) && ASSETJOB_STATE_DONE == job.state && "applied" == SetStateOf( service, setId ) );
            ASSERT_TRUE( WaitForJob( service, behind, job ) && ASSETJOB_STATE_DONE == job.state );
            ASSERT_TRUE( RigMapB == ReadText( rockMap ) && rockNow < CurrentOf( service, rockId ) );
        }
        catch ( ... )
        {
            hook.SetHold( false );
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END;

    GUCEF_TESTFW_TESTCASE( ( fixture.label + ": an overlay-only publication puts its file in place without a cook; every regeneration of the pack and of the asset and a rollback keep it; the room of the revisions is reported" ).C_String() )
        try
        {
            const CString lodPath = cooked + "/SM_Rock_01/SM_Rock_01_lod1.mesh";
            const CString rockMap = intermediate + "/SM_Rock_01.rigmap.json";
            const UInt32 calls = hook.GetCallCount();
            CAssetRevisionRequest request = MakePublish( packId, rockId, CurrentOf( service, rockId ), "a hand made level of detail" );
            request.m_assets[ 0 ].entries.push_back( MakeEntry( work, "rig-mapping", "SM_Rock_01.rigmap.json", RigMapB ) );
            request.m_assets[ 0 ].entries.push_back( MakeEntry( work, "ogre-lod", "SM_Rock_01_lod1.mesh", "a level of detail of the rock" ) );
            request.m_sourceVfsFolder = work;
            CAssetServiceDocument preview;
            request.m_mode = CAssetRevisionRequest::ModePreview;
            ASSERT_TRUE( ASSETSTORE_STATUS_OK == service.PublishRevision( CString::Empty, request, preview ) );
            ASSERT_TRUE( GUCEF_NULL != preview.document.FindChild( "plan" ) && "overlay" == Text( *preview.document.FindChild( "plan" ), "job" ) );
            CAssetServiceDocument applied;
            ASSERT_TRUE( "applied" == PreviewAndApply( service, request, false, applied ) );
            ASSERT_TRUE( calls == hook.GetCallCount() && "a level of detail of the rock" == ReadText( lodPath ) );
            CAssetServiceDocument jobResult;
            ASSERT_TRUE( ASSETSTORE_STATUS_OK == service.GetJobResult( applied.jobId, CString::Empty, CString::Empty, 0, jobResult ) );
            ASSERT_TRUE( GUCEF_NULL != jobResult.document.FindChild( "revisions" ) && 0 < Number( *jobResult.document.FindChild( "revisions" ), "packStoredBytes" ) );

            const char* const operations[] = { "pack_regenerate_target", "pack_regenerate_intermediate", "asset_regenerate_target", "asset_regenerate_intermediate" };
            for ( UInt32 o=0; o<4; ++o )
            {
                CAssetReprocessRequest spec;
                spec.operation = operations[ o ];
                spec.packId = packId;
                spec.caller = "test-owner";
                if ( 2 <= o )
                    spec.assets.push_back( "SM_Rock_01.fbx" );
                CAssetPipelineRequest pipeline;
                spec.ToRequest( pipeline );
                CAssetServiceResult started;
                CAssetJobEntry job;
                ASSERT_TRUE( ASSETSTORE_STATUS_OK == service.StartPipelineJob( CString::Empty, pipeline, started ) && WaitForJob( service, started.id, job ) );
                if ( ASSETJOB_STATE_DONE != job.state )
                    GUCEF_ERROR_LOG( LOGLEVEL_IMPORTANT, "RevisionService: " << operations[ o ] << " ended " << job.message );
                ASSERT_TRUE( ASSETJOB_STATE_DONE == job.state );
                ASSERT_TRUE( "a level of detail of the rock" == ReadText( lodPath ) && RigMapB == ReadText( rockMap ) );
            }
            const Int64 now = CurrentOf( service, rockId );
            const CString rollback = StartReprocess( service, CAssetPipelineOperations::ReprocessRollback, packId );
            CAssetJobEntry job;
            ASSERT_TRUE( !rollback.IsNULLOrEmpty() && WaitForJob( service, rollback, job ) && ASSETJOB_STATE_DONE == job.state );
            ASSERT_TRUE( "a level of detail of the rock" == ReadText( lodPath ) && now == CurrentOf( service, rockId ) );

            CAssetServiceDocument revisions;
            ASSERT_TRUE( ASSETSTORE_STATUS_OK == service.GetAssetRevisions( rockId, 0, 0, revisions ) );
            ASSERT_TRUE( 0 < Number( revisions.document, "packStoredBytes" ) && 0 < Number( revisions.document, "packStoredObjects" ) );
            ASSERT_TRUE( (Int64) CLocalAssetStoreService::DefaultRevisionStoreWarningBytes == Number( revisions.document, "packStoreWarningBytes" ) );
            ASSERT_TRUE( "false" == Text( revisions.document, "packStoreAboveWarning" ) );

            // revision 0 takes the added file away again
            ASSERT_TRUE( "applied" == PreviewAndApply( service, MakeCurrent( packId, rockId, now, 0, "the rock as cooked" ), true, applied ) );
            ASSERT_TRUE( !vfs.FileExists( lodPath ) && !vfs.FileExists( rockMap ) );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END;

    GUCEF_TESTFW_TESTCASE( ( fixture.label + ": a revision overlay of the second target checks its bases in the area of that target, not in the area of the default target, and is applied onto its cooked files" ).C_String() )
        try
        {
            SetOgreNextTargetEnabled( true );
            const CString nextCooked = layout.GetCookedFolder( root, CString::Empty, "ogrenext" );
            ASSERT_TRUE( !nextCooked.IsNULLOrEmpty() && nextCooked != cooked );
            const CString baseText = "{ \"datablock\": \"base\" }";
            const CString hlmsName = "SM_Rock_01_m.material.json";
            // the base is in the area of the default target only
            ASSERT_TRUE( WriteVfsFile( cooked + "/SM_Rock_01/" + hlmsName, baseText ) );
            const CString baseDigest = Sha256Of( BytesOf( baseText ) );
            CAssetRevisionEntry entry = MakeEntry( work, "ogrenext-hlms", hlmsName, "{ \"datablock\": \"adjusted\" }", baseDigest );
            entry.targetId = "ogrenext";
            entry.cookerId = "assetcookerOGRENEXT";
            CAssetRevisionRequest request = MakePublish( packId, rockId, CurrentOf( service, rockId ), "a datablock of the second target" );
            request.m_assets[ 0 ].entries.push_back( entry );
            request.m_sourceVfsFolder = work;
            CAssetServiceDocument applied;
            CString setId;
            ASSERT_TRUE( "failed" == PreviewAndApply( service, request, false, applied, &setId ) );
            CAssetServiceDocument set;
            ASSERT_TRUE( ASSETSTORE_STATUS_OK == service.GetRevisionSet( setId, set ) && Text( *set.document.FindChild( "set" ), "problem" ).HasSubstr( "TARGET_BASE_CHANGED" ) >= 0 );

            // the base is in the area of the target: the entry is applied there, the other area keeps its file
            ASSERT_TRUE( WriteVfsFile( nextCooked + "/SM_Rock_01/" + hlmsName, baseText ) );
            request = MakePublish( packId, rockId, CurrentOf( service, rockId ), "a datablock of the second target" );
            request.m_assets[ 0 ].entries.push_back( entry );
            request.m_sourceVfsFolder = work;
            ASSERT_TRUE( "applied" == PreviewAndApply( service, request, false, applied ) );
            ASSERT_TRUE( "{ \"datablock\": \"adjusted\" }" == ReadText( nextCooked + "/SM_Rock_01/" + hlmsName ) && baseText == ReadText( cooked + "/SM_Rock_01/" + hlmsName ) );
            SetOgreNextTargetEnabled( false );
        }
        catch ( ... )
        {
            SetOgreNextTargetEnabled( false );
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END;

    const CString treeSignature = SignatureOf( service, treeId, store );
    service.Close();

    // the same store with a state file: a revision job that the close of the service stops goes on after the next start
    CAssetStoreServiceConfig keptConfig = MakeConfig( fixture, hook );
    const CString stateDirectory = TestDirectory( fixture.label + "_state" );
    if ( DirExists( stateDirectory ) )
        DeleteDir( stateDirectory, true );
    keptConfig.stateDirectory = stateDirectory;
    keptConfig.revisions.SetAttribute( "storeWarningBytes", (UInt64) 10 );
    CString keptError;
    TAssetStoreServicePtr firstPtr = CAssetStoreGlobal::Instance()->CreateService( keptConfig, keptError );
    TAssetStoreServicePtr secondPtr;
    GUCEF_TESTFW_TESTCASE( ( fixture.label + ": a revision job stopped by the close of the service and one that waited behind it are kept in the state file and applied after the restart; the stored set goes on with its cook" ).C_String() )
        try
        {
            ASSERT_TRUE( !firstPtr.IsNULL() && ASSETSTORE_STATUS_OK == firstPtr->Open() );
            CIAssetStoreService& first = *firstPtr;
            ASSERT_TRUE( treeSignature == SignatureOf( first, treeId, *static_cast< CLocalAssetStoreService& >( first ).GetPrimaryStore() ) );
            hook.SetHold( true );
            CAssetRevisionRequest tree = MakePublish( packId, treeId, CurrentOf( first, treeId ), "the tree before the restart" );
            tree.m_assets[ 0 ].entries.push_back( MakeEntry( work, "rig-mapping", "SM_Tree_01.rigmap.json", RigMapC ) );
            tree.m_sourceVfsFolder = work;
            CString treeSet;
            const CString running = ApplyNoWait( first, tree, &treeSet );
            ASSERT_TRUE( !running.IsNULLOrEmpty() && WaitForActive( hook, 1 ) );
            CAssetRevisionRequest rock = MakePublish( packId, rockId, CurrentOf( first, rockId ), "the rock behind it" );
            rock.m_assets[ 0 ].entries.push_back( MakeEntry( work, "rig-mapping", "SM_Rock_01.rigmap.json", RigMapC ) );
            rock.m_sourceVfsFolder = work;
            CString rockSet;
            const CString waiting = ApplyNoWait( first, rock, &rockSet );
            ASSERT_TRUE( !waiting.IsNULLOrEmpty() && "waiting for pack" == StateTextOf( first, waiting ) );
            first.Close();
            hook.SetHold( false );
            ASSERT_TRUE( 0 == hook.GetActiveCount() && FileExists( CombinePath( stateDirectory, "service-state.json" ) ) );

            // the set of the stopped job is stored, not failed, and keeps its journal marker
            CAssetRevisionStore revisionStore( layout, root );
            CAssetRevisionSet stopped;
            ASSERT_TRUE( ASSETSTORE_STATUS_OK == revisionStore.ReadSet( treeSet, stopped ) && CAssetRevisionSet::StateFailed != stopped.state );
            CString::StringVector journal;
            revisionStore.ListJournal( journal );
            ASSERT_TRUE( 1 == journal.size() && treeSet == journal[ 0 ] );

            secondPtr = CAssetStoreGlobal::Instance()->CreateService( keptConfig, keptError );
            ASSERT_TRUE( !secondPtr.IsNULL() && ASSETSTORE_STATUS_OK == secondPtr->Open() );
            CIAssetStoreService& second = *secondPtr;
            CAssetJobEntry job;
            ASSERT_TRUE( WaitForJob( second, running, job ) && ASSETJOB_STATE_DONE == job.state );
            CAssetServiceDocument resumed;
            ASSERT_TRUE( ASSETSTORE_STATUS_OK == second.GetJobResult( running, CString::Empty, CString::Empty, 0, resumed ) && "true" == Text( resumed.document, "resumed" ) );
            ASSERT_TRUE( WaitForJob( second, waiting, job ) && ASSETJOB_STATE_DONE == job.state );
            ASSERT_TRUE( "applied" == SetStateOf( second, treeSet ) && "applied" == SetStateOf( second, rockSet ) );
            ASSERT_TRUE( RigMapC == ReadText( rigMapPath ) && RigMapC == ReadText( intermediate + "/SM_Rock_01.rigmap.json" ) );
            revisionStore.ListJournal( journal );
            ASSERT_TRUE( journal.empty() );
            // above the warning size of this configuration
            CAssetServiceDocument revisions;
            ASSERT_TRUE( ASSETSTORE_STATUS_OK == second.GetAssetRevisions( treeId, 0, 0, revisions ) && "true" == Text( revisions.document, "packStoreAboveWarning" ) );
            ASSERT_TRUE( GUCEF_NULL != resumed.document.FindChild( "revisions" ) && "true" == Text( *resumed.document.FindChild( "revisions" ), "packStoreAboveWarning" ) );
        }
        catch ( ... )
        {
            hook.SetHold( false );
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END;

    GUCEF_TESTFW_TESTCASE( ( fixture.label + ": the reindex from the storage rebuilds the revision rows of the service from the revision store; removing the pack removes its revision store and rows" ).C_String() )
        try
        {
            ASSERT_TRUE( !secondPtr.IsNULL() );
            CIAssetStoreService& second = *secondPtr;
            CPrimaryAssetStore& secondStore = *static_cast< CLocalAssetStoreService& >( second ).GetPrimaryStore();
            const CString before = SignatureOf( second, treeId, secondStore );
            ASSERT_TRUE( !before.IsNULLOrEmpty() );
            CString::StringVector tables;
            CAssetCatalogue::GetPackRevisionTables( tables );
            {
                MT::CScopeMutex lock( secondStore.GetIndexLock() );
                for ( size_t t=0; t<tables.size(); ++t )
                    ASSERT_TRUE( ASSETSTORE_STATUS_OK == secondStore.GetCatalogue().DeleteWhereEquals( tables[ t ], "pack_id", CVariant( packId ) ) );
            }
            ASSERT_TRUE( 0 == CurrentOf( second, treeId ) );
            CAssetServiceResult started;
            CAssetJobEntry job;
            ASSERT_TRUE( ASSETSTORE_STATUS_OK == second.ReindexFromStorage( CString::Empty, started ) && WaitForJob( second, started.id, job, 120000 ) );
            ASSERT_TRUE( before == SignatureOf( second, treeId, secondStore ) );

            CAssetServiceResult removed;
            ASSERT_TRUE( ASSETSTORE_STATUS_OK == second.RemovePack( CString::Empty, packId, true, removed ) );
            ASSERT_TRUE( !vfs.DirExists( layout.GetRevisionsFolder( root ) ) );
            for ( size_t t=0; t<tables.size(); ++t )
            {
                CDataTableQuery query;
                query.WhereEquals( "pack_id", CVariant( packId ) );
                CAssetCatalogue::TRowVector rows;
                ASSERT_TRUE( ASSETSTORE_STATUS_OK == secondStore.GetCatalogue().Select( tables[ t ], query, rows ) && rows.empty() );
            }
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END;

    if ( !secondPtr.IsNULL() )
        secondPtr->Close();
    if ( !firstPtr.IsNULL() )
        firstPtr->Close();
    if ( DirExists( stateDirectory ) )
        DeleteDir( stateDirectory, true );
}

/*-------------------------------------------------------------------------*/

void
RunRemoteSuite( SRevisionServiceFixture& fixture )
{
    MountFreshDirectory( fixture.label + "_main", fixture.base + "/main" );
    MountFreshDirectory( fixture.label + "_incoming", fixture.base + "/incoming" );
    MountFreshDirectory( fixture.label + "_work", fixture.base + "/work" );
    const CString work = fixture.base + "/work";
    CTestConverterHook hook;
    CRemoteAssetStoreWorld world( "revisions_" + fixture.label );
    world.bindingSettings.roles.insert( "mcp" );
    world.bindingSettings.roles.insert( "viewer" );
    CString error;
    CAssetStoreServiceConfig serverConfig = MakeConfig( fixture, hook );
    serverConfig.renderHook = &hook;
    const bool started = world.StartServer( serverConfig, error );
    TAssetStoreServicePtr ownerPtr;
    TAssetStoreServicePtr mcpPtr;
    TAssetStoreServicePtr viewerPtr;
    if ( started )
    {
        ownerPtr = world.MakeClient( "rv-owner", error );
        CString::StringSet mcpRoles;
        mcpRoles.insert( "mcp" );
        mcpPtr = world.MakeClient( "rv-mcp", error, &mcpRoles, false );
        CString::StringSet viewerRoles;
        viewerRoles.insert( "viewer" );
        viewerPtr = world.MakeClient( "rv-viewer", error, &viewerRoles, false );
    }
    const bool connected = started && !ownerPtr.IsNULL() && !mcpPtr.IsNULL() && !viewerPtr.IsNULL() &&
                           ASSETSTORE_STATUS_OK == ownerPtr->Open() && ASSETSTORE_STATUS_OK == mcpPtr->Open() && ASSETSTORE_STATUS_OK == viewerPtr->Open();
    CString packId;
    if ( connected && WritePackFolder( fixture.base + "/incoming/Rev_Trees", "Rev Trees", false ) )
        packId = IngestAndConvert( *world.serverService, fixture.base + "/incoming/Rev_Trees" );
    GUCEF_TESTFW_TESTCASE( ( fixture.label + ": remote: the server with a converted pack and an owner, a machine (mcp) and a viewer device connect" ).C_String() )
        ASSERT_TRUE( connected && !packId.IsNULLOrEmpty() );
    GUCEF_TESTFW_TESTCASE_END;
    if ( !connected || packId.IsNULLOrEmpty() )
    {
        world.StopServer();
        return;
    }
    CIAssetStoreService& server = *world.serverService;
    CPrimaryAssetStore& store = *static_cast< CLocalAssetStoreService& >( server ).GetPrimaryStore();
    const CString treeId = AssetIdOf( store, packId, "SM_Tree_01" );
    const CString rockId = AssetIdOf( store, packId, "SM_Rock_01" );

    GUCEF_TESTFW_TESTCASE( ( fixture.label + ": remote: the operations of the service information follow the roles of the device" ).C_String() )
        try
        {
            CAssetServiceInfo owner;
            CAssetServiceInfo viewer;
            ASSERT_TRUE( ASSETSTORE_STATUS_OK == ownerPtr->GetServiceInfo( owner ) && ASSETSTORE_STATUS_OK == viewerPtr->GetServiceInfo( viewer ) );
            ASSERT_TRUE( "1.2.0" == owner.version && owner.hasOperations && owner.HasOperation( CAssetServiceOperations::PublishRevision ) );
            ASSERT_TRUE( viewer.hasOperations && !viewer.HasOperation( CAssetServiceOperations::PublishRevision ) && viewer.HasOperation( CAssetServiceOperations::GetAssetRevisions ) );
            CString refusal;
            ASSERT_TRUE( !viewer.CanUseRevisionOperation( CAssetServiceOperations::SetCurrentRevision, refusal ) && !refusal.IsNULLOrEmpty() );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END;

    GUCEF_TESTFW_TESTCASE( ( fixture.label + ": remote: an owner device publishes through an upload of the missing content; the host stamps the device and the kind of author, the client names itself; the rows equal those of the local service" ).C_String() )
        try
        {
            CAssetRevisionRequest request = MakePublish( packId, treeId, 0, "tail chain mapping" );
            request.m_assets[ 0 ].entries.push_back( MakeEntry( work, "rig-mapping", "SM_Tree_01.rigmap.json", RigMapA ) );
            request.m_sourceVfsFolder = work;
            request.m_authorDevice = "forged-device";
            request.m_authorClient = "the-reported-client";
            CAssetServiceDocument applied;
            CString setId;
            ASSERT_TRUE( "applied" == PreviewAndApply( *ownerPtr, request, false, applied, &setId ) );
            CAssetRevisionSet set;
            CAssetServiceDocument document;
            ASSERT_TRUE( ASSETSTORE_STATUS_OK == ownerPtr->GetRevisionSet( setId, document ) && GUCEF_NULL != document.document.FindChild( "set" ) );
            set.Deserialize( *document.document.FindChild( "set" ), CDataNodeSerializableSettings() );
            ASSERT_TRUE( 0 > set.authorDevice.HasSubstr( "forged-device" ) && set.authorDevice.HasChar( '[' ) > 0 && CAssetRevisionSet::AuthorOwner == set.authorKind );
            ASSERT_TRUE( "the-reported-client" == set.authorClient );
            ASSERT_TRUE( 0 == set.authorCaller.HasSubstr( "device:" ) );
            ASSERT_TRUE( 1 == CountHistory( server, packId, CAssetRevisionRecords::OriginPublish, "caller=device:" ) );
            if ( !g_localSignature.IsNULLOrEmpty() )
                ASSERT_TRUE( g_localSignature == SignatureOf( server, treeId, store ) );
            ASSERT_TRUE( SignatureOf( server, treeId, store ) == SignatureOf( *ownerPtr, treeId, store ) );
            CAssetServiceDocument file;
            ASSERT_TRUE( ASSETSTORE_STATUS_OK == ownerPtr->GetRevisionFile( treeId, 1, "intermediate/SM_Tree_01.rigmap.json", 0, 0, file ) );
            CDynamicBuffer decoded;
            decoded.CopyAndDecodeBase64From( Text( file.document, "data" ), 0 );
            ASSERT_TRUE( CString( static_cast< const char* >( decoded.GetConstBufferPtr() ), decoded.GetDataSize() ) == RigMapA );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END;

    GUCEF_TESTFW_CLASSIFIED_TESTCASE( ( fixture.label + ": remote: a file of more than 4 MiB goes up in blocks and comes back through the client in the parts of the wire, as the local service gives it" ).C_String(), ASSETSTORETEST::VfsTablesTraits( fixture.label ) )
        try
        {
            const UInt32 size = 5 * 1024 * 1024 + 7;
            CDynamicBuffer big;
            big.SetBufferSize( size );
            for ( UInt32 i=0; i<size; ++i )
                static_cast< char* >( big.GetBufferPtr() )[ i ] = (char) ( 'a' + ( i * 7 + i / 4096 ) % 26 );
            big.SetDataSize( size );
            const CString content( static_cast< const char* >( big.GetConstBufferPtr() ), size );
            CAssetRevisionRequest request = MakePublish( packId, treeId, 1, "a large texture" );
            request.m_assets[ 0 ].entries.push_back( MakeEntry( work, "rig-mapping", "SM_Tree_01.rigmap.json", RigMapA ) );
            request.m_assets[ 0 ].entries.push_back( MakeEntry( work, "texture-replacement", "SM_Tree_01.replace/bark.png", content ) );
            request.m_sourceVfsFolder = work;
            CAssetServiceDocument applied;
            ASSERT_TRUE( "applied" == PreviewAndApply( *ownerPtr, request, false, applied ) );
            const CString entryKey = "intermediate/SM_Tree_01.replace/bark.png";
            CAssetServiceDocument head;
            CAssetServiceDocument tail;
            ASSERT_TRUE( ASSETSTORE_STATUS_OK == ownerPtr->GetRevisionFile( treeId, 2, entryKey, 0, 0, head ) );
            ASSERT_TRUE( (Int64) CIAssetStoreService::RevisionFileMaxLength == Number( head.document, "length" ) && (Int64) size == Number( head.document, "sizeBytes" ) );
            ASSERT_TRUE( ASSETSTORE_STATUS_OK == ownerPtr->GetRevisionFile( treeId, 2, entryKey, CIAssetStoreService::RevisionFileMaxLength, 0, tail ) );
            ASSERT_TRUE( (Int64) ( size - CIAssetStoreService::RevisionFileMaxLength ) == Number( tail.document, "length" ) );
            CDynamicBuffer whole;
            whole.CopyAndDecodeBase64From( Text( head.document, "data" ), 0 );
            CDynamicBuffer rest;
            rest.CopyAndDecodeBase64From( Text( tail.document, "data" ), 0 );
            whole.Append( rest.GetConstBufferPtr(), rest.GetDataSize(), true );
            ASSERT_TRUE( size == whole.GetDataSize() && Sha256Of( whole ) == Text( head.document, "sha256" ) && Sha256Of( big ) == Sha256Of( whole ) );
            // a part in the middle equals what the local service gives
            CAssetServiceDocument remotePart;
            CAssetServiceDocument localPart;
            ASSERT_TRUE( ASSETSTORE_STATUS_OK == ownerPtr->GetRevisionFile( treeId, 2, entryKey, 1024 * 1024 + 3, 3 * 1024 * 1024, remotePart ) );
            ASSERT_TRUE( ASSETSTORE_STATUS_OK == server.GetRevisionFile( treeId, 2, entryKey, 1024 * 1024 + 3, 3 * 1024 * 1024, localPart ) );
            ASSERT_TRUE( 3 * 1024 * 1024 == Number( remotePart.document, "length" ) && Text( localPart.document, "data" ) == Text( remotePart.document, "data" ) );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END;

    GUCEF_TESTFW_TESTCASE( ( fixture.label + ": remote: a machine device publishes as an agent within the machine limits; a viewer may read the history and is refused a publication" ).C_String() )
        try
        {
            CAssetRevisionRequest request = MakePublish( packId, rockId, 0, "agent mapping" );
            request.m_assets[ 0 ].entries.push_back( MakeEntry( work, "rig-mapping", "SM_Rock_01.rigmap.json", RigMapB ) );
            request.m_sourceVfsFolder = work;
            CAssetServiceDocument applied;
            CString setId;
            ASSERT_TRUE( "applied" == PreviewAndApply( *mcpPtr, request, false, applied, &setId ) );
            CAssetServiceDocument document;
            ASSERT_TRUE( ASSETSTORE_STATUS_OK == server.GetRevisionSet( setId, document ) );
            ASSERT_TRUE( CAssetRevisionSet::AuthorAgent == Text( *document.document.FindChild( "set" ), "authorKind" ) );
            // the host knows the device, the client says who works behind it: both are kept
            CAssetServiceDocument agentSet;
            ASSERT_TRUE( ASSETSTORE_STATUS_OK == server.GetRevisionSet( setId, agentSet ) );
            const CDataNode* stored = agentSet.document.FindChild( "set" );
            ASSERT_TRUE( GUCEF_NULL != stored && !Text( *stored, "authorClient" ).IsNULLOrEmpty() && Text( *stored, "authorDevice" ).HasChar( '[' ) > 0 );

            // the second machine publication of the pack within the hour is refused, and its preview says so before anybody is asked
            CAssetRevisionRequest again = MakePublish( packId, rockId, 1, "agent mapping C" );
            again.m_assets[ 0 ].entries.push_back( MakeEntry( work, "rig-mapping", "SM_Rock_01.rigmap.json", RigMapC ) );
            again.m_sourceVfsFolder = work;
            again.m_mode = CAssetRevisionRequest::ModePreview;
            CAssetServiceDocument preview;
            ASSERT_TRUE( ASSETSTORE_STATUS_OK == mcpPtr->PublishRevision( CString::Empty, again, preview ) );
            ASSERT_TRUE( Text( preview.document, "applyRefused" ).HasSubstr( "maxPublishesPerPackPerHour" ) >= 0 );
            const CString outcome = PreviewAndApply( *mcpPtr, again, false, applied );
            ASSERT_TRUE( outcome.HasSubstr( "maxPublishesPerPackPerHour" ) >= 0 );
            // the owner is not limited: the preview of the owner says nothing of it
            CAssetServiceDocument ownerPreview;
            ASSERT_TRUE( ASSETSTORE_STATUS_OK == ownerPtr->PublishRevision( CString::Empty, again, ownerPreview ) && Text( ownerPreview.document, "applyRefused" ).IsNULLOrEmpty() );
            // the content of a pack without restrictions reaches the machine role through the content gate
            CAssetServiceDocument file;
            ASSERT_TRUE( ASSETSTORE_STATUS_OK == mcpPtr->GetRevisionFile( rockId, 1, "intermediate/SM_Rock_01.rigmap.json", 0, 0, file ) );

            CAssetServiceDocument history;
            ASSERT_TRUE( ASSETSTORE_STATUS_OK == viewerPtr->GetAssetRevisions( rockId, 0, 0, history ) && 1 == Number( history.document, "currentRevision" ) );
            CAssetServiceDocument refused;
            CAssetRevisionRequest viewer = MakePublish( packId, rockId, 1, "viewer mapping" );
            viewer.m_assets[ 0 ].entries.push_back( MakeEntry( work, "rig-mapping", "SM_Rock_01.rigmap.json", RigMapA ) );
            ASSERT_TRUE( ASSETSTORE_STATUS_OK != viewerPtr->PublishRevision( CString::Empty, viewer, refused ) );
            ASSERT_TRUE( ASSETSTORE_STATUS_OK != viewerPtr->SetCurrentRevision( CString::Empty, MakeCurrent( packId, rockId, 1, 0, "viewer" ), refused ) );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END;

    // the licence flags per device. "mlexport" is the learning role of the world: it exports raw data into training
    CString::StringSet learnerRoles;
    learnerRoles.insert( "viewer" );
    learnerRoles.insert( "mlexport" );
    TAssetStoreServicePtr learnerPtr = world.MakeClient( "rv-learner", error, &learnerRoles, false );
    CString::StringSet mcpLearnerRoles;
    mcpLearnerRoles.insert( "mcp" );
    mcpLearnerRoles.insert( "mlexport" );
    TAssetStoreServicePtr mcpLearnerPtr = world.MakeClient( "rv-mcp-learner", error, &mcpLearnerRoles, false );
    // the device of the tools of the owner: the roles owner and mcp
    CString::StringSet toolRoles;
    toolRoles.insert( "mcp" );
    TAssetStoreServicePtr toolsPtr = world.MakeClient( "rv-tools", error, &toolRoles );

    CString closedId;
    CString keptId;
    GUCEF_TESTFW_TESTCASE( ( fixture.label + ": remote: the revision files of a noMachineLearning pack are for every device but those of a learning role, those of a noRedistribution pack are refused to a device without the owner role that is not of the machine role" ).C_String() )
        try
        {
            ASSERT_TRUE( !learnerPtr.IsNULL() && !mcpLearnerPtr.IsNULL() && !toolsPtr.IsNULL() );
            ASSERT_TRUE( ASSETSTORE_STATUS_OK == learnerPtr->Open() && ASSETSTORE_STATUS_OK == mcpLearnerPtr->Open() && ASSETSTORE_STATUS_OK == toolsPtr->Open() );

            const CString closedFolder = fixture.base + "/incoming/Rev_Closed";
            const CString keptFolder = fixture.base + "/incoming/Rev_Kept";
            ASSERT_TRUE( WritePackFolder( closedFolder, "Rev Closed", true ) && WritePackFolder( keptFolder, "Rev Kept", false ) );
            ASSERT_TRUE( WriteVfsFile( keptFolder + "/pack.json", CString( "{ \"title\": \"Rev Kept\", \"author\": \"Test Seller\", \"licence\": { \"name\": \"CC BY 4.0\", \"restrictions\": [ \"noRedistribution\" ] } }" ) ) );
            const CString closedPack = IngestAndConvert( server, closedFolder );
            const CString keptPack = IngestAndConvert( server, keptFolder );
            ASSERT_TRUE( !closedPack.IsNULLOrEmpty() && !keptPack.IsNULLOrEmpty() );
            closedId = AssetIdOf( store, closedPack, "SM_Rock_01" );
            keptId = AssetIdOf( store, keptPack, "SM_Rock_01" );

            const CString packs[] = { closedPack, keptPack };
            const CString assets[] = { closedId, keptId };
            for ( UInt32 p=0; p<2; ++p )
            {
                CAssetRevisionRequest publish = MakePublish( packs[ p ], assets[ p ], 0, "a mapping" );
                publish.m_assets[ 0 ].entries.push_back( MakeEntry( work, "rig-mapping", "SM_Rock_01.rigmap.json", RigMapA ) );
                publish.m_sourceVfsFolder = work;
                CAssetServiceDocument applied;
                ASSERT_TRUE( "applied" == PreviewAndApply( server, publish, false, applied ) );
            }

            const CString entry = "intermediate/SM_Rock_01.rigmap.json";
            class CRead
            {
                public:

                CIAssetStoreService* device;
                bool closed;    /**< whether the device reads the file of the noMachineLearning pack */
                bool kept;      /**< whether the device reads the file of the noRedistribution pack */
            };
            const CRead reads[] = { { ownerPtr.GetPointerAlways(), true, true },
                                    { toolsPtr.GetPointerAlways(), true, true },
                                    { mcpPtr.GetPointerAlways(), true, true },
                                    { viewerPtr.GetPointerAlways(), true, false },
                                    { learnerPtr.GetPointerAlways(), false, false },
                                    { mcpLearnerPtr.GetPointerAlways(), false, true } };
            for ( UInt32 r=0; r<6; ++r )
            {
                CAssetServiceDocument file;
                ASSERT_TRUE( reads[ r ].closed == ( ASSETSTORE_STATUS_OK == reads[ r ].device->GetRevisionFile( closedId, 1, entry, 0, 0, file ) ) );
                ASSERT_TRUE( reads[ r ].closed == !Text( file.document, "data" ).IsNULLOrEmpty() );
                ASSERT_TRUE( reads[ r ].kept == ( ASSETSTORE_STATUS_OK == reads[ r ].device->GetRevisionFile( keptId, 1, entry, 0, 0, file ) ) );
                ASSERT_TRUE( reads[ r ].kept == !Text( file.document, "data" ).IsNULLOrEmpty() );
            }
            CAssetServiceDocument open;
            ASSERT_TRUE( ASSETSTORE_STATUS_OK == mcpLearnerPtr->GetRevisionFile( rockId, 1, "intermediate/SM_Rock_01.rigmap.json", 0, 0, open ) );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END;

    GUCEF_TESTFW_TESTCASE( ( fixture.label + ": remote: a render for a device of a learning role is given noMachineLearning, whatever the client sent; no other device is given a flag" ).C_String() )
        try
        {
            class CRender
            {
                public:

                CIAssetStoreService* device;
                const char* sent;       /**< what the client names itself, none when null */
                const char* given;      /**< what the renderer is given */
            };
            const CRender renders[] = { { ownerPtr.GetPointerAlways(), GUCEF_NULL, "-" },
                                        { toolsPtr.GetPointerAlways(), GUCEF_NULL, "-" },
                                        { mcpPtr.GetPointerAlways(), GUCEF_NULL, "-" },
                                        { viewerPtr.GetPointerAlways(), GUCEF_NULL, "-" },
                                        { learnerPtr.GetPointerAlways(), GUCEF_NULL, "noMachineLearning" },
                                        { learnerPtr.GetPointerAlways(), "", "noMachineLearning" },
                                        { mcpLearnerPtr.GetPointerAlways(), "noRedistribution", "noMachineLearning" },
                                        { toolsPtr.GetPointerAlways(), "noMachineLearning", "noMachineLearning" } };
            for ( UInt32 r=0; r<8; ++r )
            {
                CAssetPipelineRequest request;
                request.operation = CAssetPipelineOperations::RenderSheet;
                request.arguments.SetName( "arguments" );
                request.arguments.SetNodeType( GUCEF_DATATYPE_OBJECT );
                request.arguments.SetAttribute( "tile", (UInt32) 256 );
                if ( GUCEF_NULL != renders[ r ].sent )
                    request.arguments.SetAttribute( "withheldRestrictions", renders[ r ].sent );
                CAssetServiceDocument answer;
                ASSERT_TRUE( ASSETSTORE_STATUS_OK == renders[ r ].device->RenderSheet( request, answer ) );
                ASSERT_TRUE( CString( renders[ r ].given ) == hook.GetLastRenderRestrictions() );
                // the same asked as a query of the pipeline
                ASSERT_TRUE( ASSETSTORE_STATUS_OK == renders[ r ].device->RunPipelineQuery( request, answer ) );
                ASSERT_TRUE( CString( renders[ r ].given ) == hook.GetLastRenderRestrictions() );
            }
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END;

    if ( !learnerPtr.IsNULL() )
        learnerPtr->Close();
    if ( !mcpLearnerPtr.IsNULL() )
        mcpLearnerPtr->Close();
    if ( !toolsPtr.IsNULL() )
        toolsPtr->Close();
    ownerPtr->Close();
    mcpPtr->Close();
    viewerPtr->Close();
    world.StopServer();
}

/*-------------------------------------------------------------------------*/

void
DropSchema( const SRevisionServiceFixture& fixture, const CString& schema )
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
PerformRevisionServiceUnitTests( void )
{
    GUCEF_TESTFW_SUITE_SCOPE( "RevisionServiceUnit" );

    GUCEF_TESTFW_TESTCASE( "Service information: a service without a list of operations is too old for revisions, and says so" )
        try
        {
            // what a server of version 1.0.0 answers: no member "operations"
            CDataNode old( "info", GUCEF_DATATYPE_OBJECT );
            old.SetAttribute( "implementationId", "remote" );
            old.SetAttribute( "version", "1.0.0" );
            CAssetServiceInfo info;
            ASSERT_TRUE( info.Deserialize( old, CDataNodeSerializableSettings() ) && !info.hasOperations );
            CString refusal;
            ASSERT_TRUE( !info.CanUseRevisionOperation( CAssetServiceOperations::PublishRevision, refusal ) );
            ASSERT_TRUE( refusal.HasSubstr( "1.0.0" ) >= 0 && refusal.HasSubstr( "too old for revisions" ) >= 0 );

            // a fake service of the tests describes itself without the list
            CFakeAssetStoreService fake;
            CAssetServiceInfo fakeInfo;
            fake.GetServiceInfo( fakeInfo );
            ASSERT_TRUE( !fakeInfo.hasOperations && !fakeInfo.CanUseRevisionOperation( CAssetServiceOperations::GetAssetRevisions, refusal ) && refusal.HasSubstr( "too old" ) >= 0 );
            CAssetServiceDocument unsupported;
            ASSERT_TRUE( ASSETSTORE_STATUS_UNSUPPORTED == fake.GetAssetRevisions( "as00000000000000000000", 0, 0, unsupported ) );

            // the list goes over the wire and back
            CAssetServiceInfo current;
            current.version = "1.1.0";
            CAssetServiceOperations::GetKnown( current.operations );
            current.hasOperations = true;
            CDataNode node( "info", GUCEF_DATATYPE_OBJECT );
            ASSERT_TRUE( current.Serialize( node, CDataNodeSerializableSettings() ) );
            CAssetServiceInfo back;
            ASSERT_TRUE( back.Deserialize( node, CDataNodeSerializableSettings() ) && back.hasOperations && back.HasOperation( CAssetServiceOperations::SetCurrentRevision ) );
            ASSERT_TRUE( back.CanUseRevisionOperation( CAssetServiceOperations::PublishRevision, refusal ) );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END;

    GUCEF_TESTFW_TESTCASE( "Operations: the group Revisions is known, its writes carry a command id, and the list holds every known operation" )
        try
        {
            ASSERT_TRUE( CAssetServiceOperations::IsKnown( "Revisions/PublishRevision" ) && CAssetServiceOperations::IsMutation( CAssetServiceOperations::PublishRevision ) );
            ASSERT_TRUE( CAssetServiceOperations::IsMutation( CAssetServiceOperations::SetCurrentRevision ) && !CAssetServiceOperations::IsMutation( CAssetServiceOperations::GetRevisionFile ) );
            CString::StringSet known;
            CAssetServiceOperations::GetKnown( known );
            ASSERT_TRUE( known.size() > 80 );
            for ( CString::StringSet::const_iterator k=known.begin(); k!=known.end(); ++k )
                ASSERT_TRUE( CAssetServiceOperations::IsKnown( (*k) ) );
            // a request reads back what it wrote
            CAssetRevisionRequest request;
            request.m_mode = CAssetRevisionRequest::ModeApply;
            request.m_packId = "pk1";
            request.m_notes = "notes";
            request.m_uploadId = "up1";
            CAssetRevision item;
            item.assetId = "as1";
            item.parentRevision = 3;
            item.revertsTo = 2;
            request.m_assets.push_back( item );
            CDataNode node( "request", GUCEF_DATATYPE_OBJECT );
            ASSERT_TRUE( request.Serialize( node, CDataNodeSerializableSettings() ) );
            CAssetRevisionRequest back;
            ASSERT_TRUE( back.Deserialize( node, CDataNodeSerializableSettings() ) && back.IsApply() && 1 == back.m_assets.size() );
            ASSERT_TRUE( 3 == back.m_assets[ 0 ].parentRevision && 2 == back.m_assets[ 0 ].revertsTo && "up1" == back.m_uploadId );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END;
}

/*-------------------------------------------------------------------------*/

void
PerformRevisionServiceVfsTablesTests( void )
{
    GUCEF_TESTFW_SUITE_SCOPE( "RevisionServiceVfsTables" );

    SRevisionServiceFixture fixture;
    fixture.label = "rs_vfstables";
    fixture.base = "astest/rs_vfstables";
    MountFreshDirectory( "rs_vfstables_catalogue", "astest/rs_vfstables/catalogue" );
    fixture.database.backendName = "vfstables";
    fixture.database.database = "astest/rs_vfstables/catalogue/db";
    fixture.database.backendOptions.SetAllowMultipleValues( false );
    fixture.database.backendOptions.Set( "syncWrites", CVariant( "false" ) );
    g_localSignature.Clear();
    RunLocalSuite( fixture );
    UnmountDirectory( "rs_vfstables_catalogue" );
    UnmountDirectory( "rs_vfstables_main" );
    UnmountDirectory( "rs_vfstables_incoming" );
    UnmountDirectory( "rs_vfstables_work" );

    SRevisionServiceFixture remote( fixture );
    remote.label = "rs_vfstables_remote";
    remote.base = "astest/rs_vfstables_remote";
    MountFreshDirectory( "rs_vfstables_remote_catalogue", "astest/rs_vfstables_remote/catalogue" );
    remote.database.database = "astest/rs_vfstables_remote/catalogue/db";
    RunRemoteSuite( remote );
    UnmountDirectory( "rs_vfstables_remote_catalogue" );
    UnmountDirectory( "rs_vfstables_remote_main" );
    UnmountDirectory( "rs_vfstables_remote_incoming" );
    UnmountDirectory( "rs_vfstables_remote_work" );
}

/*-------------------------------------------------------------------------*/

void
PerformRevisionServicePostgreSqlTests( void )
{
    GUCEF_TESTFW_SUITE_SCOPE( "RevisionServicePostgreSql" );

    CString connectionString;
    if ( !GetPostgreSqlConnectionString( connectionString ) )
    {
        GUCEF_LOG( LOGLEVEL_IMPORTANT, "RevisionServicePostgreSql: GUCEF_TEST_POSTGRESQL is not set, the PostgreSQL tests are skipped" );
        GUCEF_TESTFW_TESTCASE( "PostgreSQL: the revision service against a PostgreSQL test database" )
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
    const char* const labels[] = { "rs_postgresql", "rs_postgresql_remote" };
    g_localSignature.Clear();
    for ( UInt32 run=0; run<2; ++run )
    {
        SRevisionServiceFixture fixture;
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
        UnmountDirectory( CString( labels[ run ] ) + "_work" );
    }
}
