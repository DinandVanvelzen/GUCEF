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

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#ifndef GUCEF_VFS_CVFSGLOBAL_H
#include "gucefVFS_CVfsGlobal.h"
#define GUCEF_VFS_CVFSGLOBAL_H
#endif /* GUCEF_VFS_CVFSGLOBAL_H ? */

#include "gucefGUI_CLayoutLint.h"
#include "gucefGUI_CTextEditor.h"
#include "gucefGUI_CTabControl.h"
#include "gucefGUI_CStatusStripForm.h"
#include "gucefGUI_CDeveloperConsoleForm.h"
#include "gucefASSETSTORE_CAssetServiceOperations.h"
#include "gucefASSETSTORE_CAssetStoreSafeNames.h"
#include "AssetConverterLib_CAssetConverterGlobal.h"
#include "AssetConverterLib_CAssetPluginRegistry.h"
#include "AssetConverterLib_CIAssetImporter.h"
#include "AssetConverterLib_CAssetPackContext.h"
#include "AssetConverterLib_CConversionReport.h"
#include "AssetConverterLib_CCanonicalJson.h"
#include "AssetConverterLib_CRigEditDocument.h"
#include "AssetConverterLib_CVfsPaths.h"
#include "AssetConverterLib_CAssetScene.h"
#include "AssetWorkbenchLib.h"
#include "AssetWorkbenchLib_CWorkbenchChangeSetTaskData.h"
#include "AssetWorkbenchLib_CWorkbenchChangesController.h"
#include "AssetWorkbenchLib_CChangesPanelForm.h"
#include "AssetWorkbenchLib_CPublishRevisionForm.h"
#include "AssetWorkbenchLib_CAssetHistoryForm.h"
#include "AssetWorkbenchLib_CPrimaryStoreSearchModel.h"
#include "AssetWorkbenchLib_CAssetStoreTransferModel.h"
#include "AssetWorkbenchLib_CWorkbenchJobFilter.h"

#include "TestAssetWorkbenchSupport.h"
#include "TestAssetWorkbenchAssets.h"
#include "TestFakeConverterHook.h"
#include "TestFakeAssetStoreService.h"
#include "TestWorkbenchRemoteWorld.h"
#include "TestAssetWorkbenchChangesUi.h"

/* near and far are macros of the Windows headers, undefine them so they can be used as identifiers */
#ifdef near
#undef near
#endif
#ifdef far
#undef far
#endif

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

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
const Int32 g_lintSizes[][ 2 ] = { { 1280, 720 }, { 1600, 900 }, { 1920, 1080 }, { 3440, 1440 } };
const UInt32 g_lintSizeCount = 4;

/** The importer of these tests: the model of a pack is read as the skinned test tube (joints Bone0, Bone1, Bone2) */
class CChangesUiTubeImporter : public ASSETCONVERTER::CIAssetImporter
{
    public:

    virtual CORE::CString GetName( void ) const { return "changesuitube"; }
    virtual UInt32 GetVersion( void ) const { return 1; }
    virtual bool CanImport( const CORE::CString& vfsPath, ASSETCONVERTER::CAssetPackContext& ) const { return 0 <= vfsPath.HasSubstr( ModelName, false ); }
    virtual bool Import( const CORE::CString&, ASSETCONVERTER::CAssetPackContext&, ASSETCONVERTER::CAssetScene& out, ASSETCONVERTER::CConversionReport& )
    {
        BuildTestTubeScene( out, true );
        return true;
    }
};

class CImporterScope
{
    public:

    CImporterScope( void )
    {
        ASSETCONVERTER::CAssetConverterGlobal::Instance()->GetPluginRegistry().RegisterImporter( ASSETCONVERTER::TAssetImporterPtr( GUCEF_NEW CChangesUiTubeImporter() ) );
    }

    ~CImporterScope()
    {
        ASSETCONVERTER::CAssetConverterGlobal::Instance()->GetPluginRegistry().UnregisterImporter( "changesuitube" );
    }
};

/** Counts the events of one id of a notifier */
class CEventCount : public CORE::CObserver
{
    public:

    UInt32 count;
    CORE::CString lastText;

    CEventCount( CORE::CNotifier* notifier, const CORE::CEvent& id ) : CORE::CObserver(), count( 0 ), lastText(), m_id( id ) { SubscribeTo( notifier, id ); }
    virtual ~CEventCount() { UnsubscribeAllFromObserver(); }

    virtual void OnNotify( CORE::CNotifier* notifier, const CORE::CEvent& id, CORE::CICloneable* eventData ) GUCEF_VIRTUAL_OVERRIDE
    {
        if ( id != m_id )
            return;
        ++count;
        const CORE::TCloneableString* text = dynamic_cast< const CORE::TCloneableString* >( eventData );
        lastText = GUCEF_NULL == text ? CORE::CString::Empty : text->GetData();
    }

    private:

    CORE::CEvent m_id;
};

/** The lines the log gets that hold a text */
class CLineWatch : public CORE::CILogger
{
    public:

    CLineWatch( void ) : CORE::CILogger(), m_lines(), m_lock() { CORE::CCoreGlobal::Instance()->GetLogManager().AddLogger( this ); }
    virtual ~CLineWatch() GUCEF_VIRTUAL_OVERRIDE { CORE::CCoreGlobal::Instance()->GetLogManager().RemoveLogger( this ); }

    bool Has( const CORE::CString& words )
    {
        CORE::CCoreGlobal::Instance()->GetLogManager().FlushLogs();
        MT::CScopeMutex lock( m_lock );
        for ( size_t i=0; i<m_lines.size(); ++i )
            if ( m_lines[ i ].HasSubstr( words, true ) >= 0 )
                return true;
        return false;
    }

    void Clear( void )
    {
        CORE::CCoreGlobal::Instance()->GetLogManager().FlushLogs();
        MT::CScopeMutex lock( m_lock );
        m_lines.clear();
    }

    virtual void Log( const CORE::TLogMsgType, const Int32, const CORE::CString& logMessage, const TSystemThreadId, const CORE::CTimestamp& ) GUCEF_VIRTUAL_OVERRIDE
    {
        MT::CScopeMutex lock( m_lock );
        m_lines.push_back( logMessage );
    }

    virtual void Log( const CORE::TLogMsgType t, const Int32 l, const CORE::CVariantStream& m, const TSystemThreadId id, const CORE::CTimestamp& ts ) GUCEF_VIRTUAL_OVERRIDE { Log( t, l, m.ToString(), id, ts ); }
    virtual void LogWithoutFormatting( const CORE::TLogMsgType t, const Int32 l, const CORE::CString& m, const TSystemThreadId id, const CORE::CTimestamp& ts ) GUCEF_VIRTUAL_OVERRIDE { Log( t, l, m, id, ts ); }
    virtual void LogWithoutFormatting( const CORE::TLogMsgType t, const Int32 l, const CORE::CVariantStream& m, const TSystemThreadId id, const CORE::CTimestamp& ts ) GUCEF_VIRTUAL_OVERRIDE { Log( t, l, m.ToString(), id, ts ); }
    virtual void FlushLog( void ) GUCEF_VIRTUAL_OVERRIDE {}
    virtual void SetMinimalLogLevel( const Int32 ) GUCEF_VIRTUAL_OVERRIDE {}
    virtual Int32 GetMinimalLogLevel( void ) const GUCEF_VIRTUAL_OVERRIDE { return CORE::LOGLEVEL_EVERYTHING; }

    private:

    CORE::CString::StringVector m_lines;
    MT::CMutex m_lock;
};

bool
FindModel( ASSETSTORE::CIAssetStoreService& service, CORE::CString& assetId, CORE::CString& servicePath, const CORE::CString& text )
{
    ASSETSTORE::CAssetSearchQuery query;
    query.m_text = text;
    ASSETSTORE::CAssetSearchResultPage page;
    if ( ASSETSTORE::ASSETSTORE_STATUS_OK != service.Search( query, page ) )
        return false;
    for ( size_t h=0; h<page.m_hits.size(); ++h )
    {
        ASSETSTORE::CAssetFileSet files;
        if ( ASSETSTORE::ASSETSTORE_STATUS_OK == service.GetAssetFileSet( page.m_hits[ h ].m_assetId, files ) && files.mainVfsPath.EndsWith( ModelName ) )
        {
            assetId = page.m_hits[ h ].m_assetId;
            servicePath = ASSETCONVERTER::CVfsPaths::Normalize( files.mainVfsPath );
            while ( !servicePath.IsNULLOrEmpty() && '/' == servicePath[ 0 ] )
                servicePath = servicePath.CutChars( 1, true );
            return true;
        }
    }
    return false;
}

/** The hit of an asset in a search of the service */
bool
FindHit( ASSETSTORE::CIAssetStoreService& service, const ASSETSTORE::CAssetSearchQuery& query, const CORE::CString& assetId, ASSETSTORE::CAssetSearchHit& hit )
{
    ASSETSTORE::CAssetSearchResultPage page;
    if ( ASSETSTORE::ASSETSTORE_STATUS_OK != service.Search( query, page ) )
        return false;
    for ( size_t h=0; h<page.m_hits.size(); ++h )
    {
        if ( page.m_hits[ h ].m_assetId == assetId )
        {
            hit = page.m_hits[ h ];
            return true;
        }
    }
    return false;
}

/** A pack on the disk of the world, ingested by its service; waits until a search for the word finds it */
bool
IngestPack( WBREMOTETEST::CRemoteWorld& world, const CORE::CString& packName, const CORE::CString& tag, bool withTexture, const CORE::CString& word )
{
    const CORE::CString pack = world.directory + "/packs/" + packName;
    CORE::CreateDirs( pack + "/Textures" );
    if ( !WriteTestFile( pack + "/pack.json", "{ \"title\": \"" + packName + "\", \"author\": \"Lamp Works\", \"tags\": [ \"" + tag + "\" ], \"licence\": { \"name\": \"CC BY 4.0\" } }" ) ||
         !WriteTestFile( pack + "/" + ModelName, BuildTestGltf() + "\n" ) )
        return false;
    if ( withTexture && !WriteTestPng( pack + "/Textures/lantern_d.png", 16, 8 ) )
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
        query.m_text = word;
        ASSETSTORE::CAssetSearchResultPage page;
        if ( ASSETSTORE::ASSETSTORE_STATUS_OK == world.serverService->Search( query, page ) && page.m_total >= 1 )
            return true;
    }
    return false;
}

