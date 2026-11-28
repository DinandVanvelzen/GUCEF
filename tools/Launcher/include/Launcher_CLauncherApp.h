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

#ifndef LAUNCHER_CLAUNCHERAPP_H
#define LAUNCHER_CLAUNCHERAPP_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CEVENTAGGREGATETRIGGER_H
#include "gucefCORE_CEventAggregateTrigger.h"
#define GUCEF_CORE_CEVENTAGGREGATETRIGGER_H
#endif /* GUCEF_CORE_CEVENTAGGREGATETRIGGER_H ? */

#ifndef GUCEF_CORE_CSINGLEINSTANCE_H
#include "gucefCORE_CSingleInstance.h"
#define GUCEF_CORE_CSINGLEINSTANCE_H
#endif /* GUCEF_CORE_CSINGLEINSTANCE_H ? */

#ifndef GUCEF_GUI_CMESSAGEBOXFORM_H
#include "gucefGUI_CMessageBoxForm.h"
#define GUCEF_GUI_CMESSAGEBOXFORM_H
#endif /* GUCEF_GUI_CMESSAGEBOXFORM_H ? */

#ifndef GUCEF_GUI_CSETTINGSFORM_H
#include "gucefGUI_CSettingsForm.h"
#define GUCEF_GUI_CSETTINGSFORM_H
#endif /* GUCEF_GUI_CSETTINGSFORM_H ? */

#ifndef LAUNCHER_CLAUNCHERCOMMANDLINE_H
#include "Launcher_CLauncherCommandLine.h"
#define LAUNCHER_CLAUNCHERCOMMANDLINE_H
#endif /* LAUNCHER_CLAUNCHERCOMMANDLINE_H ? */

#ifndef LAUNCHER_CLAUNCHERSETTINGS_H
#include "Launcher_CLauncherSettings.h"
#define LAUNCHER_CLAUNCHERSETTINGS_H
#endif /* LAUNCHER_CLAUNCHERSETTINGS_H ? */

#ifndef LAUNCHER_CLAUNCHERENGINE_H
#include "Launcher_CLauncherEngine.h"
#define LAUNCHER_CLAUNCHERENGINE_H
#endif /* LAUNCHER_CLAUNCHERENGINE_H ? */

#ifndef LAUNCHER_CLAUNCHERGUISETUP_H
#include "Launcher_CLauncherGuiSetup.h"
#define LAUNCHER_CLAUNCHERGUISETUP_H
#endif /* LAUNCHER_CLAUNCHERGUISETUP_H ? */

#ifndef LAUNCHER_CLAUNCHERSHELLFORM_H
#include "Launcher_CLauncherShellForm.h"
#define LAUNCHER_CLAUNCHERSHELLFORM_H
#endif /* LAUNCHER_CLAUNCHERSHELLFORM_H ? */

#ifndef LAUNCHER_CNEWSACTIONRUNNER_H
#include "Launcher_CNewsActionRunner.h"
#define LAUNCHER_CNEWSACTIONRUNNER_H
#endif /* LAUNCHER_CNEWSACTIONRUNNER_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF { namespace AUTHGUI { class CLoginForm; } }

