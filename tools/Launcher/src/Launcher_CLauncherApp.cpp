/*
 *  Launcher: product launcher and updater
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

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_CORE_CLONEABLES_H
#include "cloneables.h"
#define GUCEF_CORE_CLONEABLES_H
#endif /* GUCEF_CORE_CLONEABLES_H ? */

#ifndef GUCEF_CORE_DVCPPFILEUTILS_H
#include "dvcppfileutils.h"
#define GUCEF_CORE_DVCPPFILEUTILS_H
#endif /* GUCEF_CORE_DVCPPFILEUTILS_H ? */

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#ifndef GUCEF_CORE_CCOREGLOBAL_H
#include "gucefCORE_CCoreGlobal.h"
#define GUCEF_CORE_CCOREGLOBAL_H
#endif /* GUCEF_CORE_CCOREGLOBAL_H ? */

#ifndef GUCEF_CORE_CGUCEFAPPLICATION_H
#include "CGUCEFApplication.h"
#define GUCEF_CORE_CGUCEFAPPLICATION_H
#endif /* GUCEF_CORE_CGUCEFAPPLICATION_H ? */

#ifndef GUCEF_MT_DVMTOSWRAP_H
#include "gucefMT_dvmtoswrap.h"
#define GUCEF_MT_DVMTOSWRAP_H
#endif /* GUCEF_MT_DVMTOSWRAP_H ? */

#ifndef GUCEF_CORE_CIMONOTONICCLOCK_H
#include "gucefCORE_CIMonotonicClock.h"
#define GUCEF_CORE_CIMONOTONICCLOCK_H
#endif /* GUCEF_CORE_CIMONOTONICCLOCK_H ? */

#ifndef GUCEF_CORE_CDATETIME_H
#include "CDateTime.h"
#define GUCEF_CORE_CDATETIME_H
#endif /* GUCEF_CORE_CDATETIME_H ? */

#ifndef GUCEF_VFS_CVFSGLOBAL_H
#include "gucefVFS_CVfsGlobal.h"
#define GUCEF_VFS_CVFSGLOBAL_H
#endif /* GUCEF_VFS_CVFSGLOBAL_H ? */

#ifndef GUCEF_GUI_CGUIGLOBAL_H
#include "gucefGUI_CGuiGlobal.h"
#define GUCEF_GUI_CGUIGLOBAL_H
#endif /* GUCEF_GUI_CGUIGLOBAL_H ? */

#ifndef GUCEF_GUI_CLOCALIZEDSTRINGS_H
#include "gucefGUI_CLocalizedStrings.h"
#define GUCEF_GUI_CLOCALIZEDSTRINGS_H
#endif /* GUCEF_GUI_CLOCALIZEDSTRINGS_H ? */

#ifndef GUCEF_GUI_CWINDOWCONTEXT_H
#include "gucefGUI_CWindowContext.h"
#define GUCEF_GUI_CWINDOWCONTEXT_H
#endif /* GUCEF_GUI_CWINDOWCONTEXT_H ? */

#ifndef GUCEF_GUI_CVIDEOSETTINGSFORM_H
#include "gucefGUI_CVideoSettingsForm.h"
#define GUCEF_GUI_CVIDEOSETTINGSFORM_H
#endif /* GUCEF_GUI_CVIDEOSETTINGSFORM_H ? */

#ifndef GUCEF_GUI_CINSTALLSETTINGSFORM_H
#include "gucefGUI_CInstallSettingsForm.h"
#define GUCEF_GUI_CINSTALLSETTINGSFORM_H
#endif /* GUCEF_GUI_CINSTALLSETTINGSFORM_H ? */

#ifndef GUCEF_PATCHER_CVFSDOCUMENTFILE_H
#include "gucefPATCHER_CVfsDocumentFile.h"
#define GUCEF_PATCHER_CVFSDOCUMENTFILE_H
#endif /* GUCEF_PATCHER_CVFSDOCUMENTFILE_H ? */

#ifndef GUCEF_AUTH_CAUTHGLOBAL_H
#include "gucefAUTH_CAuthGlobal.h"
#define GUCEF_AUTH_CAUTHGLOBAL_H
#endif /* GUCEF_AUTH_CAUTHGLOBAL_H ? */

#ifndef GUCEF_AUTHGUI_CLOGINFORM_H
#include "gucefAUTHGUI_CLoginForm.h"
#define GUCEF_AUTHGUI_CLOGINFORM_H
#endif /* GUCEF_AUTHGUI_CLOGINFORM_H ? */

#include "Launcher_CLauncherTexts.h"
#include "Launcher_CLauncherTheme.h"
#include "Launcher_CLauncherShots.h"
#include "Launcher_CLauncherSettingsPageForm.h"
#include "Launcher_CLauncherApp.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace LAUNCHER {

/*-------------------------------------------------------------------------//
//                                                                         //
//      GLOBAL VARS                                                        //
//                                                                         //
//-------------------------------------------------------------------------*/

const char* const CLauncherApp::AppName = "Launcher";
const char* const CLauncherApp::InstanceName = "Launcher";

/** How long a play of the command line waits for the product to be ready, in milliseconds */
static const UInt64 PlayWaitMs = 1800000;

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

UInt64
NowMonotonicMs( void )
{
    return CORE::CSystemMonotonicClock::Instance().GetMonotonicTimeInMs();
}

/*-------------------------------------------------------------------------*/

UInt64
NowUtcMs( void )
{
    return CORE::CDateTime::NowUTCDateTime().ToUnixEpochBasedTicksInMillisecs();
}

/*-------------------------------------------------------------------------*/

bool
IsBusyState( PRODMAN::CProductStatus::TProductState state )
{
    switch ( state )
    {
        case PRODMAN::CProductStatus::PRODUCTSTATE_QUEUED :
        case PRODMAN::CProductStatus::PRODUCTSTATE_DOWNLOADING :
        case PRODMAN::CProductStatus::PRODUCTSTATE_VERIFYING :
        case PRODMAN::CProductStatus::PRODUCTSTATE_APPLYING :
        case PRODMAN::CProductStatus::PRODUCTSTATE_REPAIRING :
            return true;
        default :
            return false;
    }
}

}; /* anonymous namespace */

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CLauncherApp::CLauncherApp( const CLauncherCommandLine& commandLine )
    : CORE::CObservingNotifier()
    , CINewsActionHandler()
    , m_commandLine( commandLine )
    , m_settings()
    , m_settingsSet( false )
    , m_configPath()
    , m_bootstrapPath()
    , m_logFile()
    , m_settingsSavable( false )
    , m_instanceFolder()
    , m_firstStart( false )
    , m_workStartTrigger()
    , m_started( false )
    , m_finished( false )
    , m_closeRequested( false )
    , m_closeAfterLaunch( false )
    , m_playAcceptedSeen( 0 )
    , m_exitCode( EXIT_FAILED )
    , m_instance( GUCEF_NULL )
    , m_forwarded( false )
    , m_received( 0 )
    , m_engine( GUCEF_NULL )
    , m_gui()
    , m_shell( GUCEF_NULL )
    , m_newsRunner( GUCEF_NULL )
    , m_questionBox( GUCEF_NULL )
    , m_settingsForm( GUCEF_NULL )
    , m_loginForm( GUCEF_NULL )
    , m_pendingUninstall()
    , m_playProduct()
    , m_playPending( false )
    , m_playGiveUpMs( 0 )
    , m_quitQuestionOpen( false )
    , m_slowestPumpMs( 0 )
    , m_lastPumpMs( 0 )
    , m_shotFile()
    , m_pulseFrame( false )
{GUCEF_TRACE;

    CNewsCarouselModel::RegisterEvents();
    CNewsCarouselForm::RegisterEvents();
    CLauncherShellForm::RegisterEvents();
    CLauncherSelfUpdate::RegisterEvents();
    m_newsRunner.SetHandler( this );
}

