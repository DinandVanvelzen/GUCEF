/*
 *  AssetStoreConverterHook_TestApp: tests of the render hook that captures with the workbench as a child process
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

#include "gucef_essentials.h"

#if ( GUCEF_PLATFORM == GUCEF_PLATFORM_LINUX )
#include <signal.h>
#include <stdlib.h>
#include <sys/stat.h>
#include <sys/types.h>
#include <unistd.h>
#endif

#include "gucef_test_framework.h"
#include "gucef_test_mcp_rig.h"
#include "gucefCORE_Logging.h"
#include "dvcppfileutils.h"
#include "dvcppstringutils.h"
#include "DVCPPOSWRAP.h"
#include "gucefMT_dvmtoswrap.h"
#include "gucefVFS_CVfsGlobal.h"
#include "gucefVFS_CVFS.h"
#include "gucefCOM_CJsonRpcEndpoint.h"
#include "gucefASSETSTORE_CLocalAssetStoreService.h"
#include "gucefASSETSTORE_CAssetToolSet.h"
#include "gucefASSETSTORE_CAssetPipelineOperations.h"
#include "gucefASSETSTORE_CIAssetConversionObserver.h"
#include "gucefASSETSTORE_CAssetRenderSheetTool.h"
#include "gucefASSETSTORE_CAssetContentExposureGate.h"
#include "CDynamicBufferAccess.h"
#include "gucefIMAGE_CImage.h"
#include "gucefIMAGE_CPngImageCodec.h"
#include "AssetConverterLib_CCanonicalJson.h"
#include "AssetConverterLib_CLicenceRecord.h"
#include "AssetStoreConverterHook.h"
#include "AssetStoreConverterHook_CPipelineOperationSettings.h"
#include "TestHookSupport.h"

#include "TestRenderHook.h"

using namespace GUCEF;
using namespace GUCEF::CORE;
using namespace GUCEF::ASSETSTORE;
using namespace GUCEF::ASSETSTORECONVERTER;
using namespace HOOKTEST;

#define ERRORHERE       GUCEF_TESTFW_ERRORHERE
#define ASSERT_TRUE(t)  GUCEF_TESTFW_ASSERT_TRUE(t)
#define ASSERT_FALSE(t) GUCEF_TESTFW_ASSERT_FALSE(t)

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

const char* const Base = "rhtest";
const char* const FakeVariable = "GUCEF_TEST_FAKE_WORKBENCH";
const char* const CanaryVariable = "GUCEF_TEST_RENDER_CANARY";

/** The stand-in for the workbench: reads the options the hook gives, notes what it saw and answers as its mode says */
const char* const FakeWorkbench =
    "#!/bin/sh\n"
    "D=\"$GUCEF_TEST_FAKE_WORKBENCH\"\n"
    "echo \"$$\" > \"$D/pid\"\n"
    "printf '%s\\n' \"$@\" > \"$D/args.log\"\n"
    "env > \"$D/env.log\"\n"
    "echo run >> \"$D/runs.log\"\n"
    "OUT=\"\"; RESULT=\"\"; : > \"$D/assets.log\"\n"
    "while [ $# -gt 0 ]; do\n"
    "  case \"$1\" in\n"
    "    --capture) OUT=\"$2\"; shift 2\n"
    "      while [ $# -gt 0 ]; do case \"$1\" in --*) break;; *) printf '%s\\n' \"$1\" >> \"$D/assets.log\"; shift;; esac; done ;;\n"
    "    --capture-result) RESULT=\"$2\"; shift 2 ;;\n"
    "    --offscreen) shift ;;\n"
    "    *) shift 2 ;;\n"
    "  esac\n"
    "done\n"
    "WORK=$(dirname \"$RESULT\")\n"
    "echo \"$WORK\" > \"$D/work.log\"\n"
    "(cd \"$WORK\" && find t0 t1 t2 t3 -type f 2>/dev/null | sort) > \"$D/files.log\"\n"
    "MODE=$(cat \"$D/mode\" 2>/dev/null)\n"
    "case \"$MODE\" in\n"
    "  hang) exec sleep 60 ;;\n"
    "  crash) kill -SEGV $$ ;;\n"
    "  fail) exit 4 ;;\n"
    "  relicense) cp \"$D/restricted.licence.json\" \"$(cat \"$D/record.path\")\" ;;\n"
    "esac\n"
    "SEP=\"\"; I=0\n"
    "printf '{ \"format\": \"gucef.capture-result\", \"version\": 1, \"entries\": [' > \"$RESULT\"\n"
    "while IFS= read -r A; do\n"
    "  NAME=\"sheet$I.png\"\n"
    "  cp \"$D/sheet.png\" \"$OUT/$NAME\"\n"
    "  if [ \"$MODE\" = escape ]; then NAME=\"../settings.json\"; fi\n"
    "  printf '%s{ \"path\": \"%s\", \"ok\": true, \"file\": \"%s\", \"kind\": \"Model\", \"views\": [ \"front\", \"side\", \"top\", \"threeQuarter\" ],"
    " \"bounds\": { \"min\": [ 0, 0, 0 ], \"max\": [ 1, 2, 3 ] }, \"statistics\": { \"vertices\": 3, \"triangles\": 1 } }' \"$SEP\" \"$A\" \"$NAME\" >> \"$RESULT\"\n"
    "  SEP=\",\"; I=$((I+1))\n"
    "done < \"$D/assets.log\"\n"
    "printf '], \"complete\": true }' >> \"$RESULT\"\n"
    "exit 0\n";

CString
Attr( const CDataNode* node, const char* name )
{
    if ( GUCEF_NULL == node )
        return "<no node>";
    return node->GetAttributeValueOrChildValueByName( name ).AsString( "<none>", true );
}

const CDataNode*
TargetOf( const CAssetServiceDocument& result, UInt32 index )
{
    const CDataNode* list = result.document.FindChild( "targets" );
    return GUCEF_NULL == list ? GUCEF_NULL : list->GetChildAtIndex( index );
}

bool
HasPicture( const CAssetServiceDocument& result, UInt32 index )
{
    return index < result.images.size() && result.images[ index ].encoded.GetDataSize() > 8;
}

/** A request of render_sheet with targets given as JSON */
CAssetPipelineRequest
RenderRequest( const CString& targetsJson, UInt32 tile = 256, const CString& withheldRestrictions = CString::Empty )
{
    CAssetPipelineRequest request;
    request.operation = CAssetPipelineOperations::RenderSheet;
    request.arguments.SetName( "arguments" );
    request.arguments.SetNodeType( GUCEF_DATATYPE_OBJECT );
    request.arguments.SetAttribute( "tile", tile );
    if ( !withheldRestrictions.IsNULLOrEmpty() )
        request.arguments.SetAttribute( CAssetContentExposureGate::WithheldRestrictionsArgument, withheldRestrictions );
    CDataNode wrapper;
    if ( ASSETCONVERTER::CCanonicalJson::Parse( "{ \"value\": " + targetsJson + " }", wrapper ) && GUCEF_NULL != wrapper.FindChild( "value" ) )
    {
        CDataNode* list = request.arguments.AddChild( *wrapper.FindChild( "value" ) );
        list->SetName( "targets" );
    }
    return request;
}

CString
Target( const CString& packId, const CString& assetPath, const CString& stage = "source" )
{
    return "{ \"packId\": \"" + packId + "\", \"assetPath\": \"" + assetPath + "\"" +
           ( stage.IsNULLOrEmpty() ? CString::Empty : ", \"stage\": \"" + stage + "\"" ) + " }";
}

bool
WriteRecord( const CString& path, const CString& id, const CString& restriction )
{
    ASSETCONVERTER::CLicenceRecord record;
    record.m_id = id;
    record.m_store = "Test store";
    record.m_product = "Pack " + id;
    record.m_licenceName = "Test licence";
    record.m_seats = 1;
    if ( !restriction.IsNULLOrEmpty() )
        record.m_restrictions.insert( restriction );
    CDataNode node( "licence", GUCEF_DATATYPE_OBJECT );
    record.Serialize( node );
    return ASSETCONVERTER::CCanonicalJson::Store( path, node );
}

CString
RecordPath( const CString& id )
{
    return CString( Base ) + "/licences/" + id + ".licence.json";
}

