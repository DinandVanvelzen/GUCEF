/*
 *  AssetWorkbenchStageConformance_TestApp: tests that the stages of the asset workbench behave the same on every engine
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

#if defined( _WIN32 )
#include "gucef_test_unique.h"
#endif

#include <string.h>

#include "gucef_test_framework.h"
#include "gucef_test_mcp_rig.h"

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#ifndef GUCEF_AUTH_CMEMORYCREDENTIALSTORE_H
#include "gucefAUTH_CMemoryCredentialStore.h"
#define GUCEF_AUTH_CMEMORYCREDENTIALSTORE_H
#endif /* GUCEF_AUTH_CMEMORYCREDENTIALSTORE_H ? */

#ifndef GUCEF_VFS_CVFSGLOBAL_H
#include "gucefVFS_CVfsGlobal.h"
#define GUCEF_VFS_CVFSGLOBAL_H
#endif /* GUCEF_VFS_CVFSGLOBAL_H ? */

#ifndef GUCEF_ASSETSTORE_CASSETSERVICEOPERATIONS_H
#include "gucefASSETSTORE_CAssetServiceOperations.h"
#define GUCEF_ASSETSTORE_CASSETSERVICEOPERATIONS_H
#endif /* GUCEF_ASSETSTORE_CASSETSERVICEOPERATIONS_H ? */

#ifndef ASSETCONVERTERLIB_CASSETCONVERTERGLOBAL_H
#include "AssetConverterLib_CAssetConverterGlobal.h"
#define ASSETCONVERTERLIB_CASSETCONVERTERGLOBAL_H
#endif /* ASSETCONVERTERLIB_CASSETCONVERTERGLOBAL_H ? */

#ifndef ASSETCONVERTERLIB_CCANONICALJSON_H
#include "AssetConverterLib_CCanonicalJson.h"
#define ASSETCONVERTERLIB_CCANONICALJSON_H
#endif /* ASSETCONVERTERLIB_CCANONICALJSON_H ? */

#ifndef ASSETCONVERTERLIB_CRIGEDITDOCUMENT_H
#include "AssetConverterLib_CRigEditDocument.h"
#define ASSETCONVERTERLIB_CRIGEDITDOCUMENT_H
#endif /* ASSETCONVERTERLIB_CRIGEDITDOCUMENT_H ? */

#include "AssetConverterLib_CAssetPluginRegistry.h"
#include "AssetConverterLib_CIAssetImporter.h"
#include "AssetConverterLib_CAssetPackContext.h"
#include "AssetConverterLib_CConversionReport.h"
#include "AssetConverterLib_CVfsPaths.h"
#include "gucefASSETSTORE_CAssetStoreSafeNames.h"
#include "AssetWorkbenchLib.h"
#include "AssetWorkbenchLib_CRigEditOperations.h"
#include "AssetConverterLib_CAssetScene.h"

#include "TestAssetWorkbenchSupport.h"
#include "TestAssetWorkbenchAssets.h"
#include "TestFakeConverterHook.h"
#include "TestFakeAssetStoreService.h"
#include "TestWorkbenchRemoteWorld.h"
#include "TestAssetWorkbenchChangeSet.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

/* near and far are macros of the Windows headers, undefine them so they can be used as identifiers */
#ifdef near
#undef near
#endif
#ifdef far
#undef far
#endif

using namespace GUCEF;
using namespace GUCEF::ASSETWORKBENCH;

#define ERRORHERE       GUCEF_TESTFW_ERRORHERE
#define ASSERT_TRUE(t)  GUCEF_TESTFW_ASSERT_TRUE(t)
#define ASSERT_FALSE(t) GUCEF_TESTFW_ASSERT_FALSE(t)

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

const char* const ModelName = "sword_model.gltf";

/** The importer of these tests: the model of the pack is read as the skinned test tube (joints Bone0, Bone1, Bone2) */
class CChangesTubeImporter : public ASSETCONVERTER::CIAssetImporter
{
    public:

    virtual CORE::CString GetName( void ) const { return "changestube"; }
    virtual UInt32 GetVersion( void ) const { return 1; }
    virtual bool CanImport( const CORE::CString& vfsPath, ASSETCONVERTER::CAssetPackContext& ) const { return 0 <= vfsPath.HasSubstr( ModelName, false ); }
    virtual bool Import( const CORE::CString&, ASSETCONVERTER::CAssetPackContext&, ASSETCONVERTER::CAssetScene& out, ASSETCONVERTER::CConversionReport& )
    {
        BuildTestTubeScene( out, true );
        return true;
    }
};

/** The importer for the time of a scope */
class CImporterScope
{
    public:

    CImporterScope( void )
    {
        ASSETCONVERTER::CAssetConverterGlobal::Instance()->GetPluginRegistry().RegisterImporter( ASSETCONVERTER::TAssetImporterPtr( GUCEF_NEW CChangesTubeImporter() ) );
    }

    ~CImporterScope()
    {
        ASSETCONVERTER::CAssetConverterGlobal::Instance()->GetPluginRegistry().UnregisterImporter( "changestube" );
    }
};

/** Counts the events of one id of a notifier */
class CEventCount : public CORE::CObserver
{
    public:

    UInt32 count;
    CORE::CString lastPath;

    CEventCount( CORE::CNotifier* notifier, const CORE::CEvent& id ) : CORE::CObserver(), count( 0 ), lastPath(), m_id( id ) { SubscribeTo( notifier, id ); }
    virtual ~CEventCount() { UnsubscribeAllFromObserver(); }

    virtual void OnNotify( CORE::CNotifier* notifier, const CORE::CEvent& id, CORE::CICloneable* eventData ) GUCEF_VIRTUAL_OVERRIDE
    {
        if ( id != m_id )
            return;
        ++count;
        const CORE::TCloneableString* path = dynamic_cast< const CORE::TCloneableString* >( eventData );
        lastPath = GUCEF_NULL == path ? CORE::CString::Empty : path->GetData();
    }

    private:

    CORE::CEvent m_id;
};

