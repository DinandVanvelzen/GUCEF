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
#include <string.h>
#include <algorithm>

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

#include <math.h>
#include "gucefASSETSTORE.h"
#include "gucefASSETSTORE_CPrimaryAssetStore.h"
#include "gucefASSETSTORE_CAssetPackIndexLoader.h"
#include "gucefASSETSTORE_CAssetClipRecords.h"
#include "AssetConverterLib.h"
#include "AssetConverterLib_CPackIndexReader.h"
#include "AssetConverterLib_CPackIndexDocument.h"
#include "AssetStoreConverterHook.h"
#include "dbpluginPOSTGRESQL_CPostgreSqlClient.h"
#include "dbpluginPOSTGRESQL_CPostgreSqlConnection.h"
#include "dbpluginPOSTGRESQL_CPostgreSqlSql.h"
#include "dbpluginPOSTGRESQL_CPostgreSqlSettings.h"
#ifndef TESTHOOKSUPPORT_H
#include "TestHookSupport.h"
#define TESTHOOKSUPPORT_H
#endif /* TESTHOOKSUPPORT_H ? */

#include "TestHookPackIndex.h"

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

struct SHookIndexFixture
{
    CString label;
    CString base;
    COMCORE::CDatabaseClientSettings database;
    AUTH::ICredentialStore* credentials;

    SHookIndexFixture( void ) : label(), base(), database(), credentials( GUCEF_NULL ) {}
};

CPrimaryAssetStoreSettings
MakeIndexSettings( const SHookIndexFixture& fixture )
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
Ingest( CPrimaryAssetStore& store, const CString& folder, const CString& keep, CAssetIngestResult& result )
{
    CAssetIngestRequest request;
    request.sourceId = "disk";
    request.contentPath = folder;
    request.keep = keep;
    return store.Ingest( request, result );
}

UInt64
CountRows( CPrimaryAssetStore& store, const CString& table )
{
    CAssetCatalogue::TRowVector rows;
    store.GetCatalogue().SelectAll( table, rows );
    return rows.size();
}

CString
SnapshotOf( CPrimaryAssetStore& store, const CString& packId )
{
    CString text;
    TAssetPackResourceVector resources;
    if ( ASSETSTORE_STATUS_OK != store.GetPackIndexResources( packId, CString::Empty, CString::Empty, resources ) )
        return "failed";
    for ( size_t r=0; r<resources.size(); ++r )
        text += resources[ r ].resourceId + "|" + resources[ r ].groupId + "|" + resources[ r ].subGroup + "|" + resources[ r ].path + "|" + resources[ r ].assetId + "\n";
    TAssetPackGroupVector groups;
    store.GetPackIndexGroups( packId, groups );
    for ( size_t g=0; g<groups.size(); ++g )
        text += "G:" + groups[ g ].groupId + "/" + groups[ g ].subGroup + "=" + UInt64ToString( groups[ g ].resourceCount ) + "\n";
    return text;
}

/** The folder of the index of a pack: the folder of its manifest */
CString
FolderOfManifest( const CString& manifestPath )
{
    const Int32 slash = manifestPath.HasChar( '/', false );
    return slash < 0 ? CString::Empty : manifestPath.SubstrToIndex( (UInt32) slash, true );
}

}