/*-------------------------------------------------------------------------*/

CLauncherApp::~CLauncherApp()
{GUCEF_TRACE;

    Shutdown();
}

/*-------------------------------------------------------------------------*/

void
CLauncherApp::SetSettings( const CLauncherSettings& settings )
{GUCEF_TRACE;

    m_settings = settings;
    m_settings.ApplyCommandLine( m_commandLine );
    m_settingsSet = true;
}

/*-------------------------------------------------------------------------*/

bool
CLauncherApp::LoadSettings( const CORE::CString& defaultsPath, const CORE::CString& userPath, CORE::CString& reason )
{GUCEF_TRACE;

    CLauncherSettings loaded;
    if ( !loaded.LoadFromFiles( defaultsPath, userPath, reason ) )
        return false;
    SetSettings( loaded );
    return true;
}

/*-------------------------------------------------------------------------*/

void
CLauncherApp::SetFiles( const CORE::CString& configPath, const CORE::CString& bootstrapPath, const CORE::CString& logFile, bool settingsSavable )
{GUCEF_TRACE;

    m_configPath = configPath;
    m_bootstrapPath = bootstrapPath;
    m_logFile = logFile;
    m_settingsSavable = settingsSavable;
}

/*-------------------------------------------------------------------------*/

void
CLauncherApp::SetInstanceFolder( const CORE::CString& nativeFolder )
{GUCEF_TRACE;

    m_instanceFolder = nativeFolder;
}

/*-------------------------------------------------------------------------*/

void
CLauncherApp::SetFirstStart( bool firstStart )
{GUCEF_TRACE;

    m_firstStart = firstStart;
}

/*-------------------------------------------------------------------------*/

void
CLauncherApp::RegisterEventHandlers( void )
{GUCEF_TRACE;

    CORE::CGUCEFApplication& application = CORE::CCoreGlobal::Instance()->GetApplication();
    VFS::CVFS& vfs = VFS::CVfsGlobal::Instance()->GetVfs();
    m_workStartTrigger.SubscribeAndAddEventToTriggerCriterea( &application, CORE::CGUCEFApplication::FirstCycleEvent );
    m_workStartTrigger.SubscribeAndAddEventToTriggerCriterea( &vfs, VFS::CVFS::VfsInitializationCompletedEvent );
    TEventCallback callback( this, &CLauncherApp::OnWorkStartTrigger );
    SubscribeTo( &m_workStartTrigger, CORE::CEventAggregateTrigger::AggregateTriggerEvent, callback );
}

/*-------------------------------------------------------------------------*/

void
CLauncherApp::OnWorkStartTrigger( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData )
{GUCEF_TRACE;

    // the work starts on the pulse after the trigger, not inside the notification of the application
    Start();
}

/*-------------------------------------------------------------------------*/

bool
CLauncherApp::Start( void )
{GUCEF_TRACE;

    if ( m_started )
        return true;
    m_started = true;
    if ( !m_settingsSet )
        SetSettings( CLauncherSettings() );

    GUCEF_LOG( CORE::LOGLEVEL_NORMAL, AppName << ": Starting" );
    if ( m_commandLine.IsApplySelfUpdate() )
        return RunHelper();
    if ( m_commandLine.IsShot() )
        return RunShot();
    return StartLauncher();
}

/*-------------------------------------------------------------------------*/

bool
CLauncherApp::RunHelper( void )
{GUCEF_TRACE;

    // the helper of the update of the launcher: no window, no single instance; the engine of the update does the work
    CORE::CString report;
    const int result = CLauncherSelfUpdate::RunApplyHelper( m_settings, m_commandLine.GetSelfUpdateTarget(), report );
    GUCEF_LOG( CORE::LOGLEVEL_IMPORTANT, AppName << ": The helper of the update of the launcher ended with " << result << ": " << report );
    m_exitCode = result;
    m_finished = true;
    return 0 == result;
}

/*-------------------------------------------------------------------------*/

bool
CLauncherApp::RunShot( void )
{GUCEF_TRACE;

    CLauncherShots shots;
    if ( !shots.Prepare( m_commandLine.GetShotState() ) )
    {
        GUCEF_CONSOLE_LOG( CORE::LOGLEVEL_CRITICAL, AppName << ": \"" << m_commandLine.GetShotState() << "\" is not a state to capture" );
        m_exitCode = EXIT_USAGE;
        m_finished = true;
        return false;
    }

    const UInt32 width = m_commandLine.HasSize() ? m_commandLine.GetWidth() : 1280;
    const UInt32 height = m_commandLine.HasSize() ? m_commandLine.GetHeight() : 720;
    CORE::CString error;
    CLauncherGuiSetup gui;
    CORE::CString missing;
    if ( !CLauncherGuiSetup::CheckDrivers( "Null", false, missing ) )
        error = "the plugin " + missing + " is not loaded";
    else
    if ( !gui.CreateHeadless( "Null", width, height, error ) )
    {
    }
    else
    if ( !CLauncherTheme::Apply( *gui.GetContext(), m_settings.GetTextScalePercent(), error ) )
    {
    }
    if ( !error.IsNULLOrEmpty() )
    {
        GUCEF_CONSOLE_LOG( CORE::LOGLEVEL_CRITICAL, AppName << ": the capture cannot be made: " << error );
        m_exitCode = EXIT_FAILED;
        m_finished = true;
        return false;
    }

    // the art of the made up products: a folder of the VFS, written and read like the art of a pack
    VFS::CVFS& vfs = VFS::CVfsGlobal::Instance()->GetVfs();
    const CORE::CString scratch = CORE::CombinePath( CORE::TempDir(), "Launcher_shot_" + CORE::ToString( NowMonotonicMs() ) );
    const CORE::CString artPath = "launcher-shot-art";
    bool mounted = false;
    bool captured = false;
    if ( CORE::CreateDirs( scratch ) && vfs.AddRoot( scratch, "launcher-shot", true, false, artPath ) )
        mounted = true;
    CORE::CString problem;
    if ( !mounted )
        problem = "the folder for the art cannot be made";
    else
    if ( CLauncherShots::WriteArt( vfs, artPath, problem ) )
    {
        ApplyLanguage();
        CLauncherShellForm* shell = GUCEF_NEW CLauncherShellForm( gui.GetContext() );
        if ( shell->Build() )
        {
            PRODMAN::CContentFeedPtr feed;
            shell->SetReducedMotion( true );
            shots.Apply( *shell, artPath, feed );
            // the layout, the art and the forms settle over a few frames
            for ( UInt32 i=0; i<8; ++i )
                gui.GetContext()->RenderFrame( 16 );
            captured = gui.CaptureToPng( m_commandLine.GetShotFile(), problem );
        }
        else
            problem = "the window of the launcher cannot be built";
        GUCEF_DELETE shell;
    }
    gui.Destroy();
    if ( mounted )
    {
        vfs.UnmountArchiveByName( "launcher-shot" );
        CORE::DeleteDir( scratch, true );
    }

    if ( captured )
    {
        m_shotFile = m_commandLine.GetShotFile();
        GUCEF_CONSOLE_LOG( CORE::LOGLEVEL_IMPORTANT, AppName << ": The state \"" << m_commandLine.GetShotState() << "\" is in " << m_shotFile << " (" << width << " x " << height << ")" );
        m_exitCode = EXIT_DONE;
    }
    else
    {
        GUCEF_CONSOLE_LOG( CORE::LOGLEVEL_CRITICAL, AppName << ": the capture failed: " << problem );
        m_exitCode = EXIT_FAILED;
    }
    m_finished = true;
    return captured;
}