bool
WriteManifest( const CString& id, const CString& record, const CString& source )
{
    CString text = "{ \"id\": \"" + id + "\", \"title\": \"Pack " + id + "\"";
    if ( !record.IsNULLOrEmpty() )
        text += ", \"licenceRecord\": \"" + record + "\", \"licenceFolder\": \"/rhtest/licences\"";
    text += ", \"source\": \"/rhtest/" + source + "\", \"importer\": \"auto\", \"intermediate\": \"/rhtest/intermediate/" + id + "\""
            ", \"output\": \"/rhtest/output/" + id + "\", \"cookTargets\": [ ], \"cookProfiles\": [ { \"name\": \"desktop\" } ] }";
    return WriteVfsFile( CString( Base ) + "/manifests/" + id + ".assetpack.json", text );
}

/** The roots, packs and licence records of the tests */
struct SRenderFixture
{
    CString disk;
    CString fakeFolder;
    CString workbench;
    CString captures;
    CPipelineOperationSettings operations;
    CPipelineConverterHook converter;
    TAssetStoreServicePtr service;
    bool ready;

    SRenderFixture( void )
        : disk()
        , fakeFolder()
        , workbench()
        , captures()
        , operations()
        , converter()
        , service()
        , ready( false )
    {
        disk = MountFreshDirectory( "rh", Base );
        const char* roots[][ 2 ] = { { "packs", "source" }, { "licences", "licences" }, { "manifests", "manifests" },
                                     { "intermediate", "intermediate" }, { "output", "output" } };
        for ( UInt32 r=0; r<5; ++r )
        {
            CAssetToolRoot root;
            root.id = roots[ r ][ 0 ];
            root.vfsPath = CString( Base ) + "/" + roots[ r ][ 0 ];
            root.diskPath = CombinePath( disk, roots[ r ][ 0 ] );
            root.kind = roots[ r ][ 1 ];
            root.writable = true;
            operations.roots.push_back( root );
            CreateDirs( root.diskPath );
        }
        converter.SetOperationSettings( operations );

        bool ok = WriteGltfPack( CString( Base ) + "/packs/plain", "Plain", CString::Empty, 3 );
        ok = WriteGltfPack( CString( Base ) + "/packs/nml", "Nml", CString::Empty, 1 ) && ok;
        ok = WriteRecord( RecordPath( "plain" ), "plain", CString::Empty ) && ok;
        ok = WriteRecord( RecordPath( "nml" ), "nml", ASSETCONVERTER::CLicenceRecord::NoMachineLearning ) && ok;
        ok = WriteRecord( RecordPath( "everything" ), "everything", CString::Empty ) && ok;
        ok = WriteManifest( "plain", "plain", "packs/plain" ) && ok;
        ok = WriteManifest( "nml", "nml", "packs/nml" ) && ok;
        ok = WriteManifest( "unrecorded", CString::Empty, "packs/unrecorded" ) && ok;

        fakeFolder = CombinePath( disk, "fake" );
        captures = CombinePath( disk, "captures" );
        workbench = CombinePath( fakeFolder, "AssetWorkbench" );
        CreateDirs( fakeFolder );
        CDynamicBuffer png;
        ok = MakePng( 32, 32, png ) && WriteVfsFile( CString( Base ) + "/fake/sheet.png", png ) && ok;
        ok = WriteVfsFile( CString( Base ) + "/fake/AssetWorkbench", CString( FakeWorkbench ) ) && ok;
        ok = WriteRecord( CString( Base ) + "/fake/restricted.licence.json", "plain", ASSETCONVERTER::CLicenceRecord::NoMachineLearning ) && ok;
        ok = WriteVfsFile( CString( Base ) + "/fake/record.path", CombinePath( CombinePath( disk, "licences" ), "plain.licence.json" ) ) && ok;
        #if ( GUCEF_PLATFORM == GUCEF_PLATFORM_LINUX )
        ok = 0 == ::chmod( workbench.C_String(), 0700 ) && ok;
        #endif
        SetEnv( FakeVariable, fakeFolder );
        SetEnv( CanaryVariable, "canary-secret-of-the-server" );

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
        config.converterHook = &converter;
        service = TAssetStoreServicePtr( CORE::CTSharedPtr< CIAssetStoreService, MT::CMutex >( GUCEF_NEW CLocalAssetStoreService( config ) ) );
        ready = ok && ASSETSTORE_STATUS_OK == service->Open();
    }

    ~SRenderFixture()
    {
        if ( !service.IsNULL() )
            service->Close();
        service.Unlink();
        UnmountDirectory( "rh" );
        SetEnv( FakeVariable, CString::Empty );
        SetEnv( CanaryVariable, CString::Empty );
    }

    CCaptureSettings Settings( void ) const
    {
        CCaptureSettings settings;
        settings.workbench = workbench;
        settings.directory = captures;
        settings.captureTimeoutMs = 20000;
        settings.passEnvironment.push_back( FakeVariable );
        return settings;
    }

    bool Start( CWorkbenchProcessRenderHook& hook, const CCaptureSettings& settings )
    {
        CString problem;
        if ( !hook.Initialize( settings, problem ) )
        {
            GUCEF_ERROR_LOG( LOGLEVEL_NORMAL, "TestRenderHook: " << problem );
            return false;
        }
        hook.SetService( service.GetPointerAlways() );
        hook.SetConverterRoots( operations.roots );
        return true;
    }

    void Mode( const CString& mode )
    {
        WriteVfsFile( CString( Base ) + "/fake/mode", mode );
    }

    CString Note( const CString& name ) const
    {
        return ReadVfsText( CString( Base ) + "/fake/" + name );
    }

    UInt32 Runs( void ) const
    {
        const CString text = Note( "runs.log" );
        return (UInt32) text.ParseElements( '\n', false ).size();
    }

    /** The work folders that are there now */
    UInt32 WorkFolders( const CWorkbenchProcessRenderHook& hook ) const
    {
        VFS::CVFS::TStringVector folders;
        VFS::CVfsGlobal::Instance()->GetVfs().GetDirList( folders, hook.GetVfsFolder() + "/work", false, false, CString::Empty );
        return (UInt32) folders.size();
    }

    bool ChildIsGone( void ) const
    {
        #if ( GUCEF_PLATFORM == GUCEF_PLATFORM_LINUX )
        const CString pid = Note( "pid" ).Trim( true ).Trim( false );
        return !pid.IsNULLOrEmpty() && 0 != ::kill( (pid_t) StringToUInt32( pid ), 0 );
        #else
        return true;
        #endif
    }
};

/** An observer of a render that cancels, or stops the hook, once the child runs a while */
class CRenderObserver : public CIAssetConversionObserver
{
    public:

    enum EAction { ACTION_CANCEL, ACTION_STOP, ACTION_SECOND_CALL };

    const SRenderFixture& fixture;
    CWorkbenchProcessRenderHook& hook;
    EAction action;
    mutable bool done;
    mutable TAssetStoreStatus secondStatus;
    mutable UInt64 firstSeenTick;

    CRenderObserver( const SRenderFixture& f, CWorkbenchProcessRenderHook& h, EAction a )
        : CIAssetConversionObserver(), fixture( f ), hook( h ), action( a ), done( false ), secondStatus( ASSETSTORE_STATUS_OK ), firstSeenTick( 0 )
    {
    }

    virtual bool IsCancelRequested( void ) const GUCEF_VIRTUAL_OVERRIDE
    {
        if ( done )
            return ACTION_CANCEL == action;
        // only once the child is there: it noted its pid and has had time to settle
        if ( !VFS::CVfsGlobal::Instance()->GetVfs().FileExists( CString( Base ) + "/fake/pid" ) )
            return false;
        if ( 0 == firstSeenTick )
        {
            firstSeenTick = MT::PrecisionTickCount();
            return false;
        }
        if ( MT::PrecisionTimerTicksToMs( MT::PrecisionTickCount() - firstSeenTick ) < 200 )
            return false;
        done = true;
        if ( ACTION_STOP == action )
            hook.RequestStop();
        else
        if ( ACTION_SECOND_CALL == action )
        {
            // the one capture slot is taken by the call that asks: a second call finds the renderer busy
            CAssetServiceDocument result;
            secondStatus = hook.Render( RenderRequest( "[ " + Target( "plain", "Models/SM_Tri_02.gltf" ) + " ]" ), result );
            hook.RequestStop();
        }
        return ACTION_CANCEL == action;
    }

