/*
 *  AssetWorkbenchLib: the application of the workbench: command line, settings, mounts, the window and the capture or the interactive session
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

#ifndef ASSETWORKBENCHLIB_CWORKBENCHAPP_H
#define ASSETWORKBENCHLIB_CWORKBENCHAPP_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_H
#include "gucefCORE.h"
#define GUCEF_CORE_H
#endif /* GUCEF_CORE_H ? */

#ifndef GUCEF_CORE_CEVENTAGGREGATETRIGGER_H
#include "gucefCORE_CEventAggregateTrigger.h"
#define GUCEF_CORE_CEVENTAGGREGATETRIGGER_H
#endif /* GUCEF_CORE_CEVENTAGGREGATETRIGGER_H ? */

#ifndef GUCEF_CORE_CGLOBALLYCONFIGURABLE_H
#include "gucefCORE_CGloballyConfigurable.h"
#define GUCEF_CORE_CGLOBALLYCONFIGURABLE_H
#endif /* GUCEF_CORE_CGLOBALLYCONFIGURABLE_H ? */

#ifndef GUCEF_GUI_CVIDEOSETTINGS_H
#include "gucefGUI_CVideoSettings.h"
#define GUCEF_GUI_CVIDEOSETTINGS_H
#endif /* GUCEF_GUI_CVIDEOSETTINGS_H ? */

#ifndef GUCEF_GUI_CGENERALSETTINGS_H
#include "gucefGUI_CGeneralSettings.h"
#define GUCEF_GUI_CGENERALSETTINGS_H
#endif /* GUCEF_GUI_CGENERALSETTINGS_H ? */

#ifndef GUCEF_GUI_CWINDOWCONTEXT_H
#include "gucefGUI_CWindowContext.h"
#define GUCEF_GUI_CWINDOWCONTEXT_H
#endif /* GUCEF_GUI_CWINDOWCONTEXT_H ? */

#ifndef GUCEF_GUI_CIGUICONTEXT_H
#include "gucefGUI_CIGUIContext.h"
#define GUCEF_GUI_CIGUICONTEXT_H
#endif /* GUCEF_GUI_CIGUICONTEXT_H ? */

#ifndef ASSETWORKBENCHLIB_CIWORKBENCHSTAGEBACKEND_H
#include "AssetWorkbenchLib_CIWorkbenchStageBackend.h"
#define ASSETWORKBENCHLIB_CIWORKBENCHSTAGEBACKEND_H
#endif /* ASSETWORKBENCHLIB_CIWORKBENCHSTAGEBACKEND_H ? */

#ifndef ASSETWORKBENCHLIB_CASSETMOUNTER_H
#include "AssetWorkbenchLib_CAssetMounter.h"
#define ASSETWORKBENCHLIB_CASSETMOUNTER_H
#endif /* ASSETWORKBENCHLIB_CASSETMOUNTER_H ? */

#ifndef ASSETWORKBENCHLIB_CASSETCAPTURE_H
#include "AssetWorkbenchLib_CAssetCapture.h"
#define ASSETWORKBENCHLIB_CASSETCAPTURE_H
#endif /* ASSETWORKBENCHLIB_CASSETCAPTURE_H ? */

#ifndef ASSETWORKBENCHLIB_CASSETSOURCESSETTINGS_H
#include "AssetWorkbenchLib_CAssetSourcesSettings.h"
#define ASSETWORKBENCHLIB_CASSETSOURCESSETTINGS_H
#endif /* ASSETWORKBENCHLIB_CASSETSOURCESSETTINGS_H ? */

#ifndef ASSETWORKBENCHLIB_CWORKBENCHCREDENTIALS_H
#include "AssetWorkbenchLib_CWorkbenchCredentials.h"
#define ASSETWORKBENCHLIB_CWORKBENCHCREDENTIALS_H
#endif /* ASSETWORKBENCHLIB_CWORKBENCHCREDENTIALS_H ? */