/*-------------------------------------------------------------------------*/

bool
CLauncherApp::OpenGui( CORE::CString& error )
{GUCEF_TRACE;

    const CORE::CString driver = m_settings.GetGuiDriver();
    CORE::CString missing;
    const bool windowed = "Null" != driver;
    if ( !CLauncherGuiSetup::CheckDrivers( driver, windowed, missing ) )
    {
        error = "the plugin for the " + CORE::CString( windowed ? "window" : "GUI" ) + " is not loaded: " + missing;
        return false;
    }
    m_gui.SetFramesPerSecond( m_settings.GetFrameCap() );
    if ( windowed )
    {
        GUI::CVideoSettings video;
        video.SetFullscreenState( m_settings.GetFullscreen() );
        m_gui.SetVideoSettings( video );
        if ( !m_gui.CreateWindowed( CLauncherTexts::Get( CLauncherTexts::TEXT_TITLE ), m_settings.GetWindowWidth(), m_settings.GetWindowHeight(), error ) )
            return false;
    }
    else
    {
        if ( !m_gui.CreateHeadless( driver, m_settings.GetWindowWidth(), m_settings.GetWindowHeight(), error ) )
            return false;
    }
    if ( !CLauncherTheme::Apply( *m_gui.GetContext(), m_settings.GetTextScalePercent(), error ) )
        return false;
    if ( !m_gui.GetWindow().IsNULL() )
    {
        TEventCallback closeRequested( this, &CLauncherApp::OnWindowCloseRequested );
        SubscribeTo( m_gui.GetWindow().GetPointerAlways(), GUI::CWindowContext::WindowContextCloseRequestEvent, closeRequested );
    }
    return true;
}

/*-------------------------------------------------------------------------*/

void
CLauncherApp::ApplyLanguage( void )
{GUCEF_TRACE;

    CLauncherTexts::RegisterDefaultTexts();
    GUI::CLocalizedStrings& strings = GUI::CGuiGlobal::Instance()->GetLocalizedStrings();
    strings.SetFallbackLanguage( m_settings.GetFallbackLanguage() );
    if ( !m_settings.GetLangFolder().IsNULLOrEmpty() )
    {
        VFS::CVFS& vfs = VFS::CVfsGlobal::Instance()->GetVfs();
        if ( vfs.DirExists( m_settings.GetLangFolder() ) )
        {
            const UInt32 loaded = strings.LoadFolderFromVfs( m_settings.GetLangFolder() );
            GUCEF_LOG( CORE::LOGLEVEL_BELOW_NORMAL, AppName << ": " << loaded << " translation files loaded from \"" << m_settings.GetLangFolder() << "\"" );
        }
    }
    strings.SetLanguage( m_settings.GetLanguage() );
}

/*-------------------------------------------------------------------------*/

bool
CLauncherApp::StartLauncher( void )
{GUCEF_TRACE;

    // one launcher per user: a second start hands its command line to the first and ends
    m_instance = GUCEF_NEW CORE::CSingleInstance( InstanceName, m_instanceFolder );
    if ( !m_instance->TryBecomePrimary() )
    {
        const CORE::CString::StringVector commandLine = m_commandLine.ToArguments();
        CORE::CProcess::TStringVector forwardedArguments;
        for ( size_t i=0; i<commandLine.size(); ++i )
            forwardedArguments.push_back( commandLine[ i ] );
        const bool queued = m_instance->ForwardArguments( forwardedArguments );
        GUCEF_LOG( CORE::LOGLEVEL_IMPORTANT, AppName << ": The launcher runs already: " << ( queued ? "the command line is handed over to it" : "its command line could not be handed over" ) );
        m_forwarded = queued;
        m_exitCode = queued ? EXIT_DONE : EXIT_FAILED;
        m_finished = true;
        return queued;
    }

    VFS::CVFS& vfs = VFS::CVfsGlobal::Instance()->GetVfs();
    CORE::PulseGeneratorPtr pulse = CORE::CCoreGlobal::Instance()->GetPulseGenerator();
    m_engine = GUCEF_NEW CLauncherEngine( vfs );
    CORE::CString error;
    if ( !m_engine->Initialize( m_settings, pulse, m_configPath, m_bootstrapPath, m_logFile, error ) )
    {
        GUCEF_CONSOLE_LOG( CORE::LOGLEVEL_CRITICAL, AppName << ": " << error );
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_CRITICAL, AppName << ": " << error );
        m_exitCode = EXIT_FAILED;
        m_finished = true;
        return false;
    }

    ApplyLanguage();
    if ( m_firstStart && m_settingsSavable )
        SaveSettings();
    if ( !OpenGui( error ) )
    {
        GUCEF_CONSOLE_LOG( CORE::LOGLEVEL_CRITICAL, AppName << ": " << error );
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_CRITICAL, AppName << ": " << error );
        m_exitCode = EXIT_FAILED;
        m_finished = true;
        return false;
    }
    BuildShell();

    // the work: the catalogue and the content load on pools, the window shows the state while they do
    m_engine->StartRefresh( NowUtcMs() );
    m_shell->SetLoading( !m_engine->GetManager().HasCatalogue() && !m_engine->IsCatalogueRefreshFailed() && !m_settings.GetCatalogueLocation().IsNULLOrEmpty() );
    // what the last run knew is in the window at once, before the first pulse: the first look of the manager at its products
    m_engine->Pump( NowMonotonicMs(), NowUtcMs() );
    m_shell->RefreshNews( NowUtcMs() );

    if ( !m_commandLine.GetProductId().IsNULLOrEmpty() )
    {
        m_shell->SetPreferredProduct( m_commandLine.GetProductId() );
        if ( m_commandLine.GetPlay() )
        {
            m_playProduct = m_commandLine.GetProductId();
            m_playPending = true;
            m_playGiveUpMs = NowMonotonicMs() + PlayWaitMs;
        }
    }
    if ( m_firstStart )
        OpenSettings();
    m_exitCode = EXIT_DONE;
    return true;
}

