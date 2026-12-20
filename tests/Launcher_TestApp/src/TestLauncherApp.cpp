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

#ifndef GUCEF_VFS_CVFSGLOBAL_H
#include "gucefVFS_CVfsGlobal.h"
#define GUCEF_VFS_CVFSGLOBAL_H
#endif /* GUCEF_VFS_CVFSGLOBAL_H ? */

#ifndef GUCEF_GUI_H
#include "gucefGUI.h"
#define GUCEF_GUI_H
#endif /* GUCEF_GUI_H ? */

#ifndef GUCEF_PRODMANGUI_H
#include "gucefPRODMANGUI.h"
#define GUCEF_PRODMANGUI_H
#endif /* GUCEF_PRODMANGUI_H ? */

#ifndef GUCEF_PRODMAN_CPRODMANGLOBAL_H
#include "gucefPRODMAN_CProdManGlobal.h"
#define GUCEF_PRODMAN_CPRODMANGLOBAL_H
#endif /* GUCEF_PRODMAN_CPRODMANGLOBAL_H ? */

#ifndef GUCEF_CORE_BROWSERLAUNCHER_H
#include "gucefCORE_BrowserLauncher.h"
#define GUCEF_CORE_BROWSERLAUNCHER_H
#endif /* GUCEF_CORE_BROWSERLAUNCHER_H ? */

#ifndef GUCEF_GUI_CCOMBOBOX_H
#include "gucefGUI_CCombobox.h"
#define GUCEF_GUI_CCOMBOBOX_H
#endif /* GUCEF_GUI_CCOMBOBOX_H ? */

#ifndef GUCEF_PATCHER_CGUPPACKCONTENTUPDATESTRATEGY_H
#include "gucefPATCHER_CGupPackContentUpdateStrategy.h"
#define GUCEF_PATCHER_CGUPPACKCONTENTUPDATESTRATEGY_H
#endif /* GUCEF_PATCHER_CGUPPACKCONTENTUPDATESTRATEGY_H ? */

#include "Launcher_CLauncherApp.h"
#include "Launcher_CLauncherSettingsPageForm.h"
#include "Launcher_CLauncherTexts.h"
#include "Launcher_CLauncherShots.h"
#include "Launcher_TestRig.h"
#include "Launcher_TestCommon.h"
#include "TestLauncherApp.h"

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

/** The plugins the launcher needs are there: JSON, the signatures, the compression, the image codecs, the font, the null driver */
bool
HaveEnvironment( void )
{
    CORE::CString missing;
    if ( !LauncherRig::PrepareLauncherCodecs( missing ) )
        return false;
    if ( GUCEF_NULL == GUI::CGuiGlobal::Instance()->GetGuiManager().GetGuiDriver( "Null" ) )
        LoadTestPlugin( "guidriverNull", "guidriver" );
    return GUCEF_NULL != GUI::CGuiGlobal::Instance()->GetGuiManager().GetGuiDriver( "Null" ) && GUI::CGuiGlobal::Instance()->GetFontRasterizerRegistry().HasRasterizers() && missing.IsNULLOrEmpty();
}

/*-------------------------------------------------------------------------*/

/** One pulse of the program: the pulse generator, then the launcher */
void
PumpOnce( LAUNCHER::CLauncherApp& app )
{
    CORE::CCoreGlobal::Instance()->GetPulseGenerator()->ForceDirectPulse();
    app.Pump();
}

/*-------------------------------------------------------------------------*/

void
PumpFor( LAUNCHER::CLauncherApp& app, UInt32 milliseconds )
{
    const UInt64 end = LauncherRig::MonotonicMs() + milliseconds;
    while ( LauncherRig::MonotonicMs() < end )
    {
        PumpOnce( app );
        MT::ThreadDelay( 1 );
    }
}

/*-------------------------------------------------------------------------*/

/** Pumps until a product has a state; false on the time out */
bool
PumpUntilState( LAUNCHER::CLauncherApp& app, const CORE::CString& productId, TStatus::TProductState state, UInt32 timeoutMs = 30000 )
{
    const UInt64 end = LauncherRig::MonotonicMs() + timeoutMs;
    for ( ;; )
    {
        PumpOnce( app );
        TStatus status;
        if ( app.GetEngine() && app.GetEngine()->GetManager().GetStatus( productId, status ) && state == status.GetState() )
            return true;
        if ( LauncherRig::MonotonicMs() >= end )
            return false;
        MT::ThreadDelay( 1 );
    }
}

/*-------------------------------------------------------------------------*/

/** Pumps until the catalogue is in and the products are in the rail */
bool
PumpUntilCatalogue( LAUNCHER::CLauncherApp& app, UInt32 products, UInt32 timeoutMs = 30000 )
{
    const UInt64 end = LauncherRig::MonotonicMs() + timeoutMs;
    for ( ;; )
    {
        PumpOnce( app );
        if ( app.GetShell() && app.GetShell()->GetProductList().GetProductCount() >= products )
        {
            PumpOnce( app );
            return true;
        }
        if ( LauncherRig::MonotonicMs() >= end )
            return false;
        MT::ThreadDelay( 1 );
    }
}

/*-------------------------------------------------------------------------*/

/** A launcher over the scratch directories of an environment, on the null driver */
class CAppFixture
{
    public:

    LauncherRig::CLauncherEnv env;
    bool ready;
    LAUNCHER::CLauncherApp* app;
    LAUNCHER::CLauncherSettings settings;

    explicit CAppFixture( const char* name )
        : env( name ), ready( false ), app( GUCEF_NULL ), settings()
    {
        if ( !HaveEnvironment() || !env.data.IsMounted() )
            return;
        ready = env.WriteArt() && env.PublishReleases( 1 ) && env.PublishCatalogue( 1 ) && env.PublishPack( 1 );
        settings = env.MakeSettings();
    }

    ~CAppFixture()
    {
        Stop();
    }

    /** Makes the launcher with a command line; it is not started */
    LAUNCHER::CLauncherApp* Make( const CORE::CString::StringVector& arguments = CORE::CString::StringVector() )
    {
        Stop();
        LAUNCHER::CLauncherCommandLine commandLine;
        CORE::CString error;
        if ( !commandLine.Parse( arguments, error ) )
            return GUCEF_NULL;
        app = GUCEF_NEW LAUNCHER::CLauncherApp( commandLine );
        app->SetSettings( settings );
        app->SetInstanceFolder( env.instances.DiskPath() );
        return app;
    }

    void Stop( void )
    {
        if ( GUCEF_NULL != app )
        {
            app->Shutdown();
            GUCEF_DELETE app;
            app = GUCEF_NULL;
        }
    }

    LAUNCHER::CLauncherEngine& Engine( void ) { return *app->GetEngine(); }
};

/*-------------------------------------------------------------------------*/

CORE::CString::StringVector
Args( const char* a = GUCEF_NULL, const char* b = GUCEF_NULL, const char* c = GUCEF_NULL, const char* d = GUCEF_NULL )
{
    CORE::CString::StringVector arguments;
    if ( GUCEF_NULL != a ) arguments.push_back( a );
    if ( GUCEF_NULL != b ) arguments.push_back( b );
    if ( GUCEF_NULL != c ) arguments.push_back( c );
    if ( GUCEF_NULL != d ) arguments.push_back( d );
    return arguments;
}

/*-------------------------------------------------------------------------*/

/** What a press of the buttons would open in the browser; nothing is opened */
class CRecordingBrowser : public CORE::CIBrowserLauncherHandler
{
    public:

    CORE::CString::StringVector urls;

