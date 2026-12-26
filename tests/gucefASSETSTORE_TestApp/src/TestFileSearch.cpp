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

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_CORE_CDATANODE_H
#include "CDataNode.h"
#define GUCEF_CORE_CDATANODE_H
#endif /* GUCEF_CORE_CDATANODE_H ? */

#ifndef GUCEF_ASSETSTORE_H
#include "gucefASSETSTORE.h"
#define GUCEF_ASSETSTORE_H
#endif /* GUCEF_ASSETSTORE_H ? */

#ifndef GUCEF_ASSETSTORE_CASSETFILESCAN_H
#include "gucefASSETSTORE_CAssetFileScan.h"
#define GUCEF_ASSETSTORE_CASSETFILESCAN_H
#endif /* GUCEF_ASSETSTORE_CASSETFILESCAN_H ? */

#ifndef GUCEF_ASSETSTORE_CASSETFILERESULTCOLLECTOR_H
#include "gucefASSETSTORE_CAssetFileResultCollector.h"
#define GUCEF_ASSETSTORE_CASSETFILERESULTCOLLECTOR_H
#endif /* GUCEF_ASSETSTORE_CASSETFILERESULTCOLLECTOR_H ? */

#ifndef TESTASSETSTOREREMOTEWORLD_H
#include "TestAssetStoreRemoteWorld.h"
#define TESTASSETSTOREREMOTEWORLD_H
#endif /* TESTASSETSTOREREMOTEWORLD_H ? */

#ifndef TESTTOOLSFIXTURE_H
#include "TestToolsFixture.h"
#define TESTTOOLSFIXTURE_H
#endif /* TESTTOOLSFIXTURE_H ? */

#ifndef TESTFAKEASSETSTORESERVICE_H
#include "TestFakeAssetStoreService.h"
#define TESTFAKEASSETSTORESERVICE_H
#endif /* TESTFAKEASSETSTORESERVICE_H ? */

#ifndef GUCEF_COMCORE_CCOMCOREGLOBAL_H
#include "gucefCOMCORE_CComCoreGlobal.h"
#define GUCEF_COMCORE_CCOMCOREGLOBAL_H
#endif /* GUCEF_COMCORE_CCOMCOREGLOBAL_H ? */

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

#include "TestFileSearch.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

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

const char* const DigestSword   = "aaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaa";
const char* const DigestTexture = "bbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbb";

typedef CAssetCatalogue::TRow TRow;
typedef CAssetCatalogue::TRowVector TRowVector;

void
AddPackRow( TRowVector& rows, const char* id, const char* title, const char* seller, const char* licenceClass, const char* state )
{
    TRow row;
    row[ "pack_id" ] = CVariant( id );
    row[ "source_id" ] = CVariant( "disk" );
    row[ "title" ] = CVariant( title );
    row[ "seller" ] = CVariant( seller );
    row[ "licence_class" ] = CVariant( licenceClass );
    row[ "location_id" ] = CVariant( "main" );
    row[ "root_path" ] = CVariant( CString( "packs/" ) + id );
    row[ "size_bytes" ] = CVariant( (Int64) 1000 );
    row[ "state" ] = CVariant( state );
    rows.push_back( row );
}

void
AddAssetRow( TRowVector& rows, const CString& id, const char* packId, const char* kind, const char* name, const char* category, Int64 size )
{
    TRow row;
    row[ "asset_id" ] = CVariant( id );
    row[ "pack_id" ] = CVariant( packId );
    row[ "kind" ] = CVariant( kind );
    row[ "name" ] = CVariant( name );
    row[ "category_id" ] = CVariant( category );
    row[ "size_bytes" ] = CVariant( size );
    rows.push_back( row );
}

void
AddFileRow( TRowVector& rows, const CString& assetId, const char* packId, const CString& path, const char* role, Int64 size, const char* digest = "" )
{
    TRow row;
    row[ "asset_id" ] = CVariant( assetId );
    row[ "pack_id" ] = CVariant( packId );
    row[ "path" ] = CVariant( path );
    row[ "role" ] = CVariant( role );
    row[ "size_bytes" ] = CVariant( size );
    row[ "digest" ] = CVariant( digest );
    rows.push_back( row );
}

void
AddKeywordRow( TRowVector& rows, const char* keyword, const char* assetId, Int64 weight )
{
    TRow row;
    row[ "keyword" ] = CVariant( keyword );
    row[ "object_id" ] = CVariant( assetId );
    row[ "object_type" ] = CVariant( "asset" );
    row[ "pack_id" ] = CVariant( "pk-open" );
    row[ "field" ] = CVariant( "name" );
    row[ "weight" ] = CVariant( weight );
    rows.push_back( row );
}

/**
 *  Three packs: an open one, one whose licence forbids machine learning and a staged one. The open one has a texture
 *  that two assets have, an asset whose id has not the usual form, a file inside an archive and a missing file.
 *  Seen without filters: six files.
 */
bool
WriteCatalogue( CAssetCatalogue& catalogue )
{
    TRowVector packs;
    AddPackRow( packs, "pk-open", "Open Armoury", "Forge", "cc0", "ingested" );
    AddPackRow( packs, "pk-restricted", "Restricted Armoury", "Anvil", "cc-by", "ingested" );
    AddPackRow( packs, "pk-staged", "Staged", "Forge", "cc0", "staged" );
    packs[ 1 ][ "licence_restrictions" ] = CVariant( "noMachineLearning" );
    packs[ 1 ][ "root_path" ] = CVariant( CPackStorageLayout::MakeRootPath( "forge/restricted" ) );
    TRowVector relations( 1 );
    relations[ 0 ][ "from_asset" ] = CVariant( "as1aaa" );
    relations[ 0 ][ "to_asset" ] = CVariant( "asabbb" );
    relations[ 0 ][ "kind" ] = CVariant( "usesTexture" );
    TRowVector facets( 1 );
    facets[ 0 ][ "object_id" ] = CVariant( "pk-restricted" );
    facets[ 0 ][ "facet" ] = CVariant( "licenceRestriction" );
    facets[ 0 ][ "value" ] = CVariant( "noMachineLearning" );
    facets[ 0 ][ "object_type" ] = CVariant( "pack" );
    facets[ 0 ][ "pack_id" ] = CVariant( "pk-restricted" );
    TRowVector assets;
    AddAssetRow( assets, "as1aaa", "pk-open", "model", "Sword", "weapons/swords", 500 );
    AddAssetRow( assets, "as2bbb", "pk-open", "texture", "Sword_D", "textures", 50 );
    AddAssetRow( assets, "asabbb", "pk-restricted", "model", "Axe", "weapons/axes", 200 );
    AddAssetRow( assets, "asfccc", "pk-staged", "model", "Staged", "weapons/swords", 10 );
    AddAssetRow( assets, "zz-plain", "pk-open", "audio", "Hit", "", 10 );
    TRowVector keywords;
    AddKeywordRow( keywords, "sword", "as1aaa", 1 );
    AddKeywordRow( keywords, "sword", "as2bbb", 3 );
    AddKeywordRow( keywords, "axe", "asabbb", 1 );
    TRowVector files;
    AddFileRow( files, "as1aaa", "pk-open", "Meshes/Sword.fbx", "main", 100, DigestSword );
    AddFileRow( files, "as1aaa", "pk-open", "Textures/Sword_D.png", "texture", 50, DigestTexture );
    AddFileRow( files, "as2bbb", "pk-open", "Textures/Sword_D.png", "main", 50, DigestTexture );
    AddFileRow( files, "as2bbb", "pk-open", "Textures/Sword_N.tga", "sidecar", 60 );
    AddFileRow( files, "asabbb", "pk-restricted", "Meshes/Axe.fbx", "main", 200 );
    AddFileRow( files, "asfccc", "pk-staged", "Meshes/Staged.fbx", "main", 10 );
    AddFileRow( files, "zz-plain", "pk-open", "Audio/bundle.zip/Hit.WAV", "main", 10 );
    AddFileRow( files, "zz-plain", "pk-open", "Audio/lost.wav", "missing", 0 );
    TRowVector history( 3 );
    const char* const historyPacks[] = { "pk-open", "pk-restricted", "" };
    const char* const historyIds[] = { "h-open", "h-restricted", "h-none" };
    for ( size_t i=0; i<history.size(); ++i )
    {
        history[ i ][ "entry_id" ] = CVariant( historyIds[ i ] );
        history[ i ][ "pack_id" ] = CVariant( historyPacks[ i ] );
        history[ i ][ "started_ms" ] = CVariant( (Int64) i + 1 );
    }
    TRowVector revisionSets( 2 );
    revisionSets[ 0 ][ "set_id" ] = CVariant( "set-open" );
    revisionSets[ 0 ][ "pack_id" ] = CVariant( "pk-open" );
    revisionSets[ 1 ][ "set_id" ] = CVariant( "set-mixed" );
    revisionSets[ 1 ][ "pack_id" ] = CVariant( "pk-open" );
    TRowVector revisions( 3 );
    const char* const revisionAssets[] = { "as1aaa", "as1aaa", "asabbb" };
    const char* const revisionSetIds[] = { "set-open", "set-mixed", "set-mixed" };
    const char* const revisionPacks[] = { "pk-open", "pk-open", "pk-restricted" };
    for ( size_t i=0; i<revisions.size(); ++i )
    {
        revisions[ i ][ "asset_id" ] = CVariant( revisionAssets[ i ] );
        revisions[ i ][ "revision" ] = CVariant( (Int64) ( 1 == i ? 2 : 1 ) );
        revisions[ i ][ "set_id" ] = CVariant( revisionSetIds[ i ] );
        revisions[ i ][ "pack_id" ] = CVariant( revisionPacks[ i ] );
    }
    return ASSETSTORE_STATUS_OK == catalogue.Write( "packs", packs ) &&
           ASSETSTORE_STATUS_OK == catalogue.Write( "ingest_history", history ) &&
           ASSETSTORE_STATUS_OK == catalogue.Write( "revision_sets", revisionSets ) &&
           ASSETSTORE_STATUS_OK == catalogue.Write( "asset_revisions", revisions ) &&
           ASSETSTORE_STATUS_OK == catalogue.Write( "facets", facets ) &&
           ASSETSTORE_STATUS_OK == catalogue.Write( "relations", relations ) &&
           ASSETSTORE_STATUS_OK == catalogue.Write( "assets", assets ) &&
           ASSETSTORE_STATUS_OK == catalogue.Write( "keywords", keywords ) &&
           ASSETSTORE_STATUS_OK == catalogue.Write( "asset_files", files );
}