    virtual void OnConversionProgress( UInt32, UInt32, const CString& ) GUCEF_VIRTUAL_OVERRIDE {}
};

/** A PNG of noise, which does not compress, with a red block in its top left corner */
bool
MakeNoisePng( UInt32 size, CDynamicBuffer& png )
{
    GUCEF::vector< UInt8 > pixels( (size_t) size * size * 3 );
    UInt32 state = 2463534242u;
    for ( size_t i=0; i<pixels.size(); ++i )
    {
        state ^= state << 13;
        state ^= state >> 17;
        state ^= state << 5;
        pixels[ i ] = (UInt8) state;
    }
    for ( UInt32 y=0; y<size/8; ++y )
    {
        for ( UInt32 x=0; x<size/8; ++x )
        {
            const size_t at = ( (size_t) y * size + x ) * 3;
            pixels[ at ] = 255;
            pixels[ at+1 ] = 0;
            pixels[ at+2 ] = 0;
        }
    }
    IMAGE::CPixelMap map( &pixels[ 0 ], size, size, IMAGE::PSF_RGB, GUCEF::DATATYPE_UINT8 );
    CString problem;
    return IMAGE::CPngImageCodec::EncodePixelMap( map, png, problem );
}

/** The data of the first picture of a tool result, as base 64 */
CString
ImageData( const CDataNode& response )
{
    const CDataNode* result = TESTFW::CTestMcpRig::GetResult( response );
    const CDataNode* content = GUCEF_NULL == result ? GUCEF_NULL : result->FindChild( "content" );
    if ( GUCEF_NULL != content )
        for ( CDataNode::const_iterator i=content->ConstBegin(); i!=content->ConstEnd(); ++i )
            if ( "image" == Attr( *i, "type" ) )
                return Attr( *i, "data" );
    return CString::Empty;
}

