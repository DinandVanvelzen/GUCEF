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


#include <string.h>
#include <algorithm>

#ifndef GUCEF_CORE_CCOREGLOBAL_H
#include "gucefCORE_CCoreGlobal.h"
#define GUCEF_CORE_CCOREGLOBAL_H
#endif /* GUCEF_CORE_CCOREGLOBAL_H ? */

#ifndef GUCEF_CORE_CPLUGINCONTROL_H
#include "CPluginControl.h"
#define GUCEF_CORE_CPLUGINCONTROL_H
#endif /* GUCEF_CORE_CPLUGINCONTROL_H ? */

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

#ifndef GUCEF_ASSETSTORE_CLOCALASSETSTORESERVICE_H
#include "gucefASSETSTORE_CLocalAssetStoreService.h"
#define GUCEF_ASSETSTORE_CLOCALASSETSTORESERVICE_H
#endif /* GUCEF_ASSETSTORE_CLOCALASSETSTORESERVICE_H ? */

#ifndef GUCEF_ASSETSTORE_CPRIMARYASSETSTORE_H
#include "gucefASSETSTORE_CPrimaryAssetStore.h"
#define GUCEF_ASSETSTORE_CPRIMARYASSETSTORE_H
#endif /* GUCEF_ASSETSTORE_CPRIMARYASSETSTORE_H ? */

#ifndef GUCEF_ASSETSTORE_CASSETREPROCESSREQUEST_H
#include "gucefASSETSTORE_CAssetReprocessRequest.h"
#define GUCEF_ASSETSTORE_CASSETREPROCESSREQUEST_H
#endif /* GUCEF_ASSETSTORE_CASSETREPROCESSREQUEST_H ? */

#ifndef GUCEF_ASSETSTORE_CASSETREVISIONWRITER_H
#include "gucefASSETSTORE_CAssetRevisionWriter.h"
#define GUCEF_ASSETSTORE_CASSETREVISIONWRITER_H
#endif /* GUCEF_ASSETSTORE_CASSETREVISIONWRITER_H ? */

#ifndef ASSETCONVERTERLIB_H
#include "AssetConverterLib.h"
#define ASSETCONVERTERLIB_H
#endif /* ASSETCONVERTERLIB_H ? */

#ifndef ASSETSTORECONVERTERHOOK_H
#include "AssetStoreConverterHook.h"
#define ASSETSTORECONVERTERHOOK_H
#endif /* ASSETSTORECONVERTERHOOK_H ? */

#ifndef TESTHOOKSUPPORT_H
#include "TestHookSupport.h"
#define TESTHOOKSUPPORT_H
#endif /* TESTHOOKSUPPORT_H ? */

#ifndef GUCEF_CORE_CDYNAMICBUFFERACCESS_H
#include "CDynamicBufferAccess.h"
#define GUCEF_CORE_CDYNAMICBUFFERACCESS_H
#endif /* GUCEF_CORE_CDYNAMICBUFFERACCESS_H ? */

#ifndef GUCEF_TEST_MCP_RIG_H
#include "gucef_test_mcp_rig.h"
#define GUCEF_TEST_MCP_RIG_H
#endif /* GUCEF_TEST_MCP_RIG_H ? */

#ifndef GUCEF_ASSETSTORE_CASSETTOOLSET_H
#include "gucefASSETSTORE_CAssetToolSet.h"
#define GUCEF_ASSETSTORE_CASSETTOOLSET_H
#endif /* GUCEF_ASSETSTORE_CASSETTOOLSET_H ? */

#ifndef GUCEF_ASSETSTORE_CASSETTOOLSAUDITANNOTATOR_H
#include "gucefASSETSTORE_CAssetToolsAuditAnnotator.h"
#define GUCEF_ASSETSTORE_CASSETTOOLSAUDITANNOTATOR_H
#endif /* GUCEF_ASSETSTORE_CASSETTOOLSAUDITANNOTATOR_H ? */

#ifndef GUCEF_COM_CJSONRPCENDPOINT_H
#include "gucefCOM_CJsonRpcEndpoint.h"
#define GUCEF_COM_CJSONRPCENDPOINT_H
#endif /* GUCEF_COM_CJSONRPCENDPOINT_H ? */

#ifndef GUCEF_ANIMATION_H
#include "gucefANIMATION.h"
#define GUCEF_ANIMATION_H
#endif /* GUCEF_ANIMATION_H ? */

#ifndef ASSETCONVERTERLIB_CAUTHOREDCLIPS_H
#include "AssetConverterLib_CAuthoredClips.h"
#define ASSETCONVERTERLIB_CAUTHOREDCLIPS_H
#endif /* ASSETCONVERTERLIB_CAUTHOREDCLIPS_H ? */

#ifndef ASSETCONVERTERLIB_CAUTHOREDREPLACEMENTS_H
#include "AssetConverterLib_CAuthoredReplacements.h"
#define ASSETCONVERTERLIB_CAUTHOREDREPLACEMENTS_H
#endif /* ASSETCONVERTERLIB_CAUTHOREDREPLACEMENTS_H ? */

#include "TestHookRevisions.h"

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

const char* const RevisionPluginGroup = "AssetStoreConverterHookRevisions";
const char* const Base = "hookrevisions";

/** The change token of a preview, empty when the answer has none */
CString
TokenOf( const CDataNode& response )
{
    const CDataNode* content = TESTFW::CTestMcpRig::GetStructuredContent( response );
    return GUCEF_NULL == content ? CString::Empty : content->GetAttributeValueOrChildValueByName( "changeToken" ).AsString( CString::Empty, true );
}

bool
LoadPlugin( const CString& name )
{
    #ifdef GUCEF_DEBUG_MODE
    const CString first = "$MODULEDIR$/" + name + "_d";
    const CString second = "$MODULEDIR$/" + name;
    #else
    const CString first = "$MODULEDIR$/" + name;
    const CString second = "$MODULEDIR$/" + name + "_d";
    #endif
    CPluginControl& pluginControl = CCoreGlobal::Instance()->GetPluginControl();
    if ( pluginControl.AddPluginFromDir( first, RevisionPluginGroup, true ) )
        return true;
    return pluginControl.AddPluginFromDir( second, RevisionPluginGroup, true );
}

bool
WaitForEnd( CIAssetStoreService& service, const CString& jobId, CAssetJobEntry& job )
{
    for ( UInt32 waited=0; waited<120000; waited+=10 )
    {
        if ( ASSETSTORE_STATUS_OK == service.GetJob( jobId, job ) && job.IsEnded() )
            return true;
        PumpFor( 10 );
    }
    return false;
}

/** Whether a cooked skeleton below the folder names the bone */
bool
SkeletonNames( const CString& cookedFolder, const CString& bone, CString& skeletonPath )
{
    VFS::CVFS& vfs = VFS::CVfsGlobal::Instance()->GetVfs();
    skeletonPath.Clear();
    if ( !vfs.DirExists( cookedFolder ) )
        return false;
    VFS::CVFS::TStringVector files;
    vfs.GetFileList( files, cookedFolder, true, true, CString::Empty, GUCEF_UINT32MAX );
    for ( size_t f=0; f<files.size(); ++f )
    {
        if ( !files[ f ].EndsWith( ".skeleton" ) )
            continue;
        skeletonPath = files[ f ];
        CDynamicBuffer content;
        if ( !ReadVfsFile( files[ f ], content ) )
            continue;
        const UInt32 length = bone.ByteSize() - 1;
        const char* bytes = static_cast< const char* >( content.GetConstBufferPtr() );
        for ( UInt32 i=0; i+length<=content.GetDataSize(); ++i )
            if ( 0 == memcmp( bytes + i, bone.C_String(), length ) )
                return true;
    }
    return false;
}

/** Preview then apply; the state of the set at the end of its job */
CString
PreviewAndApply( CIAssetStoreService& service, CAssetRevisionRequest request, bool makeCurrent )
{
    CAssetServiceDocument preview;
    request.m_mode = CAssetRevisionRequest::ModePreview;
    TAssetStoreStatus status = makeCurrent ? service.SetCurrentRevision( CString::Empty, request, preview ) : service.PublishRevision( CString::Empty, request, preview );
    if ( ASSETSTORE_STATUS_OK != status )
        return "preview: " + preview.message;
    request.m_mode = CAssetRevisionRequest::ModeApply;
    request.m_previewDigest = preview.document.GetAttributeValueOrChildValueByName( "previewDigest" ).AsString( CString::Empty, true );
    CAssetServiceDocument applied;
    status = makeCurrent ? service.SetCurrentRevision( CString::Empty, request, applied ) : service.PublishRevision( CString::Empty, request, applied );
    if ( ASSETSTORE_STATUS_OK != status )
        return "apply: " + applied.message;
    CAssetJobEntry job;
    if ( !WaitForEnd( service, applied.jobId, job ) )
        return "timeout";
    CAssetServiceDocument set;
    service.GetRevisionSet( applied.document.GetAttributeValueOrChildValueByName( "setId" ).AsString( CString::Empty, true ), set );
    const CDataNode* node = set.document.FindChild( "set" );
    return GUCEF_NULL == node ? "no set: " + job.message : node->GetAttributeValueOrChildValueByName( "state" ).AsString( CString::Empty, true ) +
           ( "applied" == node->GetAttributeValueOrChildValueByName( "state" ).AsString( CString::Empty, true ) ? CString::Empty : " " + job.message );
}

bool
NeedsReview( CIAssetStoreService& service, const CString& assetId )
{
    CAssetServiceDocument revisions;
    if ( ASSETSTORE_STATUS_OK != service.GetAssetRevisions( assetId, 0, 0, revisions ) )
        return false;
    return revisions.document.GetAttributeValueOrChildValueByName( "needsReview" ).AsBool( false, true );
}

CString
ReadText( const CString& path )
{
    CDynamicBuffer bytes;
    if ( !VFS::CVfsGlobal::Instance()->GetVfs().FileExists( path ) || !ReadVfsFile( path, bytes ) || 0 == bytes.GetDataSize() )
        return CString::Empty;
    return CString( static_cast< const char* >( bytes.GetConstBufferPtr() ), bytes.GetDataSize() );
}