/*-------------------------------------------------------------------------*/

void
CLauncherApp::BuildShell( void )
{GUCEF_TRACE;

    m_shell = GUCEF_NEW CLauncherShellForm( m_gui.GetContext() );
    m_shell->Build();

    PRODMAN::CProductManager& manager = m_engine->GetManager();
    m_shell->SetContentFeed( m_engine->GetContentFeed(), m_engine->GetArtMountPath() );
    m_shell->SetActionSink( &m_engine->GetActionSink() );
    m_newsRunner.SetActiveStore( m_engine->GetStoreId() );
    m_shell->SetNewsActionRunner( &m_newsRunner );
    m_shell->SetNewsRequest( m_engine->GetStoreId(), m_settings.GetLanguage(), m_settings.GetFallbackLanguage(), m_settings.GetReducedData() );
    m_shell->SetStore( m_engine->GetStoreId(), m_engine->GetStoreName() );
    m_shell->SetReducedMotion( m_settings.GetReducedMotion() );
    m_shell->SetNewsAdvanceMs( m_settings.GetNewsAdvanceMs() );
    m_shell->SetProductManager( &manager );

    // the account button: when a sign in plugin is loaded
    CORE::CString::StringVector providers;
    AUTH::CAuthGlobal::Instance()->GetManager().GetOfferedProviders( providers );
    m_shell->SetAccountAvailable( !providers.empty() );

    TEventCallback launched( this, &CLauncherApp::OnProductLaunched );
    SubscribeTo( &manager, PRODMAN::CProductManager::ProductLaunchedEvent, launched );
    TEventCallback refreshed( this, &CLauncherApp::OnCatalogueRefreshed );
    SubscribeTo( &manager, PRODMAN::CProductManager::CatalogueRefreshedEvent, refreshed );
    SubscribeTo( &manager, PRODMAN::CProductManager::CatalogueRefreshFailedEvent, refreshed );
    TEventCallback selfChanged( this, &CLauncherApp::OnSelfUpdateChanged );
    SubscribeTo( &m_engine->GetSelfUpdate(), CLauncherSelfUpdate::StateChangedEvent, selfChanged );
    TEventCallback selfClose( this, &CLauncherApp::OnSelfUpdateClose );
    SubscribeTo( &m_engine->GetSelfUpdate(), CLauncherSelfUpdate::CloseRequestedEvent, selfClose );
    TEventCallback settingsRequested( this, &CLauncherApp::OnSettingsRequested );
    SubscribeTo( m_shell, CLauncherShellForm::SettingsRequestedEvent, settingsRequested );
    TEventCallback accountRequested( this, &CLauncherApp::OnAccountRequested );
    SubscribeTo( m_shell, CLauncherShellForm::AccountRequestedEvent, accountRequested );
    TEventCallback gear( this, &CLauncherApp::OnGearAction );
    SubscribeTo( m_shell, CLauncherShellForm::GearActionRequestedEvent, gear );
    TEventCallback apply( this, &CLauncherApp::OnSelfUpdateApply );
    SubscribeTo( m_shell, CLauncherShellForm::SelfUpdateApplyRequestedEvent, apply );

    ShowSelfUpdate();
}

/*-------------------------------------------------------------------------*/

void
CLauncherApp::ShowSelfUpdate( void )
{GUCEF_TRACE;

    if ( GUCEF_NULL == m_shell || GUCEF_NULL == m_engine )
        return;
    CLauncherSelfUpdate& update = m_engine->GetSelfUpdate();
    switch ( update.GetState() )
    {
        case CLauncherSelfUpdate::SELFUPDATE_REFUSED_STORE_MANAGED :
            m_shell->SetSelfUpdate( CLauncherShellForm::SELFUPDATEVIEW_STORE, m_engine->GetStoreName() );
            break;
        case CLauncherSelfUpdate::SELFUPDATE_AVAILABLE :
            m_shell->SetSelfUpdate( CLauncherShellForm::SELFUPDATEVIEW_AVAILABLE, update.GetAvailableVersion() );
            break;
        case CLauncherSelfUpdate::SELFUPDATE_PREPARING :
            m_shell->SetSelfUpdate( CLauncherShellForm::SELFUPDATEVIEW_PREPARING, CORE::CString::Empty );
            break;
        case CLauncherSelfUpdate::SELFUPDATE_STAGED :
            m_shell->SetSelfUpdate( CLauncherShellForm::SELFUPDATEVIEW_STAGED, update.GetAvailableVersion() );
            break;
        case CLauncherSelfUpdate::SELFUPDATE_HANDED_OVER :
            m_shell->SetSelfUpdate( CLauncherShellForm::SELFUPDATEVIEW_HANDED_OVER, CORE::CString::Empty );
            break;
        case CLauncherSelfUpdate::SELFUPDATE_FAILED :
            m_shell->SetSelfUpdate( CLauncherShellForm::SELFUPDATEVIEW_FAILED, update.GetStateReason() );
            break;
        default :
            m_shell->SetSelfUpdate( CLauncherShellForm::SELFUPDATEVIEW_HIDDEN, CORE::CString::Empty );
            break;
    }
}

/*-------------------------------------------------------------------------*/