/** The blob of a resource read, as base 64 */
CString
BlobData( const CDataNode& response )
{
    const CDataNode* result = TESTFW::CTestMcpRig::GetResult( response );
    const CDataNode* contents = GUCEF_NULL == result ? GUCEF_NULL : result->FindChild( "contents" );
    const CDataNode* first = GUCEF_NULL == contents ? GUCEF_NULL : contents->GetChildAtIndex( 0 );
    return GUCEF_NULL == first ? CString::Empty : first->GetAttributeValueOrChildValueByName( "blob" ).AsString( CString::Empty, true );
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      TESTS                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

#if ( GUCEF_PLATFORM == GUCEF_PLATFORM_LINUX )
#define RENDER_TEST_NEEDS_SCRIPT
#else
#define RENDER_TEST_NEEDS_SCRIPT GUCEF_TESTFW_SKIP( "the stand-in for the workbench is a POSIX shell script" )
#endif

#define RENDER_TEST_END                                                                 \
    catch ( const ::GUCEF::TESTFW::STestSkipRequest& )                                  \
    {                                                                                   \
        throw;                                                                          \
    }                                                                                   \
    catch ( ... )                                                                       \
    {                                                                                   \
        ERRORHERE;                                                                      \
    }                                                                                   \
    GUCEF_TESTFW_TESTCASE_END

static void
TestRenderCaptureAndCache( void )
{
    GUCEF_TESTFW_TESTCASE( "Render hook: a sheet of a source file comes from a child with a fixed command line, an environment of its own and copies of the files of the asset alone; "
                           "the same content again comes from the cache; changed content or another tile is captured anew; nothing of the work folders stays" )
    try
    {
        RENDER_TEST_NEEDS_SCRIPT;
        SRenderFixture fixture;
        ASSERT_TRUE( fixture.ready );
        CWorkbenchProcessRenderHook hook;
        ASSERT_TRUE( fixture.Start( hook, fixture.Settings() ) );

        CAssetServiceDocument result;
        const CAssetPipelineRequest request = RenderRequest( "[ " + Target( "plain", "Models/SM_Tri_01.gltf" ) + " ]" );
        ASSERT_TRUE( ASSETSTORE_STATUS_OK == hook.Render( request, result ) );
        const CDataNode* entry = TargetOf( result, 0 );
        ASSERT_TRUE( HasPicture( result, 0 ) && "source" == Attr( entry, "stage" ) && "false" == Attr( entry, "cached" ) );
        ASSERT_TRUE( GUCEF_NULL != entry && GUCEF_NULL != entry->FindChild( "bounds" ) && GUCEF_NULL != entry->FindChild( "statistics" ) && GUCEF_NULL != entry->FindChild( "views" ) );
        ASSERT_TRUE( 64 == Attr( entry, "captureId" ).Length() );
        ASSERT_TRUE( 1 == fixture.Runs() && 1 == hook.GetCaptureRunCount() && 0 == fixture.WorkFolders( hook ) && 1 == hook.GetCache().GetEntryCount() );

        // the command line: fixed options and the names of the copies
        const CString args = fixture.Note( "args.log" );
        ASSERT_TRUE( args.HasSubstr( "--capture\n" ) >= 0 && args.HasSubstr( "t0/Models/SM_Tri_01.gltf\n" ) >= 0 && args.HasSubstr( "--offscreen\n" ) >= 0 &&
                     args.HasSubstr( "--capture-deadline\n" ) >= 0 && args.HasSubstr( "--capture-stage\nsource\n" ) >= 0 );
        ASSERT_TRUE( args.HasSubstr( "plain" ) < 0 );
        // the environment: what the hook gives, nothing else of this process
        const CString env = fixture.Note( "env.log" );
        ASSERT_TRUE( env.HasSubstr( "GUCEF_CONSOLE_LOGGER=none" ) >= 0 && env.HasSubstr( "HOME=" + CombinePath( fixture.captures, "home" ) ) >= 0 );
        ASSERT_TRUE( env.HasSubstr( "canary-secret-of-the-server" ) < 0 && env.HasSubstr( "\nDISPLAY=" ) < 0 );
        // the files: of the asset and what lies beside a source that was never converted, never of another pack
        const CString files = fixture.Note( "files.log" );
        ASSERT_TRUE( files.HasSubstr( "t0/Models/SM_Tri_01.gltf" ) >= 0 && files.HasSubstr( "t0/Models/tex.png" ) >= 0 );
        ASSERT_TRUE( files.HasSubstr( "SM_Tri_02" ) < 0 && files.HasSubstr( "pack.json" ) < 0 );

        // again: from the cache, no child
        ASSERT_TRUE( ASSETSTORE_STATUS_OK == hook.Render( request, result ) && HasPicture( result, 0 ) && "true" == Attr( TargetOf( result, 0 ), "cached" ) );
        ASSERT_TRUE( 1 == fixture.Runs() && 1 == hook.GetCacheHitCount() );
        ASSERT_TRUE( GUCEF_NULL != TargetOf( result, 0 )->FindChild( "bounds" ) );

        // another tile size, and changed content, are other pictures
        ASSERT_TRUE( ASSETSTORE_STATUS_OK == hook.Render( RenderRequest( "[ " + Target( "plain", "Models/SM_Tri_01.gltf" ) + " ]", 128 ), result ) );
        ASSERT_TRUE( "false" == Attr( TargetOf( result, 0 ), "cached" ) && 2 == fixture.Runs() );
        ASSERT_TRUE( WriteVfsFile( CString( Base ) + "/packs/plain/Models/SM_Tri_01.gltf", MakeTriangleGltf( "changed", "tex.png", "Changed" ) ) );
        ASSERT_TRUE( ASSETSTORE_STATUS_OK == hook.Render( request, result ) && "false" == Attr( TargetOf( result, 0 ), "cached" ) && 3 == fixture.Runs() );

        // several targets of one call are one child; an unknown file and an unknown pack fail on their own
        ASSERT_TRUE( ASSETSTORE_STATUS_OK == hook.Render( RenderRequest( "[ " + Target( "plain", "Models/SM_Tri_02.gltf" ) + ", " + Target( "plain", "Models/none.gltf" ) + ", " +
                                                                        Target( "nopack", "Models/SM_Tri_01.gltf" ) + ", " + Target( "plain", "Models/SM_Tri_03.gltf" ) + " ]" ), result ) );
        ASSERT_TRUE( 4 == fixture.Runs() && 4 == result.images.size() );
        ASSERT_TRUE( HasPicture( result, 0 ) && !HasPicture( result, 1 ) && !HasPicture( result, 2 ) && HasPicture( result, 3 ) );
        ASSERT_TRUE( "true" == Attr( TargetOf( result, 1 ), "failed" ) );

        // what the request may not name: no child, no picture
        const char* const escapes[] = { "../nml/Models/SM_Tri_01.gltf", "/etc/hostname", "Models/../../nml/Models/SM_Tri_01.gltf", "-Models/SM_Tri_01.gltf" };
        for ( UInt32 i=0; i<4; ++i )
        {
            ASSERT_TRUE( ASSETSTORE_STATUS_OK == hook.Render( RenderRequest( "[ " + Target( "plain", escapes[ i ] ) + " ]" ), result ) );
            ASSERT_TRUE( !HasPicture( result, 0 ) && "true" == Attr( TargetOf( result, 0 ), "failed" ) );
        }
        CAssetPipelineRequest bad = RenderRequest( "[ " + Target( "plain", "Models/SM_Tri_01.gltf", "../../x" ) + " ]" );
        ASSERT_TRUE( ASSETSTORE_STATUS_INVALID_ARGUMENT == hook.Render( bad, result ) && result.images.empty() );
        ASSERT_TRUE( ASSETSTORE_STATUS_INVALID_ARGUMENT == hook.Render( RenderRequest( "[ " + Target( "plain", "Models/SM_Tri_01.gltf" ) + " ]", 4096 ), result ) );
        ASSERT_TRUE( 4 == fixture.Runs() );

        // a file name the child answers with that is no name of its own folder is not followed
        fixture.Mode( "escape" );
        ASSERT_TRUE( ASSETSTORE_STATUS_OK == hook.Render( RenderRequest( "[ " + Target( "plain", "Models/SM_Tri_02.gltf" ) + " ]", 200 ), result ) );
        ASSERT_TRUE( !HasPicture( result, 0 ) && "true" == Attr( TargetOf( result, 0 ), "failed" ) );
        ASSERT_TRUE( 0 == fixture.WorkFolders( hook ) );
    }
    RENDER_TEST_END
}

/*-------------------------------------------------------------------------*/

static void
TestRenderCookTarget( void )
{
    GUCEF_TESTFW_TESTCASE( "Render hook, cook target: the child gets --cook-target; the target is part of the key only when it is not ogre, so the keys without target stay as they are; "
                           "the setting previewTarget serves stages without a request target; one child per target of a call; a target that is no id is refused" )
    try
    {
        RENDER_TEST_NEEDS_SCRIPT;
        SRenderFixture fixture;
        ASSERT_TRUE( fixture.ready );
        CWorkbenchProcessRenderHook hook;
        ASSERT_TRUE( fixture.Start( hook, fixture.Settings() ) );

        const CString one = "[ " + Target( "plain", "Models/SM_Tri_01.gltf" ) + " ]";
        CAssetServiceDocument result;

        // without a target: the default target, one bootstrap
        ASSERT_TRUE( ASSETSTORE_STATUS_OK == hook.Render( RenderRequest( one ), result ) && HasPicture( result, 0 ) );
        const CString plainId = Attr( TargetOf( result, 0 ), "captureId" );
        ASSERT_TRUE( fixture.Note( "args.log" ).HasSubstr( "--cook-target\nogre\n" ) >= 0 && 1 == fixture.Runs() );

        // ogre named: the same key, from the cache
        CAssetPipelineRequest named = RenderRequest( one );
        named.arguments.SetAttribute( "cookTarget", "ogre" );
        ASSERT_TRUE( ASSETSTORE_STATUS_OK == hook.Render( named, result ) && "true" == Attr( TargetOf( result, 0 ), "cached" ) );
        ASSERT_TRUE( plainId == Attr( TargetOf( result, 0 ), "captureId" ) && 1 == fixture.Runs() );

        // ogrenext named: another key, a child for that target, and then from the cache
        CAssetPipelineRequest next = RenderRequest( one );
        next.arguments.SetAttribute( "cookTarget", "ogrenext" );
        ASSERT_TRUE( ASSETSTORE_STATUS_OK == hook.Render( next, result ) && HasPicture( result, 0 ) && "false" == Attr( TargetOf( result, 0 ), "cached" ) );
        const CString nextId = Attr( TargetOf( result, 0 ), "captureId" );
        ASSERT_TRUE( nextId != plainId && 64 == nextId.Length() && 2 == fixture.Runs() );
        ASSERT_TRUE( fixture.Note( "args.log" ).HasSubstr( "--cook-target\nogrenext\n" ) >= 0 && fixture.Note( "args.log" ).HasSubstr( "--cook-target\nogre\n" ) < 0 );
        ASSERT_TRUE( ASSETSTORE_STATUS_OK == hook.Render( next, result ) && "true" == Attr( TargetOf( result, 0 ), "cached" ) && nextId == Attr( TargetOf( result, 0 ), "captureId" ) );
        ASSERT_TRUE( ASSETSTORE_STATUS_OK == hook.Render( RenderRequest( one ), result ) && plainId == Attr( TargetOf( result, 0 ), "captureId" ) && 2 == fixture.Runs() );

        // a target that is no id: no child
        CAssetPipelineRequest bad = RenderRequest( one );
        bad.arguments.SetAttribute( "cookTarget", "../ogre" );
        ASSERT_TRUE( ASSETSTORE_STATUS_INVALID_ARGUMENT == hook.Render( bad, result ) && result.images.empty() && 2 == fixture.Runs() );

        // two targets in one call that differ are two children, each with its own target
        ASSERT_TRUE( ASSETSTORE_STATUS_OK == hook.Render( RenderRequest( "[ " + Target( "plain", "Models/SM_Tri_02.gltf" ) + ", " + Target( "plain", "Models/SM_Tri_03.gltf" ) + " ]" ), result ) );
        ASSERT_TRUE( HasPicture( result, 0 ) && HasPicture( result, 1 ) && 3 == fixture.Runs() );
    }
    RENDER_TEST_END

    GUCEF_TESTFW_TESTCASE( "Render hook, cook target: the setting previewTarget is the target of the stage source without a request target, a request target wins, and the stage cooked of an asset that was "
                           "not converted fails for every target; the setting is read strictly" )
    try
    {
        RENDER_TEST_NEEDS_SCRIPT;
        SRenderFixture fixture;
        ASSERT_TRUE( fixture.ready );
        CCaptureSettings settings = fixture.Settings();
        settings.previewTarget = "ogrenext";
        CWorkbenchProcessRenderHook hook;
        ASSERT_TRUE( fixture.Start( hook, settings ) );

        const CString one = "[ " + Target( "plain", "Models/SM_Tri_01.gltf" ) + " ]";
        CAssetServiceDocument result;
        ASSERT_TRUE( ASSETSTORE_STATUS_OK == hook.Render( RenderRequest( one ), result ) && HasPicture( result, 0 ) );
        const CString previewId = Attr( TargetOf( result, 0 ), "captureId" );
        ASSERT_TRUE( fixture.Note( "args.log" ).HasSubstr( "--cook-target\nogrenext\n" ) >= 0 && 1 == fixture.Runs() );
        CAssetPipelineRequest next = RenderRequest( one );
        next.arguments.SetAttribute( "cookTarget", "ogrenext" );
        ASSERT_TRUE( ASSETSTORE_STATUS_OK == hook.Render( next, result ) && previewId == Attr( TargetOf( result, 0 ), "captureId" ) && "true" == Attr( TargetOf( result, 0 ), "cached" ) );
        CAssetPipelineRequest plain = RenderRequest( one );
        plain.arguments.SetAttribute( "cookTarget", "ogre" );
        ASSERT_TRUE( ASSETSTORE_STATUS_OK == hook.Render( plain, result ) && HasPicture( result, 0 ) && previewId != Attr( TargetOf( result, 0 ), "captureId" ) && 2 == fixture.Runs() );
        ASSERT_TRUE( fixture.Note( "args.log" ).HasSubstr( "--cook-target\nogre\n" ) >= 0 );

        // nothing was converted: no cooked picture, for either target, and no child
        const CString cooked = "[ " + Target( "plain", "Models/SM_Tri_01.gltf", "cooked" ) + " ]";
        for ( UInt32 t=0; t<2; ++t )
        {
            CAssetPipelineRequest request = RenderRequest( cooked );
            request.arguments.SetAttribute( "cookTarget", 0 == t ? "ogre" : "ogrenext" );
            ASSERT_TRUE( ASSETSTORE_STATUS_OK == hook.Render( request, result ) && !HasPicture( result, 0 ) && "true" == Attr( TargetOf( result, 0 ), "failed" ) );
        }
        ASSERT_TRUE( 2 == fixture.Runs() );

        // the setting
        CCaptureSettings loaded;
        CString problem;
        CDataNode good( "RenderHook", GUCEF_DATATYPE_OBJECT );
        good.SetAttribute( "previewTarget", "ogrenext" );
        ASSERT_TRUE( loaded.LoadStrict( good, problem ) && "ogrenext" == loaded.previewTarget );
        CDataNode refused( "RenderHook", GUCEF_DATATYPE_OBJECT );
        refused.SetAttribute( "previewTarget", "Ogre Next" );
        ASSERT_TRUE( !loaded.LoadStrict( refused, problem ) && "ogrenext" == loaded.previewTarget );
        ASSERT_TRUE( "ogre" == CCaptureSettings().previewTarget && CCaptureSettings::IsCookTargetId( "ogre-next_2" ) && !CCaptureSettings::IsCookTargetId( "" ) && !CCaptureSettings::IsCookTargetId( "a/b" ) );
    }
    RENDER_TEST_END
}

/*-------------------------------------------------------------------------*/

static void
TestRenderGate( void )
{
    GUCEF_TESTFW_TESTCASE( "Render hook, the content gate: a render for a learning consumer of a pack with noMachineLearning, and any render of a pack without a licence record, starts no "
                           "child; a sheet that is cached is not given out once the licence changed, and is removed; a licence that changes while the child runs withholds the picture; the files "
                           "of a withholding pack are not shown under another pack id, nor through a symbolic link" )
    try
    {
        RENDER_TEST_NEEDS_SCRIPT;
        SRenderFixture fixture;
        ASSERT_TRUE( fixture.ready );
        CWorkbenchProcessRenderHook hook;
        ASSERT_TRUE( fixture.Start( hook, fixture.Settings() ) );
        ASSERT_TRUE( WriteGltfPack( CString( Base ) + "/packs/unrecorded", "Unrecorded", CString::Empty, 1 ) );

        const CString learning( ASSETCONVERTER::CLicenceRecord::NoMachineLearning );
        CAssetServiceDocument result;
        ASSERT_TRUE( ASSETSTORE_STATUS_OK == hook.Render( RenderRequest( "[ " + Target( "nml", "Models/SM_Tri_01.gltf" ) + ", " + Target( "unrecorded", "Models/SM_Tri_01.gltf" ) + ", " +
                                                                        Target( "nml", "Models/SM_Tri_01.gltf", CString::Empty ) + " ]", 256, learning ), result ) );
        for ( UInt32 i=0; i<3; ++i )
            ASSERT_TRUE( !HasPicture( result, i ) && "true" == Attr( TargetOf( result, i ), "withheld" ) );
        ASSERT_TRUE( 0 == fixture.Runs() && 0 == hook.GetCache().GetEntryCount() );

        // cached while allowed, then the licence changes
        const CAssetPipelineRequest request = RenderRequest( "[ " + Target( "plain", "Models/SM_Tri_01.gltf" ) + " ]", 256, learning );
        ASSERT_TRUE( ASSETSTORE_STATUS_OK == hook.Render( request, result ) && HasPicture( result, 0 ) && 1 == hook.GetCache().GetEntryCount() );
        ASSERT_TRUE( WriteRecord( RecordPath( "plain" ), "plain", ASSETCONVERTER::CLicenceRecord::NoMachineLearning ) );
        ASSERT_TRUE( ASSETSTORE_STATUS_OK == hook.Render( request, result ) );
        ASSERT_TRUE( !HasPicture( result, 0 ) && "true" == Attr( TargetOf( result, 0 ), "withheld" ) && 1 == fixture.Runs() && 0 == hook.GetCacheHitCount() );
        ASSERT_TRUE( 0 == hook.GetCache().GetEntryCount() );
        ASSERT_TRUE( WriteRecord( RecordPath( "plain" ), "plain", CString::Empty ) );
        ASSERT_TRUE( ASSETSTORE_STATUS_OK == hook.Render( request, result ) && HasPicture( result, 0 ) && "false" == Attr( TargetOf( result, 0 ), "cached" ) && 2 == fixture.Runs() );

        // the licence changes while the child captures: the picture is neither given out nor kept
        fixture.Mode( "relicense" );
        ASSERT_TRUE( ASSETSTORE_STATUS_OK == hook.Render( RenderRequest( "[ " + Target( "plain", "Models/SM_Tri_02.gltf" ) + " ]", 256, learning ), result ) );
        ASSERT_TRUE( 3 == fixture.Runs() );
        ASSERT_TRUE( !HasPicture( result, 0 ) && "true" == Attr( TargetOf( result, 0 ), "withheld" ) && 0 == hook.GetCache().GetEntryCount() );
        fixture.Mode( CString::Empty );
        ASSERT_TRUE( WriteRecord( RecordPath( "plain" ), "plain", CString::Empty ) );

        // a pack whose sources take in those of the withholding pack shows nothing of them
        ASSERT_TRUE( WriteManifest( "everything", "everything", "packs" ) );
        ASSERT_TRUE( ASSETSTORE_STATUS_OK == hook.Render( RenderRequest( "[ " + Target( "everything", "nml/Models/SM_Tri_01.gltf" ) + " ]", 256, learning ), result ) );
        ASSERT_TRUE( !HasPicture( result, 0 ) && "true" == Attr( TargetOf( result, 0 ), "withheld" ) && 3 == fixture.Runs() );

        #if ( GUCEF_PLATFORM == GUCEF_PLATFORM_LINUX )
        // a symbolic link in the sources of a pack that leads into the sources of another one
        const CString link = CombinePath( fixture.disk, "packs/plain/Models/linked.gltf" );
        ASSERT_TRUE( 0 == ::symlink( "../../nml/Models/SM_Tri_01.gltf", link.C_String() ) );
        ASSERT_TRUE( ASSETSTORE_STATUS_OK == hook.Render( RenderRequest( "[ " + Target( "plain", "Models/linked.gltf" ) + " ]", 256, learning ), result ) );
        ASSERT_TRUE( !HasPicture( result, 0 ) && 3 == fixture.Runs() );
        #endif

        // a client that views: the pack with noMachineLearning is shown, also under the pack id that takes in its files
        const CString ofNml = "[ " + Target( "nml", "Models/SM_Tri_01.gltf" ) + " ]";
        ASSERT_TRUE( ASSETSTORE_STATUS_OK == hook.Render( RenderRequest( ofNml ), result ) && HasPicture( result, 0 ) && 4 == fixture.Runs() );
        ASSERT_TRUE( ASSETSTORE_STATUS_OK == hook.Render( RenderRequest( "[ " + Target( "everything", "nml/Models/SM_Tri_01.gltf" ) + " ]" ), result ) );
        ASSERT_TRUE( HasPicture( result, 0 ) );

        // the sheet that is cached for it is not given to a learning consumer
        const UInt32 runs = fixture.Runs();
        ASSERT_TRUE( ASSETSTORE_STATUS_OK == hook.Render( RenderRequest( ofNml, 256, learning ), result ) );
        ASSERT_TRUE( !HasPicture( result, 0 ) && "true" == Attr( TargetOf( result, 0 ), "withheld" ) && runs == fixture.Runs() );

        // noRedistribution withholds no picture, from a client that views and from a learning consumer
        ASSERT_TRUE( WriteRecord( RecordPath( "plain" ), "plain", ASSETCONVERTER::CLicenceRecord::NoRedistribution ) );
        const CString ofPlain = "[ " + Target( "plain", "Models/SM_Tri_01.gltf" ) + " ]";
        ASSERT_TRUE( ASSETSTORE_STATUS_OK == hook.Render( RenderRequest( ofPlain ), result ) && HasPicture( result, 0 ) );
        ASSERT_TRUE( ASSETSTORE_STATUS_OK == hook.Render( RenderRequest( ofPlain, 256, learning ), result ) && HasPicture( result, 0 ) );
        ASSERT_TRUE( WriteRecord( RecordPath( "plain" ), "plain", CString::Empty ) );
    }
    RENDER_TEST_END
}

/*-------------------------------------------------------------------------*/

static void
TestRenderChildProblems( void )
{
    GUCEF_TESTFW_LONG_TESTCASE( "Render hook, a child that misbehaves: one that hangs is ended after its time, one that crashes or fails fails its targets only; a cancel and a stop end the child "
                           "at once; a second call while the one slot is taken and nothing may queue is busy; the hook works on and leaves no work folder or process" )
    try
    {
        RENDER_TEST_NEEDS_SCRIPT;
        SRenderFixture fixture;
        ASSERT_TRUE( fixture.ready );
        CCaptureSettings settings = fixture.Settings();
        settings.captureTimeoutMs = 1500;
        settings.maxQueuedCaptures = 0;
        CWorkbenchProcessRenderHook hook;
        ASSERT_TRUE( fixture.Start( hook, settings ) );
        const CAssetPipelineRequest request = RenderRequest( "[ " + Target( "plain", "Models/SM_Tri_01.gltf" ) + " ]" );
        CAssetServiceDocument result;

        fixture.Mode( "hang" );
        UInt64 started = MT::PrecisionTickCount();
        ASSERT_TRUE( ASSETSTORE_STATUS_OK == hook.Render( request, result ) );
        ASSERT_TRUE( !HasPicture( result, 0 ) && Attr( TargetOf( result, 0 ), "reason" ).HasSubstr( "longer than" ) >= 0 );
        ASSERT_TRUE( MT::PrecisionTimerTicksToMs( MT::PrecisionTickCount() - started ) < 15000 && fixture.ChildIsGone() && 0 == fixture.WorkFolders( hook ) );

        fixture.Mode( "crash" );
        ASSERT_TRUE( ASSETSTORE_STATUS_OK == hook.Render( request, result ) );
        ASSERT_TRUE( !HasPicture( result, 0 ) && Attr( TargetOf( result, 0 ), "reason" ).HasSubstr( "abnormally" ) >= 0 && fixture.ChildIsGone() && 0 == fixture.WorkFolders( hook ) );
        fixture.Mode( "fail" );
        ASSERT_TRUE( ASSETSTORE_STATUS_OK == hook.Render( request, result ) && !HasPicture( result, 0 ) );
        ASSERT_TRUE( 0 == hook.GetCache().GetEntryCount() );

        // a program that is no program
        fixture.Mode( CString::Empty );
        ASSERT_TRUE( ASSETSTORE_STATUS_OK == hook.Render( request, result ) && HasPicture( result, 0 ) );

        fixture.Mode( "hang" );
        CCaptureSettings patient = fixture.Settings();
        patient.maxQueuedCaptures = 0;
        CWorkbenchProcessRenderHook second;
        ASSERT_TRUE( fixture.Start( second, patient ) );
        VFS::CVfsGlobal::Instance()->GetVfs().DeleteFile( CString( Base ) + "/fake/pid", true );
        CRenderObserver cancel( fixture, second, CRenderObserver::ACTION_CANCEL );
        CAssetPipelineRequest cancelled = RenderRequest( "[ " + Target( "plain", "Models/SM_Tri_03.gltf" ) + " ]" );
        cancelled.observer = &cancel;
        started = MT::PrecisionTickCount();
        ASSERT_TRUE( ASSETSTORE_STATUS_CANCELLED == second.Render( cancelled, result ) && result.images.empty() );
        ASSERT_TRUE( MT::PrecisionTimerTicksToMs( MT::PrecisionTickCount() - started ) < 10000 && fixture.ChildIsGone() && 0 == fixture.WorkFolders( second ) );

        VFS::CVfsGlobal::Instance()->GetVfs().DeleteFile( CString( Base ) + "/fake/pid", true );
        CRenderObserver busy( fixture, second, CRenderObserver::ACTION_SECOND_CALL );
        CAssetPipelineRequest held = cancelled;
        held.observer = &busy;
        started = MT::PrecisionTickCount();
        ASSERT_TRUE( ASSETSTORE_STATUS_CANCELLED == second.Render( held, result ) );
        ASSERT_TRUE( ASSETSTORE_STATUS_RATE_LIMITED == busy.secondStatus );
        ASSERT_TRUE( MT::PrecisionTimerTicksToMs( MT::PrecisionTickCount() - started ) < 10000 && fixture.ChildIsGone() );
        // stopped: nothing more is rendered
        ASSERT_TRUE( ASSETSTORE_STATUS_UNAVAILABLE == second.Render( request, result ) );
        ASSERT_TRUE( 0 == second.GetActiveCallCount() );
    }
    RENDER_TEST_END
}

/*-------------------------------------------------------------------------*/

static void
TestRenderBoundsAndSettings( void )
{
    GUCEF_TESTFW_TESTCASE( "Render hook, bounds: the cache keeps no more entries or bytes than it may and drops a damaged sheet; work folders an ended process left are removed by their age; "
                           "settings are read strictly; without a workbench the hook does not start" )
    try
    {
        CCaptureSettings read;
        CString problem;
        CDataNode node( "RenderHook", GUCEF_DATATYPE_OBJECT );
        node.SetAttribute( "captureTimeoutMs", (UInt32) 5000 );
        node.SetAttribute( "renderer", CString( "Vulkan" ) );
        ASSERT_TRUE( read.LoadStrict( node, problem ) && 5000 == read.captureTimeoutMs && "Vulkan" == read.renderer && 1 == read.maxConcurrentCaptures );
        node.SetAttribute( "renderer", CString( "Direct3D" ) );
        ASSERT_FALSE( read.LoadStrict( node, problem ) );
        node.SetAttribute( "renderer", CString( "OpenGL" ) );
        node.SetAttribute( "captureTimeoutMs", (UInt32) 100000000 );
        ASSERT_FALSE( read.LoadStrict( node, problem ) );
        node.SetAttribute( "captureTimeoutMs", (UInt32) 5000 );
        node.SetAttribute( "unknownMember", true );
        ASSERT_FALSE( read.LoadStrict( node, problem ) );

        CCaptureSettings missing;
        missing.workbench = "/nowhere/AssetWorkbench";
        missing.directory = "/nowhere";
        CWorkbenchProcessRenderHook none;
        ASSERT_FALSE( none.Initialize( missing, problem ) );
        CAssetServiceDocument result;
        ASSERT_TRUE( ASSETSTORE_STATUS_UNSUPPORTED == none.Render( RenderRequest( "[ " + Target( "plain", "a" ) + " ]" ), result ) );

        RENDER_TEST_NEEDS_SCRIPT;
        SRenderFixture fixture;
        ASSERT_TRUE( fixture.ready );
        CreateDirs( CombinePath( fixture.captures, "work/w1000-00000000/out" ) );
        CCaptureSettings settings = fixture.Settings();
        settings.maxCacheEntries = 2;
        CWorkbenchProcessRenderHook hook;
        ASSERT_TRUE( fixture.Start( hook, settings ) );
        ASSERT_FALSE( DirExists( CombinePath( fixture.captures, "work/w1000-00000000" ) ) );

        CString::StringVector keys;
        for ( UInt32 tile=128; tile<=130; ++tile )
        {
            ASSERT_TRUE( ASSETSTORE_STATUS_OK == hook.Render( RenderRequest( "[ " + Target( "plain", "Models/SM_Tri_01.gltf" ) + " ]", tile ), result ) && HasPicture( result, 0 ) );
            keys.push_back( Attr( TargetOf( result, 0 ), "captureId" ) );
            MT::ThreadDelay( 5 );
        }
        ASSERT_TRUE( 2 == hook.GetCache().GetEntryCount() );
        VFS::CVFS& vfs = VFS::CVfsGlobal::Instance()->GetVfs();
        const CString cache = hook.GetVfsFolder() + "/cache/";
        ASSERT_TRUE( !vfs.FileExists( cache + keys[ 0 ] + ".png" ) && vfs.FileExists( cache + keys[ 2 ] + ".png" ) );

        // a sheet that is not the one its entry names is dropped, and captured again
        ASSERT_TRUE( WriteVfsFile( cache + keys[ 2 ] + ".png", CString( "damaged" ) ) );
        const UInt32 runs = fixture.Runs();
        ASSERT_TRUE( ASSETSTORE_STATUS_OK == hook.Render( RenderRequest( "[ " + Target( "plain", "Models/SM_Tri_01.gltf" ) + " ]", 130 ), result ) && HasPicture( result, 0 ) );
        ASSERT_TRUE( "false" == Attr( TargetOf( result, 0 ), "cached" ) && runs + 1 == fixture.Runs() );

        // a byte limit the sheets do not fit in keeps nothing
        settings.maxCacheEntries = 100;
        settings.maxCacheBytes = 16;
        ASSERT_TRUE( fixture.Start( hook, settings ) );
        ASSERT_TRUE( 0 == hook.GetCache().GetEntryCount() );
        ASSERT_TRUE( ASSETSTORE_STATUS_OK == hook.Render( RenderRequest( "[ " + Target( "plain", "Models/SM_Tri_01.gltf" ) + " ]" ), result ) && HasPicture( result, 0 ) );
        ASSERT_TRUE( 0 == hook.GetCache().GetEntryCount() && 0 == hook.GetCache().GetByteCount() );
    }
    RENDER_TEST_END
}

/*-------------------------------------------------------------------------*/

static void
TestRenderThroughTools( void )
{
    GUCEF_TESTFW_TESTCASE( "Render hook through the asset tools over MCP: render_sheet answers an image per shown target with its description, withheld targets without one; "
                           "the service says it has a renderer; the captures of a minute are bounded" )
    try
    {
        RENDER_TEST_NEEDS_SCRIPT;
        SRenderFixture fixture;
        ASSERT_TRUE( fixture.ready );
        CWorkbenchProcessRenderHook hook;
        ASSERT_TRUE( fixture.Start( hook, fixture.Settings() ) );
        static_cast< CLocalAssetStoreService* >( fixture.service.GetPointerAlways() )->SetRenderHook( &hook );
        CAssetServiceInfo info;
        ASSERT_TRUE( ASSETSTORE_STATUS_OK == fixture.service->GetServiceInfo( info ) && info.hasRenderer );

        {
            TESTFW::CTestMcpRig rig( "local:tester" );
            CAssetToolSetSettings toolSettings;
            toolSettings.name = "rhmcp";
            toolSettings.roots = fixture.operations.roots;
            CAssetToolSet toolSet( fixture.service, toolSettings );
            CString error;
            ASSERT_TRUE( toolSet.RegisterInto( rig.GetServer(), error ) );
            CAssetToolsExposure exposure;
            exposure.m_maxCapturesPerMinute = 2;
            toolSet.GetContext().GetExposureControl().SetState( exposure );

            CDataNode response;
            const CString arguments = "{\"targets\":[{\"packId\":\"unrecorded\",\"assetPath\":\"Models/SM_Tri_01.gltf\"},"
                                      "{\"packId\":\"plain\",\"assetPath\":\"Models/SM_Tri_01.gltf\",\"stage\":\"source\"},"
                                      "{\"packId\":\"nml\",\"assetPath\":\"Models/SM_Tri_01.gltf\",\"stage\":\"source\"}]}";
            ASSERT_TRUE( rig.CallTool( "1", "render_sheet", arguments, response, 30000 ) && !TESTFW::CTestMcpRig::IsToolError( response ) );
            const CDataNode* structured = TESTFW::CTestMcpRig::GetStructuredContent( response );
            const CDataNode* targets = GUCEF_NULL == structured ? GUCEF_NULL : structured->FindChild( "targets" );
            ASSERT_TRUE( GUCEF_NULL != targets && "true" == Attr( structured, "supported" ) );
            if ( GUCEF_NULL != targets )
            {
                ASSERT_TRUE( "true" == Attr( targets->GetChildAtIndex( 0 ), "withheld" ) );
                const CDataNode* shown = targets->GetChildAtIndex( 1 );
                ASSERT_TRUE( "source" == Attr( shown, "stage" ) && 64 == Attr( shown, "captureId" ).Length() && GUCEF_NULL != shown->FindChild( "bounds" ) );
                const CDataNode* flagged = targets->GetChildAtIndex( 2 );
                ASSERT_TRUE( "true" != Attr( flagged, "withheld" ) && 64 == Attr( flagged, "captureId" ).Length() );
            }
            CString text;
            COM::CJsonRpcEndpoint::ToJsonText( response, text );
            const Int32 image = text.HasSubstr( "\"image\"" );
            ASSERT_TRUE( image >= 0 && text.HasSubstr( "image/png" ) >= 0 );
            ASSERT_TRUE( text.HasSubstr( "threeQuarter" ) >= 0 && text.HasSubstr( "size 1" ) >= 0 );
            ASSERT_TRUE( text.HasSubstr( fixture.disk ) < 0 );

            // the argument cookTarget reaches the child
            const CString nextArguments = "{\"cookTarget\":\"ogrenext\",\"targets\":[{\"packId\":\"plain\",\"assetPath\":\"Models/SM_Tri_01.gltf\",\"stage\":\"source\"}]}";
            ASSERT_TRUE( rig.CallTool( "2", "render_sheet", nextArguments, response, 30000 ) && !TESTFW::CTestMcpRig::IsToolError( response ) );
            ASSERT_TRUE( fixture.Note( "args.log" ).HasSubstr( "--cook-target\nogrenext\n" ) >= 0 );
            const CDataNode* nextStructured = TESTFW::CTestMcpRig::GetStructuredContent( response );
            const CDataNode* nextTargets = GUCEF_NULL == nextStructured ? GUCEF_NULL : nextStructured->FindChild( "targets" );
            ASSERT_TRUE( GUCEF_NULL != nextTargets && 64 == Attr( nextTargets->GetChildAtIndex( 0 ), "captureId" ).Length() );
            ASSERT_TRUE( rig.CallTool( "3", "render_sheet", arguments, response, 30000 ) );
            COM::CJsonRpcEndpoint::ToJsonText( response, text );
            ASSERT_TRUE( text.HasSubstr( "busy:" ) >= 0 && text.HasSubstr( "image/png" ) < 0 );
            toolSet.Unregister( 5000 );
        }
        static_cast< CLocalAssetStoreService* >( fixture.service.GetPointerAlways() )->SetRenderHook( GUCEF_NULL );
    }
    RENDER_TEST_END
}

/*-------------------------------------------------------------------------*/

static void
TestRenderSheetResource( void )
{
    GUCEF_TESTFW_LONG_TESTCASE( "Render sheets over MCP: a sheet above 1 MiB is scaled down, and sheetUri names the resource that gives the same picture; the resource follows the "
                           "licence as the tool does (the gate of the tools and that of the renderer), at every read; a sheet that was never given out is not found" )
    try
    {
        RENDER_TEST_NEEDS_SCRIPT;
        SRenderFixture fixture;
        ASSERT_TRUE( fixture.ready );
        CDynamicBuffer noise;
        ASSERT_TRUE( MakeNoisePng( 1036, noise ) && noise.GetDataSize() > CAssetRenderSheetTool::MaxImageBytes &&
                     WriteVfsFile( CString( Base ) + "/fake/sheet.png", noise ) );

        // scaled down: smaller, within the bound, the picture the right way up
        CDynamicBuffer shrunk;
        UInt32 width = 0;
        UInt32 height = 0;
        ASSERT_TRUE( CAssetRenderSheetTool::ShrinkSheet( noise, CAssetRenderSheetTool::MaxImageBytes, shrunk, width, height ) );
        ASSERT_TRUE( shrunk.GetDataSize() <= CAssetRenderSheetTool::MaxImageBytes && width < 1036 && width > 256 && width == height );
        {
            CDynamicBufferAccess access( shrunk );
            IMAGE::CImage image;
            IMAGE::TPixelMapPtr map;
            ASSERT_TRUE( image.Load( access, "png", true, false ) && image.TryGetPixelMap( 0, 0, map ) && !map.IsNULL() && width == map->GetWidthInPixels() );
            if ( !map.IsNULL() )
            {
                IMAGE::TPixelMapPtr rgba;
                ASSERT_TRUE( map->ConvertFormatTo( IMAGE::PSF_RGBA, GUCEF::DATATYPE_UINT8, rgba ) && !rgba.IsNULL() );
                if ( !rgba.IsNULL() )
                {
                    const UInt8* topLeft = static_cast< const UInt8* >( rgba->GetDataPtr() ) + ( (size_t) 8 * width + 8 ) * 4;
                    ASSERT_TRUE( topLeft[ 0 ] > 230 && topLeft[ 1 ] < 25 && topLeft[ 2 ] < 25 );
                }
            }
        }

        CWorkbenchProcessRenderHook hook;
        ASSERT_TRUE( fixture.Start( hook, fixture.Settings() ) );
        static_cast< CLocalAssetStoreService* >( fixture.service.GetPointerAlways() )->SetRenderHook( &hook );
        {
            TESTFW::CTestMcpRig rig( "local:tester" );
            CAssetToolSetSettings toolSettings;
            toolSettings.name = "rhsheets";
            toolSettings.roots = fixture.operations.roots;
            CAssetToolSet toolSet( fixture.service, toolSettings );
            CString error;
            ASSERT_TRUE( toolSet.RegisterInto( rig.GetServer(), error ) );

            CDataNode response;
            const CString arguments = "{\"targets\":[{\"packId\":\"plain\",\"assetPath\":\"Models/SM_Tri_01.gltf\",\"stage\":\"source\"}],\"tile\":512}";
            ASSERT_TRUE( rig.CallTool( "1", "render_sheet", arguments, response, 30000 ) && !TESTFW::CTestMcpRig::IsToolError( response ) );
            const CDataNode* structured = TESTFW::CTestMcpRig::GetStructuredContent( response );
            const CDataNode* targets = GUCEF_NULL == structured ? GUCEF_NULL : structured->FindChild( "targets" );
            const CDataNode* shown = GUCEF_NULL == targets ? GUCEF_NULL : targets->GetChildAtIndex( 0 );
            ASSERT_TRUE( "true" == Attr( shown, "scaled" ) && "512" == Attr( shown, "tile" ) && CORE::ToString( width ) == Attr( shown, "width" ) );
            const CString uri = Attr( shown, "sheetUri" );
            const CString captureId = Attr( shown, "captureId" );
            ASSERT_TRUE( "assettools://sheets/" + captureId == uri && 64 == captureId.Length() );
            const CString picture = ImageData( response );
            ASSERT_TRUE( !picture.IsNULLOrEmpty() && picture.ByteSize() - 1 <= ( CAssetRenderSheetTool::MaxImageBytes / 3 + 1 ) * 4 );

            const CString read = "\"uri\":\"" + uri + "\"";
            ASSERT_TRUE( rig.Request( "2", "resources/read", read, response, 30000 ) && 0 == TESTFW::CTestMcpRig::GetErrorCode( response ) );
            ASSERT_TRUE( picture == BlobData( response ) && 1 == fixture.Runs() );
            ASSERT_TRUE( rig.Request( "3", "resources/templates/list", CString::Empty, response, 10000 ) );
            CString list;
            COM::CJsonRpcEndpoint::ToJsonText( response, list );
            ASSERT_TRUE( 0 <= list.HasSubstr( "assettools://sheets/{captureId}" ) );
            ASSERT_TRUE( rig.Request( "4", "resources/read", "\"uri\":\"assettools://sheets/neverrendered\"", response, 10000 ) && -32602 == TESTFW::CTestMcpRig::GetErrorCode( response ) );

            // noMachineLearning does not withhold from a client that views
            ASSERT_TRUE( WriteRecord( RecordPath( "plain" ), "plain", ASSETCONVERTER::CLicenceRecord::NoMachineLearning ) );
            ASSERT_TRUE( rig.Request( "41", "resources/read", read, response, 30000 ) && 0 == TESTFW::CTestMcpRig::GetErrorCode( response ) && picture == BlobData( response ) );

            // the licence changes to one that withholds: the resource refuses as the tool does, and gives the picture again once it may
            ASSERT_TRUE( VFS::CVfsGlobal::Instance()->GetVfs().DeleteFile( CString( Base ) + "/licences/plain.licence.json", true ) );
            ASSERT_TRUE( rig.CallTool( "5", "render_sheet", arguments, response, 30000 ) );
            ASSERT_TRUE( ImageData( response ).IsNULLOrEmpty() );
            ASSERT_TRUE( rig.Request( "6", "resources/read", read, response, 30000 ) && -31003 == TESTFW::CTestMcpRig::GetErrorCode( response ) );
            CString refused;
            COM::CJsonRpcEndpoint::ToJsonText( response, refused );
            ASSERT_TRUE( 0 <= refused.HasSubstr( "content-withheld" ) && 0 > refused.HasSubstr( "\"blob\"" ) );
            ASSERT_TRUE( WriteRecord( RecordPath( "plain" ), "plain", CString::Empty ) );
            ASSERT_TRUE( rig.Request( "7", "resources/read", read, response, 30000 ) && 0 == TESTFW::CTestMcpRig::GetErrorCode( response ) && picture == BlobData( response ) );

            // a refusal that only the renderer sees: another pack that withholds takes the same files
            ASSERT_TRUE( WriteManifest( "everything", "everything-without-record", "packs" ) );
            ASSERT_TRUE( rig.CallTool( "8", "render_sheet", arguments, response, 30000 ) );
            ASSERT_TRUE( ImageData( response ).IsNULLOrEmpty() );
            ASSERT_TRUE( rig.Request( "9", "resources/read", read, response, 30000 ) && -31003 == TESTFW::CTestMcpRig::GetErrorCode( response ) );
            ASSERT_TRUE( 0 == hook.GetCache().GetEntryCount() );
            ASSERT_TRUE( VFS::CVfsGlobal::Instance()->GetVfs().DeleteFile( CString( Base ) + "/manifests/everything.assetpack.json", true ) );

            // the picture left the cache with the refusal: it is gone, and no capture is started by a read
            const UInt32 runs = fixture.Runs();
            ASSERT_TRUE( rig.Request( "10", "resources/read", read, response, 30000 ) && -32602 == TESTFW::CTestMcpRig::GetErrorCode( response ) );
            ASSERT_TRUE( runs == fixture.Runs() );
            toolSet.Unregister( 5000 );
        }
        static_cast< CLocalAssetStoreService* >( fixture.service.GetPointerAlways() )->SetRenderHook( GUCEF_NULL );
    }
    RENDER_TEST_END
}

/*-------------------------------------------------------------------------*/

static void
TestRenderRealWorkbench( void )
{
    GUCEF_TESTFW_TESTCASE( "Render hook with the workbench itself (GUCEF_TEST_ASSETWORKBENCH_EXE): a contact sheet of a glTF file with its bounds and statistics, and from the cache again" )
    try
    {
        const CString executable = GetEnv( "GUCEF_TEST_ASSETWORKBENCH_EXE" );
        if ( executable.IsNULLOrEmpty() || !FileExists( executable ) )
            GUCEF_TESTFW_SKIP( "GUCEF_TEST_ASSETWORKBENCH_EXE names no workbench executable" );
        SRenderFixture fixture;
        ASSERT_TRUE( fixture.ready );
        CCaptureSettings settings;
        settings.workbench = executable;
        settings.directory = fixture.captures;
        CWorkbenchProcessRenderHook hook;
        ASSERT_TRUE( fixture.Start( hook, settings ) );
        CAssetServiceDocument result;
        const CAssetPipelineRequest request = RenderRequest( "[ " + Target( "plain", "Models/SM_Tri_01.gltf" ) + " ]" );
        ASSERT_TRUE( ASSETSTORE_STATUS_OK == hook.Render( request, result ) );
        const CDataNode* entry = TargetOf( result, 0 );
        ASSERT_TRUE( HasPicture( result, 0 ) );
        ASSERT_TRUE( GUCEF_NULL != entry && GUCEF_NULL != entry->FindChild( "statistics" ) && "3" == Attr( entry->FindChild( "statistics" ), "vertices" ) );
        ASSERT_TRUE( GUCEF_NULL != entry && GUCEF_NULL != entry->FindChild( "bounds" ) );
        ASSERT_TRUE( ASSETSTORE_STATUS_OK == hook.Render( request, result ) && "true" == Attr( TargetOf( result, 0 ), "cached" ) && 1 == hook.GetCaptureRunCount() );
        ASSERT_TRUE( 0 == fixture.WorkFolders( hook ) );
    }
    RENDER_TEST_END
}

/*-------------------------------------------------------------------------*/

void
PerformRenderHookTests( void )
{
    GUCEF_TESTFW_SUITE_SCOPE( "ConverterHook.RenderHook" );

    TestRenderCaptureAndCache();
    TestRenderCookTarget();
    TestRenderGate();
    TestRenderChildProblems();
    TestRenderBoundsAndSettings();
    TestRenderThroughTools();
    TestRenderSheetResource();
    TestRenderRealWorkbench();
}
