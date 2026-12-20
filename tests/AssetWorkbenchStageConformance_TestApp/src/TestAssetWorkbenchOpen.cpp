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

#include <string.h>

#ifndef GUCEF_TEST_FRAMEWORK_H
#include "gucef_test_framework.h"
#define GUCEF_TEST_FRAMEWORK_H
#endif /* GUCEF_TEST_FRAMEWORK_H ? */

#ifndef GUCEF_VFS_H
#include "gucefVFS.h"
#define GUCEF_VFS_H
#endif /* GUCEF_VFS_H ? */

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#ifndef GUCEF_CORE_DVCPPFILEUTILS_H
#include "dvcppfileutils.h"
#define GUCEF_CORE_DVCPPFILEUTILS_H
#endif /* GUCEF_CORE_DVCPPFILEUTILS_H ? */

#include "AssetWorkbenchLib.h"
#include "AssetWorkbenchLib_CAssetOpener.h"

#include "TestAssetWorkbenchSupport.h"
#include "TestAssetWorkbenchAssets.h"
#include "TestAssetWorkbenchOpen.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

using namespace GUCEF;
using namespace GUCEF::ASSETWORKBENCH;

/*-------------------------------------------------------------------------//
//                                                                         //
//      MACROS                                                             //
//                                                                         //
//-------------------------------------------------------------------------*/

#define ERRORHERE       GUCEF_TESTFW_ERRORHERE
#define ASSERT_TRUE(t)  GUCEF_TESTFW_ASSERT_TRUE(t)
#define ASSERT_FALSE(t) GUCEF_TESTFW_ASSERT_FALSE(t)

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

bool
AddEntry( VFS::CIArchiveWriter& writer, const CORE::CString& name, const CORE::CString& text )
{
    CORE::CDynamicBuffer content;
    content.CopyFrom( text.Length(), text.C_String() );
    CORE::CDynamicBufferAccess access( content );
    VFS::CArchiveWriterEntrySettings settings;
    return writer.AddFile( name, access, settings );
}

/** A zip with a model, a picture and a text file in a folder */
bool
WriteTestZip( const CORE::CString& path, const CORE::CString& dir )
{
    VFS::CVFS& vfs = VFS::CVfsGlobal::Instance()->GetVfs();
    CORE::CFileAccess output( path, "wb" );
    VFS::CVFS::TArchiveWriterPtr writer = vfs.CreateArchiveWriter( "zip" );
    if ( writer.IsNULL() || !writer->Open( output ) )
        return false;
    VFS::CArchiveWriterEntrySettings settings;
    bool ok = writer->AddFileFromPath( "Models/model.gltf", dir + "/model.gltf", settings );
    ok = ok && writer->AddFileFromPath( "Textures/checker.png", dir + "/checker.png", settings );
    ok = ok && AddEntry( *writer, "readme.txt", "zip\n" );
    return writer->Close() && ok;
}

/** A Unity package of one asset: the way the VFS reads them is a tar.gz of folders with "asset" and "pathname" */
bool
WriteTestUnityPackage( const CORE::CString& path )
{
    VFS::CVFS& vfs = VFS::CVfsGlobal::Instance()->GetVfs();
    CORE::CFileAccess output( path, "wb" );
    VFS::CVFS::TArchiveWriterPtr writer = vfs.CreateArchiveWriter( "tgz" );
    if ( writer.IsNULL() || !writer->Open( output ) )
        return false;
    bool ok = AddEntry( *writer, "0123456789abcdef0123456789abcdef/asset", "inner file!\n" );
    ok = ok && AddEntry( *writer, "0123456789abcdef0123456789abcdef/pathname", "Assets/Models/b.txt\n" );
    return writer->Close() && ok;
}

/** The test folder: a model, pictures and a text file, and a folder with the name of a folder of the root of the native file system */
bool
WriteTestFolder( const CORE::CString& dir )
{
    return WriteTestFile( dir + "/model.gltf", BuildTestGltf() ) && WriteTestPng( dir + "/checker.png", 8, 8 ) &&
           WriteTestPng( dir + "/pic.png", 8, 4 ) && WriteTestFile( dir + "/readme.txt", "not an asset" );
}

bool
Has( const CORE::CString::StringVector& names, const CORE::CString& name )
{
    for ( size_t i=0; i<names.size(); ++i )
        if ( names[ i ] == name )
            return true;
    return false;
}

Int32
IndexOf( const CORE::CString::StringVector& names, const CORE::CString& name )
{
    for ( size_t i=0; i<names.size(); ++i )
        if ( names[ i ] == name )
            return (Int32) i;
    return -1;
}

/** Counts the archives the VFS mounts, from whatever thread, while it lives */
class CMountCounter : public CORE::CObserver
{
    public:

    CMountCounter( void )
        : CORE::CObserver()
        , m_mounts( 0 )
        , m_mountsOnMaker( 0 )
        , m_maker( MT::GetCurrentThreadID() )
    {
        TEventCallback callback( this, &CMountCounter::OnMounted );
        SubscribeTo( &VFS::CVfsGlobal::Instance()->GetVfs(), VFS::CVFS::ArchiveMountedEvent, callback );
    }

    virtual ~CMountCounter() GUCEF_VIRTUAL_OVERRIDE
    {
        SignalUpcomingObserverDestruction();
    }

    UInt32 GetCount( void ) const { return m_mounts.Load(); }

    /** The mounts that were made on the thread that made the counter: the one of the interface */
    UInt32 GetCountOnMakingThread( void ) const { return m_mountsOnMaker.Load(); }

    private:

    typedef CORE::CTEventHandlerFunctor< CMountCounter > TEventCallback;

    void OnMounted( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData )
    {
        m_mounts.FetchAdd( 1 );
        if ( m_maker == MT::GetCurrentThreadID() )
            m_mountsOnMaker.FetchAdd( 1 );
    }

    MT::CTAtomic< UInt32 > m_mounts;
    MT::CTAtomic< UInt32 > m_mountsOnMaker;
    TThreadId m_maker;
};

/** The workbench in a window of the tests with nothing mounted (unless asked), as it is at the start */
class COpenFixture
{
    public:

    GUI::TGuiContextPtr contextPtr;
    GUI::CGUIContext* context;
    CAssetMounter mounter;
    CAssetCapture* capture;
    CWorkbenchShell* shell;
    CORE::CString dir;
    bool ready;

    COpenFixture( const CORE::CString& name, bool mountFirst )
        : contextPtr()
        , context( GUCEF_NULL )
        , mounter()
        , capture( GUCEF_NULL )
        , shell( GUCEF_NULL )
        , dir()
        , ready( false )
    {
        if ( GetMainTestWindow().IsNULL() )
            return;
        dir = MakeCleanTestDir( name );
        if ( !WriteTestFolder( dir + "/Town Pack" ) )
            return;
        if ( mountFirst && !mounter.Mount( CAssetMounter::LocalStoreRoot + "/avfirst", dir + "/Town Pack" ) )
            return;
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

    ~COpenFixture()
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
            shell->Update( 5 );
            RenderTestWindowFrame( &pixels );
        }
        return pixels;
    }

    UInt32 CountReports( const CORE::CString& message ) const
    {
        UInt32 count = 0;
        for ( UInt32 i=0; i<shell->GetReport()->GetEntryCount(); ++i )
            if ( shell->GetReport()->GetEntry( i ).message == message )
                ++count;
        return count;
    }
};

}