/** Pumps the world until no ingest of its service runs */
bool
WaitIngestsEnded( WBREMOTETEST::CRemoteWorld& world )
{
    for ( UInt32 i=0; i<2000; ++i )
    {
        world.Pump( 10 );
        ASSETSTORE::CAssetJobPage jobs;
        if ( ASSETSTORE::ASSETSTORE_STATUS_OK != world.serverService->ListJobs( CORE::CString::Empty, 200, jobs ) )
            continue;
        bool running = false;
        for ( size_t j=0; j<jobs.entries.size() && !running; ++j )
            running = "ingest" == jobs.entries[ j ].kind && !jobs.entries[ j ].IsEnded();
        if ( !running )
            return true;
    }
    return false;
}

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

Int64
CurrentRevision( ASSETSTORE::CIAssetStoreService& service, const CORE::CString& assetId )
{
    ASSETSTORE::CAssetServiceDocument revisions;
    if ( ASSETSTORE::ASSETSTORE_STATUS_OK != service.GetAssetRevisions( assetId, 0, 10, revisions ) )
        return -1;
    return revisions.document.GetAttributeValueOrChildValueByName( "currentRevision" ).AsInt64( -1, true );
}

/** Pumps the world and the events of the change set until the future is ready */
bool
WaitFor( WBREMOTETEST::CRemoteWorld& world, CWorkbenchChangeSet& changes, const CORE::CFutureResult& future )
{
    for ( UInt32 i=0; i<6000 && !future.IsReady(); ++i )
    {
        world.Pump( 5 );
        changes.Update();
    }
    changes.Update();
    return future.IsReady();
}

/** A service that says it is version 1.0.0, from before the revisions */
ASSETSTORE::TAssetStoreServicePtr
MakeOldService( void )
{
    ASSETSTORETEST::CFakeAssetStoreService* old = GUCEF_NEW ASSETSTORETEST::CFakeAssetStoreService();
    ASSETSTORE::CAssetServiceInfo info;
    info.implementationId = "remote";
    info.version = "1.0.0";
    old->SetAnswer( ASSETSTORE::CAssetServiceOperations::GetServiceInfo, ASSETSTORE::ASSETSTORE_STATUS_OK, &info );
    return ASSETSTORE::TAssetStoreServicePtr( CORE::CTSharedPtr< ASSETSTORE::CIAssetStoreService, MT::CMutex >( old ) );
}

/** A service with the revisions that refuses every publication for the licence of the pack */
class CLicenceRefusingService : public ASSETSTORETEST::CFakeAssetStoreService
{
    public:

    virtual ASSETSTORE::TAssetStoreStatus PublishRevision( const CORE::CString&, const ASSETSTORE::CAssetRevisionRequest&, ASSETSTORE::CAssetServiceDocument& result ) GUCEF_VIRTUAL_OVERRIDE
    {
        result.Clear();
        result.status = ASSETSTORE::ASSETSTORE_STATUS_REFUSED;
        result.message = "LICENCE_RESTRICTED: the licence of the pack does not allow changes by this caller";
        result.document.SetName( "refusal" );
        result.document.SetNodeType( GUCEF_DATATYPE_OBJECT );
        result.document.SetAttribute( "problemCode", "LICENCE_RESTRICTED" );
        return result.status;
    }
};

ASSETSTORE::TAssetStoreServicePtr
MakeLicenceRefusingService( void )
{
    ASSETSTORETEST::CFakeAssetStoreService* fake = GUCEF_NEW CLicenceRefusingService();
    ASSETSTORE::CAssetServiceInfo info;
    info.implementationId = "remote";
    info.version = "1.1.0";
    info.hasOperations = true;
    info.operations.insert( ASSETSTORE::CAssetServiceOperations::PublishRevision );
    info.operations.insert( ASSETSTORE::CAssetServiceOperations::GetAssetRevisions );
    info.operations.insert( ASSETSTORE::CAssetServiceOperations::GetRevisionSet );
    info.operations.insert( ASSETSTORE::CAssetServiceOperations::GetRevisionFile );
    info.operations.insert( ASSETSTORE::CAssetServiceOperations::SetCurrentRevision );
    info.capabilities.insert( "revisions" );
    fake->SetAnswer( ASSETSTORE::CAssetServiceOperations::GetServiceInfo, ASSETSTORE::ASSETSTORE_STATUS_OK, &info );
    return ASSETSTORE::TAssetStoreServicePtr( CORE::CTSharedPtr< ASSETSTORE::CIAssetStoreService, MT::CMutex >( fake ) );
}

/** The window, the shell and the world of a case of the interface */
class CUiFixture
{
    public:

    GUI::TGuiContextPtr contextPtr;
    GUI::CGUIContext* context;
    CAssetCapture* capture;
    CAssetMounter mounter;
    CWorkbenchShell* shell;
    WBREMOTETEST::CRemoteWorld& world;
    bool ready;

    CUiFixture( WBREMOTETEST::CRemoteWorld& theWorld, const CORE::CString& name )
        : contextPtr()
        , context( GUCEF_NULL )
        , capture( GUCEF_NULL )
        , mounter()
        , shell( GUCEF_NULL )
        , world( theWorld )
        , ready( false )
    {
        contextPtr = CreateWorkbenchContext();
        context = contextPtr.IsNULL() ? GUCEF_NULL : contextPtr->AsGUIContext();
        if ( GUCEF_NULL == context )
            return;
        capture = GUCEF_NEW CAssetCapture( GetMainTestWindow(), GetTestBackend() );
        if ( !capture->Initialize( 64 ) )
            return;
        shell = GUCEF_NEW CWorkbenchShell( mounter, &GetTestBackend() );
        ready = shell->Initialize( *context, capture, MakeCleanTestDir( name + "_cache" ) );
    }

    ~CUiFixture()
    {
        if ( GUCEF_NULL != shell )
        {
            shell->Shutdown();
            GUCEF_DELETE shell;
        }
        contextPtr.Unlink();
        if ( GUCEF_NULL != capture )
        {
            capture->Shutdown();
            GUCEF_DELETE capture;
        }
        mounter.UnmountAll();
    }

    IMAGE::TPixelMapPtr Frames( UInt32 count )
    {
        IMAGE::TPixelMapPtr pixels;
        for ( UInt32 i=0; i<count; ++i )
        {
            world.Pump( 2 );
            shell->Update( 5 );
            RenderTestWindowFrame( &pixels );
        }
        return pixels;
    }

    /** The layout lint of a part of the window at the sizes of the matrix of the workbench: the findings at warning level and above */
    UInt32 Lint( GUI::CWidget* root, const char* title )
    {
        UInt32 problems = 0;
        for ( UInt32 s=0; s<g_lintSizeCount; ++s )
        {
            context->SetLogicalResolution( g_lintSizes[ s ][ 0 ], g_lintSizes[ s ][ 1 ] );
            Frames( 3 );
            GUI::CLayoutLintOptions options;
            options.root = root;
            GUI::TLayoutLintFindingVector findings;
            GUI::CLayoutLint lint;
            lint.Run( *context, options, findings );
            const UInt32 found = GUI::CLayoutLint::CountAtLeast( findings, GUI::LAYOUTLINTSEVERITY_WARNING );
            if ( 0 != found )
                GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "ChangesUi lint " << title << " at " << g_lintSizes[ s ][ 0 ] << "x" << g_lintSizes[ s ][ 1 ] << ": " << GUI::CLayoutLint::Report( findings, 20 ) );
            problems += found;
        }
        context->SetLogicalResolution( 0, 0 );
        Frames( 2 );
        return problems;
    }

    /** A picture of the window at its own size, with the pointer outside of it */
    void Picture( const CORE::CString& name )
    {
        context->InjectMouseMove( -100, -100 );
        IMAGE::TPixelMapPtr pixels = Frames( 4 );
        if ( !pixels.IsNULL() )
            DumpPicture( pixels, "changes_" + name + "_" + CORE::UInt32ToString( pixels->GetWidthInPixels() ) + "x" + CORE::UInt32ToString( pixels->GetHeightInPixels() ) );
    }
};

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      TESTS                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