/** A configuration of a store on vfstables in folders of its own */
CAssetStoreServiceConfig
MakeConfig( const CString& name )
{
    const CString base = "astest/" + name;
    MountFreshDirectory( name + "_main", base + "/main" );
    MountFreshDirectory( name + "_catalogue", base + "/catalogue" );
    CAssetStoreServiceConfig config;
    config.primaryStore.locations.clear();
    CAssetStorageLocation main;
    main.locationId = "main";
    main.name = "Main";
    main.vfsRoot = base + "/main";
    config.primaryStore.locations.push_back( main );
    config.primaryStore.defaultLocationId = "main";
    config.primaryStore.database.backendName = "vfstables";
    config.primaryStore.database.database = base + "/catalogue/db";
    config.primaryStore.database.backendOptions.SetAllowMultipleValues( false );
    config.primaryStore.database.backendOptions.Set( "syncWrites", CVariant( "false" ) );
    config.loadDownloadQueue = false;
    config.startDownloads = false;
    return config;
}

void
UnmountConfig( const CString& name )
{
    UnmountDirectory( name + "_main" );
    UnmountDirectory( name + "_catalogue" );
}

CAssetSearchQuery
FileQuery( void )
{
    CAssetSearchQuery query;
    query.m_resultKind = "files";
    query.m_sort = "name";
    query.m_pageSize = 1000;
    return query;
}

/** The names of the files of a page, joined by ','; "!" and the status when the search failed */
CString
Names( const CPrimaryAssetStore& store, const CAssetSearchQuery& query )
{
    CAssetSearchResultPage page;
    const TAssetStoreStatus status = store.Search( query, page );
    if ( ASSETSTORE_STATUS_OK != status )
        return "!" + ToString( (Int32) status );
    CString names;
    for ( size_t f=0; f<page.m_files.size(); ++f )
        names += ( 0 == f ? CString::Empty : CString( "," ) ) + page.m_files[ f ].m_name;
    return names;
}

/** Whether a file of the set has this text in its path */
bool
HasFile( const CAssetFileSet& set, const char* text )
{
    for ( size_t f=0; f<set.files.size(); ++f )
        if ( set.files[ f ].path.HasSubstr( text ) >= 0 )
            return true;
    return false;
}

/** Puts the host in front of a fake service; the client is used again once it has the description of that service */
bool
ServeFake( CRemoteAssetStoreWorld& world, CFakeAssetStoreService* fake, TAssetStoreServicePtr& client, bool searchesFiles )
{
    CAssetServiceInfo info;
    info.capabilities.insert( "catalogue" );
    if ( searchesFiles )
        info.capabilities.insert( "search.files" );
    fake->SetAnswer( CAssetServiceOperations::GetServiceInfo, ASSETSTORE_STATUS_OK, &info );
    fake->SetOpen( true );
    world.StopHost();
    world.serverService = TAssetStoreServicePtr( ( CTSharedPtr< CIAssetStoreService, MT::CMutex >( fake ) ) );
    CString error;
    if ( !world.StartHost( error ) )
        return false;
    for ( UInt32 waited=0; waited<15000; waited+=100 )
    {
        PumpFor( 100 );
        CAssetServiceInfo seen;
        if ( ASSETSTORE_STATUS_OK == client->GetServiceInfo( seen ) && searchesFiles == seen.HasCapability( "search.files" ) && !seen.HasCapability( "suggest" ) )
            return true;
    }
    return false;
}

const char* const AllByName = "Axe.fbx,Hit.WAV,Sword.fbx,Sword_D.png,Sword_N.tga,lost.wav";

const CAssetSearchFileHit*
FindFile( const CAssetSearchResultPage& page, const CString& name )
{
    for ( size_t f=0; f<page.m_files.size(); ++f )
        if ( page.m_files[ f ].m_name == name )
            return &page.m_files[ f ];
    return GUCEF_NULL;
}

/** Keeps the rows of a scan */
class CRowRecorder : public CIAssetFileVisitor
{
    public:

    CString::StringVector rows;

    CRowRecorder( void ) : CIAssetFileVisitor(), rows() {}

    virtual void OnAssetFile( const CAssetFileRow& file ) GUCEF_VIRTUAL_OVERRIDE
    {
        rows.push_back( file.assetId + ":" + file.path );
    }
};

CString
Refusal( const CAssetSearchQuery& query )
{
    CString message;
    return query.Validate( message ) ? CString( "accepted" ) : message;
}

/*-------------------------------------------------------------------------*/