namespace GUCEF {
namespace LAUNCHER {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  The Launcher program (PatcherLauncher design section 4), composed of the engine (CLauncherEngine: gucefPRODMAN with the
 *  settings), the window (CLauncherGuiSetup, CLauncherShellForm), the news actions, the update of the launcher itself, the
 *  single instance and the captures of --shot. It starts on a CEventAggregateTrigger over the first cycle of the application and the
 *  readiness of the VFS (RegisterEventHandlers()); a test calls Start() itself. The main loop pulses the application and calls Pump().
 *
 *  What Start() does, by the command line:
 *  - --apply-self-update <target>: the helper of the update of the launcher, without a window: the update of the target is
 *    made in this process and the exit code says how it went (CLauncherSelfUpdate::RunApplyHelper()).
 *  - --shot <state> <file.png>: the state is made on the Null driver of gucefGUI (the software renderer) with made up products and
 *    art, one frame is captured, written as PNG, and the program ends.
 *  - otherwise: the single instance is taken (a second start gives its command line to the first and ends), the engine is
 *    started, the window opens at once with the state "loading", and the catalogue and the content load on pools while the pulse
 *    goes on; --product selects a product and with --play the product is started as soon as it can be.
 *
 *  Close after launch: when a product was started (ProductLaunchedEvent of the manager, or the address of a store opened for a launch plan of
 *  a store) and the setting says so, the launcher asks itself to close at the next Pump(), never from inside an event; so does the
 *  window being closed (with a question when downloads run: they are paused and the pause is what the next start resumes), and
 *  the hand over of the update of the launcher to its helper.
 *
 *  Pump() never blocks: it pumps the engine, runs the frame of a window-less GUI, takes what a second start forwarded and keeps the
 *  time the slowest call took (GetSlowestPumpMs()), which the tests bound while a download runs.
 *
 *  For the thread of the pulse.
 */
class CLauncherApp : public CORE::CObservingNotifier ,
                     public CINewsActionHandler
{
    public:

    static const char* const AppName;

    enum EExitCode
    {
        EXIT_DONE = 0       ,
        EXIT_FAILED = 1     ,
        EXIT_USAGE = 2
    };

    /** The name of the single instance lock */
    static const char* const InstanceName;

    explicit CLauncherApp( const CLauncherCommandLine& commandLine );

    virtual ~CLauncherApp() GUCEF_VIRTUAL_OVERRIDE;

    // ---- before Start() -------------------------------------------------------------------------------------------

    /** The settings, ready: the command line is put over them */
    void SetSettings( const CLauncherSettings& settings );

    /** Reads the settings of the file system: the defaults next to the program with the file of the user over them; false with the reason */
    bool LoadSettings( const CORE::CString& defaultsPath, const CORE::CString& userPath, CORE::CString& reason );

    /** The files of this run: for the helper of the self update, and whether the settings may be written back (only the file of the user, not a --config file) */
    void SetFiles( const CORE::CString& configPath, const CORE::CString& bootstrapPath, const CORE::CString& logFile, bool settingsSavable );

    /** The folder the lock and the command file of the single instance are in; empty for the default of gucefCORE */
    void SetInstanceFolder( const CORE::CString& nativeFolder );

    /** The first start of the launcher on this machine: the settings window opens at the page of the launcher */
    void SetFirstStart( bool firstStart );

    /** The start waits for the first cycle of the application and the VFS */
    void RegisterEventHandlers( void );

    /** Does what the command line says; false with the reason in the log when it could not (the exit code is set) */
    bool Start( void );

    // ---- while it runs --------------------------------------------------------------------------------------------

    /** One look at everything, on every pulse of the owner */
    void Pump( void );

    void RequestClose( void );

    bool IsCloseRequested( void ) const;

    /** The work is done: the program ends */
    bool IsFinished( void ) const;

    int GetExitCode( void ) const;

    /** Takes the window and the engine down; for the end of the program, on a pulse */
    void Shutdown( void );

    // ---- what happened, for the program and the tests -------------------------------------------------------------

    CLauncherEngine* GetEngine( void );

    CLauncherShellForm* GetShell( void );

    CLauncherGuiSetup& GetGuiSetup( void );

    const CLauncherSettings& GetSettings( void ) const;

    const CLauncherCommandLine& GetCommandLine( void ) const;

    /** Whether this process holds the single instance lock; false after it handed its command line to the first and for a capture */
    bool IsPrimaryInstance( void ) const;

    /** Whether this start gave its command line to a running launcher */
    bool HasForwardedCommandLine( void ) const;

    /** How many command lines of other starts this one took and carried out */
    UInt32 GetReceivedCommandLineCount( void ) const;

    /** The time the slowest Pump() took, in milliseconds (microsecond resolution) */
    Float64 GetSlowestPumpMs( void ) const;

    /** Whether the window was asked to close and the launcher waits for the answer about the downloads */
    bool IsQuitQuestionOpen( void ) const;

    /** Whether the command line asked for a product to be played and it is not started yet */
    bool IsPlayPending( void ) const;

    /** The path of a capture that was written, empty when none */
    const CORE::CString& GetShotFile( void ) const;

    // ---- the actions ---------------------------------------------------------------------------------------------

    /** Opens the settings window over the shell (the pages: General, Video, Downloads & installs, Launcher; the launcher has no audio and no keys to rebind, so those pages are not shown) */
    bool OpenSettings( void );

    /** Opens the window of the accounts when a sign in plugin is loaded */
    bool OpenAccount( void );

    /** Takes a command line of another start: select the product, play it */
    bool ApplyCommandLine( const CLauncherCommandLine& commandLine );

    /** Starts the product when it can be started; false with the reason */
    bool PlayProduct( const CORE::CString& productId, CORE::CString& reason );

    /** Removes the install of a product (what the options menu asks for after the question); false with the reason */
    bool UninstallProduct( const CORE::CString& productId, CORE::CString& reason );

    /** The settings window, NULL until it was opened the first time */
    GUI::CSettingsForm* GetSettingsForm( void );

    /** Whether the settings window is open */
    bool IsSettingsOpen( void ) const;

    /** Writes the settings of the user back (only when the settings come from the file of the user); false when they are not savable or the write failed */
    bool SaveSettings( void );

    /** Puts the language of the settings in the texts, from the folder of translations */
    void ApplyLanguage( void );

    // ---- the news actions (CINewsActionHandler) ------------------------------------------------------------------

    virtual bool SelectProduct( const CORE::CString& productId, CORE::CString& reason ) GUCEF_VIRTUAL_OVERRIDE;
    virtual bool InstallProduct( const CORE::CString& productId, CORE::CString& reason ) GUCEF_VIRTUAL_OVERRIDE;
    virtual bool ShowReleaseNotes( const CORE::CString& target, bool isLink, CORE::CString& reason ) GUCEF_VIRTUAL_OVERRIDE;

    virtual const CORE::CString& GetClassTypeName( void ) const GUCEF_VIRTUAL_OVERRIDE;

    private:

    typedef CORE::CTEventHandlerFunctor< CLauncherApp > TEventCallback;

    bool RunShot( void );
    bool RunHelper( void );
    bool StartLauncher( void );
    bool OpenGui( CORE::CString& error );
    void BuildShell( void );
    void ShowSelfUpdate( void );
    void TakeForwardedCommandLines( void );
    bool HasBusyProducts( void ) const;
    void PauseBusyProducts( void );
    void AskToQuit( void );
    void ApplySettingsAfterChange( void );
    void StopGui( void );

    void OnWorkStartTrigger( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData );
    void OnWindowCloseRequested( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData );
    void OnProductLaunched( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData );
    void OnCatalogueRefreshed( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData );
    void OnSelfUpdateChanged( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData );
    void OnSelfUpdateClose( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData );
    void OnSettingsRequested( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData );
    void OnAccountRequested( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData );
    void OnGearAction( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData );
    void OnSelfUpdateApply( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData );
    void OnQuitAnswer( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData );
    void OnSettingsPageApplied( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData );
    void OnSettingsClosed( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData );

    CLauncherApp( const CLauncherApp& src );                /**< not implemented */
    CLauncherApp& operator=( const CLauncherApp& src );     /**< not implemented */

    CLauncherCommandLine m_commandLine;
    CLauncherSettings m_settings;
    bool m_settingsSet;
    CORE::CString m_configPath;
    CORE::CString m_bootstrapPath;
    CORE::CString m_logFile;
    bool m_settingsSavable;
    CORE::CString m_instanceFolder;
    bool m_firstStart;
    CORE::CEventAggregateTrigger m_workStartTrigger;
    bool m_started;
    bool m_finished;
    bool m_closeRequested;
    bool m_closeAfterLaunch;
    UInt32 m_playAcceptedSeen;
    int m_exitCode;
    CORE::CSingleInstance* m_instance;
    bool m_forwarded;
    UInt32 m_received;
    CLauncherEngine* m_engine;
    CLauncherGuiSetup m_gui;
    CLauncherShellForm* m_shell;
    CNewsActionRunner m_newsRunner;
    GUI::CMessageBoxForm* m_questionBox;
    GUI::CSettingsForm* m_settingsForm;
    AUTHGUI::CLoginForm* m_loginForm;
    CORE::CString m_pendingUninstall;
    CORE::CString m_playProduct;
    bool m_playPending;
    UInt64 m_playGiveUpMs;
    bool m_quitQuestionOpen;
    Float64 m_slowestPumpMs;
    UInt64 m_lastPumpMs;
    CORE::CString m_shotFile;
    bool m_pulseFrame;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace LAUNCHER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* LAUNCHER_CLAUNCHERAPP_H ? */