void
CLauncherApp::Pump( void )
{GUCEF_TRACE;

    if ( m_finished || !m_started )
        return;
    const UInt64 begin = MT::PrecisionTickCount();
    const UInt64 nowMs = NowMonotonicMs();
    const UInt64 nowUtc = NowUtcMs();

    if ( GUCEF_NULL != m_engine && m_engine->IsInitialized() )
    {
        m_engine->Pump( nowMs, nowUtc );
        TakeForwardedCommandLines();

        // the state of the first look: loading until the first catalogue (or the failure) is there
        if ( GUCEF_NULL != m_shell )
        {
            const bool loading = !m_engine->GetManager().HasCatalogue() && !m_engine->IsCatalogueRefreshFailed() && !m_settings.GetCatalogueLocation().IsNULLOrEmpty();
            if ( m_shell->IsLoading() != loading )
                m_shell->SetLoading( loading );
        }

        // the program that was asked for with --play, as soon as it can be started
        if ( m_playPending && GUCEF_NULL != m_shell )
        {
            PRODMAN::CProductStatus status;
            if ( m_engine->GetManager().GetStatus( m_playProduct, status ) )
            {
                if ( status.HasAction( PRODMAN::CProductStatus::PRODUCTACTION_PLAY ) )
                {
                    CORE::CString reason;
                    m_playPending = false;
                    if ( !PlayProduct( m_playProduct, reason ) )
                        m_shell->ShowToast( CLauncherTexts::Format( CLauncherTexts::TEXT_LAUNCH_FAILED, status.GetName() ), true );
                }
                else
                if ( !IsBusyState( status.GetState() ) && m_engine->GetManager().HasCatalogue() && PRODMAN::CProductStatus::PRODUCTSTATE_UPDATE_AVAILABLE != status.GetState() )
                {
                    // nothing is going to make it ready by itself
                    m_playPending = false;
                    m_shell->ShowToast( CLauncherTexts::Format( CLauncherTexts::TEXT_LAUNCH_FAILED, status.GetName() ), true );
                }
            }
            if ( m_playPending && nowMs >= m_playGiveUpMs )
                m_playPending = false;
        }

        // close after launch: a product that started, or an address of a store that was opened for a launch plan
        CLauncherActionSink& sink = m_engine->GetActionSink();
        if ( m_closeAfterLaunch )
        {
            m_closeAfterLaunch = false;
            if ( m_settings.GetCloseAfterLaunch() )
                RequestClose();
        }
        if ( sink.GetUriOpenedCount() > m_playAcceptedSeen && sink.GetPlayAcceptedCount() > 0 )
        {
            m_playAcceptedSeen = sink.GetUriOpenedCount();
            if ( m_settings.GetCloseAfterLaunch() )
                RequestClose();
        }
    }

    // a GUI without a window gets its frames from here
    if ( !m_gui.GetContext() )
    {
    }
    else
    if ( m_gui.GetWindow().IsNULL() )
    {
        const UInt32 delta = m_lastPumpMs > 0 && nowMs > m_lastPumpMs ? (UInt32) ( nowMs - m_lastPumpMs ) : 16;
        m_gui.GetContext()->RenderFrame( delta > 250 ? 250 : delta );
        if ( GUCEF_NULL != m_gui.GetOverlay() )
            m_gui.GetOverlay()->RenderFrame( delta > 250 ? 250 : delta );
    }
    m_lastPumpMs = nowMs;

    if ( m_closeRequested )
        m_finished = true;

    const Float64 tookMs = (Float64) ( MT::PrecisionTickCount() - begin ) * 1000.0 / (Float64) MT::PrecisionTimerResolution();
    if ( tookMs > m_slowestPumpMs )
        m_slowestPumpMs = tookMs;
}

/*-------------------------------------------------------------------------*/

void
CLauncherApp::TakeForwardedCommandLines( void )
{GUCEF_TRACE;

    if ( GUCEF_NULL == m_instance || !m_instance->IsPrimary() )
        return;
    CORE::CSingleInstance::TArgumentsVector received;
    if ( !m_instance->PollForwardedArguments( received ) )
        return;
    for ( size_t i=0; i<received.size(); ++i )
    {
        CLauncherCommandLine forwarded;
        CORE::CString::StringVector arguments;
        for ( size_t a=0; a<received[ i ].size(); ++a )
            arguments.push_back( received[ i ][ a ] );
        CORE::CString reason;
        if ( !forwarded.Parse( arguments, reason ) )
        {
            GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, AppName << ": A command line of another start is refused: " << reason );
            continue;
        }
        ++m_received;
        GUCEF_LOG( CORE::LOGLEVEL_NORMAL, AppName << ": A command line of another start is taken over" << ( forwarded.GetProductId().IsNULLOrEmpty() ? CORE::CString::Empty : ": the product \"" + forwarded.GetProductId() + "\"" ) << ( forwarded.GetPlay() ? " (play)" : "" ) );
        ApplyCommandLine( forwarded );
    }
}

/*-------------------------------------------------------------------------*/

