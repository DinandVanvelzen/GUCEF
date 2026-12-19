/*
 *  AssetWorkbenchLib_TestApp: Test application for the asset workbench library (AssetWorkbenchLib)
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

#include <math.h>

#include <Ogre.h>

#ifndef GUCEF_TEST_FRAMEWORK_H
#include "gucef_test_framework.h"
#define GUCEF_TEST_FRAMEWORK_H
#endif /* GUCEF_TEST_FRAMEWORK_H ? */

#ifndef GUCEF_CORE_DVCPPFILEUTILS_H
#include "dvcppfileutils.h"
#define GUCEF_CORE_DVCPPFILEUTILS_H
#endif /* GUCEF_CORE_DVCPPFILEUTILS_H ? */

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#ifndef GUCEF_CORE_FILEMANAGERLAUNCHER_H
#include "gucefCORE_FileManagerLauncher.h"
#define GUCEF_CORE_FILEMANAGERLAUNCHER_H
#endif /* GUCEF_CORE_FILEMANAGERLAUNCHER_H ? */

#ifndef GUCEF_CORE_CIFILEMANAGERHANDLER_H
#include "gucefCORE_CIFileManagerHandler.h"
#define GUCEF_CORE_CIFILEMANAGERHANDLER_H
#endif /* GUCEF_CORE_CIFILEMANAGERHANDLER_H ? */

#ifndef GUCEF_CORE_CCOREGLOBAL_H
#include "gucefCORE_CCoreGlobal.h"
#define GUCEF_CORE_CCOREGLOBAL_H
#endif /* GUCEF_CORE_CCOREGLOBAL_H ? */

#ifndef GUCEF_VFS_CVFS_H
#include "gucefVFS_CVFS.h"
#define GUCEF_VFS_CVFS_H
#endif /* GUCEF_VFS_CVFS_H ? */

#ifndef GUCEF_VFS_CVFSGLOBAL_H
#include "gucefVFS_CVfsGlobal.h"
#define GUCEF_VFS_CVFSGLOBAL_H
#endif /* GUCEF_VFS_CVFSGLOBAL_H ? */

#ifndef GUCEF_GUI_CDEVELOPERCONSOLEFORM_H
#include "gucefGUI_CDeveloperConsoleForm.h"
#define GUCEF_GUI_CDEVELOPERCONSOLEFORM_H
#endif /* GUCEF_GUI_CDEVELOPERCONSOLEFORM_H ? */

#ifndef GUCEF_GUI_CTEXTBOX_H
#include "gucefGUI_CTextbox.h"
#define GUCEF_GUI_CTEXTBOX_H
#endif /* GUCEF_GUI_CTEXTBOX_H ? */

#ifndef GUCEF_GUI_CLAYOUTLINT_H
#include "gucefGUI_CLayoutLint.h"
#define GUCEF_GUI_CLAYOUTLINT_H
#endif /* GUCEF_GUI_CLAYOUTLINT_H ? */

#ifndef GUCEF_GUI_CLAYOUTLINTMATRIX_H
#include "gucefGUI_CLayoutLintMatrix.h"
#define GUCEF_GUI_CLAYOUTLINTMATRIX_H
#endif /* GUCEF_GUI_CLAYOUTLINTMATRIX_H ? */

#include "AssetWorkbenchLib.h"

#ifndef ASSETWORKBENCHSTAGEOGRE_COGREWORKBENCHSTAGE_H
#include "AssetWorkbenchStageOGRE_COgreWorkbenchStage.h"
#define ASSETWORKBENCHSTAGEOGRE_COGREWORKBENCHSTAGE_H
#endif /* ASSETWORKBENCHSTAGEOGRE_COGREWORKBENCHSTAGE_H ? */

#include "TestAssetWorkbenchAssets.h"
#include "TestAssetWorkbenchSupport.h"
#include "TestAssetWorkbenchPhotoboothApp.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

using namespace GUCEF;
using namespace GUCEF::ASSETWORKBENCH;
using namespace GUCEF::ASSETWORKBENCHSTAGEOGRE;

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

CORE::CString
BoothMount( void )
{
    return CAssetMounter::LocalStoreRoot + "/avbooth";
}

CORE::CString
BoothModel( void )
{
    return "/" + BoothMount() + "/model.gltf";
}

/** The names of the files of a folder of the disk, sorted, joined with a space */
CORE::CString
FilesOf( const CORE::CString& folder )
{
    CORE::CString::StringSet names;
    CPhotoOutputWriter writer;
    CORE::CString problem;
    if ( !writer.Open( folder, problem ) )
        return problem;
    VFS::CVFS::TStringVector files;
    VFS::CVfsGlobal::Instance()->GetVfs().GetFileList( files, writer.GetVfsFolder(), false, false, CORE::CString::Empty );
    for ( size_t i=0; i<files.size(); ++i )
        names.insert( files[ i ] );
    CORE::CString joined;
    for ( CORE::CString::StringSet::const_iterator i = names.begin(); i != names.end(); ++i )
        joined += ( *i ) + " ";
    return joined;
}

/** A file manager that only remembers what it was asked to show: no window opens */
class CFakeFileManager : public CORE::CIFileManagerHandler
{
    public:

    CORE::CString lastPath;
    UInt32 count;
    bool accept;

    CFakeFileManager( void ) : CORE::CIFileManagerHandler(), lastPath(), count( 0 ), accept( true ), m_before( CORE::SetFileManagerHandler( this ) ) {}
    virtual ~CFakeFileManager() { CORE::SetFileManagerHandler( m_before ); }

    virtual bool ShowPath( const CORE::CString& nativePath, bool isFile ) GUCEF_VIRTUAL_OVERRIDE
    {
        lastPath = nativePath;
        ++count;
        return accept;
    }

    private:

    CORE::CIFileManagerHandler* m_before;
};

/** The workbench in a window of the tests with the test model mounted and shown; photos go into 'outputDir' */
class CBoothFixture
{
    public:

