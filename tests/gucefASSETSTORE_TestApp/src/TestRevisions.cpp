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

#ifndef GUCEF_ASSETSTORE_CASSETSTOREGLOBAL_H
#include "gucefASSETSTORE_CAssetStoreGlobal.h"
#define GUCEF_ASSETSTORE_CASSETSTOREGLOBAL_H
#endif /* GUCEF_ASSETSTORE_CASSETSTOREGLOBAL_H ? */

#ifndef GUCEF_ASSETSTORE_CASSETCONTENTANALYZERREGISTRY_H
#include "gucefASSETSTORE_CAssetContentAnalyzerRegistry.h"
#define GUCEF_ASSETSTORE_CASSETCONTENTANALYZERREGISTRY_H
#endif /* GUCEF_ASSETSTORE_CASSETCONTENTANALYZERREGISTRY_H ? */

#ifndef GUCEF_ASSETSTORE_CPRIMARYASSETSTORE_H
#include "gucefASSETSTORE_CPrimaryAssetStore.h"
#define GUCEF_ASSETSTORE_CPRIMARYASSETSTORE_H
#endif /* GUCEF_ASSETSTORE_CPRIMARYASSETSTORE_H ? */

#ifndef GUCEF_ASSETSTORE_CASSETSTOREJSON_H
#include "gucefASSETSTORE_CAssetStoreJson.h"
#define GUCEF_ASSETSTORE_CASSETSTOREJSON_H
#endif /* GUCEF_ASSETSTORE_CASSETSTOREJSON_H ? */

#ifndef GUCEF_ASSETSTORE_CASSETREVISIONRECORDS_H
#include "gucefASSETSTORE_CAssetRevisionRecords.h"
#define GUCEF_ASSETSTORE_CASSETREVISIONRECORDS_H
#endif /* GUCEF_ASSETSTORE_CASSETREVISIONRECORDS_H ? */

#ifndef GUCEF_ASSETSTORE_CASSETREVISIONWRITER_H
#include "gucefASSETSTORE_CAssetRevisionWriter.h"
#define GUCEF_ASSETSTORE_CASSETREVISIONWRITER_H
#endif /* GUCEF_ASSETSTORE_CASSETREVISIONWRITER_H ? */

#ifndef GUCEF_ASSETSTORE_CASSETREVISIONRECOVERY_H
#include "gucefASSETSTORE_CAssetRevisionRecovery.h"
#define GUCEF_ASSETSTORE_CASSETREVISIONRECOVERY_H
#endif /* GUCEF_ASSETSTORE_CASSETREVISIONRECOVERY_H ? */

#ifndef GUCEF_ASSETSTORE_CASSETREVISIONMATERIALIZER_H
#include "gucefASSETSTORE_CAssetRevisionMaterializer.h"
#define GUCEF_ASSETSTORE_CASSETREVISIONMATERIALIZER_H
#endif /* GUCEF_ASSETSTORE_CASSETREVISIONMATERIALIZER_H ? */

#ifndef GUCEF_ASSETSTORE_CASSETTARGETOVERLAY_H
#include "gucefASSETSTORE_CAssetTargetOverlay.h"
#define GUCEF_ASSETSTORE_CASSETTARGETOVERLAY_H
#endif /* GUCEF_ASSETSTORE_CASSETTARGETOVERLAY_H ? */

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

#ifndef TESTMODELANALYZER_H
#include "TestModelAnalyzer.h"
#define TESTMODELANALYZER_H
#endif /* TESTMODELANALYZER_H ? */

#include "TestRevisions.h"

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

/** What one run of the suite works with */
struct SRevisionFixture
{
    CString label;
    CString base;                               /**< VFS root of the folders of the run */
    COMCORE::CDatabaseClientSettings database;
    AUTH::ICredentialStore* credentials;

    SRevisionFixture( void ) : label(), base(), database(), credentials( GUCEF_NULL ) {}
};

CPrimaryAssetStoreSettings
MakeSettings( const SRevisionFixture& fixture )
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
    settings.analysisConcurrency = 1;
    if ( GUCEF_NULL != fixture.credentials )
    {
        settings.credentialProvider = "gucefASSETSTORE.test";
        settings.credentialAccount = "catalogue";
    }
    return settings;
}

CDynamicBuffer
BytesOf( const CString& text )
{
    CDynamicBuffer bytes;
    bytes.Append( text.C_String(), text.ByteSize() > 0 ? text.ByteSize() - 1 : 0 );
    return bytes;
}

/** An entry whose content is written to the source folder under its SHA-256 */
CAssetRevisionEntry
MakeEntry( const CString& sourceFolder, const CString& kind, const CString& tier, const CString& targetId, const CString& relativePath, const CString& content )
{
    CAssetRevisionEntry entry;
    entry.kind = kind;
    entry.tier = tier;
    entry.targetId = targetId;
    entry.relativePath = relativePath;
    const CDynamicBuffer bytes = BytesOf( content );
    entry.sha256 = Sha256Of( bytes );
    entry.sizeBytes = bytes.GetDataSize();
    if ( CAssetRevisionEntry::TierTarget == tier )
    {
        entry.cookerId = "assetcookerOGRE";
        entry.cookerVersion = 6;
        entry.overlayState = CAssetRevisionEntry::OverlayApplied;
    }
    if ( !sourceFolder.IsNULLOrEmpty() )
        WriteVfsFile( sourceFolder + "/" + entry.sha256, bytes );
    return entry;
}

CAssetRevisionSet
MakeSet( const CString& packId, Int64 createdMs, const CString& state )
{
    CAssetRevisionSet set;
    set.packId = packId;
    set.createdUtcMs = createdMs;
    set.setId = CAssetRevisionSet::MakeSetId( packId, createdMs );
    set.state = state;
    set.authorKind = CAssetRevisionSet::AuthorOwner;
    set.authorDevice = "device-1";
    set.authorClient = "TestApp";
    set.notes = "test notes";
    return set;
}

CAssetRevision
MakeRevision( const CString& assetId, const CString& assetPath, Int64 revision, Int64 parent )
{
    CAssetRevision result;
    result.assetId = assetId;
    result.assetPath = assetPath;
    result.revision = revision;
    result.parentRevision = parent;
    return result;
}

const CAssetCatalogue::TRow*
FindRow( const CAssetCatalogue::TRowVector& rows, const CString& column, const CString& value )
{
    for ( size_t r=0; r<rows.size(); ++r )
        if ( CAssetCatalogue::GetText( rows[ r ], column ) == value )
            return &rows[ r ];
    return GUCEF_NULL;
}

const CAssetRevision*
FindRevision( const CAssetRevisionRecords::TRevisionVector& revisions, const CString& assetId, Int64 revision )
{
    for ( size_t r=0; r<revisions.size(); ++r )
        if ( revisions[ r ].assetId == assetId && revisions[ r ].revision == revision )
            return &revisions[ r ];
    return GUCEF_NULL;
}

/** The rows of a table that belong to the pack */
CAssetCatalogue::TRowVector
PackRows( CPrimaryAssetStore& store, const CString& table, const CString& packId )
{
    CORE::CDataTableQuery query;
    query.WhereEquals( "pack_id", CVariant( packId ) );
    CAssetCatalogue::TRowVector rows;
    store.GetCatalogue().Select( table, query, rows );
    return rows;
}

/** The state row of an asset, an empty row when there is none */
CAssetCatalogue::TRow
AssetState( CPrimaryAssetStore& store, const CString& assetId )
{
    CORE::CDataTableQuery query;
    query.WhereEquals( "asset_id", CVariant( assetId ) );
    CAssetCatalogue::TRowVector rows;
    store.GetCatalogue().Select( CAssetRevisionRecords::AssetStateTable, query, rows );
    return rows.empty() ? CAssetCatalogue::TRow() : rows[ 0 ];
}

/** Every file below the folder with its SHA-256 */
CString
DescribeTree( const CString& folder )
{
    VFS::CVFS& vfs = VFS::CVfsGlobal::Instance()->GetVfs();
    VFS::CVFS::TStringVector files;
    vfs.GetFileList( files, folder, true, true, CString::Empty, GUCEF_UINT32MAX );
    CString::StringSet lines;
    for ( size_t f=0; f<files.size(); ++f )
    {
        CDynamicBuffer bytes;
        ReadVfsFile( files[ f ], bytes );
        lines.insert( files[ f ] + "=" + Sha256Of( bytes ) );
    }
    CString text;
    for ( CString::StringSet::const_iterator l=lines.begin(); l!=lines.end(); ++l )
        text += (*l) + "\n";
    return text;
}

/** The content of a file as text; empty when it is not there */
CString
ReadText( const CString& path )
{
    CDynamicBuffer bytes;
    if ( !VFS::CVfsGlobal::Instance()->GetVfs().FileExists( path ) || !ReadVfsFile( path, bytes ) || 0 == bytes.GetDataSize() )
        return CString::Empty;
    return CString( static_cast< const char* >( bytes.GetConstBufferPtr() ), bytes.GetDataSize() );
}

/** Stores the set with its revisions and applies it */
bool
PublishSet( CPrimaryAssetStore& store, CAssetRevisionWriter& writer, CAssetRevisionSet& set, CAssetRevisionStore::TRevisionVector& revisions, const CString& uploads, const CString& origin )
{
    CString code, problem;
    if ( ASSETSTORE_STATUS_OK != writer.StoreSet( set, revisions, uploads, false, code, problem ) )
        return false;
    set.state = CAssetRevisionSet::StateApplied;
    MT::CScopeMutex lock( store.GetIndexLock() );
    return ASSETSTORE_STATUS_OK == writer.RecordStored( store.GetCatalogue(), set, problem ) &&
           ASSETSTORE_STATUS_OK == writer.FinishSet( store.GetCatalogue(), set, origin, problem );
}

UInt32
CountFiles( const CString& folder )
{
    VFS::CVFS& vfs = VFS::CVfsGlobal::Instance()->GetVfs();
    if ( !vfs.DirExists( folder ) )
        return 0;
    VFS::CVFS::TStringVector files;
    vfs.GetFileList( files, folder, true, true, CString::Empty, GUCEF_UINT32MAX );
    return (UInt32) files.size();
}

bool
HasHit( const CAssetSearchResultPage& page, const CString& assetOrPackId )
{
    return page.HasHit( assetOrPackId );
}

const CAssetSearchHit*
FindHit( const CAssetSearchResultPage& page, const CString& assetId )
{
    for ( size_t h=0; h<page.m_hits.size(); ++h )
        if ( page.m_hits[ h ].m_assetId == assetId )
            return &page.m_hits[ h ];
    return GUCEF_NULL;
}