/** The model asset of the pack of the world: its id and its path in the VFS of the service */
bool
FindModel( ASSETSTORE::CIAssetStoreService& service, CORE::CString& assetId, CORE::CString& servicePath, const CORE::CString& text = "sword" )
{
    ASSETSTORE::CAssetSearchQuery query;
    query.m_text = text;
    ASSETSTORE::CAssetSearchResultPage page;
    if ( ASSETSTORE::ASSETSTORE_STATUS_OK != service.Search( query, page ) )
        return false;
    for ( size_t h=0; h<page.m_hits.size(); ++h )
    {
        ASSETSTORE::CAssetFileSet files;
        if ( ASSETSTORE::ASSETSTORE_STATUS_OK == service.GetAssetFileSet( page.m_hits[ h ].assetId, files ) && files.mainVfsPath.EndsWith( ModelName ) )
        {
            assetId = page.m_hits[ h ].assetId;
            servicePath = ASSETCONVERTER::CVfsPaths::Normalize( files.mainVfsPath );
            while ( !servicePath.IsNULLOrEmpty() && '/' == servicePath[ 0 ] )
                servicePath = servicePath.CutChars( 1, true );
            return true;
        }
    }
    return false;
}

/** A pack of the world with the model (its own content, not that of the sword pack) and a licence without restrictions, so an agent may change its assets */
bool
AddOwnedPack( WBREMOTETEST::CRemoteWorld& world, const CORE::CString& packName )
{
    const CORE::CString pack = world.directory + "/packs/" + packName;
    CORE::CreateDirs( pack + "/Textures" );
    if ( !WriteTestFile( pack + "/pack.json", "{ \"title\": \"" + packName + "\", \"author\": \"Lamp Works\", \"tags\": [ \"lantern\" ], \"licence\": { \"name\": \"CC BY 4.0\" } }" ) ||
         !WriteTestFile( pack + "/" + ModelName, BuildTestGltf() + "\n" ) || !WriteTestPng( pack + "/Textures/lantern_d.png", 16, 8 ) )
        return false;
    const CORE::CString contentPath = "disk/" + CORE::UInt32ToString( ++world.packCount ) + "_" + ASSETSTORE::CAssetStoreSafeNames::MakeSafePart( packName );
    if ( !world.mounter.Mount( contentPath, pack ) )
        return false;
    ASSETSTORE::CAssetIngestRequest request;
    request.sourceId = ASSETSTORE::CPrimaryAssetStoreSettings::DiskSourceId;
    request.contentPath = contentPath;
    request.keep = ASSETSTORE::AssetKeepPolicyToString( ASSETSTORE::ASSETKEEP_BOTH );
    request.locationId = world.serverConfig.primaryStore.defaultLocationId;
    world.serverService->IngestAsync( CORE::CString::Empty, request );
    for ( UInt32 i=0; i<2000; ++i )
    {
        world.Pump( 10 );
        ASSETSTORE::CAssetSearchQuery query;
        query.m_text = "lantern";
        ASSETSTORE::CAssetSearchResultPage page;
        if ( ASSETSTORE::ASSETSTORE_STATUS_OK == world.serverService->Search( query, page ) && page.m_total >= 1 )
            return true;
    }
    return false;
}

/** The document the service has beside the intermediate of the model: original/<pack>/<model> to intermediate/<pack>/<stem>.rigedit.json */
CORE::CString
ServiceDocumentOf( const CORE::CString& modelPath )
{
    const CORE::CString path = modelPath.ReplaceSubstr( "/original/", "/intermediate/" );
    return ASSETCONVERTER::CVfsPaths::WithoutExtension( path ) + ASSETCONVERTER::CRigEditDocument::FileSuffix;
}

/** The place of a rig edit of a store asset as the shell makes it */
CRigEditSession::SPlace
MakePlace( CWorkbenchChangeSet& changes, const CORE::CString& serviceKey, const CORE::CString& servicePath, const CORE::CString& modelVfsPath )
{
    CRigEditSession::SPlace place;
    place.sourceVfsPath = "/" + modelVfsPath;
    place.assetPath = ModelName;
    place.serviceKey = serviceKey;
    place.servicePath = servicePath;
    place.documentVfsPath = "/" + changes.GetWorkingFilePath( serviceKey, servicePath, ModelName, "rig-edit", CORE::CString::Empty );
    place.documentLocation = place.documentVfsPath;
    place.baseDocumentVfsPath = "/" + ServiceDocumentOf( modelVfsPath );
    return place;
}

/** Pulses the world and takes the result of the load of the session */
bool
WaitForSession( WBREMOTETEST::CRemoteWorld& world, CRigEditSession& session )
{
    for ( UInt32 i=0; i<4000 && ( session.IsLoading() || session.IsBusy() ); ++i )
    {
        world.Pump( 5 );
        session.Update();
    }
    session.Update();
    return session.IsActive();
}

/** Asks the service until the publication of the copy ended; the copy as it is then */
bool
WaitForPublication( WBREMOTETEST::CRemoteWorld& world, CWorkbenchChangeSet& changes, ASSETSTORE::CIAssetStoreService& service,
                    const CORE::CString& serviceKey, const CORE::CString& servicePath, CAssetWorkingCopy& copy )
{
    for ( UInt32 i=0; i<600; ++i )
    {
        world.Pump( 100 );
        changes.Refresh( service );
        changes.Update();
        if ( changes.GetCopy( serviceKey, servicePath, copy ) && CAssetWorkingCopy::StateEditing == copy.state )
            return true;
    }
    return false;
}

Int64
CurrentRevision( ASSETSTORE::CIAssetStoreService& service, const CORE::CString& assetId )
{
    ASSETSTORE::CAssetServiceDocument revisions;
    if ( ASSETSTORE::ASSETSTORE_STATUS_OK != service.GetAssetRevisions( assetId, 0, 10, revisions ) )
        return -1;
    return revisions.document.GetAttributeValueOrChildValueByName( "currentRevision" ).AsInt64( -1, true );
}

/** A rig edit document of the model with one rename, as JSON */
CORE::CDynamicBuffer
MakeRigEdit( const CORE::CString& from, const CORE::CString& to )
{
    ASSETCONVERTER::CRigEditDocument document;
    document.SetAsset( ModelName );
    CORE::CDataNode* op = document.AddOperation( ASSETCONVERTER::CRigEditDocument::OpRenameBone );
    op->SetAttribute( "from", from );
    op->SetAttribute( "to", to );
    CORE::CDynamicBuffer buffer( 1024, true );
    ASSETCONVERTER::CCanonicalJson::ToJson( document.GetTree(), buffer );
    return buffer;
}