void
TestAsyncForms( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "ChangesUi: the working copies on the pool: a save records the copy without asking the service, ResolveAsync takes the base, "
                           "PublishAsync previews and publishes with progress events on the thread of the events, RefreshAsync follows the job to revision 1, "
                           "FetchRevisionAsync writes its files, MakeCurrentAsync makes revision 0 current again, RebaseAsync after a conflict; a service too old "
                           "for revisions answers too-old through the pool as well" )
    try
    {
        CImporterScope importer;
        SOURCESTEST::CFakeConverterHook hook;
        WBREMOTETEST::CRemoteWorld world( "changesui_async" );
        world.serverConfig.converterHook = &hook;
        CORE::CString error;
        ASSERT_TRUE( world.StartServer( error ) && world.AddPack( "Sword Pack" ) );
        ASSETSTORE::CIAssetStoreService& service = *world.serverService;
        CORE::CString assetId, servicePath;
        ASSERT_TRUE( FindModel( service, assetId, servicePath, "sword" ) );
        const CORE::CString key = CWorkbenchChangeSet::LocalServiceKey;

        TWorkbenchChangeSetPtr changes( GUCEF_NEW CWorkbenchChangeSet() );
        ASSERT_TRUE( changes->Open( MakeCleanTestDir( "changesui_async_copies" ) ) );
        changes->SetService( world.serverService.GetPointerAlways(), key );
        CEventCount progress( changes.GetPointerAlways(), CWorkbenchChangeSet::PublishProgressEvent );
        CLineWatch watch;
        CEventCount published( changes.GetPointerAlways(), CWorkbenchChangeSet::PublishedEvent );

        // the save records the copy; its base is not asked for
        CORE::CString written, problem;
        ASSERT_TRUE( changes->StoreFile( key, servicePath, ModelName, "rig-edit", CORE::CString::Empty, CORE::CString::Empty, MakeRigEdit( "Bone2", "Tail" ), written, problem ) );
        CAssetWorkingCopy copy;
        ASSERT_TRUE( changes->GetCopy( key, servicePath, copy ) && copy.baseRevision < 0 && copy.assetId.IsNULLOrEmpty() && changes->HasUnresolved() );
        CORE::CFutureResult future = CWorkbenchChangeSet::ResolveAsync( changes, world.serverService );
        ASSERT_TRUE( WaitFor( world, *changes, future ) );
        const CWorkbenchChangeSetTaskData* data = CWorkbenchChangeSetTaskData::FromFuture( future );
        ASSERT_TRUE( GUCEF_NULL != data && data->done && data->succeeded && CWorkbenchChangeSetTaskData::KIND_RESOLVE == data->kind );
        ASSERT_TRUE( changes->GetCopy( key, servicePath, copy ) && 0 == copy.baseRevision && assetId == copy.assetId && !changes->HasUnresolved() );

        // the preview and the publication on the pool; the progress comes to this thread
        CWorkbenchChangeSet::SPublishRequest request;
        request.notes = "a tail for the sword";
        future = CWorkbenchChangeSet::PublishAsync( changes, world.serverService, request );
        ASSERT_TRUE( WaitFor( world, *changes, future ) );
        data = CWorkbenchChangeSetTaskData::FromFuture( future );
        ASSERT_TRUE( GUCEF_NULL != data && data->succeeded && 1 == data->result.packs.size() && !data->result.packs[ 0 ].previewDigest.IsNULLOrEmpty() );
        ASSERT_TRUE( data->changes.IsNULL() && data->service.IsNULL() );
        ASSERT_TRUE( progress.count > 0 && 0 == published.count && changes->GetPublishProgress().IsNULLOrEmpty() );
        request.apply = true;
        request.previewDigests[ data->result.packs[ 0 ].packId ] = data->result.packs[ 0 ].previewDigest;
        const UInt32 progressBefore = progress.count;
        future = CWorkbenchChangeSet::PublishAsync( changes, world.serverService, request );
        ASSERT_TRUE( WaitFor( world, *changes, future ) );
        data = CWorkbenchChangeSetTaskData::FromFuture( future );
        ASSERT_TRUE( GUCEF_NULL != data && data->succeeded && !data->result.packs[ 0 ].setId.IsNULLOrEmpty() );
        ASSERT_TRUE( progress.count > progressBefore && 1 == published.count && changes->IsPublishing() );
        bool ended = false;
        for ( UInt32 i=0; i<300 && !ended; ++i )
        {
            world.Pump( 50 );
            future = CWorkbenchChangeSet::RefreshAsync( changes, world.serverService );
            ASSERT_TRUE( WaitFor( world, *changes, future ) );
            data = CWorkbenchChangeSetTaskData::FromFuture( future );
            ended = GUCEF_NULL != data && data->ended;
        }
        ASSERT_TRUE( ended && changes->GetCopy( key, servicePath, copy ) && 1 == copy.baseRevision && !copy.HasChanges() && 1 == CurrentRevision( service, assetId ) );
        // the set and its revisions are read as one state of the catalogue: an applied set always has its revision
        ASSERT_FALSE( watch.Has( "cannot be taken as its base yet" ) );

        // the files of revision 1, read through the pool
        const CORE::CString fetchRoot = changes->GetStore().GetRootVfsPath() + "/.revisions/test";
        future = CWorkbenchChangeSet::FetchRevisionAsync( world.serverService, assetId, 1, fetchRoot );
        ASSERT_TRUE( WaitFor( world, *changes, future ) );
        data = CWorkbenchChangeSetTaskData::FromFuture( future );
        ASSERT_TRUE( GUCEF_NULL != data && data->succeeded && 1 == data->written.size() && data->written[ 0 ].EndsWith( "intermediate/sword_model.rigedit.json" ) );
        CORE::CDynamicBuffer fetched;
        ASSERT_TRUE( VFS::CVfsGlobal::Instance()->GetVfs().LoadFile( fetched, data->written[ 0 ], "rb" ) && fetched.GetDataSize() > 0 );

        // another revision is current: a rebase on the pool keeps the change and takes it as the base
        {
            CWorkbenchChangeSet other;
            ASSERT_TRUE( other.Open( MakeCleanTestDir( "changesui_async_other" ) ) );
            other.SetService( world.serverService.GetPointerAlways(), key );
            ASSERT_TRUE( other.StoreFile( key, servicePath, ModelName, "rig-edit", CORE::CString::Empty, CORE::CString::Empty, MakeRigEdit( "Bone1", "Spine" ), written, problem ) );
            ASSERT_TRUE( other.ResolvePending( service, problem ) );
            CWorkbenchChangeSet::SPublishRequest otherRequest;
            otherRequest.notes = "a spine";
            otherRequest.apply = true;
            CWorkbenchChangeSet::SPublishResult result;
            ASSERT_TRUE( other.Publish( service, otherRequest, result ) );
            for ( UInt32 i=0; i<300 && 2 != CurrentRevision( service, assetId ); ++i )
            {
                world.Pump( 50 );
                other.Refresh( service );
            }
            ASSERT_TRUE( 2 == CurrentRevision( service, assetId ) );
        }
        ASSERT_TRUE( changes->StoreFile( key, servicePath, ModelName, "rig-edit", CORE::CString::Empty, CORE::CString::Empty, MakeRigEdit( "Bone2", "Fin" ), written, problem ) );
        request.previewDigests.clear();
        request.apply = false;
        future = CWorkbenchChangeSet::PublishAsync( changes, world.serverService, request );
        ASSERT_TRUE( WaitFor( world, *changes, future ) );
        data = CWorkbenchChangeSetTaskData::FromFuture( future );
        ASSERT_TRUE( GUCEF_NULL != data && !data->succeeded && CWorkbenchChangeSet::ResultConflict == data->result.code );
        future = CWorkbenchChangeSet::RebaseAsync( changes, world.serverService, key, servicePath );
        ASSERT_TRUE( WaitFor( world, *changes, future ) );
        data = CWorkbenchChangeSetTaskData::FromFuture( future );
        ASSERT_TRUE( GUCEF_NULL != data && data->succeeded && changes->GetCopy( key, servicePath, copy ) && 2 == copy.baseRevision && copy.HasChanges() );

        // revision 0 made current again: a new revision without files, the asset is not adjusted any more
        CWorkbenchChangeSet::SPublishRequest makeCurrent;
        makeCurrent.notes = "back to the plain conversion";
        future = CWorkbenchChangeSet::MakeCurrentAsync( world.serverService, assetId, 0, makeCurrent );
        ASSERT_TRUE( WaitFor( world, *changes, future ) );
        data = CWorkbenchChangeSetTaskData::FromFuture( future );
        ASSERT_TRUE( GUCEF_NULL != data && data->succeeded && 1 == data->result.packs.size() && CWorkbenchChangeSet::ResultOk == data->result.packs[ 0 ].code );
        for ( UInt32 i=0; i<300 && 3 != CurrentRevision( service, assetId ); ++i )
            world.Pump( 50 );
        ASSERT_TRUE( 3 == CurrentRevision( service, assetId ) );
        ASSETSTORE::CAssetSearchQuery query;
        query.m_text = "sword";
        ASSETSTORE::CAssetSearchHit hit;
        ASSERT_TRUE( FindHit( service, query, assetId, hit ) && 0 == hit.m_adjustedAssets && 3 == hit.m_currentRevision );
        ASSERT_TRUE( CPrimaryStoreSearchModel::DescribeRevision( hit ).IsNULLOrEmpty() );
        // notes are required, before the service is asked
        CWorkbenchChangeSet::SPublishRequest noNotes;
        future = CWorkbenchChangeSet::MakeCurrentAsync( world.serverService, assetId, 1, noNotes );
        ASSERT_TRUE( WaitFor( world, *changes, future ) );
        data = CWorkbenchChangeSetTaskData::FromFuture( future );
        ASSERT_TRUE( GUCEF_NULL != data && !data->succeeded && CWorkbenchChangeSet::ResultNotesRequired == data->result.code );

        // a service too old for revisions
        future = CWorkbenchChangeSet::PublishAsync( changes, MakeOldService(), request );
        ASSERT_TRUE( WaitFor( world, *changes, future ) );
        data = CWorkbenchChangeSetTaskData::FromFuture( future );
        ASSERT_TRUE( GUCEF_NULL != data && CWorkbenchChangeSet::ResultTooOld == data->result.code && data->result.message.HasSubstr( "1.0.0" ) >= 0 );
        ASSERT_TRUE( changes->HasUnresolved() == false && 1 == changes->CountChanges( key, servicePath ) );
        changes->Close();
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

/** Publishes the rig edit of the copy and waits until it is the current revision */
bool
PublishAndWait( WBREMOTETEST::CRemoteWorld& world, CWorkbenchChangeSet& changes, const CORE::CString& notes, const CORE::CString& assetId, Int64 expected )
{
    CWorkbenchChangeSet::SPublishRequest request;
    request.notes = notes;
    request.apply = true;
    CWorkbenchChangeSet::SPublishResult result;
    if ( !changes.Publish( *world.serverService, request, result ) )
        return false;
    for ( UInt32 i=0; i<300 && expected != CurrentRevision( *world.serverService, assetId ); ++i )
    {
        world.Pump( 50 );
        changes.Refresh( *world.serverService );
    }
    for ( UInt32 i=0; i<50 && changes.IsPublishing(); ++i )
    {
        world.Pump( 20 );
        changes.Refresh( *world.serverService );
    }
    return expected == CurrentRevision( *world.serverService, assetId );
}

void
TestEditFromRevision( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_LONG_TESTCASE( "ChangesUi: a comparison fetches a revision and the current revision into folders of their own and describes per file what differs; "
                           "an edit from revision 1 puts its files into the working copy based on the current revision 2, replacing pending changes, and "
                           "publishes without a conflict as revision 3 with the files of revision 1; an edit from revision 0 removes the files; an edit from "
                           "the current revision leaves no copy; a copy that is publishing is refused" )
    try
    {
        CImporterScope importer;
        SOURCESTEST::CFakeConverterHook hook;
        WBREMOTETEST::CRemoteWorld world( "changesui_editfrom" );
        world.serverConfig.converterHook = &hook;
        CORE::CString error;
        ASSERT_TRUE( world.StartServer( error ) && world.AddPack( "Sword Pack" ) );
        ASSETSTORE::CIAssetStoreService& service = *world.serverService;
        CORE::CString assetId, servicePath;
        ASSERT_TRUE( FindModel( service, assetId, servicePath, "sword" ) );
        const CORE::CString key = CWorkbenchChangeSet::LocalServiceKey;

        TWorkbenchChangeSetPtr changes( GUCEF_NEW CWorkbenchChangeSet() );
        ASSERT_TRUE( changes->Open( MakeCleanTestDir( "changesui_editfrom_copies" ) ) );
        changes->SetService( world.serverService.GetPointerAlways(), key );
        CORE::CString written, problem;
        // revision 1: a tail; revision 2: a spine in its place
        ASSERT_TRUE( changes->StoreFile( key, servicePath, ModelName, "rig-edit", CORE::CString::Empty, CORE::CString::Empty, MakeRigEdit( "Bone2", "Tail" ), written, problem ) );
        ASSERT_TRUE( changes->ResolvePending( service, problem ) );
        ASSERT_TRUE( PublishAndWait( world, *changes, "a tail", assetId, 1 ) );
        ASSERT_TRUE( changes->StoreFile( key, servicePath, ModelName, "rig-edit", CORE::CString::Empty, CORE::CString::Empty, MakeRigEdit( "Bone1", "Spine" ), written, problem ) );
        ASSERT_TRUE( PublishAndWait( world, *changes, "a spine", assetId, 2 ) );

        // the comparison: one file in both, different
        const CORE::CString folder = CAssetHistoryForm::MakeComparisonFolder( changes->GetStore().GetRootVfsPath() + "/.revisions", assetId );
        CORE::CFutureResult future = CWorkbenchChangeSet::FetchComparisonAsync( world.serverService, assetId, 1, folder );
        ASSERT_TRUE( WaitFor( world, *changes, future ) );
        const CWorkbenchChangeSetTaskData* data = CWorkbenchChangeSetTaskData::FromFuture( future );
        ASSERT_TRUE( GUCEF_NULL != data && data->succeeded && 2 == data->currentRevision && 1 == data->written.size() && 1 == data->currentWritten.size() );
        ASSERT_TRUE( data->written[ 0 ].HasSubstr( "/r1/intermediate/" ) >= 0 && data->currentWritten[ 0 ].HasSubstr( "/current/intermediate/" ) >= 0 );
        CWorkbenchChangesController::SRevisionComparison comparison;
        comparison.assetId = assetId;
        comparison.revision = 1;
        comparison.currentRevision = data->currentRevision;
        comparison.vfsFolder = folder;
        comparison.revisionFiles = data->written;
        comparison.currentFiles = data->currentWritten;
        CORE::CString text = CAssetHistoryForm::DescribeComparison( comparison );
        ASSERT_TRUE( text.HasSubstr( "Revision 1 compared with the current revision 2: 1 of 1 file differs." ) >= 0 );
        ASSERT_TRUE( text.HasSubstr( "== intermediate/sword_model.rigedit.json: differs" ) >= 0 && text.HasSubstr( "--- r1/intermediate/sword_model.rigedit.json" ) >= 0 );
        ASSERT_TRUE( text.HasSubstr( "+++ r2/intermediate/sword_model.rigedit.json" ) >= 0 && text.HasSubstr( "Tail" ) >= 0 && text.HasSubstr( "Spine" ) >= 0 );
        // binary content: sizes and digests
        CORE::CDynamicBuffer left, right;
        left.Append( "\x01\x02\x00\x03", 4 );
        right.Append( "\x01\x02\x00\x03\x04", 5 );
        CChangesPanelForm::SDiffSide leftSide, rightSide;
        leftSide.name = "r1/target/desktop/a.bin";
        leftSide.title = "Revision 1";
        leftSide.exists = true;
        leftSide.content = &left;
        rightSide.name = "r2/target/desktop/a.bin";
        rightSide.title = "Current revision 2";
        rightSide.exists = true;
        rightSide.content = &right;
        text = CChangesPanelForm::MakeComparisonText( "target/desktop/a.bin", leftSide, rightSide, "same" );
        ASSERT_TRUE( text.HasSubstr( "Binary content of target/desktop/a.bin" ) >= 0 && text.HasSubstr( "Revision 1 (r1/target/desktop/a.bin): 4 bytes, SHA-256 " ) >= 0 );
        ASSERT_TRUE( text.HasSubstr( "Current revision 2: 5 bytes" ) >= 0 && text.HasSubstr( "Size change: +1 bytes" ) >= 0 );
        // the current revision compared with itself
        comparison.revision = 2;
        ASSERT_TRUE( CAssetHistoryForm::DescribeComparison( comparison ).HasSubstr( "This is the current revision: nothing differs." ) >= 0 );

        // a pending change, then the edit from revision 1 replaces it
        CORE::CDynamicBuffer mapping;
        const char* const mappingText = "{ \"profile\": \"serpent\" }";
        mapping.Append( mappingText, (UInt32) strlen( mappingText ) );
        ASSERT_TRUE( changes->StoreFile( key, servicePath, ModelName, "rig-mapping", CORE::CString::Empty, CORE::CString::Empty, mapping, written, problem ) );
        ASSERT_TRUE( 1 == changes->CountChanges( key, servicePath ) );
        CEventCount replaced( changes.GetPointerAlways(), CWorkbenchChangeSet::FilesReplacedEvent );
        future = CWorkbenchChangeSet::StartFromRevisionAsync( changes, world.serverService, key, servicePath, ModelName, assetId, 1 );
        ASSERT_TRUE( WaitFor( world, *changes, future ) );
        data = CWorkbenchChangeSetTaskData::FromFuture( future );
        ASSERT_TRUE( GUCEF_NULL != data && data->succeeded && 2 == data->currentRevision && 1 == replaced.count );
        CAssetWorkingCopy copy;
        ASSERT_TRUE( changes->GetCopy( key, servicePath, copy ) && 2 == copy.baseRevision && assetId == copy.assetId && 1 == copy.files.size() );
        CAssetWorkingCopy::TChangeVector found;
        copy.GetChanges( found );
        ASSERT_TRUE( 1 == found.size() && CAssetWorkingCopy::ChangeModified == found[ 0 ].change && "intermediate/sword_model.rigedit.json" == found[ 0 ].entryKey );
        CORE::CDynamicBuffer content;
        ASSERT_TRUE( changes->GetEntryContent( key, servicePath, found[ 0 ].entryKey, false, content ) );
        ASSERT_TRUE( CORE::CString( static_cast< const char* >( content.GetConstBufferPtr() ), content.GetDataSize() ).HasSubstr( "Tail" ) >= 0 );
        // published as a new revision based on the current one: no conflict, revision 3 has the files of revision 1
        ASSERT_TRUE( PublishAndWait( world, *changes, "the tail again, edited from r1", assetId, 3 ) );
        CORE::CString::StringVector fetched;
        ASSERT_TRUE( CWorkbenchChangeSet::FetchRevision( service, assetId, 3, folder + "/r3check", fetched, problem ) && 1 == fetched.size() );
        CORE::CDynamicBuffer third;
        ASSERT_TRUE( VFS::CVfsGlobal::Instance()->GetVfs().LoadFile( third, fetched[ 0 ], "rb" ) && CAssetWorkingCopyStore::Sha256Of( third ) == CAssetWorkingCopyStore::Sha256Of( content ) );

        // an edit from revision 0: the files of the current revision are removed in the copy
        Int64 base = -1;
        ASSERT_TRUE( changes->StartFromRevision( service, key, servicePath, ModelName, assetId, 0, base, problem ) && 3 == base );
        ASSERT_TRUE( changes->GetCopy( key, servicePath, copy ) && copy.files.empty() && 1 == changes->CountChanges( key, servicePath ) );
        copy.GetChanges( found );
        ASSERT_TRUE( 1 == found.size() && CAssetWorkingCopy::ChangeRemoved == found[ 0 ].change );
        // an edit from the current revision: nothing differs, no copy is kept
        ASSERT_TRUE( changes->StartFromRevision( service, key, servicePath, ModelName, assetId, 3, base, problem ) && 3 == base );
        ASSERT_FALSE( changes->GetCopy( key, servicePath, copy ) );
        // a revision that is not there, and an asset that is not at the path
        ASSERT_FALSE( changes->StartFromRevision( service, key, servicePath, ModelName, assetId, 9, base, problem ) );
        ASSERT_TRUE( problem.HasSubstr( "has no revision 9" ) >= 0 );
        ASSERT_FALSE( changes->StartFromRevision( service, key, servicePath, ModelName, "other-asset", 1, base, problem ) );
        // a copy that is publishing is not replaced
        ASSERT_TRUE( changes->StoreFile( key, servicePath, ModelName, "rig-edit", CORE::CString::Empty, CORE::CString::Empty, MakeRigEdit( "Bone2", "Fin" ), written, problem ) );
        ASSERT_TRUE( changes->ResolvePending( service, problem ) );
        CWorkbenchChangeSet::SPublishRequest request;
        request.notes = "a fin";
        request.apply = true;
        CWorkbenchChangeSet::SPublishResult result;
        ASSERT_TRUE( changes->Publish( service, request, result ) && changes->IsPublishing() );
        ASSERT_FALSE( changes->StartFromRevision( service, key, servicePath, ModelName, assetId, 1, base, problem ) );
        ASSERT_TRUE( problem.HasSubstr( "being published" ) >= 0 );
        for ( UInt32 i=0; i<300 && changes->IsPublishing(); ++i )
        {
            world.Pump( 50 );
            changes->Refresh( service );
        }
        changes->Close();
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
TestDuplicateIngest( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "ChangesUi: a pack whose model is byte-identical to the model of a bigger pack is a pack of its own and is ingested; a pack with exactly "
                           "the files of another one is skipped by the duplicate policy, and its job says so: state skipped, the duplicate pack, a log line" )
    try
    {
        SOURCESTEST::CFakeConverterHook hook;
        WBREMOTETEST::CRemoteWorld world( "changesui_duplicate" );
        world.serverConfig.converterHook = &hook;
        CORE::CString error;
        ASSERT_TRUE( world.StartServer( error ) );
        ASSERT_TRUE( IngestPack( world, "Lantern Pack", "lantern", true, "lantern" ) );
        CLineWatch watch;
        // the same model alone
        ASSERT_TRUE( IngestPack( world, "Solo Pack", "solo", false, "solo" ) && WaitIngestsEnded( world ) );
        ASSETSTORE::CAssetSearchQuery query;
        query.m_text = "sword_model";
        ASSETSTORE::CAssetSearchResultPage page;
        ASSERT_TRUE( ASSETSTORE::ASSETSTORE_STATUS_OK == world.serverService->Search( query, page ) && page.m_total >= 2 );
        ASSERT_TRUE( watch.Has( "Ingested pack" ) );

        // exactly the files of the solo pack: skipped, said in the job and the log
        watch.Clear();
        const CORE::CString copy = world.directory + "/packs/Solo Copy";
        CORE::CreateDirs( copy );
        ASSERT_TRUE( CORE::CopyFile( world.directory + "/packs/Solo Pack/pack.json", copy + "/pack.json", true ) && CORE::CopyFile( world.directory + "/packs/Solo Pack/" + ModelName, copy + "/" + ModelName, true ) );
        const CORE::CString contentPath = "disk/" + CORE::UInt32ToString( ++world.packCount ) + "_Solo_Copy";
        ASSERT_TRUE( world.mounter.Mount( contentPath, copy ) );
        ASSETSTORE::CAssetIngestRequest request;
        request.sourceId = ASSETSTORE::CPrimaryAssetStoreSettings::DiskSourceId;
        request.contentPath = contentPath;
        request.locationId = world.serverConfig.primaryStore.defaultLocationId;
        world.serverService->IngestAsync( CORE::CString::Empty, request );
        ASSETSTORE::CAssetJobEntry skipped;
        bool found = false;
        for ( UInt32 i=0; i<2000 && !found; ++i )
        {
            world.Pump( 10 );
            ASSETSTORE::CAssetJobPage jobs;
            if ( ASSETSTORE::ASSETSTORE_STATUS_OK != world.serverService->ListJobs( CORE::CString::Empty, 200, jobs ) )
                continue;
            for ( size_t j=0; j<jobs.entries.size() && !found; ++j )
            {
                if ( "ingest" == jobs.entries[ j ].kind && jobs.entries[ j ].IsEnded() && ASSETSTORE::ASSETSTORE_STATUS_DUPLICATE == jobs.entries[ j ].status )
                {
                    skipped = jobs.entries[ j ];
                    found = true;
                }
            }
        }
        ASSERT_TRUE( found && "skipped" == skipped.stateText && skipped.resultText.HasSubstr( "skipped: duplicate of pack" ) >= 0 );
        ASSERT_TRUE( "skipped" == CWorkbenchJobFilter::StateTextOf( skipped ) );
        GUI::CTransferQueueForm::TEntry row;
        CAssetStoreTransferModel::ToEntry( skipped, row );
        ASSERT_TRUE( "skipped" == row.stateText && row.message.HasSubstr( "duplicate of pack" ) >= 0 );
        // the job names the pack that holds the files
        ASSETSTORE::CAssetPackRecord pack;
        ASSERT_TRUE( ASSETSTORE::ASSETSTORE_STATUS_OK == world.serverService->GetPack( skipped.packId, pack ) && "Solo Pack" == pack.m_title );
        ASSERT_TRUE( watch.Has( "skipped: duplicate of pack " + skipped.packId ) );
        ASSERT_FALSE( watch.Has( "Ingested pack" ) );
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
TestSearchBadge( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "ChangesUi: the search model offers the filter of the revisions for a service that has them and not for an older one; an adjusted asset "
                           "has the badge adjusted rN in its row and the facet counts it; the filter finds the adjusted and the not adjusted assets" )
    try
    {
        CImporterScope importer;
        SOURCESTEST::CFakeConverterHook hook;
        WBREMOTETEST::CRemoteWorld world( "changesui_search" );
        world.serverConfig.converterHook = &hook;
        CORE::CString error;
        ASSERT_TRUE( world.StartServer( error ) && world.AddPack( "Sword Pack" ) && IngestPack( world, "Lantern Pack", "lantern", true, "lantern" ) );
        ASSETSTORE::CIAssetStoreService& service = *world.serverService;
        CORE::CString assetId, servicePath, lanternId, lanternPath;
        ASSERT_TRUE( FindModel( service, assetId, servicePath, "sword" ) && FindModel( service, lanternId, lanternPath, "lantern" ) );

        // revision 1 of the sword
        CWorkbenchChangeSet changes;
        ASSERT_TRUE( changes.Open( MakeCleanTestDir( "changesui_search_copies" ) ) );
        CORE::CString written, problem;
        const CORE::CString key = CWorkbenchChangeSet::LocalServiceKey;
        ASSERT_TRUE( changes.StoreFile( key, servicePath, ModelName, "rig-edit", CORE::CString::Empty, CORE::CString::Empty, MakeRigEdit( "Bone2", "Tail" ), written, problem ) );
        CWorkbenchChangeSet::SPublishRequest request;
        request.notes = "a tail";
        request.apply = true;
        CWorkbenchChangeSet::SPublishResult result;
        ASSERT_TRUE( changes.Publish( service, request, result ) );
        for ( UInt32 i=0; i<300 && 1 != CurrentRevision( service, assetId ); ++i )
        {
            world.Pump( 50 );
            changes.Refresh( service );
        }
        ASSERT_TRUE( 1 == CurrentRevision( service, assetId ) );

        CPrimaryStoreSearchModel model( service );
        ASSERT_FALSE( model.HasRevisionFilter() );
        ASSETSTORE::CAssetServiceInfo info;
        ASSERT_TRUE( ASSETSTORE::ASSETSTORE_STATUS_OK == service.GetServiceInfo( info ) && CPrimaryStoreSearchModel::ServiceHasRevisions( info ) );
        model.SetRevisionFilter( true );
        ASSERT_TRUE( model.HasRevisionFilter() );
        GUI::CSearchFilterDescription description;
        model.GetFilterDescription( description );
        const GUI::CSearchFilterDescription::TGroup* group = description.FindGroup( CPrimaryStoreSearchModel::GroupRevisions );
        ASSERT_TRUE( GUCEF_NULL != group && 3 == group->choices.size() );
        GUI::CISearchModel::TColumnVector columns;
        model.GetResultColumns( columns );
        bool hasColumn = false;
        for ( size_t c=0; c<columns.size(); ++c )
            hasColumn = hasColumn || "revision" == columns[ c ].key;
        ASSERT_TRUE( hasColumn );

        // the filter goes to the store query and back
        GUI::CSearchQuery query;
        query.AddChoice( CPrimaryStoreSearchModel::GroupRevisions, "adjusted" );
        ASSETSTORE::CAssetSearchQuery storeQuery;
        CPrimaryStoreSearchModel::ToStoreQuery( query, storeQuery );
        ASSERT_TRUE( 1 == storeQuery.m_adjusted && !storeQuery.m_needsReview );
        GUI::CSearchQuery back;
        CPrimaryStoreSearchModel::FromStoreQuery( storeQuery, back );
        ASSERT_TRUE( back.HasChoice( CPrimaryStoreSearchModel::GroupRevisions, "adjusted" ) );
        ASSETSTORE::CAssetSearchHit hit;
        ASSERT_TRUE( FindHit( service, storeQuery, assetId, hit ) && !FindHit( service, storeQuery, lanternId, hit ) );
        ASSERT_TRUE( "adjusted r1" == CPrimaryStoreSearchModel::DescribeRevision( hit ) );
        storeQuery.m_adjusted = 0;
        ASSERT_TRUE( FindHit( service, storeQuery, lanternId, hit ) && !FindHit( service, storeQuery, assetId, hit ) );
        ASSETSTORE::CAssetSearchQuery facets;
        facets.m_withFacets = true;
        ASSETSTORE::CAssetSearchResultPage page;
        ASSERT_TRUE( ASSETSTORE::ASSETSTORE_STATUS_OK == service.Search( facets, page ) );
        ASSERT_TRUE( page.m_facets[ "adjusted" ][ "yes" ] >= 1 );
        // a pack hit counts its adjusted assets
        ASSETSTORE::CAssetSearchHit packHit;
        packHit.m_packId = "pk";
        packHit.m_adjustedAssets = 2;
        ASSERT_TRUE( "adjusted (2 assets)" == CPrimaryStoreSearchModel::DescribeRevision( packHit ) );
        packHit.m_needsReview = true;
        ASSERT_TRUE( "adjusted (2 assets), needs review" == CPrimaryStoreSearchModel::DescribeRevision( packHit ) );

        // an older service: no filter of the revisions, and it is not sent
        ASSETSTORE::TAssetStoreServicePtr old = MakeOldService();
        ASSETSTORE::CAssetServiceInfo oldInfo;
        ASSERT_TRUE( ASSETSTORE::ASSETSTORE_STATUS_OK == old->GetServiceInfo( oldInfo ) && !CPrimaryStoreSearchModel::ServiceHasRevisions( oldInfo ) );
        CPrimaryStoreSearchModel oldModel( *old );
        ASSERT_FALSE( oldModel.HasRevisionFilter() );
        oldModel.GetFilterDescription( description );
        ASSERT_TRUE( GUCEF_NULL == description.FindGroup( CPrimaryStoreSearchModel::GroupRevisions ) );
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

/** Lets the world and the shell run until the dialog left the state, at most the steps */
bool
WaitState( CUiFixture& fixture, CPublishRevisionForm& form, CPublishRevisionForm::EState leaving, UInt32 steps = 3000 )
{
    for ( UInt32 i=0; i<steps && leaving == form.GetState(); ++i )
        fixture.Frames( 1 );
    return leaving != form.GetState();
}

void
TestChangesInterface( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_LONG_TESTCASE( "ChangesUi: the status strip counts the changes; the Changes page lists them with the diff, discards a file after the confirmation; the Publish "
                           "dialog needs notes, previews, publishes to adjusted r1; the History tab lists the revisions with their author and notes, opens a revision "
                           "and makes revision 0 current again; a conflict is rebased and published; a service too old for revisions, no service and a licence that "
                           "refuses say so; the console and the automation do the same; the layout lint is clean at 1280 x 720 to 3440 x 1440; pictures of each" )
    try
    {
        CTestSourceModels sourceModels;
        ASSERT_TRUE( sourceModels.IsUsable() );
        if ( GetMainTestWindow().IsNULL() )
            GUCEF_TESTFW_SKIP( GetNoWindowReason().C_String() );
        CImporterScope importer;
        SOURCESTEST::CFakeConverterHook hook;
        WBREMOTETEST::CRemoteWorld world( "changesui_shell" );
        world.serverConfig.converterHook = &hook;
        CORE::CString error;
        ASSERT_TRUE( world.StartServer( error ) && world.AddPack( "Sword Pack" ) && IngestPack( world, "Lantern Pack", "lantern", true, "lantern" ) );
        ASSETSTORE::CIAssetStoreService& service = *world.serverService;
        CORE::CString assetId, servicePath, lanternId, lanternPath;
        ASSERT_TRUE( FindModel( service, assetId, servicePath, "sword" ) && FindModel( service, lanternId, lanternPath, "lantern" ) );

        CUiFixture fixture( world, "changesui_shell" );
        ASSERT_TRUE( fixture.ready );
        if ( !fixture.ready )
            return;
        CWorkbenchShell& shell = *fixture.shell;
        CWorkbenchChangesController& controller = *shell.GetChangesController();
        controller.SetService( world.serverService );
        TWorkbenchChangeSetPtr changes = shell.GetChangeSet();
        const CORE::CString key = changes->GetServiceKey();
        CORE::CString written, problem, message;

        // a save: the copy is resolved on the pool, the strip counts it
        ASSERT_TRUE( changes->StoreFile( key, servicePath, ModelName, "rig-edit", CORE::CString::Empty, CORE::CString::Empty, MakeRigEdit( "Bone2", "Tail" ), written, problem ) );
        for ( UInt32 i=0; i<3000 && ( 1 != controller.GetChangeCount() || 0 != controller.GetUnresolvedCount() || !controller.IsServiceChecked() ); ++i )
            fixture.Frames( 1 );
        ASSERT_TRUE( 1 == controller.GetChangeCount() && 0 == controller.GetUnresolvedCount() && controller.CanPublish() );
        CAssetWorkingCopy copy;
        ASSERT_TRUE( changes->GetCopy( key, servicePath, copy ) && 0 == copy.baseRevision && assetId == copy.assetId );
        fixture.Frames( 60 );
        GUI::CStatusStripForm* strip = shell.GetFrame()->GetStatusStrip();
        ASSERT_TRUE( "1 change" == strip->GetCellText( CWorkbenchShell::StatusCellChanges ) );

        // the Changes page: the row, the diff, a second file discarded after the confirmation
        ASSERT_TRUE( shell.ShowDrawer( CWorkbenchFrame::DRAWERPAGE_CHANGES ) );
        CChangesPanelForm& panel = *shell.GetChangesPanel();
        fixture.Frames( 3 );
        ASSERT_TRUE( 1 == panel.GetRowCount() && ModelName == panel.GetCellText( 0, CChangesPanelForm::COLUMN_ASSET ) && "r0" == panel.GetCellText( 0, CChangesPanelForm::COLUMN_BASE ) );
        ASSERT_TRUE( "rig-edit" == panel.GetCellText( 0, CChangesPanelForm::COLUMN_KIND ) && "new" == panel.GetCellText( 0, CChangesPanelForm::COLUMN_CHANGE ) );
        ASSERT_TRUE( panel.SelectRow( 0 ) && panel.GetDiffText().HasSubstr( "Tail" ) >= 0 && panel.GetDiffText().HasSubstr( "+++ working/intermediate/sword_model.rigedit.json" ) >= 0 );
        CORE::CDynamicBuffer mapping;
        const char* const mappingText = "{ \"profile\": \"serpent\" }";
        mapping.Append( mappingText, (UInt32) strlen( mappingText ) );
        ASSERT_TRUE( changes->StoreFile( key, servicePath, ModelName, "rig-mapping", CORE::CString::Empty, CORE::CString::Empty, mapping, written, problem ) );
        fixture.Frames( 3 );
        ASSERT_TRUE( 2 == panel.GetRowCount() );
        UInt32 mapRow = 0;
        for ( UInt32 r=0; r<panel.GetRowCount(); ++r )
            if ( "rig-mapping" == panel.GetCellText( r, CChangesPanelForm::COLUMN_KIND ) )
                mapRow = r;
        ASSERT_TRUE( panel.SelectRow( mapRow ) && panel.RequestDiscard( false ) && panel.IsConfirming() && panel.GetConfirmText().HasSubstr( "rigmap" ) >= 0 );
        fixture.Frames( 3 );
        ASSERT_TRUE( 0 == fixture.Lint( panel.GetRootWidget(), "Changes page confirming" ) );
        panel.CancelConfirm();
        ASSERT_TRUE( 2 == panel.GetRowCount() && !panel.IsConfirming() );
        ASSERT_TRUE( panel.SelectRow( mapRow ) && panel.RequestDiscard( false ) && panel.ConfirmDiscard() );
        fixture.Frames( 3 );
        ASSERT_TRUE( 1 == panel.GetRowCount() && 1 == controller.GetChangeCount() );
        ASSERT_TRUE( panel.SelectRow( 0 ) );
        ASSERT_TRUE( 0 == fixture.Lint( panel.GetRootWidget(), "Changes page" ) );
        fixture.Picture( "drawer" );

        // the dialog: notes first, then the preview and the publication
        ASSERT_TRUE( shell.ExecuteAction( CWorkbenchShell::ActionPublishChanges ) );
        CPublishRevisionForm& dialog = *shell.GetPublishForm();
        fixture.Frames( 3 );
        ASSERT_TRUE( dialog.IsOpen() && CPublishRevisionForm::STATE_EDITING == dialog.GetState() && 1 == dialog.GetRowCount() );
        ASSERT_FALSE( dialog.IsActionEnabled( "Publish" ) );
        ASSERT_FALSE( dialog.IsActionEnabled( "Preview" ) );
        ASSERT_FALSE( dialog.Publish() );
        ASSERT_TRUE( dialog.GetStateText().HasSubstr( "notes" ) >= 0 );
        // the notes: one editor of several lines, wrapped to its width; trailing empty lines are not part of them
        const CORE::CString notesText = "A tail for the sword\nThe last bone is the tail of the blade; it bends with the swing, so the trail of the blade follows "
                                        "the hand that holds it while the rig of the hilt keeps its place and the guard does not move with the tail";
        dialog.SetNotes( notesText + "\n\n" );
        ASSERT_TRUE( notesText == dialog.GetNotes() && dialog.IsActionEnabled( "Publish" ) && !dialog.AreNotesTooLong() );
        GUI::CTextEditor* notesEditor = GUI::CWidget::As< GUI::CTextEditor >( dialog.GetWidget( "Notes" ) );
        ASSERT_TRUE( GUCEF_NULL != notesEditor );
        fixture.Frames( 3 );
        ASSERT_TRUE( notesEditor->GetDisplayLineCount() >= 4 && notesEditor->GetDisplayLines()[ 1 ].softBreak );
        // typed: the editor of the dialog takes the keys and the notes follow
        fixture.context->SetFocus( notesEditor );
        notesEditor->SetCaret( notesEditor->GetLength() );
        fixture.context->InjectKey( GUCEF::INPUT::KEYCODE_RETURN, true, 0 );
        fixture.context->InjectKey( GUCEF::INPUT::KEYCODE_RETURN, false, 0 );
        fixture.context->InjectText( "Checked in the viewer." );
        ASSERT_TRUE( notesText + "\n\n\nChecked in the viewer." == dialog.GetNotes() );
        ASSERT_TRUE( 0 == fixture.Lint( dialog.GetRootWidget(), "Publish dialog" ) );
        fixture.Picture( "dialog_notes" );
        // notes longer than the service takes stop the publication
        CORE::CString longNotes;
        for ( UInt32 i=0; i<300; ++i )
            longNotes += "\xC3\xA9t\xC3\xA9 ";
        dialog.SetNotes( longNotes + longNotes + longNotes );
        ASSERT_TRUE( dialog.AreNotesTooLong() && !dialog.IsActionEnabled( "Publish" ) && dialog.GetStateText().HasSubstr( "at most 4000" ) >= 0 );
        dialog.SetNotes( notesText );
        ASSERT_TRUE( dialog.Preview() && WaitState( fixture, dialog, CPublishRevisionForm::STATE_PREVIEWING ) );
        ASSERT_TRUE( CPublishRevisionForm::STATE_PREVIEWED == dialog.GetState() && dialog.GetResultText().HasSubstr( "becomes r1" ) >= 0 );
        ASSERT_TRUE( dialog.GetResultText().HasSubstr( "added intermediate/sword_model.rigedit.json" ) >= 0 );
        fixture.Picture( "dialog_preview" );
        ASSERT_TRUE( dialog.Publish() );
        ASSERT_TRUE( WaitState( fixture, dialog, CPublishRevisionForm::STATE_PUBLISHING ) && WaitState( fixture, dialog, CPublishRevisionForm::STATE_WAITING ) );
        ASSERT_TRUE( CPublishRevisionForm::STATE_PUBLISHED == dialog.GetState() && "adjusted r1" == dialog.GetCellText( 0, CPublishRevisionForm::COLUMN_STATE ) );
        ASSERT_TRUE( 1 == CurrentRevision( service, assetId ) && 0 == controller.GetChangeCount() && dialog.GetResultText().HasSubstr( "sword_model.gltf: adjusted r1" ) >= 0 );
        fixture.Frames( 60 );
        ASSERT_TRUE( strip->GetCellText( CWorkbenchShell::StatusCellChanges ).IsNULLOrEmpty() );
        ASSERT_TRUE( 0 == fixture.Lint( dialog.GetRootWidget(), "Publish dialog published" ) );
        fixture.Picture( "dialog_published" );
        dialog.Close();
        ASSERT_TRUE( shell.GetFrame()->CloseDrawer() );

        // the History tab of the asset that is shown; the store location of the service is a location of the workbench, as the sources
        // make it for the store of this computer
        ASSERT_TRUE( fixture.mounter.AdoptStoreLocation( ASSETCONVERTER::CVfsPaths::FolderOf( ASSETCONVERTER::CVfsPaths::FolderOf( ASSETCONVERTER::CVfsPaths::FolderOf(
                     ASSETCONVERTER::CVfsPaths::FolderOf( servicePath ) ) ) ) ) );
        ASSERT_TRUE( shell.OpenAsset( "/" + servicePath ) );
        for ( UInt32 i=0; i<4000 && shell.IsBusy(); ++i )
            fixture.Frames( 1 );
        GUI::CTabControl* details = GUI::CWidget::As< GUI::CTabControl >( shell.GetAssetDetails() );
        ASSERT_TRUE( GUCEF_NULL != details && details->SetActiveTab( 1 ) );
        CAssetHistoryForm& history = *shell.GetHistoryForm();
        for ( UInt32 i=0; i<3000 && history.GetRowCount() < 2; ++i )
            fixture.Frames( 1 );
        ASSERT_TRUE( assetId == history.GetAssetId() && 2 == history.GetRowCount() && 1 == history.GetRowRevision( 0 ) && 0 == history.GetRowRevision( 1 ) );
        ASSERT_TRUE( "you" == history.GetCellText( 0, CAssetHistoryForm::COLUMN_AUTHOR ) && "A tail for the sword" == history.GetCellText( 0, CAssetHistoryForm::COLUMN_NOTES ) );
        ASSERT_TRUE( history.GetSummaryText().HasSubstr( "adjusted r1" ) >= 0 );
        ASSERT_TRUE( history.SelectRevision( 1 ) && history.GetDetailsText().HasSubstr( "The last bone is the tail of the blade" ) >= 0 );
        ASSERT_TRUE( 0 == fixture.Lint( history.GetRootWidget(), "History tab" ) );
        fixture.Picture( "history" );
        CEventCount opened( &history, CAssetHistoryForm::OpenRequestedEvent );
        ASSERT_TRUE( history.OpenSelected() );
        for ( UInt32 i=0; i<3000 && history.GetDetailsText().HasSubstr( "Fetched into" ) < 0; ++i )
            fixture.Frames( 1 );
        ASSERT_TRUE( history.GetDetailsText().HasSubstr( "Fetched into" ) >= 0 && history.GetDetailsText().HasSubstr( "Tail" ) >= 0 && 0 == opened.count );
        // revision 0 current again, with notes and the confirmation
        ASSERT_TRUE( history.SelectRevision( 0 ) );
        ASSERT_FALSE( history.IsActionEnabled( "MakeCurrent" ) );
        history.SetMakeCurrentNotes( "Back to the plain conversion" );
        ASSERT_TRUE( history.IsActionEnabled( "MakeCurrent" ) && history.RequestMakeCurrent() && history.IsConfirming() );
        fixture.Frames( 3 );
        fixture.Picture( "history_confirm" );
        ASSERT_TRUE( history.ConfirmMakeCurrent() );
        for ( UInt32 i=0; i<3000 && ( 2 != CurrentRevision( service, assetId ) || history.GetRowCount() < 3 ); ++i )
        {
            fixture.Frames( 1 );
            if ( 0 == i % 50 )
                history.Refresh();
        }
        ASSERT_TRUE( 2 == CurrentRevision( service, assetId ) && 3 == history.GetRowCount() && history.GetOutcome().HasSubstr( "made current again" ) >= 0 );
        ASSERT_TRUE( 0 == history.GetSelectedRevision() || history.SelectRevision( 2 ) );

        // Compare with current: revision 1 has the rig edit, the current revision 2 has none
        ASSERT_TRUE( history.SelectRevision( 1 ) && history.IsActionEnabled( "Compare" ) && history.CompareSelected() );
        for ( UInt32 i=0; i<3000 && history.GetComparisonText().HasSubstr( "compared with the current revision" ) < 0; ++i )
            fixture.Frames( 1 );
        ASSERT_TRUE( history.GetComparisonText().HasSubstr( "Revision 1 compared with the current revision 2: 1 of 1 file differs." ) >= 0 );
        ASSERT_TRUE( history.GetComparisonText().HasSubstr( "== intermediate/sword_model.rigedit.json: only in revision 1" ) >= 0 );
        ASSERT_TRUE( history.GetComparisonText().HasSubstr( "+++ /dev/null" ) >= 0 && history.GetDetailsText().HasSubstr( "Tail" ) >= 0 );
        ASSERT_TRUE( 0 == fixture.Lint( history.GetRootWidget(), "History tab compare" ) );
        fixture.Picture( "history_compare" );

        // Edit from this revision: a pending change asks first; Cancel keeps it, Confirm replaces it with the files of revision 1 based on revision 2
        ASSERT_TRUE( changes->StoreFile( key, servicePath, ModelName, "rig-mapping", CORE::CString::Empty, CORE::CString::Empty, mapping, written, problem ) );
        fixture.Frames( 3 );
        ASSERT_TRUE( 1 == history.CountPendingChanges() && history.IsActionEnabled( "EditFrom" ) );
        ASSERT_TRUE( history.RequestEditFromRevision() && history.IsConfirmingEdit() && !history.IsActionEnabled( "MakeCurrent" ) );
        fixture.Frames( 3 );
        ASSERT_TRUE( 0 == fixture.Lint( history.GetRootWidget(), "History tab edit confirm" ) );
        fixture.Picture( "history_edit_confirm" );
        history.CancelConfirmation();
        ASSERT_TRUE( !history.IsConfirmingEdit() && 1 == history.CountPendingChanges() );
        ASSERT_TRUE( history.RequestEditFromRevision() && history.ConfirmEditFromRevision() );
        for ( UInt32 i=0; i<3000 && history.GetOutcome().HasSubstr( "holds the files of revision 1" ) < 0; ++i )
            fixture.Frames( 1 );
        ASSERT_TRUE( history.GetOutcome().HasSubstr( "holds the files of revision 1, based on the current revision 2" ) >= 0 );
        ASSERT_TRUE( changes->GetCopy( key, servicePath, copy ) && 2 == copy.baseRevision && 1 == copy.files.size() &&
                     GUCEF_NULL != copy.FindFile( "intermediate/sword_model.rigedit.json" ) && 1 == changes->CountChanges( key, servicePath ) );

        // Edit from this revision of an asset that is only selected, as in the results of the search: nothing of it is shown and it
        // has no working copy
        {
            CORE::CString::StringVector discarded;
            ASSERT_TRUE( changes->Discard( key, servicePath, CORE::CString::StringVector(), discarded, problem ) );
            ASSERT_FALSE( changes->GetCopy( key, servicePath, copy ) );
            history.SetNoAsset( "nothing selected" );
            history.SetAsset( assetId, "sword_model.gltf" );
            for ( UInt32 i=0; i<3000 && history.GetRowCount() < 3; ++i )
                fixture.Frames( 1 );
            ASSERT_TRUE( history.SelectRevision( 1 ) );
            CORE::CString placedPath, placedAsset;
            ASSERT_FALSE( history.GetEditPlace( placedPath, placedAsset ) );
            ASSERT_TRUE( history.IsActionEnabled( "EditFrom" ) && history.RequestEditFromRevision() && !history.IsConfirmingEdit() );
            for ( UInt32 i=0; i<3000 && history.GetOutcome().HasSubstr( "holds the files of revision 1" ) < 0; ++i )
                fixture.Frames( 1 );
            ASSERT_TRUE( history.GetOutcome().HasSubstr( "holds the files of revision 1, based on the current revision 2" ) >= 0 );
            ASSERT_TRUE( changes->GetCopy( key, servicePath, copy ) && 2 == copy.baseRevision && assetId == copy.assetId && 1 == copy.files.size() );
            ASSERT_TRUE( 0 == fixture.Lint( history.GetRootWidget(), "History tab edit of a selection" ) );
            fixture.Picture( "history_edit_selection" );

            // changes that are only found where the asset is: asked about before they are replaced
            ASSERT_TRUE( changes->Discard( key, servicePath, CORE::CString::StringVector(), discarded, problem ) );
            history.SetNoAsset( "nothing selected" );
            history.SetAsset( assetId, "sword_model.gltf" );
            for ( UInt32 i=0; i<3000 && history.GetRowCount() < 3; ++i )
                fixture.Frames( 1 );
            ASSERT_TRUE( history.SelectRevision( 1 ) );
            ASSERT_TRUE( changes->StoreFile( key, servicePath, ModelName, "rig-mapping", CORE::CString::Empty, CORE::CString::Empty, mapping, written, problem ) );
            ASSERT_TRUE( history.RequestEditFromRevision() );
            for ( UInt32 i=0; i<3000 && !history.IsConfirmingEdit(); ++i )
                fixture.Frames( 1 );
            ASSERT_TRUE( history.IsConfirmingEdit() && 1 == changes->CountChanges( key, servicePath ) );
            ASSERT_TRUE( changes->GetCopy( key, servicePath, copy ) && GUCEF_NULL == copy.FindFile( "intermediate/sword_model.rigedit.json" ) );
            history.CancelConfirmation();
            ASSERT_TRUE( !history.IsConfirmingEdit() && 1 == changes->CountChanges( key, servicePath ) );
            ASSERT_TRUE( history.RequestEditFromRevision() && history.IsConfirmingEdit() && history.ConfirmEditFromRevision() );
            for ( UInt32 i=0; i<3000 && history.GetOutcome().HasSubstr( "holds the files of revision 1" ) < 0; ++i )
                fixture.Frames( 1 );
            ASSERT_TRUE( changes->GetCopy( key, servicePath, copy ) && 2 == copy.baseRevision && 1 == copy.files.size() &&
                         GUCEF_NULL != copy.FindFile( "intermediate/sword_model.rigedit.json" ) && 1 == changes->CountChanges( key, servicePath ) );
        }

        // a conflict: the copy of the workbench is based on revision 1, the service is at 3 after another publication
        {
            CWorkbenchChangeSet other;
            ASSERT_TRUE( other.Open( MakeCleanTestDir( "changesui_shell_other" ) ) );
            ASSERT_TRUE( other.StoreFile( key, servicePath, ModelName, "rig-edit", CORE::CString::Empty, CORE::CString::Empty, MakeRigEdit( "Bone1", "Spine" ), written, problem ) );
            CWorkbenchChangeSet::SPublishRequest otherRequest;
            otherRequest.notes = "a spine";
            otherRequest.apply = true;
            CWorkbenchChangeSet::SPublishResult result;
            ASSERT_TRUE( other.Publish( service, otherRequest, result ) );
            for ( UInt32 i=0; i<300 && 3 != CurrentRevision( service, assetId ); ++i )
                fixture.Frames( 10 );
            ASSERT_TRUE( 3 == CurrentRevision( service, assetId ) );
        }
        ASSERT_TRUE( changes->StoreFile( key, servicePath, ModelName, "rig-edit", CORE::CString::Empty, CORE::CString::Empty, MakeRigEdit( "Bone2", "Fin" ), written, problem ) );
        fixture.Frames( 3 );
        ASSERT_TRUE( shell.OpenPublishDialog() );
        dialog.SetNotes( "A fin" );
        ASSERT_TRUE( dialog.Publish() && WaitState( fixture, dialog, CPublishRevisionForm::STATE_PUBLISHING ) );
        ASSERT_TRUE( CPublishRevisionForm::STATE_CONFLICT == dialog.GetState() && dialog.IsActionEnabled( "Rebase" ) && !dialog.IsActionEnabled( "Publish" ) );
        ASSERT_TRUE( dialog.GetResultText().HasSubstr( "the service is at r3" ) >= 0 );
        ASSERT_TRUE( 0 == fixture.Lint( dialog.GetRootWidget(), "Publish dialog conflict" ) );
        fixture.Picture( "dialog_conflict" );
        ASSERT_TRUE( dialog.Rebase() && WaitState( fixture, dialog, CPublishRevisionForm::STATE_REBASING ) );
        ASSERT_TRUE( CPublishRevisionForm::STATE_EDITING == dialog.GetState() && changes->GetCopy( key, servicePath, copy ) && 3 == copy.baseRevision );
        ASSERT_TRUE( dialog.Publish() && WaitState( fixture, dialog, CPublishRevisionForm::STATE_PUBLISHING ) && WaitState( fixture, dialog, CPublishRevisionForm::STATE_WAITING ) );
        ASSERT_TRUE( CPublishRevisionForm::STATE_PUBLISHED == dialog.GetState() && "adjusted r4" == dialog.GetCellText( 0, CPublishRevisionForm::COLUMN_STATE ) );
        dialog.Close();

        // the automation and the console: the same path
        CWorkbenchAutomation automation( shell );
        ASSERT_TRUE( changes->StoreFile( key, lanternPath, ModelName, "rig-edit", CORE::CString::Empty, CORE::CString::Empty, MakeRigEdit( "Bone0", "Root" ), written, problem ) );
        for ( UInt32 i=0; i<3000 && ( 0 != controller.GetUnresolvedCount() || 1 != controller.GetChangeCount() ); ++i )
            fixture.Frames( 1 );
        CWorkbenchAutomation::TChangeEntryVector entries;
        ASSERT_TRUE( CWorkbenchAutomationResult::STATUS_OK == automation.ListChanges( entries, message ) && 1 == entries.size() && lanternId == entries[ 0 ].assetId );
        CORE::CString diff;
        ASSERT_TRUE( CWorkbenchAutomationResult::STATUS_OK == automation.DiffChange( lanternId, CORE::CString::Empty, diff, message ) && diff.HasSubstr( "Root" ) >= 0 );
        ASSERT_TRUE( CWorkbenchAutomationResult::STATUS_NOT_FOUND == automation.DiffChange( "nothing-like-it", CORE::CString::Empty, diff, message ) );
        GUI::CDeveloperConsoleForm console( fixture.context );
        ASSERT_TRUE( console.Build() );
        CWorkbenchConsoleCommands commands( shell, console );
        CLineWatch watch;
        ASSERT_TRUE( commands.Run( "changes list" ) && watch.Has( "1 changes in 1 assets" ) && watch.Has( lanternId ) );
        ASSERT_TRUE( commands.Run( "changes diff " + lanternId ) && watch.Has( "Root" ) );
        ASSERT_TRUE( commands.Run( "changes publish preview the root of the lantern" ) );
        for ( UInt32 i=0; i<3000 && !watch.Has( "Preview: ok" ); ++i )
            fixture.Frames( 1 );
        ASSERT_TRUE( watch.Has( "Preview: ok" ) && watch.Has( "becomes r1" ) );
        ASSERT_TRUE( commands.Run( "history " + assetId ) );
        for ( UInt32 i=0; i<3000 && !watch.Has( "History of " + assetId ); ++i )
            fixture.Frames( 1 );
        ASSERT_TRUE( watch.Has( "History of " + assetId + ": current r4, adjusted" ) && watch.Has( "r1 superseded by you" ) );
        ASSERT_TRUE( commands.Run( "revision make-current " + assetId + " r1 the tail again" ) );
        for ( UInt32 i=0; i<3000 && !watch.Has( "Make current: queued" ); ++i )
            fixture.Frames( 1 );
        ASSERT_TRUE( watch.Has( "Make current: queued as change set" ) );
        for ( UInt32 i=0; i<300 && 5 != CurrentRevision( service, assetId ); ++i )
            fixture.Frames( 10 );
        ASSERT_TRUE( 5 == CurrentRevision( service, assetId ) );
        // a discard asks for yes first
        ASSERT_TRUE( commands.Run( "changes discard " + lanternId ) );
        ASSERT_TRUE( watch.Has( "Repeat the command with yes" ) && 1 == controller.GetChangeCount() );

        // a service too old for revisions, no service, a licence that refuses: the dialog says so and publishes nothing
        controller.SetService( MakeOldService() );
        for ( UInt32 i=0; i<3000 && !controller.IsServiceChecked(); ++i )
            fixture.Frames( 1 );
        ASSERT_TRUE( CWorkbenchChangeSet::ResultTooOld == controller.GetServiceCode() && !controller.CanPublish() );
        ASSERT_TRUE( shell.OpenPublishDialog() );
        dialog.SetNotes( "should not go" );
        ASSERT_TRUE( CPublishRevisionForm::STATE_TOO_OLD == dialog.GetState() && dialog.GetStateText().HasSubstr( "too old" ) >= 0 && dialog.GetStateText().HasSubstr( "1.0.0" ) >= 0 );
        ASSERT_FALSE( dialog.IsActionEnabled( "Publish" ) );
        ASSERT_FALSE( dialog.IsActionEnabled( "Preview" ) );
        ASSERT_TRUE( 0 == fixture.Lint( dialog.GetRootWidget(), "Publish dialog too old" ) );
        fixture.Picture( "dialog_too_old" );
        ASSERT_TRUE( panel.GetStatusText().HasSubstr( "too old" ) >= 0 );
        dialog.Close();
        controller.SetService( ASSETSTORE::TAssetStoreServicePtr() );
        ASSERT_TRUE( shell.OpenPublishDialog() && CPublishRevisionForm::STATE_UNAVAILABLE == dialog.GetState() || CPublishRevisionForm::STATE_EDITING == dialog.GetState() );
        dialog.SetNotes( "should not go" );
        ASSERT_FALSE( dialog.Publish() && CPublishRevisionForm::STATE_PUBLISHING == dialog.GetState() );
        dialog.Close();
        controller.SetService( MakeLicenceRefusingService() );
        for ( UInt32 i=0; i<3000 && !controller.IsServiceChecked(); ++i )
            fixture.Frames( 1 );
        ASSERT_TRUE( controller.CanPublish() && shell.OpenPublishDialog() );
        dialog.SetNotes( "a root for the lantern" );
        ASSERT_TRUE( dialog.Publish() && WaitState( fixture, dialog, CPublishRevisionForm::STATE_PUBLISHING ) );
        ASSERT_TRUE( CPublishRevisionForm::STATE_LICENCE_REFUSED == dialog.GetState() && dialog.GetStateText().HasSubstr( "licence" ) >= 0 && 1 == controller.GetChangeCount() );
        fixture.Picture( "dialog_licence" );
        dialog.Close();
        controller.SetService( world.serverService );
        ASSERT_TRUE( commands.Run( "changes discard " + lanternId + " yes" ) && 0 == changes->CountAllChanges() );
        // the console compares a revision with the current one and edits from a revision
        ASSERT_TRUE( commands.Run( "revision compare " + assetId + " r4" ) );
        for ( UInt32 i=0; i<3000 && !watch.Has( "Revision 4 compared with the current revision 5" ); ++i )
            fixture.Frames( 1 );
        ASSERT_TRUE( watch.Has( "Revision 4 compared with the current revision 5: 1 of 1 file differs." ) && watch.Has( "Fin" ) );
        ASSERT_TRUE( commands.Run( "revision edit " + assetId + " r4" ) );
        for ( UInt32 i=0; i<3000 && !watch.Has( "Edit from revision:" ); ++i )
            fixture.Frames( 1 );
        ASSERT_TRUE( watch.Has( "Edit from revision: the working copy is based on r5" ) && 1 == changes->CountChanges( key, servicePath ) );
        // pending changes are only replaced with yes
        ASSERT_TRUE( commands.Run( "revision edit " + assetId + " r1" ) && watch.Has( "Repeat with yes" ) && 1 == changes->CountChanges( key, servicePath ) );
        ASSERT_TRUE( commands.Run( "changes discard " + assetId + " yes" ) && 0 == changes->CountAllChanges() );
        shell.CloseAsset();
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
TestIntermediatePlace( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "ChangesUi: a converted file of a store asset shown in the place of its original (asset_open of the intermediate stage) edits the rig of the "
                           "original asset in its working copy, not a quick look; a file of the intermediate area with an original at the same path is found without it" )
    try
    {
        CTestSourceModels sourceModels;
        ASSERT_TRUE( sourceModels.IsUsable() );
        if ( GetMainTestWindow().IsNULL() )
            GUCEF_TESTFW_SKIP( GetNoWindowReason().C_String() );
        const CORE::CString dir = MakeCleanTestDir( "changesui_intermediate" );
        ASSERT_TRUE( WriteTestFile( dir + "/original/site/pack/Models/model.gltf", BuildTestGltf() ) );
        ASSERT_TRUE( WriteTestFile( dir + "/original/site/pack/Models/other.fbx", "fbx" ) );
        ASSERT_TRUE( WriteTestFile( dir + "/intermediate/site/pack/Models/model.gltf", BuildTestGltf() ) );
        ASSERT_TRUE( WriteTestFile( dir + "/intermediate/site/pack/Models/other.glb", BuildTestGltf() ) );
        CAssetMounter mounter;
        ASSERT_TRUE( mounter.Mount( CAssetMounter::LocalStoreRoot, dir ) );
        GUI::TGuiContextPtr contextPtr = CreateWorkbenchContext();
        ASSERT_TRUE( !contextPtr.IsNULL() );
        CAssetCapture capture( GetMainTestWindow(), GetTestBackend() );
        ASSERT_TRUE( capture.Initialize( 64 ) );
        {
            CWorkbenchShell shell( mounter, &GetTestBackend() );
            ASSERT_TRUE( shell.Initialize( *contextPtr->AsGUIContext(), &capture, MakeCleanTestDir( "changesui_intermediate_cache" ) ) );
            const CORE::CString root = CAssetMounter::LocalStoreRoot;
            CRigEditSession::SPlace place;
            // the same path in the original area
            ASSERT_TRUE( shell.GetRigEditPlace( root + "/intermediate/site/pack/Models/model.gltf", place ) && !place.quickLook );
            ASSERT_TRUE( "Models/model.gltf" == place.assetPath && root + "/original/site/pack/Models/model.gltf" == place.servicePath );
            // another name: quick look until the original is named, as asset_open does
            ASSERT_TRUE( shell.GetRigEditPlace( root + "/intermediate/site/pack/Models/other.glb", place ) && place.quickLook );
            shell.SetStoreOriginal( "/" + root + "/intermediate/site/pack/Models/other.glb", root + "/original/site/pack/Models/other.fbx" );
            ASSERT_TRUE( shell.GetRigEditPlace( root + "/intermediate/site/pack/Models/other.glb", place ) && !place.quickLook );
            ASSERT_TRUE( "Models/other.fbx" == place.assetPath && place.documentVfsPath.HasSubstr( shell.GetChangeSet()->GetStore().GetRootVfsPath() ) >= 0 );
            shell.SetStoreOriginal( root + "/intermediate/site/pack/Models/other.glb", CORE::CString::Empty );
            ASSERT_TRUE( shell.GetRigEditPlace( root + "/intermediate/site/pack/Models/other.glb", place ) && place.quickLook );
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

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      SUITE                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

void
PerformAssetWorkbenchChangesUiTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( "AssetWorkbench.ChangesUi" );
    TestAsyncForms();
    TestEditFromRevision();
    TestDuplicateIngest();
    TestSearchBadge();
    TestIntermediatePlace();
    TestChangesInterface();
}

/*-------------------------------------------------------------------------*/