/*-------------------------------------------------------------------------*/

static void
TestOpenMounting( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Open: a folder, a zip and a Unity package are mounted at the unique name of their own, what is mounted already is used again, and files are found in their folder" )
    try
    {
        const CORE::CString dir = MakeCleanTestDir( "open_mounting" );
        ASSERT_TRUE( WriteTestFolder( dir + "/Town Pack" ) && WriteTestFolder( dir + "/other/Town Pack" ) );
        ASSERT_TRUE( WriteTestFolder( dir + "/tmp" ) );
        ASSERT_TRUE( WriteTestZip( dir + "/Shops.zip", dir + "/Town Pack" ) && WriteTestUnityPackage( dir + "/Props.unitypackage" ) );
        VFS::CVFS& vfs = VFS::CVfsGlobal::Instance()->GetVfs();

        CAssetMounter mounter;
        CAssetOpener opener( mounter );
        CAssetOpener::SOpenResult result;

        // a folder: below the mount root of the disk, at the path of the disk
        const CORE::CString townMount = CAssetMounter().MakeMountPointName( dir + "/Town Pack" );
        const CORE::CString otherTownMount = CAssetMounter().MakeMountPointName( dir + "/other/Town Pack" );
        ASSERT_TRUE( townMount != otherTownMount && townMount.StartsWith( CAssetMounter::LocalDiskMountRoot + "/" ) && townMount.EndsWith( "/Town Pack" ) );
        ASSERT_TRUE( CAssetOpener::OPENKIND_FOLDER == CAssetOpener::Classify( dir + "/Town Pack" ) );
        ASSERT_TRUE( opener.Open( dir + "/Town Pack", result ) && CAssetOpener::OPENKIND_FOLDER == result.kind );
        ASSERT_TRUE( townMount == result.mountPoint && townMount == result.vfsFolder && result.vfsAsset.IsNULLOrEmpty() );
        ASSERT_TRUE( vfs.FileExists( townMount + "/model.gltf" ) && 1 == mounter.GetMountCount() );

        // the same folder again is the same mount, another folder of the same name is a mount of its own
        ASSERT_TRUE( opener.Open( dir + "/Town Pack/", result ) && townMount == result.mountPoint && 1 == mounter.GetMountCount() );
        ASSERT_TRUE( opener.Open( dir + "/other/Town Pack", result ) && otherTownMount == result.mountPoint && 2 == mounter.GetMountCount() );
        ASSERT_TRUE( vfs.FileExists( otherTownMount + "/checker.png" ) );

        // an archive is mounted below the name of its file, which becomes the directory that holds its content
        const CORE::CString shopsMount = CAssetMounter().MakeMountPointName( dir + "/Shops.zip" );
        ASSERT_TRUE( shopsMount.EndsWith( "/Shops.zip" ) );
        ASSERT_TRUE( CAssetOpener::OPENKIND_ARCHIVE == CAssetOpener::Classify( dir + "/Shops.zip" ) );
        ASSERT_TRUE( opener.Open( dir + "/Shops.zip", result ) && CAssetOpener::OPENKIND_ARCHIVE == result.kind && shopsMount == result.mountPoint && shopsMount == result.vfsFolder );
        ASSERT_TRUE( vfs.FileExists( shopsMount + "/Models/model.gltf" ) && vfs.FileExists( shopsMount + "/readme.txt" ) );
        ASSERT_TRUE( "zip" == mounter.GetMount( mounter.FindMountBySource( dir + "/Shops.zip" ) ).archiveType );
        const CORE::CString propsMount = CAssetMounter().MakeMountPointName( dir + "/Props.unitypackage" );
        ASSERT_TRUE( opener.Open( dir + "/Props.unitypackage", result ) && propsMount == result.mountPoint );
        ASSERT_TRUE( vfs.FileExists( propsMount + "/Assets/Models/b.txt" ) && "unitypackage" == mounter.GetMount( mounter.FindMountBySource( dir + "/Props.unitypackage" ) ).archiveType );
        const UInt32 mountsBefore = mounter.GetMountCount();
        ASSERT_TRUE( opener.Open( dir + "/Props.unitypackage", result ) && propsMount == result.mountPoint && mountsBefore == mounter.GetMountCount() );

        // a file below a folder that is mounted is found in it, without a second mount
        ASSERT_TRUE( CAssetOpener::OPENKIND_FILE == CAssetOpener::Classify( dir + "/Town Pack/model.gltf" ) );
        ASSERT_TRUE( opener.Open( dir + "/Town Pack/model.gltf", result ) && CAssetOpener::OPENKIND_FILE == result.kind );
        ASSERT_TRUE( townMount == result.mountPoint && townMount + "/model.gltf" == result.vfsAsset && townMount == result.vfsFolder && mountsBefore == mounter.GetMountCount() );
        CORE::CString relative;
        ASSERT_TRUE( mounter.FindMountOfDiskPath( dir + "/Town Pack/deeper/x.fbx", relative ) >= 0 && "deeper/x.fbx" == relative );
        ASSERT_TRUE( mounter.FindMountOfDiskPath( dir + "/Town Packs/x.fbx", relative ) < 0 );

        // a file in a folder that is not mounted: its folder is mounted, and its place in it is told
        ASSERT_TRUE( CORE::CreateDirs( dir + "/loose/Sub Folder" ) && WriteTestPng( dir + "/loose/Sub Folder/pic.png", 4, 4 ) );
        const CORE::CString subMount = CAssetMounter().MakeMountPointName( dir + "/loose/Sub Folder" );
        ASSERT_TRUE( opener.Open( dir + "/loose/Sub Folder/pic.png", result ) && CAssetOpener::OPENKIND_FILE == result.kind );
        ASSERT_TRUE( subMount == result.mountPoint && subMount + "/pic.png" == result.vfsAsset && subMount == result.vfsFolder && vfs.FileExists( subMount + "/pic.png" ) );
        // a file in a folder below a mount: the folder that holds it is the one to show
        ASSERT_TRUE( CORE::CreateDirs( dir + "/Town Pack/textures" ) && WriteTestPng( dir + "/Town Pack/textures/deep.png", 4, 4 ) );
        ASSERT_TRUE( opener.Open( dir + "/Town Pack/textures/deep.png", result ) && townMount + "/textures/deep.png" == result.vfsAsset && townMount + "/textures" == result.vfsFolder );

        // what cannot be opened says why and mounts nothing
        const UInt32 mounts = mounter.GetMountCount();
        ASSERT_FALSE( opener.Open( dir + "/Town Pack/readme.txt", result ) );
        ASSERT_TRUE( CAssetOpener::OPENKIND_NONE == result.kind && result.problem.HasSubstr( "not an archive, pack or asset" ) >= 0 );
        ASSERT_FALSE( opener.Open( dir + "/does/not/exist", result ) );
        ASSERT_TRUE( result.problem.HasSubstr( "is not there" ) >= 0 );
        ASSERT_FALSE( opener.Open( CORE::CString::Empty, result ) );
        ASSERT_TRUE( mounts == mounter.GetMountCount() );

        // the unique name does not depend on the spelling of the path
        ASSERT_TRUE( CAssetMounter::NormalizeDiskPath( "a\\b\\c\\" ) == "a/b/c" && "/" == CAssetMounter::NormalizeDiskPath( "/" ) );
        ASSERT_TRUE( CAssetMounter::LocalDiskMountRoot + "/mount" == CAssetMounter().MakeMountPointName( "/" ) );
        mounter.UnmountAll();
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

static void
TestOpenPatterns( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Open: the dialogs offer the archives, the models and the pictures the workbench can open" )
    try
    {
        CORE::CString::StringVector archives, models, textures, supported;
        CAssetOpener::GetArchivePatterns( archives );
        CAssetOpener::GetModelPatterns( models );
        CAssetOpener::GetTexturePatterns( textures );
        CAssetOpener::GetSupportedPatterns( supported );
        const char* const wantedArchives[] = { "*.zip", "*.7z", "*.rar", "*.tar", "*.tar.gz", "*.unitypackage" };
        for ( size_t i=0; i<sizeof( wantedArchives ) / sizeof( wantedArchives[ 0 ] ); ++i )
            ASSERT_TRUE( Has( archives, wantedArchives[ i ] ) && Has( supported, wantedArchives[ i ] ) );
        const char* const wantedModels[] = { "*.fbx", "*.obj", "*.gltf", "*.glb", "*.stl", "*.3mf", "*.dae", "*.mesh", "*.scene" };
        for ( size_t i=0; i<sizeof( wantedModels ) / sizeof( wantedModels[ 0 ] ); ++i )
            ASSERT_TRUE( Has( models, wantedModels[ i ] ) && Has( supported, wantedModels[ i ] ) && !Has( textures, wantedModels[ i ] ) );
        const char* const wantedTextures[] = { "*.png", "*.jpg", "*.tga", "*.dds", "*.ktx", "*.exr" };
        for ( size_t i=0; i<sizeof( wantedTextures ) / sizeof( wantedTextures[ 0 ] ); ++i )
            ASSERT_TRUE( Has( textures, wantedTextures[ i ] ) && Has( supported, wantedTextures[ i ] ) && !Has( models, wantedTextures[ i ] ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

static void
TestOpenCommandLineAndSettings( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Open: bare paths of the command line are places to open next to the options that were there; the recent places are kept in the settings, at most 12, each once, and those that are gone are left out" )
    try
    {
        // bare paths and the options together: --mount keeps its meaning
        char program[] = "AssetWorkbench";
        char folder[] = "/tmp/Town";
        char zip[] = "Shops.zip";
        char mountOption[] = "--mount";
        char mountSpec[] = "town=/tmp/Town";
        char openOption[] = "--open";
        char openPath[] = "town/House.fbx";
        char screenshot[] = "--screenshot";
        char screenshotFile[] = "shot.png";
        char model[] = "/tmp/Town/House.fbx";
        char* argv[] = { program, folder, mountOption, mountSpec, zip, openOption, openPath, screenshot, screenshotFile, model };
        {
            CWorkbenchApp app( (int) ( sizeof( argv ) / sizeof( argv[ 0 ] ) ), argv );
            ASSERT_TRUE( app.ParseCommandLine() );
            ASSERT_TRUE( 3 == app.GetOpenLocations().size() && "/tmp/Town" == app.GetOpenLocations()[ 0 ] && "Shops.zip" == app.GetOpenLocations()[ 1 ] && "/tmp/Town/House.fbx" == app.GetOpenLocations()[ 2 ] );
            ASSERT_TRUE( 1 == app.GetMountSpecs().size() && "town=/tmp/Town" == app.GetMountSpecs()[ 0 ] );
            ASSERT_TRUE( "town/House.fbx" == app.GetOpenPath() && "shot.png" == app.GetScreenshotFile() && !app.IsCapturing() );
        }
        {
            char* none[] = { program };
            CWorkbenchApp app( 1, none );
            ASSERT_TRUE( app.ParseCommandLine() && app.GetOpenLocations().empty() );
        }
        {
            char bad[] = "--no-such-option";
            char* wrong[] = { program, bad };
            CWorkbenchApp app( 2, wrong );
            ASSERT_FALSE( app.ParseCommandLine() );
        }
        {
            // the options of a capture are not bare paths
            char capture[] = "--capture";
            char outFolder[] = "out";
            char asset[] = "town/House.fbx";
            char* capturing[] = { program, mountOption, mountSpec, capture, outFolder, asset };
            CWorkbenchApp app( 6, capturing );
            ASSERT_TRUE( app.ParseCommandLine() && app.IsCapturing() && 1 == app.GetCaptureAssets().size() && app.GetOpenLocations().empty() );
        }

        // the settings: places that exist stay in the order they were kept in, each once, those that are gone are dropped
        // the recent places are kept with '/' as separator, on every platform
        const CORE::CString dir = MakeCleanTestDir( "open_settings" ).ReplaceChar( '\\', '/' );
        ASSERT_TRUE( WriteTestFolder( dir + "/one" ) && WriteTestFolder( dir + "/two" ) && WriteTestFile( dir + "/three.zip", "x" ) );
        CORE::CString::StringVector stored;
        stored.push_back( dir + "/two" );
        stored.push_back( dir + "/gone" );
        stored.push_back( dir + "/one" );
        stored.push_back( dir + "/two/" );
        stored.push_back( dir + "/three.zip" );
        CORE::CDataNode config;
        CORE::CDataNode* section = config.Structure( "AssetWorkbench", '/' );
        ASSERT_TRUE( section->SetValuesOfChildByName( "RecentLocations", stored ) );
        char* plain[] = { program };
        CWorkbenchApp app( 1, plain );
        ASSERT_TRUE( app.LoadConfig( config ) );
        GUI::CRecentLocations& recent = app.GetRecentLocations();
        ASSERT_TRUE( 3 == recent.GetCount() && dir + "/two" == recent.Get( 0 ) && dir + "/one" == recent.Get( 1 ) && dir + "/three.zip" == recent.Get( 2 ) );
        ASSERT_TRUE( 12 == recent.GetMaxCount() );

        // the newest first, at most 12; kept again in the settings
        for ( UInt32 i=0; i<14; ++i )
        {
            const CORE::CString place = dir + "/many" + CORE::UInt32ToString( i );
            ASSERT_TRUE( CORE::CreateDirs( place ) && recent.Add( place ) );
        }
        ASSERT_TRUE( 12 == recent.GetCount() && dir + "/many13" == recent.Get( 0 ) && dir + "/many2" == recent.Get( 11 ) );
        CORE::CDataNode saved;
        ASSERT_TRUE( app.SaveConfig( saved ) );
        CORE::CString::StringVector keptInSettings;
        const CORE::CDataNode* savedSection = saved.FindChild( "AssetWorkbench" );
        ASSERT_TRUE( GUCEF_NULL != savedSection && savedSection->GetValuesOfChildByName( "RecentLocations", keptInSettings ) );
        ASSERT_TRUE( 12 == keptInSettings.size() && dir + "/many13" == keptInSettings[ 0 ] );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

static void
TestOpenStartAndEmptyState( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Open: at the start the content browser has the roots Local files and VFS, shows the files of the computer when nothing is mounted, the strip has the three ways to open, and the 3D view says how to open something" )
    try
    {
        if ( GetMainTestWindow().IsNULL() )
            GUCEF_TESTFW_SKIP( GetNoWindowReason().C_String() );
        {
            COpenFixture fixture( "open_start", false );
            ASSERT_TRUE( fixture.ready );
            CWorkbenchShell& shell = *fixture.shell;
            fixture.Frames( 3 );

            // the roots, in order, and where the workbench starts
            GUI::CContentBrowserForm* browser = shell.GetBrowser();
            ASSERT_TRUE( 4 == browser->GetRootCount() && "Local files" == browser->GetRootName( 0 ) && "Local VFS" == browser->GetRootName( 1 ) && "Remote VFS" == browser->GetRootName( 2 ) && "Resources" == browser->GetRootName( 3 ) );
            ASSERT_TRUE( CWorkbenchShell::LocalFilesRootName == browser->GetCurrentRootName() && !browser->GetCurrentDirectory().IsNULLOrEmpty() );
            CORE::CString home;
            if ( CORE::TryResolveSpecialDir( CORE::SPECIALDIR_HOME_DIR, home ) )
                ASSERT_TRUE( CAssetMounter::NormalizeDiskPath( home ) == CAssetMounter::NormalizeDiskPath( browser->GetCurrentDirectory() ) );
            ASSERT_TRUE( browser->NavigateTo( "Local files", "/" ) && browser->NavigateTo( "Local files", home ) );

            // the strip: three buttons in their order, and the recent list with its first row only
            GUI::COpenActionStripForm* strip = shell.GetOpenStrip();
            ASSERT_TRUE( GUCEF_NULL != strip && 3 == strip->GetActions().size() );
            ASSERT_TRUE( "folder" == strip->GetActions()[ 0 ].id && "Open folder..." == strip->GetActions()[ 0 ].label );
            ASSERT_TRUE( "archive" == strip->GetActions()[ 1 ].id && "Open archive or pack..." == strip->GetActions()[ 1 ].label );
            ASSERT_TRUE( "file" == strip->GetActions()[ 2 ].id && "Open file..." == strip->GetActions()[ 2 ].label );
            ASSERT_TRUE( 1 == strip->GetRecentRowCount() && shell.GetRecentLocations() == strip->GetRecentLocations() );
            ASSERT_TRUE( shell.GetBrowser()->GetRootWidget()->IsEffectivelyVisible() );

            // the empty state: said in the view and once in the report, until something is open
            ASSERT_TRUE( shell.IsEmptyStateShown() && CWorkbenchShell::GetEmptyStateText().HasSubstr( "Open a folder, archive or pack to start" ) >= 0 );
            ASSERT_TRUE( CWorkbenchShell::GetEmptyStateText().HasSubstr( "Ctrl+O" ) >= 0 && CWorkbenchShell::GetEmptyStateText().HasSubstr( "start the workbench with a path" ) >= 0 );
            ASSERT_TRUE( 1 == fixture.CountReports( "Nothing is open" ) );
            DumpPicture( fixture.Frames( 3 ), "open_start_" + CORE::CString( GetTestRenderer() ) );
            ASSERT_TRUE( shell.IsEmptyStateShown() && 1 == fixture.CountReports( "Nothing is open" ) );
        }
        {
            // something was mounted before the start (--mount): the mounts are shown and no instruction is needed
            COpenFixture fixture( "open_start_mounted", true );
            ASSERT_TRUE( fixture.ready );
            ASSERT_TRUE( "Local VFS" == fixture.shell->GetBrowser()->GetCurrentRootName() && !fixture.shell->IsEmptyStateShown() && 0 == fixture.CountReports( "Nothing is open" ) );
        }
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

static void
TestOpenLocations( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Open: a package or archive that is a file of the VFS is opened as a folder in place (no mount of its own), by the command line, the interface and the VFS dialog and by a double click on its row, and is not looked at as an asset" )
    try
    {
        CTestSourceModels sourceModels;
        ASSERT_TRUE( sourceModels.IsUsable() );
        if ( GetMainTestWindow().IsNULL() )
            GUCEF_TESTFW_SKIP( GetNoWindowReason().C_String() );
        COpenFixture fixture( "open_package_file", false );
        ASSERT_TRUE( fixture.ready );
        CWorkbenchShell& shell = *fixture.shell;
        // the browser stays on the folders when the index of the pack is ready
        shell.SetOpenPacksInResourceView( false );
        GUI::CContentBrowserForm* browser = shell.GetBrowser();
        const CORE::CString dir = fixture.dir;
        ASSERT_TRUE( WriteTestZip( dir + "/files/Shops.zip", dir + "/Town Pack" ) && WriteTestUnityPackage( dir + "/files/Props.unitypackage" ) );
        ASSERT_TRUE( CWorkbenchShell::IsPackageFile( "files/Shops.zip" ) && CWorkbenchShell::IsPackageFile( "/files/Props.unitypackage" ) && !CWorkbenchShell::IsPackageFile( "files/model.gltf" ) );
        VFS::CVFS& vfs = VFS::CVfsGlobal::Instance()->GetVfs();

        // the folder with the files is mounted; the package in it is a file of the VFS (the way --open names it): the VFS opens it as the folder next to it
        const CORE::CString filesMount = CAssetMounter().MakeMountPointName( dir + "/files" );
        const CORE::CString propsMount = filesMount + "/Props.unitypackage";
        const CORE::CString shopsMount = filesMount + "/Shops.zip";
        ASSERT_TRUE( shell.OpenLocation( dir + "/files" ) );
        ASSERT_TRUE( 1 == fixture.mounter.GetMountCount() && filesMount == fixture.mounter.GetMount( 0 ).mountPoint );
        ASSERT_TRUE( shell.OpenAsset( "/" + propsMount ) );
        for ( UInt32 i=0; i<400 && !( CAssetMounter::NormalizePath( browser->GetCurrentDirectory() ) == propsMount ); ++i )
            fixture.Frames( 1 );
        ASSERT_TRUE( 1 == fixture.mounter.GetMountCount() );
        ASSERT_TRUE( "Local VFS" == browser->GetCurrentRootName() && CAssetMounter::NormalizePath( browser->GetCurrentDirectory() ) == propsMount && Has( browser->GetListedNames(), "Assets/" ) );
        CORE::TSubArchiveState state = CORE::SUBARCHIVESTATE_UNKNOWN;
        ASSERT_TRUE( vfs.GetSubArchiveState( propsMount, state ).IsSuccess() && CORE::SUBARCHIVESTATE_OPEN == state );
        ASSERT_FALSE( shell.IsEmptyStateShown() );

        // the call of the interface (selection and double click) and the choice in the VFS dialog: the open pack is entered again, nothing is mounted
        ASSERT_TRUE( browser->NavigateTo( "Local files", "/" ) );
        ASSERT_TRUE( shell.OpenAssetInteractive( propsMount ) );
        ASSERT_TRUE( 1 == fixture.mounter.GetMountCount() && CAssetMounter::NormalizePath( browser->GetCurrentDirectory() ) == propsMount );
        ASSERT_TRUE( browser->NavigateTo( "Local files", "/" ) );
        ASSERT_TRUE( shell.OpenVfsSelection( propsMount ) );
        ASSERT_TRUE( 1 == fixture.mounter.GetMountCount() && CAssetMounter::NormalizePath( browser->GetCurrentDirectory() ) == propsMount );

        // the double click on the row of a zip of the folder: it says that it is a pack, opens in place and is entered
        ASSERT_TRUE( browser->NavigateTo( "Local VFS", "/" + filesMount ) );
        Int32 index = -1;
        for ( UInt32 i=0; i<400 && index < 0; ++i )
        {
            fixture.Frames( 1 );
            for ( UInt32 r=0; r<browser->GetListedCount(); ++r )
                if ( "Shops.zip" == browser->GetListedItem( r ).name && 0 != ( browser->GetListedItem( r ).flags & GUI::CIContentItemDecorator::ITEMFLAG_BROWSABLE ) )
                    index = (Int32) r;
        }
        ASSERT_TRUE( index >= 0 && "ZIP pack" == browser->GetListedItem( (UInt32) index ).typeName );
        // the presentation of the folder may have looked into the zip by now, which opens it
        ASSERT_TRUE( index >= 0 && ( ( browser->GetListedItem( (UInt32) index ).badgeText.IsNULLOrEmpty() && "Pack: double-click to open and browse" == browser->GetListedItem( (UInt32) index ).statusText ) ||
                                     ( "open" == browser->GetListedItem( (UInt32) index ).badgeText && "Open" == browser->GetListedItem( (UInt32) index ).statusText ) ) );
        ASSERT_FALSE( Has( browser->GetListedNames(), "Shops.zip/" ) );
        ASSERT_TRUE( browser->ActivateItem( (UInt32) index ) );
        for ( UInt32 i=0; i<400 && !( CAssetMounter::NormalizePath( browser->GetCurrentDirectory() ) == shopsMount ); ++i )
            fixture.Frames( 1 );
        ASSERT_TRUE( 1 == fixture.mounter.GetMountCount() && CAssetMounter::NormalizePath( browser->GetCurrentDirectory() ) == shopsMount );
        ASSERT_TRUE( Has( browser->GetListedNames(), "Models/" ) && Has( browser->GetListedNames(), "readme.txt" ) );
        ASSERT_TRUE( vfs.GetSubArchiveState( shopsMount, state ).IsSuccess() && CORE::SUBARCHIVESTATE_OPEN == state );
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

    GUCEF_TESTFW_TESTCASE( "Open: browsing a folder with 40 packs opens none of them: the location of a store as a whole and the folder in it, in both views, a pack row selected, a picture asked for what exists below one" )
    try
    {
        CTestSourceModels sourceModels;
        ASSERT_TRUE( sourceModels.IsUsable() );
        if ( GetMainTestWindow().IsNULL() )
            GUCEF_TESTFW_SKIP( GetNoWindowReason().C_String() );
        COpenFixture fixture( "open_browse40", false );
        ASSERT_TRUE( fixture.ready );
        CWorkbenchShell& shell = *fixture.shell;
        GUI::CContentBrowserForm* browser = shell.GetBrowser();
        VFS::CVFS& vfs = VFS::CVfsGlobal::Instance()->GetVfs();
        const CORE::CString dir = fixture.dir + "/location";
        ASSERT_TRUE( WriteTestZip( fixture.dir + "/model.zip", fixture.dir + "/Town Pack" ) );
        CORE::CDynamicBuffer zip;
        ASSERT_TRUE( zip.LoadContentFromFile( fixture.dir + "/model.zip" ) );
        CORE::CreateDirs( dir + "/original/site/many" );
        bool written = true;
        for ( UInt32 z=0; z<40; ++z )
            written = zip.WriteContentToFile( dir + "/original/site/many/pack" + CORE::UInt32ToString( z ) + ".zip", 0, true ) && written;
        ASSERT_TRUE( written );
        const CORE::CString location = CAssetMounter::LocalStoreRoot + "/avbrowse40";
        ASSERT_TRUE( vfs.MountArchive( "avbrowse40", dir, VFS::CVFS::FileSystemArchiveTypeName, location, false, false, dir ) );
        ASSERT_TRUE( fixture.mounter.AdoptStoreLocation( location ) );
        vfs.GetSubArchiveHost().UnmountAll();
        {
            CMountCounter mounts;
            const CORE::CString folders[] = { location, location + "/original/site/many" };
            for ( UInt32 f=0; f<2; ++f )
            {
                ASSERT_TRUE( browser->NavigateTo( "Local VFS", "/" + folders[ f ] ) );
                for ( UInt32 mode=0; mode<2; ++mode )
                {
                    browser->SetViewMode( 0 == mode ? GUI::CContentBrowserForm::VIEWMODE_THUMBNAILS : GUI::CContentBrowserForm::VIEWMODE_DETAILS );
                    for ( UInt32 i=0; i<60; ++i )
                    {
                        fixture.Frames( 1 );
                        MT::PrecisionDelay( 2 );
                    }
                }
            }
            ASSERT_TRUE( 40 == browser->GetListedCount() );
            ASSERT_TRUE( browser->SelectNames( CORE::CString::StringVector( 1, "pack7.zip" ) ) );
            ASSERT_TRUE( 0 != ( browser->GetListedItem( 0 ).flags & GUI::CIContentItemDecorator::ITEMFLAG_BROWSABLE ) );
            for ( UInt32 i=0; i<400 && ( shell.IsOpening() || shell.IsIndexing() || shell.IsReadingFolderSummary() ); ++i )
            {
                fixture.Frames( 1 );
                MT::PrecisionDelay( 2 );
            }
            ASSERT_TRUE( 0 == mounts.GetCount() );
            // a resource of the resource view asks for the picture there is: a member of a pack that is not open
            ASSERT_TRUE( GUCEF_NULL != shell.GetThumbnailProvider() );
            if ( GUCEF_NULL != shell.GetThumbnailProvider() )
                shell.GetThumbnailProvider()->RequestExistingThumbnail( "/" + location + "/original/site/many/pack3.zip/Models/model.gltf", 64 );
            for ( UInt32 i=0; i<200 && ( shell.IsOpening() || shell.IsIndexing() || shell.IsReadingFolderSummary() || ( GUCEF_NULL != shell.GetThumbnailProvider() && shell.GetThumbnailProvider()->GetQueuedCount() > 0 ) ); ++i )
            {
                fixture.Frames( 1 );
                MT::PrecisionDelay( 2 );
            }
            fixture.Frames( 10 );
            ASSERT_TRUE( 0 == vfs.GetSubArchiveHost().GetOpenCount() );
            ASSERT_TRUE( 0 == mounts.GetCount() );
        }
        fixture.mounter.Forget( location );
        vfs.GetSubArchiveHost().UnmountAll();
        vfs.UnmountArchiveByName( "avbrowse40" );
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

    GUCEF_TESTFW_TESTCASE( "Open: the summary of a folder with zips and the presentation of a pack that holds one list what is inside the zips on a thread of a pool, nothing is opened on the thread of the interface" )
    try
    {
        if ( GetMainTestWindow().IsNULL() )
            GUCEF_TESTFW_SKIP( GetNoWindowReason().C_String() );
        COpenFixture fixture( "open_summary_zips", false );
        ASSERT_TRUE( fixture.ready );
        CWorkbenchShell& shell = *fixture.shell;
        const CORE::CString dir = fixture.dir + "/shelf";
        CORE::CreateDirs( dir + "/zipped" );
        ASSERT_TRUE( WriteTestZip( dir + "/zipped/Shops.zip", fixture.dir + "/Town Pack" ) );
        ASSERT_TRUE( fixture.mounter.Mount( "avshelf", dir ) );
        VFS::CVfsGlobal::Instance()->GetVfs().GetSubArchiveHost().UnmountAll();
        {
            CMountCounter mounts;
            ASSERT_TRUE( shell.ShowFolderSummary( "avshelf/zipped" ) );
            ASSERT_TRUE( shell.IsReadingFolderSummary() && 0 == mounts.GetCountOnMakingThread() );
            for ( UInt32 i=0; i<2000 && shell.IsReadingFolderSummary(); ++i )
            {
                fixture.Frames( 1 );
                MT::PrecisionDelay( 2 );
            }
            ASSERT_TRUE( !shell.IsReadingFolderSummary() );
            ASSERT_TRUE( shell.GetPackSummary().GetListing().HasFile( "Shops.zip/Models/model.gltf" ) );
            ASSERT_TRUE( mounts.GetCount() > 0 && 0 == mounts.GetCountOnMakingThread() );
        }
        // a folder without archive files is read at once
        ASSERT_TRUE( WriteTestFile( dir + "/plain/model.gltf", BuildTestGltf() ) );
        ASSERT_TRUE( shell.ShowFolderSummary( "avshelf/plain" ) );
        ASSERT_TRUE( !shell.IsReadingFolderSummary() && shell.GetPackSummary().GetListing().HasFile( "model.gltf" ) );
        fixture.mounter.UnmountAll();
        VFS::CVfsGlobal::Instance()->GetVfs().GetSubArchiveHost().UnmountAll();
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

    GUCEF_TESTFW_TESTCASE( "Open: a folder, a zip, a Unity package and a model or picture open as the dialogs open them: mounted once, shown in the VFS root, remembered, and the empty state is gone" )
    try
    {
        CTestSourceModels sourceModels;
        ASSERT_TRUE( sourceModels.IsUsable() );
        if ( GetMainTestWindow().IsNULL() )
            GUCEF_TESTFW_SKIP( GetNoWindowReason().C_String() );
        COpenFixture fixture( "open_locations", false );
        ASSERT_TRUE( fixture.ready );
        CWorkbenchShell& shell = *fixture.shell;
        GUI::CContentBrowserForm* browser = shell.GetBrowser();
        const CORE::CString dir = fixture.dir;
        ASSERT_TRUE( WriteTestZip( dir + "/Shops.zip", dir + "/Town Pack" ) && WriteTestUnityPackage( dir + "/Props.unitypackage" ) );
        fixture.Frames( 2 );
        ASSERT_TRUE( shell.IsEmptyStateShown() );

        // a folder: mounted at its path, the browser is in it, the places is remembered, the instruction is gone
        const CORE::CString townMount = CAssetMounter().MakeMountPointName( dir + "/Town Pack" );
        const CORE::CString shopsMount = CAssetMounter().MakeMountPointName( dir + "/Shops.zip" );
        ASSERT_TRUE( shell.OpenLocation( dir + "/Town Pack" ) );
        ASSERT_TRUE( 1 == fixture.mounter.GetMountCount() && townMount == fixture.mounter.GetMount( 0 ).mountPoint );
        ASSERT_TRUE( "Local VFS" == browser->GetCurrentRootName() && "/" + townMount == browser->GetCurrentDirectory() && browser->GetRootWidget()->IsEffectivelyVisible() );
        const CORE::CString::StringVector listed = browser->GetListedNames();
        ASSERT_TRUE( Has( listed, "model.gltf" ) && Has( listed, "checker.png" ) && Has( listed, "pic.png" ) );
        ASSERT_TRUE( 1 == shell.GetRecentLocations()->GetCount() && CAssetMounter::NormalizeDiskPath( dir + "/Town Pack" ) == shell.GetRecentLocations()->Get( 0 ) );
        ASSERT_TRUE( !shell.IsEmptyStateShown() && 2 == shell.GetOpenStrip()->GetRecentRowCount() );
        ASSERT_TRUE( ASSETKIND_OTHER == shell.GetShownKind() );
        DumpPicture( fixture.Frames( 3 ), "open_folder_" + CORE::CString( GetTestRenderer() ) );

        // the same again: one mount, still one recent place
        ASSERT_TRUE( browser->NavigateTo( "Local files", "/" ) );
        ASSERT_TRUE( shell.OpenLocation( dir + "/Town Pack" ) );
        ASSERT_TRUE( 1 == fixture.mounter.GetMountCount() && 1 == shell.GetRecentLocations()->GetCount() && "Local VFS" == browser->GetCurrentRootName() );

        // a zip and a Unity package are folders of the VFS root as well
        ASSERT_TRUE( shell.OpenLocation( dir + "/Shops.zip" ) );
        ASSERT_TRUE( 2 == fixture.mounter.GetMountCount() && shopsMount == fixture.mounter.GetMount( 1 ).mountPoint && "zip" == fixture.mounter.GetMount( 1 ).archiveType );
        ASSERT_TRUE( "Local VFS" == browser->GetCurrentRootName() && "/" + shopsMount == browser->GetCurrentDirectory() );
        ASSERT_TRUE( Has( browser->GetListedNames(), "Models/" ) && Has( browser->GetListedNames(), "readme.txt" ) );
        ASSERT_TRUE( shell.OpenLocation( dir + "/Props.unitypackage" ) );
        ASSERT_TRUE( 3 == fixture.mounter.GetMountCount() && "unitypackage" == fixture.mounter.GetMount( 2 ).archiveType && "/" + fixture.mounter.GetMount( 2 ).mountPoint == browser->GetCurrentDirectory() );
        ASSERT_TRUE( Has( browser->GetListedNames(), "Assets/" ) );
        ASSERT_TRUE( 3 == shell.GetRecentLocations()->GetCount() && CAssetMounter::NormalizeDiskPath( dir + "/Props.unitypackage" ) == shell.GetRecentLocations()->Get( 0 ) );

        // a model opens in the 3D view, from the mount of its folder; a picture in the texture view
        ASSERT_TRUE( shell.OpenLocation( dir + "/Town Pack/model.gltf" ) );
        ASSERT_TRUE( ASSETKIND_MODEL == shell.GetShownKind() && townMount + "/model.gltf" == shell.GetShownPath() && shell.GetModelView().IsLoaded() );
        ASSERT_TRUE( 3 == fixture.mounter.GetMountCount() && "/" + townMount == browser->GetCurrentDirectory() && 0 == shell.GetCenterTab() );
        DumpPicture( fixture.Frames( 4 ), "open_model_" + CORE::CString( GetTestRenderer() ) );
        ASSERT_TRUE( shell.OpenLocation( dir + "/Town Pack/pic.png" ) );
        ASSERT_TRUE( ASSETKIND_IMAGE == shell.GetShownKind() && townMount + "/pic.png" == shell.GetShownPath() && 1 == shell.GetCenterTab() );
        ASSERT_TRUE( !shell.IsEmptyStateShown() );

        // a file in a folder that was not mounted: the folder of the file is
        ASSERT_TRUE( WriteTestFile( dir + "/loose/lone.gltf", BuildTestGltf() ) );
        const CORE::CString looseMount = CAssetMounter().MakeMountPointName( dir + "/loose" );
        ASSERT_TRUE( shell.OpenLocation( dir + "/loose/lone.gltf" ) );
        ASSERT_TRUE( 4 == fixture.mounter.GetMountCount() && looseMount == fixture.mounter.GetMount( 3 ).mountPoint && looseMount + "/lone.gltf" == shell.GetShownPath() && ASSETKIND_MODEL == shell.GetShownKind() );

        // what cannot be opened leaves things as they are and is not remembered; a place that is gone leaves the recent places
        const UInt32 remembered = shell.GetRecentLocations()->GetCount();
        ASSERT_FALSE( shell.OpenLocation( dir + "/Town Pack/readme.txt" ) );
        ASSERT_FALSE( shell.OpenLocation( dir + "/nowhere" ) );
        ASSERT_TRUE( remembered == shell.GetRecentLocations()->GetCount() && 4 == fixture.mounter.GetMountCount() );
        ASSERT_TRUE( shell.GetRecentLocations()->Add( dir + "/nowhere" ) && shell.GetRecentLocations()->Contains( dir + "/nowhere" ) );
        ASSERT_FALSE( shell.OpenLocation( dir + "/nowhere" ) );
        ASSERT_FALSE( shell.GetRecentLocations()->Contains( dir + "/nowhere" ) );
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

static void
TestOpenFromLocalFiles( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Open: in Local files a double click enters an archive, opens an asset where the browser is, and enters a folder; a single click mounts nothing; the recent list opens a place again" )
    try
    {
        CTestSourceModels sourceModels;
        ASSERT_TRUE( sourceModels.IsUsable() );
        if ( GetMainTestWindow().IsNULL() )
            GUCEF_TESTFW_SKIP( GetNoWindowReason().C_String() );
        COpenFixture fixture( "open_local", false );
        ASSERT_TRUE( fixture.ready );
        CWorkbenchShell& shell = *fixture.shell;
        GUI::CContentBrowserForm* browser = shell.GetBrowser();
        const CORE::CString dir = fixture.dir;
        ASSERT_TRUE( WriteTestZip( dir + "/Shops.zip", dir + "/Town Pack" ) );
        fixture.Frames( 2 );

        // the folder with the files, in Local files
        ASSERT_TRUE( browser->NavigateTo( "Local files", dir ) );
        CORE::CString::StringVector names = browser->GetListedNames();
        ASSERT_TRUE( Has( names, "Shops.zip" ) && Has( names, "Town Pack/" ) );

        // a click on the pack selects it and mounts nothing; a double click on the folder enters it, still in Local files
        ASSERT_TRUE( browser->SelectNames( CORE::CString::StringVector( 1, "Shops.zip" ) ) );
        const CORE::CString townMount = CAssetMounter().MakeMountPointName( dir + "/Town Pack" );
        const CORE::CString shopsMount = CAssetMounter().MakeMountPointName( dir + "/Shops.zip" );
        ASSERT_TRUE( 0 == fixture.mounter.GetMountCount() && "Local files" == browser->GetCurrentRootName() );
        ASSERT_TRUE( browser->ActivateItem( (UInt32) IndexOf( names, "Town Pack/" ) ) );
        ASSERT_TRUE( 0 == fixture.mounter.GetMountCount() && "Local files" == browser->GetCurrentRootName() && CAssetMounter::NormalizeDiskPath( dir + "/Town Pack" ) == CAssetMounter::NormalizeDiskPath( browser->GetCurrentDirectory() ) );

        // a double click on a model opens it, where the browser is: the folder was mounted for it
        names = browser->GetListedNames();
        ASSERT_TRUE( Has( names, "model.gltf" ) );
        ASSERT_TRUE( browser->ActivateItem( (UInt32) IndexOf( names, "model.gltf" ) ) );
        ASSERT_TRUE( ASSETKIND_MODEL == shell.GetShownKind() &&         1 == fixture.mounter.GetMountCount() && townMount + "/model.gltf" == shell.GetShownPath() );
        ASSERT_TRUE( "Local files" == browser->GetCurrentRootName() && !shell.IsEmptyStateShown() );

        // a double click on the pack enters it as a folder of the VFS root
        ASSERT_TRUE( browser->NavigateTo( "Local files", dir ) );
        names = browser->GetListedNames();
        ASSERT_TRUE( browser->ActivateItem( (UInt32) IndexOf( names, "Shops.zip" ) ) );
        ASSERT_TRUE( 2 == fixture.mounter.GetMountCount() && "Local VFS" == browser->GetCurrentRootName() && "/" + shopsMount == browser->GetCurrentDirectory() );

        // the recent list: the places are there newest first, and a choice opens one again, in the VFS root
        ASSERT_TRUE( 2 == shell.GetRecentLocations()->GetCount() && CAssetMounter::NormalizeDiskPath( dir + "/Shops.zip" ) == shell.GetRecentLocations()->Get( 0 ) );
        ASSERT_TRUE( 3 == shell.GetOpenStrip()->GetRecentRowCount() );
        ASSERT_TRUE( browser->NavigateTo( "Local files", dir ) );
        ASSERT_TRUE( shell.GetOpenStrip()->ChooseRecent( 1 ) );
        ASSERT_TRUE( 2 == fixture.mounter.GetMountCount() && "Local VFS" == browser->GetCurrentRootName() && townMount + "/model.gltf" == shell.GetShownPath() );
        ASSERT_TRUE( CAssetMounter::NormalizeDiskPath( dir + "/Town Pack/model.gltf" ) == shell.GetRecentLocations()->Get( 0 ) );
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

static void
TestOpenDialogs( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Open: the buttons and Ctrl+O show the open dialogs on the files of the computer with the file types, the places and the recent places; what is chosen in them is opened" )
    try
    {
        CTestSourceModels sourceModels;
        ASSERT_TRUE( sourceModels.IsUsable() );
        if ( GetMainTestWindow().IsNULL() )
            GUCEF_TESTFW_SKIP( GetNoWindowReason().C_String() );
        COpenFixture fixture( "open_dialogs", false );
        ASSERT_TRUE( fixture.ready );
        CWorkbenchShell& shell = *fixture.shell;
        const CORE::CString dir = fixture.dir;
        ASSERT_TRUE( WriteTestZip( dir + "/Shops.zip", dir + "/Town Pack" ) );
        fixture.Frames( 2 );
        ASSERT_TRUE( GUCEF_NULL == shell.GetFolderDialog() && GUCEF_NULL == shell.GetFileDialog() && GUCEF_NULL == shell.GetArchiveDialog() );

        // the folder button: the dialog for folders, on the files of the computer, with the VFS as the other root
        ASSERT_TRUE( shell.GetOpenStrip()->RequestAction( "folder" ) );
        GUI::CFileSystemDialogForm* folderDialog = shell.GetFolderDialog();
        ASSERT_TRUE( GUCEF_NULL != folderDialog && folderDialog->IsOpen() && GUI::CFileSystemDialogForm::MODE_OPEN_DIRECTORY == folderDialog->GetMode() );
        ASSERT_TRUE( "Local files" == folderDialog->GetCurrentRootName() );
        DumpPicture( fixture.Frames( 3 ), "open_folder_dialog_" + CORE::CString( GetTestRenderer() ) );
        GUI::CListbox* places = folderDialog->GetWidgetAs< GUI::CListbox >( "Places" );
        ASSERT_TRUE( GUCEF_NULL != places && Has( places->GetItems(), "Local VFS" ) && Has( places->GetItems(), "Remote VFS" ) );
        CORE::CString homeFolder;
        if ( CORE::TryResolveSpecialDir( CORE::SPECIALDIR_HOME_DIR, homeFolder ) && CORE::DirExists( homeFolder ) )
            ASSERT_TRUE( "Home" == places->GetItems()[ 0 ] &&             IndexOf( places->GetItems(), "Home" ) < IndexOf( places->GetItems(), "Local VFS" ) );
                    ASSERT_TRUE( folderDialog->NavigateTo( "Local files", dir + "/Town Pack" ) );
        ASSERT_FALSE( shell.ShowOpenFolderDialog() );       // it is shown already

        // choosing the folder opens it
        const CORE::CString townMount = CAssetMounter().MakeMountPointName( dir + "/Town Pack" );
        const CORE::CString shopsMount = CAssetMounter().MakeMountPointName( dir + "/Shops.zip" );
        ASSERT_TRUE( folderDialog->AcceptCurrentDirectory() && !folderDialog->IsOpen() );
        ASSERT_TRUE( 1 == fixture.mounter.GetMountCount() && townMount == fixture.mounter.GetMount( 0 ).mountPoint && "Local VFS" == shell.GetBrowser()->GetCurrentRootName() );
        ASSERT_TRUE( !shell.IsEmptyStateShown() );

        // the archive dialog offers archives only, the file dialog the groups of files
        ASSERT_TRUE( shell.GetOpenStrip()->RequestAction( "archive" ) );
        GUI::CFileSystemDialogForm* archiveDialog = shell.GetArchiveDialog();
        ASSERT_TRUE( GUCEF_NULL != archiveDialog && archiveDialog->IsOpen() && GUI::CFileSystemDialogForm::MODE_OPEN_FILE == archiveDialog->GetMode() );
        ASSERT_TRUE( 1 == archiveDialog->GetFileTypes().size() && "Archives and packs" == archiveDialog->GetFileTypes()[ 0 ].description );
        ASSERT_TRUE( Has( archiveDialog->GetFileTypes()[ 0 ].patterns, "*.zip" ) && Has( archiveDialog->GetFileTypes()[ 0 ].patterns, "*.unitypackage" ) );

        // the dialog starts where the last place was, with that place offered
        ASSERT_TRUE( CAssetMounter::NormalizeDiskPath( dir + "/Town Pack" ) == CAssetMounter::NormalizeDiskPath( archiveDialog->GetCurrentDirectory() ) );
        GUI::CListbox* archivePlaces = archiveDialog->GetWidgetAs< GUI::CListbox >( "Places" );
        ASSERT_TRUE( GUCEF_NULL != archivePlaces && Has( archivePlaces->GetItems(), "Recent: Town Pack" ) );
        ASSERT_TRUE( archiveDialog->NavigateTo( "Local files", dir ) );
        archiveDialog->SetName( "Shops.zip" );
        ASSERT_TRUE( archiveDialog->Accept() && !archiveDialog->IsOpen() );
        ASSERT_TRUE( 2 == fixture.mounter.GetMountCount() && shopsMount == fixture.mounter.GetMount( 1 ).mountPoint && "/" + shopsMount == shell.GetBrowser()->GetCurrentDirectory() );

        // the file dialog: the groups of files; Ctrl+O shows it
        ASSERT_TRUE( shell.HandleKey( INPUT::KEYCODE_O, INPUT::KEYMOD_CTRL ) );
        GUI::CFileSystemDialogForm* fileDialog = shell.GetFileDialog();
        ASSERT_TRUE( GUCEF_NULL != fileDialog && fileDialog->IsOpen() && GUI::CFileSystemDialogForm::MODE_OPEN_FILE == fileDialog->GetMode() );
        ASSERT_TRUE( 4 == fileDialog->GetFileTypes().size() );
        ASSERT_TRUE( "All supported" == fileDialog->GetFileTypes()[ 0 ].description && "3D models, scenes and materials" == fileDialog->GetFileTypes()[ 1 ].description );
        ASSERT_TRUE( "Images and textures" == fileDialog->GetFileTypes()[ 2 ].description && "Archives and packs" == fileDialog->GetFileTypes()[ 3 ].description );
        ASSERT_TRUE( Has( fileDialog->GetFileTypes()[ 1 ].patterns, "*.fbx" ) && Has( fileDialog->GetFileTypes()[ 2 ].patterns, "*.png" ) && Has( fileDialog->GetFileTypes()[ 0 ].patterns, "*.zip" ) );
        ASSERT_TRUE( fileDialog->NavigateTo( "Local files", dir + "/Town Pack" ) );
        const CORE::CString::StringVector shown = fileDialog->GetListedNames();
        ASSERT_TRUE( Has( shown, "model.gltf" ) && Has( shown, "checker.png" ) && !Has( shown, "readme.txt" ) );
        fileDialog->SetName( "model.gltf" );
        ASSERT_TRUE( fileDialog->Accept() && !fileDialog->IsOpen() );
        ASSERT_TRUE( ASSETKIND_MODEL == shell.GetShownKind() && townMount + "/model.gltf" == shell.GetShownPath() && 2 == fixture.mounter.GetMountCount() );

        // Ctrl+Shift+O shows the folder dialog again, and a dialog that is shown takes the key
        ASSERT_TRUE( shell.HandleKey( INPUT::KEYCODE_O, INPUT::KEYMOD_CTRL | INPUT::KEYMOD_SHIFT ) && shell.GetFolderDialog()->IsOpen() );
        ASSERT_TRUE( shell.HandleKey( INPUT::KEYCODE_O, INPUT::KEYMOD_CTRL ) && !shell.GetFileDialog()->IsOpen() );
        shell.GetFolderDialog()->Cancel();
        // keys that are nobody's (Ctrl+P is the Photobooth handoff of the Catalog)
        ASSERT_FALSE( shell.HandleKey( INPUT::KEYCODE_O, 0 ) || shell.HandleKey( INPUT::KEYCODE_U, INPUT::KEYMOD_CTRL | INPUT::KEYMOD_ALT ) );
        ASSERT_TRUE( 2 == fixture.mounter.GetMountCount() );

        // the key as the window gives it, to the form that is shown
        fixture.context->InjectKey( INPUT::KEYCODE_LCONTROL, true, INPUT::KEYMOD_CTRL );
        fixture.context->InjectKey( INPUT::KEYCODE_O, true, INPUT::KEYMOD_CTRL );
        fixture.context->InjectKey( INPUT::KEYCODE_O, false, INPUT::KEYMOD_CTRL );
        fixture.context->InjectKey( INPUT::KEYCODE_LCONTROL, false, 0 );
        ASSERT_TRUE( shell.GetFileDialog()->IsOpen() );
        shell.GetFileDialog()->Cancel();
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
PerformAssetWorkbenchOpenTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( "AssetWorkbenchLib.Open" );

    TestOpenMounting();
    TestOpenPatterns();
    TestOpenCommandLineAndSettings();
    TestOpenStartAndEmptyState();
    TestOpenLocations();
    TestOpenFromLocalFiles();
    TestOpenDialogs();
}

/*-------------------------------------------------------------------------*/