#ifndef ASSETWORKBENCHLIB_CCAPTURERESULTDOCUMENT_H
#include "AssetWorkbenchLib_CCaptureResultDocument.h"
#define ASSETWORKBENCHLIB_CCAPTURERESULTDOCUMENT_H
#endif /* ASSETWORKBENCHLIB_CCAPTURERESULTDOCUMENT_H ? */

#ifndef ASSETWORKBENCHLIB_CPHOTOBOOTHCOMMANDLINE_H
#include "AssetWorkbenchLib_CPhotoboothCommandLine.h"
#define ASSETWORKBENCHLIB_CPHOTOBOOTHCOMMANDLINE_H
#endif /* ASSETWORKBENCHLIB_CPHOTOBOOTHCOMMANDLINE_H ? */

#ifndef ASSETWORKBENCHLIB_CPHOTOBOOTHLIMITS_H
#include "AssetWorkbenchLib_CPhotoboothLimits.h"
#define ASSETWORKBENCHLIB_CPHOTOBOOTHLIMITS_H
#endif /* ASSETWORKBENCHLIB_CPHOTOBOOTHLIMITS_H ? */

#ifndef ASSETWORKBENCHLIB_CWORKBENCHSHELL_H
#include "AssetWorkbenchLib_CWorkbenchShell.h"
#define ASSETWORKBENCHLIB_CWORKBENCHSHELL_H
#endif /* ASSETWORKBENCHLIB_CWORKBENCHSHELL_H ? */

#ifndef ASSETWORKBENCHLIB_CWORKBENCHSETTINGSLAYER_H
#include "AssetWorkbenchLib_CWorkbenchSettingsLayer.h"
#define ASSETWORKBENCHLIB_CWORKBENCHSETTINGSLAYER_H
#endif /* ASSETWORKBENCHLIB_CWORKBENCHSETTINGSLAYER_H ? */

#ifndef ASSETWORKBENCHLIB_CWORKBENCHTARGETWINDOWSET_H
#include "AssetWorkbenchLib_CWorkbenchTargetWindowSet.h"
#define ASSETWORKBENCHLIB_CWORKBENCHTARGETWINDOWSET_H
#endif /* ASSETWORKBENCHLIB_CWORKBENCHTARGETWINDOWSET_H ? */

#ifndef ASSETWORKBENCHLIB_CWORKBENCHWINDOWINPUT_H
#include "AssetWorkbenchLib_CWorkbenchWindowInput.h"
#define ASSETWORKBENCHLIB_CWORKBENCHWINDOWINPUT_H
#endif /* ASSETWORKBENCHLIB_CWORKBENCHWINDOWINPUT_H ? */

#ifndef ASSETWORKBENCHLIB_CWORKBENCHHEADLESSHOST_H
#include "AssetWorkbenchLib_CWorkbenchHeadlessHost.h"
#define ASSETWORKBENCHLIB_CWORKBENCHHEADLESSHOST_H
#endif /* ASSETWORKBENCHLIB_CWORKBENCHHEADLESSHOST_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF { namespace GUI { class CGUIInputAdapter; } }
namespace GUCEF { namespace INPUT { class CInputContext; } }
namespace GUCEF { namespace ASSETWORKBENCH { class CWorkbenchAgentAccess; } }