    GUI::TGuiContextPtr contextPtr;
    GUI::CGUIContext* context;
    GUIDRIVEROGRE::COgreWindowContext* window;
    CAssetMounter mounter;
    CAssetCapture* capture;
    CWorkbenchShell* shell;
    CORE::CString dir;
    CORE::CString outputDir;
    bool ready;

    explicit CBoothFixture( const CORE::CString& name )
        : contextPtr()
        , context( GUCEF_NULL )
        , window( GUCEF_NULL )
        , mounter()
        , capture( GUCEF_NULL )
        , shell( GUCEF_NULL )
        , dir()
        , outputDir()
        , ready( false )
    {
        window = AsOgreWindow( GetMainTestWindow() );
        dir = MakeCleanTestDir( name );
        outputDir = CAssetMounter::NormalizeDiskPath( MakeCleanTestDir( name + "_photos" ) );
        if ( !WriteTestFile( dir + "/model.gltf", BuildTestGltf() ) || !WriteTestPng( dir + "/checker.png", 8, 8 ) || !WriteTestPng( dir + "/back.png", 16, 16 ) ||
             !mounter.Mount( BoothMount(), dir ) )
            return;
        contextPtr = CreateWorkbenchContext();
        context = contextPtr.IsNULL() ? GUCEF_NULL : contextPtr->AsGUIContext();
        if ( GUCEF_NULL == context )
            return;
        capture = GUCEF_NEW CAssetCapture( GetMainTestWindow(), GetOgreTestBackend() );
        if ( !capture->Initialize( 64 ) )
            return;
        shell = GUCEF_NEW CWorkbenchShell( mounter );
        if ( !shell->Initialize( *context, capture, MakeCleanTestDir( name + "_cache" ) ) || GUCEF_NULL == shell->GetPhotobooth() )
            return;
        CPhotoboothSettings& settings = shell->GetPreferences().photobooth;
        settings.outputFolder = outputDir;
        settings.width = 96;
        settings.height = 64;
        settings.supersample = 1;
        ready = shell->OpenAsset( BoothModel() );
        Frames( 4 );
    }

    ~CBoothFixture()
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
            window->RenderFrame( &pixels );
        }
        return pixels;
    }

    CPhotoboothMode& Booth( void ) { return *shell->GetPhotobooth(); }

    /** Clicks the middle of a widget as the user does */
    bool Click( GUI::CWidget* widget )
    {
        if ( GUCEF_NULL == widget || !widget->IsEffectivelyVisible() || widget->GetRect().IsEmpty() )
            return false;
        const GUI::CRect rect = widget->GetRect();
        context->InjectMouseMove( rect.left + rect.width / 2, rect.top + rect.height / 2 );
        context->InjectMouseButton( GUI::MOUSEBUTTON_LEFT, true );
        context->InjectMouseButton( GUI::MOUSEBUTTON_LEFT, false );
        Frames( 1 );
        return true;
    }

    /** Frames until no photo is taken any more; false after about twenty seconds */
    bool WaitForPhoto( CPhotoboothJob& job )
    {
        for ( UInt32 i=0; i<2000 && job.IsBusy(); ++i )
        {
            CORE::CCoreGlobal::Instance()->GetPulseGenerator()->ForceDirectPulse();
            Frames( 1 );
            MT::PrecisionDelay( 5 );
        }
        return !job.IsBusy();
    }
};

/** Runs a job without a window of the workbench until it is done, noting whether its progress only goes up */
bool
RunJob( CPhotoboothJob& job, GUI::CActivityService* activity, Float32& highest, bool& monotone )
{
    highest = 0.0f;
    monotone = true;
    for ( UInt32 i=0; i<4000 && job.IsBusy(); ++i )
    {
        CORE::CCoreGlobal::Instance()->GetPulseGenerator()->ForceDirectPulse();
        job.Update();
        if ( GUCEF_NULL != activity )
            activity->Update();
        const Float32 progress = job.GetProgress();
        monotone = monotone && ( progress >= highest || !job.IsBusy() );
        highest = progress > highest ? progress : highest;
        MT::PrecisionDelay( 2 );
    }
    return !job.IsBusy();
}

UInt64
FakeClock( void* userData )
{
    return *static_cast< UInt64* >( userData );
}

class CEventCount : public CORE::CObserver
{
    public:

    UInt32 count;

    CEventCount( CORE::CNotifier* notifier, const CORE::CEvent& id ) : CORE::CObserver(), count( 0 ), m_id( id ) { SubscribeTo( notifier, id ); }
    virtual ~CEventCount() { UnsubscribeAllFromObserver(); }

    virtual void OnNotify( CORE::CNotifier* notifier, const CORE::CEvent& id, CORE::CICloneable* eventData ) GUCEF_VIRTUAL_OVERRIDE
    {
        if ( id == m_id )
            ++count;
    }

    private:

    CORE::CEvent m_id;
};

}

#define NEEDS_WINDOW    if ( GetMainTestWindow().IsNULL() ) GUCEF_TESTFW_SKIP( GetNoWindowReason().C_String() )