bool
CLauncherApp::ApplyCommandLine( const CLauncherCommandLine& commandLine )
{GUCEF_TRACE;

    if ( GUCEF_NULL == m_shell || commandLine.GetProductId().IsNULLOrEmpty() )
        return false;
    const bool selected = m_shell->SelectProduct( commandLine.GetProductId() );
    if ( !selected )
        m_shell->SetPreferredProduct( commandLine.GetProductId() );
    if ( commandLine.GetPlay() )
    {
        m_playProduct = commandLine.GetProductId();
        m_playPending = true;
        m_playGiveUpMs = NowMonotonicMs() + PlayWaitMs;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CLauncherApp::PlayProduct( const CORE::CString& productId, CORE::CString& reason )
{GUCEF_TRACE;

    if ( GUCEF_NULL == m_engine )
    {
        reason = "the launcher is not started";
        return false;
    }
    return m_engine->GetActionSink().Invoke( productId, PRODMAN::CProductStatus::PRODUCTACTION_PLAY, reason );
}

/*-------------------------------------------------------------------------*/

bool
CLauncherApp::UninstallProduct( const CORE::CString& productId, CORE::CString& reason )
{GUCEF_TRACE;

    if ( GUCEF_NULL == m_engine )
    {
        reason = "the launcher is not started";
        return false;
    }
    if ( !m_engine->GetActionSink().Uninstall( productId, reason ) )
    {
        if ( GUCEF_NULL != m_shell )
        {
            PRODMAN::CProductStatus status;
            const CORE::CString name = m_engine->GetManager().GetStatus( productId, status ) ? status.GetName() : productId;
            m_shell->ShowToast( CLauncherTexts::Format( CLauncherTexts::TEXT_UNINSTALL_REFUSED, name, reason ), true );
        }
        return false;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CLauncherApp::SelectProduct( const CORE::CString& productId, CORE::CString& reason )
{GUCEF_TRACE;

    if ( GUCEF_NULL == m_shell || !m_shell->SelectProduct( productId ) )
    {
        reason = "the product is not known";
        return false;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CLauncherApp::InstallProduct( const CORE::CString& productId, CORE::CString& reason )
{GUCEF_TRACE;

    if ( GUCEF_NULL == m_engine )
    {
        reason = "the launcher is not started";
        return false;
    }
    if ( GUCEF_NULL != m_shell )
        m_shell->SelectProduct( productId );
    return m_engine->GetActionSink().Invoke( productId, PRODMAN::CProductStatus::PRODUCTACTION_INSTALL, reason );
}

/*-------------------------------------------------------------------------*/

bool
CLauncherApp::ShowReleaseNotes( const CORE::CString& target, bool isLink, CORE::CString& reason )
{GUCEF_TRACE;

    // a link opens as it is; a product opens the page of its description (the info address of the catalogue)
    if ( isLink )
        return OpenUrl( target, reason );
    PRODMAN::CProductDefinition product;
    if ( GUCEF_NULL == m_engine || !m_engine->GetManager().GetProductDefinition( target, product ) )
    {
        reason = "the product is not known";
        return false;
    }
    if ( product.GetInfoUrl().IsNULLOrEmpty() )
    {
        reason = "the product has no page of release notes";
        return false;
    }
    return OpenUrl( product.GetInfoUrl(), reason );
}

/*-------------------------------------------------------------------------*/

bool
CLauncherApp::HasBusyProducts( void ) const
{GUCEF_TRACE;

    if ( GUCEF_NULL == m_engine || !m_engine->IsInitialized() )
        return false;
    PRODMAN::CProductStatus::TVector statuses;
    m_engine->GetManager().GetAllStatus( statuses );
    for ( size_t i=0; i<statuses.size(); ++i )
        if ( IsBusyState( statuses[ i ].GetState() ) )
            return true;
    return false;
}

/*-------------------------------------------------------------------------*/

void
CLauncherApp::PauseBusyProducts( void )
{GUCEF_TRACE;

    if ( GUCEF_NULL == m_engine )
        return;
    PRODMAN::CProductStatus::TVector statuses;
    m_engine->GetManager().GetAllStatus( statuses );
    for ( size_t i=0; i<statuses.size(); ++i )
    {
        if ( IsBusyState( statuses[ i ].GetState() ) && !statuses[ i ].IsPaused() )
        {
            CORE::CString reason;
            m_engine->GetManager().Pause( statuses[ i ].GetProductId(), reason );
        }
    }
}

/*-------------------------------------------------------------------------*/

void
CLauncherApp::AskToQuit( void )
{GUCEF_TRACE;

    if ( m_quitQuestionOpen )
        return;
    CORE::CString error;
    GUI::CGUIContext* overlay = m_gui.CreateOverlay( error );
    if ( GUCEF_NULL == overlay )
    {
        PauseBusyProducts();
        RequestClose();
        return;
    }
    if ( GUCEF_NULL == m_questionBox )
    {
        m_questionBox = GUCEF_NEW GUI::CMessageBoxForm( overlay );
        m_questionBox->Build();
        TEventCallback answered( this, &CLauncherApp::OnQuitAnswer );
        SubscribeTo( m_questionBox, GUI::CMessageBoxForm::ClosedEvent, answered );
    }
    m_quitQuestionOpen = m_questionBox->Open( CLauncherTexts::Get( CLauncherTexts::TEXT_TITLE ), CLauncherTexts::Get( CLauncherTexts::TEXT_QUIT_ASK ), GUI::CMessageBoxForm::MESSAGEBOXBUTTONS_YES_NO );
    if ( !m_quitQuestionOpen )
    {
        PauseBusyProducts();
        RequestClose();
    }
}

/*-------------------------------------------------------------------------*/

bool
CLauncherApp::IsQuitQuestionOpen( void ) const
{GUCEF_TRACE;

    return m_quitQuestionOpen;
}

/*-------------------------------------------------------------------------*/

void
CLauncherApp::OnQuitAnswer( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData )
{GUCEF_TRACE;

    // the box asks two things: whether to quit with downloads running and whether to remove an install
    if ( !m_pendingUninstall.IsNULLOrEmpty() )
    {
        const CORE::CString productId = m_pendingUninstall;
        m_pendingUninstall.Clear();
        if ( GUCEF_NULL != m_questionBox && GUI::CMessageBoxForm::MESSAGEBOXRESULT_YES == m_questionBox->GetResult() )
        {
            CORE::CString reason;
            UninstallProduct( productId, reason );
        }
        return;
    }
    m_quitQuestionOpen = false;
    if ( GUCEF_NULL != m_questionBox && GUI::CMessageBoxForm::MESSAGEBOXRESULT_YES == m_questionBox->GetResult() )
    {
        // the pause is what the engine keeps: the next start goes on from it
        PauseBusyProducts();
        RequestClose();
    }
}

/*-------------------------------------------------------------------------*/

void
CLauncherApp::OnWindowCloseRequested( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData )
{GUCEF_TRACE;

    // the window cannot go during its own notification: the closing is made at the next pump
    if ( HasBusyProducts() )
        AskToQuit();
    else
        RequestClose();
}

/*-------------------------------------------------------------------------*/

void
CLauncherApp::OnProductLaunched( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData )
{GUCEF_TRACE;

    // the close is made at the next pump, never inside this notification
    m_closeAfterLaunch = true;
}

/*-------------------------------------------------------------------------*/

void
CLauncherApp::OnCatalogueRefreshed( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData )
{GUCEF_TRACE;

    if ( GUCEF_NULL == m_shell || GUCEF_NULL == m_engine )
        return;
    if ( PRODMAN::CProductManager::CatalogueRefreshedEvent == eventId )
    {
        m_shell->SetCatalogueError( CORE::CString::Empty );
        m_shell->SetOffline( false, CORE::CString::Empty );
        m_shell->SetLoading( false );
        m_engine->GetContentFeed()->RequestRefresh();
    }
    else
    {
        // no source can be reached: what is known is shown with a notice, or the reason when nothing is
        const CORE::CString& reason = m_engine->GetCatalogueFailureReason();
        m_shell->SetLoading( false );
        if ( m_engine->GetManager().HasCatalogue() )
            m_shell->SetOffline( true, reason );
        else
            m_shell->SetCatalogueError( reason.IsNULLOrEmpty() ? CORE::CString( "the catalogue is not reachable" ) : reason );
    }
}

/*-------------------------------------------------------------------------*/

void
CLauncherApp::OnSelfUpdateChanged( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData )
{GUCEF_TRACE;

    ShowSelfUpdate();
}

/*-------------------------------------------------------------------------*/

void
CLauncherApp::OnSelfUpdateClose( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData )
{GUCEF_TRACE;

    // the helper has the apply: the launcher closes at the next pump so that it can replace the files
    RequestClose();
}

/*-------------------------------------------------------------------------*/

void
CLauncherApp::OnSelfUpdateApply( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData )
{GUCEF_TRACE;

    if ( GUCEF_NULL == m_engine )
        return;
    CORE::CString reason;
    if ( !m_engine->GetSelfUpdate().ApplyNow( reason ) && GUCEF_NULL != m_shell )
        m_shell->ShowToast( CLauncherTexts::Format( CLauncherTexts::TEXT_SELFUPDATE_FAILED, reason ), true );
}

/*-------------------------------------------------------------------------*/

void
CLauncherApp::OnSettingsRequested( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData )
{GUCEF_TRACE;

    OpenSettings();
}

/*-------------------------------------------------------------------------*/

void
CLauncherApp::OnAccountRequested( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData )
{GUCEF_TRACE;

    OpenAccount();
}

/*-------------------------------------------------------------------------*/

void
CLauncherApp::OnGearAction( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData )
{GUCEF_TRACE;

    CORE::TCloneableString* request = static_cast< CORE::TCloneableString* >( eventData );
    if ( GUCEF_NULL == request || GUCEF_NULL == m_engine )
        return;
    const CORE::CString prefix = "uninstall:";
    if ( !request->GetData().StartsWith( prefix ) )
        return;
    const CORE::CString productId = request->GetData().SubstrToIndex( prefix.Length(), false );

    // the question first: the files of the install are deleted
    CORE::CString reason;
    if ( !m_engine->GetActionSink().IsUninstallAllowed( productId, reason ) )
    {
        UninstallProduct( productId, reason );
        return;
    }
    CORE::CString error;
    GUI::CGUIContext* overlay = m_gui.CreateOverlay( error );
    if ( GUCEF_NULL == overlay )
    {
        UninstallProduct( productId, reason );
        return;
    }
    if ( GUCEF_NULL == m_questionBox )
    {
        m_questionBox = GUCEF_NEW GUI::CMessageBoxForm( overlay );
        m_questionBox->Build();
        TEventCallback answered( this, &CLauncherApp::OnQuitAnswer );
        SubscribeTo( m_questionBox, GUI::CMessageBoxForm::ClosedEvent, answered );
    }
    PRODMAN::CProductStatus status;
    const CORE::CString name = m_engine->GetManager().GetStatus( productId, status ) ? status.GetName() : productId;
    m_pendingUninstall = productId;
    m_questionBox->Open( CLauncherTexts::Get( CLauncherTexts::TEXT_UNINSTALL ), CLauncherTexts::Format( CLauncherTexts::TEXT_UNINSTALL_ASK, name ), GUI::CMessageBoxForm::MESSAGEBOXBUTTONS_YES_NO );
}

/*-------------------------------------------------------------------------*/

void
CLauncherApp::RequestClose( void )
{GUCEF_TRACE;

    m_closeRequested = true;
}

/*-------------------------------------------------------------------------*/

bool
CLauncherApp::IsCloseRequested( void ) const
{GUCEF_TRACE;

    return m_closeRequested;
}

/*-------------------------------------------------------------------------*/

bool
CLauncherApp::IsFinished( void ) const
{GUCEF_TRACE;

    return m_finished;
}

/*-------------------------------------------------------------------------*/

int
CLauncherApp::GetExitCode( void ) const
{GUCEF_TRACE;

    return m_exitCode;
}

/*-------------------------------------------------------------------------*/

void
CLauncherApp::StopGui( void )
{GUCEF_TRACE;

    if ( GUCEF_NULL != m_settingsForm )
    {
        GUCEF_DELETE m_settingsForm;
        m_settingsForm = GUCEF_NULL;
    }
    if ( GUCEF_NULL != m_loginForm )
    {
        GUCEF_DELETE m_loginForm;
        m_loginForm = GUCEF_NULL;
    }
    if ( GUCEF_NULL != m_questionBox )
    {
        GUCEF_DELETE m_questionBox;
        m_questionBox = GUCEF_NULL;
    }
    if ( GUCEF_NULL != m_shell )
    {
        GUCEF_DELETE m_shell;
        m_shell = GUCEF_NULL;
    }
    m_gui.Destroy();
}

/*-------------------------------------------------------------------------*/

void
CLauncherApp::Shutdown( void )
{GUCEF_TRACE;

    UnsubscribeAllFromObserver();
    StopGui();
    if ( GUCEF_NULL != m_engine )
    {
        GUCEF_DELETE m_engine;
        m_engine = GUCEF_NULL;
    }
    if ( GUCEF_NULL != m_instance )
    {
        m_instance->Release();
        GUCEF_DELETE m_instance;
        m_instance = GUCEF_NULL;
    }
    m_finished = true;
}

/*-------------------------------------------------------------------------*/

CLauncherEngine*
CLauncherApp::GetEngine( void )
{GUCEF_TRACE;

    return m_engine;
}

/*-------------------------------------------------------------------------*/

CLauncherShellForm*
CLauncherApp::GetShell( void )
{GUCEF_TRACE;

    return m_shell;
}

/*-------------------------------------------------------------------------*/

CLauncherGuiSetup&
CLauncherApp::GetGuiSetup( void )
{GUCEF_TRACE;

    return m_gui;
}

/*-------------------------------------------------------------------------*/

const CLauncherSettings&
CLauncherApp::GetSettings( void ) const
{GUCEF_TRACE;

    return m_settings;
}

/*-------------------------------------------------------------------------*/

const CLauncherCommandLine&
CLauncherApp::GetCommandLine( void ) const
{GUCEF_TRACE;

    return m_commandLine;
}

/*-------------------------------------------------------------------------*/

bool
CLauncherApp::IsPrimaryInstance( void ) const
{GUCEF_TRACE;

    return GUCEF_NULL != m_instance && m_instance->IsPrimary();
}

/*-------------------------------------------------------------------------*/

bool
CLauncherApp::HasForwardedCommandLine( void ) const
{GUCEF_TRACE;

    return m_forwarded;
}

/*-------------------------------------------------------------------------*/

UInt32
CLauncherApp::GetReceivedCommandLineCount( void ) const
{GUCEF_TRACE;

    return m_received;
}

/*-------------------------------------------------------------------------*/

Float64
CLauncherApp::GetSlowestPumpMs( void ) const
{GUCEF_TRACE;

    return m_slowestPumpMs;
}

/*-------------------------------------------------------------------------*/

bool
CLauncherApp::IsPlayPending( void ) const
{GUCEF_TRACE;

    return m_playPending;
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CLauncherApp::GetShotFile( void ) const
{GUCEF_TRACE;

    return m_shotFile;
}

/*-------------------------------------------------------------------------*/

GUI::CSettingsForm*
CLauncherApp::GetSettingsForm( void )
{GUCEF_TRACE;

    return m_settingsForm;
}

/*-------------------------------------------------------------------------*/

bool
CLauncherApp::IsSettingsOpen( void ) const
{GUCEF_TRACE;

    return GUCEF_NULL != m_settingsForm && m_settingsForm->IsVisible();
}

/*-------------------------------------------------------------------------*/

bool
CLauncherApp::SaveSettings( void )
{GUCEF_TRACE;

    if ( !m_settingsSavable )
        return false;
    VFS::CVFS& vfs = VFS::CVfsGlobal::Instance()->GetVfs();
    const CORE::CString path = CORE::CString( CLauncherEngine::AppMountPath ) + "/" + AppName + ".json";
    if ( !PATCHER::CVfsDocumentFile::StoreAtomically( vfs, path, m_settings, "json" ) )
    {
        GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, AppName << ": The settings cannot be written to \"" << path << "\"" );
        return false;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CLauncherApp::OpenAccount( void )
{GUCEF_TRACE;

    CORE::CString::StringVector providers;
    AUTH::CAuthGlobal::Instance()->GetManager().GetOfferedProviders( providers );
    if ( providers.empty() )
        return false;
    CORE::CString error;
    GUI::CGUIContext* overlay = m_gui.CreateOverlay( error );
    if ( GUCEF_NULL == overlay )
        return false;
    if ( GUCEF_NULL == m_loginForm )
    {
        m_loginForm = GUCEF_NEW AUTHGUI::CLoginForm( overlay );
        m_loginForm->Build();
        m_loginForm->SetAuthManager( &AUTH::CAuthGlobal::Instance()->GetManager() );
    }
    return m_loginForm->Open();
}

/*-------------------------------------------------------------------------*/

void
CLauncherApp::ApplySettingsAfterChange( void )
{GUCEF_TRACE;

    ApplyLanguage();
    if ( GUCEF_NULL != m_shell )
    {
        m_shell->SetReducedMotion( m_settings.GetReducedMotion() );
        m_shell->SetNewsAdvanceMs( m_settings.GetNewsAdvanceMs() );
        m_shell->SetNewsRequest( GUCEF_NULL != m_engine ? m_engine->GetStoreId() : CORE::CString( "direct" ), m_settings.GetLanguage(), m_settings.GetFallbackLanguage(), m_settings.GetReducedData() );
        m_shell->RefreshNews( NowUtcMs() );
    }
    SaveSettings();
}

/*-------------------------------------------------------------------------*/

void
CLauncherApp::OnSettingsPageApplied( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData )
{GUCEF_TRACE;

    GUI::CInstallSettingsForm* install = dynamic_cast< GUI::CInstallSettingsForm* >( notifier );
    if ( GUCEF_NULL != install )
    {
        const GUI::CInstallSettings& values = install->GetInstallSettings();
        m_settings.SetInstallBase( values.GetInstallLocation() );
        m_settings.SetDownloadLimitKiBPerSecond( values.GetDownloadLimitKiBPerSecond() );
        m_settings.SetUploadLimitKiBPerSecond( values.GetUploadLimitKiBPerSecond() );
        m_settings.SetParallelDownloads( values.GetParallelDownloads() );
        m_settings.SetAllowSeeding( values.GetAllowSeeding() );
        m_settings.SetSourceOrder( values.GetSourceOrder() );
        switch ( values.GetAutoUpdateMode() )
        {
            case GUI::AUTOUPDATEMODE_OFF : m_settings.SetDefaultUpdatePolicy( "manual" ); break;
            case GUI::AUTOUPDATEMODE_DOWNLOAD_ONLY : m_settings.SetDefaultUpdatePolicy( "download-only" ); break;
            default : m_settings.SetDefaultUpdatePolicy( "automatic" ); break;
        }
    }
    GUI::CVideoSettingsForm* video = dynamic_cast< GUI::CVideoSettingsForm* >( notifier );
    if ( GUCEF_NULL != video )
        m_gui.ApplyVideoSettings( video->GetVideoSettings() );
    ApplySettingsAfterChange();
}

/*-------------------------------------------------------------------------*/

void
CLauncherApp::OnSettingsClosed( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

bool
CLauncherApp::OpenSettings( void )
{GUCEF_TRACE;

    if ( GUCEF_NULL == m_shell )
        return false;
    CORE::CString error;
    GUI::CGUIContext* overlay = m_gui.CreateOverlay( error );
    if ( GUCEF_NULL == overlay )
    {
        GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, AppName << ": The settings cannot be shown: " << error );
        return false;
    }
    if ( GUCEF_NULL == m_settingsForm )
    {
        GUI::CSettingsForm::RegisterStandardPages();
        // the pages are added before the form is built: it builds them with its own layout
        m_settingsForm = GUCEF_NEW GUI::CSettingsForm( overlay );
        m_settingsForm->SetTitle( CLauncherTexts::Get( CLauncherTexts::TEXT_SETTINGS ) );

        CLauncherSettingsPageForm* launcherPage = GUCEF_NEW CLauncherSettingsPageForm( &m_settings );
        m_settingsForm->AddPage( launcherPage );
        TEventCallback applied( this, &CLauncherApp::OnSettingsPageApplied );
        SubscribeTo( launcherPage, GUI::CSettingsPageForm::SettingsAppliedEvent, applied );

        GUI::CSettingsPageForm* general = m_settingsForm->AddPage( "General" );
        GUI::CSettingsPageForm* video = m_settingsForm->AddPage( "Video" );
        GUI::CSettingsPageForm* install = m_settingsForm->AddPage( "Install" );
        if ( GUCEF_NULL != video )
        {
            GUI::CVideoSettingsForm* videoPage = static_cast< GUI::CVideoSettingsForm* >( video );
            videoPage->SetVideoSettings( m_gui.GetVideoSettings() );
            if ( !m_gui.GetWindow().IsNULL() )
                videoPage->SetWindow( m_gui.GetWindowDriver(), m_gui.GetWindow() );
            SubscribeTo( video, GUI::CSettingsPageForm::SettingsAppliedEvent, applied );
        }
        if ( GUCEF_NULL != install )
        {
            GUI::CInstallSettingsForm* installPage = static_cast< GUI::CInstallSettingsForm* >( install );
            GUI::CInstallSettings values;
            values.SetInstallLocation( m_settings.GetInstallBase() );
            values.SetDownloadLimitKiBPerSecond( m_settings.GetDownloadLimitKiBPerSecond() );
            values.SetUploadLimitKiBPerSecond( m_settings.GetUploadLimitKiBPerSecond() );
            values.SetParallelDownloads( m_settings.GetParallelDownloads() );
            values.SetAllowSeeding( m_settings.GetAllowSeeding() );
            values.SetSourceOrder( m_settings.GetSourceOrder() );
            if ( "automatic" == m_settings.GetDefaultUpdatePolicy() )
                values.SetAutoUpdateMode( GUI::AUTOUPDATEMODE_INSTALL );
            else
            if ( "download-only" == m_settings.GetDefaultUpdatePolicy() )
                values.SetAutoUpdateMode( GUI::AUTOUPDATEMODE_DOWNLOAD_ONLY );
            else
                values.SetAutoUpdateMode( GUI::AUTOUPDATEMODE_OFF );
            installPage->SetInstallSettings( values );
            PRODMAN::TUpdateRepositorySettingsVector repositories;
            m_settings.GetEffectiveRepositories( repositories );
            GUI::CInstallSettingsForm::TStringVector sources;
            for ( size_t i=0; i<repositories.size(); ++i )
                sources.push_back( repositories[ i ].id );
            installPage->SetAvailableSources( sources );
            SubscribeTo( install, GUI::CSettingsPageForm::SettingsAppliedEvent, applied );
        }
        (void) general;
    }
    return m_settingsForm->Open( m_firstStart ? CLauncherTexts::Get( CLauncherTexts::TEXT_PAGE_LAUNCHER ) : CORE::CString::Empty ) || m_settingsForm->Open();
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CLauncherApp::GetClassTypeName( void ) const
{GUCEF_TRACE;

    static const CORE::CString typeName = "GUCEF::LAUNCHER::CLauncherApp";
    return typeName;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace LAUNCHER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