/** Runs a reprocessing job of the owner for the pack (or for the asset at 'assetPath') to its end */
bool
RunReprocess( CIAssetStoreService& service, const CString& operation, const CString& packId, const CString& assetPath, CAssetJobEntry& job )
{
    CAssetReprocessRequest spec;
    spec.operation = operation;
    spec.packId = packId;
    spec.caller = "test-owner";
    if ( !assetPath.IsNULLOrEmpty() )
        spec.assets.push_back( assetPath );
    CAssetPipelineRequest request;
    spec.ToRequest( request );
    CAssetServiceResult started;
    return ASSETSTORE_STATUS_OK == service.StartPipelineJob( CString::Empty, request, started ) && WaitForEnd( service, started.id, job );
}

Int64
CurrentRevision( CIAssetStoreService& service, const CString& assetId )
{
    CAssetServiceDocument revisions;
    if ( ASSETSTORE_STATUS_OK != service.GetAssetRevisions( assetId, 0, 0, revisions ) )
        return -1;
    return revisions.document.GetAttributeValueOrChildValueByName( "currentRevision" ).AsInt64( -1, true );
}

/** Adds a file as an intermediate entry of a revision: its content staged in 'work' under its digest */
bool
AddEntry( const CString& work, const CString& kind, const CString& relativePath, const CDynamicBuffer& content, CAssetRevision& item )
{
    CString sha256;
    if ( !WriteVfsFile( work + "/entry.bin", content ) || !CAssetDigest::ComputeVfsFileDigest( work + "/entry.bin", CAssetDigest::Sha256, sha256 ) ||
         !WriteVfsFile( work + "/" + sha256, content ) )
        return false;
    CAssetRevisionEntry entry;
    entry.kind = kind;
    entry.tier = CAssetRevisionEntry::TierIntermediate;
    entry.relativePath = relativePath;
    entry.sha256 = sha256;
    entry.sizeBytes = content.GetDataSize();
    item.entries.push_back( entry );
    return true;
}

bool
AddTextEntry( const CString& work, const CString& kind, const CString& relativePath, const CString& text, CAssetRevision& item )
{
    CDynamicBuffer content;
    content.Append( text.C_String(), text.ByteSize() - 1 );
    return AddEntry( work, kind, relativePath, content, item );
}

/** The first file below the folder with the extension that holds the bytes; empty when none does */
CString
FindFileHolding( const CString& folder, const CString& extension, const void* bytes, UInt32 length )
{
    VFS::CVFS& vfs = VFS::CVfsGlobal::Instance()->GetVfs();
    if ( !vfs.DirExists( folder ) )
        return CString::Empty;
    VFS::CVFS::TStringVector files;
    vfs.GetFileList( files, folder, true, true, CString::Empty, GUCEF_UINT32MAX );
    for ( size_t f=0; f<files.size(); ++f )
    {
        CDynamicBuffer content;
        if ( !files[ f ].EndsWith( extension ) || !ReadVfsFile( files[ f ], content ) )
            continue;
        const char* data = static_cast< const char* >( content.GetConstBufferPtr() );
        for ( UInt32 i=0; i+length<=content.GetDataSize(); ++i )
            if ( 0 == memcmp( data + i, bytes, length ) )
                return files[ f ];
    }
    return CString::Empty;
}