/*-------------------------------------------------------------------------//
//                                                                         //
//      TESTS                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

static void
TestPhotoboothControl( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Photobooth: a cancel is taken until the first file is written, and not after it" )
    try
    {
        CPhotoboothControl cancelled;
        ASSERT_TRUE( cancelled.RequestCancel() && cancelled.IsCancelled() );
        ASSERT_FALSE( cancelled.TryBeginWriting() );
        CPhotoboothControl writing;
        ASSERT_TRUE( writing.TryBeginWriting() && writing.TryBeginWriting() && writing.IsWriting() );
        ASSERT_FALSE( writing.RequestCancel() );
        ASSERT_FALSE( writing.IsCancelled() );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

static void
TestPhotoboothJob( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Photobooth: a photo taken over frames and tasks has monotone progress up to 100 % and writes its files; cancel while it renders writes nothing and gives the scene back; one photo at a time" )
    try
    {
        NEEDS_WINDOW;
        CBoothFixture fixture( "booth_job" );
        ASSERT_TRUE( fixture.ready );
        COgreWorkbenchStage& stage = OgreStageOf( *fixture.shell );
        CPhotoboothJob job( stage, GetMainTestWindow(), GetOgreTestBackend(), GUCEF_NULL );
        CEventCount taken( &job, CPhotoboothJob::PhotoTakenEvent );

        CPhotoboothSettings settings;
        settings.outputFolder = fixture.outputDir;
        settings.width = 300;
        settings.height = 200;
        settings.supersample = 2;
        settings.maxRenderTile = 256;
        settings.separateMask = true;
        const Float32 timeFactor = Ogre::ControllerManager::getSingleton().getTimeFactor();
        ASSERT_TRUE( job.Begin( settings, BoothModel() ) );
        ASSERT_TRUE( job.IsBusy() && job.IsRendering() && stage.IsCaptureFrozen() );
        ASSERT_TRUE( 0.0f == Ogre::ControllerManager::getSingleton().getTimeFactor() );
        // one photo at a time
        ASSERT_FALSE( job.Begin( settings, BoothModel() ) );
        Float32 highest = 0.0f;
        bool monotone = false;
        ASSERT_TRUE( RunJob( job, GUCEF_NULL, highest, monotone ) );
        const CPhotoboothResult& result = job.GetLastResult();
        ASSERT_TRUE( result.success && result.tiles > 1 && monotone && 1.0f == job.GetProgress() && 1 == taken.count );
        ASSERT_TRUE( 3 == result.files.size() && !result.mainFile.IsNULLOrEmpty() );
        ASSERT_TRUE( CORE::FileExists( CORE::CombinePath( fixture.outputDir, result.mainFile ) ) );
        ASSERT_TRUE( !stage.IsCaptureFrozen() && timeFactor == Ogre::ControllerManager::getSingleton().getTimeFactor() );
        const CORE::CString written = FilesOf( fixture.outputDir );

        // cancel while it renders
        ASSERT_TRUE( job.Begin( settings, BoothModel() ) );
        job.Update();
        ASSERT_TRUE( job.IsRendering() && stage.IsCaptureFrozen() );
        ASSERT_TRUE( job.Cancel() );
        ASSERT_TRUE( !job.IsBusy() && job.WasLastCancelled() && !job.GetLastResult().success && 2 == taken.count );
        ASSERT_TRUE( !stage.IsCaptureFrozen() && timeFactor == Ogre::ControllerManager::getSingleton().getTimeFactor() );
        ASSERT_TRUE( RunJob( job, GUCEF_NULL, highest, monotone ) );
        for ( UInt32 i=0; i<40; ++i )
        {
            CORE::CCoreGlobal::Instance()->GetPulseGenerator()->ForceDirectPulse();
            job.Update();
            MT::PrecisionDelay( 5 );
        }
        ASSERT_TRUE( written == FilesOf( fixture.outputDir ) );

        // a request that cannot be made is refused before anything is rendered
        CPhotoboothSettings refused( settings );
        refused.png = false;
        refused.separateMask = false;
        ASSERT_FALSE( job.Begin( refused, BoothModel() ) );
        ASSERT_TRUE( job.GetLastResult().problem.HasSubstr( "no picture file" ) >= 0 );
        refused = settings;
        refused.outputFolder = "relative/folder";
        ASSERT_FALSE( job.Begin( refused, BoothModel() ) );
        job.SetStitchBudgetMiB( 1 );
        refused = settings;
        refused.width = 2000;
        ASSERT_FALSE( job.Begin( refused, BoothModel() ) );
        ASSERT_TRUE( job.GetLastResult().problem.HasSubstr( "stitchBudgetMiB" ) >= 0 && !job.IsBusy() );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Photobooth: a quick photo shows no activity, a slow one shows it within 300 ms and a large one at once; the cancel of the activity stops the photo; the job is listed" )
    try
    {
        NEEDS_WINDOW;
        CBoothFixture fixture( "booth_activity" );
        ASSERT_TRUE( fixture.ready );
        UInt64 now = 1000;
        GUI::CActivityService activity;
        activity.SetClock( &FakeClock, &now );
        CWorkbenchJobRegistry registry;
        registry.SetClock( &FakeClock, &now );
        registry.SetActivityService( &activity );
        CPhotoboothJob job( fixture.shell->GetStage(), GetMainTestWindow(), GetOgreTestBackend(), &activity );
        job.SetJobRegistry( &registry );

        CPhotoboothSettings settings;
        settings.outputFolder = fixture.outputDir;
        settings.width = 48;
        settings.height = 48;
        settings.supersample = 1;
        ASSERT_TRUE( job.Begin( settings, BoothModel() ) );
        UInt32 shown = 0;
        for ( UInt32 i=0; i<2000 && job.IsBusy(); ++i )
        {
            CORE::CCoreGlobal::Instance()->GetPulseGenerator()->ForceDirectPulse();
            job.Update();
            activity.Update();
            shown += activity.GetShownCount();
            MT::PrecisionDelay( 2 );
        }
        ASSERT_TRUE( !job.IsBusy() && job.GetLastResult().success && 0 == shown && 0 == activity.GetActiveCount() );

        // slow: the same photo while the clock moves on
        ASSERT_TRUE( job.Begin( settings, BoothModel() ) );
        now += 301;
        activity.Update();
        ASSERT_TRUE( 1 == activity.GetShownCount() );
        ASSERT_TRUE( job.Cancel() );
        activity.Update();
        ASSERT_TRUE( 0 == activity.GetActiveCount() );

        // large: announced to take long, shown at once, and cancelled through the activity service
        settings.width = 2048;
        settings.height = 2048;
        settings.supersample = 2;
        ASSERT_TRUE( job.Begin( settings, BoothModel() ) );
        activity.Update();
        ASSERT_TRUE( 1 == activity.GetShownCount() );
        ASSETSTORE::TAssetJobEntryVector jobs;
        registry.GetJobs( jobs );
        ASSERT_TRUE( !jobs.empty() );
        ASSERT_TRUE( activity.RequestCancel( job.GetCurrentActivity() ) );
        activity.Update();
        ASSERT_TRUE( !job.IsBusy() && job.WasLastCancelled() && 0 == activity.GetActiveCount() );

        // a job that goes while a photo runs lets it go
        {
            CPhotoboothJob other( fixture.shell->GetStage(), GetMainTestWindow(), GetOgreTestBackend(), &activity );
            ASSERT_TRUE( other.Begin( settings, BoothModel() ) );
            other.Update();
        }
        activity.Update();
        ASSERT_TRUE( 0 == activity.GetActiveCount() && !fixture.shell->GetStage().IsCaptureFrozen() );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

static void
TestPhotoboothMode( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Photobooth: Ctrl+F12 and the toolbar switch the mode, which frames the photo and shows its panel, and give everything back; F12 outside only switches it on, inside it takes the picture; the settings are kept" )
    try
    {
        NEEDS_WINDOW;
        CBoothFixture fixture( "booth_mode" );
        ASSERT_TRUE( fixture.ready );
        CWorkbenchShell& shell = *fixture.shell;
        COgreWorkbenchStage& stage = OgreStageOf( shell );
        CPhotoboothMode& booth = fixture.Booth();
        CEventCount kept( &shell, CWorkbenchShell::PreferencesChangedEvent );
        Float32 before[ 4 ];
        stage.GetBackgroundColour( before[ 0 ], before[ 1 ], before[ 2 ], before[ 3 ] );

        // F12 outside the mode switches it on and takes nothing
        ASSERT_TRUE( shell.HandleKey( INPUT::KEYCODE_F12, 0 ) );
        fixture.Frames( 3 );
        ASSERT_TRUE( booth.IsOn() && !booth.GetJob()->IsBusy() && FilesOf( fixture.outputDir ).IsNULLOrEmpty() );
        ASSERT_TRUE( shell.GetViewport()->GetToggleChecked( "photobooth" ) );
        ASSERT_TRUE( fabsf( stage.GetViewFrameAspect() - 1.5f ) < 0.001f && 1 == stage.GetViewCount() );
        ASSERT_TRUE( booth.GetForm()->GetRootWidget()->IsEffectivelyVisible() );
        ASSERT_FALSE( shell.GetInspector()->GetRootWidget()->IsEffectivelyVisible() );
        Float32 shownColour[ 4 ];
        stage.GetBackgroundColour( shownColour[ 0 ], shownColour[ 1 ], shownColour[ 2 ], shownColour[ 3 ] );
        ASSERT_TRUE( 0.0f == shownColour[ 3 ] && stage.IsTransparencyBackdropVisible() );
        DumpPicture( fixture.Frames( 3 ), "photobooth_mode_" + CORE::CString( GetTestRenderer() ) );

        // F12 inside takes the picture of what is framed
        ASSERT_TRUE( shell.HandleKey( INPUT::KEYCODE_F12, 0 ) );
        ASSERT_TRUE( booth.GetJob()->IsBusy() && booth.GetForm()->IsBusy() );
        ASSERT_TRUE( fixture.WaitForPhoto( *booth.GetJob() ) );
        ASSERT_TRUE( booth.GetJob()->GetLastResult().success );
        ASSERT_TRUE( !booth.GetForm()->IsBusy() && booth.GetStatus().HasSubstr( booth.GetJob()->GetLastResult().mainFile ) >= 0 );
        ASSERT_TRUE( CORE::FileExists( CORE::CombinePath( fixture.outputDir, booth.GetJob()->GetLastResult().mainFile ) ) );
        ASSERT_TRUE( CPhotoboothSettings::CAMERAFRAME_KEEP == shell.GetPreferences().photobooth.cameraFrame );

        // the Take picture button of the panel, and the cancel of a photo when another asset is opened
        const CORE::CString first = booth.GetJob()->GetLastResult().mainFile;
        ASSERT_TRUE( fixture.Click( booth.GetForm()->GetWidget( "Take" ) ) );
        ASSERT_TRUE( fixture.WaitForPhoto( *booth.GetJob() ) );
        ASSERT_TRUE( booth.GetJob()->GetLastResult().success && !( first == booth.GetJob()->GetLastResult().mainFile ) );
        const CORE::CString written = FilesOf( fixture.outputDir );
        shell.GetPreferences().photobooth.width = 1024;
        shell.GetPreferences().photobooth.height = 1024;
        ASSERT_TRUE( booth.TakePicture() );
        ASSERT_TRUE( booth.GetJob()->IsRendering() );
        ASSERT_TRUE( shell.OpenAsset( BoothModel() ) );
        ASSERT_TRUE( !booth.GetJob()->IsBusy() && booth.GetJob()->WasLastCancelled() && !stage.IsCaptureFrozen() );
        fixture.Frames( 3 );
        ASSERT_TRUE( written == FilesOf( fixture.outputDir ) && booth.IsOn() );

        // Ctrl+F12 gives the view back
        ASSERT_TRUE( shell.HandleKey( INPUT::KEYCODE_F12, INPUT::KEYMOD_CTRL ) );
        fixture.Frames( 3 );
        ASSERT_TRUE( !booth.IsOn() && !booth.GetForm()->GetRootWidget()->IsEffectivelyVisible() );
        Float32 after[ 4 ];
        stage.GetBackgroundColour( after[ 0 ], after[ 1 ], after[ 2 ], after[ 3 ] );
        for ( UInt32 i=0; i<4; ++i )
            ASSERT_TRUE( before[ i ] == after[ i ] );
        ASSERT_TRUE( 0.0f == stage.GetViewFrameAspect() && !stage.IsTransparencyBackdropVisible() && !shell.GetViewport()->GetToggleChecked( "photobooth" ) );
        ASSERT_TRUE( shell.GetInspector()->GetRootWidget()->IsEffectivelyVisible() && kept.count > 0 );
        ASSERT_TRUE( Ogre::Vector3::ZERO == stage.GetContentTransformNode()->getPosition() );

        // the action switches it on (the Photobooth mode); its toolbar toggle (the tool bar of the mode has it) switches it off
        ASSERT_TRUE( shell.ExecuteAction( CWorkbenchShell::ActionPhotobooth ) );
        ASSERT_TRUE( booth.IsOn() && shell.GetViewport()->GetToggleChecked( "photobooth" ) );
        ASSERT_TRUE( shell.GetViewport()->SetToggleChecked( "photobooth", false ) );
        ASSERT_FALSE( booth.IsOn() );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Photobooth: the panel changes the view at once: background colour and picture, projection, model transform, size and lights; the settings and the limits round trip" )
    try
    {
        NEEDS_WINDOW;
        CBoothFixture fixture( "booth_panel" );
        ASSERT_TRUE( fixture.ready );
        CWorkbenchShell& shell = *fixture.shell;
        COgreWorkbenchStage& stage = OgreStageOf( shell );
        CPhotoboothMode& booth = fixture.Booth();
        ASSERT_TRUE( booth.SetOn( true ) );
        fixture.Frames( 3 );
        CPhotoboothForm& form = *booth.GetForm();

        // transparent off: the backdrop goes
        ASSERT_TRUE( fixture.Click( form.GetWidget( "Transparent" ) ) );
        ASSERT_TRUE( !shell.GetPreferences().photobooth.transparent && !stage.IsTransparencyBackdropVisible() );

        CPhotoboothSettings settings = booth.GetSettings();
        settings.backgroundMode = CPhotoboothSettings::BACKGROUNDMODE_IMAGE;
        settings.backgroundImage = fixture.dir + "/back.png";
        settings.projection = CWorkbenchViewLayout::PROJECTION_ORTHOGRAPHIC;
        settings.modelRotation[ 1 ] = 90.0f;
        settings.modelOffset[ 0 ] = 0.5f;
        settings.width = 200;
        settings.height = 100;
        CORE::CString problem;
        ASSERT_TRUE( booth.SetSettings( settings, problem ) );
        fixture.Frames( 3 );
        ASSERT_TRUE( stage.HasBackgroundImage() && CWorkbenchViewLayout::PROJECTION_ORTHOGRAPHIC == stage.GetMainProjection() );
        ASSERT_TRUE( fabsf( stage.GetViewFrameAspect() - 2.0f ) < 0.001f );
        ASSERT_FALSE( Ogre::Quaternion::IDENTITY == stage.GetContentTransformNode()->getOrientation() );
        DumpPicture( fixture.Frames( 3 ), "photobooth_picture_" + CORE::CString( GetTestRenderer() ) );

        // the preferences keep the settings
        CORE::CDataNode section;
        section.SetName( "AssetWorkbench" );
        shell.GetPreferences().Save( section );
        CWorkbenchPreferences read;
        read.Load( section );
        ASSERT_TRUE( CPhotoboothSettings::BACKGROUNDMODE_IMAGE == read.photobooth.backgroundMode && settings.backgroundImage == read.photobooth.backgroundImage );
        ASSERT_TRUE( 200 == read.photobooth.width && 90.0f == read.photobooth.modelRotation[ 1 ] && fixture.outputDir == read.photobooth.outputFolder );

        // a light rig inline in settings is read, and written back inline
        CPhotoboothSettings inlined;
        inlined.hasInlineLightRig = true;
        CStageLightRig::MakeSeeded( 2, inlined.inlineLightRig );
        inlined.inlineLightRig.name = "Mine";
        CORE::CDataNode tree;
        ASSERT_TRUE( inlined.SaveConfig( tree ) );
        CPhotoboothSettings back;
        ASSERT_TRUE( back.Load( tree, problem ) );
        ASSERT_TRUE( back.hasInlineLightRig && back.lightRigName == "Mine" && back.inlineLightRig == inlined.inlineLightRig );
        ASSERT_TRUE( booth.SetSettings( back, problem ) );
        ASSERT_TRUE( "Mine" == stage.GetLightRig().name && GUCEF_NULL != shell.GetPreferences().FindLightRig( "Mine" ) );
        ASSERT_TRUE( "Mine" == form.GetLightRigForm()->GetRigName() );

        // an edit of the lights lights the view and is kept under the rig
        form.SetSectionExpanded( CPhotoboothForm::SECTION_LIGHTS, true );
        fixture.Frames( 3 );
        ASSERT_TRUE( form.GetLightRigForm()->AddLight() );
        ASSERT_TRUE( stage.GetLightRig().lights.size() == shell.GetPreferences().FindLightRig( "Mine" )->lights.size() );

        // settings that name no rig there is are refused
        CPhotoboothSettings unknown = booth.GetSettings();
        unknown.lightRigName = "No such rig";
        ASSERT_FALSE( booth.SetSettings( unknown, problem ) );
        ASSERT_TRUE( problem.HasSubstr( "No such rig" ) >= 0 );

        // the limits of the application configuration
        CORE::CDataNode config;
        CPhotoboothLimits limits;
        limits.maxOutputSide = 1000;
        limits.maxTilesInFlight = 3;
        limits.Save( config );
        CPhotoboothLimits loaded;
        loaded.Load( config );
        ASSERT_TRUE( 1000 == loaded.maxOutputSide && 3 == loaded.maxTilesInFlight && 2048 == loaded.maxRenderTile );
        shell.SetPhotoboothLimits( loaded );
        ASSERT_TRUE( 1000 == booth.GetSettings().maxOutputSide );

        // the help of the photobooth is there
        CWorkbenchHelp help;
        CORE::CString::StringVector problems;
        ASSERT_TRUE( help.GetCatalogue().HasTopic( CWorkbenchHelp::TopicPhotobooth ) && help.Validate( problems ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

static void
TestPhotoboothOpenFolder( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Photobooth: Open photo output directory makes a missing folder and hands it to the file manager; a refused path shows the reason" )
    try
    {
        NEEDS_WINDOW;
        CFakeFileManager fileManager;
        CBoothFixture fixture( "booth_folder" );
        ASSERT_TRUE( fixture.ready );
        CPhotoboothMode& booth = fixture.Booth();
        const CORE::CString missing = CORE::CombinePath( fixture.outputDir, "not yet there" );
        fixture.shell->GetPreferences().photobooth.outputFolder = missing;
        ASSERT_TRUE( booth.SetOn( true ) );
        fixture.Frames( 3 );
        ASSERT_FALSE( CORE::DirExists( missing ) );
        ASSERT_TRUE( fixture.Click( booth.GetForm()->GetWidget( "OpenFolder" ) ) );
        ASSERT_TRUE( CORE::DirExists( missing ) && 1 == fileManager.count && CAssetMounter::NormalizeDiskPath( missing ) == fileManager.lastPath );

        fileManager.accept = false;
        ASSERT_TRUE( fixture.Click( booth.GetForm()->GetWidget( "OpenFolder" ) ) );
        ASSERT_TRUE( 2 == fileManager.count && booth.GetStatus().HasSubstr( "cannot be shown" ) >= 0 );

        fixture.shell->GetPreferences().photobooth.outputFolder = "not/a/full/path";
        ASSERT_FALSE( booth.OpenOutputFolder() );
        ASSERT_TRUE( 2 == fileManager.count && booth.GetStatus().HasSubstr( "not a full path" ) >= 0 );

        // the result of a photo is shown in the file manager when it is clicked
        fileManager.accept = true;
        fixture.shell->GetPreferences().photobooth.outputFolder = fixture.outputDir;
        ASSERT_TRUE( booth.TakePicture() );
        ASSERT_TRUE( fixture.WaitForPhoto( *booth.GetJob() ) && booth.GetJob()->GetLastResult().success );
        ASSERT_TRUE( booth.ShowLastResult() );
        ASSERT_TRUE( fileManager.lastPath.HasSubstr( booth.GetJob()->GetLastResult().mainFile ) >= 0 );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

static void
TestPhotoboothConsole( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Photobooth: the console command photo takes pictures with values for one picture, prints, exports and imports the settings, opens the folder and lists the rigs" )
    try
    {
        NEEDS_WINDOW;
        CFakeFileManager fileManager;
        CBoothFixture fixture( "booth_console" );
        ASSERT_TRUE( fixture.ready );
        CWorkbenchShell& shell = *fixture.shell;
        CPhotoboothMode& booth = fixture.Booth();
        GUI::CDeveloperConsoleForm console( fixture.context );
        ASSERT_TRUE( console.Build() );
        CWorkbenchConsoleCommands commands( shell, console );
        GUI::CTextbox* output = console.GetWidgetAs< GUI::CTextbox >( "Output" );
        ASSERT_TRUE( GUCEF_NULL != output );

        ASSERT_TRUE( commands.Run( "photo" ) );
        ASSERT_TRUE( booth.IsOn() && booth.GetJob()->IsBusy() && output->GetTextAsString().HasSubstr( "taking picture ..." ) >= 0 );
        ASSERT_TRUE( fixture.WaitForPhoto( *booth.GetJob() ) && booth.GetJob()->GetLastResult().success );
        ASSERT_TRUE( 96 == booth.GetJob()->GetLastResult().boundsWidth || booth.GetJob()->GetLastResult().boundsWidth <= 96 );
        ASSERT_TRUE( output->GetTextAsString().HasSubstr( booth.GetJob()->GetLastResult().mainFile ) >= 0 );

        const CORE::CString other = CORE::CombinePath( fixture.outputDir, "other folder" );
        ASSERT_TRUE( commands.Run( "photo take 64x64 ss=2 rig=Three point out=" + other ) );
        ASSERT_TRUE( fixture.WaitForPhoto( *booth.GetJob() ) && booth.GetJob()->GetLastResult().success );
        const CORE::CString one = booth.GetJob()->GetLastResult().mainFile;
        ASSERT_TRUE( one.HasSubstr( "Three_point" ) >= 0 && CORE::FileExists( CORE::CombinePath( other, one ) ) );
        CORE::CDynamicBuffer png;
        ASSERT_TRUE( png.LoadContentFromFile( CORE::CombinePath( other, one ) ) && png.GetDataSize() > 24 );
        const UInt8* header = static_cast< const UInt8* >( png.GetConstBufferPtr() );
        ASSERT_TRUE( 64 == header[ 19 ] && 64 == header[ 23 ] );
        // the values were for that picture only, and the view keeps its rig
        ASSERT_TRUE( 96 == shell.GetPreferences().photobooth.width && fixture.outputDir == shell.GetPreferences().photobooth.outputFolder );
        ASSERT_TRUE( shell.GetPreferences().activeLightRig == shell.GetStage().GetLightRig().name );

        ASSERT_TRUE( commands.Run( "photo take ss=3" ) );
        ASSERT_TRUE( !booth.GetJob()->IsBusy() && output->GetTextAsString().HasSubstr( "has to be 1, 2 or 4" ) >= 0 );
        ASSERT_TRUE( commands.Run( "photo take rig=Nothing" ) );
        ASSERT_TRUE( !booth.GetJob()->IsBusy() && output->GetTextAsString().HasSubstr( "no light rig of the name" ) >= 0 );

        ASSERT_TRUE( commands.Run( "photo settings" ) );
        ASSERT_TRUE( output->GetTextAsString().HasSubstr( "supersample" ) >= 0 );
        const CORE::CString file = CORE::CombinePath( fixture.outputDir, "shot settings.json" );
        ASSERT_TRUE( commands.Run( "photo export " + file ) );
        ASSERT_TRUE( CORE::FileExists( file ) );
        CPhotoboothSettings exported;
        CORE::CString problem;
        ASSERT_TRUE( CPhotoboothFiles::LoadSettings( file, exported, problem ) && exported.hasInlineLightRig && exported.inlineLightRig == shell.GetStage().GetLightRig() );
        const size_t rigs = shell.GetPreferences().lightRigs.size();
        shell.GetPreferences().photobooth.width = 32;
        ASSERT_TRUE( commands.Run( "photo import " + file ) );
        ASSERT_TRUE( 96 == shell.GetPreferences().photobooth.width && 96 == booth.GetForm()->GetSettings().width );
        ASSERT_TRUE( rigs == shell.GetPreferences().lightRigs.size() );
        // a rig of the file that has the name of a rig of the user and other lights does not replace it
        exported.inlineLightRig.ambient[ 0 ] = 0.9f;
        ASSERT_TRUE( booth.SetSettings( exported, problem ) );
        ASSERT_TRUE( rigs + 1 == shell.GetPreferences().lightRigs.size() && shell.GetStage().GetLightRig().name == exported.inlineLightRig.name + " (imported)" );
        ASSERT_TRUE( 0.9f != shell.GetPreferences().FindLightRig( exported.inlineLightRig.name )->ambient[ 0 ] );
        ASSERT_TRUE( commands.Run( "photo import " + file + ".missing" ) );
        ASSERT_TRUE( output->GetTextAsString().HasSubstr( "There is no settings file" ) >= 0 );

        ASSERT_TRUE( commands.Run( "photo folder" ) );
        ASSERT_TRUE( 1 == fileManager.count && fixture.outputDir == fileManager.lastPath );
        ASSERT_TRUE( commands.Run( "photo rigs" ) );
        ASSERT_TRUE( output->GetTextAsString().HasSubstr( "Studio" ) >= 0 );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

static void
TestPhotoboothCommandLine( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Photobooth: the options of the command line are read" )
    try
    {
        const char* arguments[] = { "AssetWorkbench", "--offscreen", "--photobooth", "shot.json", "town/House.fbx", "--photobooth-out", "/tmp/out", "--photobooth-result", "r.json" };
        CWorkbenchApp app( 9, const_cast< char** >( arguments ) );
        ASSERT_TRUE( app.ParseCommandLine() && app.IsCapturing() );
        const CPhotoboothCommandLine& line = app.GetPhotoboothCommandLine();
        ASSERT_TRUE( line.IsAsked() && "shot.json" == line.settingsFile && "town/House.fbx" == line.model && "/tmp/out" == line.outputFolder && "r.json" == line.resultFile );
        const char* alone[] = { "AssetWorkbench", "--photobooth-out", "/tmp/out" };
        CWorkbenchApp refused( 3, const_cast< char** >( alone ) );
        ASSERT_FALSE( refused.ParseCommandLine() );
        const char* mode[] = { "AssetWorkbench", "--photobooth-mode" };
        CWorkbenchApp window( 2, const_cast< char** >( mode ) );
        ASSERT_TRUE( window.ParseCommandLine() && window.IsPhotoboothModeAsked() && !window.IsCapturing() );
        ASSERT_TRUE( "photobooth" == window.GetStartMode() );
        // --mode names the mode the window starts in; --photobooth-mode is the same as --mode photobooth
        const char* importMode[] = { "AssetWorkbench", "--mode", "Import" };
        CWorkbenchApp importWindow( 3, const_cast< char** >( importMode ) );
        ASSERT_TRUE( importWindow.ParseCommandLine() && "import" == importWindow.GetStartMode() && !importWindow.IsPhotoboothModeAsked() );
        const char* photoMode[] = { "AssetWorkbench", "--mode", "photobooth" };
        CWorkbenchApp photoWindow( 3, const_cast< char** >( photoMode ) );
        ASSERT_TRUE( photoWindow.ParseCommandLine() && photoWindow.IsPhotoboothModeAsked() );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Photobooth: --photobooth writes the files and the result file of a model of a mount or of the disk and exits 0; invalid settings exit 2 with the reason, a model that is not there 3" )
    try
    {
        NEEDS_WINDOW;
        const CORE::CString dir = MakeCleanTestDir( "booth_cli" );
        const CORE::CString out = CAssetMounter::NormalizeDiskPath( MakeCleanTestDir( "booth_cli_out" ) );
        ASSERT_TRUE( WriteTestFile( dir + "/model.gltf", BuildTestGltf() ) && WriteTestPng( dir + "/checker.png", 8, 8 ) );
        CAssetMounter mounter;
        ASSERT_TRUE( mounter.Mount( "boothcli", dir ) );
        CAssetCapture capture( GetMainTestWindow(), GetOgreTestBackend() );
        ASSERT_TRUE( capture.Initialize( 64 ) );
        CWorkbenchPreferences preferences;
        CPhotoboothLimits limits;

        CPhotoboothSettings settings;
        settings.width = 128;
        settings.height = 96;
        settings.separateMask = true;
        settings.outputFolder = CORE::CombinePath( out, "from settings" );
        CORE::CString problem;
        CPhotoboothCommandLine line;
        line.settingsFile = CORE::CombinePath( dir, "shot.json" );
        ASSERT_TRUE( CPhotoboothFiles::SaveSettings( line.settingsFile, settings, problem ) );
        line.model = "boothcli/model.gltf";
        line.outputFolder = out;
        line.resultFile = CORE::CombinePath( out, "result.json" );
        CPhotoboothResult result;
        ASSERT_TRUE( CPhotoboothCommandLine::ExitWritten == line.Run( mounter, capture, preferences, limits, result ) );
        ASSERT_TRUE( result.success && out == result.outputFolder && 3 == result.files.size() );
        ASSERT_TRUE( CORE::FileExists( CORE::CombinePath( out, result.mainFile ) ) );
        ASSERT_TRUE( result.boundsWidth > 8 && result.boundsWidth < 128 && result.boundsHeight > 8 );
        CORE::CString text;
        ASSERT_TRUE( CORE::LoadTextFileAsString( line.resultFile, text ) );
        ASSERT_TRUE( text.HasSubstr( result.mainFile ) >= 0 && text.HasSubstr( "statistics" ) >= 0 );

        // a file of the disk as the model
        line.model = CORE::CombinePath( dir, "model.gltf" );
        line.resultFile.Clear();
        ASSERT_TRUE( CPhotoboothCommandLine::ExitWritten == line.Run( mounter, capture, preferences, limits, result ) );

        line.model = "boothcli/nothing.gltf";
        ASSERT_TRUE( CPhotoboothCommandLine::ExitFailed == line.Run( mounter, capture, preferences, limits, result ) );

        line.model = "boothcli/model.gltf";
        line.resultFile = CORE::CombinePath( out, "refused.json" );
        ASSERT_TRUE( WriteTestFile( dir + "/bad.json", "{ \"Photobooth\": { \"width\": 0 } }" ) );
        line.settingsFile = CORE::CombinePath( dir, "bad.json" );
        ASSERT_TRUE( CPhotoboothCommandLine::ExitInvalid == line.Run( mounter, capture, preferences, limits, result ) );
        ASSERT_TRUE( CORE::LoadTextFileAsString( line.resultFile, text ) );
        ASSERT_TRUE( text.HasSubstr( "width" ) >= 0 && text.HasSubstr( "false" ) >= 0 );
        ASSERT_TRUE( WriteTestFile( dir + "/rig.json", "{ \"Photobooth\": { \"lightRig\": \"Nobody\" } }" ) );
        line.settingsFile = CORE::CombinePath( dir, "rig.json" );
        ASSERT_TRUE( CPhotoboothCommandLine::ExitInvalid == line.Run( mounter, capture, preferences, limits, result ) );
        line.settingsFile = CORE::CombinePath( dir, "no.json" );
        ASSERT_TRUE( CPhotoboothCommandLine::ExitInvalid == line.Run( mounter, capture, preferences, limits, result ) );
        capture.Shutdown();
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
TestPhotoboothLint( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Photobooth: the panel has no layout lint findings of the severities warning and error, with every group open and with a photo running, from 1000 x 700 to 3440 x 1440" )
    try
    {
        NEEDS_WINDOW;
        CBoothFixture fixture( "booth_lint" );
        ASSERT_TRUE( fixture.ready );
        CPhotoboothMode& booth = fixture.Booth();
        ASSERT_TRUE( booth.SetOn( true ) );
        CPhotoboothForm& form = *booth.GetForm();
        const Int32 sizes[] = { 1600, 900, 1000, 700, 1280, 720, 1920, 1080, 3440, 1440 };
        for ( UInt32 s=0; s<sizeof( sizes ) / sizeof( sizes[ 0 ] ); s+=2 )
        {
            fixture.context->SetLogicalResolution( sizes[ s ], sizes[ s+1 ] );
            for ( UInt32 state=0; state<4; ++state )
            {
                // 0: as it starts, 1 and 2: every group open (perspective and a colour, orthographic and a picture), 3: busy
                for ( UInt32 i=0; i<(UInt32) CPhotoboothForm::SECTION_COUNT; ++i )
                    form.SetSectionExpanded( static_cast< CPhotoboothForm::ESection >( i ), 0 != state || CPhotoboothForm::SECTION_BACKGROUND == i || CPhotoboothForm::SECTION_SIZE == i );
                CPhotoboothSettings shown = booth.GetSettings();
                shown.backgroundMode = 2 == state ? CPhotoboothSettings::BACKGROUNDMODE_IMAGE : CPhotoboothSettings::BACKGROUNDMODE_COLOUR;
                shown.projection = 2 == state ? CWorkbenchViewLayout::PROJECTION_ORTHOGRAPHIC : CWorkbenchViewLayout::PROJECTION_PERSPECTIVE;
                shown.mipsEnabled = 2 == state;
                form.SetSettings( shown );
                form.SetBusy( 3 == state, 0.5f );
                form.SetStatus( "Saved model_Three_point_0001.png, model_Three_point_0001.json in " + fixture.outputDir + " (click to show)" );
                fixture.Frames( 4 );
                GUI::CLayoutLintOptions options;
                options.root = form.GetRootWidget();
                GUI::TLayoutLintFindingVector findings;
                GUI::CLayoutLint lint;
                lint.Run( *fixture.context, options, findings );
                const UInt32 problems = GUI::CLayoutLint::CountAtLeast( findings, GUI::LAYOUTLINTSEVERITY_WARNING );
                if ( 0 != problems )
                    GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "Photobooth lint at " << sizes[ s ] << "x" << sizes[ s+1 ] << " state " << state << ": " << GUI::CLayoutLint::Report( findings, 30 ) );
                ASSERT_TRUE( 0 == problems );
                if ( 1 >= state && 2 >= s )
                    DumpPicture( fixture.Frames( 1 ), "photobooth_panel_" + CORE::Int32ToString( sizes[ s ] ) + "_" + CORE::UInt32ToString( state ) );
                form.SetBusy( false, 0.0f );
            }
        }
        fixture.context->SetLogicalResolution( 0, 0 );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

void
PerformAssetWorkbenchPhotoboothAppTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( "AssetWorkbenchLib.PhotoboothApp" );

    TestPhotoboothControl();
    TestPhotoboothJob();
    TestPhotoboothMode();
    TestPhotoboothOpenFolder();
    TestPhotoboothConsole();
    TestPhotoboothCommandLine();
    TestPhotoboothLint();
}

/*-------------------------------------------------------------------------*/