void
RunQueryAndCollectorTests( void )
{
    GUCEF_TESTFW_TESTCASE( "File search: an unknown result kind, file filters on another kind, sorts that do not fit and bounds are refused in words" )
        try
        {
            CAssetSearchQuery query;
            ASSERT_TRUE( "accepted" == Refusal( query ) );
            query.m_resultKind = "PACKS";
            ASSERT_TRUE( "accepted" == Refusal( query ) );
            query.m_resultKind = "folders";
            ASSERT_TRUE( Refusal( query ).HasSubstr( "there is no result kind \"folders\"" ) >= 0 );

            query = CAssetSearchQuery();
            query.m_filePatterns.insert( "x" );
            ASSERT_TRUE( Refusal( query ).HasSubstr( "file filters" ) >= 0 );
            query = CAssetSearchQuery();
            query.m_fileExtensions.insert( "png" );
            ASSERT_TRUE( Refusal( query ).HasSubstr( "file filters" ) >= 0 );
            query = CAssetSearchQuery();
            query.m_minFileBytes = 0;
            ASSERT_TRUE( Refusal( query ).HasSubstr( "file filters" ) >= 0 );

            query = FileQuery();
            query.m_sort = "newest";
            ASSERT_TRUE( Refusal( query ).HasSubstr( "files are sorted by" ) >= 0 );

            query = FileQuery();
            for ( UInt32 i=0; i<=CAssetFileFilter::MaxPatterns; ++i )
                query.m_filePatterns.insert( "p" + ToString( i ) );
            ASSERT_TRUE( Refusal( query ).HasSubstr( "too many file name patterns" ) >= 0 );
            query = FileQuery();
            CString longPattern( "a" );
            while ( longPattern.Length() <= CAssetFileFilter::MaxPatternBytes )
                longPattern += "*a";
            query.m_filePatterns.insert( longPattern );
            ASSERT_TRUE( Refusal( query ).HasSubstr( "too long" ) >= 0 );
            query = FileQuery();
            for ( UInt32 i=0; i<=CAssetFileFilter::MaxValues; ++i )
                query.m_fileDigests.insert( "d" + ToString( i ) );
            ASSERT_TRUE( Refusal( query ).HasSubstr( "too many file digests" ) >= 0 );

            query = FileQuery();
            query.m_pageSize = 1000;
            query.m_pageIndex = 99;
            ASSERT_TRUE( "accepted" == Refusal( query ) );
            query.m_pageIndex = 100;
            ASSERT_TRUE( Refusal( query ).HasSubstr( "narrow the search" ) >= 0 );
            query.m_pageIndex = GUCEF_INT64MAX;
            ASSERT_TRUE( Refusal( query ).HasSubstr( "narrow the search" ) >= 0 );
            query.m_pageSize = GUCEF_INT64MAX;    // taken as the largest page
            query.m_pageIndex = 99;
            ASSERT_TRUE( "accepted" == Refusal( query ) );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END;

    GUCEF_TESTFW_TESTCASE( "File search: the form of a query without files is that of a reader without them; a page of files round trips and an older page reads as one without files" )
        try
        {
            CDataNodeSerializableSettings settings;
            CAssetSearchQuery query;
            CDataNode plain( "query", GUCEF_DATATYPE_OBJECT );
            ASSERT_TRUE( query.Serialize( plain, settings ) );
            const char* added[] = { "filePatterns", "filePatternsOnPath", "fileExtensions", "minFileBytes", "maxFileBytes", "fileRoles", "fileDigests" };
            for ( UInt32 i=0; i<sizeof( added ) / sizeof( added[ 0 ] ); ++i )
                ASSERT_TRUE( GUCEF_NULL == plain.FindChild( added[ i ] ) && GUCEF_NULL == plain.GetAttribute( added[ i ] ) );

            query = FileQuery();
            query.m_filePatterns.insert( "*.png" );
            query.m_filePatternsOnPath = true;
            query.m_fileExtensions.insert( "png" );
            query.m_minFileBytes = 3;
            query.m_maxFileBytes = 9;
            query.m_fileRoles.insert( "main" );
            query.m_fileDigests.insert( DigestSword );
            CDataNode full( "query", GUCEF_DATATYPE_OBJECT );
            ASSERT_TRUE( query.Serialize( full, settings ) );
            CAssetSearchQuery read;
            ASSERT_TRUE( read.Deserialize( full, settings ) );
            ASSERT_TRUE( read.m_filePatterns == query.m_filePatterns && read.m_filePatternsOnPath && read.m_fileExtensions == query.m_fileExtensions &&
                         3 == read.m_minFileBytes && 9 == read.m_maxFileBytes && read.m_fileRoles == query.m_fileRoles && read.m_fileDigests == query.m_fileDigests && read.IsFileSearch() );

            CAssetSearchResultPage page;
            page.m_resultKind = "files";
            page.m_total = 7;
            page.m_totalIsLowerBound = true;
            CAssetSearchFileHit hit;
            hit.m_assetId = "as1";
            hit.m_packId = "pk";
            hit.m_path = "a/b.png";
            hit.m_name = "b.png";
            hit.m_digest = DigestSword;
            hit.m_role = "main";
            hit.m_vfsPath = "root/a/b.png";
            hit.m_sizeBytes = 12;
            hit.m_available = true;
            page.m_files.push_back( hit );
            CDataNode node( "page", GUCEF_DATATYPE_OBJECT );
            ASSERT_TRUE( page.Serialize( node, settings ) );
            CAssetSearchResultPage back;
            ASSERT_TRUE( back.Deserialize( node, settings ) );
            ASSERT_TRUE( "files" == back.m_resultKind && 7 == back.m_total && back.m_totalIsLowerBound && back.m_hits.empty() && 1 == back.m_files.size() );
            if ( 1 == back.m_files.size() )
                ASSERT_TRUE( "a/b.png" == back.m_files[ 0 ].m_path && "b.png" == back.m_files[ 0 ].m_name && DigestSword == back.m_files[ 0 ].m_digest && "main" == back.m_files[ 0 ].m_role &&
                             "root/a/b.png" == back.m_files[ 0 ].m_vfsPath && 12 == back.m_files[ 0 ].m_sizeBytes && back.m_files[ 0 ].m_available && "as1" == back.m_files[ 0 ].m_assetId );

            CDataNode older( "page", GUCEF_DATATYPE_OBJECT );
            older.SetAttribute( "total", (UInt64) 2 );
            ASSERT_TRUE( back.Deserialize( older, settings ) );
            ASSERT_TRUE( 2 == back.m_total && back.m_files.empty() && back.m_resultKind.IsNULLOrEmpty() && !back.m_totalIsLowerBound );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END;

    GUCEF_TESTFW_TESTCASE( "File search: past the bound of counted rows the total is a lower bound and the kept files stay the first; under it duplicates do not count" )
        try
        {
            CAssetFileRow row;
            row.assetId = "a";
            row.packId = "p";
            CAssetFileResultCollector::TAssetNumberVector assets;
            bool lowerBound = true;
            {
                CAssetFileResultCollector collector( CAssetFileResultCollector::SORT_PATH, 3, 16 );
                collector.AddAsset( "a", 0 );
                for ( UInt32 i=0; i<40; ++i )
                {
                    row.path = "f" + ToString( 10+i/4 );       // every file four times
                    collector.OnAssetFile( row );
                }
                ASSERT_TRUE( 10 == collector.CountFiles( assets, lowerBound ) && !lowerBound && 10 == assets.size() && 3 == collector.GetFiles().size() );
            }
            CAssetFileResultCollector collector( CAssetFileResultCollector::SORT_PATH, 3, 16 );
            collector.AddAsset( "a", 0 );
            for ( UInt32 i=0; i<40; ++i )
            {
                row.path = "f" + ToString( 99-i );
                collector.OnAssetFile( row );
            }
            const UInt64 counted = collector.CountFiles( assets, lowerBound );
            ASSERT_TRUE( lowerBound && counted >= 14 && counted <= 16 );
            ASSERT_TRUE( 3 == collector.GetFiles().size() && "f60" == (*collector.GetFiles().begin()).first.path );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END;
}

/*-------------------------------------------------------------------------*/

void
RunStoreTests( const CAssetStoreServiceConfig& config )
{
    CPrimaryAssetStore store;
    store.SetSettings( config.primaryStore );
    const bool ready = ASSETSTORE_STATUS_OK == store.Open() && WriteCatalogue( store.GetCatalogue() );

    GUCEF_TESTFW_TESTCASE( "File search: every file of the ingested packs once, a shared one under the asset with the lowest id; its members" )
        try
        {
            ASSERT_TRUE( ready );
            CAssetSearchResultPage page;
            ASSERT_TRUE( ASSETSTORE_STATUS_OK == store.Search( FileQuery(), page ) );
            ASSERT_TRUE( "files" == page.m_resultKind && 6 == page.m_total && !page.m_totalIsLowerBound && page.m_hits.empty() && 6 == page.m_files.size() );
            ASSERT_TRUE( AllByName == Names( store, FileQuery() ) );
            const CAssetSearchFileHit* shared = FindFile( page, "Sword_D.png" );
            ASSERT_TRUE( GUCEF_NULL != shared );
            if ( GUCEF_NULL != shared )
            {
                ASSERT_TRUE( "as1aaa" == shared->m_assetId && "Sword" == shared->m_assetName && "model" == shared->m_kind && "weapons/swords" == shared->m_categoryId );
                ASSERT_TRUE( "pk-open" == shared->m_packId && "Open Armoury" == shared->m_packTitle && "Forge" == shared->m_seller && "cc0" == shared->m_licenceClass && "disk" == shared->m_sourceId );
                ASSERT_TRUE( "Textures/Sword_D.png" == shared->m_path && 50 == shared->m_sizeBytes && DigestTexture == shared->m_digest && "texture" == shared->m_role );
                ASSERT_TRUE( "main" == shared->m_locationId && "astest/fsearch/main/packs/pk-open/Textures/Sword_D.png" == shared->m_vfsPath && shared->m_available );
            }
            const CAssetSearchFileHit* lost = FindFile( page, "lost.wav" );
            ASSERT_TRUE( GUCEF_NULL != lost && !lost->m_available );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END;

    GUCEF_TESTFW_TESTCASE( "File search: name patterns follow the rules of CVFS::FilterValidation, on the name or on the path" )
        try
        {
            CAssetSearchQuery query = FileQuery();
            query.m_filePatterns.insert( "Sword" );
            ASSERT_TRUE( "Sword.fbx,Sword_D.png,Sword_N.tga" == Names( store, query ) );
            query.m_filePatterns.clear();
            query.m_filePatterns.insert( "*.png" );
            query.m_filePatterns.insert( "*.tga" );
            ASSERT_TRUE( "Sword_D.png,Sword_N.tga" == Names( store, query ) );
            query.m_filePatterns.clear();
            query.m_filePatterns.insert( "word*_N" );          // the parts in order, anchored nowhere
            ASSERT_TRUE( "Sword_N.tga" == Names( store, query ) );
            query.m_filePatterns.clear();
            query.m_filePatterns.insert( "_N*word" );
            ASSERT_TRUE( Names( store, query ).IsNULLOrEmpty() );
            query.m_filePatterns.clear();
            query.m_filePatterns.insert( "sword" );            // case counts
            ASSERT_TRUE( Names( store, query ).IsNULLOrEmpty() );
            query.m_filePatterns.clear();
            query.m_filePatterns.insert( "Textures" );
            ASSERT_TRUE( Names( store, query ).IsNULLOrEmpty() );
            query.m_filePatternsOnPath = true;
            ASSERT_TRUE( "Sword_D.png,Sword_N.tga" == Names( store, query ) );
            query.m_filePatterns.clear();
            query.m_filePatterns.insert( "*" );
            ASSERT_TRUE( AllByName == Names( store, query ) );
            query.m_filePatterns.clear();
            query.m_filePatterns.insert( CString( "\xc3\x28\x80" ) );     // no text: matches nothing, harms nothing
            ASSERT_TRUE( Names( store, query ).IsNULLOrEmpty() );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END;

    GUCEF_TESTFW_TESTCASE( "File search: extension, size, role and digest, each alone" )
        try
        {
            CAssetSearchQuery query = FileQuery();
            query.m_fileExtensions.insert( "wav" );
            ASSERT_TRUE( "Hit.WAV,lost.wav" == Names( store, query ) );
            query.m_fileExtensions.clear();
            query.m_fileExtensions.insert( ".PNG" );
            ASSERT_TRUE( "Sword_D.png" == Names( store, query ) );

            query = FileQuery();
            query.m_minFileBytes = 60;
            ASSERT_TRUE( "Axe.fbx,Sword.fbx,Sword_N.tga" == Names( store, query ) );
            query = FileQuery();
            query.m_maxFileBytes = 50;
            ASSERT_TRUE( "Hit.WAV,Sword_D.png,lost.wav" == Names( store, query ) );
            query.m_minFileBytes = 10;
            ASSERT_TRUE( "Hit.WAV,Sword_D.png" == Names( store, query ) );
            query.m_minFileBytes = 51;                         // least above most: nothing
            ASSERT_TRUE( Names( store, query ).IsNULLOrEmpty() );

            query = FileQuery();
            query.m_fileRoles.insert( "main" );
            ASSERT_TRUE( "Axe.fbx,Hit.WAV,Sword.fbx,Sword_D.png" == Names( store, query ) );
            query.m_fileRoles.clear();
            query.m_fileRoles.insert( "sidecar" );
            query.m_fileRoles.insert( "missing" );
            ASSERT_TRUE( "Sword_N.tga,lost.wav" == Names( store, query ) );

            query = FileQuery();
            query.m_fileDigests.insert( CString( DigestTexture ).Uppercase() );
            ASSERT_TRUE( "Sword_D.png" == Names( store, query ) );
            query.m_fileDigests.insert( DigestSword );
            ASSERT_TRUE( "Sword.fbx,Sword_D.png" == Names( store, query ) );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END;

    GUCEF_TESTFW_TESTCASE( "File search: the filters on assets and packs apply to the asset and the pack of a file, with the file filters" )
        try
        {
            CAssetSearchQuery query = FileQuery();
            query.m_kinds.insert( "model" );
            ASSERT_TRUE( "Axe.fbx,Sword.fbx,Sword_D.png" == Names( store, query ) );
            query.m_fileExtensions.insert( "fbx" );
            ASSERT_TRUE( "Axe.fbx,Sword.fbx" == Names( store, query ) );

            query = FileQuery();
            query.m_kinds.insert( "texture" );
            CAssetSearchResultPage page;
            ASSERT_TRUE( ASSETSTORE_STATUS_OK == store.Search( query, page ) && 2 == page.m_total );
            const CAssetSearchFileHit* shared = FindFile( page, "Sword_D.png" );
            ASSERT_TRUE( GUCEF_NULL != shared && "as2bbb" == shared->m_assetId && "main" == shared->m_role );

            query = FileQuery();
            query.m_categories.insert( "weapons" );
            ASSERT_TRUE( "Axe.fbx,Sword.fbx,Sword_D.png" == Names( store, query ) );
            query = FileQuery();
            query.m_minAssetBytes = 200;
            ASSERT_TRUE( "Axe.fbx,Sword.fbx,Sword_D.png" == Names( store, query ) );
            query = FileQuery();
            query.m_sellers.insert( "Anvil" );
            ASSERT_TRUE( "Axe.fbx" == Names( store, query ) );
            query = FileQuery();
            query.m_licenceClasses.insert( "cc-by" );
            ASSERT_TRUE( "Axe.fbx" == Names( store, query ) );
            query = FileQuery();
            query.m_packIds.insert( "pk-restricted" );
            ASSERT_TRUE( "Axe.fbx" == Names( store, query ) );
            query.m_packIds.clear();
            query.m_packIds.insert( "pk-none" );
            ASSERT_TRUE( Names( store, query ).IsNULLOrEmpty() );
            query = FileQuery();
            query.m_unclassified = true;
            ASSERT_TRUE( "Hit.WAV,lost.wav" == Names( store, query ) );
            query = FileQuery();
            query.m_packStates.insert( "staged" );
            ASSERT_TRUE( "Staged.fbx" == Names( store, query ) );

            query = FileQuery();
            query.m_text = "sword";
            query.m_sort = "relevance";
            ASSERT_TRUE( "Sword_D.png,Sword_N.tga,Sword.fbx" == Names( store, query ) );
            ASSERT_TRUE( ASSETSTORE_STATUS_OK == store.Search( query, page ) && 3 == page.m_total );
            shared = FindFile( page, "Sword_D.png" );
            ASSERT_TRUE( GUCEF_NULL != shared && "as2bbb" == shared->m_assetId && 3 == shared->m_score );
            query.m_pageSize = 1;                              // the same asset when the page holds that file only
            ASSERT_TRUE( ASSETSTORE_STATUS_OK == store.Search( query, page ) && 1 == page.m_files.size() && "as2bbb" == page.m_files[ 0 ].m_assetId );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END;

    GUCEF_TESTFW_TESTCASE( "File search: excluded licence restrictions take the files out of the results, the count and the facets" )
        try
        {
            CAssetSearchQuery query = FileQuery();
            CAssetSearchResultPage page;
            ASSERT_TRUE( ASSETSTORE_STATUS_OK == store.Search( query, page ) );
            ASSERT_TRUE( 3 == page.GetFacetCount( "kind", "model" ) && 1 == page.GetFacetCount( "kind", "texture" ) && 2 == page.GetFacetCount( "kind", "audio" ) );
            ASSERT_TRUE( 6 == page.GetFacetCount( "source", "disk" ) && 5 == page.GetFacetCount( "licenceClass", "cc0" ) && 1 == page.GetFacetCount( "licenceClass", "cc-by" ) );
            ASSERT_TRUE( 3 == page.GetFacetCount( "category", "weapons" ) );

            query.m_excludeLicenceRestrictions.insert( "noMachineLearning" );
            ASSERT_TRUE( ASSETSTORE_STATUS_OK == store.Search( query, page ) && 5 == page.m_total );
            ASSERT_TRUE( GUCEF_NULL == FindFile( page, "Axe.fbx" ) && 2 == page.GetFacetCount( "kind", "model" ) && 0 == page.GetFacetCount( "licenceClass", "cc-by" ) );
            query.m_packIds.insert( "pk-restricted" );         // naming the pack changes nothing
            ASSERT_TRUE( ASSETSTORE_STATUS_OK == store.Search( query, page ) && 0 == page.m_total && page.m_files.empty() && page.m_facets.empty() );

            query = FileQuery();
            query.m_requireLicenceRestrictions.insert( "noMachineLearning" );
            ASSERT_TRUE( "Axe.fbx" == Names( store, query ) );
            query = FileQuery();
            query.m_withFacets = false;
            ASSERT_TRUE( ASSETSTORE_STATUS_OK == store.Search( query, page ) && 6 == page.m_total && page.m_facets.empty() );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END;

    GUCEF_TESTFW_TESTCASE( "File search: the four sorts, and pages that put together give the whole in the same order" )
        try
        {
            const char* sorts[] = { "name", "path", "size", "relevance" };
            const char* expected[] = { AllByName,
                                       "Hit.WAV,lost.wav,Axe.fbx,Sword.fbx,Sword_D.png,Sword_N.tga",
                                       "Axe.fbx,Sword.fbx,Sword_N.tga,Sword_D.png,Hit.WAV,lost.wav",
                                       AllByName };
            for ( UInt32 s=0; s<4; ++s )
            {
                CAssetSearchQuery query = FileQuery();
                query.m_sort = sorts[ s ];
                ASSERT_TRUE( expected[ s ] == Names( store, query ) );
                query.m_pageSize = 4;
                CString pages = Names( store, query );
                query.m_pageIndex = 1;
                pages += "," + Names( store, query );
                ASSERT_TRUE( expected[ s ] == pages );
                query.m_pageIndex = 2;
                ASSERT_TRUE( Names( store, query ).IsNULLOrEmpty() );
                query.m_pageSize = 1;
                pages.Clear();
                for ( query.m_pageIndex=0; query.m_pageIndex<6; ++query.m_pageIndex )
                    pages += ( 0 == query.m_pageIndex ? CString::Empty : CString( "," ) ) + Names( store, query );
                ASSERT_TRUE( expected[ s ] == pages );
            }
            CAssetSearchQuery query = FileQuery();
            query.m_pageSize = 100000;
            query.m_pageIndex = -5;
            CAssetSearchResultPage page;
            ASSERT_TRUE( ASSETSTORE_STATUS_OK == store.Search( query, page ) && 1000 == page.m_pageSize && 0 == page.m_pageIndex && 6 == page.m_files.size() );
            query.m_resultKind = "folders";
            ASSERT_TRUE( ASSETSTORE_STATUS_INVALID_ARGUMENT == store.Search( query, page ) && store.GetLastErrorMessage().HasSubstr( "there is no result kind" ) >= 0 );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END;

    GUCEF_TESTFW_TESTCASE( "File scan: a directory, packs and patterns give the rows of every asset" )
        try
        {
            CAssetFileFilter filter;
            filter.m_packIds.insert( "pk-open" );
            filter.m_limitToPacks = true;
            filter.m_directory = "/Textures/";
            {
                CRowRecorder recorder;
                ASSERT_TRUE( ASSETSTORE_STATUS_OK == CAssetFileScan::Run( store.GetCatalogue(), filter, recorder ) );
                ASSERT_TRUE( 3 == recorder.rows.size() );
            }
            filter.m_namePatterns.insert( "_N" );
            {
                CRowRecorder recorder;
                ASSERT_TRUE( ASSETSTORE_STATUS_OK == CAssetFileScan::Run( store.GetCatalogue(), filter, recorder ) );
                ASSERT_TRUE( 1 == recorder.rows.size() && "as2bbb:Textures/Sword_N.tga" == recorder.rows[ 0 ] );
            }
            filter.m_namePatterns.clear();
            filter.m_directory = "Textur";                     // a directory, not the start of a name
            {
                CRowRecorder recorder;
                ASSERT_TRUE( ASSETSTORE_STATUS_OK == CAssetFileScan::Run( store.GetCatalogue(), filter, recorder ) );
                ASSERT_TRUE( recorder.rows.empty() );
            }
            {
                CAssetFileFilter paths;
                paths.m_directory = "Textures/";
                ASSERT_TRUE( paths.MatchesPath( "Textures/Sword.png" ) && !paths.MatchesPath( "TexturesOld/Sword.png" ) && !paths.MatchesPath( "Sword.png" ) );
            }
            filter.m_directory = "Audio";
            filter.m_packIds.clear();
            {
                CRowRecorder recorder;                       // limited to no pack: nothing
                ASSERT_TRUE( ASSETSTORE_STATUS_OK == CAssetFileScan::Run( store.GetCatalogue(), filter, recorder ) );
                ASSERT_TRUE( recorder.rows.empty() );
            }
            filter.m_limitToPacks = false;
            {
                CRowRecorder recorder;
                ASSERT_TRUE( ASSETSTORE_STATUS_OK == CAssetFileScan::Run( store.GetCatalogue(), filter, recorder ) );
                ASSERT_TRUE( 2 == recorder.rows.size() );
            }
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END;

    GUCEF_TESTFW_TESTCASE( "File search: more assets than a query names, with ids of any form: every file once" )
        try
        {
            TRowVector assets;
            TRowVector files;
            CString::StringVector ids;
            const char* odd[] = { "0", "AS-upper", "a", "as", "as1", "as10", "asa", "asf", "asg", "zzzz" };
            for ( UInt32 i=0; i<sizeof( odd ) / sizeof( odd[ 0 ] ); ++i )
                ids.push_back( odd[ i ] );
            const char* digits = "0123456789abcdef";
            for ( UInt32 i=0; i<1200; ++i )
                ids.push_back( "as" + CString( digits[ i % 16 ] ) + ToString( 10000+i ) );
            for ( size_t i=0; i<ids.size(); ++i )
            {
                AddAssetRow( assets, ids[ i ], "pk-open", "prop", "Prop", "props", 1 );
                AddFileRow( files, ids[ i ], "pk-open", "Props/" + ids[ i ] + ".bin", "main", 1 );
            }
            ASSERT_TRUE( ASSETSTORE_STATUS_OK == store.GetCatalogue().Write( "assets", assets ) );
            ASSERT_TRUE( ASSETSTORE_STATUS_OK == store.GetCatalogue().Write( "asset_files", files ) );

            CAssetSearchQuery query = FileQuery();
            query.m_kinds.insert( "prop" );
            query.m_sort = "path";
            query.m_pageSize = 5;
            CAssetSearchResultPage page;
            ASSERT_TRUE( ASSETSTORE_STATUS_OK == store.Search( query, page ) );
            ASSERT_TRUE( ids.size() == page.m_total && ids.size() == page.GetFacetCount( "kind", "prop" ) );
            ASSERT_TRUE( 5 == page.m_files.size() && "Props/0.bin" == page.m_files[ 0 ].m_path );
            query = FileQuery();
            ASSERT_TRUE( ASSETSTORE_STATUS_OK == store.Search( query, page ) && ids.size() + 6 == page.m_total );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END;

    store.Close();

    GUCEF_TESTFW_TESTCASE( "Licence gate: a licence that cannot be read keeps the content from a caller that needs a look" )
        try
        {
            CFakeAssetStoreService fake;
            CAssetFileServingGate gate( &fake );
            CAssetFileServingGate::SCaller learner;
            learner.deviceId = "d-learner";
            learner.learning = true;
            CString reason;
            fake.SetAnswer( CAssetServiceOperations::GetLicence, ASSETSTORE_STATUS_DATABASE_ERROR );
            ASSERT_TRUE( CAssetFileServingGate::ALLOWED != gate.CheckPack( learner, "pk", reason ) && !reason.IsNULLOrEmpty() );
            fake.SetAnswer( CAssetServiceOperations::GetAsset, ASSETSTORE_STATUS_DATABASE_ERROR );
            fake.SetAnswer( CAssetServiceOperations::GetLicence, ASSETSTORE_STATUS_NOT_FOUND );
            ASSERT_TRUE( CAssetFileServingGate::ALLOWED != gate.CheckThumbnailId( learner, "as1", reason ) );
            ASSERT_TRUE( CAssetFileServingGate::ALLOWED == gate.CheckPack( learner, "pk", reason ) );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END;

    GUCEF_TESTFW_TESTCASE( "File search: the tool store_search gives no cursor to a page past the window of a file search" )
        try
        {
            CFakeAssetStoreService* fake = new CFakeAssetStoreService();
            TAssetStoreServicePtr service( ( CTSharedPtr< CIAssetStoreService, MT::CMutex >( fake ) ) );
            CAssetSearchResultPage answer;
            answer.m_resultKind = "files";
            answer.m_total = 200000;
            answer.m_pageSize = 50;
            answer.m_files.resize( 1 );
            answer.m_files[ 0 ].m_path = "Meshes/Sword.fbx";
            fake->SetAnswer( CAssetServiceOperations::Search, ASSETSTORE_STATUS_OK, &answer );
            fake->SetOpen( true );

            CAssetToolSetSettings settings;
            settings.name = "tfilewindow";
            CToolsFixture fixture( service, settings );
            ASSERT_TRUE( fixture.ok );
            fixture.EnableAll();
            CDataNode response;
            ASSERT_TRUE( fixture.Call( "store_search", "{\"resultKind\":\"files\",\"limit\":50,\"cursor\":\"p1998\"}", response ) && !CToolsFixture::IsToolError( response ) );
            ASSERT_TRUE( "p1999" == CToolsFixture::StructuredAttr( response, "nextCursor" ) );
            ASSERT_TRUE( fixture.Call( "store_search", "{\"resultKind\":\"files\",\"limit\":50,\"cursor\":\"p1999\"}", response ) && !CToolsFixture::IsToolError( response ) );
            ASSERT_TRUE( 1 == CToolsFixture::CountItems( response ) && CToolsFixture::StructuredAttr( response, "nextCursor" ).IsNULLOrEmpty() );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END;

    GUCEF_TESTFW_TESTCASE( "File search: the tool store_search gives files with their pages and refuses what the search refuses" )
        try
        {
            CString error;
            TAssetStoreServicePtr service = CAssetStoreGlobal::Instance()->CreateService( config, error );
            ASSERT_TRUE( !service.IsNULL() && ASSETSTORE_STATUS_OK == service->Open() );
            if ( !service.IsNULL() )
            {
                CAssetServiceResult saved;
                CAssetSavedSearch search;
                search.m_searchId = "bad";
                search.m_name = "Bad";
                search.m_query.m_resultKind = "folders";
                ASSERT_TRUE( ASSETSTORE_STATUS_INVALID_ARGUMENT == service->SaveSearch( "save-bad", search, saved ) && saved.message.HasSubstr( "there is no result kind" ) >= 0 );

                CAssetToolSetSettings settings;
                settings.name = "tfilesearch";
                CToolsFixture fixture( service, settings );
                ASSERT_TRUE( fixture.ok );
                fixture.EnableAll();
                CDataNode response;
                ASSERT_TRUE( fixture.Call( "store_search", "{\"resultKind\":\"files\",\"filePatterns\":[\"Sword\"],\"sort\":\"name\",\"limit\":2}", response ) && !CToolsFixture::IsToolError( response ) );
                ASSERT_TRUE( 2 == CToolsFixture::CountItems( response ) && "3" == CToolsFixture::StructuredAttr( response, "total" ) );
                const CDataNode* items = CToolsFixture::Structured( response )->FindChild( "items" );
                ASSERT_TRUE( GUCEF_NULL != items && "Meshes/Sword.fbx" == CToolsFixture::Attr( items->GetChildAtIndex( 0 ), "path" ) &&
                             "pk-open" == CToolsFixture::Attr( items->GetChildAtIndex( 0 ), "storePackId" ) && DigestSword == CToolsFixture::Attr( items->GetChildAtIndex( 0 ), "digest" ) );
                const CString cursor = CToolsFixture::StructuredAttr( response, "nextCursor" );
                ASSERT_TRUE( !cursor.IsNULLOrEmpty() );
                ASSERT_TRUE( fixture.Call( "store_search", "{\"resultKind\":\"files\",\"filePatterns\":[\"Sword\"],\"sort\":\"name\",\"limit\":2,\"cursor\":\"" + cursor + "\"}", response ) );
                ASSERT_TRUE( 1 == CToolsFixture::CountItems( response ) );
                ASSERT_TRUE( fixture.Call( "store_search", "{\"resultKind\":\"files\",\"filePatterns\":[\"Textures\"],\"filePatternsOn\":\"path\",\"fileExtensions\":[\"tga\"],\"fileBytes\":{\"min\":60,\"max\":60},\"fileRoles\":[\"sidecar\"]}", response ) );
                ASSERT_TRUE( 1 == CToolsFixture::CountItems( response ) );
                ASSERT_TRUE( fixture.Call( "store_search", "{\"resultKind\":\"files\",\"fileDigests\":[\"" + CString( DigestSword ) + "\"]}", response ) && 1 == CToolsFixture::CountItems( response ) );
                ASSERT_TRUE( fixture.Call( "store_search", "{\"filePatterns\":[\"Sword\"]}", response ) && CToolsFixture::IsToolError( response ) );
                ASSERT_TRUE( "invalid-arguments" == CToolsFixture::ErrorCode( response ) );
                service->Close();
            }
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END;
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

void
PerformFileSearchTests( void )
{
    GUCEF_TESTFW_SUITE_SCOPE( "AssetStoreFileSearch" );

    RunQueryAndCollectorTests();
    RunStoreTests( MakeConfig( "fsearch" ) );
    UnmountConfig( "fsearch" );
}

/*-------------------------------------------------------------------------*/

void
PerformFileSearchPostgreSqlTests( void )
{
    GUCEF_TESTFW_SUITE_SCOPE( "AssetStoreFileSearchPostgreSql" );

    CString connectionString;
    if ( !GetPostgreSqlConnectionString( connectionString ) )
    {
        GUCEF_LOG( LOGLEVEL_IMPORTANT, "AssetStoreFileSearchPostgreSql: GUCEF_TEST_POSTGRESQL is not set, the PostgreSQL tests are skipped" );
        GUCEF_TESTFW_TESTCASE( "PostgreSQL: the search for files against a PostgreSQL test database" )
            GUCEF_TESTFW_SKIP( "GUCEF_TEST_POSTGRESQL is not set" );
        GUCEF_TESTFW_TESTCASE_END;
        return;
    }

    CAssetStoreServiceConfig config = MakeConfig( "fsearchpg" );
    config.primaryStore.database.backendName = "postgresql";
    CValueList parsed;
    CString error;
    if ( DBPLUGIN::POSTGRESQL::CPostgreSqlSettings::ParseConnectionString( connectionString, parsed, error ) )
        config.primaryStore.database.database = parsed.GetValueAlways( CString( "dbname" ) ).AsString();
    const CString schema = MakeTestSchemaName();
    config.primaryStore.database.backendOptions.Clear();
    config.primaryStore.database.backendOptions.SetAllowMultipleValues( false );
    config.primaryStore.database.backendOptions.Set( "connectionString", CVariant( connectionString ) );
    config.primaryStore.database.backendOptions.Set( "schema", CVariant( schema ) );
    config.primaryStore.database.backendOptions.Set( "createSchema", CVariant( "true" ) );
    RunStoreTests( config );

    // the schema of this run goes
    GUCEF_TESTFW_TESTCASE( "PostgreSQL: the schema of the file search is dropped" )
        try
        {
            COMCORE::CIDatabaseClientPtr client = COMCORE::CComCoreGlobal::Instance()->GetDatabaseClientFactory().Create( "postgresql" );
            ASSERT_TRUE( !client.IsNULL() && client->Open( config.primaryStore.database ) );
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
    UnmountConfig( "fsearchpg" );
}

/*-------------------------------------------------------------------------*/

void
PerformFileSearchRemoteTests( void )
{
    GUCEF_TESTFW_SUITE_SCOPE( "AssetStoreFileSearchRemote" );

    const CAssetStoreServiceConfig config = MakeConfig( "fsearchremote" );
    bool written = false;
    {
        CPrimaryAssetStore store;
        store.SetSettings( config.primaryStore );
        written = ASSETSTORE_STATUS_OK == store.Open() && WriteCatalogue( store.GetCatalogue() );
        store.Close();
    }
    {
        CRemoteAssetStoreWorld world( "fsearch" );
        CString error;
        world.bindingSettings.roles.insert( "mcp" );
        const bool started = written && world.StartServer( config, error );
        TAssetStoreServicePtr owner;
        TAssetStoreServicePtr learner;
        TAssetStoreServicePtr machine;
        if ( started )
        {
            CString::StringSet roles;
            roles.insert( "mlexport" );
            owner = world.MakeClient( "fs-owner", error );
            learner = world.MakeClient( "fs-learner", error, &roles );
            roles.clear();
            roles.insert( "mcp" );
            machine = world.MakeClient( "fs-machine", error, &roles, false );
        }
        const bool connected = !owner.IsNULL() && !learner.IsNULL() && !machine.IsNULL() &&
                               ASSETSTORE_STATUS_OK == owner->Open() && ASSETSTORE_STATUS_OK == learner->Open() && ASSETSTORE_STATUS_OK == machine->Open();

        GUCEF_TESTFW_LONG_TESTCASE( "Remote file search: each role sees the files of the packs it may see, in results, counts and facets, also through a saved search" )
            try
            {
                ASSERT_TRUE( connected );
                if ( connected )
                {
                    CAssetSearchResultPage page;
                    ASSERT_TRUE( ASSETSTORE_STATUS_OK == owner->Search( FileQuery(), page ) && 6 == page.m_total && 6 == page.m_files.size() );
                    ASSERT_TRUE( ASSETSTORE_STATUS_OK == machine->Search( FileQuery(), page ) && 6 == page.m_total );   // as the search for assets
                    ASSERT_TRUE( ASSETSTORE_STATUS_OK == learner->Search( FileQuery(), page ) && 5 == page.m_total && 5 == page.m_files.size() );
                    ASSERT_TRUE( GUCEF_NULL == FindFile( page, "Axe.fbx" ) && 0 == page.GetFacetCount( "licenceClass", "cc-by" ) );

                    CAssetServiceResult saved;
                    CAssetSavedSearch search;
                    search.m_searchId = "fbx-files";
                    search.m_name = "FBX files";
                    search.m_query = FileQuery();
                    search.m_query.m_fileExtensions.insert( "fbx" );
                    ASSERT_TRUE( ASSETSTORE_STATUS_OK == owner->SaveSearch( "fs-save-1", search, saved ) );
                    ASSERT_TRUE( ASSETSTORE_STATUS_OK == owner->RunSavedSearch( "fbx-files", 0, page ) && 2 == page.m_total && 2 == page.m_files.size() );
                    ASSERT_TRUE( ASSETSTORE_STATUS_OK == learner->RunSavedSearch( "fbx-files", 0, page ) && 1 == page.m_total && GUCEF_NULL != FindFile( page, "Sword.fbx" ) );
                    search.m_searchId = "all-assets";
                    search.m_name = "All assets";
                    search.m_query = CAssetSearchQuery();
                    ASSERT_TRUE( ASSETSTORE_STATUS_OK == owner->SaveSearch( "fs-save-2", search, saved ) );
                    ASSERT_TRUE( ASSETSTORE_STATUS_OK == owner->RunSavedSearch( "all-assets", 0, page ) && 4 == page.m_total );
                    ASSERT_TRUE( ASSETSTORE_STATUS_OK == learner->RunSavedSearch( "all-assets", 0, page ) && 3 == page.m_total );
                    ASSERT_TRUE( ASSETSTORE_STATUS_NOT_FOUND == learner->RunSavedSearch( "no-such-search", 0, page ) );

                    // every read that names a pack or an asset of the restricted pack, and every list that could hold one
                    CAssetPackRecord pack;
                    ASSERT_TRUE( ASSETSTORE_STATUS_OK == owner->GetPack( "pk-restricted", pack ) && ASSETSTORE_STATUS_OK == learner->GetPack( "pk-open", pack ) );
                    pack = CAssetPackRecord();
                    ASSERT_TRUE( ASSETSTORE_STATUS_NOT_FOUND == learner->GetPack( "pk-restricted", pack ) && pack.m_title.IsNULLOrEmpty() );
                    CAssetRecordPage records;
                    ASSERT_TRUE( ASSETSTORE_STATUS_OK == owner->GetAssets( "pk-restricted", CString::Empty, 0, records ) && 1 == records.entries.size() );
                    ASSERT_TRUE( ASSETSTORE_STATUS_NOT_FOUND == learner->GetAssets( "pk-restricted", CString::Empty, 0, records ) && records.entries.empty() );
                    CAssetRecord asset;
                    ASSERT_TRUE( ASSETSTORE_STATUS_OK == learner->GetAsset( "as1aaa", asset ) && "Sword" == asset.m_name );
                    asset = CAssetRecord();
                    ASSERT_TRUE( ASSETSTORE_STATUS_NOT_FOUND == learner->GetAsset( "asabbb", asset ) && asset.m_name.IsNULLOrEmpty() );
                    CAssetRelationPage relations;
                    ASSERT_TRUE( ASSETSTORE_STATUS_OK == owner->GetRelations( "as1aaa", CString::Empty, 0, relations ) && 1 == relations.entries.size() );
                    ASSERT_TRUE( ASSETSTORE_STATUS_OK == learner->GetRelations( "as1aaa", CString::Empty, 0, relations ) && relations.entries.empty() && 0 == relations.total );
                    ASSERT_TRUE( ASSETSTORE_STATUS_NOT_FOUND == learner->GetRelations( "asabbb", CString::Empty, 0, relations ) );
                    CAssetFileSet fileSet;
                    ASSERT_TRUE( ASSETSTORE_STATUS_OK == owner->GetAssetFileSet( "as1aaa", fileSet ) && HasFile( fileSet, "Axe.fbx" ) );
                    ASSERT_TRUE( ASSETSTORE_STATUS_OK == learner->GetAssetFileSet( "as1aaa", fileSet ) && !HasFile( fileSet, "Axe.fbx" ) && HasFile( fileSet, "Sword.fbx" ) );
                    ASSERT_TRUE( ASSETSTORE_STATUS_NOT_FOUND == learner->GetAssetFileSet( "asabbb", fileSet ) && fileSet.files.empty() );
                    CAssetLicence licence;
                    ASSERT_TRUE( ASSETSTORE_STATUS_OK == owner->GetLicence( "pk-restricted", licence ) );
                    ASSERT_TRUE( ASSETSTORE_STATUS_NOT_FOUND == learner->GetLicence( "pk-restricted", licence ) );
                    const CString axePath = "astest/fsearchremote/main/original/forge/restricted/Meshes/Axe.fbx";
                    ASSERT_TRUE( ASSETSTORE_STATUS_OK == owner->FindPackOfPath( axePath, pack ) && "pk-restricted" == pack.m_packId );
                    pack = CAssetPackRecord();
                    ASSERT_TRUE( ASSETSTORE_STATUS_NOT_FOUND == learner->FindPackOfPath( axePath, pack ) && pack.m_title.IsNULLOrEmpty() );
                    CAssetServiceStringList words;
                    ASSERT_TRUE( ASSETSTORE_STATUS_OK == owner->Suggest( "a", 10, words ) && 1 == words.values.size() );
                    ASSERT_TRUE( ASSETSTORE_STATUS_OK == learner->Suggest( "a", 10, words ) && words.values.empty() );
                    CAssetIngestHistoryPage history;
                    ASSERT_TRUE( ASSETSTORE_STATUS_OK == owner->GetIngestHistory( CString::Empty, CString::Empty, 0, history ) && 3 == history.entries.size() );
                    ASSERT_TRUE( ASSETSTORE_STATUS_OK == learner->GetIngestHistory( CString::Empty, CString::Empty, 0, history ) && 1 == history.entries.size() && "pk-open" == history.entries[ 0 ].packId && 0 == history.total );
                    ASSERT_TRUE( ASSETSTORE_STATUS_NOT_FOUND == learner->GetIngestHistory( "pk-restricted", CString::Empty, 0, history ) && history.entries.empty() );
                    CAssetServiceDocument document;
                    ASSERT_TRUE( ASSETSTORE_STATUS_OK == owner->GetAssetRevisions( "asabbb", 0, 0, document ) );
                    ASSERT_TRUE( ASSETSTORE_STATUS_NOT_FOUND == learner->GetAssetRevisions( "asabbb", 0, 0, document ) && GUCEF_NULL == document.document.FindChild( "revisions" ) );
                    ASSERT_TRUE( ASSETSTORE_STATUS_OK == owner->GetRevisionSet( "set-mixed", document ) );
                    ASSERT_TRUE( ASSETSTORE_STATUS_NOT_FOUND == learner->GetRevisionSet( "set-mixed", document ) && GUCEF_NULL == document.document.FindChild( "revisions" ) );
                    ASSERT_TRUE( ASSETSTORE_STATUS_OK == learner->GetRevisionSet( "set-open", document ) && GUCEF_NULL != document.document.FindChild( "revisions" ) );
                    CAssetSearchQuery packs;
                    packs.m_resultKind = "packs";
                    ASSERT_TRUE( ASSETSTORE_STATUS_OK == learner->Search( packs, page ) && 1 == page.m_total && 1 == page.m_hits.size() && "pk-open" == page.m_hits[ 0 ].m_packId );
                    ASSERT_TRUE( 0 == page.GetFacetCount( "licenceClass", "cc-by" ) );

                    CAssetSearchQuery unknown;
                    unknown.m_resultKind = "folders";
                    CFutureResult future = owner->SearchAsync( unknown );
                    ASSERT_TRUE( WaitForFuture( future, 10000 ) && ASSETSTORE_STATUS_INVALID_ARGUMENT == CIAssetStoreService::GetStatusOfFuture( future ) );
                    CTaskPtr task = future.GetResult( 0 );
                    ASSERT_TRUE( !task.IsNULL() );
                    CAssetServiceInfo info;
                    ASSERT_TRUE( ASSETSTORE_STATUS_OK == owner->GetServiceInfo( info ) && info.HasCapability( "search.files" ) );
                }
            }
            catch ( ... )
            {
                ERRORHERE;
            }
        GUCEF_TESTFW_TESTCASE_END;

        GUCEF_TESTFW_LONG_TESTCASE( "Remote file search: a service that does not know files answers with assets: the client says so and gives nothing" )
            try
            {
                ASSERT_TRUE( connected );
                if ( connected )
                {
                    // the server side replaced by a service whose search answers like one without files: assets, no result kind
                    world.StopHost();
                    CFakeAssetStoreService* fake = GUCEF_NEW CFakeAssetStoreService();
                    CAssetSearchResultPage assetsOnly;
                    assetsOnly.m_total = 1;
                    CAssetSearchHit hit;
                    hit.m_assetId = "as1aaa";
                    assetsOnly.m_hits.push_back( hit );
                    fake->SetAnswer( CAssetServiceOperations::Search, ASSETSTORE_STATUS_OK, &assetsOnly );
                    world.serverService = TAssetStoreServicePtr( CTSharedPtr< CIAssetStoreService, MT::CMutex >( fake ) );
                    CString restartError;
                    ASSERT_TRUE( world.StartHost( restartError ) );

                    CAssetSearchResultPage page;
                    TAssetStoreStatus status = ASSETSTORE_STATUS_UNAVAILABLE;
                    for ( UInt32 waited=0; waited<10000 && ASSETSTORE_STATUS_UNAVAILABLE == status; waited+=100 )
                    {
                        PumpFor( 100 );
                        status = owner->Search( CAssetSearchQuery(), page );
                    }
                    ASSERT_TRUE( ASSETSTORE_STATUS_OK == status && 1 == page.m_total );     // assets are asked and given as ever
                    ASSERT_TRUE( ASSETSTORE_STATUS_UNSUPPORTED == owner->Search( FileQuery(), page ) );
                    ASSERT_TRUE( 0 == page.m_total && page.m_hits.empty() && page.m_files.empty() );
                }
            }
            catch ( ... )
            {
                ERRORHERE;
            }
        GUCEF_TESTFW_TESTCASE_END;

        GUCEF_TESTFW_LONG_TESTCASE( "Remote file search: a service that does not know files gets no saved search for files, neither to keep nor to run" )
            try
            {
                ASSERT_TRUE( connected );
                if ( connected )
                {
                    CFakeAssetStoreService* fake = GUCEF_NEW CFakeAssetStoreService();
                    CAssetSavedSearchPage searches;
                    searches.entries.resize( 2 );
                    searches.entries[ 0 ].m_searchId = "files";
                    searches.entries[ 0 ].m_query.m_resultKind = "files";
                    searches.entries[ 1 ].m_searchId = "assets";
                    fake->SetAnswer( CAssetServiceOperations::GetSavedSearches, ASSETSTORE_STATUS_OK, &searches );
                    CAssetSearchResultPage run;
                    run.m_total = 1;
                    fake->SetAnswer( CAssetServiceOperations::RunSavedSearch, ASSETSTORE_STATUS_OK, &run );
                    ASSERT_TRUE( ServeFake( world, fake, owner, false ) );

                    CAssetSavedSearch search;
                    search.m_searchId = "files";
                    search.m_name = "Files";
                    search.m_query = FileQuery();
                    CAssetServiceResult saved;
                    ASSERT_TRUE( ASSETSTORE_STATUS_UNSUPPORTED == owner->SaveSearch( "fs-old-1", search, saved ) );
                    ASSERT_TRUE( 0 == fake->CountCalls( CAssetServiceOperations::SaveSearch ) );
                    search.m_query = CAssetSearchQuery();
                    owner->SaveSearch( "fs-old-2", search, saved );
                    ASSERT_TRUE( 1 == fake->CountCalls( CAssetServiceOperations::SaveSearch ) );

                    CAssetSearchResultPage page;
                    ASSERT_TRUE( ASSETSTORE_STATUS_UNSUPPORTED == owner->RunSavedSearch( "files", 0, page ) && 0 == page.m_total );
                    ASSERT_TRUE( 0 == fake->CountCalls( CAssetServiceOperations::RunSavedSearch ) );
                    ASSERT_TRUE( ASSETSTORE_STATUS_OK == owner->RunSavedSearch( "assets", 0, page ) && 1 == page.m_total );
                    ASSERT_TRUE( 1 == fake->CountCalls( CAssetServiceOperations::RunSavedSearch ) );

                    // a lookup that fails ends the call, and so does a list that does not end
                    fake->SetAnswer( CAssetServiceOperations::GetSavedSearches, ASSETSTORE_STATUS_DATABASE_ERROR );
                    ASSERT_TRUE( ASSETSTORE_STATUS_DATABASE_ERROR == owner->RunSavedSearch( "assets", 0, page ) );
                    CAssetSavedSearchPage endless;
                    endless.nextPageToken = "again";
                    fake->SetAnswer( CAssetServiceOperations::GetSavedSearches, ASSETSTORE_STATUS_OK, &endless );
                    ASSERT_TRUE( ASSETSTORE_STATUS_FAILED == owner->RunSavedSearch( "assets", 0, page ) );
                    ASSERT_TRUE( 1 == fake->CountCalls( CAssetServiceOperations::RunSavedSearch ) );
                }
            }
            catch ( ... )
            {
                ERRORHERE;
            }
        GUCEF_TESTFW_TESTCASE_END;

        GUCEF_TESTFW_LONG_TESTCASE( "Remote file search: for a learning role a saved search that cannot be looked up is not run" )
            try
            {
                ASSERT_TRUE( connected );
                if ( connected )
                {
                    CFakeAssetStoreService* fake = GUCEF_NEW CFakeAssetStoreService();
                    CAssetSearchResultPage everything;
                    everything.m_total = 1;
                    everything.m_hits.resize( 1 );
                    everything.m_hits[ 0 ].m_assetId = "asabbb";
                    fake->SetAnswer( CAssetServiceOperations::RunSavedSearch, ASSETSTORE_STATUS_OK, &everything );
                    fake->SetAnswer( CAssetServiceOperations::Search, ASSETSTORE_STATUS_OK, &everything );
                    fake->SetAnswer( CAssetServiceOperations::GetSavedSearches, ASSETSTORE_STATUS_DATABASE_ERROR );
                    ASSERT_TRUE( ServeFake( world, fake, learner, true ) );

                    CAssetSearchResultPage page;
                    ASSERT_TRUE( ASSETSTORE_STATUS_DATABASE_ERROR == learner->RunSavedSearch( "later", 0, page ) && page.m_hits.empty() );

                    // not there when it is looked up, there when it would be run
                    CAssetSavedSearchPage none;
                    fake->SetAnswer( CAssetServiceOperations::GetSavedSearches, ASSETSTORE_STATUS_OK, &none );
                    ASSERT_TRUE( ASSETSTORE_STATUS_NOT_FOUND == learner->RunSavedSearch( "later", 0, page ) && page.m_hits.empty() );

                    none.nextPageToken = "again";
                    fake->SetAnswer( CAssetServiceOperations::GetSavedSearches, ASSETSTORE_STATUS_OK, &none );
                    fake->ClearCalls();
                    ASSERT_TRUE( ASSETSTORE_STATUS_FAILED == learner->RunSavedSearch( "later", 0, page ) && page.m_hits.empty() );
                    ASSERT_TRUE( 2 == fake->CountCalls( CAssetServiceOperations::GetSavedSearches ) );
                    ASSERT_TRUE( 0 == fake->CountCalls( CAssetServiceOperations::RunSavedSearch ) && 0 == fake->CountCalls( CAssetServiceOperations::Search ) );
                }
            }
            catch ( ... )
            {
                ERRORHERE;
            }
        GUCEF_TESTFW_TESTCASE_END;

        if ( !owner.IsNULL() )
            owner->Close();
        if ( !learner.IsNULL() )
            learner->Close();
        if ( !machine.IsNULL() )
            machine->Close();
        PumpFor( 200 );
        world.StopServer();
    }
    UnmountConfig( "fsearchremote" );
}
