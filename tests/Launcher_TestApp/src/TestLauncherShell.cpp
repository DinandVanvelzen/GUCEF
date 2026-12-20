/*
 *  Launcher_TestApp: GUCEF test application for the Launcher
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


#ifndef GUCEF_TEST_FRAMEWORK_H
#include "gucef_test_framework.h"
#define GUCEF_TEST_FRAMEWORK_H
#endif /* GUCEF_TEST_FRAMEWORK_H ? */

#ifndef GUCEF_CORE_H
#include "gucefCORE.h"
#define GUCEF_CORE_H
#endif /* GUCEF_CORE_H ? */

#ifndef GUCEF_GUI_H
#include "gucefGUI.h"
#define GUCEF_GUI_H
#endif /* GUCEF_GUI_H ? */

#ifndef GUCEF_PRODMANGUI_H
#include "gucefPRODMANGUI.h"
#define GUCEF_PRODMANGUI_H
#endif /* GUCEF_PRODMANGUI_H ? */

#ifndef GUCEF_VFS_CVFSGLOBAL_H
#include "gucefVFS_CVfsGlobal.h"
#define GUCEF_VFS_CVFSGLOBAL_H
#endif /* GUCEF_VFS_CVFSGLOBAL_H ? */

#ifndef GUCEF_GUI_CLAYOUTLINT_H
#include "gucefGUI_CLayoutLint.h"
#define GUCEF_GUI_CLAYOUTLINT_H
#endif /* GUCEF_GUI_CLAYOUTLINT_H ? */

#include "Launcher_CLauncherApp.h"
#include "Launcher_CLauncherTexts.h"
#include "Launcher_CLauncherShots.h"
#include "Launcher_CLauncherTheme.h"
#include "Launcher_CStaticContentFeed.h"
#include "Launcher_TestRig.h"
#include "Launcher_TestCommon.h"
#include "TestLauncherShell.h"

using namespace GUCEF;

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

typedef PRODMAN::CProductStatus TStatus;

/** The plugins are there (the font, the image codecs): a test that needs the window skips when they are not */
bool
HaveGui( void )
{
    CORE::CString missing;
    if ( !LauncherRig::PrepareLauncherCodecs( missing ) )
        return false;
    if ( GUCEF_NULL == GUI::CGuiGlobal::Instance()->GetGuiManager().GetGuiDriver( "Null" ) )
        LoadTestPlugin( "guidriverNull", "guidriver" );
    return GUCEF_NULL != GUI::CGuiGlobal::Instance()->GetGuiManager().GetGuiDriver( "Null" ) && GUI::CGuiGlobal::Instance()->GetFontRasterizerRegistry().HasRasterizers();
}

/*-------------------------------------------------------------------------*/

/** Records what the buttons ask for */
class CRecordingSink : public PRODMANGUI::CIProductActionSink
{
    public:

    CORE::CString::StringVector invoked;
    CORE::CString lastFolder;
    UInt32 folders;

    CRecordingSink( void ) : PRODMANGUI::CIProductActionSink(), invoked(), lastFolder(), folders( 0 ) {}

    virtual bool Invoke( const CORE::CString& productId, TStatus::TProductAction action, CORE::CString& reason ) GUCEF_VIRTUAL_OVERRIDE
    {
        invoked.push_back( productId + ":" + CORE::ToString( (Int32) action ) );
        return true;
    }

    virtual bool OpenFolder( const CORE::CString& productId, const CORE::CString& folder, CORE::CString& reason ) GUCEF_VIRTUAL_OVERRIDE
    {
        ++folders;
        lastFolder = folder;
        return true;
    }
};

/*-------------------------------------------------------------------------*/

/** Records what the news ask the launcher to do */
class CRecordingNewsHandler : public LAUNCHER::CINewsActionHandler
{
    public:

    CORE::CString::StringVector calls;

    CRecordingNewsHandler( void ) : LAUNCHER::CINewsActionHandler(), calls() {}

    virtual bool SelectProduct( const CORE::CString& productId, CORE::CString& reason ) GUCEF_VIRTUAL_OVERRIDE { calls.push_back( "select:" + productId ); return true; }
    virtual bool InstallProduct( const CORE::CString& productId, CORE::CString& reason ) GUCEF_VIRTUAL_OVERRIDE { calls.push_back( "install:" + productId ); return true; }
    virtual bool OpenUrl( const CORE::CString& url, CORE::CString& reason ) GUCEF_VIRTUAL_OVERRIDE { calls.push_back( "url:" + url ); return true; }
    virtual bool ShowReleaseNotes( const CORE::CString& target, bool isLink, CORE::CString& reason ) GUCEF_VIRTUAL_OVERRIDE { calls.push_back( "notes:" + target ); return true; }
};

/*-------------------------------------------------------------------------*/

/** A window on the null driver with the theme of the launcher and the made up art mounted in the VFS */
class CShellFixture
{
    public:

    bool ready;
    LAUNCHER::CLauncherGuiSetup gui;
    LauncherRig::CScratchDir art;
    LAUNCHER::CLauncherShots shots;
    PRODMAN::CContentFeedPtr feed;
    LAUNCHER::CLauncherShellForm* shell;

    CORE::CString artRoot;