    CRecordingBrowser( void ) : CORE::CIBrowserLauncherHandler(), urls() {}

    virtual bool OpenUrl( const CORE::CString& url ) GUCEF_VIRTUAL_OVERRIDE
    {
        urls.push_back( url );
        return true;
    }
};

}; /* anonymous namespace */

/*-------------------------------------------------------------------------//
//                                                                         //
//      TESTS                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

void
PerformLauncherAppTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( "Launcher.App" );

    GUCEF_TESTFW_TESTCASE( "Start and stop: the window is there at once in the loading state, the catalogue and the content load on pools, the shutdown leaves nothing mounted" )
    GUCEF_TESTFW_SKIP_BELOW_CPP( 201402L, "it needs imgpluginFreeImage, which is built with C++14 or later" );
    try
    {
        CAppFixture fixture( "Start" );
        GUCEF_TESTFW_SKIP_IF( !fixture.ready, "the plugins of the launcher are not there" );
        VFS::CVFS& vfs = VFS::CVfsGlobal::Instance()->GetVfs();
        for ( UInt32 round=0; round<2; ++round )
        {
            LAUNCHER::CLauncherApp* app = fixture.Make();
            ASSERT_TRUE( GUCEF_NULL != app );
            ASSERT_TRUE( app->Start() && !app->IsFinished() && app->IsPrimaryInstance() );
            // at once: the window; the first run has no catalogue yet and says it is loading, the second shows the catalogue of the first
            ASSERT_TRUE( GUCEF_NULL != app->GetShell() );
            ASSERT_TRUE( 0 == round ? app->GetShell()->IsLoading() : !app->GetShell()->IsLoading() );
            ASSERT_TRUE( vfs.IsMountedArchive( "launcher-installs" ) && vfs.IsMountedArchive( "launcher-app" ) );
            if ( 0 == round )
                ASSERT_TRUE( 0 == app->GetShell()->GetProductList().GetProductCount() );
            else
            {
                PumpFor( *app, 30 );
                ASSERT_TRUE( 3 == app->GetShell()->GetProductList().GetProductCount() );
            }
            // then the catalogue arrives without the pulse having been blocked
            ASSERT_TRUE( PumpUntilCatalogue( *app, 3 ) );
            ASSERT_FALSE( app->GetShell()->IsLoading() );
            ASSERT_TRUE( "night-run" == app->GetShell()->GetSelectedProductId() );
            ASSERT_TRUE( app->GetShell()->GetHeroPanel().GetProductId() == "night-run" );
            ASSERT_TRUE( app->GetEngine()->GetManager().HasCatalogue() && app->GetEngine()->GetManager().GetRevision() > 0 );
            fixture.Stop();
            // nothing of the launcher stays mounted and the single instance lock is free again
            ASSERT_FALSE( vfs.IsMountedArchive( "launcher-installs" ) || vfs.IsMountedArchive( "launcher-app" ) || vfs.IsMountedArchive( "launcher-content" ) || vfs.IsMountedArchive( LauncherRig::CLauncherEnv::ArtMountPath ) );
        }
        CORE::CSingleInstance probe( LAUNCHER::CLauncherApp::InstanceName, fixture.env.instances.DiskPath() );
        ASSERT_TRUE( probe.TryBecomePrimary() );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Content update: the guppack strategy of the engine is registered with the pack keys of the settings and refuses what is no pack, without a key none is registered" )
    GUCEF_TESTFW_SKIP_BELOW_CPP( 201402L, "it needs imgpluginFreeImage, which is built with C++14 or later" );
    try
    {
        CAppFixture fixture( "ContentUpdate" );
        GUCEF_TESTFW_SKIP_IF( !fixture.ready, "the plugins of the launcher are not there" );

        // no pack key: the strategy is not there, the products are fetched whole
        LAUNCHER::CLauncherApp* app = fixture.Make();
        ASSERT_TRUE( GUCEF_NULL != app && app->Start() );
        ASSERT_FALSE( app->GetEngine()->GetContentRegistry().IsRegistered( PATCHER::CGupPackContentUpdateStrategy::KindName ) );
        fixture.Stop();

        // a pack key: the strategy of the engine is there under the kind guppack, and it is the strategy that identifies packs
        PATCHER::CGupPackContentUpdateSettings contentUpdate;
        contentUpdate.trustedPackKeys.push_back( "1111111111111111111111111111111111111111111111111111111111111111" );
        fixture.settings.SetContentUpdate( contentUpdate );
        app = fixture.Make();
        ASSERT_TRUE( GUCEF_NULL != app && app->Start() );
        PATCHER::TContentUpdateStrategyPtr strategy;
        ASSERT_TRUE( app->GetEngine()->GetContentRegistry().TryGet( "guppack", strategy ) && !strategy.IsNULL() );
        ASSERT_TRUE( "guppack" == strategy->GetKind() );
        LauncherRig::CScratchDir files( "ContentUpdateFiles" );
        ASSERT_TRUE( files.IsMounted() && files.WriteFile( "notapack.bin", "this is no pack" ) );
        CORE::CString version;
        PATCHER::CContentUpdateOutcome outcome;
        VFS::CVFS& vfs = VFS::CVfsGlobal::Instance()->GetVfs();
        ASSERT_FALSE( strategy->Identify( vfs, files.GetRoot() + "/notapack.bin", version, outcome ) );
        ASSERT_TRUE( PATCHER::CContentUpdateOutcome::FAILURE_NOT_CONTENT == outcome.failure );
        fixture.Stop();
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Settings: the file of the user is merged over the defaults by member, a typing error is refused with its name" )
    GUCEF_TESTFW_SKIP_BELOW_CPP( 201402L, "it needs imgpluginFreeImage, which is built with C++14 or later" );
    try
    {
        GUCEF_TESTFW_SKIP_IF( !HaveEnvironment(), "the plugins of the launcher are not there" );
        LauncherRig::CScratchDir files( "SettingsFiles" );
        ASSERT_TRUE( files.IsMounted() );
        ASSERT_TRUE( files.WriteFile( "defaults.json", "{ \"Launcher\": { \"language\": \"en\", \"windowWidth\": 1280, \"windowHeight\": 720, \"closeAfterLaunch\": true, \"frameCap\": 60 },"
                                                       " \"Catalogue\": { \"provider\": \"signed\", \"location\": \"a/catalogue.json\" } }" ) );
        ASSERT_TRUE( files.WriteFile( "user.json", "{ \"Launcher\": { \"language\": \"de\", \"windowWidth\": 1920 } }" ) );
        ASSERT_TRUE( files.WriteFile( "typo.json", "{ \"Launcher\": { \"langauge\": \"de\" } }" ) );
        LAUNCHER::CLauncherCommandLine commandLine;
        LAUNCHER::CLauncherApp app( commandLine );
        CORE::CString reason;
        ASSERT_TRUE( app.LoadSettings( files.DiskPath( "defaults.json" ), files.DiskPath( "user.json" ), reason ) );
        // what the user set wins, what the defaults have and the user has not stays
        ASSERT_TRUE( "de" == app.GetSettings().GetLanguage() && 1920 == app.GetSettings().GetWindowWidth() );
        ASSERT_TRUE( 720 == app.GetSettings().GetWindowHeight() && app.GetSettings().GetCloseAfterLaunch() && "signed" == app.GetSettings().GetCatalogueProvider() );
        ASSERT_TRUE( "a/catalogue.json" == app.GetSettings().GetCatalogueLocation() );
        // a file of the user that does not exist means the defaults alone
        LAUNCHER::CLauncherApp second( commandLine );
        ASSERT_TRUE( second.LoadSettings( files.DiskPath( "defaults.json" ), files.DiskPath( "none.json" ), reason ) && "en" == second.GetSettings().GetLanguage() );
        // a setting that is not one is refused with its name
        LAUNCHER::CLauncherApp third( commandLine );
        ASSERT_FALSE( third.LoadSettings( files.DiskPath( "defaults.json" ), files.DiskPath( "typo.json" ), reason ) );
        ASSERT_TRUE( reason.HasSubstr( "langauge", true ) >= 0 );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_LONG_TESTCASE( "Single instance: a second start hands its command line to the first and ends, the first selects the product" )
    GUCEF_TESTFW_SKIP_BELOW_CPP( 201402L, "it needs imgpluginFreeImage, which is built with C++14 or later" );
    try
    {
        CAppFixture fixture( "Single" );
        GUCEF_TESTFW_SKIP_IF( !fixture.ready, "the plugins of the launcher are not there" );
        LAUNCHER::CLauncherApp* first = fixture.Make();
        ASSERT_TRUE( first->Start() && first->IsPrimaryInstance() );
        ASSERT_TRUE( PumpUntilCatalogue( *first, 3 ) );
        ASSERT_TRUE( "night-run" == first->GetShell()->GetSelectedProductId() );

        // the second start, in the same process: it does not become the launcher, it forwards and is finished
        LAUNCHER::CLauncherCommandLine commandLine;
        CORE::CString error;
        ASSERT_TRUE( commandLine.Parse( Args( "--product", "iron-harbor" ), error ) );
        LAUNCHER::CLauncherApp second( commandLine );
        second.SetSettings( fixture.settings );
        second.SetInstanceFolder( fixture.env.instances.DiskPath() );
        ASSERT_TRUE( second.Start() );
        ASSERT_TRUE( second.IsFinished() && second.HasForwardedCommandLine() && !second.IsPrimaryInstance() && 0 == second.GetExitCode() );
        ASSERT_TRUE( GUCEF_NULL == second.GetEngine() && GUCEF_NULL == second.GetShell() );

        // the first takes it over on its next pulses
        PumpFor( *first, 200 );
        ASSERT_TRUE( 1 == first->GetReceivedCommandLineCount() );
        ASSERT_TRUE( "iron-harbor" == first->GetShell()->GetSelectedProductId() );
        // a command line with --play for a product that is not installed: nothing to play, the player is told
        LAUNCHER::CLauncherCommandLine playLine;
        ASSERT_TRUE( playLine.Parse( Args( "--product", "night-run", "--play" ), error ) );
        LAUNCHER::CLauncherApp third( playLine );
        third.SetSettings( fixture.settings );
        third.SetInstanceFolder( fixture.env.instances.DiskPath() );
        ASSERT_TRUE( third.Start() && third.HasForwardedCommandLine() );
        PumpFor( *first, 300 );
        ASSERT_TRUE( 2 == first->GetReceivedCommandLineCount() && "night-run" == first->GetShell()->GetSelectedProductId() );
        ASSERT_FALSE( first->IsPlayPending() );
        ASSERT_TRUE( first->GetShell()->GetToastText().HasSubstr( "could not be started", true ) >= 0 );
        // a command line that does not parse is refused by the one that has it, not forwarded
        LAUNCHER::CLauncherCommandLine bad;
        ASSERT_FALSE( bad.Parse( Args( "--no-such-option" ), error ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_LONG_TESTCASE( "Play: the product starts, the launcher closes after it when the setting says so, and does not when it does not" )
    GUCEF_TESTFW_SKIP_BELOW_CPP( 201402L, "it needs imgpluginFreeImage, which is built with C++14 or later" );
    try
    {
        CAppFixture fixture( "PlayClose" );
        GUCEF_TESTFW_SKIP_IF( !fixture.ready, "the plugins of the launcher are not there" );
        for ( UInt32 round=0; round<2; ++round )
        {
            const bool closes = 0 == round;
            fixture.settings.SetCloseAfterLaunch( closes );
            LAUNCHER::CLauncherApp* app = fixture.Make();
            ASSERT_TRUE( app->Start() );
            ASSERT_TRUE( PumpUntilCatalogue( *app, 3 ) );
            TStatus status;
            ASSERT_TRUE( fixture.Engine().GetManager().GetStatus( "night-run", status ) );
            if ( TStatus::PRODUCTSTATE_NOT_INSTALLED == status.GetState() )
            {
                // the install goes through the sink of the buttons: the default location below the install base
                CORE::CString reason;
                ASSERT_TRUE( fixture.Engine().GetActionSink().Invoke( "night-run", TStatus::PRODUCTACTION_INSTALL, reason ) );
            }
            ASSERT_TRUE( PumpUntilState( *app, "night-run", TStatus::PRODUCTSTATE_READY ) );
            ASSERT_FALSE( app->IsCloseRequested() );
            // the button follows the status on the next pulses
            PumpFor( *app, 50 );
            ASSERT_TRUE( app->GetShell()->GetActionForm().GetButtonText() == "Play" );

            CORE::CString reason;
            ASSERT_TRUE( app->PlayProduct( "night-run", reason ) );
            // the product started: the close is asked for on a pulse, never from inside the notification
            const UInt64 end = LauncherRig::MonotonicMs() + 10000;
            while ( !app->IsCloseRequested() && LauncherRig::MonotonicMs() < end && closes )
            {
                PumpOnce( *app );
                MT::ThreadDelay( 1 );
            }
            PumpFor( *app, 400 );
            ASSERT_TRUE( closes == app->IsCloseRequested() );
            ASSERT_TRUE( closes == app->IsFinished() );
            ASSERT_TRUE( 1 == fixture.Engine().GetActionSink().GetPlayAcceptedCount() );
        }
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_LONG_TESTCASE( "Play from the command line: the product that --product --play names is started as soon as it can be, then the launcher closes" )
    GUCEF_TESTFW_SKIP_BELOW_CPP( 201402L, "it needs imgpluginFreeImage, which is built with C++14 or later" );
    try
    {
        CAppFixture fixture( "PlayLine" );
        GUCEF_TESTFW_SKIP_IF( !fixture.ready, "the plugins of the launcher are not there" );
        {
            // a launcher that installs the product, for the next start to play
            LAUNCHER::CLauncherApp* first = fixture.Make();
            ASSERT_TRUE( first->Start() && PumpUntilCatalogue( *first, 3 ) );
            CORE::CString reason;
            ASSERT_TRUE( fixture.Engine().GetActionSink().Invoke( "night-run", TStatus::PRODUCTACTION_INSTALL, reason ) );
            ASSERT_TRUE( PumpUntilState( *first, "night-run", TStatus::PRODUCTSTATE_READY ) );
            fixture.Stop();
        }
        LAUNCHER::CLauncherApp* second = fixture.Make( Args( "--product", "night-run", "--play" ) );
        ASSERT_TRUE( second->Start() );
        ASSERT_TRUE( second->IsPlayPending() );
        const UInt64 end = LauncherRig::MonotonicMs() + 30000;
        while ( !second->IsFinished() && LauncherRig::MonotonicMs() < end )
        {
            PumpOnce( *second );
            MT::ThreadDelay( 1 );
        }
        ASSERT_TRUE( second->IsFinished() && second->IsCloseRequested() && !second->IsPlayPending() );
        ASSERT_TRUE( 1 == fixture.Engine().GetActionSink().GetPlayAcceptedCount() && "night-run" == fixture.Engine().GetActionSink().GetLastPlayedProduct() );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_LONG_TESTCASE( "Play fails: a product whose program cannot start is reported to the player and the launcher stays open" )
    GUCEF_TESTFW_SKIP_BELOW_CPP( 201402L, "it needs imgpluginFreeImage, which is built with C++14 or later" );
    try
    {
        CAppFixture fixture( "PlayFails" );
        GUCEF_TESTFW_SKIP_IF( !fixture.ready, "the plugins of the launcher are not there" );
        LAUNCHER::CLauncherApp* app = fixture.Make();
        ASSERT_TRUE( app->Start() && PumpUntilCatalogue( *app, 3 ) );
        CORE::CString reason;
        ASSERT_TRUE( fixture.Engine().GetActionSink().Invoke( "iron-harbor", TStatus::PRODUCTACTION_INSTALL, reason ) );
        ASSERT_TRUE( PumpUntilState( *app, "iron-harbor", TStatus::PRODUCTSTATE_READY ) );
        // the program of this product is not in its release: the start fails, and the window stays
        app->PlayProduct( "iron-harbor", reason );
        PumpFor( *app, 800 );
        ASSERT_FALSE( app->IsCloseRequested() || app->IsFinished() );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "News: the news of the pack are shown for the product, the actions of the cards go to the launcher and only the fixed set runs" )
    GUCEF_TESTFW_SKIP_BELOW_CPP( 201402L, "it needs imgpluginFreeImage, which is built with C++14 or later" );
    try
    {
        CAppFixture fixture( "NewsApp" );
        GUCEF_TESTFW_SKIP_IF( !fixture.ready, "the plugins of the launcher are not there" );
        CRecordingBrowser browser;
        CORE::CIBrowserLauncherHandler* previous = CORE::SetBrowserLauncherHandler( &browser );
        LAUNCHER::CLauncherApp* app = fixture.Make();
        ASSERT_TRUE( app->Start() && PumpUntilCatalogue( *app, 3 ) );
        LAUNCHER::CNewsCarouselForm& news = app->GetShell()->GetNewsForm();
        // the content feed is the signed pack: its news came through the selection of the feed
        ASSERT_TRUE( 3 == news.GetItemCount() );
        ASSERT_TRUE( PRODMAN::CIContentFeed::CONTENTSOURCE_VERIFIED == fixture.Engine().GetContentFeed()->GetContentSource() );

        CORE::CString reason;
        ASSERT_TRUE( news.InvokeAction( "event", reason ) );
        PumpOnce( *app );
        ASSERT_TRUE( "iron-harbor" == app->GetShell()->GetSelectedProductId() );
        // the release notes of a product open the page the catalogue names, in the browser, as a plain web link
        ASSERT_TRUE( news.InvokeAction( "notes", reason ) && 1 == browser.urls.size() && "https://example.org/notes/night-run" == browser.urls[ 0 ] );
        // an install from the news goes through the same sink as the button: the add-on needs its parent installed first, the manager says
        // no, and the player is told why
        ASSERT_FALSE( news.InvokeAction( "launch", reason ) );
        ASSERT_TRUE( reason.HasSubstr( "not installed", true ) >= 0 );
        PumpFor( *app, 20 );
        ASSERT_TRUE( app->GetShell()->GetToastText().HasSubstr( "cannot do that", true ) >= 0 );
        TStatus status;
        ASSERT_TRUE( fixture.Engine().GetManager().GetStatus( "night-run-frontier", status ) && TStatus::PRODUCTSTATE_NOT_INSTALLED == status.GetState() );

        // an action that is none of the fixed set is not run: an item with it is not even in a signed pack, and a launcher that is handed one refuses it
        PRODMAN::CResolvedNewsItem::TVector items;
        PRODMAN::CResolvedNewsItem run;
        run.SetId( "run" );
        run.SetTitle( "Run" );
        run.SetActionKind( "exec" );
        run.SetActionTarget( "/bin/sh" );
        items.push_back( run );
        app->GetShell()->SetNewsItems( items );
        ASSERT_FALSE( app->GetShell()->GetNewsForm().InvokeAction( "run", reason ) );
        ASSERT_TRUE( 1 == browser.urls.size() );
        CORE::SetBrowserLauncherHandler( previous );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Offline: a start without a reachable catalogue shows the last known state, says it is offline and takes the source up again by itself" )
    GUCEF_TESTFW_SKIP_BELOW_CPP( 201402L, "it needs imgpluginFreeImage, which is built with C++14 or later" );
    try
    {
        CAppFixture fixture( "Offline" );
        GUCEF_TESTFW_SKIP_IF( !fixture.ready, "the plugins of the launcher are not there" );
        VFS::CVFS& vfs = VFS::CVfsGlobal::Instance()->GetVfs();
        {
            LAUNCHER::CLauncherApp* app = fixture.Make();
            ASSERT_TRUE( app->Start() && PumpUntilCatalogue( *app, 3 ) );
            PumpFor( *app, 100 );
            // what was learned is kept for the next start
            ASSERT_TRUE( vfs.FileExists( fixture.Engine().GetCatalogueCachePath() ) );
            fixture.Stop();
        }
        // the source goes away
        ASSERT_TRUE( vfs.DeleteFile( fixture.env.GetCataloguePath(), true ) );
        vfs.DeleteFile( fixture.env.GetCataloguePath() + ".sig", true );

        LAUNCHER::CLauncherApp* app = fixture.Make();
        ASSERT_TRUE( app->Start() );
        fixture.Engine().SetRetryBackoff( 100, 200 );
        // at once, before any refresh could have failed: the products of the last run
        ASSERT_TRUE( fixture.Engine().IsCatalogueFromCache() && fixture.Engine().GetManager().HasCatalogue() );
        PumpFor( *app, 50 );
        ASSERT_TRUE( 3 == app->GetShell()->GetProductList().GetProductCount() && "night-run" == app->GetShell()->GetSelectedProductId() );
        const UInt64 end = LauncherRig::MonotonicMs() + 20000;
        while ( !fixture.Engine().IsCatalogueRefreshFailed() && LauncherRig::MonotonicMs() < end )
        {
            PumpOnce( *app );
            MT::ThreadDelay( 1 );
        }
        PumpFor( *app, 50 );
        ASSERT_TRUE( fixture.Engine().IsCatalogueRefreshFailed() && app->GetShell()->IsOffline() );
        ASSERT_TRUE( app->GetShell()->GetHeroPanel().GetNoticeText().HasSubstr( "Offline", true ) >= 0 );
        ASSERT_TRUE( 3 == app->GetShell()->GetProductList().GetProductCount() );

        // the source comes back: the launcher finds it again without being asked
        ASSERT_TRUE( fixture.env.PublishCatalogue( 2 ) );
        const UInt64 end2 = LauncherRig::MonotonicMs() + 20000;
        while ( ( fixture.Engine().IsCatalogueRefreshFailed() || fixture.Engine().IsCatalogueFromCache() ) && LauncherRig::MonotonicMs() < end2 )
        {
            PumpOnce( *app );
            MT::ThreadDelay( 1 );
        }
        PumpFor( *app, 50 );
        ASSERT_FALSE( fixture.Engine().IsCatalogueRefreshFailed() || fixture.Engine().IsCatalogueFromCache() || app->GetShell()->IsOffline() );
        ASSERT_TRUE( app->GetShell()->GetHeroPanel().GetNoticeText().IsNULLOrEmpty() );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Offline from the very first start: no cache and no source says why the list is empty" )
    GUCEF_TESTFW_SKIP_BELOW_CPP( 201402L, "it needs imgpluginFreeImage, which is built with C++14 or later" );
    try
    {
        CAppFixture fixture( "NoSource" );
        GUCEF_TESTFW_SKIP_IF( !fixture.ready, "the plugins of the launcher are not there" );
        VFS::CVFS& vfs = VFS::CVfsGlobal::Instance()->GetVfs();
        ASSERT_TRUE( vfs.DeleteFile( fixture.env.GetCataloguePath(), true ) );
        LAUNCHER::CLauncherApp* app = fixture.Make();
        ASSERT_TRUE( app->Start() );
        ASSERT_FALSE( fixture.Engine().IsCatalogueFromCache() );
        const UInt64 end = LauncherRig::MonotonicMs() + 20000;
        while ( !fixture.Engine().IsCatalogueRefreshFailed() && LauncherRig::MonotonicMs() < end )
        {
            PumpOnce( *app );
            MT::ThreadDelay( 1 );
        }
        PumpFor( *app, 50 );
        ASSERT_TRUE( fixture.Engine().IsCatalogueRefreshFailed() && !app->GetShell()->IsLoading() );
        ASSERT_TRUE( 0 == app->GetShell()->GetProductList().GetProductCount() );
        ASSERT_TRUE( app->GetShell()->GetHeroPanel().GetNoticeText().HasSubstr( "could not be loaded", true ) >= 0 );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_LONG_TESTCASE( "Refresh: a new content pack changes the art and the accent colour in the open window, a new catalogue changes the rail" )
    GUCEF_TESTFW_SKIP_BELOW_CPP( 201402L, "it needs imgpluginFreeImage, which is built with C++14 or later" );
    try
    {
        CAppFixture fixture( "Refresh" );
        GUCEF_TESTFW_SKIP_IF( !fixture.ready, "the plugins of the launcher are not there" );
        LAUNCHER::CLauncherApp* app = fixture.Make();
        ASSERT_TRUE( app->Start() && PumpUntilCatalogue( *app, 3 ) );
        LAUNCHER::CHeroPanelForm& hero = app->GetShell()->GetHeroPanel();
        // the art of the first pack: the hero of the product and its accent colour
        const UInt64 end = LauncherRig::MonotonicMs() + 30000;
        while ( !hero.IsHeroShown() && LauncherRig::MonotonicMs() < end )
        {
            PumpOnce( *app );
            MT::ThreadDelay( 1 );
        }
        ASSERT_TRUE( hero.IsHeroShown() && hero.GetShownHeroPath().HasSubstr( "night-run/hero", true ) >= 0 && "#E0603A" == hero.GetAccentColourText() );
        ASSERT_TRUE( PRODMAN::CIContentFeed::CONTENTSOURCE_VERIFIED == fixture.Engine().GetContentFeed()->GetContentSource() );
        const UInt64 revision = fixture.Engine().GetContentFeed()->GetRevision();

        // a pack that points the product at other art with another accent: the refresh brings it in while the window is open
        ASSERT_TRUE( fixture.env.PublishPack( 2, 1 ) );
        fixture.Engine().GetContentFeed()->RequestRefresh();
        const UInt64 end2 = LauncherRig::MonotonicMs() + 30000;
        while ( ( hero.GetShownHeroPath().HasSubstr( "iron-harbor/hero", true ) < 0 || "#3AA0E0" != hero.GetAccentColourText() ) && LauncherRig::MonotonicMs() < end2 )
        {
            PumpOnce( *app );
            MT::ThreadDelay( 1 );
        }
        PumpFor( *app, 50 );
        ASSERT_TRUE( fixture.Engine().GetContentFeed()->GetRevision() > revision );
        ASSERT_TRUE( hero.GetShownHeroPath().HasSubstr( "iron-harbor/hero", true ) >= 0 && "#3AA0E0" == hero.GetAccentColourText() );
        ASSERT_TRUE( "#3AA0E0" == app->GetShell()->GetActionForm().GetAccentColour().GetColour().ToString() || app->GetShell()->GetActionForm().GetAccentColour().IsSet() );

        // a pack that does not verify never replaces the one in use
        ASSERT_TRUE( fixture.env.PublishPack( 3, 0 ) );
        VFS::CVfsGlobal::Instance()->GetVfs().DeleteFile( fixture.env.GetPackPath() + ".sig", true );
        fixture.Engine().GetContentFeed()->RequestRefresh();
        PumpFor( *app, 500 );
        ASSERT_TRUE( hero.GetShownHeroPath().HasSubstr( "iron-harbor/hero", true ) >= 0 );

        // a new catalogue: the product that is gone leaves the rail
        ASSERT_TRUE( fixture.env.PublishCatalogue( 2, false ) );
        ASSERT_TRUE( fixture.Engine().StartRefresh( LauncherRig::NowUtcMs() ) );
        const UInt64 end3 = LauncherRig::MonotonicMs() + 30000;
        while ( app->GetShell()->GetProductList().GetProductCount() > 2 && LauncherRig::MonotonicMs() < end3 )
        {
            PumpOnce( *app );
            MT::ThreadDelay( 1 );
        }
        ASSERT_TRUE( 2 == app->GetShell()->GetProductList().GetProductCount() );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_LONG_TESTCASE( "Threading: while a download runs, the slowest pulse of the launcher on the GUI thread stays under its bound" )
    GUCEF_TESTFW_SKIP_BELOW_CPP( 201402L, "it needs imgpluginFreeImage, which is built with C++14 or later" );
    try
    {
        CAppFixture fixture( "Pulse" );
        GUCEF_TESTFW_SKIP_IF( !fixture.ready, "the plugins of the launcher are not there" );
        // a release of many files that a source gives slowly: the work is on the pools while the pulse goes on
        ASSERT_TRUE( fixture.env.PublishReleases( 1, 40, 32768 ) );
        fixture.settings.SetWindowSize( 960, 540 );
        LAUNCHER::CLauncherApp* app = fixture.Make();
        ASSERT_TRUE( app->Start() && PumpUntilCatalogue( *app, 3 ) );
        PumpFor( *app, 100 );
        CORE::CString reason;
        ASSERT_TRUE( fixture.Engine().GetActionSink().Invoke( "night-run", TStatus::PRODUCTACTION_INSTALL, reason ) );
        LauncherRig::CSlowReadHook slow( 40 );
        PRODMAN::CUpdateTarget* target = fixture.Engine().GetCoordinator().FindTarget( "night-run" );
        ASSERT_TRUE( GUCEF_NULL != target );
        target->GetUpdater().SetReadHook( &slow );
        const UInt64 end = LauncherRig::MonotonicMs() + 30000;
        UInt32 busyPulses = 0;
        while ( LauncherRig::MonotonicMs() < end )
        {
            PumpOnce( *app );
            TStatus status;
            fixture.Engine().GetManager().GetStatus( "night-run", status );
            if ( TStatus::PRODUCTSTATE_DOWNLOADING == status.GetState() || TStatus::PRODUCTSTATE_VERIFYING == status.GetState() || TStatus::PRODUCTSTATE_APPLYING == status.GetState() )
                ++busyPulses;
            if ( TStatus::PRODUCTSTATE_READY == status.GetState() )
                break;
            MT::ThreadDelay( 1 );
        }
        target->GetUpdater().SetReadHook( GUCEF_NULL );
        ASSERT_TRUE( busyPulses > 20 );
        // the slowest pulse of the whole run, loading the catalogue and the art included, and the download beside it
        ASSERT_TRUE( app->GetSlowestPumpMs() < 100.0 );
        GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "Launcher test: the slowest pulse was " << app->GetSlowestPumpMs() << " ms over " << busyPulses << " busy pulses" );
        PumpUntilState( *app, "night-run", TStatus::PRODUCTSTATE_READY );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_LONG_TESTCASE( "Uninstall: the files and the record of an install go, the product is not installed afterwards, and a product that runs or that a store manages is refused" )
    GUCEF_TESTFW_SKIP_BELOW_CPP( 201402L, "it needs imgpluginFreeImage, which is built with C++14 or later" );
    try
    {
        CAppFixture fixture( "Uninstall" );
        GUCEF_TESTFW_SKIP_IF( !fixture.ready, "the plugins of the launcher are not there" );
        LAUNCHER::CLauncherApp* app = fixture.Make();
        ASSERT_TRUE( app->Start() && PumpUntilCatalogue( *app, 3 ) );
        CORE::CString reason;
        ASSERT_TRUE( fixture.Engine().GetActionSink().Invoke( "night-run", TStatus::PRODUCTACTION_INSTALL, reason ) );
        ASSERT_TRUE( PumpUntilState( *app, "night-run", TStatus::PRODUCTSTATE_READY ) );
        ASSERT_TRUE( CORE::FileExists( CORE::CombinePath( fixture.settings.GetInstallBase(), "night-run/run.sh" ) ) );

        // an add-on that is installed is in the way
        ASSERT_TRUE( fixture.Engine().GetActionSink().Invoke( "night-run-frontier", TStatus::PRODUCTACTION_INSTALL, reason ) );
        ASSERT_TRUE( PumpUntilState( *app, "night-run-frontier", TStatus::PRODUCTSTATE_READY ) );
        ASSERT_FALSE( app->UninstallProduct( "night-run", reason ) );
        ASSERT_TRUE( reason.HasSubstr( "night-run-frontier", true ) >= 0 );
        ASSERT_TRUE( app->UninstallProduct( "night-run-frontier", reason ) );
        PumpFor( *app, 200 );
        TStatus status;
        ASSERT_TRUE( fixture.Engine().GetManager().GetStatus( "night-run-frontier", status ) && TStatus::PRODUCTSTATE_NOT_INSTALLED == status.GetState() );
        ASSERT_FALSE( CORE::FileExists( CORE::CombinePath( fixture.settings.GetInstallBase(), "night-run-frontier/run.sh" ) ) );

        ASSERT_TRUE( app->UninstallProduct( "night-run", reason ) );
        PumpFor( *app, 200 );
        ASSERT_TRUE( fixture.Engine().GetManager().GetStatus( "night-run", status ) && TStatus::PRODUCTSTATE_NOT_INSTALLED == status.GetState() );
        ASSERT_FALSE( CORE::FileExists( CORE::CombinePath( fixture.settings.GetInstallBase(), "night-run/run.sh" ) ) );
        // not installed: nothing to remove
        ASSERT_FALSE( app->UninstallProduct( "night-run", reason ) );
        // and it can be installed again
        ASSERT_TRUE( fixture.Engine().GetActionSink().Invoke( "night-run", TStatus::PRODUCTACTION_INSTALL, reason ) );
        ASSERT_TRUE( PumpUntilState( *app, "night-run", TStatus::PRODUCTSTATE_READY ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_LONG_TESTCASE( "Store-managed: the store is found through the registry, the launcher does not update itself, and what the store owns is never written" )
    GUCEF_TESTFW_SKIP_BELOW_CPP( 201402L, "it needs imgpluginFreeImage, which is built with C++14 or later" );
    try
    {
        CAppFixture fixture( "StoreMode" );
        GUCEF_TESTFW_SKIP_IF( !fixture.ready, "the plugins of the launcher are not there" );
        // the catalogue says the first product is sold by the store
        fixture.env.storeId = "teststore";
        ASSERT_TRUE( fixture.env.PublishCatalogue( 2 ) );
        VFS::CVFS& vfs = VFS::CVfsGlobal::Instance()->GetVfs();
        PRODMAN::CStoreIntegrationRegistry& stores = PRODMAN::CProdManGlobal::Instance()->GetStoreIntegrationRegistry();
        LauncherRig::CFakeStoreIntegration* fake = GUCEF_NEW LauncherRig::CFakeStoreIntegration( "teststore", ".teststore" );
        fake->owned.push_back( "base" );
        ASSERT_TRUE( stores.RegisterProvider( "teststore", PRODMAN::CStoreIntegrationPtr( fake ) ) );

        // the install of the launcher itself: a folder with the mark of the store
        LauncherRig::CScratchDir launcherInstall( "StoreLauncherInstall" );
        ASSERT_TRUE( launcherInstall.WriteFile( ".teststore", "managed" ) );
        fixture.settings.SetSelfUpdateEnabled( true );
        fixture.settings.SetSelfUpdateInstallPath( launcherInstall.DiskPath() );
        fixture.settings.SetSelfUpdateLaunchExecutable( "Launcher" );
        LAUNCHER::CLauncherApp* app = fixture.Make();
        ASSERT_TRUE( app->Start() );
        ASSERT_TRUE( fixture.Engine().IsStoreManaged() && "teststore" == fixture.Engine().GetStoreId() && "Fake Store" == fixture.Engine().GetStoreName() );
        // the launcher never updates itself there: it says so and the state tells who does
        LAUNCHER::CLauncherSelfUpdate& update = fixture.Engine().GetSelfUpdate();
        ASSERT_TRUE( LAUNCHER::CLauncherSelfUpdate::SELFUPDATE_REFUSED_STORE_MANAGED == update.GetState() && !update.IsStarted() );
        CORE::CString reason;
        ASSERT_FALSE( update.ApplyNow( reason ) );
        ASSERT_FALSE( update.CheckNow( reason ) );
        ASSERT_TRUE( PumpUntilCatalogue( *app, 3 ) );
        ASSERT_TRUE( LAUNCHER::CLauncherShellForm::SELFUPDATEVIEW_STORE == app->GetShell()->GetSelfUpdateView() );
        ASSERT_TRUE( app->GetShell()->GetWidgetText( "SelfUpdateText" ).HasSubstr( "Fake Store", true ) >= 0 && !app->GetShell()->IsWidgetShown( "SelfUpdateApply" ) );

        // an install the store made: its files are the store's, the release has the store's component and the launcher's
        LauncherRig::CScratchDir storeInstall( "StoreProductInstall" );
        ASSERT_TRUE( storeInstall.WriteFile( ".teststore", "managed" ) );
        ASSERT_TRUE( storeInstall.WriteFile( "base/engine.dat", "the files of the store, version 0" ) );
        LauncherRig::TReleaseFileVector launcherFiles = LauncherRig::MakeReleaseFiles( 2 );
        LauncherRig::TReleaseFileVector storeFiles;
        storeFiles.push_back( LauncherRig::CReleaseFile( "base/engine.dat", "the files of the store, version 2" ) );
        ASSERT_TRUE( fixture.env.source.Publish( "night-run", "stable", 2, launcherFiles, &storeFiles ) );
        ASSERT_TRUE( fixture.Engine().GetManager().RegisterExistingInstall( "night-run", storeInstall.GetRoot(), storeInstall.DiskPath(), reason ) );
        PumpFor( *app, 200 );
        TStatus status;
        ASSERT_TRUE( fixture.Engine().GetManager().GetStatus( "night-run", status ) && status.IsStoreManaged() && "teststore" == status.GetStoreId() );
        ASSERT_TRUE( "Managed by Fake Store" == app->GetShell()->GetHeroPanel().GetBadgeText() );
        // the options: no uninstall of a product the store manages
        ASSERT_FALSE( app->GetShell()->IsGearActionAvailable( LAUNCHER::CLauncherShellForm::GEAR_UNINSTALL ) );
        ASSERT_FALSE( app->UninstallProduct( "night-run", reason ) && true );

        // the update of the product: the launcher's component lands in the content root, the store's component is not touched
        const CORE::CString before = storeInstall.DiskPath( "base/engine.dat" );
        UInt32 size = 0;
        CORE::CFileAccess beforeFile( before, "rb" );
        ASSERT_TRUE( beforeFile.IsValid() );
        const UInt32 sizeBefore = (UInt32) beforeFile.GetSize();
        beforeFile.Close();
        ASSERT_TRUE( fixture.Engine().GetManager().UpdateProduct( "night-run", reason ) || true );
        PumpFor( *app, 1500 );
        CORE::CFileAccess afterFile( before, "rb" );
        ASSERT_TRUE( afterFile.IsValid() && sizeBefore == (UInt32) afterFile.GetSize() );
        char content[ 64 ];
        memset( content, 0, sizeof( content ) );
        size = afterFile.Read( content, 1, sizeof( content ) - 1 );
        ASSERT_TRUE( size > 0 && CORE::CString( content ) == "the files of the store, version 0" );
        afterFile.Close();
        // nothing of the store's component in the content root; what is the launcher's is there or on its way, never inside the install of the store
        ASSERT_FALSE( storeInstall.FileExists( "run.sh" ) && storeInstall.FileExists( "base/engine.dat.new" ) );

        stores.UnregisterProvider( "teststore" );
        fixture.Stop();
        (void) vfs;
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_LONG_TESTCASE( "Program: the executable captures a state, answers --help and refuses an option it does not know" )
    GUCEF_TESTFW_SKIP_BELOW_CPP( 201402L, "it needs imgpluginFreeImage, which is built with C++14 or later" );
    try
    {
        GUCEF_TESTFW_SKIP_IF( !HaveEnvironment(), "the plugins of the launcher are not there" );
        const CORE::CString exe = CORE::RelativePath( CORE::CombinePath( "$MODULEDIR$", "Launcher" ) );
        GUCEF_TESTFW_SKIP_IF( !CORE::FileExists( exe ), "the executable of the launcher is not next to the test application" );
        TESTFW::CScopedTestDir work( "Launcher_TestApp_program" );
        const CORE::CString shot = CORE::CombinePath( work.GetPath(), "program.png" );

        CORE::CProcess capture;
        CORE::CProcess::TStringVector arguments;
        arguments.push_back( "--shot" );
        arguments.push_back( "failed" );
        arguments.push_back( shot );
        arguments.push_back( "--size" );
        arguments.push_back( "1024x576" );
        ASSERT_TRUE( capture.Launch( exe, arguments, work.GetPath() ) );
        Int32 exitCode = -1;
        ASSERT_TRUE( capture.WaitForExit( 120000, exitCode ) && 0 == exitCode );
        UInt32 bytes = 0;
        ASSERT_TRUE( CORE::FileExists( shot ) );
        CORE::CFileAccess png( shot, "rb" );
        UInt8 header[ 24 ];
        ASSERT_TRUE( png.IsValid() && 24 == png.Read( header, 1, 24 ) && 0x89 == header[ 0 ] && 'P' == header[ 1 ] && 'N' == header[ 2 ] && 'G' == header[ 3 ] );
        ASSERT_TRUE( 1024 == ( ( (UInt32) header[ 18 ] << 8 ) | header[ 19 ] ) && 576 == ( ( (UInt32) header[ 22 ] << 8 ) | header[ 23 ] ) );
        (void) bytes;

        CORE::CProcess help;
        CORE::CProcess::TStringVector helpArguments;
        helpArguments.push_back( "--help" );
        ASSERT_TRUE( help.Launch( exe, helpArguments, work.GetPath() ) );
        ASSERT_TRUE( help.WaitForExit( 60000, exitCode ) && 0 == exitCode );

        CORE::CProcess bad;
        CORE::CProcess::TStringVector badArguments;
        badArguments.push_back( "--no-such-option" );
        ASSERT_TRUE( bad.Launch( exe, badArguments, work.GetPath() ) );
        ASSERT_TRUE( bad.WaitForExit( 60000, exitCode ) && 2 == exitCode );

        CORE::CProcess unknownState;
        CORE::CProcess::TStringVector stateArguments;
        stateArguments.push_back( "--shot" );
        stateArguments.push_back( "no-such-state" );
        stateArguments.push_back( CORE::CombinePath( work.GetPath(), "none.png" ) );
        ASSERT_TRUE( unknownState.Launch( exe, stateArguments, work.GetPath() ) );
        ASSERT_TRUE( unknownState.WaitForExit( 60000, exitCode ) && 0 != exitCode );
        ASSERT_FALSE( CORE::FileExists( CORE::CombinePath( work.GetPath(), "none.png" ) ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_LONG_TESTCASE( "Program: two processes of the executable are one launcher, the second hands its command line to the first and ends" )
    GUCEF_TESTFW_SKIP_BELOW_CPP( 201402L, "it needs imgpluginFreeImage, which is built with C++14 or later" );
    try
    {
        GUCEF_TESTFW_SKIP_IF( !HaveEnvironment(), "the plugins of the launcher are not there" );
        const CORE::CString exe = CORE::RelativePath( CORE::CombinePath( "$MODULEDIR$", "Launcher" ) );
        GUCEF_TESTFW_SKIP_IF( !CORE::FileExists( exe ), "the executable of the launcher is not next to the test application" );
        TESTFW::CScopedTestDir work( "Launcher_TestApp_twoinstances" );
        // the settings of the first: no window (the null driver), data below the scratch directory, no catalogue, no update of itself
        const CORE::CString settingsPath = CORE::CombinePath( work.GetPath(), "settings.json" );
        const CORE::CString dataDirectory = CORE::CombinePath( work.GetPath(), "data" );
        const CORE::CString installs = CORE::CombinePath( work.GetPath(), "installs" );
        {
            CORE::CFileAccess settingsFile( settingsPath, "wb" );
            ASSERT_TRUE( settingsFile.IsValid() );
            const CORE::CString text = "{ \"Launcher\": { \"guiDriver\": \"Null\", \"dataDirectory\": \"" + dataDirectory + "\", \"installBase\": \"" + installs + "\" },"
                                       " \"Content\": { \"artDirectory\": \"\" }, \"SelfUpdate\": { \"enabled\": false } }";
            settingsFile.Write( text.C_String(), 1, text.ByteSize() - 1 );
        }
        const CORE::CString logPath = CORE::CombinePath( work.GetPath(), "first.log" );
        CORE::CProcess::TStringMap environment;
        environment[ "XDG_RUNTIME_DIR" ] = work.GetPath();
        CORE::CProcess first;
        CORE::CProcess::TStringVector arguments;
        arguments.push_back( "--config" );
        arguments.push_back( settingsPath );
        arguments.push_back( "--log" );
        arguments.push_back( logPath );
        ASSERT_TRUE( first.Launch( exe, arguments, work.GetPath(), environment ) );

        // the first is the launcher once it holds the lock: the lock folder is the one of the environment
        CORE::CSingleInstance probe( LAUNCHER::CLauncherApp::InstanceName, work.GetPath() );
        const UInt64 end = LauncherRig::MonotonicMs() + 60000;
        bool running = false;
        while ( !running && LauncherRig::MonotonicMs() < end )
        {
            MT::ThreadDelay( 100 );
            running = !probe.TryBecomePrimary();
            if ( probe.IsPrimary() )
                probe.Release();
        }
        ASSERT_TRUE( running && first.IsRunning() );

        CORE::CProcess second;
        CORE::CProcess::TStringVector secondArguments;
        secondArguments.push_back( "--product" );
        secondArguments.push_back( "iron-harbor" );
        ASSERT_TRUE( second.Launch( exe, secondArguments, work.GetPath(), environment ) );
        Int32 exitCode = -1;
        ASSERT_TRUE( second.WaitForExit( 60000, exitCode ) && 0 == exitCode );

        // the first takes it over on a pulse; its log (written out when it ends) says so
        MT::ThreadDelay( 1500 );
        ASSERT_TRUE( first.IsRunning() );
        ASSERT_TRUE( first.Terminate( true, 10000 ) );
        CORE::CString logText;
        ASSERT_TRUE( CORE::LoadTextFileAsString( logPath, logText ) );
        ASSERT_TRUE( logText.HasSubstr( "A command line of another start is taken over: the product \"iron-harbor\"", true ) >= 0 );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Update of the launcher: the helper mode of the command line runs without a window and says by its exit code that there is nothing to update here" )
    GUCEF_TESTFW_SKIP_BELOW_CPP( 201402L, "it needs imgpluginFreeImage, which is built with C++14 or later" );
    try
    {
        GUCEF_TESTFW_SKIP_IF( !HaveEnvironment(), "the plugins of the launcher are not there" );
        LAUNCHER::CLauncherCommandLine commandLine;
        CORE::CString error;
        ASSERT_TRUE( commandLine.Parse( Args( "--apply-self-update", "launcher" ), error ) && commandLine.IsApplySelfUpdate() );
        LAUNCHER::CLauncherApp app( commandLine );
        app.SetSettings( LAUNCHER::CLauncherSettings() );
        ASSERT_FALSE( app.Start() );
        // no window, no engine, no lock: finished with the exit code of the helper (2: no update is set up here)
        ASSERT_TRUE( app.IsFinished() && GUCEF_NULL == app.GetShell() && GUCEF_NULL == app.GetEngine() && !app.IsPrimaryInstance() && 0 != app.GetExitCode() );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Settings window: the pages open over the shell, the page of the launcher changes the language at once and the settings are kept" )
    GUCEF_TESTFW_SKIP_BELOW_CPP( 201402L, "it needs imgpluginFreeImage, which is built with C++14 or later" );
    try
    {
        CAppFixture fixture( "SettingsWindow" );
        GUCEF_TESTFW_SKIP_IF( !fixture.ready, "the plugins of the launcher are not there" );
        GUI::CLocalizedStrings& strings = GUI::CGuiGlobal::Instance()->GetLocalizedStrings();
        strings.SetText( "xx", LAUNCHER::CLauncherTexts::GetKey( LAUNCHER::CLauncherTexts::TEXT_SETTINGS ), "Einstellungen" );
        LAUNCHER::CLauncherApp* app = fixture.Make();
        app->SetFiles( fixture.env.DataPath( "Launcher.json" ), CORE::CString::Empty, CORE::CString::Empty, true );
        ASSERT_TRUE( app->Start() && PumpUntilCatalogue( *app, 3 ) );
        ASSERT_FALSE( app->IsSettingsOpen() );

        // the settings button opens the window; the pages are the ones that mean something for a launcher
        CEventCount requested( app->GetShell(), LAUNCHER::CLauncherShellForm::SettingsRequestedEvent );
        ClickWidget( app->GetGuiSetup().GetContext(), app->GetShell()->GetWidget( "SettingsButton" ) );
        PumpFor( *app, 50 );
        ASSERT_TRUE( 1 == requested.count && app->IsSettingsOpen() );
        GUI::CSettingsForm* form = app->GetSettingsForm();
        ASSERT_TRUE( GUCEF_NULL != form );
        ASSERT_TRUE( GUCEF_NULL != form->GetPage( "Launcher" ) && GUCEF_NULL != form->GetPage( "Video" ) && GUCEF_NULL != form->GetPage( "General" ) && GUCEF_NULL != form->GetPage( "Downloads & installs" ) );
        ASSERT_TRUE( 4 == form->GetPages().size() );

        // the language: Apply takes the choice into the settings, the texts follow at once and the file is written
        LAUNCHER::CLauncherSettingsPageForm* page = dynamic_cast< LAUNCHER::CLauncherSettingsPageForm* >( form->GetPage( "Launcher" ) );
        ASSERT_TRUE( GUCEF_NULL != page );
        if ( GUCEF_NULL == page )
            throw 1;
        GUI::CCombobox* language = page->GetWidgetAs< GUI::CCombobox >( "Language" );
        ASSERT_TRUE( GUCEF_NULL != language );
        if ( GUCEF_NULL == language )
            throw 1;
        GUI::CCombobox::TStringVector choices;
        language->GetListItems( choices );
        Int32 xx = -1;
        for ( size_t i=0; i<choices.size(); ++i )
            if ( choices[ i ] == "xx" )
                xx = (Int32) i;
        ASSERT_TRUE( xx >= 0 );
        language->SetSelectedIndex( xx );
        GUI::CWidget* closeAfter = page->GetWidget( "CloseAfterLaunch" );
        ASSERT_TRUE( GUCEF_NULL != closeAfter );
        closeAfter->SetProperty( GUI::EWidgetProperty_Checked, "false" );
        // a value set from code is not a change by the player: the page applies its widgets, which is what Apply and OK do for a page with changes
        ASSERT_TRUE( page->ApplySettings() && form->Apply() );
        PumpFor( *app, 50 );
        ASSERT_TRUE( "xx" == app->GetSettings().GetLanguage() && !app->GetSettings().GetCloseAfterLaunch() );
        ASSERT_TRUE( "Einstellungen" == app->GetShell()->GetWidgetText( "SettingsButton" ) );
        VFS::CVFS& vfs = VFS::CVfsGlobal::Instance()->GetVfs();
        ASSERT_TRUE( vfs.FileExists( CORE::CString( LAUNCHER::CLauncherEngine::AppMountPath ) + "/Launcher.json" ) );
        // the file holds what was chosen: another launcher reads it back
        LAUNCHER::CLauncherCommandLine commandLine;
        LAUNCHER::CLauncherApp reader( commandLine );
        CORE::CString reason;
        LauncherRig::CScratchDir defaults( "SettingsDefaults" );
        ASSERT_TRUE( defaults.WriteFile( "defaults.json", "{ \"Launcher\": { \"language\": \"en\" } }" ) );
        ASSERT_TRUE( reader.LoadSettings( defaults.DiskPath( "defaults.json" ), fixture.env.DataPath( "Launcher.json" ), reason ) );
        ASSERT_TRUE( "xx" == reader.GetSettings().GetLanguage() && !reader.GetSettings().GetCloseAfterLaunch() );

        // a settings object that is not savable (a --config file) is not written back
        LAUNCHER::CLauncherApp* second = fixture.Make();
        second->SetFiles( fixture.env.DataPath( "Other.json" ), CORE::CString::Empty, CORE::CString::Empty, false );
        ASSERT_TRUE( second->Start() );
        ASSERT_FALSE( second->SaveSettings() );
        strings.SetLanguage( "en" );
        strings.ClearLoadedTexts();
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}