bool
CookedHolds( const CString& cookedFolder, const CString& extension, const CString& text )
{
    return !FindFileHolding( cookedFolder, extension, text.C_String(), text.ByteSize() - 1 ).IsNULLOrEmpty();
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      TESTS                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

void
PerformHookRevisionTests( void )
{
    GUCEF_TESTFW_SUITE_SCOPE( "ConverterHook.Revisions" );

    VFS::CVFS& vfs = VFS::CVfsGlobal::Instance()->GetVfs();
    ASSETCONVERTER::CAssetPluginRegistry& plugins = ASSETCONVERTER::CAssetConverterGlobal::Instance()->GetPluginRegistry();
    ASSETCONVERTER::TAssetCookerPtr ogre;
    if ( !plugins.TryGetCooker( "ogre", ogre ) )
        LoadPlugin( "assetcookerOGRE" );
    const bool cooker = plugins.TryGetCooker( "ogre", ogre );
    MountFreshDirectory( "hookrevisions", Base );

    {
        CPipelineConverterHook hook;
        CConverterHookSettings hookSettings = hook.GetSettings();
        hookSettings.cookTarget = "ogre";
        hook.SetSettings( hookSettings );
        CAssetStoreServiceConfig config;
        config.implementationId = CAssetStoreServiceConfig::LocalImplementationId;
        config.primaryStore.locations.clear();
        CAssetStorageLocation main;
        main.locationId = "main";
        main.name = "Main";
        main.vfsRoot = CString( Base ) + "/main";
        config.primaryStore.locations.push_back( main );
        config.primaryStore.defaultLocationId = "main";
        config.primaryStore.database.backendName = "vfstables";
        config.primaryStore.database.database = CString( Base ) + "/catalogue/db";
        config.primaryStore.database.backendOptions.SetAllowMultipleValues( false );
        config.primaryStore.database.backendOptions.Set( "syncWrites", CVariant( "false" ) );
        config.loadDownloadQueue = false;
        config.startDownloads = false;
        config.converterHook = &hook;
        CLocalAssetStoreService service( config );

        GUCEF_TESTFW_TESTCASE( "A rig edit published as a revision reaches the cooked skeleton through the real converter and Ogre cooker; a rollback and revision 0 take it away, making revision 1 current brings it back" )
            try
            {
                ASSERT_TRUE( cooker );
                ASSERT_TRUE( WriteGltfPack( CString( Base ) + "/source/Revised", "Revised Pack", "{ \"name\": \"CC BY 4.0\" }", 1 ) );
                ASSERT_TRUE( vfs.CreateDir( CString( Base ) + "/main" ) || vfs.DirExists( CString( Base ) + "/main" ) );
                ASSERT_TRUE( ASSETSTORE_STATUS_OK == service.Open() );
                CPrimaryAssetStore& store = *service.GetPrimaryStore();
                CAssetIngestRequest ingest;
                ingest.sourceId = "disk";
                ingest.contentPath = CString( Base ) + "/source/Revised";
                ingest.keep = "both";
                CAssetIngestResult ingested;
                const TAssetStoreStatus ingestStatus = store.Ingest( ingest, ingested );
                if ( ASSETSTORE_STATUS_OK != ingestStatus || ASSETPACK_STATE_INGESTED != ingested.state )
                    GUCEF_ERROR_LOG( LOGLEVEL_IMPORTANT, "HookRevisions: the ingest ended " << AssetStoreStatusToString( ingestStatus ) << ": " << ingested.message );
                ASSERT_TRUE( ASSETSTORE_STATUS_OK == ingestStatus && ASSETPACK_STATE_INGESTED == ingested.state );
                const CString packId = ingested.packId;
                CAssetPackRecord pack;
                ASSERT_TRUE( ASSETSTORE_STATUS_OK == store.GetPack( packId, pack ) );
                const CPackStorageLayout layout( pack.m_rootPath );
                const CString root = store.GetLocationRoot( pack.m_locationId );
                const CString intermediate = layout.GetIntermediateFolder( root, CString::Empty );
                const CString cooked = layout.GetCookedFolder( root, CString::Empty );
                TAssetRecordVector assets;
                ASSERT_TRUE( ASSETSTORE_STATUS_OK == store.GetAssets( packId, assets ) );
                CString assetId;
                for ( size_t a=0; a<assets.size(); ++a )
                    if ( "SM_Tri_01" == assets[ a ].m_name )
                        assetId = assets[ a ].m_assetId;
                ASSERT_TRUE( !assetId.IsNULLOrEmpty() );
                CString skeleton;
                ASSERT_TRUE( !SkeletonNames( cooked, "RV5_Tail_02", skeleton ) );

                // the rig edit: a root bone in the triangle and a chain of two bones on it
                ASSETCONVERTER::CRigEditDocument document;
                document.SetAsset( "Models/SM_Tri_01.gltf" );
                CDataNode* rootOp = document.AddOperation( ASSETCONVERTER::CRigEditDocument::OpAddBone );
                rootOp->SetAttribute( "name", "RV5_Root" );
                MATH::TFloat32Transform3D transform;
                transform.position = MATH::TFloat32Transform3D::TPositionVector( 0.0f, 0.0f, 0.0f );
                ASSETCONVERTER::CRigEditDocument::WriteTransform( transform, *rootOp->AddChild( "bindWorld", GUCEF_DATATYPE_OBJECT ) );
                CDataNode* chain = document.AddOperation( ASSETCONVERTER::CRigEditDocument::OpAddChain );
                chain->SetAttribute( "attach", "RV5_Root" );
                chain->SetAttribute( "role", "test.tail" );
                const char* const names[] = { "RV5_Tail_01", "RV5_Tail_02" };
                for ( UInt32 j=0; j<2; ++j )
                {
                    CDataNode* joint = chain->FindOrAddChild( "joints", GUCEF_DATATYPE_ARRAY )->AddChild( CString::Empty, GUCEF_DATATYPE_OBJECT );
                    joint->SetAttribute( "name", names[ j ] );
                    MATH::TFloat32Transform3D at;
                    at.position = MATH::TFloat32Transform3D::TPositionVector( 0.0f, 0.0f, -0.05f * ( j + 1 ) );
                    ASSETCONVERTER::CRigEditDocument::WriteTransform( at, *joint->AddChild( "bindWorld", GUCEF_DATATYPE_OBJECT ) );
                }
                const CString work = CString( Base ) + "/work";
                ASSERT_TRUE( document.Save( work + "/document.rigedit.json" ) );
                CDynamicBuffer bytes;
                ASSERT_TRUE( ReadVfsFile( work + "/document.rigedit.json", bytes ) );
                CAssetRevisionEntry entry;
                entry.kind = "rig-edit";
                entry.tier = CAssetRevisionEntry::TierIntermediate;
                entry.relativePath = "SM_Tri_01.rigedit.json";
                CString sha256;
                ASSERT_TRUE( CAssetDigest::ComputeVfsFileDigest( work + "/document.rigedit.json", CAssetDigest::Sha256, sha256 ) );
                entry.sha256 = sha256;
                entry.sizeBytes = bytes.GetDataSize();
                ASSERT_TRUE( WriteVfsFile( work + "/" + sha256, bytes ) );

                CAssetRevisionRequest request;
                request.m_packId = packId;
                request.m_notes = "a tail chain on the triangle";
                request.m_sourceVfsFolder = work;
                CAssetRevision item;
                item.assetId = assetId;
                item.parentRevision = 0;
                item.entries.push_back( entry );
                request.m_assets.push_back( item );
                ASSERT_TRUE( "applied" == PreviewAndApply( service, request, false ) );
                ASSERT_TRUE( vfs.FileExists( intermediate + "/Models/SM_Tri_01.rigedit.json" ) );
                ASSERT_TRUE( SkeletonNames( cooked, "RV5_Tail_02", skeleton ) && SkeletonNames( cooked, "RV5_Root", skeleton ) );
                ASSERT_TRUE( 1 == CurrentRevision( service, assetId ) );
                GUCEF_LOG( LOGLEVEL_IMPORTANT, "HookRevisions: revision 1 cooked into " << skeleton << " (" << vfs.GetFileSize( skeleton ) << " bytes)" );

                // the rollback of the outputs restores the cooking of the original and revision 0
                CAssetReprocessRequest rollback;
                rollback.operation = CAssetPipelineOperations::ReprocessRollback;
                rollback.packId = packId;
                rollback.caller = "test-owner";
                CAssetPipelineRequest rollbackRequest;
                rollback.ToRequest( rollbackRequest );
                CAssetServiceResult started;
                CAssetJobEntry job;
                ASSERT_TRUE( ASSETSTORE_STATUS_OK == service.StartPipelineJob( CString::Empty, rollbackRequest, started ) && WaitForEnd( service, started.id, job ) && ASSETJOB_STATE_DONE == job.state );
                ASSERT_TRUE( !SkeletonNames( cooked, "RV5_Tail_02", skeleton ) && !vfs.FileExists( intermediate + "/Models/SM_Tri_01.rigedit.json" ) );
                ASSERT_TRUE( 0 == CurrentRevision( service, assetId ) );

                // revision 1 made current again cooks the chain again; revision 0 takes it away
                CAssetRevisionRequest back;
                back.m_packId = packId;
                back.m_notes = "the tail again";
                CAssetRevision again;
                again.assetId = assetId;
                again.parentRevision = 0;
                again.revertsTo = 1;
                back.m_assets.push_back( again );
                ASSERT_TRUE( "applied" == PreviewAndApply( service, back, true ) );
                ASSERT_TRUE( SkeletonNames( cooked, "RV5_Tail_02", skeleton ) && 2 == CurrentRevision( service, assetId ) );
                back.m_notes = "the original";
                back.m_assets[ 0 ].parentRevision = 2;
                back.m_assets[ 0 ].revertsTo = 0;
                ASSERT_TRUE( "applied" == PreviewAndApply( service, back, true ) );
                ASSERT_TRUE( !SkeletonNames( cooked, "RV5_Tail_02", skeleton ) && 3 == CurrentRevision( service, assetId ) );
                ASSERT_TRUE( vfs.FileExists( layout.Resolve( root, "original/Models/SM_Tri_01.gltf" ) ) );
            }
            catch ( ... )
            {
                ERRORHERE;
            }
        GUCEF_TESTFW_TESTCASE_END;

        GUCEF_TESTFW_TESTCASE( "Target overlays on the real cooked layout: a cooked material script of the Ogre cooker overlaid without a cook, applied again by every regeneration and by the migration of the layout, withheld as needing review when the cooked base changes and applied again when it matches" )
            try
            {
                ASSERT_TRUE( cooker );
                const CString source = CString( Base ) + "/source/Overlaid";
                ASSERT_TRUE( WriteGltfPack( source, "Overlaid Pack", "{ \"name\": \"CC BY 4.0\" }", 1 ) );
                // a model whose name the cooker makes safe for its folder and files
                const CString oddName = "Rock & Roll's";
                const CString oddGltf = MakeTriangleGltf( "RockRoll", "tex.png", "Overlaid Pack" );
                ASSERT_TRUE( WriteVfsFile( source + "/Models/" + oddName + ".gltf", oddGltf ) );
                CPrimaryAssetStore& store = *service.GetPrimaryStore();
                CAssetIngestRequest ingest;
                ingest.sourceId = "disk";
                ingest.contentPath = source;
                ingest.keep = "both";
                CAssetIngestResult ingested;
                ASSERT_TRUE( ASSETSTORE_STATUS_OK == store.Ingest( ingest, ingested ) && ASSETPACK_STATE_INGESTED == ingested.state );
                const CString packId = ingested.packId;
                CAssetPackRecord pack;
                ASSERT_TRUE( ASSETSTORE_STATUS_OK == store.GetPack( packId, pack ) );
                const CPackStorageLayout layout( pack.m_rootPath );
                const CString root = store.GetLocationRoot( pack.m_locationId );
                const CString cooked = layout.GetCookedFolder( root, CString::Empty );
                TAssetRecordVector assets;
                ASSERT_TRUE( ASSETSTORE_STATUS_OK == store.GetAssets( packId, assets ) );
                CString triId;
                CString oddId;
                for ( size_t a=0; a<assets.size(); ++a )
                {
                    if ( "SM_Tri_01" == assets[ a ].m_name )
                        triId = assets[ a ].m_assetId;
                    if ( assets[ a ].m_originalPath.HasSubstr( "Roll" ) >= 0 && assets[ a ].m_originalPath.EndsWith( ".gltf" ) )
                        oddId = assets[ a ].m_assetId;
                }
                ASSERT_TRUE( !triId.IsNULLOrEmpty() && !oddId.IsNULLOrEmpty() );

                // the cooked files are where the revisions put their target entries: the asset path without extension, made safe
                const CString triScript = cooked + "/Models/SM_Tri_01/SM_Tri_01.material";
                ASSERT_TRUE( "Models/Rock _ Roll_s" == CAssetRevisionWriter::GetTargetPlace( "Models/" + oddName + ".gltf" ) );
                const CString oddScript = cooked + "/Models/Rock _ Roll_s/Rock _ Roll_s.material";
                ASSERT_TRUE( vfs.FileExists( triScript ) && vfs.FileExists( oddScript ) );

                // overlay entries: the cooked script with a comment added, its script names unchanged
                const CString work = CString( Base ) + "/overlaywork";
                const CString scripts[] = { triScript, oddScript };
                const CString assetIds[] = { triId, oddId };
                const CString names[] = { "SM_Tri_01.material", "Rock _ Roll_s.material" };
                CString overlaid[ 2 ];
                CAssetRevisionRequest request;
                request.m_packId = packId;
                request.m_notes = "material scripts tuned by hand";
                request.m_sourceVfsFolder = work;
                for ( UInt32 i=0; i<2; ++i )
                {
                    CDynamicBuffer base;
                    ASSERT_TRUE( ReadVfsFile( scripts[ i ], base ) );
                    CString baseDigest;
                    ASSERT_TRUE( CAssetDigest::ComputeVfsFileDigest( scripts[ i ], CAssetDigest::Sha256, baseDigest ) );
                    overlaid[ i ] = CString( static_cast< const char* >( base.GetConstBufferPtr() ), base.GetDataSize() ) + "\n// tuned by hand\n";
                    CDynamicBuffer bytes;
                    bytes.Append( overlaid[ i ].C_String(), overlaid[ i ].ByteSize() - 1 );
                    ASSERT_TRUE( WriteVfsFile( work + "/entry.material", bytes ) );
                    CString sha256;
                    ASSERT_TRUE( CAssetDigest::ComputeVfsFileDigest( work + "/entry.material", CAssetDigest::Sha256, sha256 ) && WriteVfsFile( work + "/" + sha256, bytes ) );
                    CAssetRevisionEntry entry;
                    entry.kind = "ogre-material";
                    entry.tier = CAssetRevisionEntry::TierTarget;
                    entry.targetId = "ogre";
                    entry.cookerId = "assetcookerOGRE";
                    entry.cookerVersion = 6;
                    entry.relativePath = names[ i ];
                    entry.sha256 = sha256;
                    entry.sizeBytes = bytes.GetDataSize();
                    entry.baseDigest = baseDigest;
                    CAssetRevision item;
                    item.assetId = assetIds[ i ];
                    item.parentRevision = 0;
                    item.entries.push_back( entry );
                    request.m_assets.push_back( item );
                }
                ASSERT_TRUE( "applied" == PreviewAndApply( service, request, false ) );
                ASSERT_TRUE( overlaid[ 0 ] == ReadText( triScript ) && overlaid[ 1 ] == ReadText( oddScript ) );
                ASSERT_TRUE( 1 == CurrentRevision( service, triId ) && 1 == CurrentRevision( service, oddId ) && !NeedsReview( service, triId ) );

                // every regeneration cooks the same base again and applies the entries again
                const char* const operations[] = { "pack_regenerate_target", "pack_regenerate_intermediate", "asset_regenerate_target", "asset_regenerate_intermediate", "reprocess_rollback" };
                for ( UInt32 o=0; o<5; ++o )
                {
                    CAssetJobEntry job;
                    ASSERT_TRUE( RunReprocess( service, operations[ o ], packId, 2 == o || 3 == o ? CString( "Models/" + oddName + ".gltf" ) : CString::Empty, job ) );
                    if ( ASSETJOB_STATE_DONE != job.state )
                        GUCEF_ERROR_LOG( LOGLEVEL_IMPORTANT, "HookRevisions: " << operations[ o ] << " ended: " << job.message );
                    ASSERT_TRUE( ASSETJOB_STATE_DONE == job.state );
                    ASSERT_TRUE( overlaid[ 0 ] == ReadText( triScript ) && overlaid[ 1 ] == ReadText( oddScript ) && !NeedsReview( service, oddId ) );
                }

                // the migration of the cooked layout: a pack with a folder of the earlier layout is cooked again in the present one
                ASSERT_TRUE( WriteVfsFile( cooked + "/desktop/references.json", "{}" ) && WriteVfsFile( cooked + "/desktop/" + packId + "/Models/SM_Tri_01/SM_Tri_01.mesh", "earlier layout" ) );
                CString::StringVector earlier;
                ASSERT_TRUE( ASSETSTORE_STATUS_OK == store.GetPacksWithEarlierCookedLayout( earlier ) && earlier.end() != std::find( earlier.begin(), earlier.end(), packId ) );
                CAssetJobEntry migrated;
                ASSERT_TRUE( RunReprocess( service, "pack_regenerate_target", packId, CString::Empty, migrated ) && ASSETJOB_STATE_DONE == migrated.state );
                ASSERT_TRUE( !vfs.DirExists( cooked + "/desktop" ) );
                ASSERT_TRUE( ASSETSTORE_STATUS_OK == store.GetPacksWithEarlierCookedLayout( earlier ) && earlier.end() == std::find( earlier.begin(), earlier.end(), packId ) );
                ASSERT_TRUE( overlaid[ 0 ] == ReadText( triScript ) && overlaid[ 1 ] == ReadText( oddScript ) );

                // the original of the triangle changes upstream: its cooked script is another base, the entry is withheld
                const CString original = layout.Resolve( root, "original/Models/SM_Tri_01.gltf" );
                CDynamicBuffer originalBytes;
                ASSERT_TRUE( ReadVfsFile( original, originalBytes ) );
                const CString originalText( static_cast< const char* >( originalBytes.GetConstBufferPtr() ), originalBytes.GetDataSize() );
                ASSERT_TRUE( originalText.HasSubstr( "\"Painted\"" ) >= 0 && WriteVfsFile( original, originalText.ReplaceSubstr( "\"Painted\"", "\"Lacquered\"" ) ) );
                CAssetJobEntry changed;
                ASSERT_TRUE( RunReprocess( service, "pack_regenerate_intermediate", packId, CString::Empty, changed ) && ASSETJOB_STATE_DONE == changed.state );
                ASSERT_TRUE( overlaid[ 0 ] != ReadText( triScript ) && ReadText( triScript ).HasSubstr( "lacquered" ) >= 0 );
                ASSERT_TRUE( NeedsReview( service, triId ) && !NeedsReview( service, oddId ) && overlaid[ 1 ] == ReadText( oddScript ) );

                // the original as it was: the base matches again, the entry is applied and the review is cleared
                ASSERT_TRUE( WriteVfsFile( original, originalBytes ) );
                CAssetJobEntry restored;
                ASSERT_TRUE( RunReprocess( service, "pack_regenerate_intermediate", packId, CString::Empty, restored ) && ASSETJOB_STATE_DONE == restored.state );
                ASSERT_TRUE( overlaid[ 0 ] == ReadText( triScript ) && !NeedsReview( service, triId ) );
                GUCEF_LOG( LOGLEVEL_IMPORTANT, "HookRevisions: overlays verified on " << triScript << " and " << oddScript );
            }
            catch ( ... )
            {
                ERRORHERE;
            }
        GUCEF_TESTFW_TESTCASE_END;

        GUCEF_TESTFW_LONG_TESTCASE( "Every intermediate adjustment kind changes what the real converter and Ogre cooker write: a rig edit with an authored clip and its metadata, material parameters, a replacement texture, a conversion override and a replacement mesh; revision 0 takes them away" )
            try
            {
                ASSERT_TRUE( cooker );
                ASSERT_TRUE( WriteGltfPack( CString( Base ) + "/source/Adjusted", "Adjusted Pack", "{ \"name\": \"CC BY 4.0\" }", 1 ) );
                CPrimaryAssetStore& store = *service.GetPrimaryStore();
                CAssetIngestRequest ingest;
                ingest.sourceId = "disk";
                ingest.contentPath = CString( Base ) + "/source/Adjusted";
                ingest.keep = "both";
                CAssetIngestResult ingested;
                ASSERT_TRUE( ASSETSTORE_STATUS_OK == store.Ingest( ingest, ingested ) && ASSETPACK_STATE_INGESTED == ingested.state );
                const CString packId = ingested.packId;
                CAssetPackRecord pack;
                ASSERT_TRUE( ASSETSTORE_STATUS_OK == store.GetPack( packId, pack ) );
                const CPackStorageLayout layout( pack.m_rootPath );
                const CString root = store.GetLocationRoot( pack.m_locationId );
                const CString intermediate = layout.GetIntermediateFolder( root, CString::Empty );
                const CString cooked = layout.GetCookedFolder( root, CString::Empty );
                TAssetRecordVector assets;
                ASSERT_TRUE( ASSETSTORE_STATUS_OK == store.GetAssets( packId, assets ) );
                CString assetId;
                for ( size_t a=0; a<assets.size(); ++a )
                    if ( "SM_Tri_01" == assets[ a ].m_name )
                        assetId = assets[ a ].m_assetId;
                ASSERT_TRUE( !assetId.IsNULLOrEmpty() );

                // the placements of the converter are those of the kind table
                const CAssetAdjustmentKindTable& kinds = CAssetStoreGlobal::Instance()->GetAdjustmentKindTable();
                ASSERT_TRUE( GUCEF_NULL != kinds.Find( "clip" ) && GUCEF_NULL != kinds.Find( "texture-replacement" ) );
                CString::StringVector placements;
                kinds.GetAuthoredInputPlacements( placements );
                ASSERT_TRUE( ASSETCONVERTER::CAuthoredInputFiles::IsAuthoredInput( "Models/SM_Tri_01" + ASSETCONVERTER::CAuthoredClips::FolderSuffix + "/wag" + ASSETCONVERTER::CAuthoredClips::ClipSuffix, placements ) );
                ASSERT_TRUE( ASSETCONVERTER::CAuthoredInputFiles::IsAuthoredInput( "Models/SM_Tri_01" + ASSETCONVERTER::CAuthoredClips::FolderSuffix + "/wag" + ASSETCONVERTER::CAuthoredClips::MetaSuffix, placements ) );
                ASSERT_TRUE( ASSETCONVERTER::CAuthoredInputFiles::IsAuthoredInput( "Models/SM_Tri_01" + ASSETCONVERTER::CAuthoredReplacements::FolderSuffix + "/tex.png", placements ) );
                ASSERT_TRUE( ASSETCONVERTER::CAuthoredInputFiles::IsAuthoredInput( "Models/SM_Tri_01" + ASSETCONVERTER::CAuthoredReplacements::MaterialParamsSuffix, placements ) );
                ASSERT_TRUE( ASSETCONVERTER::CAuthoredInputFiles::IsAuthoredInput( "Models/SM_Tri_01" + ASSETCONVERTER::CImportSettingsBuilder::AuthoredOverrideSuffix, placements ) );

                const CString work = CString( Base ) + "/adjustwork";
                CDynamicBuffer meshBefore;
                const CString meshPath = cooked + "/Models/SM_Tri_01/mesh0.mesh";
                const CString scriptPath = cooked + "/Models/SM_Tri_01/SM_Tri_01.material";
                ASSERT_TRUE( ReadVfsFile( meshPath, meshBefore ) );
                const CString scriptBefore = ReadText( scriptPath );
                ASSERT_TRUE( !scriptBefore.IsNULLOrEmpty() && scriptBefore.HasSubstr( "cull_hardware none" ) < 0 );
                CDynamicBuffer picture;
                ASSERT_TRUE( MakePng( 8, 4, picture ) );
                ASSERT_TRUE( FindFileHolding( cooked, ".png", picture.GetConstBufferPtr(), picture.GetDataSize() ).IsNULLOrEmpty() );

                // a bone chain, and a clip that turns its first bone
                ASSETCONVERTER::CRigEditDocument document;
                document.SetAsset( "Models/SM_Tri_01.gltf" );
                CDataNode* rootOp = document.AddOperation( ASSETCONVERTER::CRigEditDocument::OpAddBone );
                rootOp->SetAttribute( "name", "AD_Root" );
                MATH::TFloat32Transform3D transform;
                ASSETCONVERTER::CRigEditDocument::WriteTransform( transform, *rootOp->AddChild( "bindWorld", GUCEF_DATATYPE_OBJECT ) );
                CDataNode* chain = document.AddOperation( ASSETCONVERTER::CRigEditDocument::OpAddChain );
                chain->SetAttribute( "attach", "AD_Root" );
                const char* const names[] = { "AD_Tail_01", "AD_Tail_02" };
                for ( UInt32 j=0; j<2; ++j )
                {
                    CDataNode* joint = chain->FindOrAddChild( "joints", GUCEF_DATATYPE_ARRAY )->AddChild( CString::Empty, GUCEF_DATATYPE_OBJECT );
                    joint->SetAttribute( "name", names[ j ] );
                    MATH::TFloat32Transform3D at;
                    at.position = MATH::TFloat32Transform3D::TPositionVector( 0.0f, 0.0f, -0.05f * ( j + 1 ) );
                    ASSETCONVERTER::CRigEditDocument::WriteTransform( at, *joint->AddChild( "bindWorld", GUCEF_DATATYPE_OBJECT ) );
                }
                ASSERT_TRUE( document.Save( work + "/document.rigedit.json" ) );
                CDynamicBuffer rigBytes;
                ASSERT_TRUE( ReadVfsFile( work + "/document.rigedit.json", rigBytes ) );
                ANIMATION::CAnimationClip clip;
                clip.GetInfo().name = "AD_wag";
                clip.GetInfo().duration = 1.0f;
                clip.GetInfo().frameRate = 30.0f;
                const Float32 times[ 2 ] = { 0.0f, 1.0f };
                const MATH::TFloat32Quaternion keys[ 2 ] = { MATH::TFloat32Quaternion(), MATH::TFloat32Quaternion::FromXYZW( 0.0f, 0.70710678f, 0.0f, 0.70710678f ) };
                ANIMATION::CRotationTrack track;
                ASSERT_TRUE( track.SetKeyedLinear( times, keys, 2 ) && clip.AddRotationTrack( "AD_Tail_01", track ) );
                CDynamicBuffer clipBytes( 1024, true );
                CString reason;
                ASSERT_TRUE( ANIMATION::CGucAnimBinaryCodec().WriteClipToBuffer( clip, clipBytes, reason ) );

                CAssetRevisionRequest request;
                request.m_packId = packId;
                request.m_notes = "rig, clip and looks";
                request.m_sourceVfsFolder = work;
                CAssetRevision item;
                item.assetId = assetId;
                item.parentRevision = 0;
                ASSERT_TRUE( AddEntry( work, "rig-edit", "SM_Tri_01.rigedit.json", rigBytes, item ) );
                ASSERT_TRUE( AddEntry( work, "clip", "SM_Tri_01.authored-clips/wag.gucanim", clipBytes, item ) );
                ASSERT_TRUE( AddTextEntry( work, "clip-meta", "SM_Tri_01.authored-clips/wag.clip.json", "{ \"name\": \"AD_Happy_Wag\", \"loop\": true }", item ) );
                ASSERT_TRUE( AddTextEntry( work, "material-params", "SM_Tri_01.material-params.json",
                                           "{ \"materials\": [ { \"name\": \"Painted\", \"baseColorFactor\": [ 0.25, 0.5, 0.75, 1.0 ], \"doubleSided\": true } ] }", item ) );
                ASSERT_TRUE( AddEntry( work, "texture-replacement", "SM_Tri_01.replace/tex.png", picture, item ) );
                ASSERT_TRUE( AddTextEntry( work, "conversion-override", "SM_Tri_01.import.json", "{ \"unitsPerMetre\": 4 }", item ) );
                request.m_assets.push_back( item );
                const CString published = PreviewAndApply( service, request, false );
                if ( "applied" != published )
                    GUCEF_ERROR_LOG( LOGLEVEL_IMPORTANT, "HookRevisions: the adjustments ended: " << published );
                ASSERT_TRUE( "applied" == published );

                // the cooked skeleton has the bones and the clip under the name of its metadata
                ASSERT_TRUE( CookedHolds( cooked, ".skeleton", "AD_Tail_02" ) && CookedHolds( cooked, ".skeleton", "AD_Happy_Wag" ) );
                const CString script = ReadText( scriptPath );
                // the linear factors 0.25 0.5 0.75 as the pass colour of the lit material holds them: raised to 1 / 2.2
                ASSERT_TRUE( script.HasSubstr( "diffuse 0.532" ) >= 0 && script.HasSubstr( " 0.729" ) >= 0 && script.HasSubstr( " 0.877" ) >= 0 && script.HasSubstr( "cull_hardware none" ) >= 0 );
                ASSERT_TRUE( !FindFileHolding( cooked, ".png", picture.GetConstBufferPtr(), picture.GetDataSize() ).IsNULLOrEmpty() );
                CDynamicBuffer meshAfter;
                ASSERT_TRUE( ReadVfsFile( meshPath, meshAfter ) );
                ASSERT_TRUE( meshAfter.GetDataSize() != meshBefore.GetDataSize() || 0 != memcmp( meshAfter.GetConstBufferPtr(), meshBefore.GetConstBufferPtr(), meshAfter.GetDataSize() ) );
                ASSERT_TRUE( ReadText( intermediate + "/Models/SM_Tri_01.conversion.json" ).HasSubstr( "authored override" ) >= 0 );

                // a cook alone, from the intermediate as it is, has the clip too
                CAssetJobEntry recooked;
                ASSERT_TRUE( RunReprocess( service, "asset_regenerate_target", packId, "Models/SM_Tri_01.gltf", recooked ) && ASSETJOB_STATE_DONE == recooked.state );
                ASSERT_TRUE( CookedHolds( cooked, ".skeleton", "AD_Happy_Wag" ) );

                // revision 0: all of it is gone
                CAssetRevisionRequest back;
                back.m_packId = packId;
                back.m_notes = "the original";
                CAssetRevision original;
                original.assetId = assetId;
                original.parentRevision = 1;
                original.revertsTo = 0;
                back.m_assets.push_back( original );
                ASSERT_TRUE( "applied" == PreviewAndApply( service, back, true ) );
                ASSERT_TRUE( !CookedHolds( cooked, ".skeleton", "AD_Happy_Wag" ) && !CookedHolds( cooked, ".skeleton", "AD_Tail_02" ) );
                ASSERT_TRUE( scriptBefore == ReadText( scriptPath ) );
                CDynamicBuffer meshBack;
                ASSERT_TRUE( ReadVfsFile( meshPath, meshBack ) );
                ASSERT_TRUE( meshBack.GetDataSize() == meshBefore.GetDataSize() && 0 == memcmp( meshBack.GetConstBufferPtr(), meshBefore.GetConstBufferPtr(), meshBack.GetDataSize() ) );
                ASSERT_TRUE( !vfs.FileExists( intermediate + "/Models/SM_Tri_01.authored-clips/wag.gucanim" ) && !vfs.FileExists( intermediate + "/Models/SM_Tri_01.import.json" ) );

                // a replacement mesh without a material stands in for the source
                CDynamicBuffer glb;
                MakeGlb( MakeTriangleGltf( "AD_Replaced", CString::Empty, "replacement" ), glb );
                CAssetRevisionRequest replace;
                replace.m_packId = packId;
                replace.m_notes = "another mesh";
                replace.m_sourceVfsFolder = work;
                CAssetRevision mesh;
                mesh.assetId = assetId;
                mesh.parentRevision = 2;
                ASSERT_TRUE( AddEntry( work, "mesh-replacement", "SM_Tri_01.replace/SM_Tri_01.glb", glb, mesh ) );
                replace.m_assets.push_back( mesh );
                const CString replaced = PreviewAndApply( service, replace, false );
                if ( "applied" != replaced )
                    GUCEF_ERROR_LOG( LOGLEVEL_IMPORTANT, "HookRevisions: the replacement mesh ended: " << replaced );
                ASSERT_TRUE( "applied" == replaced );
                ASSERT_TRUE( ReadText( intermediate + "/Models/SM_Tri_01.gltf" ).HasSubstr( "AD_Replaced" ) >= 0 && ReadText( scriptPath ).HasSubstr( "painted" ) < 0 );
                back.m_notes = "the original mesh";
                back.m_assets[ 0 ].parentRevision = 3;
                ASSERT_TRUE( "applied" == PreviewAndApply( service, back, true ) );
                ASSERT_TRUE( ReadText( intermediate + "/Models/SM_Tri_01.gltf" ).HasSubstr( "AD_Replaced" ) < 0 && scriptBefore == ReadText( scriptPath ) );

                // a mesh of a level of detail added beside the cooked files: there after every cook, gone with revision 0
                const CString lodPath = cooked + "/Models/SM_Tri_01/mesh0_far.mesh";
                CAssetRevision lod;
                lod.assetId = assetId;
                lod.parentRevision = 4;
                ASSERT_TRUE( AddEntry( work, "ogre-lod", "mesh0_far.mesh", meshBefore, lod ) && 1 == lod.entries.size() );
                lod.entries[ 0 ].tier = CAssetRevisionEntry::TierTarget;
                lod.entries[ 0 ].targetId = "ogre";
                lod.entries[ 0 ].cookerId = "assetcookerOGRE";
                replace.m_notes = "a far mesh";
                replace.m_assets.clear();
                replace.m_assets.push_back( lod );
                ASSERT_TRUE( "applied" == PreviewAndApply( service, replace, false ) );
                ASSERT_TRUE( vfs.FileExists( lodPath ) );
                CAssetJobEntry again;
                ASSERT_TRUE( RunReprocess( service, "asset_regenerate_target", packId, "Models/SM_Tri_01.gltf", again ) && ASSETJOB_STATE_DONE == again.state );
                ASSERT_TRUE( vfs.FileExists( lodPath ) && !NeedsReview( service, assetId ) );
                back.m_notes = "without the far mesh";
                back.m_assets[ 0 ].parentRevision = 5;
                ASSERT_TRUE( "applied" == PreviewAndApply( service, back, true ) );
                ASSERT_TRUE( !vfs.FileExists( lodPath ) && vfs.FileExists( meshPath ) );
            }
            catch ( ... )
            {
                ERRORHERE;
            }
        GUCEF_TESTFW_TESTCASE_END;

        service.Close();
    }

    GUCEF_TESTFW_TESTCASE( "MCP publication on the real converter: revision_publish of a rig edit from a work folder (preview, token, apply as the agent), asset_history shows it with its notes and author, revision_get serves the file, revision_make_current 0 takes the chain away" )
        try
        {
            ASSERT_TRUE( cooker );
            CPipelineConverterHook hook;
            CConverterHookSettings hookSettings = hook.GetSettings();
            hookSettings.cookTarget = "ogre";
            hook.SetSettings( hookSettings );
            CAssetStoreServiceConfig config;
            config.implementationId = CAssetStoreServiceConfig::LocalImplementationId;
            config.primaryStore.locations.clear();
            CAssetStorageLocation main;
            main.locationId = "main";
            main.name = "Main";
            main.vfsRoot = CString( Base ) + "/mcpmain";
            config.primaryStore.locations.push_back( main );
            config.primaryStore.defaultLocationId = "main";
            config.primaryStore.database.backendName = "vfstables";
            config.primaryStore.database.database = CString( Base ) + "/mcpcatalogue/db";
            config.primaryStore.database.backendOptions.SetAllowMultipleValues( false );
            config.primaryStore.database.backendOptions.Set( "syncWrites", CVariant( "false" ) );
            config.loadDownloadQueue = false;
            config.startDownloads = false;
            config.converterHook = &hook;
            CLocalAssetStoreService* local = GUCEF_NEW CLocalAssetStoreService( config );
            const CORE::CTSharedPtr< CIAssetStoreService, MT::CMutex > owned( local );
            TAssetStoreServicePtr service( owned );
            ASSERT_TRUE( WriteGltfPack( CString( Base ) + "/source/McpRevised", "Mcp Revised Pack", "{ \"name\": \"CC BY 4.0\" }", 1 ) );
            ASSERT_TRUE( vfs.CreateDir( CString( Base ) + "/mcpmain" ) || vfs.DirExists( CString( Base ) + "/mcpmain" ) );
            ASSERT_TRUE( ASSETSTORE_STATUS_OK == service->Open() );
            CPrimaryAssetStore& store = *local->GetPrimaryStore();
            CAssetIngestRequest ingest;
            ingest.sourceId = "disk";
            ingest.contentPath = CString( Base ) + "/source/McpRevised";
            ingest.keep = "both";
            CAssetIngestResult ingested;
            ASSERT_TRUE( ASSETSTORE_STATUS_OK == store.Ingest( ingest, ingested ) && ASSETPACK_STATE_INGESTED == ingested.state );
            const CString packId = ingested.packId;
            CAssetPackRecord pack;
            ASSERT_TRUE( ASSETSTORE_STATUS_OK == store.GetPack( packId, pack ) );
            const CString cooked = CPackStorageLayout( pack.m_rootPath ).GetCookedFolder( store.GetLocationRoot( pack.m_locationId ), CString::Empty );
            TAssetRecordVector assets;
            ASSERT_TRUE( ASSETSTORE_STATUS_OK == store.GetAssets( packId, assets ) );
            CString assetId;
            for ( size_t a=0; a<assets.size(); ++a )
                if ( "SM_Tri_01" == assets[ a ].m_name )
                    assetId = assets[ a ].m_assetId;
            ASSERT_TRUE( !assetId.IsNULLOrEmpty() );
            CString skeleton;
            ASSERT_TRUE( !SkeletonNames( cooked, "MC5_Tail_02", skeleton ) );

            // the agent's rig edit in the work root, laid out as the tiers: intermediate/<path below the place of the asset>
            const CString work = CString( Base ) + "/mcpwork";
            ASSETCONVERTER::CRigEditDocument document;
            document.SetAsset( "Models/SM_Tri_01.gltf" );
            CDataNode* rootOp = document.AddOperation( ASSETCONVERTER::CRigEditDocument::OpAddBone );
            rootOp->SetAttribute( "name", "MC5_Root" );
            MATH::TFloat32Transform3D transform;
            transform.position = MATH::TFloat32Transform3D::TPositionVector( 0.0f, 0.0f, 0.0f );
            ASSETCONVERTER::CRigEditDocument::WriteTransform( transform, *rootOp->AddChild( "bindWorld", GUCEF_DATATYPE_OBJECT ) );
            CDataNode* chain = document.AddOperation( ASSETCONVERTER::CRigEditDocument::OpAddChain );
            chain->SetAttribute( "attach", "MC5_Root" );
            chain->SetAttribute( "role", "test.tail" );
            const char* const names[] = { "MC5_Tail_01", "MC5_Tail_02" };
            for ( UInt32 j=0; j<2; ++j )
            {
                CDataNode* joint = chain->FindOrAddChild( "joints", GUCEF_DATATYPE_ARRAY )->AddChild( CString::Empty, GUCEF_DATATYPE_OBJECT );
                joint->SetAttribute( "name", names[ j ] );
                MATH::TFloat32Transform3D at;
                at.position = MATH::TFloat32Transform3D::TPositionVector( 0.0f, 0.0f, -0.05f * ( j + 1 ) );
                ASSETCONVERTER::CRigEditDocument::WriteTransform( at, *joint->AddChild( "bindWorld", GUCEF_DATATYPE_OBJECT ) );
            }
            ASSERT_TRUE( document.Save( work + "/tail/intermediate/SM_Tri_01.rigedit.json" ) );

            {
                TESTFW::CTestMcpRig rig( "local:agent" );
                CAssetToolSetSettings toolSettings;
                toolSettings.name = "hookmcp";
                toolSettings.confirmWrites = CAssetToolSetSettings::ConfirmAuto;
                CAssetToolRoot root;
                root.id = "work";
                root.vfsPath = work;
                root.kind = CAssetToolRoot::KindWork;
                root.writable = true;
                toolSettings.roots.push_back( root );
                toolSettings.profile = "publish";
                CAssetToolSet toolSet( service, toolSettings );
                CString error;
                ASSERT_TRUE( toolSet.RegisterInto( rig.GetServer(), error ) );
                CAssetToolsExposure exposure;
                exposure.m_publishEnabled = true;
                exposure.m_unattendedPublish = true;
                toolSet.GetContext().GetExposureControl().SetState( exposure );
                CDynamicBuffer auditBytes;
                CORE::IOAccessPtr auditOutput( GUCEF_NEW CDynamicBufferAccess( auditBytes ) );
                CAssetToolsAuditAnnotator audit( toolSet.GetContext(), CAssetToolsAuditAnnotator::HostStandalone );
                ASSERT_TRUE( audit.GetLog().SetOutput( auditOutput ) && audit.Attach( rig.GetServer() ) );

                CDataNode response;
                const CString arguments = "{\"storePackId\":\"" + packId + "\",\"notes\":\"a tail chain on the triangle\",\"sourceRooted\":\"work:tail\","
                                          "\"assets\":[{\"storeAssetId\":\"" + assetId + "\",\"baseRevision\":0,\"files\":[{\"kind\":\"rig-edit\",\"relativePath\":\"SM_Tri_01.rigedit.json\"}]}]";
                ASSERT_TRUE( rig.CallTool( "1", "revision_publish", arguments + "}", response, 30000 ) && !TESTFW::CTestMcpRig::IsToolError( response ) );
                const CDataNode* preview = TESTFW::CTestMcpRig::GetStructuredContent( response );
                ASSERT_TRUE( GUCEF_NULL != preview );
                const CString token = preview->GetAttributeValueOrChildValueByName( "changeToken" ).AsString( CString::Empty, true );
                ASSERT_TRUE( !token.IsNULLOrEmpty() && GUCEF_NULL != preview->FindChild( "missingObjects" ) && 1 == preview->FindChild( "missingObjects" )->GetNrOfDirectChildNodes() );
                ASSERT_TRUE( rig.CallTool( "2", "revision_publish", arguments + ",\"apply\":true,\"changeToken\":\"" + token + "\"}", response, 30000 ) && !TESTFW::CTestMcpRig::IsToolError( response ) );
                const CDataNode* applied = TESTFW::CTestMcpRig::GetStructuredContent( response );
                ASSERT_TRUE( GUCEF_NULL != applied && applied->GetAttributeValueOrChildValueByName( "written" ).AsBool( false, true ) );
                const CString setId = applied->GetAttributeValueOrChildValueByName( "setId" ).AsString( CString::Empty, true );
                const CString jobId = applied->GetAttributeValueOrChildValueByName( "serviceJobId" ).AsString( CString::Empty, true );
                CAssetJobEntry job;
                ASSERT_TRUE( !setId.IsNULLOrEmpty() && WaitForEnd( *service, jobId, job ) && ASSETJOB_STATE_DONE == job.state );
                ASSERT_TRUE( SkeletonNames( cooked, "MC5_Tail_02", skeleton ) && 1 == CurrentRevision( *service, assetId ) );
                // the staging of the content is gone again
                VFS::CVFS::TStringVector staged;
                if ( vfs.DirExists( work + "/.revision-staging" ) )
                    vfs.GetFileList( staged, work + "/.revision-staging", true, true, CString::Empty, GUCEF_UINT32MAX );
                ASSERT_TRUE( staged.empty() );

                // the history as the agent reads it: the author is the agent with the client name of the session, the notes are data
                ASSERT_TRUE( rig.CallTool( "3", "asset_history", "{\"storeAssetId\":\"" + assetId + "\"}", response, 30000 ) && !TESTFW::CTestMcpRig::IsToolError( response ) );
                const CDataNode* history = TESTFW::CTestMcpRig::GetStructuredContent( response );
                ASSERT_TRUE( GUCEF_NULL != history && 1 == history->GetAttributeValueOrChildValueByName( "currentRevision" ).AsInt64( -1, true ) );
                const CDataNode* items = history->FindChild( "items" );
                ASSERT_TRUE( GUCEF_NULL != items && items->GetNrOfDirectChildNodes() >= 1 );
                const CDataNode* newest = *items->ConstBegin();
                ASSERT_TRUE( 1 == newest->GetAttributeValueOrChildValueByName( "revision" ).AsInt64( -1, true ) );
                ASSERT_TRUE( "agent" == newest->GetAttributeValueOrChildValueByName( "authorKind" ).AsString( CString::Empty, true ) );
                ASSERT_TRUE( "gucef-test-client" == newest->GetAttributeValueOrChildValueByName( "authorClient" ).AsString( CString::Empty, true ) );
                const CDataNode* notes = newest->FindChild( "notes" );
                ASSERT_TRUE( GUCEF_NULL != notes && notes->GetAttributeValueOrChildValueByName( "text" ).AsString( CString::Empty, true ).HasSubstr( "tail chain" ) >= 0 );

                // the file of the revision through revision_get
                ASSERT_TRUE( rig.CallTool( "4", "revision_get", "{\"storeAssetId\":\"" + assetId + "\",\"revision\":1,\"entry\":\"intermediate/SM_Tri_01.rigedit.json\"}", response, 30000 ) &&
                             !TESTFW::CTestMcpRig::IsToolError( response ) );
                const CDataNode* got = TESTFW::CTestMcpRig::GetStructuredContent( response );
                const CDataNode* content = GUCEF_NULL != got ? got->FindChild( "content" ) : GUCEF_NULL;
                ASSERT_TRUE( GUCEF_NULL != content && !content->GetAttributeValueOrChildValueByName( "withheld" ).AsBool( true, true ) );
                CDynamicBuffer decoded;
                decoded.CopyAndDecodeBase64From( content->GetAttributeValueOrChildValueByName( "data" ).AsString( CString::Empty, true ), 0 );
                ASSERT_TRUE( CString( static_cast< const char* >( decoded.GetConstBufferPtr() ), decoded.GetDataSize() ).HasSubstr( "MC5_Tail_02" ) >= 0 );

                // revision 0 made current again through the tool takes the chain away
                const CString back = "{\"storeAssetId\":\"" + assetId + "\",\"revision\":0,\"notes\":\"the original again\"";
                ASSERT_TRUE( rig.CallTool( "5", "revision_make_current", back + "}", response, 30000 ) && !TESTFW::CTestMcpRig::IsToolError( response ) );
                const CString backToken = TESTFW::CTestMcpRig::GetStructuredContent( response )->GetAttributeValueOrChildValueByName( "changeToken" ).AsString( CString::Empty, true );
                ASSERT_TRUE( rig.CallTool( "6", "revision_make_current", back + ",\"apply\":true,\"changeToken\":\"" + backToken + "\"}", response, 30000 ) && !TESTFW::CTestMcpRig::IsToolError( response ) );
                const CString backJob = TESTFW::CTestMcpRig::GetStructuredContent( response )->GetAttributeValueOrChildValueByName( "serviceJobId" ).AsString( CString::Empty, true );
                ASSERT_TRUE( WaitForEnd( *service, backJob, job ) && ASSETJOB_STATE_DONE == job.state );
                ASSERT_TRUE( !SkeletonNames( cooked, "MC5_Tail_02", skeleton ) && 2 == CurrentRevision( *service, assetId ) );

                // the audit names the client and the change set of the publication
                audit.Detach();
                const CString auditText( static_cast< const char* >( auditBytes.GetConstBufferPtr() ), auditBytes.GetDataSize() );
                ASSERT_TRUE( auditText.HasSubstr( "\"setId\":\"" + setId + "\"" ) >= 0 && auditText.HasSubstr( "\"clientName\":\"gucef-test-client\"" ) >= 0 );
                ASSERT_TRUE( auditText.HasSubstr( "\"host\":\"standalone\"" ) >= 0 && auditText.HasSubstr( "\"authorKind\":\"agent\"" ) >= 0 );
                GUCEF_LOG( LOGLEVEL_IMPORTANT, "HookRevisions: MCP publication verified: set " << setId << ", skeleton " << skeleton );
                toolSet.Unregister( 5000 );
            }
            service->Close();
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END;

    GUCEF_TESTFW_TESTCASE( "MCP import and curation on the real converter: local_upload of a glTF pack from an upload root ingests and converts it with the licence class of the root, asset_tags_set and pack_metadata_set make it searchable at once, pack_remove with its files takes it out and leaves the upload root as it was" )
        try
        {
            ASSERT_TRUE( cooker );
            CPipelineConverterHook hook;
            CConverterHookSettings hookSettings = hook.GetSettings();
            hookSettings.cookTarget = "ogre";
            hook.SetSettings( hookSettings );
            CAssetStoreServiceConfig config;
            config.implementationId = CAssetStoreServiceConfig::LocalImplementationId;
            config.primaryStore.locations.clear();
            CAssetStorageLocation main;
            main.locationId = "main";
            main.name = "Main";
            main.vfsRoot = CString( Base ) + "/importmain";
            config.primaryStore.locations.push_back( main );
            config.primaryStore.defaultLocationId = "main";
            config.primaryStore.database.backendName = "vfstables";
            config.primaryStore.database.database = CString( Base ) + "/importcatalogue/db";
            config.primaryStore.database.backendOptions.SetAllowMultipleValues( false );
            config.primaryStore.database.backendOptions.Set( "syncWrites", CVariant( "false" ) );
            CAssetSourcePolicy disk;
            disk.sourceId = "disk";
            disk.mode = ASSETINGEST_MODE_MANUAL;
            disk.keep = ASSETKEEP_BOTH;
            config.primaryStore.SetPolicy( disk );
            config.loadDownloadQueue = false;
            config.startDownloads = false;
            config.converterHook = &hook;
            CLocalAssetStoreService* local = GUCEF_NEW CLocalAssetStoreService( config );
            const CORE::CTSharedPtr< CIAssetStoreService, MT::CMutex > owned( local );
            TAssetStoreServicePtr service( owned );
            const CString uploads = CString( Base ) + "/uploads";
            ASSERT_TRUE( WriteGltfPack( uploads + "/Meshy", "Meshy Export", "{ \"name\": \"CC BY-NC 4.0\" }", 1 ) );
            ASSERT_TRUE( vfs.CreateDir( CString( Base ) + "/importmain" ) || vfs.DirExists( CString( Base ) + "/importmain" ) );
            ASSERT_TRUE( ASSETSTORE_STATUS_OK == service->Open() );
            {
                TESTFW::CTestMcpRig rig( "local:agent" );
                CAssetToolSetSettings toolSettings;
                toolSettings.name = "hookimport";
                toolSettings.confirmWrites = CAssetToolSetSettings::ConfirmNever;
                CAssetToolRoot root;
                root.id = "meshy";
                root.vfsPath = uploads;
                root.kind = CAssetToolRoot::KindUpload;
                root.licenceClass = "owned";
                toolSettings.roots.push_back( root );
                CAssetToolSet toolSet( service, toolSettings );
                CString error;
                ASSERT_TRUE( toolSet.RegisterInto( rig.GetServer(), error ) );
                CAssetToolsExposure exposure;
                exposure.m_storeEnabled = true;
                exposure.m_catalogEnabled = true;
                exposure.m_unattendedPublish = true;
                toolSet.GetContext().GetExposureControl().SetState( exposure );

                CDataNode response;
                ASSERT_TRUE( rig.CallTool( "1", "local_upload", "{\"path\":\"meshy:Meshy\",\"name\":\"Meshy Snake\",\"waitMs\":60000}", response, 90000 ) && !TESTFW::CTestMcpRig::IsToolError( response ) );
                const CDataNode* job = TESTFW::CTestMcpRig::GetStructuredContent( response );
                CString answerText;
                COM::CJsonRpcEndpoint::ToJsonText( response, answerText );
                GUCEF_LOG( LOGLEVEL_NORMAL, "HookRevisions: local_upload answered " << answerText.SubstrToIndex( 3000, true ) );
                ASSERT_TRUE( GUCEF_NULL != job && "completed" == job->GetAttributeValueOrChildValueByName( "state" ).AsString( CString::Empty, true ) );
                const CString packId = GUCEF_NULL != job ? job->GetAttributeValueOrChildValueByName( "packId" ).AsString( CString::Empty, true ) : CString::Empty;
                CAssetPackRecord pack;
                ASSERT_TRUE( !packId.IsNULLOrEmpty() && ASSETSTORE_STATUS_OK == service->GetPack( packId, pack ) );
                // the class of the root, whatever the pack says of itself (its pack.json names its title); converted by the real converter and cooker
                ASSERT_TRUE( "owned" == pack.m_licence.m_licenceClass && "Meshy Export" == pack.m_title );
                ASSERT_TRUE( CAssetConversionRecord::OutcomeConverted == pack.m_conversion.outcome && pack.m_conversion.convertedCount >= 1 );
                const CString cooked = CPackStorageLayout( pack.m_rootPath ).GetCookedFolder( local->GetPrimaryStore()->GetLocationRoot( pack.m_locationId ), CString::Empty );
                VFS::CVFS::TStringVector cookedFiles;
                vfs.GetFileList( cookedFiles, cooked, true, true, CString::Empty, GUCEF_UINT32MAX );
                ASSERT_TRUE( !cookedFiles.empty() );
                const CDataNode* summary = GUCEF_NULL != job ? job->FindChild( "summary" ) : GUCEF_NULL;
                ASSERT_TRUE( GUCEF_NULL != summary && packId == summary->GetAttributeValueOrChildValueByName( "storePackId" ).AsString( CString::Empty, true ) );

                // tags and metadata: searchable at once
                TAssetRecordVector assets;
                ASSERT_TRUE( ASSETSTORE_STATUS_OK == local->GetPrimaryStore()->GetAssets( packId, assets ) );
                CString assetId;
                for ( size_t a=0; a<assets.size(); ++a )
                    if ( "SM_Tri_01" == assets[ a ].m_name )
                        assetId = assets[ a ].m_assetId;
                ASSERT_TRUE( !assetId.IsNULLOrEmpty() );
                const CString tags = "{\"storeAssetId\":\"" + assetId + "\",\"add\":[\"slither\"]";
                ASSERT_TRUE( rig.CallTool( "2", "asset_tags_set", tags + "}", response, 30000 ) && !TESTFW::CTestMcpRig::IsToolError( response ) );
                CString token = TokenOf( response );
                ASSERT_TRUE( rig.CallTool( "3", "asset_tags_set", tags + ",\"apply\":true,\"changeToken\":\"" + token + "\"}", response, 30000 ) && !TESTFW::CTestMcpRig::IsToolError( response ) );
                CAssetSearchQuery query;
                query.m_text = "slither";
                CAssetSearchResultPage page;
                ASSERT_TRUE( ASSETSTORE_STATUS_OK == service->Search( query, page ) && 1 == page.m_hits.size() );
                CAssetRecordPage records;
                ASSERT_TRUE( ASSETSTORE_STATUS_OK == service->GetAssets( packId, CString::Empty, 1, records ) );
                const CString metadata = "{\"storePackId\":\"" + packId + "\",\"expectedRevision\":" + CORE::ToString( records.revision ) + ",\"title\":\"Gribble Snake\"";
                ASSERT_TRUE( rig.CallTool( "4", "pack_metadata_set", metadata + "}", response, 30000 ) && !TESTFW::CTestMcpRig::IsToolError( response ) );
                token = TokenOf( response );
                ASSERT_TRUE( rig.CallTool( "5", "pack_metadata_set", metadata + ",\"apply\":true,\"changeToken\":\"" + token + "\"}", response, 30000 ) && !TESTFW::CTestMcpRig::IsToolError( response ) );
                ASSERT_TRUE( ASSETSTORE_STATUS_OK == service->GetPack( packId, pack ) && "Gribble Snake" == pack.m_title );

                // pack_remove with its files: the folders of the store go, the upload root stays
                const CString original = CPackStorageLayout( pack.m_rootPath ).GetOriginalFolder( local->GetPrimaryStore()->GetLocationRoot( pack.m_locationId ) );
                ASSERT_TRUE( vfs.DirExists( original ) );
                const CString removal = "{\"storePackId\":\"" + packId + "\",\"deleteFiles\":true";
                ASSERT_TRUE( rig.CallTool( "6", "pack_remove", removal + "}", response, 30000 ) && !TESTFW::CTestMcpRig::IsToolError( response ) );
                token = TokenOf( response );
                ASSERT_TRUE( rig.CallTool( "7", "pack_remove", removal + ",\"apply\":true,\"changeToken\":\"" + token + "\"}", response, 30000 ) && !TESTFW::CTestMcpRig::IsToolError( response ) );
                ASSERT_TRUE( ASSETSTORE_STATUS_NOT_FOUND == service->GetPack( packId, pack ) && !vfs.DirExists( original ) );
                ASSERT_TRUE( vfs.FileExists( uploads + "/Meshy/Models/SM_Tri_01.gltf" ) );
                toolSet.Unregister( 5000 );
            }
            service->Close();
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END;

    // the cooker is code of the plugin: no reference may outlive the unload
    ogre.Unlink();
    CCoreGlobal::Instance()->GetPluginControl().UnloadPluginGroup( RevisionPluginGroup );
    UnmountDirectory( "hookrevisions" );
}

/*-------------------------------------------------------------------------*/

void
PerformHookOgreNextRevisionTests( void )
{
    GUCEF_TESTFW_SUITE_SCOPE( "ConverterHook.OgreNextRevisions" );

    VFS::CVFS& vfs = VFS::CVfsGlobal::Instance()->GetVfs();
    ASSETCONVERTER::CAssetPluginRegistry& plugins = ASSETCONVERTER::CAssetConverterGlobal::Instance()->GetPluginRegistry();
    ASSETCONVERTER::TAssetCookerPtr ogre;
    if ( !plugins.TryGetCooker( "ogre", ogre ) )
        LoadPlugin( "assetcookerOGRE" );
    ASSETCONVERTER::TAssetCookerPtr ogreNext;
    if ( !plugins.TryGetCooker( "ogrenext", ogreNext ) )
        LoadPlugin( "assetcookerOGRENEXT" );
    const bool cookers = plugins.TryGetCooker( "ogre", ogre ) && plugins.TryGetCooker( "ogrenext", ogreNext );
    ogre.Unlink();
    ogreNext.Unlink();
    MountFreshDirectory( "hooknext", "hooknext" );

    {
        CPipelineConverterHook hook;
        CConverterHookSettings hookSettings = hook.GetSettings();
        hookSettings.cookTargets.push_back( "ogre" );
        hookSettings.cookTargets.push_back( "ogrenext" );
        hook.SetSettings( hookSettings );
        CAssetStoreServiceConfig config;
        config.implementationId = CAssetStoreServiceConfig::LocalImplementationId;
        config.primaryStore.locations.clear();
        CAssetStorageLocation main;
        main.locationId = "main";
        main.name = "Main";
        main.vfsRoot = "hooknext/main";
        config.primaryStore.locations.push_back( main );
        config.primaryStore.defaultLocationId = "main";
        config.primaryStore.database.backendName = "vfstables";
        config.primaryStore.database.database = "hooknext/catalogue/db";
        config.primaryStore.database.backendOptions.SetAllowMultipleValues( false );
        config.primaryStore.database.backendOptions.Set( "syncWrites", CVariant( "false" ) );
        config.loadDownloadQueue = false;
        config.startDownloads = false;
        config.converterHook = &hook;
        CDataNode* target = config.revisions.AddChild( "targets", GUCEF_DATATYPE_ARRAY )->AddChild( CString::Empty, GUCEF_DATATYPE_OBJECT );
        target->SetAttribute( "targetId", "ogrenext" );
        target->SetAttribute( "enabled", true );
        CLocalAssetStoreService service( config );

        GUCEF_TESTFW_TESTCASE( "Both areas of the real cookers: an ogrenext-hlms overlay on the cooked datablocks of OgreNext, applied again by every regeneration, a regeneration of one target leaves the other, and a changed base withholds the entry" )
            try
            {
                ASSERT_TRUE( cookers );
                ASSERT_TRUE( WriteGltfPack( "hooknext/source/Lines", "Lines Pack", "{ \"name\": \"CC BY 4.0\" }", 1 ) );
                ASSERT_TRUE( vfs.CreateDir( "hooknext/main" ) || vfs.DirExists( "hooknext/main" ) );
                ASSERT_TRUE( ASSETSTORE_STATUS_OK == service.Open() );
                CPrimaryAssetStore& store = *service.GetPrimaryStore();
                CAssetIngestRequest ingest;
                ingest.sourceId = "disk";
                ingest.contentPath = "hooknext/source/Lines";
                ingest.keep = "both";
                CAssetIngestResult ingested;
                ASSERT_TRUE( ASSETSTORE_STATUS_OK == store.Ingest( ingest, ingested ) && ASSETPACK_STATE_INGESTED == ingested.state );
                const CString packId = ingested.packId;
                CAssetPackRecord pack;
                ASSERT_TRUE( ASSETSTORE_STATUS_OK == store.GetPack( packId, pack ) );
                const CPackStorageLayout layout( pack.m_rootPath );
                const CString root = store.GetLocationRoot( pack.m_locationId );
                const CString cooked = layout.GetCookedFolder( root, CString::Empty );
                const CString cookedNext = layout.GetCookedFolder( root, CString::Empty, "ogrenext" );
                ASSERT_TRUE( !cookedNext.IsNULLOrEmpty() && cookedNext != cooked );
                TAssetRecordVector assets;
                ASSERT_TRUE( ASSETSTORE_STATUS_OK == store.GetAssets( packId, assets ) );
                CString assetId;
                for ( size_t a=0; a<assets.size(); ++a )
                    if ( "SM_Tri_01" == assets[ a ].m_name )
                        assetId = assets[ a ].m_assetId;
                ASSERT_TRUE( !assetId.IsNULLOrEmpty() );

                const CString mesh = cooked + "/Models/SM_Tri_01/mesh0.mesh";
                const CString meshNext = cookedNext + "/Models/SM_Tri_01/mesh0.mesh";
                const CString datablocks = cookedNext + "/Models/SM_Tri_01/SM_Tri_01.material.json";
                const CString script = cooked + "/Models/SM_Tri_01/SM_Tri_01.material";
                ASSERT_TRUE( vfs.FileExists( mesh ) && vfs.FileExists( meshNext ) && vfs.FileExists( datablocks ) && vfs.FileExists( script ) );
                ASSERT_TRUE( vfs.FileExists( cooked + "/references.json" ) && vfs.FileExists( cookedNext + "/references.json" ) );
                const CString scriptText = ReadText( script );

                // the overlay: the cooked datablocks with a line added, the file stays the same JSON document
                const CString work = "hooknext/work";
                CString baseDigest;
                ASSERT_TRUE( CAssetDigest::ComputeVfsFileDigest( datablocks, CAssetDigest::Sha256, baseDigest ) );
                const CString overlaid = ReadText( datablocks ) + "\n\n";
                CDynamicBuffer bytes;
                bytes.Append( overlaid.C_String(), overlaid.ByteSize() - 1 );
                CString sha256;
                ASSERT_TRUE( WriteVfsFile( work + "/entry.json", bytes ) && CAssetDigest::ComputeVfsFileDigest( work + "/entry.json", CAssetDigest::Sha256, sha256 ) && WriteVfsFile( work + "/" + sha256, bytes ) );
                CAssetRevisionEntry entry;
                entry.kind = "ogrenext-hlms";
                entry.tier = CAssetRevisionEntry::TierTarget;
                entry.targetId = "ogrenext";
                entry.cookerId = "assetcookerOGRENEXT";
                entry.cookerVersion = 4;
                entry.relativePath = "SM_Tri_01.material.json";
                entry.sha256 = sha256;
                entry.sizeBytes = bytes.GetDataSize();
                entry.baseDigest = baseDigest;
                CAssetRevisionRequest request;
                request.m_packId = packId;
                request.m_notes = "datablocks tuned by hand";
                request.m_sourceVfsFolder = work;
                CAssetRevision item;
                item.assetId = assetId;
                item.parentRevision = 0;
                item.entries.push_back( entry );
                request.m_assets.push_back( item );
                ASSERT_TRUE( "applied" == PreviewAndApply( service, request, false ) );
                ASSERT_TRUE( overlaid == ReadText( datablocks ) && scriptText == ReadText( script ) );
                ASSERT_TRUE( 1 == CurrentRevision( service, assetId ) && !NeedsReview( service, assetId ) );

                // a regeneration cooks both areas again and applies the entry to the OgreNext area
                const char* const operations[] = { "pack_regenerate_target", "pack_regenerate_intermediate", "asset_regenerate_target", "asset_regenerate_intermediate" };
                for ( UInt32 o=0; o<4; ++o )
                {
                    CAssetJobEntry job;
                    ASSERT_TRUE( RunReprocess( service, operations[ o ], packId, 2 <= o ? CString( "Models/SM_Tri_01.gltf" ) : CString::Empty, job ) );
                    if ( ASSETJOB_STATE_DONE != job.state )
                        GUCEF_ERROR_LOG( LOGLEVEL_IMPORTANT, "HookOgreNextRevisions: " << operations[ o ] << " ended: " << job.message );
                    ASSERT_TRUE( ASSETJOB_STATE_DONE == job.state );
                    const CString now = layout.GetCookedFolder( root, CString::Empty, "ogrenext" );
                    ASSERT_TRUE( overlaid == ReadText( datablocks ) && vfs.FileExists( meshNext ) && vfs.FileExists( mesh ) && scriptText == ReadText( script ) );
                    ASSERT_TRUE( now == cookedNext && !NeedsReview( service, assetId ) );
                }

                // a regeneration of the OgreNext target alone leaves the files of the other target as they are
                const CString marker = cooked + "/Models/SM_Tri_01/untouched.txt";
                const CString markerNext = cookedNext + "/Models/SM_Tri_01/untouched.txt";
                ASSERT_TRUE( WriteVfsFile( marker, "ogre" ) && WriteVfsFile( markerNext, "ogrenext" ) && vfs.DeleteFile( meshNext, false ) );
                CAssetReprocessRequest one;
                one.operation = "pack_regenerate_target";
                one.packId = packId;
                one.caller = "test-owner";
                one.targets.push_back( "ogrenext" );
                CAssetPipelineRequest oneRequest;
                one.ToRequest( oneRequest );
                CAssetServiceResult started;
                CAssetJobEntry job;
                ASSERT_TRUE( ASSETSTORE_STATUS_OK == service.StartPipelineJob( CString::Empty, oneRequest, started ) && WaitForEnd( service, started.id, job ) && ASSETJOB_STATE_DONE == job.state );
                ASSERT_TRUE( vfs.FileExists( meshNext ) && !vfs.FileExists( markerNext ) && overlaid == ReadText( datablocks ) );
                ASSERT_TRUE( vfs.FileExists( marker ) && vfs.FileExists( mesh ) && scriptText == ReadText( script ) );

                // the original changes: the cooked datablocks are another base, the entry is withheld
                const CString original = layout.Resolve( root, "original/Models/SM_Tri_01.gltf" );
                const CString originalText = ReadText( original );
                ASSERT_TRUE( originalText.HasSubstr( "\"Painted\"" ) >= 0 && WriteVfsFile( original, originalText.ReplaceSubstr( "\"Painted\"", "\"Lacquered\"" ) ) );
                CAssetJobEntry changed;
                ASSERT_TRUE( RunReprocess( service, "pack_regenerate_intermediate", packId, CString::Empty, changed ) && ASSETJOB_STATE_DONE == changed.state );
                ASSERT_TRUE( overlaid != ReadText( datablocks ) && ReadText( datablocks ).HasSubstr( "lacquered" ) >= 0 && NeedsReview( service, assetId ) );

                ASSERT_TRUE( WriteVfsFile( original, originalText ) );
                CAssetJobEntry restored;
                ASSERT_TRUE( RunReprocess( service, "pack_regenerate_intermediate", packId, CString::Empty, restored ) && ASSETJOB_STATE_DONE == restored.state );
                ASSERT_TRUE( overlaid == ReadText( datablocks ) && !NeedsReview( service, assetId ) );
                service.Close();
            }
            catch ( ... )
            {
                ERRORHERE;
            }
        GUCEF_TESTFW_TESTCASE_END;
    }

    // the built-in targets again, for the tests that follow
    CString problem;
    CAssetStoreGlobal::Instance()->ApplyRevisionConfiguration( CDataNode( "revisions", GUCEF_DATATYPE_OBJECT ), problem );
    CCoreGlobal::Instance()->GetPluginControl().UnloadPluginGroup( RevisionPluginGroup );
    UnmountDirectory( "hooknext" );
}