    /** 'sharedArtRoot' names a folder of the VFS that holds the art already: the fixture does not write its own */
    CShellFixture( const char* name, UInt32 width, UInt32 height, const char* state = "ready", const CORE::CString& sharedArtRoot = CORE::CString::Empty )
        : ready( false ), gui(), art( name ), shots(), feed(), shell( GUCEF_NULL ), artRoot( sharedArtRoot.IsNULLOrEmpty() ? CORE::CString::Empty : sharedArtRoot )
    {
        if ( !HaveGui() || !art.IsMounted() )
            return;
        if ( artRoot.IsNULLOrEmpty() )
            artRoot = art.GetRoot();
        CORE::CString error;
        if ( !gui.CreateHeadless( "Null", width, height, error ) || !LAUNCHER::CLauncherTheme::Apply( *gui.GetContext(), 100, error ) )
            return;
        CORE::CString problem;
        if ( ( sharedArtRoot.IsNULLOrEmpty() && !LAUNCHER::CLauncherShots::WriteArt( VFS::CVfsGlobal::Instance()->GetVfs(), art.GetRoot(), problem ) ) || !shots.Prepare( state ) )
            return;
        shell = GUCEF_NEW LAUNCHER::CLauncherShellForm( gui.GetContext() );
        if ( !shell->Build() )
            return;
        shots.Apply( *shell, artRoot, feed );
        Frames( 6 );
        ready = true;
    }

    ~CShellFixture()
    {
        GUCEF_DELETE shell;
        feed.Unlink();
        gui.Destroy();
    }

    void Frames( UInt32 count, UInt32 deltaMs = 16 )
    {
        for ( UInt32 i=0; i<count; ++i )
            gui.GetContext()->RenderFrame( deltaMs );
    }

    GUI::CGUIContext* Context( void ) { return gui.GetContext(); }
};

/*-------------------------------------------------------------------------*/

/** The bytes of a file of the file system; empty when it cannot be read */
CORE::CString
ReadFileBytes( const CORE::CString& path, UInt32& size )
{
    size = 0;
    CORE::CFileAccess file( path, "rb" );
    if ( !file.IsValid() )
        return CORE::CString::Empty;
    CORE::CDynamicBuffer buffer;
    const UInt32 fileSize = (UInt32) file.GetSize();
    if ( 0 == fileSize || !buffer.SetBufferSize( fileSize ) )
        return CORE::CString::Empty;
    size = file.Read( buffer.GetBufferPtr(), 1, fileSize );
    buffer.SetDataSize( size );
    return CORE::CString( static_cast< const char* >( buffer.GetConstBufferPtr() ), size );
}

/*-------------------------------------------------------------------------*/

/** Whether the file is a PNG of the size: the signature, the IHDR chunk and the size in it */
bool
IsPngOfSize( const CORE::CString& path, UInt32 width, UInt32 height, UInt32* bytes = GUCEF_NULL )
{
    CORE::CFileAccess file( path, "rb" );
    if ( !file.IsValid() )
        return false;
    UInt8 header[ 33 ];
    if ( 33 != file.Read( header, 1, 33 ) )
        return false;
    static const UInt8 signature[ 8 ] = { 0x89, 'P', 'N', 'G', 0x0d, 0x0a, 0x1a, 0x0a };
    for ( UInt32 i=0; i<8; ++i )
        if ( header[ i ] != signature[ i ] )
            return false;
    if ( 'I' != header[ 12 ] || 'H' != header[ 13 ] || 'D' != header[ 14 ] || 'R' != header[ 15 ] )
        return false;
    const UInt32 w = ( (UInt32) header[ 16 ] << 24 ) | ( (UInt32) header[ 17 ] << 16 ) | ( (UInt32) header[ 18 ] << 8 ) | header[ 19 ];
    const UInt32 h = ( (UInt32) header[ 20 ] << 24 ) | ( (UInt32) header[ 21 ] << 16 ) | ( (UInt32) header[ 22 ] << 8 ) | header[ 23 ];
    if ( GUCEF_NULL != bytes )
        *bytes = (UInt32) file.GetSize();
    return w == width && h == height;
}

/*-------------------------------------------------------------------------*/

/** Captures a state the way --shot does it: a launcher app with the command line, started and run to its end */
bool
CaptureState( const CORE::CString& state, const CORE::CString& file, UInt32 width, UInt32 height, int* exitCode = GUCEF_NULL )
{
    CORE::CString::StringVector arguments;
    arguments.push_back( "--shot" );
    arguments.push_back( state );
    arguments.push_back( file );
    arguments.push_back( "--size" );
    arguments.push_back( CORE::ToString( width ) + "x" + CORE::ToString( height ) );
    LAUNCHER::CLauncherCommandLine commandLine;
    CORE::CString error;
    if ( !commandLine.Parse( arguments, error ) )
        return false;
    LAUNCHER::CLauncherApp app( commandLine );
    app.SetSettings( LAUNCHER::CLauncherSettings() );
    const bool started = app.Start();
    if ( GUCEF_NULL != exitCode )
        *exitCode = app.GetExitCode();
    return started && app.IsFinished() && 0 == app.GetExitCode();
}

/**
 *  The warnings of the layout lint that are intended, each with its reason. Everything else is a defect: the lint test fails on it.
 *  - TightSpacing between the rows of the rail: the rail is one column of icons and every row is a selectable cell that touches the next.
 *  - OutsideParent of the badge of a rail row: the badge sits on the corner of the icon on purpose.
 *  - TextElidedNoTooltip in the status bar and the empty line of the rail (forms of gucefPRODMANGUI): at the narrowest window (800 wide) the
 *    sentences are shortened with an ellipsis; the same facts are in the downloads panel, and the forms own their tooltips.
 *  - LowContrast of the detail line of a transfer row (gucefGUI's transfer list): the third line is the secondary line of the row, dimmed on purpose.
 */