namespace GUCEF {
namespace ASSETWORKBENCH {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  The asset workbench as an application. The command line:
 *
 *      <path>...                       folders, archives (zip, unitypackage, ...) or files of the disk to open at the start, as the open dialogs do
 *      --mount <mountPoint>=<source>   a folder, an archive (zip, unitypackage, ...) or the VFS path of an archive in an earlier mount; repeatable
 *      --open <vfs path>               an asset to show at the start
 *      --renderer <name>               OpenGL or Vulkan (the renderer of the video settings otherwise)
 *      --cook-target <target>          ogre or ogrenext: the cook target the window shows, and so the stage backend that draws it (the member
 *                                      startCookTarget of the settings, else ogre, otherwise); a value that is no cook target is reported and
 *                                      ignored, a target without a usable backend gives the window of another one, with a report entry
 *      --capture <folder> <vfs path>...  headless: a contact sheet PNG per asset into the folder, then exit
 *      --capture-result <file.json>    with --capture: what was written and what failed, with bounds and statistics (CCaptureResultDocument)
 *      --capture-stage <stage>         with --capture: source, intermediate or cooked; the label of the entries of the result. What is
 *                                      captured is what the mounts give; with source and intermediate no cooked output of a store takes the
 *                                      place of the file that is asked for
 *      --capture-deadline <ms>         with --capture: the process ends with exit code 6 when the run takes longer than this
 *      --thumbnail-cache <folder>      where the thumbnails are kept (the cache folder of the user otherwise)
 *      --tile <pixels>                 the size of one view of a contact sheet (256)
 *      --offscreen                     no window on the screen (always when --capture runs without a display)
 *      --ingest <path>                 a folder or archive (VFS path or path of the disk) to add to the primary store after the start; repeatable
 *      --search <text>                 the text to search the primary store for once the ingests are done
 *      --screenshot <file.png>         writes the window to the file once the ingests and the search are done, then exits
 *      --store-endpoint <host:port>    connect to the remote asset store service at this address (this computer has to be paired), also before the script of --ingest, --search
 *                                      and --screenshot goes on; the address of the settings otherwise (worker.lan:47400)
 *      --store-pair-code <code>        pair this computer with the service at --store-endpoint (or the address of the settings) with the one-time code of a pairing window of
 *                                      the server, then connect; for scripted runs (the code is blanked in the argument list once it is read)
 *      --headless --mcp stdio|tcp[:port]|https[:port]
 *                                      no window and no input: the session is served to one agent over MCP (CWorkbenchHeadlessHost);
 *                                      https with --mcp-tls-cert, --mcp-tls-key, --mcp-tls-ca, --mcp-bind and --mcp-allowed-host,
 *                                      with --store-endpoint for a remote store; --mcp-token-file, --mcp-exposure or --mcp-groups,
 *                                      --mcp-profile, --state-dir and --idle-pulse-hz tune it; the section "AssetToolSet" of the settings
 *                                      holds the tool roots (upload folders with their licence class). The run ends when standard input
 *                                      closes (stdio), on SIGTERM or SIGINT
 *      --bootstrap <file>, --config <file>, --log <file>, --help
 *
 *  With a window the settings (General, Agent access; off by default) let an agent of this computer work in the running
 *  workbench (CWorkbenchAgentAccess); --state-dir names the folder of its token, exposure and endpoint files
 *  ($APPDATADIR$/AssetWorkbench/agent otherwise).
 *
 *  With --capture no GUI is made: the window is only the place Ogre draws in, and it is Ogre's own headless surface when there is no
 *  display. The exit code is 0 when every sheet was written, 3 when one was not, 2 and above 3 for a start that failed, 6 when
 *  the time of --capture-deadline passed.
 *  With --headless the exit code is 0 after a stop, 2 for options that cannot be read, 3 when the section "AssetToolSet" of the
 *  settings is refused and 4 when the renderer or the transport did not start.
 *
 *  Sign in: the sessions of the online stores that sign in on a web site are kept in a key file store and the passwords the owner saves in a
 *  keyring code store, both in the folder "Auth" of the settings folder (CWorkbenchCredentials), installed for the store plugins from the
 *  start and locked when the workbench ends; the sign in itself is the business of the sources tab (CWorkbenchSignIn).
 *
 *  Settings: section "AssetWorkbench" (thumbnailCache, captureTileSize, startCookTarget, RecentLocations: the places that were opened lately, the layout, and the preferences
 *  of CWorkbenchPreferences: PrivatePluginsDir, DisabledStores, Shortcuts), "AssetSources" (the primary store, the downloads, the formats
 *  to prefer, the idle lock of the keyring, see CAssetSourcesSettings), "VideoSettings", "GeneralSettings", "AudioSettings" and "Main/AppArgs"
 *  (minimalLogLevel, logFile). The section "Ogre" belongs to the Ogre support library.
 */
class ASSETWORKBENCHLIB_PUBLIC_CPP CWorkbenchApp : public CORE::CGloballyConfigurable ,
                                             public CORE::CObserver
{
    public:

    typedef CORE::CTEventHandlerFunctor< CWorkbenchApp > TEventCallback;

    static const CORE::CString ClassTypeName;
    static const CORE::CString AppName;             /**< "AssetWorkbench": the settings section and the names of the config files */
    static const CORE::CString WindowTitle;

    CWorkbenchApp( int argc, char** argv );

    virtual ~CWorkbenchApp() GUCEF_VIRTUAL_OVERRIDE;

    /** Reads the command line; false when it cannot be read or help was asked for */
    bool ParseCommandLine( void );

    static void LogUsage( void );

    /** Whether the workbench draws without a window on the screen: --offscreen, --headless, or a capture without a display */
    bool IsOffscreen( void ) const;

    /** When drawing offscreen: leaves the display, before the render system plugins are loaded. Their EGL support takes
     *  the X11 or Wayland display as soon as DISPLAY or WAYLAND_DISPLAY is set, empty or not, when they are loaded */
    void LeaveDisplayWhenOffscreen( void );

    /** The workbench starts when the application runs and the VFS is ready (after the global config is loaded) */
    void RegisterEventHandlers( void );

    /** The console log of the general settings, as soon as the settings are loaded */
    void ApplyLogSettings( void );

    const CORE::CString& GetBootstrapConfigFile( void ) const;
    const CORE::CString& GetConfigFile( void ) const;
    Int32 GetMinimalLogLevel( void ) const;
    const CORE::CString& GetLogFile( void ) const;
    Int32 GetExitCode( void ) const;
    bool IsCapturing( void ) const;

    /** Whether the workbench wants to end: its window was closed, the capture is done or the start failed */
    bool IsFinished( void ) const;

    /** --headless: the session is served over MCP without a window */
    bool IsHeadless( void ) const;

    /** --headless --mcp stdio: standard output carries MCP only */
    bool IsMcpStdio( void ) const;

    /** How long the program waits between pulses of the application: longer while a headless workbench is idle */
    UInt32 GetPulseIntervalMs( void ) const;

    /** The host of a headless run once it started, GUCEF_NULL otherwise */
    CWorkbenchHeadlessHost* GetHeadlessHost( void ) const;

    /** The agent access of the window, GUCEF_NULL for a headless run and a capture */
    CWorkbenchAgentAccess* GetAgentAccess( void ) const;

    static const UInt32 PulseIntervalMs = 4;        /**< the wait between pulses of the application while the workbench works */

    /**
     *  Takes everything the workbench made down: the input, the forms, the render paths, the window and the mounts. It is not done in a
     *  pulse of the application, as the windows and the GUI have not left the notifications of the pulse generator then: the program
     *  pulses the application itself until IsFinished(), calls this and then stops the application, while Ogre is still there
     *  (the destructor does it as well, when the program did not)
     */
    void Shutdown( void );

    static const UInt32 OffscreenFrameRate = 60;    /**< the frames per second of a window that is on no screen, when the video settings name none */

    /** The video settings of the window for how the run draws: on no screen (offscreen) and/or only to capture pictures */
    static void ApplyDrawingSettings( GUI::CVideoSettings& settings, bool offscreen, bool capturing );

    /** What the command line asked for, for tests */
    const CORE::CString::StringVector& GetMountSpecs( void ) const;
    const CORE::CString::StringVector& GetCaptureAssets( void ) const;
    const CORE::CString::StringVector& GetOpenLocations( void ) const;
    GUI::CRecentLocations& GetRecentLocations( void );
    /** The preferences of the owner and the general settings as the settings window has them now, for tests */
    const CWorkbenchPreferences& GetPreferences( void ) const;
    const GUI::CGeneralSettings& GetGeneralSettings( void ) const;
    CWorkbenchSettingsLayer* GetSettingsLayer( void ) const;
    const CORE::CString& GetCaptureFolder( void ) const;
    /** --photobooth and its options; not asked for when its settings file is empty */
    const CPhotoboothCommandLine& GetPhotoboothCommandLine( void ) const;
    /** Whether --photobooth-mode or --mode photobooth was given: the window starts in the Photobooth mode */
    bool IsPhotoboothModeAsked( void ) const;

    /** The mode of --mode (catalog, photobooth, import, ...), empty when the window starts in the mode of the last session */
    const CORE::CString& GetStartMode( void ) const;
    /** The machine limits of the photos of the application configuration */
    const CPhotoboothLimits& GetPhotoboothLimits( void ) const;
    const CORE::CString& GetOpenPath( void ) const;
    const CORE::CString& GetRenderer( void ) const;

    /** --cook-target as it was given; empty without it */
    const CORE::CString& GetCookTarget( void ) const;

    /** The member startCookTarget of the settings: the cook target the main window opens on without --cook-target ("ogre" by default) */
    const CORE::CString& GetStartCookTarget( void ) const;

    /** Sets startCookTarget, kept with the settings; false, and nothing changes, for a name that is not a cook target of the workbench */
    bool SetStartCookTarget( const CORE::CString& cookTarget );

    /**
     *  Chooses the cook target of the main window and with it the backend that draws it (CWorkbenchStartTargetResolver: --cook-target,
     *  else startCookTarget, else ogre; the other registered backend when that one is not usable; a capture is not given another one).
     *  The window start calls it; false, with the reason in the log, when no backend is usable
     */
    bool ChooseStartTarget( void );

    /** The windows of "Show in target"; NULL before the interface is made and after it is gone */
    CWorkbenchTargetWindowSet* GetTargetWindows( void ) const;

    /** The backend the window is made for: after ChooseStartTarget(), until the window is gone; NULL otherwise */
    CIWorkbenchStageBackend* GetBackend( void ) const;

    /** Adds what ChooseStartTarget() had to say to the report of the shell (the report did not exist yet when it said it) */
    void ReportStartTargetNotes( CWorkbenchShell& shell ) const;

    /** What choosing the start target had to say (an unknown value, a target that could not be shown); it is in the report of the window */
    const CORE::CString::StringVector& GetStartTargetNotes( void ) const;
    const CORE::CString& GetThumbnailCacheFolder( void ) const;
    const CORE::CString::StringVector& GetIngestPaths( void ) const;
    const CORE::CString& GetSearchText( void ) const;
    const CORE::CString& GetScreenshotFile( void ) const;
    const CORE::CString& GetStoreEndpoint( void ) const;
    /** Whether --store-pair-code was given and its code is not used yet; the code itself is not readable */
    bool HasStorePairCode( void ) const;
    /** Whether --store-pair-only was given: the run ends with the outcome of the pairing */
    bool IsStorePairOnly( void ) const;

    /**
     *  The window asks to close (its close button): the workbench stops unless something must be asked first (rig edits that are not
     *  saved: the shell asks, and the workbench stops when the answer is Yes or No). False while it asks
     */
    bool RequestClose( void );

    virtual bool SaveConfig( CORE::CDataNode& globalConfig ) const GUCEF_VIRTUAL_OVERRIDE;
    virtual bool LoadConfig( const CORE::CDataNode& globalConfig ) GUCEF_VIRTUAL_OVERRIDE;
    virtual const CORE::CString& GetClassTypeName( void ) const GUCEF_VIRTUAL_OVERRIDE;

    private:

    void OnWorkStartTrigger( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData );
    void OnPulse( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData );
    void OnCloseRequest( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData );
    void OnQuitApproved( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData );
    void OnStartTargetChosen( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData );
    void KeepRecentLocations( void );
    void OnRecentLocationsChanged( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData );
    /** The recent assets and the workspaces (modes) into the section of the settings */
    void SaveSession( CORE::CDataNode& section ) const;
    /** The recent assets and the workspaces of the last session to the shell, and the mode the window starts in (the last one) */
    void RestoreSession( void );
    void OnLayoutChanged( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData );
    void OnSettingsApplied( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData );

    void Start( void );
    bool CreateWorkbenchWindow( void );
    bool StartCapture( void );
    bool StartInteractive( void );
    bool CreateInput( void );
    void CaptureNext( void );
    void SaveCaptureResult( void );
    void TakeCommandLinePhoto( void );
    void StepScript( void );
    void ConfigureStoreConnection( void );
    bool StepStoreConnection( void );
    void FinishPairOnly( void );
    bool StartHeadless( Int32& exitCode );

    /** The options of the MCP transport of the command line */
    void SetTransportSettings( CWorkbenchHeadlessHost::SSettings& settings ) const;
    void StartAgentAccess( void );
    /** Frames of the window that is on no screen while the agent of a headless run works, at most OffscreenFrameRate */
    void StepHeadless( void );
    void Stop( Int32 exitCode );

    CWorkbenchApp( const CWorkbenchApp& src );              /**< not implemented: the application is unique */
    CWorkbenchApp& operator=( const CWorkbenchApp& src );   /**< not implemented: the application is unique */

    private:

    int m_argc;
    char** m_argv;

    // settings and command line
    CORE::CString m_bootstrapConfigFile;
    CORE::CString m_configFile;
    CORE::CString m_logFile;
    CORE::CString m_renderer;
    CORE::CString m_cookTarget;             /**< --cook-target: the cook target of the main window for this run, as given */
    CORE::CString m_settingsStartCookTarget;    /**< startCookTarget of the settings: the cook target the main window opens on without --cook-target */
    CORE::CString::StringVector m_startTargetNotes;     /**< what the choice of the start target had to say, for the report of the window */
    CORE::CString m_openPath;
    bool m_bloomEnabled;                       /**< --bloom: the 3D views start with the bloom of the backend */
    Float32 m_bloomExposureEv;                 /**< --exposure: the exposure of that bloom in stops */
    UInt32 m_screenshotDelayInMs;
    UInt64 m_screenshotDelayStart;
    UInt32 m_openWaitPulses;
    CORE::CString m_presentationKind;       /**< --presentation-kind */
    Int32 m_presentationOverride;           /**< --presentation (1) and --no-presentation (0) for this run, -1 when the command line says nothing */
    Int32 m_resourceViewOverride;           /**< --resource-view (1) and --files-view (0) for this run, -1 when the command line says nothing */
    CORE::CString m_resourcePath;           /**< --resource-path: the folder of the resource view to show first */
    CORE::CString m_viewName;
    CORE::CString m_layoutName;
    CORE::CString m_captureFolder;
    CORE::CString m_captureResultFile;      /**< --capture-result */
    CORE::CString m_captureStage;           /**< --capture-stage */
    UInt32 m_captureDeadlineMs;             /**< --capture-deadline, 0 for none */
    CCaptureResultDocument m_captureResult;
    bool m_neverPreferCooked;               /**< false: what the capture is told when the stage asked for is not the cooked one */
    CORE::CString m_thumbnailCacheFolder;
    CORE::CString m_screenshotFile;
    CORE::CString m_searchText;
    bool m_openResult;                      /**< --open-result: the first result of the search is opened */
    bool m_resultThumbnails;                /**< --result-thumbnails: the results are shown as thumbnails */
    CORE::CString m_downloadFolder;         /**< --download-result: the folder the files of the first result are copied to */
    bool m_resultActionsDone;
    CORE::CString::StringVector m_commandLines;    /**< --command: console commands run once what is opening is shown */
    bool m_commandsDone;
    UInt32 m_commandIndex;                          /**< the next command of m_commandLines */
    UInt32 m_commandWaitPulses;                     /**< how long the next command waited for what the previous one started */
    UInt64 m_commandPauseUntilTick;                 /**< a "wait <seconds>" line of the script holds the next command until this tick; 0 for none */
    CORE::CString m_storeEndpoint;          /**< --store-endpoint */
    AUTH::CSecretString m_storePairCode;    /**< --store-pair-code: wiped when it was used */
    bool m_storePairOnly;                   /**< --store-pair-only: pair, log the outcome and exit */
    UInt64 m_pairOnlyStartTick;
    bool m_storeScriptStarted;
    bool m_storeScriptDone;
    UInt32 m_storeScriptFrames;
    CORE::CString::StringVector m_ingestPaths;
    CORE::CString::StringVector m_mountSpecs;
    CORE::CString::StringVector m_captureAssets;
    CORE::CString::StringVector m_openLocations;
    CORE::CString m_settingsThumbnailCache;     /**< what the settings file says: a value given on the command line is for this run only and is not kept in it */
    CORE::CString m_settingsLogFile;
    UInt32 m_settingsTileSize;
    Int32 m_minimalLogLevel;
    UInt32 m_tileSize;
    bool m_offscreen;
    bool m_headless;                        /**< --headless */
    CORE::CString m_mcpSpec;                /**< --mcp stdio|tcp[:port]|https[:port] */
    CORE::CString m_mcpTokenFile;           /**< --mcp-token-file */
    CORE::CString m_mcpGroups;              /**< --mcp-groups */
    CORE::CString m_mcpProfile;             /**< --mcp-profile */
    CORE::CString m_mcpExposure;            /**< --mcp-exposure */
    CORE::CString m_mcpTlsCert;             /**< --mcp-tls-cert */
    CORE::CString m_mcpTlsKey;              /**< --mcp-tls-key */
    CORE::CString m_mcpTlsCa;               /**< --mcp-tls-ca */
    CORE::CString m_mcpBind;                /**< --mcp-bind */
    CORE::CString::StringVector m_mcpAllowedHosts; /**< --mcp-allowed-host */
    CORE::CDataNode m_toolSetSection;       /**< the section "AssetToolSet" of the settings */
    bool m_hasToolSetSection;
    bool m_remoteStoreAsked;                /**< the run was asked to work on a remote store */
    CORE::CString m_stateDir;               /**< --state-dir */
    UInt32 m_idlePulseHz;                   /**< --idle-pulse-hz */
    bool m_capturing;                       /**< --capture or --photobooth: a run without the forms that ends when it is done */
    bool m_photoboothMode;                  /**< --photobooth-mode */
    CORE::CString m_startMode;              /**< --mode <id> (--photobooth-mode: photobooth) */
    CPhotoboothCommandLine m_photobooth;    /**< --photobooth */
    CPhotoboothLimits m_photoboothLimits;
    GUI::CVideoSettings m_videoSettings;
    GUI::CGeneralSettings m_generalSettings;
    AUDIO::CAudioSettings m_audioSettings;
    CWorkbenchPreferences m_preferences;
    CAssetSourcesSettings m_sourcesSettings;
    GUI::CRecentLocations m_recentLocations;
    UInt64 m_layoutChangedTick;
    CWorkbenchCredentials m_credentials;           /**< the stores of the sessions and the saved passwords of the sign in of the online stores: installed from the start, before the store plugins load; locked when the workbench ends */

    // the running workbench
    CORE::CEventAggregateTrigger m_workStartTrigger;
    CAssetMounter m_mounter;
    GUI::TWindowContextPtr m_window;
    GUI::TGuiContextPtr m_gui;
    CIWorkbenchStageBackend* m_backend;     /**< the backend of the cook target the window is made for: from the start target (CreateWorkbenchWindow()) until the window is gone */
    CAssetCapture* m_capture;
    CWorkbenchShell* m_shell;
    CWorkbenchTargetWindowSet* m_targetWindows;     /**< the windows of "Show in target"; made with the shell, gone before it */
    CWorkbenchSettingsLayer* m_layer;
    CWorkbenchWindowInput m_windowInput;
    CWorkbenchHeadlessHost* m_headlessHost;
    CWorkbenchAgentAccess* m_agentAccess;
    UInt64 m_lastFrameTick;
    UInt32 m_nextCapture;
    UInt32 m_captureFailures;
    UInt32 m_scriptStage;
    UInt32 m_scriptFrames;
    Int32 m_exitCode;
    bool m_started;
    bool m_stopRequested;
    bool m_recentDirty;
    CORE::CDataNode m_loadedSession;    /**< the recent assets and the workspaces (modes) of the last session, until the shell takes them */
    bool m_layoutDirty;
    bool m_settingsDirty;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETWORKBENCH */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* ASSETWORKBENCHLIB_CWORKBENCHAPP_H ? */