CORE::CString
TextOf( const CORE::CDynamicBuffer& buffer )
{
    return CORE::CString( static_cast< const char* >( buffer.GetConstBufferPtr() ), buffer.GetDataSize() );
}

/** The single change of a copy */
bool
OnlyChange( const CAssetWorkingCopy& copy, const CORE::CString& kind, const CORE::CString& change )
{
    CAssetWorkingCopy::TChangeVector changes;
    copy.GetChanges( changes );
    return 1 == changes.size() && kind == changes[ 0 ].kind && change == changes[ 0 ].change &&
           ASSETSTORE::CAssetRevisionEntry::TierIntermediate == changes[ 0 ].tier && changes[ 0 ].sizeBytes > 0;
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      TESTS                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

void
TestLocalStoreChanges( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Changes: a rig edit of an asset of a pack of the store of this process is saved into its working copy (based on revision 0), survives a restart and is read by "
                           "the next session over the version of the service; diff and discard; preview and publication as revision 1 on the real service, the copy clean at revision 1 "
                           "with the file materialised; a stale base is a conflict, a rebase keeps the change and publishes it; a service without revisions keeps the changes" )
    SkipWithoutWorkspace( CRiggingWorkspace::WorkspaceId );
    try
    {
        CImporterScope importer;
        SOURCESTEST::CFakeConverterHook hook;
        WBREMOTETEST::CRemoteWorld world( "changes_local" );
        world.serverConfig.converterHook = &hook;
        CORE::CString error;
        ASSERT_TRUE( world.StartServer( error ) && world.AddPack( "Sword Pack" ) );
        ASSETSTORE::CIAssetStoreService& service = *world.serverService;
        CORE::CString assetId, servicePath;
        ASSERT_TRUE( FindModel( service, assetId, servicePath ) );
        const CORE::CString key = CWorkbenchChangeSet::LocalServiceKey;
        const CORE::CString folder = MakeCleanTestDir( "changes_local_copies" );
        VFS::CVFS& vfs = VFS::CVfsGlobal::Instance()->GetVfs();
        CORE::CString rigEditKey;

        // the session saves into the working copy: the copy is made on the current revision of the asset
        {
            CWorkbenchChangeSet changes;
            ASSERT_TRUE( changes.Open( folder ) );
            changes.SetService( &service, key );
            CEventCount changed( &changes, CWorkbenchChangeSet::ChangedEvent );
            CRigEditSession::SPlace place = MakePlace( changes, key, servicePath, servicePath );
            ASSERT_TRUE( place.documentVfsPath.HasSubstr( changes.GetStore().GetRootVfsPath() ) >= 0 && place.documentVfsPath.EndsWith( "intermediate/sword_model.rigedit.json" ) );
            CRigEditSession session( GUCEF_NULL );
            session.SetChangeSet( &changes );
            ASSERT_TRUE( session.Begin( place, CRigEditSession::MODE_BIND ) && WaitForSession( world, session ) );
            ASSERT_FALSE( session.HadDocument() );
            CORE::CString message;
            ASSERT_TRUE( session.Commit( CRigEditOperations::MakeRenameBone( "Bone2", "Tail" ), message ) && session.IsModified() );
            ASSERT_TRUE( session.Save() && !session.IsModified() );
            ASSERT_TRUE( 1 == changed.count && servicePath == changed.lastPath );
            // the save does not ask the service: the base is resolved apart from it (on a pool in the workbench)
            CAssetWorkingCopy copy;
            ASSERT_TRUE( changes.GetCopy( key, servicePath, copy ) && copy.baseRevision < 0 && changes.HasUnresolved() );
            CORE::CString why;
            ASSERT_TRUE( changes.ResolvePending( service, why ) && !changes.HasUnresolved() );
            ASSERT_TRUE( changes.GetCopy( key, servicePath, copy ) );
            ASSERT_TRUE( assetId == copy.assetId && !copy.packId.IsNULLOrEmpty() && 0 == copy.baseRevision && copy.baseEntries.empty() );
            ASSERT_TRUE( OnlyChange( copy, "rig-edit", CAssetWorkingCopy::ChangeNew ) );
            rigEditKey = copy.files.empty() ? CORE::CString::Empty : copy.files[ 0 ].entry.GetEntryKey();
            ASSERT_TRUE( "intermediate/sword_model.rigedit.json" == rigEditKey );
            // the service has nothing of it
            ASSERT_FALSE( vfs.FileExists( ServiceDocumentOf( servicePath ) ) );
            session.End();
        }

        // a restart: the copy is there, a new session reads it over the version of the service
        CWorkbenchChangeSet changes;
        ASSERT_TRUE( changes.Open( folder ) );
        changes.SetService( &service, key );
        CEventCount published( &changes, CWorkbenchChangeSet::PublishedEvent );
        CEventCount replaced( &changes, CWorkbenchChangeSet::FilesReplacedEvent );
        TAssetWorkingCopyVector copies;
        ASSERT_TRUE( changes.List( copies, true ) && 1 == copies.size() && OnlyChange( copies[ 0 ], "rig-edit", CAssetWorkingCopy::ChangeNew ) );
        ASSERT_TRUE( 1 == changes.CountAllChanges() );
        {
            CRigEditSession session( GUCEF_NULL );
            session.SetChangeSet( &changes );
            ASSERT_TRUE( session.Begin( MakePlace( changes, key, servicePath, servicePath ), CRigEditSession::MODE_BIND ) && WaitForSession( world, session ) );
            MATH::TFloat32Matrix4D bind;
            ASSERT_TRUE( session.HadDocument() && 1 == session.GetOperationCount() && session.GetBindWorld( "Tail", bind ) && !session.GetBindWorld( "Bone2", bind ) );
            session.End();
        }

        // diff: the content of the working copy, no base; a mapping is a second change that is discarded alone
        CORE::CDynamicBuffer content;
        ASSERT_TRUE( changes.GetEntryContent( key, servicePath, rigEditKey, false, content ) && TextOf( content ).HasSubstr( "Tail" ) >= 0 );
        CORE::CDynamicBuffer noBase;
        ASSERT_FALSE( changes.GetEntryContent( key, servicePath, rigEditKey, true, noBase ) );
        CORE::CDynamicBuffer mapping;
        const char* const mappingText = "{ \"profile\": \"serpent\" }";
        mapping.Append( mappingText, (UInt32) strlen( mappingText ) );
        CORE::CString written, problem;
        ASSERT_TRUE( changes.StoreFile( key, servicePath, ModelName, "rig-mapping", CORE::CString::Empty, CORE::CString::Empty, mapping, written, problem ) );
        ASSERT_TRUE( written.EndsWith( "intermediate/sword_model.rigmap.json" ) && 2 == changes.CountChanges( key, servicePath ) );
        // a file name that does not fit the kind is refused
        ASSERT_FALSE( changes.StoreFile( key, servicePath, ModelName, "clip", "../escape", CORE::CString::Empty, mapping, written, problem ) );
        CORE::CString::StringVector which, discarded;
        which.push_back( "intermediate/sword_model.rigmap.json" );
        ASSERT_TRUE( changes.Discard( key, servicePath, which, discarded, problem ) && 1 == discarded.size() && 1 == replaced.count );
        ASSERT_TRUE( 1 == changes.CountChanges( key, servicePath ) && !vfs.FileExists( written ) );
        // an entry without a change cannot be discarded
        ASSERT_FALSE( changes.Discard( key, servicePath, which, discarded, problem ) );

        // publication: notes are required, the preview has the plan, the apply makes revision 1
        CWorkbenchChangeSet::SPublishRequest request;
        CWorkbenchChangeSet::SPublishResult result;
        ASSERT_FALSE( changes.Publish( service, request, result ) );
        ASSERT_TRUE( CWorkbenchChangeSet::ResultNotesRequired == result.code );
        request.notes = "a tail for the sword";
        ASSERT_TRUE( changes.Publish( service, request, result ) );
        ASSERT_TRUE( 1 == result.packs.size() && !result.packs[ 0 ].previewDigest.IsNULLOrEmpty() && result.packs[ 0 ].setId.IsNULLOrEmpty() && 0 == published.count );
        ASSERT_TRUE( result.packs[ 0 ].uploadBytes > 0 && 1 == result.packs[ 0 ].assetIds.size() && assetId == result.packs[ 0 ].assetIds[ 0 ] );
        request.apply = true;
        request.previewDigests[ result.packs[ 0 ].packId ] = result.packs[ 0 ].previewDigest;
        ASSERT_TRUE( changes.Publish( service, request, result ) );
        ASSERT_TRUE( 1 == published.count && !result.packs[ 0 ].setId.IsNULLOrEmpty() && !result.packs[ 0 ].jobId.IsNULLOrEmpty() );
        CAssetWorkingCopy copy;
        ASSERT_TRUE( changes.GetCopy( key, servicePath, copy ) && CAssetWorkingCopy::StatePublishing == copy.state && changes.IsPublishing() );
        // a copy that is being published is not discarded
        ASSERT_FALSE( changes.Discard( key, servicePath, CORE::CString::StringVector(), discarded, problem ) );
        ASSERT_TRUE( WaitForPublication( world, changes, service, key, servicePath, copy ) );
        ASSERT_TRUE( 1 == copy.baseRevision && 1 == copy.publishedRevision && !copy.HasChanges() && copy.problem.IsNULLOrEmpty() );
        ASSERT_TRUE( 1 == CurrentRevision( service, assetId ) && 0 == changes.CountAllChanges() );
        // the service materialised the document in the intermediate of the pack: what the working copy holds
        CORE::CDynamicBuffer materialised;
        ASSERT_TRUE( vfs.LoadFile( materialised, ServiceDocumentOf( servicePath ), "rb" ) );
        GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "TestChanges: materialised " << materialised.GetDataSize() << " bytes, the working copy " << content.GetDataSize() << " bytes" );
        ASSERT_TRUE( TextOf( materialised ) == TextOf( content ) );
        ASSERT_TRUE( changes.GetEntryContent( key, servicePath, rigEditKey, true, content ) && TextOf( content ) == TextOf( materialised ) );

        // another workbench publishes revision 2 on the same asset
        const CORE::CString otherFolder = MakeCleanTestDir( "changes_local_other" );
        {
            CWorkbenchChangeSet other;
            ASSERT_TRUE( other.Open( otherFolder ) );
            other.SetService( &service, key );
            ASSERT_TRUE( other.StoreFile( key, servicePath, ModelName, "rig-edit", CORE::CString::Empty, CORE::CString::Empty, MakeRigEdit( "Bone1", "Spine" ), written, problem ) );
            ASSERT_TRUE( other.ResolvePending( service, problem ) );
            CAssetWorkingCopy otherCopy;
            ASSERT_TRUE( other.GetCopy( key, servicePath, otherCopy ) && 1 == otherCopy.baseRevision && OnlyChange( otherCopy, "rig-edit", CAssetWorkingCopy::ChangeModified ) );
            CWorkbenchChangeSet::SPublishRequest otherRequest;
            otherRequest.notes = "a spine";
            otherRequest.apply = true;
            ASSERT_TRUE( other.Publish( service, otherRequest, result ) );
            ASSERT_TRUE( WaitForPublication( world, other, service, key, servicePath, otherCopy ) && 2 == otherCopy.baseRevision );
        }

        // this workbench changes revision 1: its base is stale, the publication is a conflict that names the current revision
        ASSERT_TRUE( changes.StoreFile( key, servicePath, ModelName, "rig-edit", CORE::CString::Empty, CORE::CString::Empty, MakeRigEdit( "Bone2", "Fin" ), written, problem ) );
        request.previewDigests.clear();
        request.notes = "a fin";
        ASSERT_FALSE( changes.Publish( service, request, result ) );
        ASSERT_TRUE( CWorkbenchChangeSet::ResultConflict == result.code && 1 == result.packs.size() && CWorkbenchChangeSet::ResultConflict == result.packs[ 0 ].code );
        const CORE::CDataNode* conflict = result.packs[ 0 ].conflicts.FindChild( "conflict" );
        ASSERT_TRUE( GUCEF_NULL != conflict && 2 == conflict->GetAttributeValueOrChildValueByName( "currentRevision" ).AsInt64( -1, true ) &&
                     1 == conflict->GetAttributeValueOrChildValueByName( "baseRevision" ).AsInt64( -1, true ) );
        ASSERT_TRUE( changes.GetCopy( key, servicePath, copy ) && CAssetWorkingCopy::StateEditing == copy.state && copy.HasChanges() );
        // the rebase takes revision 2 as the base and keeps the change; the publication makes revision 3
        ASSERT_TRUE( changes.Rebase( service, key, servicePath, problem ) && 2 == replaced.count );
        ASSERT_TRUE( changes.GetCopy( key, servicePath, copy ) && 2 == copy.baseRevision && OnlyChange( copy, "rig-edit", CAssetWorkingCopy::ChangeModified ) );
        ASSERT_TRUE( changes.GetEntryContent( key, servicePath, rigEditKey, false, content ) && TextOf( content ).HasSubstr( "Fin" ) >= 0 );
        ASSERT_TRUE( changes.Publish( service, request, result ) );
        ASSERT_TRUE( WaitForPublication( world, changes, service, key, servicePath, copy ) && 3 == copy.baseRevision && 3 == CurrentRevision( service, assetId ) );

        // a service too old for revisions: the publication says so and the changes stay
        ASSERT_TRUE( changes.StoreFile( key, servicePath, ModelName, "rig-edit", CORE::CString::Empty, CORE::CString::Empty, MakeRigEdit( "Bone2", "Old" ), written, problem ) );
        ASSETSTORETEST::CFakeAssetStoreService old;
        ASSETSTORE::CAssetServiceInfo info;
        info.implementationId = "remote";
        info.version = "1.0.0";
        old.SetAnswer( ASSETSTORE::CAssetServiceOperations::GetServiceInfo, ASSETSTORE::ASSETSTORE_STATUS_OK, &info );
        ASSERT_FALSE( changes.Publish( old, request, result ) );
        ASSERT_TRUE( CWorkbenchChangeSet::ResultTooOld == result.code && result.message.HasSubstr( "too old" ) >= 0 && result.message.HasSubstr( "1.0.0" ) >= 0 );
        ASSERT_TRUE( 1 == changes.CountChanges( key, servicePath ) );
        CORE::CString code, text;
        ASSERT_FALSE( CWorkbenchChangeSet::CheckService( old, code, text ) );
        ASSERT_TRUE( CWorkbenchChangeSet::ResultTooOld == code );

        // discarding all of it takes the copy away: the version of the service is shown again
        ASSERT_TRUE( changes.Discard( key, servicePath, CORE::CString::StringVector(), discarded, problem ) && 1 == discarded.size() );
        ASSERT_FALSE( changes.GetCopy( key, servicePath, copy ) );
        ASSERT_TRUE( changes.List( copies, false ) && copies.empty() );
    }
    catch ( const ::GUCEF::TESTFW::STestSkipRequest& )
    {
        throw;
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

void
TestRemoteStoreChanges( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Changes: a rig edit of an asset on a read only share of a remote store (loopback DRN) is saved into its working copy, not onto the share; it survives a "
                           "restart; the publication goes over DRN with an upload of the files the service lacks and makes revision 1 there" )
    SkipWithoutWorkspace( CRiggingWorkspace::WorkspaceId );
    try
    {
        CImporterScope importer;
        SOURCESTEST::CFakeConverterHook hook;
        WBREMOTETEST::CRemoteWorld world( "changes_remote" );
        world.serverConfig.converterHook = &hook;
        CORE::CString error;
        ASSERT_TRUE( world.StartServer( error ) && world.AddPack( "Sword Pack" ) );

        // the workbench pairs and connects
        AUTH::CMemoryCredentialStore credentials;
        CWorkbenchStoreConnection connection;
        ASSERT_TRUE( connection.Initialize( &credentials ) );
        CORE::CString code;
        ASSERT_TRUE( world.OpenPairing( code, error ) );
        connection.SetSettings( world.MakeConnectionSettings() );
        AUTH::CSecretString secret( code );
        ASSERT_TRUE( connection.Pair( secret ) );
        for ( UInt32 i=0; i<4000 && CWorkbenchStoreConnection::STATE_CONNECTED != connection.GetState(); ++i )
            world.Pump( 5 );
        ASSERT_TRUE( CWorkbenchStoreConnection::STATE_CONNECTED == connection.GetState() );
        ASSETSTORE::TAssetStoreServicePtr remote = connection.GetService();
        ASSERT_TRUE( !remote.IsNULL() && !remote->IsInProcess() );

        // the share of the store, read only, as the workbench mounts it below the remote store root
        CORE::CString assetId, servicePath;
        ASSERT_TRUE( FindModel( *remote, assetId, servicePath ) );
        const CORE::CString serverRoot = world.serverConfig.primaryStore.locations[ 0 ].vfsRoot;
        ASSERT_TRUE( 0 == servicePath.HasSubstr( serverRoot + "/" ) );
        const CORE::CString shareRoot = CAssetMounter::RemoteStoreRoot + "/changestest";
        VFS::CVFS& vfs = VFS::CVfsGlobal::Instance()->GetVfs();
        const CORE::CString storeFolder = world.directory + "/store";
        ASSERT_TRUE( vfs.MountArchive( "changestest/share", storeFolder, VFS::CVFS::FileSystemArchiveTypeName, shareRoot, false, false, storeFolder ) );
        const CORE::CString sharePath = shareRoot + servicePath.CutChars( serverRoot.Length(), true );
        ASSERT_TRUE( vfs.FileExists( sharePath ) );
        CORE::CDynamicBuffer probe;
        probe.Append( "x", 1 );
        ASSERT_FALSE( vfs.StoreAsFile( ServiceDocumentOf( sharePath ), probe, 0, true ) );

        const CORE::CString key = "remote-" + world.GetEndpoint();
        const CORE::CString folder = MakeCleanTestDir( "changes_remote_copies" );
        {
            CWorkbenchChangeSet changes;
            ASSERT_TRUE( changes.Open( folder ) );
            changes.SetService( remote.GetPointerAlways(), key );
            CRigEditSession session( GUCEF_NULL );
            session.SetChangeSet( &changes );
            ASSERT_TRUE( session.Begin( MakePlace( changes, key, servicePath, sharePath ), CRigEditSession::MODE_BIND ) && WaitForSession( world, session ) );
            CORE::CString message;
            ASSERT_TRUE( session.Commit( CRigEditOperations::MakeRenameBone( "Bone2", "Tail" ), message ) && session.Save() );
            ASSERT_FALSE( vfs.FileExists( ServiceDocumentOf( sharePath ) ) );
            CORE::CString why;
            ASSERT_TRUE( changes.ResolvePending( *remote, why ) );
            CAssetWorkingCopy copy;
            ASSERT_TRUE( changes.GetCopy( key, servicePath, copy ) && assetId == copy.assetId && 0 == copy.baseRevision && OnlyChange( copy, "rig-edit", CAssetWorkingCopy::ChangeNew ) );
            session.End();
        }

        // after a restart the copy is there and is published over DRN
        CWorkbenchChangeSet changes;
        ASSERT_TRUE( changes.Open( folder ) );
        changes.SetService( remote.GetPointerAlways(), key );
        TAssetWorkingCopyVector copies;
        ASSERT_TRUE( changes.List( copies, true ) && 1 == copies.size() && servicePath == copies[ 0 ].servicePath );
        {
            CRigEditSession session( GUCEF_NULL );
            session.SetChangeSet( &changes );
            ASSERT_TRUE( session.Begin( MakePlace( changes, key, servicePath, sharePath ), CRigEditSession::MODE_BIND ) && WaitForSession( world, session ) );
            ASSERT_TRUE( session.HadDocument() && 1 == session.GetOperationCount() );
            session.End();
        }
        CWorkbenchChangeSet::SPublishRequest request;
        request.notes = "a tail, from the workbench over DRN";
        request.apply = true;
        CWorkbenchChangeSet::SPublishResult result;
        ASSERT_TRUE( changes.Publish( *remote, request, result ) );
        ASSERT_TRUE( 1 == result.packs.size() && !result.packs[ 0 ].setId.IsNULLOrEmpty() && result.uploadBytes > 0 );
        CAssetWorkingCopy copy;
        ASSERT_TRUE( WaitForPublication( world, changes, *remote, key, servicePath, copy ) );
        ASSERT_TRUE( 1 == copy.baseRevision && !copy.HasChanges() && 1 == CurrentRevision( *world.serverService, assetId ) );
        // the share shows what the service materialised
        CORE::CDynamicBuffer materialised;
        ASSERT_TRUE( vfs.LoadFile( materialised, ServiceDocumentOf( sharePath ), "rb" ) && TextOf( materialised ).HasSubstr( "Tail" ) >= 0 );
        vfs.UnmountArchiveByName( "changestest/share" );
        connection.Disconnect();
        for ( UInt32 i=0; i<200 && connection.IsBusy(); ++i )
            world.Pump( 5 );
    }
    catch ( const ::GUCEF::TESTFW::STestSkipRequest& )
    {
        throw;
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

void
TestShellPlace( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Changes: the shell puts the rig edit document of an asset of a store pack into its working copy with the document of the service as the base to read, and "
                           "converts it in the workbench cache with Apply and cook; a model outside a pack keeps the rig edit folder of the cache" )
    SkipWithoutWorkspace( CRiggingWorkspace::WorkspaceId );
    try
    {
        if ( GetMainTestWindow().IsNULL() )
            GUCEF_TESTFW_SKIP( GetNoWindowReason().C_String() );
        const CORE::CString dir = MakeCleanTestDir( "changes_shell_store" );
        ASSERT_TRUE( WriteTestFile( dir + "/original/site/pack/Models/model.gltf", BuildTestGltf() ) );
        CORE::CreateDirs( dir + "/intermediate/site/pack/Models" );
        ASSERT_TRUE( WriteTestFile( dir + "/loose/model.gltf", BuildTestGltf() ) );
        CAssetMounter mounter;
        ASSERT_TRUE( mounter.Mount( CAssetMounter::LocalStoreRoot, dir ) );
        GUI::TGuiContextPtr contextPtr = CreateWorkbenchContext();
        ASSERT_TRUE( !contextPtr.IsNULL() );
        CAssetCapture capture( GetMainTestWindow(), GetTestBackend() );
        ASSERT_TRUE( capture.Initialize( 64 ) );
        {
            CWorkbenchShell shell( mounter, &GetTestBackend() );
            const CORE::CString cache = MakeCleanTestDir( "changes_shell_cache" );
            ASSERT_TRUE( shell.Initialize( *contextPtr->AsGUIContext(), &capture, cache ) );
            ASSERT_TRUE( shell.GetChangeSet()->IsOpen() && CORE::DirExists( cache + "_working-copies" ) );
            const CORE::CString model = CAssetMounter::LocalStoreRoot + "/original/site/pack/Models/model.gltf";
            CRigEditSession::SPlace place;
            ASSERT_TRUE( shell.GetRigEditPlace( model, place ) && !place.quickLook );
            ASSERT_TRUE( CWorkbenchChangeSet::LocalServiceKey == place.serviceKey && model == place.servicePath && "Models/model.gltf" == place.assetPath );
            ASSERT_TRUE( 0 == place.documentVfsPath.HasSubstr( "/" + shell.GetChangeSet()->GetStore().GetRootVfsPath() + "/" ) &&
                         place.documentVfsPath.EndsWith( "/intermediate/model.rigedit.json" ) );
            ASSERT_TRUE( "/" + CAssetMounter::LocalStoreRoot + "/intermediate/site/pack/Models/model.rigedit.json" == place.baseDocumentVfsPath );
            ASSERT_TRUE( place.documentLocation.HasSubstr( "working copy" ) >= 0 && place.documentLocation.HasSubstr( "_working-copies" ) >= 0 );
            ASSERT_TRUE( !place.cookRequest.cacheFolder.IsNULLOrEmpty() && "Models/model.gltf" == place.cookRequest.assetPath &&
                         place.cookRequest.sourceFolder.EndsWith( "/original/site/pack" ) && place.cookRequest.cook );
            // the mapping follows the place of the rig edit document
            CRigEditSession::SPlace loose;
            ASSERT_TRUE( shell.GetRigEditPlace( CAssetMounter::LocalStoreRoot + "/loose/model.gltf", loose ) && loose.quickLook && loose.servicePath.IsNULLOrEmpty() );
            shell.Shutdown();
        }
        capture.Shutdown();
        mounter.UnmountAll();
    }
    catch ( const ::GUCEF::TESTFW::STestSkipRequest& )
    {
        throw;
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

/** tools/call on the rig of the test; pumps the rig, the shell and the world until the response is there */
bool
CallTool( TESTFW::CTestMcpRig& rig, WBREMOTETEST::CRemoteWorld& world, CWorkbenchShell& shell, UInt32& nextId, const CORE::CString& params,
          const CORE::CString& capabilities, CORE::CDataNode& response )
{
    const CORE::CString idText = CORE::UInt32ToString( ++nextId );
    if ( !rig.Send( TESTFW::CTestMcpRig::MakeRequest( idText, "tools/call", params, capabilities ) ) )
        return false;
    for ( UInt32 i=0; i<6000; ++i )
    {
        if ( rig.GetChannel().FindResponse( idText, response ) )
            return true;
        rig.Pump();
        shell.Update( 5 );
        world.Pump( 5 );
    }
    return false;
}

CORE::CString
StructuredText( const CORE::CDataNode& response, const CORE::CString& name )
{
    const CORE::CDataNode* content = TESTFW::CTestMcpRig::GetStructuredContent( response );
    return GUCEF_NULL == content ? CORE::CString::Empty : content->GetAttributeValueOrChildValueByName( name ).AsString( CORE::CString::Empty, true );
}

CORE::CString
ErrorCodeOf( const CORE::CDataNode& response )
{
    const CORE::CDataNode* content = TESTFW::CTestMcpRig::GetStructuredContent( response );
    const CORE::CDataNode* error = GUCEF_NULL == content ? GUCEF_NULL : content->FindChild( "error" );
    return GUCEF_NULL == error ? CORE::CString::Empty : error->GetAttributeValueOrChildValueByName( "code" ).AsString( CORE::CString::Empty, true );
}

void
TestMcpPublish( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Changes: revision_publish of the workbench takes its files from the working copy: a pack whose licence forbids machine changes is refused for the agent; "
                           "on an owned pack the preview gives the plan and a change token, the apply confirmed by the owner publishes revision 1 on the real service as the agent, "
                           "changes_list shows the copy publishing and then clean" )
    SkipWithoutWorkspace( CRiggingWorkspace::WorkspaceId );
    try
    {
        if ( GetMainTestWindow().IsNULL() )
            GUCEF_TESTFW_SKIP( GetNoWindowReason().C_String() );
        SOURCESTEST::CFakeConverterHook hook;
        WBREMOTETEST::CRemoteWorld world( "changes_mcp" );
        world.serverConfig.converterHook = &hook;
        // one publication of a pack in an hour: the second preview of this test has to say that its apply would be refused
        world.serverConfig.reprocess.maxPublishesPerPackPerHour = 1;
        CORE::CString error;
        ASSERT_TRUE( world.StartServer( error ) && world.AddPack( "Sword Pack" ) && AddOwnedPack( world, "Lantern Pack" ) );
        CORE::CString restrictedId, restrictedPath, assetId, servicePath;
        ASSERT_TRUE( FindModel( *world.serverService, restrictedId, restrictedPath ) && FindModel( *world.serverService, assetId, servicePath, "lantern" ) );
        ASSERT_TRUE( restrictedId != assetId );

        CAssetMounter mounter;
        GUI::TGuiContextPtr contextPtr = CreateWorkbenchContext();
        ASSERT_TRUE( !contextPtr.IsNULL() );
        CAssetCapture capture( GetMainTestWindow(), GetTestBackend() );
        ASSERT_TRUE( capture.Initialize( 64 ) );
        {
            CWorkbenchShell shell( mounter, &GetTestBackend() );
            // the working copies lie beside the cache: those of an earlier run are of other assets
            MakeCleanTestDir( "changes_mcp_cache_working-copies" );
            ASSERT_TRUE( shell.Initialize( *contextPtr->AsGUIContext(), &capture, MakeCleanTestDir( "changes_mcp_cache" ) ) );
            TWorkbenchChangeSetPtr changes = shell.GetChangeSet();
            const CORE::CString key = changes->GetServiceKey();
            CORE::CString written, problem;
            ASSERT_TRUE( changes->StoreFile( key, restrictedPath, ModelName, "rig-edit", CORE::CString::Empty, CORE::CString::Empty, MakeRigEdit( "Bone2", "Tail" ), written, problem ) );
            {
                CWorkbenchAutomation automation( shell );
                TESTFW::CTestMcpRig rig( "local:changes" );
                CWorkbenchAutomationInbox inbox( automation, rig.GetPulseGenerator() );
                CWorkbenchToolRuntime::SSettings settings;
                settings.host = "headless";
                settings.groups.insert( CWorkbenchToolCatalogue::GroupPublish );
                ASSETSTORE::CAssetToolSetSettings toolSettings;
                toolSettings.name = "changesmcp";
                CWorkbenchToolSet tools( inbox, world.serverService, toolSettings, settings );
                ASSERT_TRUE( tools.RegisterInto( rig.GetServer(), error ) );
                UInt32 nextId = 0;
                CORE::CDataNode response;
                const char* const capabilities = "{\"elicitation\":{\"form\":{}}}";

                ASSERT_TRUE( CallTool( rig, world, shell, nextId, "\"name\":\"changes_list\",\"arguments\":{}", "{}", response ) && "1" == StructuredText( response, "total" ) );
                // the licence of the sword pack carries noMachineLearning: an agent does not change it; the changes stay
                ASSERT_TRUE( CallTool( rig, world, shell, nextId, "\"name\":\"revision_publish\",\"arguments\":{\"notes\":\"a tail\"}", "{}", response ) &&
                             "licence-refused" == ErrorCodeOf( response ) );
                CORE::CString::StringVector discarded;
                ASSERT_TRUE( changes->Discard( key, restrictedPath, CORE::CString::StringVector(), discarded, problem ) && 1 == discarded.size() );
                // a copy without changes left of a pack that was taken in again: it names an asset the service does not have
                ASSERT_TRUE( changes->StoreFile( key, servicePath, ModelName, "rig-edit", CORE::CString::Empty, CORE::CString::Empty, MakeRigEdit( "Bone1", "Old" ), written, problem ) );
                CAssetWorkingCopy former;
                ASSERT_TRUE( changes->GetCopy( key, servicePath, former ) );
                former.packId = "pkformer";
                former.assetId = "asformer";
                former.baseRevision = 3;
                former.GetEntries( former.baseEntries );
                ASSERT_TRUE( !former.HasChanges() && changes->GetStore().Save( former ) );
                ASSERT_TRUE( changes->StoreFile( key, servicePath, ModelName, "rig-edit", CORE::CString::Empty, CORE::CString::Empty, MakeRigEdit( "Bone2", "Tail" ), written, problem ) );
                ASSERT_TRUE( CallTool( rig, world, shell, nextId, "\"name\":\"revision_publish\",\"arguments\":{\"notes\":\"a tail\"}", "{}", response ) );
                const CORE::CString token = StructuredText( response, "changeToken" );
                ASSERT_TRUE( !token.IsNULLOrEmpty() && "false" == StructuredText( response, "written" ) && StructuredText( response, "uploadBytes" ) != "0" );
                const CORE::CString apply = "\"name\":\"revision_publish\",\"arguments\":{\"notes\":\"a tail\",\"apply\":true,\"changeToken\":\"" + token + "\"}";
                ASSERT_TRUE( CallTool( rig, world, shell, nextId, apply, capabilities, response ) );
                const CORE::CDataNode* result = TESTFW::CTestMcpRig::GetResult( response );
                const CORE::CString state = GUCEF_NULL == result ? CORE::CString::Empty : result->GetAttributeValueOrChildValueByName( "requestState" ).AsString( CORE::CString::Empty, true );
                ASSERT_TRUE( !state.IsNULLOrEmpty() );
                ASSERT_TRUE( CallTool( rig, world, shell, nextId, apply + ",\"inputResponses\":{\"confirm\":{\"action\":\"accept\",\"content\":{\"confirm\":true}}},\"requestState\":\"" + state + "\"",
                                       capabilities, response ) );
                ASSERT_TRUE( "true" == StructuredText( response, "written" ) && "agent" == StructuredText( response, "authorKind" ) );
                CAssetWorkingCopy copy;
                ASSERT_TRUE( changes->GetCopy( key, servicePath, copy ) && CAssetWorkingCopy::StatePublishing == copy.state && assetId == copy.assetId );
                // changes_list asks the service about the publication until its job ended
                bool clean = false;
                for ( UInt32 i=0; i<300 && !clean; ++i )
                {
                    world.Pump( 100 );
                    ASSERT_TRUE( CallTool( rig, world, shell, nextId, "\"name\":\"changes_list\",\"arguments\":{}", "{}", response ) );
                    clean = "0" == StructuredText( response, "total" );
                }
                ASSERT_TRUE( clean && changes->GetCopy( key, servicePath, copy ) && 1 == copy.baseRevision && 1 == CurrentRevision( *world.serverService, assetId ) );
                ASSETSTORE::CAssetServiceDocument history;
                ASSERT_TRUE( ASSETSTORE::ASSETSTORE_STATUS_OK == world.serverService->GetAssetRevisions( assetId, 0, 10, history ) );
                const CORE::CDataNode* revisions = history.document.FindChild( "revisions" );
                ASSERT_TRUE( GUCEF_NULL != revisions && 1 == revisions->GetNrOfDirectChildNodes() &&
                             "agent" == (*revisions->ConstBegin())->GetAttributeValueOrChildValueByName( "authorKind" ).AsString() &&
                             "a tail" == (*revisions->ConstBegin())->GetAttributeValueOrChildValueByName( "notes" ).AsString() );
                // the history names the client that asked, not the workbench
                ASSERT_TRUE( "gucef-test-client" == (*revisions->ConstBegin())->GetAttributeValueOrChildValueByName( "authorClient" ).AsString() );
                // nothing is left to publish
                ASSERT_TRUE( CallTool( rig, world, shell, nextId, "\"name\":\"revision_publish\",\"arguments\":{\"notes\":\"again\"}", "{}", response ) && "no-changes" == ErrorCodeOf( response ) );

                // the publications of the pack are used up: the preview says so and gives no token, so nobody is asked
                ASSERT_TRUE( changes->StoreFile( key, servicePath, ModelName, "rig-edit", CORE::CString::Empty, CORE::CString::Empty, MakeRigEdit( "Bone1", "Neck" ), written, problem ) );
                ASSERT_TRUE( CallTool( rig, world, shell, nextId, "\"name\":\"revision_publish\",\"arguments\":{\"notes\":\"a neck\"}", "{}", response ) );
                ASSERT_TRUE( StructuredText( response, "applyRefused" ).HasSubstr( "maxPublishesPerPackPerHour", true ) >= 0 );
                ASSERT_TRUE( StructuredText( response, "changeToken" ).IsNULLOrEmpty() && "false" == StructuredText( response, "written" ) );
                ASSERT_TRUE( 1 == CurrentRevision( *world.serverService, assetId ) );
                tools.Unregister( 2000 );
                inbox.Close();
            }
            shell.Shutdown();
        }
        capture.Shutdown();
    }
    catch ( const ::GUCEF::TESTFW::STestSkipRequest& )
    {
        throw;
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

}

/*-------------------------------------------------------------------------*/

void
PerformAssetWorkbenchChangeSetTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( "AssetWorkbench.Changes" );

    TestLocalStoreChanges();
    TestRemoteStoreChanges();
    TestShellPlace();
    TestMcpPublish();
}

/*-------------------------------------------------------------------------*/