namespace HOOKTEST {

/** Appends the values to a little endian buffer */
void
AddValues( GUCEF::vector< UInt8 >& binary, const Float32* values, UInt32 count )
{
    for ( UInt32 i=0; i<count; ++i )
    {
        UInt32 bits = 0;
        memcpy( &bits, &values[ i ], 4 );
        for ( UInt32 b=0; b<4; ++b )
            binary.push_back( static_cast< UInt8 >( ( bits >> ( 8 * b ) ) & 0xFF ) );
    }
}

void
AddJoint( CString& nodes, CString::StringVector& children, GUCEF::vector< Float32 >& world, const char* prefix, const char* name, Int32 parent, Float32 x, Float32 y, Float32 z )
{
    const UInt32 node = static_cast< UInt32 >( children.size() );
    Float32 at[ 3 ] = { x, y, z };
    if ( parent >= 0 )
    {
        for ( UInt32 a=0; a<3; ++a )
            at[ a ] += world[ 3 * parent + a ];
        CString& list = children[ parent ];
        list += ( list.IsNULLOrEmpty() ? CString::Empty : CString( ", " ) ) + CORE::ToString( node );
    }
    world.insert( world.end(), at, at + 3 );
    children.push_back( CString::Empty );
    // the prefix "*" names the joints without any word a rig profile knows: "j<index>"
    const CString jointName = 0 == strncmp( prefix, "*", 1 ) ? "j" + CORE::ToString( node ) : CString( prefix ) + name;
    nodes += CString( node > 0 ? "\n" : "" ) + "\"name\": \"" + jointName + "\", \"translation\": [ " + CORE::ToString( x ) + ", " + CORE::ToString( y ) + ", " + CORE::ToString( z ) + " ]";
}

/**
 *  A skinned humanoid in metres with the bone names of the Unity humanoid and one animation "Run_Forward" that swings a leg
 *  and carries the hips forward, as a glTF file with its buffer beside it. Synthetic: made here, no content of anybody
 */
bool
WriteSkinnedGltfPack( const CString& folder, const CString& title, const CString& licenceJson, const CString& bonePrefix, const CString& animationName, Float32 swing )
{
    CString nodes;
    CString::StringVector children;
    GUCEF::vector< Float32 > world;
    AddJoint( nodes, children, world, bonePrefix.C_String(), "Hips", -1, 0.0f, 1.0f, 0.0f );
    AddJoint( nodes, children, world, bonePrefix.C_String(), "Spine", 0, 0.0f, 0.1f, 0.0f );
    AddJoint( nodes, children, world, bonePrefix.C_String(), "Chest", 1, 0.0f, 0.15f, 0.0f );
    AddJoint( nodes, children, world, bonePrefix.C_String(), "Neck", 2, 0.0f, 0.25f, 0.0f );
    AddJoint( nodes, children, world, bonePrefix.C_String(), "Head", 3, 0.0f, 0.1f, 0.0f );
    UInt32 leftLeg = 0;
    for ( Int32 side=1; side>=-1; side-=2 )
    {
        const CString sidePrefix = bonePrefix + ( side > 0 ? "Left" : "Right" );
        const char* prefix = sidePrefix.C_String();
        Int32 at = static_cast< Int32 >( children.size() );
        AddJoint( nodes, children, world, prefix, "Shoulder", 2, 0.05f * side, 0.2f, 0.0f );
        AddJoint( nodes, children, world, prefix, "UpperArm", at, 0.1f * side, 0.0f, 0.0f );
        AddJoint( nodes, children, world, prefix, "LowerArm", at + 1, 0.28f * side, 0.0f, 0.0f );
        AddJoint( nodes, children, world, prefix, "Hand", at + 2, 0.26f * side, 0.0f, 0.0f );
        at = static_cast< Int32 >( children.size() );
        if ( side > 0 )
            leftLeg = static_cast< UInt32 >( at );
        AddJoint( nodes, children, world, prefix, "UpperLeg", 0, 0.09f * side, -0.05f, 0.0f );
        AddJoint( nodes, children, world, prefix, "LowerLeg", at, 0.0f, -0.45f, 0.0f );
        AddJoint( nodes, children, world, prefix, "Foot", at + 1, 0.0f, -0.45f, 0.0f );
        AddJoint( nodes, children, world, prefix, "Toes", at + 2, 0.0f, -0.05f, 0.12f );
    }
    const UInt32 joints = static_cast< UInt32 >( children.size() );

    GUCEF::vector< UInt8 > binary;
    const Float32 positions[ 9 ] = { 0.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 0.0f, 1.0f, 0.0f };
    AddValues( binary, positions, 9 );                      // 0, 36 bytes
    for ( UInt32 v=0; v<12; ++v )
        binary.push_back( 0 );                              // 36, 12 bytes: every vertex on the first joint
    for ( UInt32 v=0; v<3; ++v )
    {
        const Float32 weights[ 4 ] = { 1.0f, 0.0f, 0.0f, 0.0f };
        AddValues( binary, weights, 4 );                    // 48, 48 bytes
    }
    for ( UInt32 i=0; i<3; ++i )
    {
        binary.push_back( static_cast< UInt8 >( i ) );
        binary.push_back( 0 );                              // 96, 6 bytes
    }
    binary.push_back( 0 );
    binary.push_back( 0 );
    for ( UInt32 j=0; j<joints; ++j )                       // 104: the inverse binding matrices, column major
    {
        Float32 matrix[ 16 ] = { 1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 1 };
        for ( UInt32 a=0; a<3; ++a )
            matrix[ 12 + a ] = -world[ 3 * j + a ];
        AddValues( binary, matrix, 16 );
    }
    const UInt32 timesAt = static_cast< UInt32 >( binary.size() );
    const Float32 times[ 2 ] = { 0.0f, 1.0f };
    AddValues( binary, times, 2 );
    const Float32 rotations[ 8 ] = { 0.0f, 0.0f, 0.0f, 1.0f, (Float32) sin( swing * 0.5f ), 0.0f, 0.0f, (Float32) cos( swing * 0.5f ) };
    AddValues( binary, rotations, 8 );
    const Float32 moves[ 6 ] = { 0.0f, 1.0f, 0.0f, 0.0f, 1.0f, 1.5f };
    AddValues( binary, moves, 6 );

    CString json = "{ \"asset\": { \"version\": \"2.0\" }, \"scene\": 0, \"scenes\": [ { \"nodes\": [ 0, " + CORE::ToString( joints ) + " ] } ], \"nodes\": [ ";
    const CString::StringVector described = nodes.ParseElements( '\n', false );
    CString jointList;
    for ( UInt32 j=0; j<joints; ++j )
    {
        json += "{ " + described[ j ] + ( children[ j ].IsNULLOrEmpty() ? CString::Empty : ", \"children\": [ " + children[ j ] + " ]" ) + " }, ";
        jointList += ( j > 0 ? CString( ", " ) : CString::Empty ) + CORE::ToString( j );
    }
    const UInt32 matrixBytes = joints * 64;
    json += "{ \"name\": \"Body\", \"mesh\": 0, \"skin\": 0 } ],"
            " \"meshes\": [ { \"primitives\": [ { \"attributes\": { \"POSITION\": 0, \"JOINTS_0\": 1, \"WEIGHTS_0\": 2 }, \"indices\": 3 } ] } ],"
            " \"skins\": [ { \"name\": \"Rig\", \"joints\": [ " + jointList + " ], \"inverseBindMatrices\": 4 } ],"
            " \"animations\": [ { \"name\": \"" + animationName + "\", \"samplers\": [ { \"input\": 5, \"output\": 6 }, { \"input\": 5, \"output\": 7 } ],"
            " \"channels\": [ { \"sampler\": 0, \"target\": { \"node\": " + CORE::ToString( leftLeg ) + ", \"path\": \"rotation\" } }, { \"sampler\": 1, \"target\": { \"node\": 0, \"path\": \"translation\" } } ] } ],"
            " \"buffers\": [ { \"byteLength\": " + CORE::ToString( (UInt32) binary.size() ) + ", \"uri\": \"hero.bin\" } ],"
            " \"bufferViews\": [ { \"buffer\": 0, \"byteOffset\": 0, \"byteLength\": 36 }, { \"buffer\": 0, \"byteOffset\": 36, \"byteLength\": 12 },"
            " { \"buffer\": 0, \"byteOffset\": 48, \"byteLength\": 48 }, { \"buffer\": 0, \"byteOffset\": 96, \"byteLength\": 6 },"
            " { \"buffer\": 0, \"byteOffset\": 104, \"byteLength\": " + CORE::ToString( matrixBytes ) + " }, { \"buffer\": 0, \"byteOffset\": " + CORE::ToString( timesAt ) + ", \"byteLength\": 8 },"
            " { \"buffer\": 0, \"byteOffset\": " + CORE::ToString( timesAt + 8 ) + ", \"byteLength\": 32 }, { \"buffer\": 0, \"byteOffset\": " + CORE::ToString( timesAt + 40 ) + ", \"byteLength\": 24 } ],"
            " \"accessors\": [ { \"bufferView\": 0, \"componentType\": 5126, \"count\": 3, \"type\": \"VEC3\", \"min\": [ 0, 0, 0 ], \"max\": [ 1, 1, 0 ] },"
            " { \"bufferView\": 1, \"componentType\": 5121, \"count\": 3, \"type\": \"VEC4\" }, { \"bufferView\": 2, \"componentType\": 5126, \"count\": 3, \"type\": \"VEC4\" },"
            " { \"bufferView\": 3, \"componentType\": 5123, \"count\": 3, \"type\": \"SCALAR\" }, { \"bufferView\": 4, \"componentType\": 5126, \"count\": " + CORE::ToString( joints ) + ", \"type\": \"MAT4\" },"
            " { \"bufferView\": 5, \"componentType\": 5126, \"count\": 2, \"type\": \"SCALAR\", \"min\": [ 0 ], \"max\": [ 1 ] },"
            " { \"bufferView\": 6, \"componentType\": 5126, \"count\": 2, \"type\": \"VEC4\" }, { \"bufferView\": 7, \"componentType\": 5126, \"count\": 2, \"type\": \"VEC3\" } ] }";

    CDynamicBuffer buffer;
    buffer.CopyFrom( (UInt32) binary.size(), &binary[ 0 ] );
    return WriteVfsFile( folder + "/pack.json", "{ \"title\": \"" + title + "\", \"author\": \"Forge Works\", \"licence\": " + licenceJson + " }" ) &&
           WriteVfsFile( folder + "/Models/hero.bin", buffer ) && WriteVfsFile( folder + "/Models/hero.gltf", json );
}

}