bool
IsIntendedLintWarning( const GUI::CLayoutLintFinding& finding )
{
    const CORE::CString& path = finding.widgetPath;
    switch ( finding.rule )
    {
        case GUI::LAYOUTLINTRULE_TIGHTSPACING :
            return path.HasSubstr( "/RailPlaceholder/ProductListForm/Rows/", true ) >= 0;
        case GUI::LAYOUTLINTRULE_OUTSIDEPARENT :
            return path.HasSubstr( "/RailPlaceholder/ProductListForm/Rows/", true ) >= 0 && path.HasSubstr( "/BadgeBox", true ) >= 0;
        case GUI::LAYOUTLINTRULE_TEXTELIDEDNOTOOLTIP :
            return path.HasSubstr( "/ProductStatusBarForm/", true ) >= 0 || path.HasSubstr( "/ProductListForm/Empty", true ) >= 0;
        case GUI::LAYOUTLINTRULE_LOWCONTRAST :
            return path.HasSubstr( "/TransferQueueForm/Rows/", true ) >= 0 && path.HasSubstr( "/Detail", true ) >= 0;
        default :
            return false;
    }
}

}; /* anonymous namespace */

/*-------------------------------------------------------------------------//
//                                                                         //
//      TESTS                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

void
PerformLauncherShellTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( "Launcher.Shell" );

    GUCEF_TESTFW_LONG_TESTCASE( "Shots: every shot state renders and the capture is a PNG of the size asked for" )
    try
    {
        GUCEF_TESTFW_SKIP_IF( !HaveGui(), "the font plugin or the null driver is not there" );
        TESTFW::CScopedTestDir shotDir( "Launcher_TestApp_shots" );
        const CORE::CString::StringVector& states = LAUNCHER::CLauncherCommandLine::GetShotStates();
        ASSERT_TRUE( 12 == states.size() );
        GUCEF::map< CORE::CString, UInt32 > sizes;
        for ( size_t i=0; i<states.size(); ++i )
        {
            const CORE::CString file = CORE::CombinePath( shotDir.GetPath(), states[ i ] + ".png" );
            int exitCode = -1;
            ASSERT_TRUE( CaptureState( states[ i ], file, 1280, 720, &exitCode ) );
            UInt32 bytes = 0;
            ASSERT_TRUE( IsPngOfSize( file, 1280, 720, &bytes ) );
            // not an empty window: the captures hold the art, the forms and the text
            ASSERT_TRUE( bytes > 8000 );
            sizes[ states[ i ] ] = bytes;
        }
        // the states look different from each other
        ASSERT_TRUE( sizes[ "loading" ] != sizes[ "ready" ] && sizes[ "downloading" ] != sizes[ "ready" ] && sizes[ "news-absent" ] != sizes[ "news-present" ] );
        // a state that is none of them is refused with an exit code
        const CORE::CString refused = CORE::CombinePath( shotDir.GetPath(), "refused.png" );
        int exitCode = 0;
        ASSERT_FALSE( CaptureState( "no-such-state", refused, 1280, 720, &exitCode ) );
        ASSERT_FALSE( CORE::FileExists( refused ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_LONG_TESTCASE( "Shots: the shapes of the windows, ultrawide first, render at their own size" )
    try
    {
        GUCEF_TESTFW_SKIP_IF( !HaveGui(), "the font plugin or the null driver is not there" );
        TESTFW::CScopedTestDir shotDir( "Launcher_TestApp_shapes" );
        static const UInt32 shapes[][ 2 ] = { { 1920, 1080 }, { 2560, 1080 }, { 3840, 1080 }, { 1024, 768 }, { 800, 600 }, { 480, 640 } };
        for ( UInt32 i=0; i<sizeof( shapes ) / sizeof( shapes[ 0 ] ); ++i )
        {
            const CORE::CString file = CORE::CombinePath( shotDir.GetPath(), "ready_" + CORE::ToString( shapes[ i ][ 0 ] ) + ".png" );
            ASSERT_TRUE( CaptureState( "product-list", file, shapes[ i ][ 0 ], shapes[ i ][ 1 ] ) );
            ASSERT_TRUE( IsPngOfSize( file, shapes[ i ][ 0 ], shapes[ i ][ 1 ] ) );
        }
        // for people to look at
        const CORE::CString keep = CORE::GetEnv( "GUCEF_TEST_SHOT_DIR" );
        if ( !keep.IsNULLOrEmpty() )
        {
            const CORE::CString::StringVector& states = LAUNCHER::CLauncherCommandLine::GetShotStates();
            for ( size_t i=0; i<states.size(); ++i )
                CaptureState( states[ i ], CORE::CombinePath( keep, "launcher_" + states[ i ] + ".png" ), 1280, 720 );
            CaptureState( "product-list", CORE::CombinePath( keep, "launcher_ultrawide.png" ), 2560, 1080 );
            CaptureState( "downloading", CORE::CombinePath( keep, "launcher_superwide.png" ), 3840, 1080 );
            CaptureState( "ready", CORE::CombinePath( keep, "launcher_small.png" ), 800, 600 );
        }
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_LONG_TESTCASE( "Layout lint: the shell has no clipped text, overlap or other error in any state at the window sizes of a launcher" )
    try
    {
        GUCEF_TESTFW_SKIP_IF( !HaveGui(), "the font plugin or the null driver is not there" );
        LauncherRig::CScratchDir sharedArt( "LintArt" );
        ASSERT_TRUE( sharedArt.IsMounted() );
        CORE::CString problem;
        ASSERT_TRUE( LAUNCHER::CLauncherShots::WriteArt( VFS::CVfsGlobal::Instance()->GetVfs(), sharedArt.GetRoot(), problem ) );
        static const UInt32 sizes[][ 2 ] = { { 1280, 720 }, { 1920, 1080 }, { 2560, 1080 }, { 800, 600 } };
        const CORE::CString::StringVector& states = LAUNCHER::CLauncherCommandLine::GetShotStates();
        UInt32 errors = 0;
        UInt32 warnings = 0;
        UInt32 runs = 0;
        for ( size_t st=0; st<states.size(); ++st )
        {
            for ( UInt32 sz=0; sz<sizeof( sizes ) / sizeof( sizes[ 0 ] ); ++sz )
            {
                CShellFixture fixture( "LintShell", sizes[ sz ][ 0 ], sizes[ sz ][ 1 ], states[ st ].C_String(), sharedArt.GetRoot() );
                ASSERT_TRUE( fixture.ready );
                if ( !fixture.ready )
                    continue;
                fixture.Frames( 6 );
                // the news run on a timer: the lint looks at the card that is shown first, still
                GUI::CLayoutLintOptions options;
                GUI::TLayoutLintFindingVector findings;
                GUI::CLayoutLint lint;
                lint.Run( *fixture.Context(), options, findings );
                ++runs;
                for ( size_t f=0; f<findings.size(); ++f )
                {
                    if ( GUI::LAYOUTLINTSEVERITY_ERROR == findings[ f ].severity )
                    {
                        ++errors;
                        GUCEF_LOG( CORE::LOGLEVEL_CRITICAL, "LINTERROR " << states[ st ] << " " << sizes[ sz ][ 0 ] << "x" << sizes[ sz ][ 1 ] << ": " << findings[ f ].Describe() );
                    }
                    else
                    if ( GUI::LAYOUTLINTSEVERITY_WARNING == findings[ f ].severity )
                    {
                        if ( !IsIntendedLintWarning( findings[ f ] ) )
                        {
                            ++warnings;
                            GUCEF_LOG( CORE::LOGLEVEL_CRITICAL, "LINTWARNING " << states[ st ] << " " << sizes[ sz ][ 0 ] << "x" << sizes[ sz ][ 1 ] << ": " << findings[ f ].Describe() );
                        }
                    }
                }
            }
        }
        GUCEF_LOG( CORE::LOGLEVEL_CRITICAL, "LINTSUMMARY runs " << runs << " errors " << errors << " warnings " << warnings );
        ASSERT_TRUE( 48 == runs );
        ASSERT_TRUE( 0 == errors && 0 == warnings );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_LONG_TESTCASE( "Hero: the art is chosen for the shape of the panel, covers it, keeps the focal point and the safe area in view" )
    GUCEF_TESTFW_SKIP_BELOW_CPP( 201402L, "it needs imgpluginFreeImage, which is built with C++14 or later" );
    try
    {
        GUCEF_TESTFW_SKIP_IF( !HaveGui(), "the font plugin or the null driver is not there" );
        static const UInt32 shapes[][ 2 ] = { { 1280, 720 }, { 2560, 1080 }, { 3840, 1080 }, { 1024, 768 }, { 640, 640 } };
        for ( UInt32 i=0; i<sizeof( shapes ) / sizeof( shapes[ 0 ] ); ++i )
        {
            CShellFixture fixture( "HeroShape", shapes[ i ][ 0 ], shapes[ i ][ 1 ] );
            ASSERT_TRUE( fixture.ready );
            LAUNCHER::CHeroPanelForm& hero = fixture.shell->GetHeroPanel();
            ASSERT_TRUE( hero.IsHeroShown() && hero.IsLogoShown() );
            ASSERT_TRUE( "#E0603A" == hero.GetAccentColourText() );
            // the picture of the aspect nearest to the shape of the panel (not of the window: the rail and the bars take their share)
            const GUI::CRect& rect = fixture.shell->GetWidget( "HeroPlaceholder" )->GetRect();
            ASSERT_TRUE( rect.width > 0 && rect.height > 0 );
            PRODMAN::CContentProductArt art;
            PRODMAN::CContentHeroImage expected;
            ASSERT_TRUE( fixture.feed->GetProductArt( "night-run", art ) && art.FindNearestHero( (UInt32) rect.width, (UInt32) rect.height, expected ) );
            ASSERT_TRUE( hero.GetShownHeroPath() == fixture.art.GetRoot() + "/" + expected.GetPath() );
            const bool wide = 21 == expected.GetAspectWidth();
            Int32 x = 0, y = 0;
            UInt32 w = 0, h = 0;
            ASSERT_TRUE( hero.GetCrop( x, y, w, h ) && w > 0 && h > 0 );
            // the crop has the shape of the panel: it covers it and is not stretched
            const Float64 panelAspect = (Float64) rect.width / (Float64) rect.height;
            const Float64 cropAspect = (Float64) w / (Float64) h;
            ASSERT_TRUE( cropAspect > panelAspect * 0.98 && cropAspect < panelAspect * 1.02 );
            // the focal point (0.68, 0.40 of the picture) is inside the crop
            const UInt32 imageWidth = wide ? 2100 : 1600;
            const Int32 focalX = (Int32) ( imageWidth * 680 / 1000 );
            const Int32 focalY = (Int32) ( 900 * 400 / 1000 );
            ASSERT_TRUE( focalX >= x && focalX < x + (Int32) w && focalY >= y && focalY < y + (Int32) h );
            // the logo and the text are in the safe area, inside the panel
            Int32 sx = 0, sy = 0;
            UInt32 sw = 0, sh = 0;
            hero.GetSafeArea( sx, sy, sw, sh );
            ASSERT_TRUE( sw > 0 && sh > 0 && sx >= 0 && sy >= 0 && sx + (Int32) sw <= rect.width && sy + (Int32) sh <= rect.height );
        }
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Hero: a picture that is missing or cannot be decoded is skipped, the panel stays usable" )
    try
    {
        GUCEF_TESTFW_SKIP_IF( !HaveGui(), "the font plugin or the null driver is not there" );
        CShellFixture fixture( "HeroBroken", 1280, 720 );
        ASSERT_TRUE( fixture.ready );
        LauncherRig::CScratchDir broken( "HeroBrokenArt" );
        ASSERT_TRUE( broken.IsMounted() );
        // a file that says png and is not, and a file that is not there
        ASSERT_TRUE( broken.WriteFile( "bad/hero-16x9.png", "this is not a picture" ) );
        PRODMAN::CContentProductArt::TVector arts;
        LAUNCHER::CLauncherShots::MakeProductArt( arts );
        for ( size_t i=0; i<arts.size(); ++i )
        {
            PRODMAN::CContentHeroImage::TVector heroes = arts[ i ].GetHeroes();
            for ( size_t h=0; h<heroes.size(); ++h )
                heroes[ h ].SetPath( i == 0 ? CORE::CString( "bad/hero-16x9.png" ) : CORE::CString( "missing/hero.png" ) );
            arts[ i ].SetHeroes( heroes );
            arts[ i ].SetLogoPath( "missing/logo.png" );
        }
        LAUNCHER::CStaticContentFeed* staticFeed = GUCEF_NEW LAUNCHER::CStaticContentFeed();
        staticFeed->SetProducts( arts );
        PRODMAN::CContentFeedPtr feed( staticFeed );
        LAUNCHER::CHeroPanelForm& hero = fixture.shell->GetHeroPanel();
        const UInt32 skippedBefore = hero.GetSkippedImageCount();
        hero.SetArtBasePath( broken.GetRoot() );
        hero.SetContentFeed( feed );
        fixture.Frames( 4 );
        ASSERT_FALSE( hero.IsHeroShown() );
        ASSERT_FALSE( hero.IsLogoShown() );
        ASSERT_TRUE( hero.GetSkippedImageCount() > skippedBefore );
        // the name of the product is there instead of a logo, and the window still draws
        ASSERT_TRUE( "Night Run" == hero.GetNameText() );
        ASSERT_TRUE( !CaptureFrame( fixture.Context() ).IsNULL() );
        hero.SetContentFeed( PRODMAN::CContentFeedPtr() );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "News: the carousel shows the items, advances by itself, holds still in reduced motion and runs only the fixed set of actions" )
    try
    {
        GUCEF_TESTFW_SKIP_IF( !HaveGui(), "the font plugin or the null driver is not there" );
        CShellFixture fixture( "News", 1920, 1080 );
        ASSERT_TRUE( fixture.ready );
        LAUNCHER::CNewsCarouselForm& news = fixture.shell->GetNewsForm();
        ASSERT_TRUE( 3 == news.GetItemCount() && !news.IsEmptyStateShown() );
        ASSERT_TRUE( "launch" == news.GetActiveItemId() );
        ASSERT_TRUE( fixture.shell->IsNewsAreaShown() );

        // the advance: every interval to the next card, not in reduced motion
        news.SetReducedMotion( false );
        news.SetAdvanceIntervalMs( 100 );
        fixture.Frames( 40, 16 );
        ASSERT_TRUE( "launch" != news.GetActiveItemId() );
        news.SetReducedMotion( true );
        fixture.Frames( 10, 16 );
        const CORE::CString held = news.GetActiveItemId();
        fixture.Frames( 80, 16 );
        ASSERT_TRUE( held == news.GetActiveItemId() );
        ASSERT_TRUE( news.GetCarousel()->IsMotionReduced() );

        // the actions go to the handler, the fixed set only
        CRecordingNewsHandler handler;
        LAUNCHER::CNewsActionRunner runner( &handler );
        news.SetActionRunner( &runner );
        CORE::CString reason;
        ASSERT_TRUE( news.InvokeAction( "launch", reason ) && "install:night-run-frontier" == handler.calls.back() );
        ASSERT_TRUE( news.InvokeAction( "notes", reason ) && "notes:night-run" == handler.calls.back() );
        ASSERT_TRUE( news.InvokeAction( "event", reason ) && "select:iron-harbor" == handler.calls.back() );
        ASSERT_FALSE( news.InvokeAction( "no-such-item", reason ) );

        // an item with an action that is not in the set, or a link that is not a web link, is refused and calls nothing
        PRODMAN::CResolvedNewsItem::TVector items;
        PRODMAN::CResolvedNewsItem run;
        run.SetId( "run" );
        run.SetTitle( "Run" );
        run.SetActionKind( "run-command" );
        run.SetActionTarget( "/bin/sh" );
        items.push_back( run );
        PRODMAN::CResolvedNewsItem file;
        file.SetId( "file" );
        file.SetTitle( "File" );
        file.SetActionKind( "open-url" );
        file.SetActionTarget( "file:///etc/passwd" );
        items.push_back( file );
        PRODMAN::CResolvedNewsItem web;
        web.SetId( "web" );
        web.SetTitle( "Web" );
        web.SetActionKind( "open-url" );
        web.SetActionTarget( "https://example.org/news" );
        items.push_back( web );
        news.SetItems( items );
        fixture.Frames( 4 );
        const size_t calls = handler.calls.size();
        CORE::CString::StringVector refusals;
        CEventCount refused( &news, LAUNCHER::CNewsCarouselForm::ActionRefusedEvent );
        ASSERT_FALSE( news.InvokeAction( "run", reason ) );
        ASSERT_FALSE( news.InvokeAction( "file", reason ) );
        ASSERT_TRUE( 2 == refused.count && calls == handler.calls.size() );
        ASSERT_TRUE( news.InvokeAction( "web", reason ) && "url:https://example.org/news" == handler.calls.back() );
        // without a runner every action is refused
        news.SetActionRunner( GUCEF_NULL );
        ASSERT_FALSE( news.InvokeAction( "web", reason ) );

        // no news: the line that says so
        news.SetItems( PRODMAN::CResolvedNewsItem::TVector() );
        ASSERT_TRUE( 0 == news.GetItemCount() && news.IsEmptyStateShown() );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "News: the button on a card reaches the runner, with the mouse and with the keyboard" )
    try
    {
        GUCEF_TESTFW_SKIP_IF( !HaveGui(), "the font plugin or the null driver is not there" );
        CShellFixture fixture( "NewsButton", 1920, 1080 );
        ASSERT_TRUE( fixture.ready );
        LAUNCHER::CNewsCarouselForm& news = fixture.shell->GetNewsForm();
        CRecordingNewsHandler handler;
        LAUNCHER::CNewsActionRunner runner( &handler );
        news.SetActionRunner( &runner );
        news.SetReducedMotion( true );
        fixture.Frames( 6 );
        GUI::CWidget* card = news.GetCarousel()->GetSlideWidget( 0 );
        ASSERT_TRUE( GUCEF_NULL != card );
        // the click: the middle of the button of the card that is shown
        GUI::CWidget* action = card->GetChildWidget( "Action" );
        ASSERT_TRUE( GUCEF_NULL != action );
        ASSERT_TRUE( action->IsFocusable() );
        ClickWidget( fixture.Context(), action );
        fixture.Frames( 2 );
        ASSERT_TRUE( 1 == handler.calls.size() && "install:night-run-frontier" == handler.calls[ 0 ] );
        // the keyboard: focus and Enter
        fixture.Context()->SetFocus( action );
        fixture.Context()->InjectNavigation( GUI::NAVIGATION_ACCEPT );
        fixture.Frames( 2 );
        ASSERT_TRUE( 2 == handler.calls.size() );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Rail: the product the player chooses is the one the hero, the status and the button show" )
    try
    {
        GUCEF_TESTFW_SKIP_IF( !HaveGui(), "the font plugin or the null driver is not there" );
        CShellFixture fixture( "Rail", 1280, 720 );
        ASSERT_TRUE( fixture.ready );
        LAUNCHER::CLauncherShellForm& shell = *fixture.shell;
        ASSERT_TRUE( "night-run" == shell.GetSelectedProductId() );
        ASSERT_TRUE( 4 == shell.GetProductList().GetProductCount() );
        CEventCount selected( &shell, LAUNCHER::CLauncherShellForm::ProductSelectedEvent );
        ASSERT_TRUE( shell.SelectProduct( "sky-forge" ) );
        fixture.Frames( 3 );
        ASSERT_TRUE( "sky-forge" == shell.GetSelectedProductId() && "sky-forge" == shell.GetHeroPanel().GetProductId() );
        ASSERT_TRUE( "Sky Forge" == shell.GetHeroPanel().GetNameText() || shell.GetHeroPanel().IsLogoShown() );
        ASSERT_TRUE( "Update" == shell.GetActionForm().GetButtonText() );
        ASSERT_TRUE( "#58C078" == shell.GetHeroPanel().GetAccentColourText() );
        ASSERT_TRUE( 1 == selected.count );
        // a click on a row of the rail
        GUI::CWidget* row = shell.GetProductList().GetRowWidget( "iron-harbor" );
        ASSERT_TRUE( GUCEF_NULL != row );
        ClickWidget( fixture.Context(), row );
        fixture.Frames( 3 );
        ASSERT_TRUE( "iron-harbor" == shell.GetSelectedProductId() && "Play" == shell.GetActionForm().GetButtonText() );
        ASSERT_FALSE( shell.SelectProduct( "no-such-product" ) );
        ASSERT_TRUE( "iron-harbor" == shell.GetSelectedProductId() );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Options: verify and repair, show folder and uninstall, offered by the state of the product" )
    try
    {
        GUCEF_TESTFW_SKIP_IF( !HaveGui(), "the font plugin or the null driver is not there" );
        CShellFixture fixture( "Gear", 1280, 720 );
        ASSERT_TRUE( fixture.ready );
        LAUNCHER::CLauncherShellForm& shell = *fixture.shell;
        CRecordingSink sink;
        shell.SetActionSink( &sink );
        CEventCount uninstalls( &shell, LAUNCHER::CLauncherShellForm::GearActionRequestedEvent );

        ASSERT_TRUE( shell.IsGearActionAvailable( LAUNCHER::CLauncherShellForm::GEAR_VERIFY_REPAIR ) );
        ASSERT_TRUE( shell.IsGearActionAvailable( LAUNCHER::CLauncherShellForm::GEAR_UNINSTALL ) );
        CORE::CString reason;
        ASSERT_TRUE( shell.InvokeGearAction( LAUNCHER::CLauncherShellForm::GEAR_VERIFY_REPAIR, reason ) );
        ASSERT_TRUE( 1 == sink.invoked.size() && ( "night-run:" + CORE::ToString( (Int32) TStatus::PRODUCTACTION_REPAIR ) ) == sink.invoked[ 0 ] );
        ASSERT_TRUE( shell.InvokeGearAction( LAUNCHER::CLauncherShellForm::GEAR_SHOW_FOLDER, reason ) && 1 == sink.folders );
        ASSERT_TRUE( shell.InvokeGearAction( LAUNCHER::CLauncherShellForm::GEAR_UNINSTALL, reason ) && 1 == uninstalls.count );

        // the menu is made of the three, the one that is not offered is disabled
        ASSERT_TRUE( shell.ShowGearMenu() );
        GUI::CPopupMenu* menu = shell.GetGearMenu();
        ASSERT_TRUE( GUCEF_NULL != menu && 3 == menu->GetItems().size() && menu->IsItemSelectable( 0 ) && menu->IsItemSelectable( 2 ) );
        menu->Close();

        // a product that is not installed offers none of them; one that a store manages cannot be uninstalled by the launcher
        ASSERT_TRUE( shell.SelectProduct( "night-run-frontier" ) );
        ASSERT_FALSE( shell.IsGearActionAvailable( LAUNCHER::CLauncherShellForm::GEAR_UNINSTALL ) || shell.IsGearActionAvailable( LAUNCHER::CLauncherShellForm::GEAR_VERIFY_REPAIR ) );
        ASSERT_FALSE( shell.InvokeGearAction( LAUNCHER::CLauncherShellForm::GEAR_UNINSTALL, reason ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Store-managed: the badge says which store manages the product and the options leave the uninstall to the store" )
    try
    {
        GUCEF_TESTFW_SKIP_IF( !HaveGui(), "the font plugin or the null driver is not there" );
        CShellFixture fixture( "StoreShell", 1280, 720, "store-managed" );
        ASSERT_TRUE( fixture.ready );
        LAUNCHER::CLauncherShellForm& shell = *fixture.shell;
        ASSERT_TRUE( "Managed by Example Store" == shell.GetHeroPanel().GetBadgeText() );
        ASSERT_FALSE( shell.IsGearActionAvailable( LAUNCHER::CLauncherShellForm::GEAR_UNINSTALL ) );
        ASSERT_TRUE( shell.IsGearActionAvailable( LAUNCHER::CLauncherShellForm::GEAR_VERIFY_REPAIR ) );
        // a product the store does not manage has no badge
        ASSERT_TRUE( shell.SelectProduct( "iron-harbor" ) );
        fixture.Frames( 2 );
        ASSERT_TRUE( shell.GetHeroPanel().GetBadgeText().IsNULLOrEmpty() );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Update of the launcher: the strip says what the update is doing and asks Update now or Later" )
    try
    {
        GUCEF_TESTFW_SKIP_IF( !HaveGui(), "the font plugin or the null driver is not there" );
        CShellFixture fixture( "SelfStrip", 1280, 720 );
        ASSERT_TRUE( fixture.ready );
        LAUNCHER::CLauncherShellForm& shell = *fixture.shell;
        ASSERT_TRUE( shell.GetWidgetText( "SelfUpdateText" ).IsNULLOrEmpty() );
        shell.SetSelfUpdate( LAUNCHER::CLauncherShellForm::SELFUPDATEVIEW_STAGED, "0.3.0" );
        ASSERT_TRUE( shell.GetWidgetText( "SelfUpdateText" ).HasSubstr( "0.3.0", true ) >= 0 && shell.IsWidgetShown( "SelfUpdateApply" ) && shell.IsWidgetShown( "SelfUpdateLater" ) );
        CEventCount apply( &shell, LAUNCHER::CLauncherShellForm::SelfUpdateApplyRequestedEvent );
        GUI::CWidget* button = shell.GetWidget( "SelfUpdateApply" );
        ASSERT_TRUE( GUCEF_NULL != button );
        ClickWidget( fixture.Context(), button );
        fixture.Frames( 2 );
        ASSERT_TRUE( 1 == apply.count );
        // later hides the strip
        ClickWidget( fixture.Context(), shell.GetWidget( "SelfUpdateLater" ) );
        fixture.Frames( 2 );
        ASSERT_TRUE( LAUNCHER::CLauncherShellForm::SELFUPDATEVIEW_HIDDEN == shell.GetSelfUpdateView() && !shell.IsWidgetShown( "SelfUpdateText" ) );
        // a failure says why, a store says who updates the launcher
        shell.SetSelfUpdate( LAUNCHER::CLauncherShellForm::SELFUPDATEVIEW_FAILED, "no space left" );
        ASSERT_TRUE( shell.GetWidgetText( "SelfUpdateText" ).HasSubstr( "no space left", true ) >= 0 && !shell.IsWidgetShown( "SelfUpdateApply" ) );
        shell.SetSelfUpdate( LAUNCHER::CLauncherShellForm::SELFUPDATEVIEW_STORE, "Fake Store" );
        ASSERT_TRUE( shell.GetWidgetText( "SelfUpdateText" ).HasSubstr( "Fake Store", true ) >= 0 && !shell.IsWidgetShown( "SelfUpdateApply" ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_LONG_TESTCASE( "States: loading, offline and a failed catalogue say why the window is as it is" )
    try
    {
        GUCEF_TESTFW_SKIP_IF( !HaveGui(), "the font plugin or the null driver is not there" );
        {
            CShellFixture fixture( "StateLoading", 1280, 720, "loading" );
            ASSERT_TRUE( fixture.ready );
            ASSERT_TRUE( fixture.shell->IsLoading() && "Loading the products" == fixture.shell->GetHeroPanel().GetNoticeText() );
            ASSERT_FALSE( fixture.shell->IsNewsAreaShown() );
            ASSERT_FALSE( fixture.shell->GetWidget( "OptionsButton" )->GetBoolProperty( GUI::EWidgetProperty_Enabled ) );
            fixture.shell->SetLoading( false );
            fixture.shell->SetCatalogueError( "the catalogue is not reachable" );
            ASSERT_TRUE( fixture.shell->GetHeroPanel().GetNoticeText().HasSubstr( "not reachable", true ) >= 0 );
        }
        {
            CShellFixture fixture( "StateOffline", 1280, 720, "offline" );
            ASSERT_TRUE( fixture.ready );
            ASSERT_TRUE( fixture.shell->IsOffline() && fixture.shell->GetHeroPanel().GetNoticeText().HasSubstr( "Offline", true ) >= 0 );
            // the products of the last known state are still there, and Play too
            ASSERT_TRUE( 4 == fixture.shell->GetProductList().GetProductCount() && "Play" == fixture.shell->GetActionForm().GetButtonText() );
            ASSERT_TRUE( "Offline" == fixture.shell->GetWidgetText( "ConnectionLabel" ) );
        }
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Downloads: the panel lists the transfers through the queue model" )
    try
    {
        GUCEF_TESTFW_SKIP_IF( !HaveGui(), "the font plugin or the null driver is not there" );
        CShellFixture fixture( "Downloads", 1280, 720, "downloading" );
        ASSERT_TRUE( fixture.ready );
        LAUNCHER::CLauncherShellForm& shell = *fixture.shell;
        ASSERT_TRUE( shell.AreDownloadsShown() && shell.IsWidgetShown( "DownloadsPanel" ) );
        shell.GetQueueForm().Refresh();
        ASSERT_TRUE( 1 == shell.GetQueueForm().GetEntryCount() && "night-run" == shell.GetQueueForm().GetEntry( 0 ).id );
        CEventCount toggled( &shell, LAUNCHER::CLauncherShellForm::DownloadsToggledEvent );
        ClickWidget( fixture.Context(), shell.GetWidget( "DownloadsButton" ) );
        fixture.Frames( 2 );
        ASSERT_TRUE( !shell.AreDownloadsShown() && 1 == toggled.count );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_LONG_TESTCASE( "Window: a narrow window gives the news up for the text of the hero, a wide one has both" )
    GUCEF_TESTFW_SKIP_BELOW_CPP( 201402L, "it needs imgpluginFreeImage, which is built with C++14 or later" );
    try
    {
        GUCEF_TESTFW_SKIP_IF( !HaveGui(), "the font plugin or the null driver is not there" );
        {
            CShellFixture narrow( "WindowNarrow", 800, 600 );
            ASSERT_TRUE( narrow.ready );
            ASSERT_FALSE( narrow.shell->IsNewsAreaShown() );
            ASSERT_TRUE( narrow.shell->GetHeroPanel().IsHeroShown() );
        }
        {
            CShellFixture wide( "WindowWide", 2560, 1080 );
            ASSERT_TRUE( wide.ready );
            ASSERT_TRUE( wide.shell->IsNewsAreaShown() );
        }
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Keyboard and controller: every button is focusable, Enter presses the focused one and navigation moves between them" )
    try
    {
        GUCEF_TESTFW_SKIP_IF( !HaveGui(), "the font plugin or the null driver is not there" );
        CShellFixture fixture( "Keyboard", 1280, 720 );
        ASSERT_TRUE( fixture.ready );
        LAUNCHER::CLauncherShellForm& shell = *fixture.shell;
        static const char* const buttons[] = { "DownloadsButton", "SettingsButton", "OptionsButton" };
        for ( UInt32 i=0; i<sizeof( buttons ) / sizeof( buttons[ 0 ] ); ++i )
        {
            GUI::CWidget* button = shell.GetWidget( buttons[ i ] );
            ASSERT_TRUE( GUCEF_NULL != button && button->IsFocusable() );
        }
        ASSERT_TRUE( shell.GetActionForm().GetButton()->IsFocusable() );
        ASSERT_TRUE( 0 != shell.GetProductList().GetRowWidget( "night-run" ) && shell.GetProductList().GetRowWidget( "night-run" )->IsFocusable() );

        // the accept key (Enter, the A button) on the focused button
        CEventCount settings( &shell, LAUNCHER::CLauncherShellForm::SettingsRequestedEvent );
        fixture.Context()->SetFocus( shell.GetWidget( "SettingsButton" ) );
        fixture.Context()->InjectNavigation( GUI::NAVIGATION_ACCEPT );
        fixture.Frames( 2 );
        ASSERT_TRUE( 1 == settings.count );

        // the navigation reaches more than one control: next moves the focus on
        GUI::CWidget* first = fixture.Context()->GetFocus();
        GUCEF::map< GUI::CWidget*, bool > visited;
        for ( UInt32 i=0; i<12; ++i )
        {
            fixture.Context()->InjectNavigation( GUI::NAVIGATION_NEXT );
            fixture.Frames( 1 );
            if ( GUCEF_NULL != fixture.Context()->GetFocus() )
                visited[ fixture.Context()->GetFocus() ] = true;
        }
        ASSERT_TRUE( visited.size() >= 5 );
        (void) first;
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Language: the texts of the window follow the language of the localisation, at once" )
    try
    {
        GUCEF_TESTFW_SKIP_IF( !HaveGui(), "the font plugin or the null driver is not there" );
        CShellFixture fixture( "Language", 1280, 720 );
        ASSERT_TRUE( fixture.ready );
        GUI::CLocalizedStrings& strings = GUI::CGuiGlobal::Instance()->GetLocalizedStrings();
        const CORE::CString before = strings.GetLanguage();
        ASSERT_TRUE( "Settings" == fixture.shell->GetWidgetText( "SettingsButton" ) && "Downloads" == fixture.shell->GetWidgetText( "DownloadsButton" ) );
        strings.SetText( "xx", LAUNCHER::CLauncherTexts::GetKey( LAUNCHER::CLauncherTexts::TEXT_SETTINGS ), "Einstellungen" );
        strings.SetText( "xx", LAUNCHER::CLauncherTexts::GetKey( LAUNCHER::CLauncherTexts::TEXT_DOWNLOADS ), "Heruntergeladenes" );
        strings.SetLanguage( "xx" );
        fixture.Frames( 2 );
        ASSERT_TRUE( "Einstellungen" == fixture.shell->GetWidgetText( "SettingsButton" ) && "Heruntergeladenes" == fixture.shell->GetWidgetText( "DownloadsButton" ) );
        // what the language has no text for falls back to English
        ASSERT_TRUE( "Options" == fixture.shell->GetWidgetText( "OptionsButton" ) );
        strings.SetLanguage( before.IsNULLOrEmpty() ? CORE::CString( "en" ) : before );
        fixture.Frames( 2 );
        ASSERT_TRUE( "Settings" == fixture.shell->GetWidgetText( "SettingsButton" ) );
        strings.ClearLoadedTexts();
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}