/** The suite, against the database of the fixture */
void
RunRevisionSuite( SRevisionFixture& fixture )
{
    VFS::CVFS& vfs = VFS::CVfsGlobal::Instance()->GetVfs();
    const CString& base = fixture.base;
    MountFreshDirectory( fixture.label + "_rv_main", base + "/main" );
    MountFreshDirectory( fixture.label + "_rv_source", base + "/source" );

    CTestModelAnalyzer* analyzer = GUCEF_NEW CTestModelAnalyzer();
    TAssetContentAnalyzerPtr analyzerPtr( analyzer );
    CAssetContentAnalyzerRegistry& analyzers = CAssetStoreGlobal::Instance()->GetContentAnalyzerRegistry();
    analyzers.Register( analyzerPtr );

    const CString packSource = base + "/source/Rev_Pack";
    bool sourcesWritten = WriteVfsFile( packSource + "/Meshes/SM_Sword.fbx", CString( "triangles=100;vertices=80" ) );
    sourcesWritten = WriteVfsFile( packSource + "/Meshes/SM_Shield.fbx", CString( "triangles=200;vertices=150" ) ) && sourcesWritten;
    sourcesWritten = WriteVfsFile( packSource + "/Meshes/SM_Bow.fbx", CString( "triangles=300;vertices=250" ) ) && sourcesWritten;
    const CString uploads = base + "/main/staging/uploads";

    CPrimaryAssetStore store;
    store.SetSettings( MakeSettings( fixture ) );
    store.SetCredentialStore( fixture.credentials );
    CString packId;
    CString swordId;
    CString shieldId;
    CString bowId;
    CString swordPath;
    CString shieldPath;
    CString bowPath;
    CString root;
    CPackStorageLayout layout;
    const CAssetAdjustmentKindTable& kinds = CAssetStoreGlobal::Instance()->GetAdjustmentKindTable();
    const CAssetTargetTable& targets = CAssetStoreGlobal::Instance()->GetTargetTable();
    Int64 clock = 1700000000000;

    GUCEF_TESTFW_TESTCASE( ( fixture.label + ": a catalogue of schema 8 with a pack migrates to 9 with empty revision tables and keeps its rows" ).C_String() )
        try
        {
            ASSERT_TRUE( sourcesWritten );
            ASSERT_TRUE( ASSETSTORE_STATUS_OK == store.Open( 8 ) && 8 == store.GetCatalogue().GetSchemaVersion() );
            CAssetIngestRequest request;
            request.sourceId = "disk";
            request.contentPath = packSource;
            CAssetIngestResult result;
            ASSERT_TRUE( ASSETSTORE_STATUS_OK == store.Ingest( request, result ) && 3 == result.assetCount );
            packId = result.packId;
            CAssetCatalogue::TRowVector rows;
            ASSERT_TRUE( ASSETSTORE_STATUS_OK != store.GetCatalogue().SelectAll( CAssetRevisionRecords::SetsTable, rows ) );
            store.Close();

            ASSERT_TRUE( ASSETSTORE_STATUS_OK == store.Open() && 9 == store.GetCatalogue().GetSchemaVersion() );
            TAssetRecordVector assets;
            ASSERT_TRUE( ASSETSTORE_STATUS_OK == store.GetAssets( packId, assets ) && 3 == assets.size() );
            for ( size_t a=0; a<assets.size(); ++a )
            {
                const CString assetPath = assets[ a ].m_originalPath.CutChars( 9, true );
                if ( "SM_Sword" == assets[ a ].m_name ) { swordId = assets[ a ].m_assetId; swordPath = assetPath; }
                if ( "SM_Shield" == assets[ a ].m_name ) { shieldId = assets[ a ].m_assetId; shieldPath = assetPath; }
                if ( "SM_Bow" == assets[ a ].m_name ) { bowId = assets[ a ].m_assetId; bowPath = assetPath; }
            }
            ASSERT_TRUE( !swordId.IsNULLOrEmpty() && "Meshes/SM_Sword.fbx" == swordPath && !shieldId.IsNULLOrEmpty() && !bowId.IsNULLOrEmpty() );
            CString::StringVector tables;
            CAssetCatalogue::GetPackRevisionTables( tables );
            ASSERT_TRUE( 5 == tables.size() );
            for ( size_t t=0; t<tables.size(); ++t )
            {
                ASSERT_TRUE( ASSETSTORE_STATUS_OK == store.GetCatalogue().SelectAll( tables[ t ], rows ) && rows.empty() );
            }
            CAssetPackRecord pack;
            ASSERT_TRUE( ASSETSTORE_STATUS_OK == store.GetPack( packId, pack ) );
            layout = CPackStorageLayout( pack.m_rootPath );
            root = store.GetLocationRoot( "main" );
            ASSERT_TRUE( layout.IsAreaLayout() && !root.IsNULLOrEmpty() );
            CString note;
            ASSERT_TRUE( ASSETSTORE_STATUS_OK == store.ReindexPackRevisions( packId, note ) );
            ASSERT_TRUE( PackRows( store, CAssetRevisionRecords::PackStateTable, packId ).empty() );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END;

    GUCEF_TESTFW_TESTCASE( ( fixture.label + ": the path rules refuse every place outside the intermediate and enabled target areas; the originals stay untouched" ).C_String() )
        try
        {
            CAssetRevisionWriter writer( layout, root, kinds, targets );
            const CString originalsBefore = DescribeTree( layout.GetOriginalFolder( root ) );
            ASSERT_TRUE( !originalsBefore.IsNULLOrEmpty() );
            CString path, code, problem;

            CAssetRevisionEntry rigEdit = MakeEntry( CString::Empty, "rig-edit", "intermediate", CString::Empty, "SM_Sword.rigedit.json", "{}" );
            ASSERT_TRUE( ASSETSTORE_STATUS_OK == writer.ValidateEntry( swordPath, rigEdit, code, problem ) );
            ASSERT_TRUE( ASSETSTORE_STATUS_OK == writer.ResolveEntryPath( swordPath, rigEdit, path, code, problem ) );
            ASSERT_TRUE( path == root + "/intermediate/" + layout.GetPackFolder() + "/Meshes/SM_Sword.rigedit.json" );

            CAssetRevisionEntry material = MakeEntry( CString::Empty, "ogre-material", "target", "ogre", "SM_Sword_material0.material", "material SM_Sword_material0 {}" );
            ASSERT_TRUE( ASSETSTORE_STATUS_OK == writer.ValidateEntry( swordPath, material, code, problem ) );
            ASSERT_TRUE( ASSETSTORE_STATUS_OK == writer.ResolveEntryPath( swordPath, material, path, code, problem ) );
            ASSERT_TRUE( path == root + "/gucef-ogre3d/" + layout.GetPackFolder() + "/Meshes/SM_Sword/SM_Sword_material0.material" );

            // out of the place of the asset: into the originals, absolute, with a drive, up through the asset path
            CAssetRevisionEntry escape = rigEdit;
            escape.relativePath = "../../original/" + layout.GetPackFolder() + "/Meshes/SM_Sword.rigedit.json";
            ASSERT_TRUE( ASSETSTORE_STATUS_INVALID_ARGUMENT == writer.ValidateEntry( swordPath, escape, code, problem ) && CAssetRevisionWriter::ProblemUnsafePath == code );
            ASSERT_TRUE( ASSETSTORE_STATUS_INVALID_ARGUMENT == writer.ResolveEntryPath( swordPath, escape, path, code, problem ) && path.IsNULLOrEmpty() );
            escape.relativePath = "/original/a.rigedit.json";
            ASSERT_TRUE( ASSETSTORE_STATUS_INVALID_ARGUMENT == writer.ValidateEntry( swordPath, escape, code, problem ) && CAssetRevisionWriter::ProblemUnsafePath == code );
            escape.relativePath = "C:\\original\\a.rigedit.json";
            ASSERT_TRUE( ASSETSTORE_STATUS_INVALID_ARGUMENT == writer.ValidateEntry( swordPath, escape, code, problem ) && CAssetRevisionWriter::ProblemUnsafePath == code );
            ASSERT_TRUE( ASSETSTORE_STATUS_INVALID_ARGUMENT == writer.ValidateEntry( "../original/Meshes/SM_Sword.fbx", rigEdit, code, problem ) && CAssetRevisionWriter::ProblemUnsafePath == code );

            // the rules of the kinds
            CAssetRevisionEntry wrong = rigEdit;
            wrong.kind = "no-such-kind";
            ASSERT_TRUE( ASSETSTORE_STATUS_INVALID_ARGUMENT == writer.ValidateEntry( swordPath, wrong, code, problem ) && CAssetRevisionWriter::ProblemUnknownKind == code );
            wrong = rigEdit;
            wrong.tier = "target";
            wrong.targetId = "ogre";
            ASSERT_TRUE( ASSETSTORE_STATUS_INVALID_ARGUMENT == writer.ValidateEntry( swordPath, wrong, code, problem ) && CAssetRevisionWriter::ProblemKindMismatch == code );
            wrong = rigEdit;
            wrong.relativePath = "SM_Shield.rigedit.json";
            ASSERT_TRUE( ASSETSTORE_STATUS_INVALID_ARGUMENT == writer.ValidateEntry( swordPath, wrong, code, problem ) && CAssetRevisionWriter::ProblemPathPattern == code );
            wrong = MakeEntry( CString::Empty, "texture-replacement", "intermediate", CString::Empty, "SM_Sword.replace/T_Sword_D.bmp", "bmp" );
            ASSERT_TRUE( ASSETSTORE_STATUS_INVALID_ARGUMENT == writer.ValidateEntry( swordPath, wrong, code, problem ) && CAssetRevisionWriter::ProblemPathPattern == code );
            wrong = material;
            wrong.cookerId = "assetcookerOTHER";
            ASSERT_TRUE( ASSETSTORE_STATUS_INVALID_ARGUMENT == writer.ValidateEntry( swordPath, wrong, code, problem ) && CAssetRevisionWriter::ProblemKindMismatch == code );
            wrong = MakeEntry( CString::Empty, "ogrenext-hlms", "target", "ogrenext", "SM_Sword.material.json", "{}" );
            wrong.cookerId = "assetcookerOGRENEXT";
            ASSERT_TRUE( ASSETSTORE_STATUS_INVALID_ARGUMENT == writer.ValidateEntry( swordPath, wrong, code, problem ) && CAssetRevisionWriter::ProblemKindMismatch == code );
            wrong = rigEdit;
            wrong.sha256 = "abc";
            ASSERT_TRUE( ASSETSTORE_STATUS_INVALID_ARGUMENT == writer.ValidateEntry( swordPath, wrong, code, problem ) && CAssetRevisionWriter::ProblemInvalidDigest == code );

            // a set with one bad entry writes nothing
            CAssetRevisionSet set = MakeSet( packId, ++clock, CAssetRevisionSet::StatePending );
            CAssetRevisionStore::TRevisionVector revisions( 1, MakeRevision( swordId, swordPath, 1, 0 ) );
            revisions[ 0 ].entries.push_back( MakeEntry( uploads, "rig-edit", "intermediate", CString::Empty, "SM_Sword.rigedit.json", "{ \"edit\": 1 }" ) );
            escape = rigEdit;
            escape.relativePath = "../../original/x.rigedit.json";
            revisions[ 0 ].entries.push_back( escape );
            ASSERT_TRUE( ASSETSTORE_STATUS_INVALID_ARGUMENT == writer.StoreSet( set, revisions, uploads, false, code, problem ) && CAssetRevisionWriter::ProblemUnsafePath == code );
            ASSERT_TRUE( !vfs.DirExists( layout.GetRevisionsFolder( root ) ) || 0 == CountFiles( layout.GetRevisionsFolder( root ) ) );
            ASSERT_TRUE( originalsBefore == DescribeTree( layout.GetOriginalFolder( root ) ) );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END;

    CString firstSetId;
    GUCEF_TESTFW_TESTCASE( ( fixture.label + ": a published set is stored content addressed, recorded and applied; unchanged content is stored once" ).C_String() )
        try
        {
            CAssetRevisionWriter writer( layout, root, kinds, targets );
            CAssetRevisionStore& revisionStore = writer.GetStore();
            CString code, problem;
            const CString originalsBefore = DescribeTree( layout.GetOriginalFolder( root ) );

            // revision 1 of the sword: a rig edit and a texture replacement; revision 1 of the shield: a material overlay
            CAssetRevisionSet set = MakeSet( packId, ++clock, CAssetRevisionSet::StatePending );
            set.baseRevisions[ swordId ] = 0;
            set.baseRevisions[ shieldId ] = 0;
            CAssetRevisionStore::TRevisionVector revisions;
            revisions.push_back( MakeRevision( swordId, swordPath, 1, 0 ) );
            revisions[ 0 ].entries.push_back( MakeEntry( uploads, "rig-edit", "intermediate", CString::Empty, "SM_Sword.rigedit.json", "{ \"edit\": 1 }" ) );
            revisions[ 0 ].entries.push_back( MakeEntry( uploads, "texture-replacement", "intermediate", CString::Empty, "SM_Sword.replace/T_Sword_D.png", "repainted albedo" ) );
            revisions.push_back( MakeRevision( shieldId, shieldPath, 1, 0 ) );
            revisions[ 1 ].entries.push_back( MakeEntry( uploads, "ogre-material", "target", "ogre", "SM_Shield_material0.material", "material SM_Shield_material0 { technique {} }" ) );
            ASSERT_TRUE( ASSETSTORE_STATUS_OK == writer.StoreSet( set, revisions, uploads, false, code, problem ) );
            firstSetId = set.setId;
            ASSERT_TRUE( 2 == set.revisions.size() && 1 == set.revisions[ swordId ] && swordPath == set.assetPaths[ swordId ] );
            ASSERT_TRUE( 3 == CountFiles( revisionStore.GetRoot() + "/objects" ) );
            ASSERT_TRUE( vfs.FileExists( revisionStore.GetObjectPath( revisions[ 0 ].entries[ 1 ].sha256 ) ) );
            ASSERT_TRUE( vfs.FileExists( revisionStore.GetRoot() + "/assets/Meshes/SM_Sword.fbx/r0001.json" ) );
            ASSERT_TRUE( vfs.FileExists( revisionStore.GetSetDocumentPath( set.setId ) ) && vfs.FileExists( revisionStore.GetJournalPath( set.setId ) ) );
            ASSERT_TRUE( !revisions[ 0 ].documentDigest.IsNULLOrEmpty() && revisions[ 0 ].setId == set.setId && revisions[ 0 ].packId == packId );
            ASSERT_TRUE( vfs.FileExists( uploads + "/" + revisions[ 0 ].entries[ 0 ].sha256 ) );

            // stored: pending in the catalogue, the asset still at revision 0
            {
                MT::CScopeMutex lock( store.GetIndexLock() );
                ASSERT_TRUE( ASSETSTORE_STATUS_OK == writer.RecordStored( store.GetCatalogue(), set, problem ) );
            }
            CString state;
            CAssetRevisionSet marked;
            ASSERT_TRUE( ASSETSTORE_STATUS_OK == revisionStore.ReadJournal( set.setId, state, marked ) && CAssetRevisionStore::JournalStored == state && marked.setId == set.setId );
            CAssetCatalogue::TRowVector rows = PackRows( store, CAssetRevisionRecords::RevisionsTable, packId );
            ASSERT_TRUE( 2 == rows.size() && CAssetRevision::StatePending == CAssetCatalogue::GetText( rows[ 0 ], "state" ) );
            ASSERT_TRUE( 3 == PackRows( store, CAssetRevisionRecords::FilesTable, packId ).size() );
            CAssetCatalogue::TRow swordState = AssetState( store, swordId );
            ASSERT_TRUE( 0 == CAssetCatalogue::GetInt( swordState, "current_revision", -1 ) && 1 == CAssetCatalogue::GetInt( swordState, "latest_revision" ) && !CAssetCatalogue::GetBool( swordState, "adjusted" ) );
            const CAssetCatalogue::TRowVector setRows = PackRows( store, CAssetRevisionRecords::SetsTable, packId );
            ASSERT_TRUE( 1 == setRows.size() && "test notes" == CAssetCatalogue::GetText( setRows[ 0 ], "notes" ) );
            if ( 1 == setRows.size() )
            {
                CAssetRevisionSet fromRow;
                CAssetRevisionRecords::SetFromRow( setRows[ 0 ], fromRow );
                ASSERT_TRUE( fromRow.setId == set.setId && 2 == fromRow.baseRevisions.size() && 0 == fromRow.baseRevisions[ swordId ] );
            }

            // applied: current, adjusted, history entry, marker gone
            set.state = CAssetRevisionSet::StateApplied;
            {
                MT::CScopeMutex lock( store.GetIndexLock() );
                ASSERT_TRUE( ASSETSTORE_STATUS_OK == writer.FinishSet( store.GetCatalogue(), set, CAssetRevisionRecords::OriginPublish, problem ) );
            }
            ASSERT_TRUE( !vfs.FileExists( revisionStore.GetJournalPath( set.setId ) ) );
            swordState = AssetState( store, swordId );
            ASSERT_TRUE( 1 == CAssetCatalogue::GetInt( swordState, "current_revision" ) && CAssetCatalogue::GetBool( swordState, "adjusted" ) && !CAssetCatalogue::GetBool( swordState, "needs_review" ) );
            const CAssetCatalogue::TRowVector packState = PackRows( store, CAssetRevisionRecords::PackStateTable, packId );
            ASSERT_TRUE( 1 == packState.size() && 2 == CAssetCatalogue::GetInt( packState[ 0 ], "adjusted_assets" ) && set.setId == CAssetCatalogue::GetText( packState[ 0 ], "latest_set_id" ) );
            const CAssetCatalogue::TRowVector history = PackRows( store, "ingest_history", packId );
            ASSERT_TRUE( GUCEF_NULL != FindRow( history, "origin", CAssetRevisionRecords::OriginPublish ) );

            // revision 2 of the sword: a new rig edit, the same texture; the texture is not stored again
            CAssetRevisionSet second = MakeSet( packId, ++clock, CAssetRevisionSet::StatePending );
            second.baseRevisions[ swordId ] = 1;
            CAssetRevisionStore::TRevisionVector next( 1, MakeRevision( swordId, swordPath, 2, 1 ) );
            next[ 0 ].entries.push_back( MakeEntry( uploads, "rig-edit", "intermediate", CString::Empty, "SM_Sword.rigedit.json", "{ \"edit\": 2 }" ) );
            next[ 0 ].entries.push_back( MakeEntry( CString::Empty, "texture-replacement", "intermediate", CString::Empty, "SM_Sword.replace/T_Sword_D.png", "repainted albedo" ) );
            ASSERT_TRUE( ASSETSTORE_STATUS_OK == writer.StoreSet( second, next, uploads, true, code, problem ) );
            ASSERT_TRUE( 4 == CountFiles( revisionStore.GetRoot() + "/objects" ) );
            ASSERT_TRUE( !vfs.FileExists( uploads + "/" + next[ 0 ].entries[ 0 ].sha256 ) );
            second.state = CAssetRevisionSet::StateApplied;
            {
                MT::CScopeMutex lock( store.GetIndexLock() );
                ASSERT_TRUE( ASSETSTORE_STATUS_OK == writer.RecordStored( store.GetCatalogue(), second, problem ) );
                ASSERT_TRUE( ASSETSTORE_STATUS_OK == writer.FinishSet( store.GetCatalogue(), second, CAssetRevisionRecords::OriginPublish, problem ) );
            }
            swordState = AssetState( store, swordId );
            ASSERT_TRUE( 2 == CAssetCatalogue::GetInt( swordState, "current_revision" ) && 2 == CAssetCatalogue::GetInt( swordState, "revision_count" ) );
            CORE::CDataTableQuery query;
            query.WhereEquals( "asset_id", CVariant( swordId ) );
            query.WhereEquals( "revision", CVariant( (Int64) 1 ) );
            ASSERT_TRUE( ASSETSTORE_STATUS_OK == store.GetCatalogue().Select( CAssetRevisionRecords::RevisionsTable, query, rows ) && 1 == rows.size() );
            ASSERT_TRUE( !rows.empty() && CAssetRevision::StateSuperseded == CAssetCatalogue::GetText( rows[ 0 ], "state" ) );

            // a revision number is never reused for other content; a damaged object is an error, not an overwrite
            CAssetRevision clash = next[ 0 ];
            clash.entries.pop_back();
            ASSERT_TRUE( ASSETSTORE_STATUS_ALREADY_EXISTS == revisionStore.WriteRevision( clash, problem ) );
            ASSERT_TRUE( ASSETSTORE_STATUS_OK == revisionStore.WriteRevision( next[ 0 ], problem ) );
            const CDynamicBuffer otherBytes = BytesOf( "other content" );
            const CString otherSha = Sha256Of( otherBytes );
            ASSERT_TRUE( WriteVfsFile( uploads + "/" + otherSha, otherBytes ) );
            ASSERT_TRUE( ASSETSTORE_STATUS_DIGEST_MISMATCH == revisionStore.PutObject( uploads + "/" + otherSha, Sha256Of( BytesOf( "never stored" ) ), otherBytes.GetDataSize(), false, problem ) );
            ASSERT_TRUE( WriteVfsFile( revisionStore.GetObjectPath( otherSha ), BytesOf( "short" ) ) );
            TAssetStoreStatus objectStatus = ASSETSTORE_STATUS_OK;
            ASSERT_TRUE( revisionStore.HasObject( otherSha, otherBytes.GetDataSize(), objectStatus ) && ASSETSTORE_STATUS_IO_ERROR == objectStatus );
            ASSERT_TRUE( ASSETSTORE_STATUS_IO_ERROR == revisionStore.PutObject( uploads + "/" + otherSha, otherSha, otherBytes.GetDataSize(), false, problem ) );
            vfs.DeleteFile( revisionStore.GetObjectPath( otherSha ), true );
            ASSERT_TRUE( originalsBefore == DescribeTree( layout.GetOriginalFolder( root ) ) );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END;

    GUCEF_TESTFW_TESTCASE( ( fixture.label + ": search filters on adjusted assets and on assets that need review, with the facet and the current revision of a hit" ).C_String() )
        try
        {
            CAssetSearchQuery query;
            query.m_pageSize = 100;
            query.m_packIds.insert( packId );
            CAssetSearchResultPage page;
            ASSERT_TRUE( ASSETSTORE_STATUS_OK == store.Search( query, page ) && 3 == page.m_total );
            ASSERT_TRUE( 2 == page.GetFacetCount( "adjusted", "yes" ) && 1 == page.GetFacetCount( "adjusted", "no" ) );
            const CAssetSearchHit* sword = FindHit( page, swordId );
            ASSERT_TRUE( GUCEF_NULL != sword && 2 == sword->m_currentRevision && !sword->m_needsReview );
            const CAssetSearchHit* bow = FindHit( page, bowId );
            ASSERT_TRUE( GUCEF_NULL != bow && 0 == bow->m_currentRevision );

            query.m_adjusted = 1;
            ASSERT_TRUE( ASSETSTORE_STATUS_OK == store.Search( query, page ) && 2 == page.m_total && HasHit( page, swordId ) && HasHit( page, shieldId ) );
            query.m_adjusted = 0;
            ASSERT_TRUE( ASSETSTORE_STATUS_OK == store.Search( query, page ) && 1 == page.m_total && HasHit( page, bowId ) );
            query.m_adjusted = -1;
            query.m_needsReview = true;
            ASSERT_TRUE( ASSETSTORE_STATUS_OK == store.Search( query, page ) && 0 == page.m_total );

            // the cook withheld the overlay of the shield: its current revision needs review
            CAssetRevisionWriter writer( layout, root, kinds, targets );
            CAssetRevisionSet first;
            ASSERT_TRUE( ASSETSTORE_STATUS_OK == writer.GetStore().ReadSet( firstSetId, first ) );
            first.needsReviewAssets.insert( shieldId );
            CString problem;
            ASSERT_TRUE( ASSETSTORE_STATUS_OK == writer.GetStore().WriteSet( first, problem ) );
            {
                MT::CScopeMutex lock( store.GetIndexLock() );
                ASSERT_TRUE( ASSETSTORE_STATUS_OK == CAssetRevisionWriter::RewriteCatalogue( store.GetCatalogue(), writer.GetStore(), packId, problem ) );
            }
            ASSERT_TRUE( ASSETSTORE_STATUS_OK == store.Search( query, page ) && 1 == page.m_total && HasHit( page, shieldId ) );
            ASSERT_TRUE( !page.m_hits.empty() && page.m_hits[ 0 ].m_needsReview && 1 == page.m_hits[ 0 ].m_currentRevision );

            // packs: those with adjusted assets
            CAssetSearchQuery packQuery;
            packQuery.m_resultKind = "packs";
            packQuery.m_adjusted = 1;
            ASSERT_TRUE( ASSETSTORE_STATUS_OK == store.Search( packQuery, page ) && 1 == page.m_total && HasHit( page, packId ) && page.m_hits[ 0 ].m_needsReview );
            packQuery.m_adjusted = 0;
            ASSERT_TRUE( ASSETSTORE_STATUS_OK == store.Search( packQuery, page ) && !HasHit( page, packId ) );

            // the filter survives the form of a saved search
            CAssetSearchQuery saved;
            saved.m_adjusted = 1;
            saved.m_needsReview = true;
            CDataNode node;
            ASSERT_TRUE( saved.Serialize( node, CDataNodeSerializableSettings() ) );
            CAssetSearchQuery loaded;
            ASSERT_TRUE( loaded.Deserialize( node, CDataNodeSerializableSettings() ) && 1 == loaded.m_adjusted && loaded.m_needsReview );
            CDataNode plain;
            ASSERT_TRUE( CAssetSearchQuery().Serialize( plain, CDataNodeSerializableSettings() ) && GUCEF_NULL == plain.GetAttribute( "adjusted" ) );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END;

    GUCEF_TESTFW_TESTCASE( ( fixture.label + ": making revision 0 current clears adjusted and keeps the history" ).C_String() )
        try
        {
            CAssetRevisionWriter writer( layout, root, kinds, targets );
            CString code, problem;
            CAssetRevisionSet set = MakeSet( packId, ++clock, CAssetRevisionSet::StatePending );
            set.kind = CAssetRevisionSet::KindMakeCurrent;
            set.baseRevisions[ swordId ] = 2;
            CAssetRevisionStore::TRevisionVector revisions( 1, MakeRevision( swordId, swordPath, 3, 2 ) );
            revisions[ 0 ].revertsTo = 0;
            ASSERT_TRUE( ASSETSTORE_STATUS_OK == writer.StoreSet( set, revisions, uploads, false, code, problem ) );
            set.state = CAssetRevisionSet::StateApplied;
            {
                MT::CScopeMutex lock( store.GetIndexLock() );
                ASSERT_TRUE( ASSETSTORE_STATUS_OK == writer.RecordStored( store.GetCatalogue(), set, problem ) );
                ASSERT_TRUE( ASSETSTORE_STATUS_OK == writer.FinishSet( store.GetCatalogue(), set, CAssetRevisionRecords::OriginMakeCurrent, problem ) );
            }
            const CAssetCatalogue::TRow swordState = AssetState( store, swordId );
            ASSERT_TRUE( 3 == CAssetCatalogue::GetInt( swordState, "current_revision" ) && !CAssetCatalogue::GetBool( swordState, "adjusted" ) && 3 == CAssetCatalogue::GetInt( swordState, "revision_count" ) );
            CAssetSearchQuery query;
            query.m_packIds.insert( packId );
            query.m_adjusted = 1;
            CAssetSearchResultPage page;
            ASSERT_TRUE( ASSETSTORE_STATUS_OK == store.Search( query, page ) && 1 == page.m_total && HasHit( page, shieldId ) );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END;

    GUCEF_TESTFW_TESTCASE( ( fixture.label + ": recovery finishes a set at each journal state: storing, stored, swapped" ).C_String() )
        try
        {
            CAssetRevisionWriter writer( layout, root, kinds, targets );
            CAssetRevisionStore& revisionStore = writer.GetStore();
            CString code, problem, note;
            UInt32 recovered = 0;

            // storing: the documents go, the catalogue never had the set
            CAssetRevisionSet storing = MakeSet( packId, ++clock, CAssetRevisionSet::StatePending );
            CAssetRevisionStore::TRevisionVector revisions( 1, MakeRevision( bowId, bowPath, 1, 0 ) );
            revisions[ 0 ].entries.push_back( MakeEntry( uploads, "rig-mapping", "intermediate", CString::Empty, "SM_Bow.rigmap.json", "{ \"map\": 1 }" ) );
            ASSERT_TRUE( ASSETSTORE_STATUS_OK == writer.StoreSet( storing, revisions, uploads, false, code, problem ) );
            ASSERT_TRUE( vfs.FileExists( revisionStore.GetRevisionDocumentPath( bowPath, 1 ) ) );
            {
                MT::CScopeMutex lock( store.GetIndexLock() );
                ASSERT_TRUE( ASSETSTORE_STATUS_OK == CAssetRevisionRecovery( layout, root ).Recover( &store.GetCatalogue(), packId, recovered, note ) && 1 == recovered );
            }
            ASSERT_TRUE( !vfs.FileExists( revisionStore.GetRevisionDocumentPath( bowPath, 1 ) ) && !vfs.FileExists( revisionStore.GetSetDocumentPath( storing.setId ) ) );
            ASSERT_TRUE( !vfs.FileExists( revisionStore.GetJournalPath( storing.setId ) ) );
            ASSERT_TRUE( AssetState( store, bowId ).empty() );

            // stored: the set fails, the asset stays at revision 0
            CAssetRevisionSet stored = MakeSet( packId, ++clock, CAssetRevisionSet::StatePending );
            ASSERT_TRUE( ASSETSTORE_STATUS_OK == writer.StoreSet( stored, revisions, uploads, false, code, problem ) );
            {
                MT::CScopeMutex lock( store.GetIndexLock() );
                ASSERT_TRUE( ASSETSTORE_STATUS_OK == writer.RecordStored( store.GetCatalogue(), stored, problem ) );
                ASSERT_TRUE( ASSETSTORE_STATUS_OK == CAssetRevisionRecovery( layout, root ).Recover( &store.GetCatalogue(), packId, recovered, note ) && 1 == recovered );
            }
            CAssetRevisionSet readBack;
            ASSERT_TRUE( ASSETSTORE_STATUS_OK == revisionStore.ReadSet( stored.setId, readBack ) && CAssetRevisionSet::StateFailed == readBack.state && CAssetRevisionRecovery::ProblemInterrupted == readBack.problem );
            CAssetCatalogue::TRow bowState = AssetState( store, bowId );
            ASSERT_TRUE( 0 == CAssetCatalogue::GetInt( bowState, "current_revision", -1 ) && 1 == CAssetCatalogue::GetInt( bowState, "latest_revision" ) );
            ASSERT_TRUE( !vfs.FileExists( revisionStore.GetJournalPath( stored.setId ) ) );

            // swapped: the set is applied; revision 2 of the bow becomes current
            CAssetRevisionSet swapped = MakeSet( packId, ++clock, CAssetRevisionSet::StatePending );
            revisions[ 0 ] = MakeRevision( bowId, bowPath, 2, 0 );
            revisions[ 0 ].entries.push_back( MakeEntry( uploads, "rig-mapping", "intermediate", CString::Empty, "SM_Bow.rigmap.json", "{ \"map\": 2 }" ) );
            ASSERT_TRUE( ASSETSTORE_STATUS_OK == writer.StoreSet( swapped, revisions, uploads, false, code, problem ) );
            {
                MT::CScopeMutex lock( store.GetIndexLock() );
                ASSERT_TRUE( ASSETSTORE_STATUS_OK == writer.RecordStored( store.GetCatalogue(), swapped, problem ) );
            }
            ASSERT_TRUE( ASSETSTORE_STATUS_OK == writer.MarkJournal( swapped, CAssetRevisionStore::JournalSwapped, problem ) );
            CString reindexNote;
            ASSERT_TRUE( ASSETSTORE_STATUS_OK == store.ReindexPackRevisions( packId, reindexNote ) && !reindexNote.IsNULLOrEmpty() );
            bowState = AssetState( store, bowId );
            ASSERT_TRUE( 2 == CAssetCatalogue::GetInt( bowState, "current_revision" ) && CAssetCatalogue::GetBool( bowState, "adjusted" ) );
            ASSERT_TRUE( !vfs.FileExists( revisionStore.GetJournalPath( swapped.setId ) ) );
            const CAssetCatalogue::TRowVector history = PackRows( store, "ingest_history", packId );
            ASSERT_TRUE( GUCEF_NULL != FindRow( history, "origin", CAssetRevisionRecords::OriginRecover ) );
            CString::StringVector journal;
            revisionStore.ListJournal( journal );
            ASSERT_TRUE( journal.empty() );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END;

    GUCEF_TESTFW_TESTCASE( ( fixture.label + ": the reindex from the storage rebuilds the revision tables from the documents" ).C_String() )
        try
        {
            const CAssetCatalogue::TRowVector filesBefore = PackRows( store, CAssetRevisionRecords::FilesTable, packId );
            const CAssetCatalogue::TRowVector setsBefore = PackRows( store, CAssetRevisionRecords::SetsTable, packId );
            ASSERT_TRUE( !filesBefore.empty() && 5 == setsBefore.size() );
            CString::StringVector tables;
            CAssetCatalogue::GetPackRevisionTables( tables );
            for ( size_t t=0; t<tables.size(); ++t )
            {
                ASSERT_TRUE( ASSETSTORE_STATUS_OK == store.GetCatalogue().DeleteWhereEquals( tables[ t ], "pack_id", CVariant( packId ) ) );
            }
            ASSERT_TRUE( AssetState( store, swordId ).empty() );
            CAssetPackIndexReport report;
            ASSERT_TRUE( ASSETSTORE_STATUS_OK == store.ReindexFromStorage( false, CAssetPackIndexOptions(), report ) );
            ASSERT_TRUE( filesBefore.size() == PackRows( store, CAssetRevisionRecords::FilesTable, packId ).size() );
            ASSERT_TRUE( setsBefore.size() == PackRows( store, CAssetRevisionRecords::SetsTable, packId ).size() );
            const CAssetCatalogue::TRow swordState = AssetState( store, swordId );
            ASSERT_TRUE( 3 == CAssetCatalogue::GetInt( swordState, "current_revision" ) && !CAssetCatalogue::GetBool( swordState, "adjusted" ) );
            const CAssetCatalogue::TRow shieldState = AssetState( store, shieldId );
            ASSERT_TRUE( 1 == CAssetCatalogue::GetInt( shieldState, "current_revision" ) && CAssetCatalogue::GetBool( shieldState, "needs_review" ) );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END;

    GUCEF_TESTFW_TESTCASE( ( fixture.label + ": the materializer puts the intermediate entries of the current revisions in place, over stray files, and takes the files of earlier revisions away" ).C_String() )
        try
        {
            // the sword is at revision 3 (revision 0 made current), the shield at 1 (a material overlay), the bow at 2 (a rig mapping)
            const CString staged = base + "/main/staging/materialize-test/intermediate";
            const CString originalsBefore = DescribeTree( layout.GetOriginalFolder( root ) );
            ASSERT_TRUE( WriteVfsFile( staged + "/Meshes/SM_Sword.rigedit.json", CString( "{ \"edit\": 2 }" ) ) );
            ASSERT_TRUE( WriteVfsFile( staged + "/Meshes/SM_Sword.replace/T_Sword_D.png", CString( "repainted albedo" ) ) );
            ASSERT_TRUE( WriteVfsFile( staged + "/Meshes/SM_Bow.rigmap.json", CString( "{ \"hand\": true }" ) ) );
            ASSERT_TRUE( WriteVfsFile( staged + "/Meshes/SM_Shield.rigedit.json", CString( "{ \"hand placed\": 1 }" ) ) );
            ASSERT_TRUE( WriteVfsFile( staged + "/Meshes/SM_Sword.gltf", CString( "converted" ) ) );

            CAssetRevisionMaterializer materializer( layout, root, kinds, targets );
            CString problem;
            ASSERT_TRUE( ASSETSTORE_STATUS_OK == materializer.Load( CAssetRevisionMaterializer::TRevisionMap(), problem ) && materializer.HasRevisions() );
            ASSERT_TRUE( GUCEF_NULL == materializer.FindCurrent( swordId ) || 3 == materializer.FindCurrent( swordId )->revision );
            ASSERT_TRUE( GUCEF_NULL != materializer.FindCurrent( bowId ) && 2 == materializer.FindCurrent( bowId )->revision );
            ASSERT_TRUE( GUCEF_NULL != materializer.FindCurrent( shieldId ) && CAssetRevision::StateNeedsReview == materializer.FindCurrent( shieldId )->state );

            // a run of the bow alone leaves the sword as it is
            CString::StringVector bowOnly( 1, "Meshes/SM_Bow.*" );
            UInt32 placed = 0, removed = 0;
            ASSERT_TRUE( ASSETSTORE_STATUS_OK == materializer.MaterializeIntermediate( staged, bowOnly, placed, removed, problem ) );
            ASSERT_TRUE( 1 == placed && 0 == removed && "{ \"map\": 2 }" == ReadText( staged + "/Meshes/SM_Bow.rigmap.json" ) );
            ASSERT_TRUE( vfs.FileExists( staged + "/Meshes/SM_Sword.rigedit.json" ) );

            // the whole pack: the files of the earlier revisions of the sword go, the rest stays
            ASSERT_TRUE( ASSETSTORE_STATUS_OK == materializer.MaterializeIntermediate( staged, CString::StringVector(), placed, removed, problem ) );
            ASSERT_TRUE( 0 == placed && 2 == removed );
            ASSERT_TRUE( !vfs.FileExists( staged + "/Meshes/SM_Sword.rigedit.json" ) && !vfs.DirExists( staged + "/Meshes/SM_Sword.replace" ) );
            ASSERT_TRUE( "{ \"hand placed\": 1 }" == ReadText( staged + "/Meshes/SM_Shield.rigedit.json" ) && "converted" == ReadText( staged + "/Meshes/SM_Sword.gltf" ) );
            ASSERT_TRUE( "{ \"map\": 2 }" == ReadText( staged + "/Meshes/SM_Bow.rigmap.json" ) );

            // the revisions of a set that is being applied: revision 2 of the sword is current for the run
            CAssetRevisionMaterializer::TRevisionMap overrides;
            overrides[ swordId ] = 2;
            ASSERT_TRUE( ASSETSTORE_STATUS_OK == materializer.Load( overrides, problem ) );
            ASSERT_TRUE( ASSETSTORE_STATUS_OK == materializer.MaterializeIntermediate( staged, CString::StringVector(), placed, removed, problem ) );
            ASSERT_TRUE( 2 == placed && 0 == removed );
            ASSERT_TRUE( "{ \"edit\": 2 }" == ReadText( staged + "/Meshes/SM_Sword.rigedit.json" ) && "repainted albedo" == ReadText( staged + "/Meshes/SM_Sword.replace/T_Sword_D.png" ) );
            ASSERT_TRUE( CountFiles( staged ) == 5 );
            overrides[ swordId ] = 9;
            ASSERT_TRUE( ASSETSTORE_STATUS_NOT_FOUND == materializer.Load( overrides, problem ) );

            // the tier paths of the entries
            CAssetRevisionEntry material = MakeEntry( CString::Empty, "ogre-material", "target", "ogre", "SM_Shield_material0.material", "x" );
            CString tierPath;
            ASSERT_TRUE( ASSETSTORE_STATUS_OK == materializer.GetTierPath( shieldPath, material, tierPath, problem ) && "Meshes/SM_Shield/SM_Shield_material0.material" == tierPath );
            ASSERT_TRUE( originalsBefore == DescribeTree( layout.GetOriginalFolder( root ) ) );
            vfs.DeleteDir( base + "/main/staging/materialize-test", true );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END;

    GUCEF_TESTFW_TESTCASE( ( fixture.label + ": the target overlay replaces cooked files whose base matches, adds files the cook does not write, withholds the rest and records the review state" ).C_String() )
        try
        {
            CAssetRevisionWriter writer( layout, root, kinds, targets );
            const CString cooked = base + "/main/staging/overlay-test/gucef-ogre3d";
            const CString baseScript = "material SM_Shield_material0\n{\n    technique\n    {\n    }\n}\n";
            const CString tunedScript = "material SM_Shield_material0\n{\n    technique\n    {\n        pass { lighting off }\n    }\n}\n";
            ASSERT_TRUE( WriteVfsFile( cooked + "/Meshes/SM_Shield/SM_Shield_material0.material", baseScript ) );

            // revision 2 of the shield: the tuned script for that base and a LOD mesh the cook does not write
            CAssetRevisionSet set = MakeSet( packId, ++clock, CAssetRevisionSet::StatePending );
            set.baseRevisions[ shieldId ] = 1;
            CAssetRevisionStore::TRevisionVector revisions( 1, MakeRevision( shieldId, shieldPath, 2, 1 ) );
            CAssetRevisionEntry material = MakeEntry( uploads, "ogre-material", "target", "ogre", "SM_Shield_material0.material", tunedScript );
            material.baseDigest = Sha256Of( BytesOf( baseScript ) );
            revisions[ 0 ].entries.push_back( material );
            revisions[ 0 ].entries.push_back( MakeEntry( uploads, "ogre-lod", "target", "ogre", "SM_Shield_lod1.mesh", "lod mesh" ) );
            ASSERT_TRUE( PublishSet( store, writer, set, revisions, uploads, CAssetRevisionRecords::OriginPublish ) );

            CAssetRevisionMaterializer materializer( layout, root, kinds, targets );
            CString problem, code;
            ASSERT_TRUE( ASSETSTORE_STATUS_OK == materializer.Load( CAssetRevisionMaterializer::TRevisionMap(), problem ) );
            CAssetTargetOverlay overlay( materializer );
            CString::StringVector shieldOnly( 1, shieldPath );
            ASSERT_TRUE( ASSETSTORE_STATUS_OK == overlay.CheckBases( revisions, "ogre", cooked, code, problem ) );

            // the cook made the base: both entries apply
            CDataNode report;
            CString::StringSet needsReview, reviewed;
            ASSERT_TRUE( ASSETSTORE_STATUS_OK == overlay.Apply( "ogre", cooked, shieldOnly, 6, report, needsReview, reviewed, problem ) );
            ASSERT_TRUE( 2 == report.GetAttributeValueOrChildValueByName( "applied" ).AsUInt32() && 0 == report.GetAttributeValueOrChildValueByName( "withheld" ).AsUInt32() );
            ASSERT_TRUE( tunedScript == ReadText( cooked + "/Meshes/SM_Shield/SM_Shield_material0.material" ) && "lod mesh" == ReadText( cooked + "/Meshes/SM_Shield/SM_Shield_lod1.mesh" ) );
            ASSERT_TRUE( needsReview.empty() && 1 == reviewed.size() );
            bool changed = false;
            {
                MT::CScopeMutex lock( store.GetIndexLock() );
                ASSERT_TRUE( ASSETSTORE_STATUS_OK == writer.RecordReviewState( store.GetCatalogue(), packId, needsReview, reviewed, "job-1", changed, problem ) && !changed );
            }
            ASSERT_TRUE( !CAssetCatalogue::GetBool( AssetState( store, shieldId ), "needs_review" ) && 2 == CAssetCatalogue::GetInt( AssetState( store, shieldId ), "current_revision" ) );

            // a new cooker version cooks another base and writes a LOD of its own: both are withheld and the shield needs review
            vfs.DeleteDir( cooked, true );
            const CString newBase = "material SM_Shield_material0\n{\n    technique { pass {} }\n}\n";
            ASSERT_TRUE( WriteVfsFile( cooked + "/Meshes/SM_Shield/SM_Shield_material0.material", newBase ) );
            ASSERT_TRUE( WriteVfsFile( cooked + "/Meshes/SM_Shield/SM_Shield_lod1.mesh", CString( "cooked lod" ) ) );
            ASSERT_TRUE( ASSETSTORE_STATUS_FAILED == overlay.CheckBases( revisions, "ogre", cooked, code, problem ) && CAssetTargetOverlay::ProblemTargetBaseChanged == code );
            needsReview.clear();
            reviewed.clear();
            ASSERT_TRUE( ASSETSTORE_STATUS_OK == overlay.Apply( "ogre", cooked, CString::StringVector(), 7, report, needsReview, reviewed, problem ) );
            ASSERT_TRUE( 2 == report.GetAttributeValueOrChildValueByName( "withheld" ).AsUInt32() && 7 == report.GetAttributeValueOrChildValueByName( "cookerVersion" ).AsInt64() );
            const CDataNode* withheld = report.FindChild( "withheldEntries" );
            ASSERT_TRUE( GUCEF_NULL != withheld && 2 == withheld->GetNrOfChildNodes() );
            ASSERT_TRUE( newBase == ReadText( cooked + "/Meshes/SM_Shield/SM_Shield_material0.material" ) && "cooked lod" == ReadText( cooked + "/Meshes/SM_Shield/SM_Shield_lod1.mesh" ) );
            ASSERT_TRUE( 1 == needsReview.size() && needsReview.end() != needsReview.find( shieldId ) && reviewed.end() == reviewed.find( shieldId ) );
            {
                MT::CScopeMutex lock( store.GetIndexLock() );
                ASSERT_TRUE( ASSETSTORE_STATUS_OK == writer.RecordReviewState( store.GetCatalogue(), packId, needsReview, reviewed, "job-2", changed, problem ) && changed );
            }
            ASSERT_TRUE( CAssetCatalogue::GetBool( AssetState( store, shieldId ), "needs_review" ) );
            const CAssetCatalogue::TRowVector history = PackRows( store, "ingest_history", packId );
            ASSERT_TRUE( GUCEF_NULL != FindRow( history, "origin", CAssetRevisionRecords::OriginNeedsReview ) && GUCEF_NULL != FindRow( history, "ingest_id", "job-2" ) );

            // a cook that matches the base again applies the entries and clears the flag
            vfs.DeleteDir( cooked, true );
            ASSERT_TRUE( WriteVfsFile( cooked + "/Meshes/SM_Shield/SM_Shield_material0.material", baseScript ) );
            needsReview.clear();
            reviewed.clear();
            ASSERT_TRUE( ASSETSTORE_STATUS_OK == overlay.Apply( "ogre", cooked, CString::StringVector(), 6, report, needsReview, reviewed, problem ) && needsReview.empty() );
            {
                MT::CScopeMutex lock( store.GetIndexLock() );
                ASSERT_TRUE( ASSETSTORE_STATUS_OK == writer.RecordReviewState( store.GetCatalogue(), packId, needsReview, reviewed, "job-3", changed, problem ) && changed );
            }
            ASSERT_TRUE( !CAssetCatalogue::GetBool( AssetState( store, shieldId ), "needs_review" ) && tunedScript == ReadText( cooked + "/Meshes/SM_Shield/SM_Shield_material0.material" ) );

            // a script that names another material is withheld, and refused without a cook
            CAssetRevisionSet renamed = MakeSet( packId, ++clock, CAssetRevisionSet::StatePending );
            renamed.baseRevisions[ shieldId ] = 2;
            CAssetRevisionStore::TRevisionVector next( 1, MakeRevision( shieldId, shieldPath, 3, 2 ) );
            CAssetRevisionEntry other = MakeEntry( uploads, "ogre-material", "target", "ogre", "SM_Shield_material0.material", "material Other_Name\n{\n}\n" );
            other.baseDigest = Sha256Of( BytesOf( baseScript ) );
            next[ 0 ].entries.push_back( other );
            ASSERT_TRUE( PublishSet( store, writer, renamed, next, uploads, CAssetRevisionRecords::OriginPublish ) );
            vfs.DeleteDir( cooked, true );
            ASSERT_TRUE( WriteVfsFile( cooked + "/Meshes/SM_Shield/SM_Shield_material0.material", baseScript ) );
            ASSERT_TRUE( WriteVfsFile( cooked + "/Meshes/SM_Shield/SM_Shield_lod1.mesh", CString( "lod mesh" ) ) );
            ASSERT_TRUE( ASSETSTORE_STATUS_OK == materializer.Load( CAssetRevisionMaterializer::TRevisionMap(), problem ) );
            ASSERT_TRUE( ASSETSTORE_STATUS_INVALID_ARGUMENT == overlay.CheckBases( next, "ogre", cooked, code, problem ) && CAssetTargetOverlay::ProblemScriptNameMismatch == code );
            needsReview.clear();
            reviewed.clear();
            ASSERT_TRUE( ASSETSTORE_STATUS_OK == overlay.Apply( "ogre", cooked, CString::StringVector(), 6, report, needsReview, reviewed, problem ) );
            withheld = report.FindChild( "withheldEntries" );
            ASSERT_TRUE( GUCEF_NULL != withheld && 1 == withheld->GetNrOfChildNodes() && 1 == needsReview.size() );
            if ( GUCEF_NULL != withheld && 1 == withheld->GetNrOfChildNodes() )
            {
                ASSERT_TRUE( CAssetTargetOverlay::ReasonScriptNameMismatch == withheld->GetFirstChild()->GetAttributeValueOrChildValueByName( "reason" ).AsString() );
            }
            // the LOD that revision 2 added and revision 3 does not have goes
            ASSERT_TRUE( !vfs.FileExists( cooked + "/Meshes/SM_Shield/SM_Shield_lod1.mesh" ) && 1 == report.GetAttributeValueOrChildValueByName( "removed" ).AsUInt32() );
            ASSERT_TRUE( baseScript == ReadText( cooked + "/Meshes/SM_Shield/SM_Shield_material0.material" ) );
            vfs.DeleteDir( base + "/main/staging/overlay-test", true );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END;

    GUCEF_TESTFW_TESTCASE( ( fixture.label + ": removing the pack removes its revision store and its revision rows" ).C_String() )
        try
        {
            const CString revisionsFolder = layout.GetRevisionsFolder( root );
            ASSERT_TRUE( vfs.DirExists( revisionsFolder ) );
            ASSERT_TRUE( ASSETSTORE_STATUS_OK == store.RemovePack( packId, true ) );
            ASSERT_TRUE( !vfs.DirExists( revisionsFolder ) );
            CString::StringVector tables;
            CAssetCatalogue::GetPackRevisionTables( tables );
            for ( size_t t=0; t<tables.size(); ++t )
            {
                ASSERT_TRUE( PackRows( store, tables[ t ], packId ).empty() );
            }
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END;

    store.Close();
    analyzers.Unregister( "testmodel" );
    UnmountDirectory( fixture.label + "_rv_main" );
    UnmountDirectory( fixture.label + "_rv_source" );
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      FUNCTIONS                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

void
PerformRevisionUnitTests( void )
{
    GUCEF_TESTFW_SUITE_SCOPE( "Revisions" );

    GUCEF_TESTFW_TESTCASE( "Kind table: the built-in rows, their placements and the authored inputs of the intermediate area" )
        try
        {
            const CAssetAdjustmentKindTable& kinds = CAssetStoreGlobal::Instance()->GetAdjustmentKindTable();
            ASSERT_TRUE( 12 == kinds.GetKinds().size() );
            const CAssetAdjustmentKind* rigEdit = kinds.Find( "rig-edit" );
            ASSERT_TRUE( GUCEF_NULL != rigEdit && "intermediate" == rigEdit->tier && CAssetAdjustmentKind::EffectReimport == rigEdit->effect && rigEdit->authoredInput );
            const CAssetAdjustmentKind* material = kinds.Find( "ogre-material" );
            ASSERT_TRUE( GUCEF_NULL != material && "target" == material->tier && 1 == material->targets.size() && CAssetAdjustmentKind::EffectOverlay == material->effect && !material->authoredInput );
            const CAssetAdjustmentKind* lod = kinds.Find( "ogre-lod" );
            ASSERT_TRUE( GUCEF_NULL != lod && lod->addsFiles );
            ASSERT_TRUE( GUCEF_NULL != kinds.Find( "ogrenext-hlms" ) && GUCEF_NULL == kinds.Find( "unknown" ) );

            // placements
            ASSERT_TRUE( GUCEF_NULL != rigEdit && rigEdit->MatchesPlacement( "model.rigedit.json", "model" ) && !rigEdit->MatchesPlacement( "other.rigedit.json", "model" ) );
            const CAssetAdjustmentKind* texture = kinds.Find( "texture-replacement" );
            ASSERT_TRUE( GUCEF_NULL != texture && texture->MatchesPlacement( "model.replace/albedo.png", "model" ) && !texture->MatchesPlacement( "model.replace/a/albedo.png", "model" ) );
            ASSERT_TRUE( GUCEF_NULL != texture && texture->MatchesPattern( "model.replace/albedo.ktx2" ) && !texture->MatchesPattern( "model.replace/albedo.bmp" ) );
            ASSERT_TRUE( CAssetAdjustmentKind::MatchesGlob( "a.material", "*.material" ) && CAssetAdjustmentKind::MatchesGlob( "ab", "a?" ) && !CAssetAdjustmentKind::MatchesGlob( "a.mesh", "*.material" ) );

            // the authored inputs: every authored kind, not what a conversion writes
            ASSERT_TRUE( CPackStorageLayout::IsAuthoredInput( "Species/Gribble.zip/worm/model.rigedit.json" ) );
            ASSERT_TRUE( CPackStorageLayout::IsAuthoredInput( "Species/model.rigmap.json" ) && CPackStorageLayout::IsAuthoredInput( "model.import.json" ) );
            ASSERT_TRUE( CPackStorageLayout::IsAuthoredInput( "a/model.authored-clips/slither.gucanim" ) && CPackStorageLayout::IsAuthoredInput( "a/model.authored-clips/slither.clip.json" ) );
            ASSERT_TRUE( CPackStorageLayout::IsAuthoredInput( "a/model.replace/albedo.png" ) && CPackStorageLayout::IsAuthoredInput( "a/model.material-params.json" ) );
            ASSERT_TRUE( !CPackStorageLayout::IsAuthoredInput( "a/model.clips/run.gucanim" ) && !CPackStorageLayout::IsAuthoredInput( "a/model.rigmap.proposed.json" ) );
            ASSERT_TRUE( !CPackStorageLayout::IsAuthoredInput( "a/model.gltf" ) && !CPackStorageLayout::IsAuthoredInput( "a/.rigedit.json" ) && !CPackStorageLayout::IsAuthoredInput( "a/x.material" ) );
            ASSERT_TRUE( !CPackStorageLayout::IsAuthoredInput( "a/model.replace/albedo.bmp" ) );

            // the document of the built-in rows is the table
            CDataNode document;
            CAssetAdjustmentKindTable::GetBuiltInDocument( document );
            CAssetAdjustmentKindTable fromDocument;
            ASSERT_TRUE( fromDocument.Deserialize( document, CDataNodeSerializableSettings() ) && 12 == fromDocument.GetKinds().size() );
            CString json;
            ASSERT_TRUE( CAssetStoreJson::ToText( document, json ) );
            CDataNode parsed;
            CAssetAdjustmentKindTable fromJson;
            ASSERT_TRUE( CAssetStoreJson::FromText( json, parsed ) && fromJson.Deserialize( parsed, CDataNodeSerializableSettings() ) && 12 == fromJson.GetKinds().size() );
            ASSERT_TRUE( GUCEF_NULL != fromJson.Find( "texture-replacement" ) && 2 == fromJson.Find( "texture-replacement" )->patterns.size() );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END;

    GUCEF_TESTFW_TESTCASE( "Kind table: the placements of the authored inputs for the converter; material script names" )
        try
        {
            CString::StringVector placements;
            CAssetStoreGlobal::Instance()->GetAdjustmentKindTable().GetAuthoredInputPlacements( placements );
            CString::StringSet set( placements.begin(), placements.end() );
            ASSERT_TRUE( 9 == placements.size() );
            ASSERT_TRUE( set.end() != set.find( "{stem}.rigedit.json" ) && set.end() != set.find( "{stem}.rigmap.json" ) && set.end() != set.find( "{stem}.import.json" ) );
            ASSERT_TRUE( set.end() != set.find( "{stem}.authored-clips/{name}.gucanim" ) && set.end() != set.find( "{stem}.authored-clips/{name}.clip.json" ) );
            ASSERT_TRUE( set.end() != set.find( "{stem}.replace/{name}.png" ) && set.end() != set.find( "{stem}.replace/{name}.ktx2" ) && set.end() != set.find( "{stem}.replace/{name}.glb" ) );
            ASSERT_TRUE( set.end() == set.find( "{name}.material" ) );

            CString::StringSet names;
            CAssetTargetOverlay::ReadScriptNames( "// a\nmaterial A\n{\n}\n  material \"B c\" : A {\n}\nabstract pass P {}\nmaterialX D\n\tmaterial E{\n", names );
            ASSERT_TRUE( 3 == names.size() && names.end() != names.find( "A" ) && names.end() != names.find( "B c" ) && names.end() != names.find( "E" ) );
            CString problem;
            ASSERT_TRUE( CAssetTargetOverlay::HaveSameScriptNames( "material A\n{\n}\n", "material A\r\n{ technique {} }\r\n", problem ) );
            ASSERT_TRUE( !CAssetTargetOverlay::HaveSameScriptNames( "material A\n{\n}\n", "material B\n{\n}\n", problem ) && problem.HasSubstr( "A" ) > 0 );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END;

    GUCEF_TESTFW_TESTCASE( "Kind table: a configuration adds kinds and narrows built-in ones, it cannot change their tier" )
        try
        {
            CAssetAdjustmentKindTable table;
            table.LoadBuiltIn();
            CDataNode configuration( "revisions", GUCEF_DATATYPE_OBJECT );
            CDataNode* rows = configuration.AddChild( "kinds", GUCEF_DATATYPE_ARRAY );
            CDataNode* added = rows->AddChild( "kind", GUCEF_DATATYPE_OBJECT );
            added->SetAttribute( "kind", "sound-tweak" );
            added->SetAttribute( "tier", "intermediate" );
            added->SetAttribute( "placement", "{stem}.sound.json" );
            added->SetAttribute( "effect", "reimport" );
            added->SetAttribute( "authoredInput", true );
            CDataNode* narrowed = rows->AddChild( "kind", GUCEF_DATATYPE_OBJECT );
            narrowed->SetAttribute( "kind", "texture-replacement" );
            narrowed->SetAttribute( "maxBytes", (UInt64) 1048576 );
            CString::StringVector pngOnly( 1, "*.png" );
            narrowed->SetValuesOfChildByName( "patterns", pngOnly );
            CString problem;
            ASSERT_TRUE( table.ApplyConfiguration( configuration, problem ) && problem.IsNULLOrEmpty() );
            ASSERT_TRUE( 13 == table.GetKinds().size() && GUCEF_NULL != table.Find( "sound-tweak" ) && table.IsAuthoredInput( "a/model.sound.json" ) );
            const CAssetAdjustmentKind* texture = table.Find( "texture-replacement" );
            ASSERT_TRUE( GUCEF_NULL != texture && 1048576 == texture->maxBytes && 1 == texture->patterns.size() && "intermediate" == texture->tier );

            // a tier change is refused and the table stays as it was
            CDataNode refused( "revisions", GUCEF_DATATYPE_OBJECT );
            CDataNode* refusedRows = refused.AddChild( "kinds", GUCEF_DATATYPE_ARRAY );
            CDataNode* anotherNew = refusedRows->AddChild( "kind", GUCEF_DATATYPE_OBJECT );
            anotherNew->SetAttribute( "kind", "late-kind" );
            anotherNew->SetAttribute( "tier", "intermediate" );
            anotherNew->SetAttribute( "placement", "{stem}.late.json" );
            anotherNew->SetAttribute( "effect", "recook" );
            CDataNode* tierChange = refusedRows->AddChild( "kind", GUCEF_DATATYPE_OBJECT );
            tierChange->SetAttribute( "kind", "rig-edit" );
            tierChange->SetAttribute( "tier", "target" );
            ASSERT_TRUE( !table.ApplyConfiguration( refused, problem ) && !problem.IsNULLOrEmpty() );
            ASSERT_TRUE( 13 == table.GetKinds().size() && GUCEF_NULL == table.Find( "late-kind" ) && "intermediate" == table.Find( "rig-edit" )->tier );

            // an invalid new row
            CDataNode invalid( "revisions", GUCEF_DATATYPE_OBJECT );
            CDataNode* invalidRow = invalid.AddChild( "kinds", GUCEF_DATATYPE_ARRAY )->AddChild( "kind", GUCEF_DATATYPE_OBJECT );
            invalidRow->SetAttribute( "kind", "bad-kind" );
            invalidRow->SetAttribute( "tier", "target" );
            invalidRow->SetAttribute( "placement", "{name}.x" );
            invalidRow->SetAttribute( "effect", "overlay" );
            ASSERT_TRUE( !table.ApplyConfiguration( invalid, problem ) && GUCEF_NULL == table.Find( "bad-kind" ) );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END;

    GUCEF_TESTFW_TESTCASE( "Target table: the built-in targets, the areas of the layout and a configuration" )
        try
        {
            const CAssetTargetTable& targets = CAssetStoreGlobal::Instance()->GetTargetTable();
            ASSERT_TRUE( 2 == targets.GetTargets().size() && "ogre" == CAssetTargetTable::DefaultTargetId );
            const CAssetTarget* ogre = targets.Find( "ogre" );
            ASSERT_TRUE( GUCEF_NULL != ogre && ogre->enabled && "gucef-ogre3d" == ogre->area && "assetcookerOGRE" == ogre->cookerId );
            const CAssetTarget* ogreNext = targets.Find( "ogrenext" );
            ASSERT_TRUE( GUCEF_NULL != ogreNext && !ogreNext->enabled && "gucef-ogrenext" == ogreNext->area );

            // the layout: the default target is the cooked area as before, a disabled target has no area
            ASSERT_TRUE( CPackStorageLayout::CookedArea == CPackStorageLayout::GetDefaultTargetArea() && "gucef-ogre3d" == CPackStorageLayout::GetTargetArea( "ogre" ) );
            ASSERT_TRUE( CPackStorageLayout::GetTargetArea( "ogrenext" ).IsNULLOrEmpty() && !CPackStorageLayout::IsAreaName( "gucef-ogrenext" ) );
            ASSERT_TRUE( !CPackStorageLayout::IsAreaName( CPackStorageLayout::RevisionsArea ) && !CPackStorageLayout::IsAreaName( CPackStorageLayout::GenerationsArea ) && !CPackStorageLayout::IsAreaName( CPackStorageLayout::ProjectsArea ) );
            CString::StringVector areas;
            CPackStorageLayout::GetTargetAreas( areas );
            ASSERT_TRUE( 1 == areas.size() && "gucef-ogre3d" == areas[ 0 ] );
            const CPackStorageLayout layout( CPackStorageLayout::MakeRootPath( "disk/My Pack" ) );
            ASSERT_TRUE( layout.GetCookedFolder( "root", "desktop", "ogre" ) == layout.GetCookedFolder( "root", "desktop" ) && "root/gucef-ogre3d/disk/My Pack" == layout.GetCookedFolder( "root", "desktop" ) );
            ASSERT_TRUE( layout.GetCookedFolder( "root", "desktop", "ogrenext" ).IsNULLOrEmpty() && "gucef-ogre3d" == layout.GetCookedPrefix( "desktop", "ogre" ) );
            const CPackStorageLayout legacy( "packs/disk/Old" );
            ASSERT_TRUE( "converted/desktop" == legacy.GetCookedPrefix( "desktop", "ogre" ) && legacy.GetCookedPrefix( "desktop", "ogrenext" ).IsNULLOrEmpty() && legacy.GetRevisionsFolder( "root" ).IsNULLOrEmpty() );

            // a configuration enables a target, adds one, and cannot move an area
            CAssetTargetTable table;
            table.LoadBuiltIn();
            CDataNode configuration( "revisions", GUCEF_DATATYPE_OBJECT );
            CDataNode* rows = configuration.AddChild( "targets", GUCEF_DATATYPE_ARRAY );
            CDataNode* enable = rows->AddChild( "target", GUCEF_DATATYPE_OBJECT );
            enable->SetAttribute( "targetId", "ogrenext" );
            enable->SetAttribute( "enabled", true );
            CDataNode* added = rows->AddChild( "target", GUCEF_DATATYPE_OBJECT );
            added->SetAttribute( "targetId", "godot" );
            added->SetAttribute( "area", "gucef-godot" );
            added->SetAttribute( "cookerId", "assetcookerGODOT" );
            added->SetAttribute( "enabled", true );
            CString problem;
            ASSERT_TRUE( table.ApplyConfiguration( configuration, problem ) );
            ASSERT_TRUE( 3 == table.GetTargets().size() && "gucef-ogrenext" == table.GetEnabledArea( "ogrenext" ) && table.IsEnabledTargetArea( "gucef-godot" ) );
            CDataNode moved( "revisions", GUCEF_DATATYPE_OBJECT );
            CDataNode* move = moved.AddChild( "targets", GUCEF_DATATYPE_ARRAY )->AddChild( "target", GUCEF_DATATYPE_OBJECT );
            move->SetAttribute( "targetId", "ogre" );
            move->SetAttribute( "area", "elsewhere" );
            ASSERT_TRUE( !table.ApplyConfiguration( moved, problem ) && "gucef-ogre3d" == table.GetEnabledArea( "ogre" ) );
            CDataNode reserved( "revisions", GUCEF_DATATYPE_OBJECT );
            CDataNode* original = reserved.AddChild( "targets", GUCEF_DATATYPE_ARRAY )->AddChild( "target", GUCEF_DATATYPE_OBJECT );
            original->SetAttribute( "targetId", "evil" );
            original->SetAttribute( "area", "original" );
            original->SetAttribute( "cookerId", "x" );
            ASSERT_TRUE( !table.ApplyConfiguration( reserved, problem ) && GUCEF_NULL == table.Find( "evil" ) );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END;

    GUCEF_TESTFW_TESTCASE( "Value classes: entries, revisions and sets read back what they wrote; set ids and notes" )
        try
        {
            CAssetRevision revision = MakeRevision( "as0123456789abcdef0123", "Meshes/SM_Sword.fbx", 3, 2 );
            revision.packId = "pk1";
            revision.setId = "rs0123456789abcdef0123";
            revision.revertsTo = 1;
            revision.createdUtcMs = 42;
            revision.entries.push_back( MakeEntry( CString::Empty, "rig-edit", "intermediate", CString::Empty, "SM_Sword.rigedit.json", "{}" ) );
            CAssetRevisionEntry overlay = MakeEntry( CString::Empty, "ogre-material", "target", "ogre", "a.material", "material a {}" );
            overlay.baseDigest = Sha256Of( BytesOf( "cooked base" ) );
            overlay.overlayState = CAssetRevisionEntry::OverlayNeedsReview;
            revision.entries.push_back( overlay );
            CAssetRevisionEntry removal;
            removal.kind = "clip";
            removal.tier = "intermediate";
            removal.relativePath = "SM_Sword.authored-clips/walk.gucanim";
            removal.removes = true;
            revision.entries.push_back( removal );
            ASSERT_TRUE( "intermediate/SM_Sword.rigedit.json" == revision.entries[ 0 ].GetEntryKey() && "target/ogre/a.material" == overlay.GetEntryKey() );
            ASSERT_TRUE( revision.HasContent() && revision.GetTotalBytes() == revision.entries[ 0 ].sizeBytes + overlay.sizeBytes );

            CDataNode node;
            ASSERT_TRUE( revision.Serialize( node, CDataNodeSerializableSettings() ) );
            CString json;
            ASSERT_TRUE( CAssetStoreJson::ToText( node, json ) );
            CDataNode parsed;
            CAssetRevision readBack;
            ASSERT_TRUE( CAssetStoreJson::FromText( json, parsed ) && readBack.Deserialize( parsed, CDataNodeSerializableSettings() ) );
            ASSERT_TRUE( readBack.assetId == revision.assetId && readBack.assetPath == revision.assetPath && 3 == readBack.revision && 2 == readBack.parentRevision && 1 == readBack.revertsTo );
            ASSERT_TRUE( 3 == readBack.entries.size() && readBack.entries[ 2 ].removes && !readBack.entries[ 0 ].removes );
            const CAssetRevisionEntry* readOverlay = readBack.FindEntry( "target/ogre/a.material" );
            ASSERT_TRUE( GUCEF_NULL != readOverlay && "assetcookerOGRE" == readOverlay->cookerId && 6 == readOverlay->cookerVersion && overlay.baseDigest == readOverlay->baseDigest &&
                         CAssetRevisionEntry::OverlayNeedsReview == readOverlay->overlayState && overlay.sha256 == readOverlay->sha256 && overlay.sizeBytes == readOverlay->sizeBytes );

            CAssetRevisionSet set = MakeSet( "pk1", 1000, CAssetRevisionSet::StateApplied );
            set.groupId = "group-1";
            set.kind = CAssetRevisionSet::KindMakeCurrent;
            set.baseRevisions[ "a1" ] = 2;
            set.revisions[ "a1" ] = 3;
            set.assetPaths[ "a1" ] = "Meshes/a.fbx";
            set.needsReviewAssets.insert( "a1" );
            set.notes = "line one\nline two \xC3\xA9";
            CDataNode setNode;
            ASSERT_TRUE( set.Serialize( setNode, CDataNodeSerializableSettings() ) && CAssetStoreJson::ToText( setNode, json ) );
            CDataNode setParsed;
            CAssetRevisionSet setBack;
            ASSERT_TRUE( CAssetStoreJson::FromText( json, setParsed ) && setBack.Deserialize( setParsed, CDataNodeSerializableSettings() ) );
            ASSERT_TRUE( setBack.setId == set.setId && "group-1" == setBack.groupId && CAssetRevisionSet::KindMakeCurrent == setBack.kind && set.notes == setBack.notes );
            ASSERT_TRUE( 2 == setBack.baseRevisions[ "a1" ] && 3 == setBack.revisions[ "a1" ] && "Meshes/a.fbx" == setBack.assetPaths[ "a1" ] && 1 == setBack.needsReviewAssets.size() );

            // set ids
            ASSERT_TRUE( CAssetRevisionSet::IsValidSetId( set.setId ) && set.setId != CAssetRevisionSet::MakeSetId( "pk1", 1000 ) );
            ASSERT_TRUE( !CAssetRevisionSet::IsValidSetId( "rs0123" ) && !CAssetRevisionSet::IsValidSetId( "rs0123456789ABCDEF0123" ) && !CAssetRevisionSet::IsValidSetId( "../0123456789abcdef0123" ) );

            // notes: control characters other than line feed and tab go; empty and too long are refused; the limit is in bytes
            CString cleaned, problem;
            ASSERT_TRUE( CAssetRevisionSet::CleanNotes( "fixed\x01 the\ttail\n\x7F", cleaned, problem ) && "fixed the\ttail\n" == cleaned );
            ASSERT_TRUE( !CAssetRevisionSet::CleanNotes( " \n\t\x02", cleaned, problem ) && !problem.IsNULLOrEmpty() );
            CString longNotes;
            for ( UInt32 i=0; i<2001; ++i )
                longNotes += "\xC3\xA9";
            ASSERT_TRUE( 2001 == longNotes.Length() && !CAssetRevisionSet::CleanNotes( longNotes, cleaned, problem ) );
            ASSERT_TRUE( CAssetRevisionSet::CleanNotes( longNotes.CutChars( 1, false ), cleaned, problem ) && 4000 == cleaned.ByteSize() - 1 );

            // store names
            ASSERT_TRUE( "r0003.json" == CAssetRevisionStore::MakeRevisionFileName( 3 ) && "r12345.json" == CAssetRevisionStore::MakeRevisionFileName( 12345 ) );
            ASSERT_TRUE( CAssetRevisionStore::IsValidDigest( overlay.sha256 ) && !CAssetRevisionStore::IsValidDigest( "ABC" ) );
            ASSERT_TRUE( "SM_Sword" == CAssetRevisionWriter::GetAssetStem( "Meshes/SM_Sword.fbx" ) && "worm" == CAssetRevisionWriter::GetAssetStem( "a/b.zip/worm" ) );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END;

    GUCEF_TESTFW_TESTCASE( "Revision states follow the change sets in the order of their creation" )
        try
        {
            CAssetRevisionRecords::TSetVector sets;
            CAssetRevisionRecords::TRevisionVector revisions;
            CAssetRevisionSet s1 = MakeSet( "pk", 100, CAssetRevisionSet::StateApplied );
            s1.revisions[ "a1" ] = 1;
            CAssetRevisionSet s2 = MakeSet( "pk", 200, CAssetRevisionSet::StateApplied );
            s2.revisions[ "a1" ] = 2;
            s2.revisions[ "a2" ] = 1;
            s2.needsReviewAssets.insert( "a2" );
            CAssetRevisionSet s3 = MakeSet( "pk", 300, CAssetRevisionSet::StateFailed );
            s3.revisions[ "a1" ] = 3;
            CAssetRevisionSet s4 = MakeSet( "pk", 400, CAssetRevisionSet::StatePending );
            s4.revisions[ "a2" ] = 2;
            sets.push_back( s4 );
            sets.push_back( s2 );
            sets.push_back( s3 );
            sets.push_back( s1 );
            const CAssetRevisionSet* order[] = { &s1, &s2, &s3, &s4 };
            const char* assetsOf[] = { "a1", "a1", "a2", "a1", "a2" };
            const Int64 numbers[] = { 1, 2, 1, 3, 2 };
            const UInt32 setOf[] = { 0, 1, 1, 2, 3 };
            for ( UInt32 r=0; r<5; ++r )
            {
                CAssetRevision revision = MakeRevision( assetsOf[ r ], CString( "Meshes/" ) + assetsOf[ r ] + ".fbx", numbers[ r ], numbers[ r ] - 1 );
                revision.setId = order[ setOf[ r ] ]->setId;
                revision.entries.push_back( MakeEntry( CString::Empty, "rig-edit", "intermediate", CString::Empty, CString( assetsOf[ r ] ) + ".rigedit.json", "{}" ) );
                revisions.push_back( revision );
            }
            CAssetRevision orphan = MakeRevision( "a3", "Meshes/a3.fbx", 1, 0 );
            orphan.setId = "rs0000000000000000ffff";
            revisions.push_back( orphan );

            CAssetCatalogue::TRowVector assetRows;
            CAssetCatalogue::TRowVector packRows;
            CAssetRevisionRecords::DeriveStates( "pk", sets, revisions, 5000, assetRows, packRows );
            ASSERT_TRUE( sets[ 0 ].setId == s1.setId && sets[ 3 ].setId == s4.setId );
            ASSERT_TRUE( CAssetRevision::StateSuperseded == FindRevision( revisions, "a1", 1 )->state && CAssetRevision::StateCurrent == FindRevision( revisions, "a1", 2 )->state );
            ASSERT_TRUE( CAssetRevision::StateFailed == FindRevision( revisions, "a1", 3 )->state && CAssetRevision::StateNeedsReview == FindRevision( revisions, "a2", 1 )->state );
            ASSERT_TRUE( CAssetRevision::StatePending == FindRevision( revisions, "a2", 2 )->state && CAssetRevision::StateFailed == FindRevision( revisions, "a3", 1 )->state );
            ASSERT_TRUE( 3 == assetRows.size() && 1 == packRows.size() );
            const CAssetCatalogue::TRow* a1 = FindRow( assetRows, "asset_id", "a1" );
            const CAssetCatalogue::TRow* a2 = FindRow( assetRows, "asset_id", "a2" );
            const CAssetCatalogue::TRow* a3 = FindRow( assetRows, "asset_id", "a3" );
            ASSERT_TRUE( GUCEF_NULL != a1 && 2 == CAssetCatalogue::GetInt( *a1, "current_revision" ) && 3 == CAssetCatalogue::GetInt( *a1, "latest_revision" ) && 3 == CAssetCatalogue::GetInt( *a1, "revision_count" ) && CAssetCatalogue::GetBool( *a1, "adjusted" ) );
            ASSERT_TRUE( GUCEF_NULL != a2 && 1 == CAssetCatalogue::GetInt( *a2, "current_revision" ) && CAssetCatalogue::GetBool( *a2, "needs_review" ) && CAssetCatalogue::GetBool( *a2, "adjusted" ) );
            ASSERT_TRUE( GUCEF_NULL != a3 && 0 == CAssetCatalogue::GetInt( *a3, "current_revision", -1 ) && !CAssetCatalogue::GetBool( *a3, "adjusted" ) );
            ASSERT_TRUE( 2 == CAssetCatalogue::GetInt( packRows[ 0 ], "adjusted_assets" ) && 1 == CAssetCatalogue::GetInt( packRows[ 0 ], "needs_review_assets" ) && 4 == CAssetCatalogue::GetInt( packRows[ 0 ], "set_count" ) );
            ASSERT_TRUE( s4.setId == CAssetCatalogue::GetText( packRows[ 0 ], "latest_set_id" ) );

            // a later make-current of revision 0 for a1: no entries, current without adjusting
            CAssetRevisionSet s5 = MakeSet( "pk", 500, CAssetRevisionSet::StateApplied );
            s5.kind = CAssetRevisionSet::KindMakeCurrent;
            s5.revisions[ "a1" ] = 4;
            sets.push_back( s5 );
            CAssetRevision back = MakeRevision( "a1", "Meshes/a1.fbx", 4, 2 );
            back.setId = s5.setId;
            back.revertsTo = 0;
            revisions.push_back( back );
            CAssetRevisionRecords::DeriveStates( "pk", sets, revisions, 6000, assetRows, packRows );
            a1 = FindRow( assetRows, "asset_id", "a1" );
            ASSERT_TRUE( GUCEF_NULL != a1 && 4 == CAssetCatalogue::GetInt( *a1, "current_revision" ) && !CAssetCatalogue::GetBool( *a1, "adjusted" ) );
            ASSERT_TRUE( CAssetRevision::StateSuperseded == FindRevision( revisions, "a1", 2 )->state && CAssetRevision::StateCurrent == FindRevision( revisions, "a1", 4 )->state );
            ASSERT_TRUE( 1 == CAssetCatalogue::GetInt( packRows[ 0 ], "adjusted_assets" ) );

            // the order of application decides, not the clock: a set created "earlier" that was applied later is current
            for ( size_t s=0; s<sets.size(); ++s )
                if ( CAssetRevisionSet::StateApplied == sets[ s ].state )
                    sets[ s ].appliedSequence = sets[ s ].setId == s5.setId ? 2 : 1;
            CAssetRevisionSet s6 = MakeSet( "pk", 50, CAssetRevisionSet::StateApplied );
            s6.revisions[ "a1" ] = 5;
            s6.appliedSequence = 3;
            sets.push_back( s6 );
            CAssetRevision late = MakeRevision( "a1", "Meshes/a1.fbx", 5, 4 );
            late.setId = s6.setId;
            late.entries.push_back( MakeEntry( CString::Empty, "rig-edit", "intermediate", CString::Empty, "a1.rigedit.json", "{ \"late\": true }" ) );
            revisions.push_back( late );
            ASSERT_TRUE( CAssetRevisionSet::IsAppliedBefore( s5, s6 ) && !CAssetRevisionSet::IsAppliedBefore( s6, s5 ) );
            CAssetRevisionRecords::DeriveStates( "pk", sets, revisions, 6500, assetRows, packRows );
            a1 = FindRow( assetRows, "asset_id", "a1" );
            ASSERT_TRUE( GUCEF_NULL != a1 && 5 == CAssetCatalogue::GetInt( *a1, "current_revision" ) && CAssetCatalogue::GetBool( *a1, "adjusted" ) );
            ASSERT_TRUE( CAssetRevision::StateSuperseded == FindRevision( revisions, "a1", 4 )->state );

            // history entry: the notes by their digest only
            CAssetCatalogue::TRow history;
            CAssetRevisionRecords::MakeHistoryRow( s2, CAssetRevisionRecords::OriginPublish, 7000, history );
            const CString policy = CAssetCatalogue::GetText( history, "policy" );
            ASSERT_TRUE( CAssetRevisionRecords::OriginPublish == CAssetCatalogue::GetText( history, "origin" ) && 0 <= policy.HasSubstr( "set=" + s2.setId ) );
            ASSERT_TRUE( 0 > policy.HasSubstr( "test notes" ) && 0 <= policy.HasSubstr( "notesSha256=" + Sha256Of( BytesOf( "test notes" ) ) ) );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END;
}

/*-------------------------------------------------------------------------*/

void
PerformRevisionVfsTablesTests( void )
{
    GUCEF_TESTFW_SUITE_SCOPE( "RevisionsVfsTables" );

    SRevisionFixture fixture;
    fixture.label = "rv_vfstables";
    fixture.base = "astest/rv_vfstables";
    MountFreshDirectory( "rv_vfstables_catalogue", "astest/rv_vfstables/catalogue" );
    fixture.database.backendName = "vfstables";
    fixture.database.database = "astest/rv_vfstables/catalogue/db";
    fixture.database.backendOptions.SetAllowMultipleValues( false );
    fixture.database.backendOptions.Set( "syncWrites", CVariant( "false" ) );
    RunRevisionSuite( fixture );
    UnmountDirectory( "rv_vfstables_catalogue" );
}

/*-------------------------------------------------------------------------*/

void
PerformRevisionPostgreSqlTests( void )
{
    GUCEF_TESTFW_SUITE_SCOPE( "RevisionsPostgreSql" );

    CString connectionString;
    if ( !GetPostgreSqlConnectionString( connectionString ) )
    {
        GUCEF_LOG( LOGLEVEL_IMPORTANT, "RevisionsPostgreSql: GUCEF_TEST_POSTGRESQL is not set, the PostgreSQL tests are skipped" );
        GUCEF_TESTFW_TESTCASE( "PostgreSQL: the asset revisions against a PostgreSQL test database" )
            GUCEF_TESTFW_SKIP( "GUCEF_TEST_POSTGRESQL is not set" );
        GUCEF_TESTFW_TESTCASE_END;
        return;
    }
    CString reachReason;
    if ( !IsPostgreSqlReachable( connectionString, reachReason ) )
    {
        GUCEF_TESTFW_TESTCASE( "PostgreSQL: the test database can be reached" )
            try
            {
                ASSERT_TRUE( reachReason.IsNULLOrEmpty() );
            }
            catch ( ... )
            {
                ERRORHERE;
            }
        GUCEF_TESTFW_TESTCASE_END;
        return;
    }

    SRevisionFixture fixture;
    fixture.label = "rv_postgresql";
    fixture.base = "astest/rv_postgresql";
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
    GUCEF_LOG( LOGLEVEL_NORMAL, "RevisionsPostgreSql: testing in schema \"" << schema << "\"" );
    RunRevisionSuite( fixture );

    GUCEF_TESTFW_TESTCASE( "PostgreSQL: the schema of the revision run is dropped" )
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