namespace {

/** The one clip of a pack in the catalogue, found by a search for the kind with the text; false unless there is exactly one */
bool
FindClip( CPrimaryAssetStore& store, const CString& packId, const CString& text, CAssetSearchHit& hit )
{
    CAssetSearchQuery query;
    query.m_packIds.insert( packId );
    query.m_kinds.insert( CAssetClipRecords::Kind );
    query.m_text = text;
    CAssetSearchResultPage page;
    if ( ASSETSTORE_STATUS_OK != store.Search( query, page ) || 1 != page.m_hits.size() )
    {
        GUCEF_ERROR_LOG( LOGLEVEL_NORMAL, "TestHookPackIndex: " << page.m_hits.size() << " clips of pack " << packId );
        return false;
    }
    hit = page.m_hits[ 0 ];
    return true;
}

void
RunHookPackIndexSuite( SHookIndexFixture& fixture )
{
    VFS::CVFS& vfs = VFS::CVfsGlobal::Instance()->GetVfs();
    const CString& base = fixture.base;
    MountFreshDirectory( fixture.label + "_hpi_main", base + "/main" );
    MountFreshDirectory( fixture.label + "_hpi_source", base + "/source" );

    bool sourcesWritten = WriteGltfPack( base + "/source/Idx_Both", "Idx Both", "{ \"name\": \"CC BY 4.0\" }", 2 );
    sourcesWritten = WriteGltfPack( base + "/source/Idx_Only", "Idx Only", "{ \"name\": \"CC BY 4.0\" }", 3 ) && sourcesWritten;
    sourcesWritten = WriteGltfPack( base + "/source/Idx_NoLicence", "Idx No Licence", "{ \"name\": \"Standard Licence\", \"restrictions\": [ \"ueOnly\" ] }", 1 ) && sourcesWritten;
    sourcesWritten = WriteGltfPack( base + "/source/Idx_Learning", "Idx Learning", "{ \"name\": \"CC BY 4.0\", \"restrictions\": [ \"noMachineLearning\" ] }", 1 ) && sourcesWritten;

    CPrimaryAssetStore store;
    store.SetSettings( MakeIndexSettings( fixture ) );
    store.SetCredentialStore( fixture.credentials );
    CPipelineConverterHook hook;
    store.SetConverterHook( &hook );
    CString bothId, onlyId, noLicenceId, learningId;
    CString bothHash, onlyHash;

    GUCEF_TESTFW_TESTCASE( ( fixture.label + ": keep both: the document the converter wrote is loaded by the store at the ingest, and the converter reads what the store loaded" ).C_String() )
        try
        {
            ASSERT_TRUE( sourcesWritten && ASSETSTORE_STATUS_OK == store.Open() );
            CAssetIngestResult result;
            ASSERT_TRUE( ASSETSTORE_STATUS_OK == Ingest( store, base + "/source/Idx_Both", "both", result ) );
            bothId = result.packId;
            CAssetPackIndexInfo info;
            ASSERT_TRUE( ASSETSTORE_STATUS_OK == store.GetPackIndexInfo( bothId, true, info ) );
            ASSERT_TRUE( CAssetPackIndexInfo::StateLoaded == info.state && !info.stale );
            ASSERT_TRUE( info.hasManifest );
            ASSERT_TRUE( "AssetConverterLib" == info.manifest.FindChild( "producer" )->GetAttributeValueOrChildValueByName( "tool" ).AsString() );
            ASSERT_TRUE( info.documentPath == base + "/main/intermediate/disk/Idx_Both/pack-index.json" && vfs.FileExists( info.documentPath ) );
            ASSERT_TRUE( 4 == info.resourceCount );     // the two models, the picture and the descriptor of the pack, which is no asset
            bothHash = info.documentHash;

            // the reader of the converter reads the same document: the same resources with the same groups
            ASSETCONVERTER::CPackIndexReader reader;
            ASSETCONVERTER::CPackIndexDocument document;
            ASSERT_TRUE( ASSETCONVERTER::CPackIndexReader::RESULT_OK == reader.Read( FolderOfManifest( info.documentPath ), document ) );
            ASSERT_TRUE( 4 == document.resources.size() && document.documentHash == info.documentHash && document.producer.indexKey == info.indexKey );
            TAssetPackResourceVector rows;
            ASSERT_TRUE( ASSETSTORE_STATUS_OK == store.GetPackIndexResources( bothId, CString::Empty, CString::Empty, rows ) && 4 == rows.size() );
            TAssetRecordVector assets;
            ASSERT_TRUE( ASSETSTORE_STATUS_OK == store.GetAssets( bothId, assets ) && 3 == assets.size() );
            for ( size_t r=0; r<document.resources.size(); ++r )
            {
                const ASSETCONVERTER::CPackIndexResource& resource = document.resources[ r ];
                const CString id = CAssetPackIndexLoader::MakeResourceId( bothId, resource.path );
                CAssetPackResource row;
                ASSERT_TRUE( ASSETSTORE_STATUS_OK == store.GetPackIndexResource( id, row ) );
                ASSERT_TRUE( row.path == resource.path && row.kind == resource.kind && row.groupId == resource.group && row.subGroup == resource.subGroup );
                ASSERT_TRUE( row.format == resource.format && row.sizeBytes == resource.size && row.name == resource.name );
                // the files of the pack that the store holds as assets have the ids of the store; the descriptor of the pack is a resource and no asset
                bool isAsset = false;
                for ( size_t a=0; a<assets.size(); ++a )
                    isAsset = isAsset || assets[ a ].m_assetId == id;
                ASSERT_TRUE( isAsset == ( "pack.json" != resource.path ) );
                ASSERT_TRUE( isAsset ? row.assetId == id : row.assetId.IsNULLOrEmpty() );
            }
            // the group summaries of the document are those of the rows
            TAssetPackGroupVector groups;
            ASSERT_TRUE( ASSETSTORE_STATUS_OK == store.GetPackIndexGroups( bothId, groups ) );
            for ( size_t g=0; g<document.groups.size(); ++g )
            {
                bool found = false;
                for ( size_t r=0; r<groups.size(); ++r )
                    if ( groups[ r ].groupId == document.groups[ g ].id && groups[ r ].subGroup.IsNULLOrEmpty() )
                        found = groups[ r ].resourceCount == document.groups[ g ].count && groups[ r ].sizeBytes == document.groups[ g ].bytes;
                ASSERT_TRUE( found );
            }
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END;

    GUCEF_TESTFW_TESTCASE( ( fixture.label + ": relations: what the glTF importer resolved (the texture of each model) is in the document and in the relations of the catalogue; the companion files of a model hold its texture; a forced re-index and a derived index fill the relations again" ).C_String() )
        try
        {
            ASSERT_FALSE( bothId.IsNULLOrEmpty() );
            CAssetPackIndexInfo info;
            ASSERT_TRUE( ASSETSTORE_STATUS_OK == store.GetPackIndexInfo( bothId, false, info ) );
            ASSETCONVERTER::CPackIndexReader reader;
            ASSETCONVERTER::CPackIndexDocument document;
            ASSERT_TRUE( ASSETCONVERTER::CPackIndexReader::RESULT_OK == reader.Read( FolderOfManifest( info.documentPath ), document ) );
            const ASSETCONVERTER::CPackIndexResource* model = document.FindResourceByPath( "Models/SM_Tri_01.gltf" );
            ASSERT_TRUE( GUCEF_NULL != model );
            bool texture = false;
            for ( size_t r=0; GUCEF_NULL != model && r<model->refs.size(); ++r )
                if ( "usesTexture" == model->refs[ r ].kind && "Models/tex.png" == model->refs[ r ].path && "tex.png" == model->refs[ r ].via )
                    texture = true;
            ASSERT_TRUE( texture );

            const CString modelId = CAssetPackIndexLoader::MakeResourceId( bothId, "Models/SM_Tri_01.gltf" );
            const CString textureId = CAssetPackIndexLoader::MakeResourceId( bothId, "Models/tex.png" );
            CDataTableQuery query;
            query.WhereEquals( "from_asset", CVariant( modelId ) ).WhereEquals( "kind", CVariant( CString( "usesTexture" ) ) );
            CAssetCatalogue::TRowVector rows;
            ASSERT_TRUE( ASSETSTORE_STATUS_OK == store.GetCatalogue().Select( "relations", query, rows ) && 1 == rows.size() && textureId == CAssetCatalogue::GetText( rows[ 0 ], "to_asset" ) );
            TAssetFileRecordVector companions;
            UInt32 followed = 0;
            bool truncated = false;
            ASSERT_TRUE( ASSETSTORE_STATUS_OK == store.GetCompanionFiles( modelId, companions, followed, truncated ) && 1 == companions.size() && 1 == followed );
            ASSERT_TRUE( companions[ 0 ].path.EndsWith( "/Models/tex.png" ) && vfs.FileExists( companions[ 0 ].path ) );

            // a catalogue without the relations (a pack ingested before them): a forced re-index loads them from the document again
            ASSERT_TRUE( ASSETSTORE_STATUS_OK == store.GetCatalogue().DeleteWhereEquals( "relations", "pack_id", CVariant( bothId ) ) );
            ASSERT_TRUE( ASSETSTORE_STATUS_OK == store.GetCompanionFiles( modelId, companions, followed, truncated ) && companions.empty() && 0 == followed );
            CAssetPackIndexOptions reindex;
            reindex.force = true;
            reindex.reindex = true;
            CAssetPackIndexOutcome outcome;
            ASSERT_TRUE( ASSETSTORE_STATUS_OK == store.IndexPack( bothId, reindex, outcome ) );
            ASSERT_TRUE( ASSETSTORE_STATUS_OK == store.GetCompanionFiles( modelId, companions, followed, truncated ) && 1 == companions.size() );

            // derived from the catalogue (no file of the pack read) where the document is gone: the relations of the catalogue and the sidecars
            // of the intermediate are kept
            const CString documentPath = info.documentPath;
            ASSERT_TRUE( vfs.DeleteFile( documentPath, true ) );
            CAssetPackIndexOptions derive;
            derive.derive = true;
            derive.force = true;
            ASSERT_TRUE( ASSETSTORE_STATUS_OK == store.IndexPack( bothId, derive, outcome ) && outcome.derived );
            ASSERT_TRUE( ASSETSTORE_STATUS_OK == store.GetPackIndexInfo( bothId, false, info ) );
            ASSETCONVERTER::CPackIndexDocument derived;
            ASSERT_TRUE( ASSETCONVERTER::CPackIndexReader::RESULT_OK == reader.Read( FolderOfManifest( info.documentPath ), derived ) && derived.producer.derivedFromCatalogue );
            model = derived.FindResourceByPath( "Models/SM_Tri_01.gltf" );
            ASSERT_TRUE( GUCEF_NULL != model );
            texture = false;
            for ( size_t r=0; GUCEF_NULL != model && r<model->refs.size(); ++r )
                if ( "usesTexture" == model->refs[ r ].kind && "Models/tex.png" == model->refs[ r ].path )
                    texture = true;
            ASSERT_TRUE( texture );
            ASSERT_TRUE( ASSETSTORE_STATUS_OK == store.GetCompanionFiles( modelId, companions, followed, truncated ) && 1 == companions.size() );

            // and a derived index of a catalogue without relations takes them from the sidecars
            ASSERT_TRUE( ASSETSTORE_STATUS_OK == store.GetCatalogue().DeleteWhereEquals( "relations", "pack_id", CVariant( bothId ) ) );
            ASSERT_TRUE( vfs.DeleteFile( documentPath, true ) );
            ASSERT_TRUE( ASSETSTORE_STATUS_OK == store.IndexPack( bothId, derive, outcome ) && outcome.derived );
            ASSERT_TRUE( ASSETSTORE_STATUS_OK == store.GetCompanionFiles( modelId, companions, followed, truncated ) && 1 == companions.size() );

            // back to the document of the converter for the cases below
            ASSERT_TRUE( vfs.DeleteFile( documentPath, true ) );
            CAssetPackIndexOptions rebuild;
            rebuild.force = true;
            rebuild.reindex = true;
            ASSERT_TRUE( ASSETSTORE_STATUS_OK == store.IndexPack( bothId, rebuild, outcome ) );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END;

    GUCEF_TESTFW_TESTCASE( ( fixture.label + ": a pack without a document is indexed by the converter: once, the structure level, then the analysis level, a redo that gives the same document" ).C_String() )
        try
        {
            CAssetIngestResult result;
            ASSERT_TRUE( ASSETSTORE_STATUS_OK == Ingest( store, base + "/source/Idx_Only", "original", result ) );
            onlyId = result.packId;
            CAssetPackIndexInfo info;
            ASSERT_TRUE( ASSETSTORE_STATUS_NOT_FOUND == store.GetPackIndexInfo( onlyId, false, info ) );
            ASSERT_FALSE( vfs.FileExists( base + "/main/intermediate/disk/Idx_Only/pack-index.json" ) );

            CAssetPackIndexOutcome outcome;
            ASSERT_TRUE( ASSETSTORE_STATUS_OK == store.IndexPack( onlyId, CAssetPackIndexOptions(), outcome ) );
            ASSERT_TRUE( outcome.built && outcome.loaded && !outcome.reused && !outcome.derived && 5 == outcome.resourceCount );
            ASSERT_TRUE( vfs.FileExists( base + "/main/intermediate/disk/Idx_Only/pack-index.json" ) );
            ASSERT_TRUE( ASSETSTORE_STATUS_OK == store.GetPackIndexInfo( onlyId, true, info ) );
            ASSERT_TRUE( CAssetPackIndexInfo::StateLoaded == info.state && !info.stale && 5 == info.resourceCount && 1 == info.levels.size() && "structure" == info.levels[ 0 ] );
            onlyHash = info.documentHash;

            // work once: the document stands, the converter is not asked
            CAssetPackIndexOutcome again;
            ASSERT_TRUE( ASSETSTORE_STATUS_OK == store.IndexPack( onlyId, CAssetPackIndexOptions(), again ) );
            ASSERT_TRUE( again.reused && !again.built && !again.loaded );

            // the analysis level: the headers of the files, the statistics in the document
            CAssetPackIndexOptions analyse;
            analyse.analyse = true;
            analyse.reanalyse = true;
            CAssetPackIndexOutcome analysed;
            ASSERT_TRUE( ASSETSTORE_STATUS_OK == store.IndexPack( onlyId, analyse, analysed ) );
            ASSERT_TRUE( analysed.built && analysed.loaded );
            ASSERT_TRUE( ASSETSTORE_STATUS_OK == store.GetPackIndexInfo( onlyId, true, info ) && 2 == info.levels.size() && info.documentHash != onlyHash );
            ASSETCONVERTER::CPackIndexReader reader;
            ASSETCONVERTER::CPackIndexDocument document;
            ASSERT_TRUE( ASSETSTORE_STATUS_OK == store.GetPackIndexInfo( onlyId, false, info ) );
            ASSERT_TRUE( ASSETCONVERTER::CPackIndexReader::RESULT_OK == reader.Read( FolderOfManifest( info.documentPath ), document ) );
            const ASSETCONVERTER::CPackIndexResource* texture = document.FindResourceByPath( "Models/tex.png" );
            UInt64 width = 0;
            ASSERT_TRUE( GUCEF_NULL != texture && texture->GetStat( "width", width ) && 16 == width );
            TAssetPackResourceVector rows;
            ASSERT_TRUE( ASSETSTORE_STATUS_OK == store.GetPackIndexResources( onlyId, "textures", CString::Empty, rows ) && 1 == rows.size() && rows[ 0 ].analysed && "analysed" == rows[ 0 ].status );
            const CString analysedHash = info.documentHash;

            // the redo of the index: the converter regroups and gives the same document (the same inputs, the same bytes)
            CAssetPackIndexOptions redo;
            redo.reindex = true;
            redo.analyse = true;
            CAssetPackIndexOutcome regrouped;
            ASSERT_TRUE( ASSETSTORE_STATUS_OK == store.IndexPack( onlyId, redo, regrouped ) );
            ASSERT_TRUE( ASSETSTORE_STATUS_OK == store.GetPackIndexInfo( onlyId, false, info ) && analysedHash == info.documentHash );

            // the gate of the converter decides freshness: verify asks it, and a file that came into the pack makes the index stale
            CAssetPackIndexOptions verify;
            verify.verify = true;
            verify.analyse = true;
            CAssetPackIndexOutcome fresh;
            ASSERT_TRUE( ASSETSTORE_STATUS_OK == store.IndexPack( onlyId, verify, fresh ) && fresh.reused && !fresh.built && !fresh.loaded );
            ASSERT_TRUE( WriteVfsFile( base + "/main/original/disk/Idx_Only/Models/Extra.txt", CString( "an extra file" ) ) );
            CAssetPackIndexOutcome trusted;
            ASSERT_TRUE( ASSETSTORE_STATUS_OK == store.IndexPack( onlyId, CAssetPackIndexOptions(), trusted ) && trusted.reused && !trusted.built );
            ASSERT_TRUE( ASSETSTORE_STATUS_OK == store.GetPackIndexInfo( onlyId, false, info ) && 5 == info.resourceCount );
            CAssetPackIndexOutcome stale;
            ASSERT_TRUE( ASSETSTORE_STATUS_OK == store.IndexPack( onlyId, verify, stale ) && stale.built && stale.loaded && !stale.reused );
            ASSERT_TRUE( ASSETSTORE_STATUS_OK == store.GetPackIndexInfo( onlyId, false, info ) && 6 == info.resourceCount && analysedHash != info.documentHash );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END;

    GUCEF_TESTFW_TESTCASE( ( fixture.label + ": the licence flags of the pack are in the document; a pack the converter refuses is indexed all the same (the index is metadata); derived from the catalogue it reads no file" ).C_String() )
        try
        {
            CAssetIngestResult result;
            ASSERT_TRUE( ASSETSTORE_STATUS_OK == Ingest( store, base + "/source/Idx_Learning", "original", result ) );
            learningId = result.packId;
            CAssetPackIndexOutcome outcome;
            ASSERT_TRUE( ASSETSTORE_STATUS_OK == store.IndexPack( learningId, CAssetPackIndexOptions(), outcome ) && outcome.built );
            CAssetPackIndexInfo info;
            ASSERT_TRUE( ASSETSTORE_STATUS_OK == store.GetPackIndexInfo( learningId, true, info ) && info.HasLicenceRestriction( CAssetLicence::NoMachineLearning ) );

            // a licence that refuses: the conversion is refused, the index is made
            ASSERT_TRUE( ASSETSTORE_STATUS_OK == Ingest( store, base + "/source/Idx_NoLicence", "both", result ) );
            noLicenceId = result.packId;
            ASSERT_TRUE( ASSETSTORE_STATUS_NOT_FOUND == store.GetPackIndexInfo( noLicenceId, false, info ) );
            CAssetPackRecord pack;
            ASSERT_TRUE( ASSETSTORE_STATUS_OK == store.GetPack( noLicenceId, pack ) && ASSETPACK_STATE_CONVERSION_REFUSED == pack.m_state );
            CAssetPackIndexOptions derive;
            derive.derive = true;
            ASSERT_TRUE( ASSETSTORE_STATUS_OK == store.IndexPack( noLicenceId, derive, outcome ) && outcome.built && outcome.derived );
            ASSERT_TRUE( ASSETSTORE_STATUS_OK == store.GetPackIndexInfo( noLicenceId, true, info ) );
            ASSERT_TRUE( CAssetPackIndexInfo::StateLoaded == info.state && !info.stale && 2 == info.resourceCount );
            const CDataNode* producer = info.manifest.FindChild( "producer" );
            ASSERT_TRUE( GUCEF_NULL != producer && producer->GetAttributeValueOrChildValueByName( "derivedFromCatalogue" ).AsBool( false, true ) );
            // the converter reads the derived document: its hash is the canonical one
            ASSETCONVERTER::CPackIndexReader reader;
            ASSETCONVERTER::CPackIndexDocument document;
            ASSERT_TRUE( ASSETCONVERTER::CPackIndexReader::RESULT_OK == reader.Read( FolderOfManifest( info.documentPath ), document ) );
            ASSERT_TRUE( document.producer.derivedFromCatalogue && 2 == document.resources.size() && document.IsComplete() );
            TAssetRecordVector assets;
            ASSERT_TRUE( ASSETSTORE_STATUS_OK == store.GetAssets( noLicenceId, assets ) && 2 == assets.size() );
            for ( size_t r=0; r<document.resources.size(); ++r )
            {
                bool matches = false;
                for ( size_t a=0; a<assets.size(); ++a )
                    matches = matches || ( assets[ a ].m_assetId == CAssetPackIndexLoader::MakeResourceId( noLicenceId, document.resources[ r ].path ) && assets[ a ].m_digest == document.resources[ r ].digest );
                ASSERT_TRUE( matches );
            }
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END;

    GUCEF_TESTFW_TESTCASE( ( fixture.label + ": the rows are rebuilt from the documents the converter wrote, and the group filter finds the models" ).C_String() )
        try
        {
            CString::StringVector packIds;
            packIds.push_back( bothId );
            packIds.push_back( onlyId );
            packIds.push_back( learningId );
            packIds.push_back( noLicenceId );
            CString::StringVector snapshots;
            CAssetPackIndexLoader loader( store.GetCatalogue(), GUCEF_NULL );
            for ( size_t p=0; p<packIds.size(); ++p )
            {
                snapshots.push_back( SnapshotOf( store, packIds[ p ] ) );
                ASSERT_TRUE( ASSETSTORE_STATUS_OK == loader.Remove( packIds[ p ] ) );
            }
            ASSERT_TRUE( 0 == CountRows( store, "pack_indexes" ) && 0 == CountRows( store, "pack_resources" ) );
            CAssetPackIndexReport report;
            ASSERT_TRUE( ASSETSTORE_STATUS_OK == store.ReindexFromStorage( false, CAssetPackIndexOptions(), report ) );
            ASSERT_TRUE( 4 == report.packsSeen && 4 == report.packsLoaded && 0 == report.packsFailed && 0 == report.documentsWithoutPack );
            for ( size_t p=0; p<packIds.size(); ++p )
                ASSERT_TRUE( snapshots[ p ] == SnapshotOf( store, packIds[ p ] ) );

            // the models: the glTF files of the packs
            CAssetSearchQuery query;
            query.m_pageSize = 100;
            query.m_groups.insert( "static-models" );
            CAssetSearchResultPage page;
            ASSERT_TRUE( ASSETSTORE_STATUS_OK == store.Search( query, page ) && 7 == page.m_hits.size() );
            query.m_packIds.insert( onlyId );
            ASSERT_TRUE( ASSETSTORE_STATUS_OK == store.Search( query, page ) && 3 == page.m_hits.size() );
            query.m_groups.clear();
            query.m_groups.insert( "textures" );
            ASSERT_TRUE( ASSETSTORE_STATUS_OK == store.Search( query, page ) && 1 == page.m_hits.size() && "tex" == page.m_hits[ 0 ].m_name );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END;

    GUCEF_TESTFW_TESTCASE( ( fixture.label + ": the animation clips the converter makes of a skinned glTF are resources of its pack index: searched, with their properties and files, kept by a rebuilt and a derived index" ).C_String() )
        try
        {
            ASSERT_TRUE( WriteSkinnedGltfPack( base + "/source/Idx_Animated", "Idx Animated", "{ \"name\": \"CC BY 4.0\", \"restrictions\": [ \"noMachineLearning\" ] }", CString::Empty, "Run_Forward", 0.78539816f ) );
            CAssetIngestResult result;
            ASSERT_TRUE( ASSETSTORE_STATUS_OK == Ingest( store, base + "/source/Idx_Animated", "both", result ) );
            const CString packId = result.packId;
            CAssetPackIndexInfo info;
            ASSERT_TRUE( ASSETSTORE_STATUS_OK == store.GetPackIndexInfo( packId, false, info ) && CAssetPackIndexInfo::StateLoaded == info.state );

            CAssetSearchHit hit;
            ASSERT_TRUE( FindClip( store, packId, "run", hit ) );
            ASSERT_TRUE( CAssetClipRecords::Kind == hit.m_kind && "Run_Forward" == hit.m_name && vfs.FileExists( hit.m_vfsPath ) && hit.m_vfsPath.EndsWith( ".gucanim" ) );
            ASSERT_TRUE( hit.m_vfsPath.HasSubstr( "/intermediate/disk/Idx_Animated/Models/hero.clips/" ) >= 0 && (UInt64) hit.m_sizeBytes == vfs.GetFileSize( hit.m_vfsPath ) );

            CAssetRecord record;
            ASSERT_TRUE( ASSETSTORE_STATUS_OK == CAssetClipRecords::GetRecord( store.GetCatalogue(), hit.m_assetId, record ) );
            ASSERT_TRUE( record.m_animation.isSet && "role" == record.m_animation.clipSpace && "humanoid" == record.m_animation.rigProfile );
            // the tag the converter suggested for the take "Run_Forward": among the properties and found by a search
            ASSERT_TRUE( 1 == record.m_animation.tags.size() && "humanoid/locomotion/run" == record.m_animation.tags[ 0 ] );
            CAssetSearchHit tagged;
            ASSERT_TRUE( FindClip( store, packId, "locomotion", tagged ) && tagged.m_assetId == hit.m_assetId );
            ASSERT_TRUE( record.m_animation.lengthSeconds > 0.99 && record.m_animation.lengthSeconds < 1.01 && record.m_animation.frameRate >= 30.0 );
            ASSERT_TRUE( record.m_animation.rootMotion.HasSubstr( "xz" ) >= 0 && "none" == record.m_animation.additive );
            ASSERT_TRUE( CAssetPackIndexLoader::MakeResourceId( packId, "Models/hero.gltf" ) == record.m_animation.sourceAssetId );
            ASSERT_TRUE( 64 == record.m_digest.Length() && !record.m_animation.skeleton.IsNULLOrEmpty() );
            TAssetFileRecordVector companions;
            UInt32 followed = 0;
            bool truncated = false;
            bool source = false;
            ASSERT_TRUE( ASSETSTORE_STATUS_OK == store.GetCompanionFiles( hit.m_assetId, companions, followed, truncated ) );
            for ( size_t f=0; f<companions.size(); ++f )
                source = source || companions[ f ].path.EndsWith( "/Models/hero.gltf" );
            ASSERT_TRUE( source );
            CString::StringSet flags;
            ASSERT_TRUE( store.GetRestrictionsOfVfsPath( hit.m_vfsPath, flags ) && flags.end() != flags.find( CAssetLicence::NoMachineLearning ) );

            // the index built again from the intermediate
            CAssetPackIndexOptions rebuild;
            rebuild.force = true;
            rebuild.reindex = true;
            CAssetPackIndexOutcome outcome;
            ASSERT_TRUE( ASSETSTORE_STATUS_OK == store.IndexPack( packId, rebuild, outcome ) );
            CAssetSearchHit again;
            ASSERT_TRUE( FindClip( store, packId, CString::Empty, again ) && again.m_assetId == hit.m_assetId );

            // and derived from the catalogue where the document is gone: the clips come from the sidecars of the intermediate
            ASSERT_TRUE( ASSETSTORE_STATUS_OK == store.GetPackIndexInfo( packId, false, info ) );
            ASSERT_TRUE( vfs.DeleteFile( info.documentPath, true ) );
            CAssetPackIndexOptions derive;
            derive.derive = true;
            derive.force = true;
            ASSERT_TRUE( ASSETSTORE_STATUS_OK == store.IndexPack( packId, derive, outcome ) && outcome.derived );
            ASSERT_TRUE( FindClip( store, packId, CString::Empty, again ) && again.m_assetId == hit.m_assetId && vfs.FileExists( again.m_vfsPath ) );
            ASSERT_TRUE( ASSETSTORE_STATUS_OK == CAssetClipRecords::GetRecord( store.GetCatalogue(), again.m_assetId, record ) && "role" == record.m_animation.clipSpace );
            ASSERT_TRUE( 1 == record.m_animation.tags.size() && "humanoid/locomotion/run" == record.m_animation.tags[ 0 ] );

            ASSERT_TRUE( ASSETSTORE_STATUS_OK == store.RemovePack( packId, true ) );
            ASSERT_TRUE( 0 == CountRows( store, "asset_clip_props" ) && !vfs.FileExists( hit.m_vfsPath ) );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END;

    store.Close();
    UnmountDirectory( fixture.label + "_hpi_source" );
    UnmountDirectory( fixture.label + "_hpi_main" );
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

void
PerformHookPackIndexVfsTablesTests( void )
{
    GUCEF_TESTFW_SUITE_SCOPE( "ConverterHook.PackIndexVfsTables" );

    SHookIndexFixture fixture;
    fixture.label = "pi_vfstables";
    fixture.base = "hooktest/pi_vfstables";
    MountFreshDirectory( "pi_vfstables_catalogue", "hooktest/pi_vfstables/catalogue" );
    fixture.database.backendName = "vfstables";
    fixture.database.database = "hooktest/pi_vfstables/catalogue/db";
    fixture.database.backendOptions.SetAllowMultipleValues( false );
    fixture.database.backendOptions.Set( "syncWrites", CVariant( "false" ) );
    RunHookPackIndexSuite( fixture );
    UnmountDirectory( "pi_vfstables_catalogue" );
}

/*-------------------------------------------------------------------------*/

void
PerformHookPackIndexPostgreSqlTests( void )
{
    GUCEF_TESTFW_SUITE_SCOPE( "ConverterHook.PackIndexPostgreSql" );

    CString connectionString;
    if ( !GetPostgreSqlConnectionString( connectionString ) )
    {
        GUCEF_LOG( LOGLEVEL_IMPORTANT, "ConverterHook.PackIndexPostgreSql: GUCEF_TEST_POSTGRESQL is not set, the PostgreSQL tests are skipped" );
        GUCEF_TESTFW_TESTCASE( "PostgreSQL: the pack index through the converter hook against a PostgreSQL test database" )
            GUCEF_TESTFW_SKIP( "GUCEF_TEST_POSTGRESQL is not set" );
        GUCEF_TESTFW_TESTCASE_END;
        return;
    }

    SHookIndexFixture fixture;
    fixture.label = "pi_postgresql";
    fixture.base = "hooktest/pi_postgresql";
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

    AUTH::CMemoryCredentialStore credentials;
    const char* password = getenv( "PGPASSWORD" );
    if ( GUCEF_NULL != password && '\0' != password[ 0 ] )
    {
        AUTH::CSecretString secret( ( CString( password ) ) );
        credentials.Store( "gucefASSETSTORE.test", "catalogue", secret );
        fixture.credentials = &credentials;
    }
    GUCEF_LOG( LOGLEVEL_NORMAL, "ConverterHook.PackIndexPostgreSql: testing in schema \"" << schema << "\"" );
    RunHookPackIndexSuite( fixture );

    GUCEF_TESTFW_TESTCASE( "PostgreSQL: the schema of the pack index run through the converter hook is dropped" )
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
