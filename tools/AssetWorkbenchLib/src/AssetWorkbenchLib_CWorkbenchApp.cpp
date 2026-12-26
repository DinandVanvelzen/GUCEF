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

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#include <stdlib.h>

#ifndef GUCEF_VFS_H
#include "gucefVFS.h"
#define GUCEF_VFS_H
#endif /* GUCEF_VFS_H ? */

#ifndef GUCEF_CORE_DVCPPOSWRAP_H
#include "DVCPPOSWRAP.h"
#define GUCEF_CORE_DVCPPOSWRAP_H
#endif /* GUCEF_CORE_DVCPPOSWRAP_H ? */

#ifndef GUCEFINPUT_H
#include "gucefINPUT.h"
#define GUCEFINPUT_H
#endif /* GUCEFINPUT_H ? */

#ifndef GUCEF_INPUT_CINPUTGLOBAL_H
#include "gucefINPUT_CInputGlobal.h"
#define GUCEF_INPUT_CINPUTGLOBAL_H
#endif /* GUCEF_INPUT_CINPUTGLOBAL_H ? */

#ifndef GUCEF_INPUT_CINPUTCONTROLLER_H
#include "CInputController.h"
#define GUCEF_INPUT_CINPUTCONTROLLER_H
#endif /* GUCEF_INPUT_CINPUTCONTROLLER_H ? */

#ifndef GUCEF_INPUT_CINPUTCONTEXT_H
#include "CInputContext.h"
#define GUCEF_INPUT_CINPUTCONTEXT_H
#endif /* GUCEF_INPUT_CINPUTCONTEXT_H ? */

#ifndef GUCEF_GUI_H
#include "gucefGUI.h"
#define GUCEF_GUI_H
#endif /* GUCEF_GUI_H ? */

#ifndef GUCEF_GUI_CGUIINPUTADAPTER_H
#include "gucefGUI_CGUIInputAdapter.h"
#define GUCEF_GUI_CGUIINPUTADAPTER_H
#endif /* GUCEF_GUI_CGUIINPUTADAPTER_H ? */

#ifndef GUCEF_GUI_CGENERALSETTINGSFORM_H
#include "gucefGUI_CGeneralSettingsForm.h"
#define GUCEF_GUI_CGENERALSETTINGSFORM_H
#endif /* GUCEF_GUI_CGENERALSETTINGSFORM_H ? */

#ifndef GUCEF_GUI_STANDARDTHEMES_H
#include "gucefGUI_StandardThemes.h"
#define GUCEF_GUI_STANDARDTHEMES_H
#endif /* GUCEF_GUI_STANDARDTHEMES_H ? */

#ifndef GUCEF_GUI_CTEXTBOX_H
#include "gucefGUI_CTextbox.h"
#define GUCEF_GUI_CTEXTBOX_H
#endif /* GUCEF_GUI_CTEXTBOX_H ? */

#ifndef GUCEF_GUI_CDEVELOPERCONSOLEFORM_H
#include "gucefGUI_CDeveloperConsoleForm.h"
#define GUCEF_GUI_CDEVELOPERCONSOLEFORM_H
#endif /* GUCEF_GUI_CDEVELOPERCONSOLEFORM_H ? */

#ifndef GUCEF_CORE_DVCPPFILEUTILS_H
#include "dvcppfileutils.h"
#define GUCEF_CORE_DVCPPFILEUTILS_H
#endif /* GUCEF_CORE_DVCPPFILEUTILS_H ? */

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#include "gucefAUTH_CAuthGlobal.h"

#ifndef ASSETWORKBENCHLIB_CPHOTOBOOTHMODE_H
#include "AssetWorkbenchLib_CPhotoboothMode.h"
#define ASSETWORKBENCHLIB_CPHOTOBOOTHMODE_H
#endif /* ASSETWORKBENCHLIB_CPHOTOBOOTHMODE_H ? */

#ifndef ASSETWORKBENCHLIB_CCATALOGWORKSPACE_H
#include "AssetWorkbenchLib_CCatalogWorkspace.h"
#define ASSETWORKBENCHLIB_CCATALOGWORKSPACE_H
#endif /* ASSETWORKBENCHLIB_CCATALOGWORKSPACE_H ? */

#ifndef ASSETWORKBENCHLIB_CIMPORTWORKSPACE_H
#include "AssetWorkbenchLib_CImportWorkspace.h"
#define ASSETWORKBENCHLIB_CIMPORTWORKSPACE_H
#endif /* ASSETWORKBENCHLIB_CIMPORTWORKSPACE_H ? */

#include "AssetWorkbenchLib_CWorkbenchConsoleCommands.h"
#ifndef ASSETWORKBENCHLIB_CWORKBENCHHEADLESSHOST_H
#include "AssetWorkbenchLib_CWorkbenchHeadlessHost.h"
#define ASSETWORKBENCHLIB_CWORKBENCHHEADLESSHOST_H
#endif /* ASSETWORKBENCHLIB_CWORKBENCHHEADLESSHOST_H ? */

#ifndef ASSETWORKBENCHLIB_CWORKBENCHAGENTACCESS_H
#include "AssetWorkbenchLib_CWorkbenchAgentAccess.h"
#define ASSETWORKBENCHLIB_CWORKBENCHAGENTACCESS_H
#endif /* ASSETWORKBENCHLIB_CWORKBENCHAGENTACCESS_H ? */

#ifndef ASSETWORKBENCHLIB_CWORKBENCHGENERALSETTINGSFORM_H
#include "AssetWorkbenchLib_CWorkbenchGeneralSettingsForm.h"
#define ASSETWORKBENCHLIB_CWORKBENCHGENERALSETTINGSFORM_H
#endif /* ASSETWORKBENCHLIB_CWORKBENCHGENERALSETTINGSFORM_H ? */

#ifndef GUCEF_ASSETSTORE_CASSETTOOLSPROFILE_H
#include "gucefASSETSTORE_CAssetToolsProfile.h"
#define GUCEF_ASSETSTORE_CASSETTOOLSPROFILE_H
#endif /* GUCEF_ASSETSTORE_CASSETTOOLSPROFILE_H ? */

#ifndef ASSETWORKBENCHLIB_CCAPTUREDEADLINETASKCONSUMER_H
#include "AssetWorkbenchLib_CCaptureDeadlineTaskConsumer.h"
#define ASSETWORKBENCHLIB_CCAPTUREDEADLINETASKCONSUMER_H
#endif /* ASSETWORKBENCHLIB_CCAPTUREDEADLINETASKCONSUMER_H ? */

#include <exception>

#include "AssetWorkbenchLib_CWorkbenchApp.h"
#include "AssetWorkbenchLib_CWorkbenchHandoff.h"
#include "AssetWorkbenchLib_CWorkbenchGlobal.h"
#include "AssetWorkbenchLib_CWorkbenchStageBackendRegistry.h"
#include "AssetWorkbenchLib_CWorkbenchStartTargetResolver.h"

#ifndef ASSETWORKBENCHLIB_CWORKBENCHCAPTUREPASS_H
#include "AssetWorkbenchLib_CWorkbenchCapturePass.h"
#define ASSETWORKBENCHLIB_CWORKBENCHCAPTUREPASS_H
#endif /* ASSETWORKBENCHLIB_CWORKBENCHCAPTUREPASS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETWORKBENCH {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CONSTANTS                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

const CORE::CString CWorkbenchApp::ClassTypeName = "GUCEF::ASSETWORKBENCH::CWorkbenchApp";
const CORE::CString CWorkbenchApp::AppName = "AssetWorkbench";
const CORE::CString CWorkbenchApp::WindowTitle = "Asset workbench";

namespace {

const char* const FontName = "WorkbenchFont";
const UInt32 FontPixelSize = 16;
const UInt32 DefaultTileSize = 256;

// a change of the layout is kept when it did not change for this long
const UInt64 LayoutQuietTimeInMs = 600;
const UInt32 ThumbnailTileSize = 128;
const UInt32 ThumbnailBudgetInMs = 6;

/** Draws a frame that nobody needs to be told about: the frames of a headless session bring the views and the forms up to date */
class CIdleFrameCallback : public CIStageFrameCallback
{
    public:

    CIdleFrameCallback( void ) : CIStageFrameCallback() {}

    virtual void OnStageFrameStarted( Float32 secondsSinceLastFrame ) GUCEF_VIRTUAL_OVERRIDE {}
};

const UInt32 ScriptWaitPulses = 3000;            /**< how long --ingest and --search wait for the store before the script goes on */
const UInt32 PairOnlyTimeoutInSeconds = 90;      /**< how long --store-pair-only waits for the pairing to end */
const UInt32 OpenWaitPulses = 60000;           /**< how long a screenshot waits for what is opening (a conversion of a pack can take minutes) */

bool
HasDisplay( void )
{
    #if ( GUCEF_PLATFORM == GUCEF_PLATFORM_LINUX )
    const char* display = ::getenv( "DISPLAY" );
    return GUCEF_NULL != display && '\0' != display[ 0 ];
    #else
    return true;
    #endif
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CWorkbenchApp::CWorkbenchApp( int argc, char** argv )
    : CORE::CGloballyConfigurable( false )
    , CORE::CObserver()
    , m_argc( argc )
    , m_argv( argv )
    , m_bootstrapConfigFile()
    , m_configFile()
    , m_logFile()
    , m_renderer()
    , m_cookTarget()
    , m_settingsStartCookTarget( CWorkbenchStartTargetResolver::DefaultTarget )
    , m_startTargetNotes()
    , m_openPath()
    , m_bloomEnabled( false )
    , m_bloomExposureEv( 0.0f )
    , m_screenshotDelayInMs( 0 )
    , m_screenshotDelayStart( 0 )
    , m_openWaitPulses( 0 )
    , m_presentationKind()
    , m_presentationOverride( -1 )
    , m_resourceViewOverride( -1 )
    , m_resourcePath()
    , m_captureFolder()
    , m_captureResultFile()
    , m_captureStage()
    , m_captureDeadlineMs( 0 )
    , m_captureResult()
    , m_neverPreferCooked( false )
    , m_screenshotFile()
    , m_searchText()
    , m_openResult( false )
    , m_resultThumbnails( false )
    , m_downloadFolder()
    , m_resultActionsDone( false )
    , m_commandLines()
    , m_commandsDone( false )
    , m_commandIndex( 0 )
    , m_commandWaitPulses( 0 )
    , m_commandPauseUntilTick( 0 )
    , m_storeEndpoint()
    , m_storePairCode()
    , m_storePairOnly( false )
    , m_pairOnlyStartTick( 0 )
    , m_storeScriptStarted( false )
    , m_storeScriptDone( false )
    , m_storeScriptFrames( 0 )
    , m_ingestPaths()
    , m_thumbnailCacheFolder()
    , m_mountSpecs()
    , m_captureAssets()
    , m_openLocations()
    , m_settingsThumbnailCache()
    , m_settingsLogFile()
    , m_settingsTileSize( DefaultTileSize )
    , m_minimalLogLevel( CORE::LOGLEVEL_NORMAL )
    , m_tileSize( DefaultTileSize )
    , m_offscreen( false )
    , m_headless( false )
    , m_mcpSpec()
    , m_mcpTokenFile()
    , m_mcpTlsCert()
    , m_mcpTlsKey()
    , m_mcpTlsCa()
    , m_mcpBind()
    , m_mcpAllowedHosts()
    , m_mcpGroups()
    , m_mcpProfile()
    , m_mcpExposure()
    , m_toolSetSection()
    , m_hasToolSetSection( false )
    , m_remoteStoreAsked( false )
    , m_stateDir()
    , m_idlePulseHz( 10 )
    , m_capturing( false )
    , m_photoboothMode( false )
    , m_startMode()
    , m_photobooth()
    , m_photoboothLimits()
    , m_videoSettings()
    , m_generalSettings()
    , m_audioSettings()
    , m_preferences()
    , m_sourcesSettings()
    , m_recentLocations()
    , m_layoutChangedTick( 0 )
    , m_credentials()
    , m_workStartTrigger()
    , m_mounter()
    , m_window()
    , m_gui()
    , m_backend( GUCEF_NULL )
    , m_capture( GUCEF_NULL )
    , m_shell( GUCEF_NULL )
    , m_targetWindows( GUCEF_NULL )
    , m_layer( GUCEF_NULL )
    , m_windowInput()
    , m_headlessHost( GUCEF_NULL )
    , m_agentAccess( GUCEF_NULL )
    , m_lastFrameTick( 0 )
    , m_nextCapture( 0 )
    , m_captureFailures( 0 )
    , m_scriptStage( 0 )
    , m_scriptFrames( 0 )
    , m_exitCode( 0 )
    , m_started( false )
    , m_stopRequested( false )
    , m_recentDirty( false )
    , m_layoutDirty( false )
    , m_loadedSession()
    , m_settingsDirty( false )
{GUCEF_TRACE;

    m_videoSettings.SetResolution( 1600, 900, 32 );
    m_videoSettings.SetFullscreenState( false );
    m_videoSettings.SetFrequency( 60 );

    // the developer console is a tool of the workbench: it is on until the owner switches it off
    m_generalSettings.SetDeveloperConsole( true );

    // before the plugins of the stores are loaded: they take the stores of the sessions and of the saved passwords when they make their provider
    m_credentials.Install();
}

/*-------------------------------------------------------------------------*/

CWorkbenchApp::~CWorkbenchApp()
{GUCEF_TRACE;

    Shutdown();
    UnsubscribeAllFromObserver();
}

/*-------------------------------------------------------------------------*/

void
CWorkbenchApp::LogUsage( void )
{GUCEF_TRACE;

    GUCEF_CONSOLE_LOG( CORE::LOGLEVEL_IMPORTANT, "Usage: " << AppName << " [options] [<path>...]\n"
        "  <path>                             a folder, an archive (zip, 7z, tar, unitypackage, ...) or a file (a model, a picture) to open at the\n"
        "                                     start, as \"Open folder\", \"Open archive or pack\" and \"Open file\" do; repeat for more. Without any\n"
        "                                     path the workbench shows the files of this computer: use the buttons of the Content tab or Ctrl+O\n"
        "  --mount <mountPoint>=<source>      mount a folder, an archive (zip, unitypackage, ...) or the VFS path of an archive in\n"
        "                                     an earlier mount (a package inside a zip); repeat for more mounts\n"
        "  --open <vfs path>                  show this asset at the start\n"
        "  --presentation / --no-presentation  show / do not show the presentation of a pack that is opened, for this run (the setting says otherwise\n"
        "                                     by default: on); --open of a folder of the VFS shows its presentation\n"
        "  --resource-view / --files-view     a pack that is opened starts in the resource view (its resources by function) / in its files, for this run\n"
        "                                     (the setting says otherwise by default: the resource view; not kept)\n"
        "  --resource-path <path>             the folder of the resource view to show first, such as /static-models/props (with --open of a pack)\n"
        "  --presentation-kind <id>           the presentation of the packs of this run: portrait, effect, scene, grid, animation, material, images\n"
        "                                     or summary, instead of the default of the pack (not kept)\n"
        "  --view <name>                      the view preset of the 3D view: Frame, Front, Side, Top, Three quarter or Four views (with --capture:\n"
        "                                     Four views writes the sheet of the four view layout instead of the contact sheet)\n"
        "  --bloom <on|off>                   bloom on the 3D views: HDR values above the threshold glow (off by default)\n"
        "  --exposure <ev>                    exposure of the bloom compositor in stops, 0 by default\n"
        "  --layout <name>                    the Catalog at the start in the fold state of a layout name: Browse, Review or Preview\n"
        "  --renderer <name>                  draw with this renderer (OpenGL, Vulkan) instead of the one of the video settings\n"
        "  --cook-target <target>             the cook target the window shows, ogre or ogrenext, and so the stage backend that draws it (the setting\n"
        "                                     startCookTarget, else ogre, otherwise)\n"
        "  --capture <folder> <vfs path>...   headless: write a contact sheet PNG of every asset into the folder and exit\n"
        "  --capture-result <file.json>       with --capture: write what was captured and what failed, with bounds and statistics, to this file\n"
        "  --capture-stage <stage>            with --capture: source, intermediate or cooked, the label of the entries of the result\n"
        "  --capture-deadline <ms>            with --capture: end the process (exit code 6) when the run takes longer than this\n"
        "  --tile <pixels>                    the size of one view of a contact sheet (default " << DefaultTileSize << ")\n"
        "  --photobooth <settings.json> <model>\n"
        "                                     headless: take the photo of the settings (as 'photo export' writes them) of a model of a\n"
        "                                     mount or a file of the disk, and exit: 0 written, 3 failed, 2 invalid settings; settings\n"
        "                                     with a \"motion\" give an animated photo: clips, sheets of frames or both\n"
        "  --photobooth-out <folder>          with --photobooth: write into this folder instead of the one of the settings\n"
        "  --photobooth-result <file.json>    with --photobooth: write the files and statistics, or the reason, to this file\n"
        "  --mode <id>                        start the window in this mode: catalog, import, photobooth, animator, rigging, effects or pack (with --open: on that\n"
        "                                     asset; an asset that is not there asks to reprocess it);\n"
        "                                     the mode of the last session otherwise\n"
        "  --photobooth-mode                  the same as --mode photobooth (Ctrl+F12 goes back to the mode before)\n"
        "  --thumbnail-cache <folder>         where the thumbnails of the content browser are kept\n"
        "  --offscreen                        draw without a window on the screen (always so with --capture and no display)\n"
        "  --ingest <path>                    add a folder or archive to the primary store after the start; repeat for more\n"
        "  --search <text>                    search the primary store for the text once the ingests are done\n"
        "  --open-result                      with --search: open the first result of the search (a remote store fetches its files first)\n"
        "  --result-thumbnails                with --search: show the results as thumbnails\n"
        "  --download-result <folder>         with --search: copy the files of the first result to the folder (a remote store)\n"
        "  --screenshot-after <ms>            with --screenshot: wait this long after what is opening is shown (an effect plays on)\n"
        "  --store-endpoint <host:port>       connect to the remote asset store service at this address (this computer has to be paired); the address of the\n"
        "                                     settings otherwise (worker.lan:47400)\n"
        "  --store-pair-code <code>           pair this computer with the service with the one-time code of a pairing window of the server, then connect\n"
        "  --store-pair-only                  with --store-pair-code: only pair, log the outcome (see --log) and exit: 0 when this computer is paired, 8 when not\n"
        "  --screenshot <file.png>            write the window to the file once the ingests and the search are done, then exit\n"
        "  --command <console command>        run a command of the console once what is opening is shown (before --screenshot); repeat for more,\n"
        "                                     for example --command \"rig mode joints\" --command \"rig select Bone_008\"; the line \"wait <seconds>\"\n"
        "                                     holds the next command that long (work of a service that the workbench does not wait for)\n"
        "  --headless                         no window and no input: the session is served to one agent over MCP (needs --mcp); the run ends when\n"
        "                                     standard input closes (stdio), on SIGTERM or SIGINT. Exit codes: 0 stopped, 2 bad options, 4 the\n"
        "                                     renderer or the transport did not start\n"
        "  --mcp stdio|tcp[:port]|https[:port]\n"
        "                                     with --headless: MCP over standard input and output, over TCP on 127.0.0.1, or over streamable HTTP with\n"
        "                                     TLS at /mcp (port 0 or none: a free port, written with the token file to <state dir>/mcp-endpoint.json);\n"
        "                                     a TCP or HTTPS client gives the token\n"
        "  --mcp-token-file <file>            with --mcp tcp or https: the token file (made owner-only at the first start; <state dir>/mcp-token otherwise)\n"
        "  --mcp-tls-cert <file>              with --mcp https (required): the certificate chain of the server, PEM\n"
        "  --mcp-tls-key <file>               with --mcp https (required): the private key of the certificate, PEM\n"
        "  --mcp-tls-ca <file>                with --mcp https: the CA certificate clients trust, named in the endpoint file\n"
        "  --mcp-bind <address>               with --mcp https: the IPv4 address served (127.0.0.1); another than a loopback one needs --mcp-allowed-host\n"
        "  --mcp-allowed-host <name>          with --mcp https: a host name clients use for this computer (the Host they send); repeat for more\n"
        "  --mcp-groups <list>                with --headless and no exposure file: the write groups, session,rig,anim (the default), publish, store, catalog, convert,\n"
        "                                     author, or none\n"
        "  --mcp-exposure <file>              with --headless: the exposure file (GUCEF.AssetTools.McpExposure) that says what the agent may do, read again when it\n"
        "                                     changes; the section AssetToolSet of the settings may name it too, and holds the tool roots (upload folders)\n"
        "  --mcp-profile <name>               with --headless: the tool profile, find, rig, anim, publish, product, workflow or full (that of the exposure file)\n"
        "  --state-dir <folder>               the folder of the endpoint file and the token file (--headless: $APPDATADIR$/AssetWorkbench/headless,\n"
        "                                     the agent access of the window: $APPDATADIR$/AssetWorkbench/agent)\n"
        "  --idle-pulse-hz <n>                with --headless: the pulses per second while no agent works (10)\n"
        "  --bootstrap <file>                 the bootstrap config (plugins) to use instead of the one next to the executable\n"
        "  --config <file>                    the settings file to use instead of the settings of the user\n"
        "  --log <file>                       also write the log to this file\n"
        "  --help                             this text\n"
        "Examples:\n"
        "  " << AppName << " ~/Downloads/Shops.zip                 browse a pack as a folder\n"
        "  " << AppName << " ~/Assets/Town ~/Assets/Props.zip     open a folder and a pack\n"
        "  " << AppName << " ~/Assets/Town/House.fbx             show a model (its folder is mounted)\n"
        "  " << AppName << " --mount town=~/Assets/Town --open town/House.fbx" );
}

/*-------------------------------------------------------------------------*/

bool
CWorkbenchApp::ParseCommandLine( void )
{GUCEF_TRACE;

    for ( int i=1; i<m_argc; ++i )
    {
        const CORE::CString arg( m_argv[ i ] );
        const bool hasValue = i+1 < m_argc;
        if ( "--help" == arg || "-h" == arg )
            return false;
        else if ( "--offscreen" == arg )
            m_offscreen = true;
        else if ( "--headless" == arg )
        {
            m_headless = true;
            m_offscreen = true;
        }
        else if ( "--mcp" == arg && hasValue )
            m_mcpSpec = m_argv[ ++i ];
        else if ( "--mcp-tls-cert" == arg && hasValue )
            m_mcpTlsCert = m_argv[ ++i ];
        else if ( "--mcp-tls-key" == arg && hasValue )
            m_mcpTlsKey = m_argv[ ++i ];
        else if ( "--mcp-tls-ca" == arg && hasValue )
            m_mcpTlsCa = m_argv[ ++i ];
        else if ( "--mcp-bind" == arg && hasValue )
            m_mcpBind = m_argv[ ++i ];
        else if ( "--mcp-allowed-host" == arg && hasValue )
            m_mcpAllowedHosts.push_back( m_argv[ ++i ] );
        else if ( "--mcp-token-file" == arg && hasValue )
            m_mcpTokenFile = m_argv[ ++i ];
        else if ( "--mcp-groups" == arg && hasValue )
            m_mcpGroups = m_argv[ ++i ];
        else if ( "--mcp-profile" == arg && hasValue )
            m_mcpProfile = m_argv[ ++i ];
        else if ( "--mcp-exposure" == arg && hasValue )
            m_mcpExposure = m_argv[ ++i ];
        else if ( "--state-dir" == arg && hasValue )
            m_stateDir = m_argv[ ++i ];
        else if ( "--idle-pulse-hz" == arg && hasValue )
            m_idlePulseHz = CORE::StringToUInt32( m_argv[ ++i ], 0 );
        else if ( "--photobooth" == arg && i+2 < m_argc )
        {
            m_capturing = true;
            m_photobooth.settingsFile = m_argv[ ++i ];
            m_photobooth.model = m_argv[ ++i ];
        }
        else if ( "--photobooth-out" == arg && hasValue )
            m_photobooth.outputFolder = m_argv[ ++i ];
        else if ( "--photobooth-result" == arg && hasValue )
            m_photobooth.resultFile = m_argv[ ++i ];
        else if ( "--photobooth-mode" == arg )
        {
            m_photoboothMode = true;
            m_startMode = "photobooth";
        }
        else if ( "--mode" == arg && hasValue )
        {
            m_startMode = CORE::CString( m_argv[ ++i ] ).Lowercase();
            m_photoboothMode = "photobooth" == m_startMode;
        }
        else if ( "--mount" == arg && hasValue )
            m_mountSpecs.push_back( m_argv[ ++i ] );
        else if ( "--open" == arg && hasValue )
            m_openPath = m_argv[ ++i ];
        else if ( "--view" == arg && hasValue )
            m_viewName = m_argv[ ++i ];
        else if ( "--bloom" == arg && hasValue )
        {
            const CORE::CString value = CORE::CString( m_argv[ ++i ] ).Lowercase();
            m_bloomEnabled = "on" == value || "true" == value || "1" == value;
        }
        else if ( "--exposure" == arg && hasValue )
            m_bloomExposureEv = CORE::StringToFloat( m_argv[ ++i ] );
        else if ( "--presentation-kind" == arg && hasValue )
            m_presentationKind = m_argv[ ++i ];
        else if ( "--no-presentation" == arg )
            m_presentationOverride = 0;
        else if ( "--resource-path" == arg && hasValue )
            m_resourcePath = m_argv[ ++i ];
        else if ( "--files-view" == arg )
            m_resourceViewOverride = 0;
        else if ( "--resource-view" == arg )
            m_resourceViewOverride = 1;
        else if ( "--presentation" == arg )
            m_presentationOverride = 1;
        else if ( "--layout" == arg && hasValue )
            m_layoutName = m_argv[ ++i ];
        else if ( "--ingest" == arg && hasValue )
            m_ingestPaths.push_back( m_argv[ ++i ] );
        else if ( "--search" == arg && hasValue )
            m_searchText = m_argv[ ++i ];
        else if ( "--open-result" == arg )
            m_openResult = true;
        else if ( "--result-thumbnails" == arg )
            m_resultThumbnails = true;
        else if ( "--download-result" == arg && hasValue )
            m_downloadFolder = m_argv[ ++i ];
        else if ( "--screenshot-after" == arg && hasValue )
            m_screenshotDelayInMs = CORE::StringToUInt32( m_argv[ ++i ], 0 );
        else if ( "--command" == arg && hasValue )
            m_commandLines.push_back( m_argv[ ++i ] );
        else if ( "--screenshot" == arg && hasValue )
            m_screenshotFile = m_argv[ ++i ];
        else if ( "--store-endpoint" == arg && hasValue )
            m_storeEndpoint = m_argv[ ++i ];
        else if ( "--store-pair-only" == arg )
            m_storePairOnly = true;
        else if ( "--store-pair-code" == arg && hasValue )
        {
            m_storePairCode.Set( CORE::CString( m_argv[ ++i ] ) );
            // the code does not stay in the argument list that other users of this computer can read
            for ( char* c = m_argv[ i ]; '\0' != *c; ++c )
                *c = 'x';
        }
        else if ( "--renderer" == arg && hasValue )
            m_renderer = m_argv[ ++i ];
        else if ( "--cook-target" == arg && hasValue )
            m_cookTarget = m_argv[ ++i ];
        else if ( "--thumbnail-cache" == arg && hasValue )
            m_thumbnailCacheFolder = m_argv[ ++i ];
        else if ( "--tile" == arg && hasValue )
            m_tileSize = CORE::StringToUInt32( m_argv[ ++i ], DefaultTileSize );
        else if ( "--bootstrap" == arg && hasValue )
            m_bootstrapConfigFile = m_argv[ ++i ];
        else if ( "--config" == arg && hasValue )
            m_configFile = m_argv[ ++i ];
        else if ( "--log" == arg && hasValue )
            m_logFile = m_argv[ ++i ];
        else if ( arg.Length() > 0 && '-' != arg[ 0 ] )
            m_openLocations.push_back( arg );
        else if ( "--capture-result" == arg && hasValue )
            m_captureResultFile = m_argv[ ++i ];
        else if ( "--capture-stage" == arg && hasValue )
        {
            m_captureStage = m_argv[ ++i ];
            if ( "source" != m_captureStage && "intermediate" != m_captureStage && "cooked" != m_captureStage )
            {
                GUCEF_CONSOLE_LOG( CORE::LOGLEVEL_IMPORTANT, AppName << ": --capture-stage takes source, intermediate or cooked" );
                return false;
            }
        }
        else if ( "--capture-deadline" == arg && hasValue )
        {
            m_captureDeadlineMs = CORE::StringToUInt32( m_argv[ ++i ], 0 );
            if ( 0 == m_captureDeadlineMs )
            {
                GUCEF_CONSOLE_LOG( CORE::LOGLEVEL_IMPORTANT, AppName << ": --capture-deadline takes a time in milliseconds" );
                return false;
            }
        }
        else if ( "--capture" == arg && hasValue )
        {
            // the folder, then the assets up to the next option
            m_capturing = true;
            m_captureFolder = m_argv[ ++i ];
            while ( i+1 < m_argc && 0 != strncmp( m_argv[ i+1 ], "--", 2 ) )
                m_captureAssets.push_back( m_argv[ ++i ] );
        }
        else
        {
            GUCEF_CONSOLE_LOG( CORE::LOGLEVEL_IMPORTANT, AppName << ": Unknown option or option without its value: " << arg );
            return false;
        }
    }
    if ( !m_photobooth.IsAsked() && ( !m_photobooth.outputFolder.IsNULLOrEmpty() || !m_photobooth.resultFile.IsNULLOrEmpty() ) )
    {
        GUCEF_CONSOLE_LOG( CORE::LOGLEVEL_IMPORTANT, AppName << ": --photobooth-out and --photobooth-result go with --photobooth <settings.json> <model>" );
        return false;
    }
    if ( m_captureAssets.empty() && ( !m_captureResultFile.IsNULLOrEmpty() || !m_captureStage.IsNULLOrEmpty() || 0 != m_captureDeadlineMs ) )
    {
        GUCEF_CONSOLE_LOG( CORE::LOGLEVEL_IMPORTANT, AppName << ": --capture-result, --capture-stage and --capture-deadline go with --capture <folder> <vfs path>..." );
        return false;
    }
    if ( m_capturing && m_captureAssets.empty() && !m_photobooth.IsAsked() )
    {
        GUCEF_CONSOLE_LOG( CORE::LOGLEVEL_IMPORTANT, AppName << ": --capture needs a folder and at least one asset" );
        return false;
    }
    if ( m_headless || !m_mcpSpec.IsNULLOrEmpty() )
    {
        CORE::CString transport;
        UInt16 port = 0;
        CORE::CString::StringSet groups;
        if ( !m_headless )
        {
            GUCEF_CONSOLE_LOG( CORE::LOGLEVEL_IMPORTANT, AppName << ": --mcp goes with --headless" );
            return false;
        }
        if ( !CWorkbenchHeadlessHost::ParseTransport( m_mcpSpec, transport, port ) )
        {
            GUCEF_CONSOLE_LOG( CORE::LOGLEVEL_IMPORTANT, AppName << ": --headless needs --mcp stdio, tcp, tcp:<port>, https or https:<port>" );
            return false;
        }
        if ( !m_mcpGroups.IsNULLOrEmpty() && !CWorkbenchHeadlessHost::ParseGroups( m_mcpGroups, groups ) )
        {
            GUCEF_CONSOLE_LOG( CORE::LOGLEVEL_IMPORTANT, AppName << ": --mcp-groups takes session, rig, anim, publish, store, catalog, convert, author (separated by commas) or none" );
            return false;
        }
        if ( !m_mcpGroups.IsNULLOrEmpty() && !m_mcpExposure.IsNULLOrEmpty() )
        {
            GUCEF_CONSOLE_LOG( CORE::LOGLEVEL_IMPORTANT, AppName << ": --mcp-groups does not go with --mcp-exposure: the exposure file says which groups are enabled" );
            return false;
        }
        if ( !m_mcpProfile.IsNULLOrEmpty() && !ASSETSTORE::CAssetToolsProfile::IsKnown( m_mcpProfile ) )
        {
            GUCEF_CONSOLE_LOG( CORE::LOGLEVEL_IMPORTANT, AppName << ": --mcp-profile takes one of " << ASSETSTORE::CAssetToolsProfile::GetChoices() );
            return false;
        }
        CWorkbenchHeadlessHost::SSettings transportSettings;
        transportSettings.transport = transport;
        transportSettings.port = port;
        SetTransportSettings( transportSettings );
        CORE::CString problem;
        if ( !CWorkbenchHeadlessHost::CheckTransportSettings( transportSettings, problem ) )
        {
            GUCEF_CONSOLE_LOG( CORE::LOGLEVEL_IMPORTANT, AppName << ": " << problem );
            return false;
        }
        if ( 0 == m_idlePulseHz || m_idlePulseHz > 1000 )
        {
            GUCEF_CONSOLE_LOG( CORE::LOGLEVEL_IMPORTANT, AppName << ": --idle-pulse-hz takes 1 to 1000" );
            return false;
        }
        if ( m_capturing || !m_screenshotFile.IsNULLOrEmpty() || m_storePairOnly )
        {
            GUCEF_CONSOLE_LOG( CORE::LOGLEVEL_IMPORTANT, AppName << ": --headless does not go with --capture, --photobooth, --screenshot or --store-pair-only" );
            return false;
        }
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CWorkbenchApp::IsOffscreen( void ) const
{GUCEF_TRACE;

    return m_offscreen || ( m_capturing && !HasDisplay() );
}

/*-------------------------------------------------------------------------*/

void
CWorkbenchApp::LeaveDisplayWhenOffscreen( void )
{GUCEF_TRACE;

    if ( !IsOffscreen() )
        return;

    // Ogre makes a window of its own on the display when there is one, and its EGL support goes to X11 or Wayland as
    // soon as DISPLAY or WAYLAND_DISPLAY is set, empty or not: the surface that has no display is made with neither set
    if ( HasDisplay() )
        GUCEF_LOG( CORE::LOGLEVEL_NORMAL, AppName << ": Drawing without a window: the display is not used" );
    CORE::UnsetEnv( "DISPLAY" );
    CORE::UnsetEnv( "WAYLAND_DISPLAY" );
}

/*-------------------------------------------------------------------------*/

void
CWorkbenchApp::RegisterEventHandlers( void )
{GUCEF_TRACE;

    CORE::CGUCEFApplication& application = CORE::CCoreGlobal::Instance()->GetApplication();
    VFS::CVFS& vfs = VFS::CVfsGlobal::Instance()->GetVfs();
    m_workStartTrigger.SubscribeAndAddEventToTriggerCriterea( &application, CORE::CGUCEFApplication::FirstCycleEvent );
    m_workStartTrigger.SubscribeAndAddEventToTriggerCriterea( &vfs, VFS::CVFS::VfsInitializationCompletedEvent );

    TEventCallback callback( this, &CWorkbenchApp::OnWorkStartTrigger );
    SubscribeTo( &m_workStartTrigger, CORE::CEventAggregateTrigger::AggregateTriggerEvent, callback );
}

/*-------------------------------------------------------------------------*/

void
CWorkbenchApp::ApplyLogSettings( void )
{GUCEF_TRACE;

    GUI::CGeneralSettingsForm::ApplyGeneralSettings( m_generalSettings, GUCEF_NULL );
}

/*-------------------------------------------------------------------------*/

const CORE::CString& CWorkbenchApp::GetBootstrapConfigFile( void ) const { return m_bootstrapConfigFile; }
const CORE::CString& CWorkbenchApp::GetConfigFile( void ) const { return m_configFile; }
Int32 CWorkbenchApp::GetMinimalLogLevel( void ) const { return m_minimalLogLevel; }
const CORE::CString& CWorkbenchApp::GetLogFile( void ) const { return m_logFile; }
bool CWorkbenchApp::IsHeadless( void ) const { return m_headless; }
bool CWorkbenchApp::IsMcpStdio( void ) const { return m_headless && CWorkbenchHeadlessHost::TransportStdio == m_mcpSpec; }
CWorkbenchHeadlessHost* CWorkbenchApp::GetHeadlessHost( void ) const { return m_headlessHost; }
CWorkbenchAgentAccess* CWorkbenchApp::GetAgentAccess( void ) const { return m_agentAccess; }
Int32 CWorkbenchApp::GetExitCode( void ) const { return m_exitCode; }
bool CWorkbenchApp::IsCapturing( void ) const { return m_capturing; }
bool CWorkbenchApp::IsFinished( void ) const { return m_stopRequested; }
const CORE::CString::StringVector& CWorkbenchApp::GetMountSpecs( void ) const { return m_mountSpecs; }
const CORE::CString::StringVector& CWorkbenchApp::GetCaptureAssets( void ) const { return m_captureAssets; }
const CORE::CString::StringVector& CWorkbenchApp::GetOpenLocations( void ) const { return m_openLocations; }
GUI::CRecentLocations& CWorkbenchApp::GetRecentLocations( void ) { return m_recentLocations; }
const CORE::CString& CWorkbenchApp::GetCaptureFolder( void ) const { return m_captureFolder; }
const CPhotoboothCommandLine& CWorkbenchApp::GetPhotoboothCommandLine( void ) const { return m_photobooth; }
bool CWorkbenchApp::IsPhotoboothModeAsked( void ) const { return m_photoboothMode; }
const CPhotoboothLimits& CWorkbenchApp::GetPhotoboothLimits( void ) const { return m_photoboothLimits; }
const CORE::CString& CWorkbenchApp::GetOpenPath( void ) const { return m_openPath; }
const CORE::CString& CWorkbenchApp::GetStartMode( void ) const { return m_startMode; }
const CORE::CString& CWorkbenchApp::GetRenderer( void ) const { return m_renderer; }
const CORE::CString& CWorkbenchApp::GetCookTarget( void ) const { return m_cookTarget; }
const CORE::CString& CWorkbenchApp::GetStartCookTarget( void ) const { return m_settingsStartCookTarget; }
CIWorkbenchStageBackend* CWorkbenchApp::GetBackend( void ) const { return m_backend; }
CWorkbenchTargetWindowSet* CWorkbenchApp::GetTargetWindows( void ) const { return m_targetWindows; }
const CORE::CString::StringVector& CWorkbenchApp::GetStartTargetNotes( void ) const { return m_startTargetNotes; }
const CORE::CString& CWorkbenchApp::GetThumbnailCacheFolder( void ) const { return m_thumbnailCacheFolder; }
const CORE::CString::StringVector& CWorkbenchApp::GetIngestPaths( void ) const { return m_ingestPaths; }
const CORE::CString& CWorkbenchApp::GetSearchText( void ) const { return m_searchText; }
const CORE::CString& CWorkbenchApp::GetStoreEndpoint( void ) const { return m_storeEndpoint; }
bool CWorkbenchApp::HasStorePairCode( void ) const { return !m_storePairCode.IsEmpty(); }
bool CWorkbenchApp::IsStorePairOnly( void ) const { return m_storePairOnly; }
const CORE::CString& CWorkbenchApp::GetScreenshotFile( void ) const { return m_screenshotFile; }
const CWorkbenchPreferences& CWorkbenchApp::GetPreferences( void ) const { return m_preferences; }
const GUI::CGeneralSettings& CWorkbenchApp::GetGeneralSettings( void ) const { return m_generalSettings; }
CWorkbenchSettingsLayer* CWorkbenchApp::GetSettingsLayer( void ) const { return m_layer; }

/*-------------------------------------------------------------------------*/

bool
CWorkbenchApp::SetStartCookTarget( const CORE::CString& cookTarget )
{GUCEF_TRACE;

    const CORE::CString target = cookTarget.Trim( true ).Trim( false );
    if ( !CWorkbenchStartTargetResolver::IsKnownTarget( target ) )
        return false;
    if ( m_settingsStartCookTarget != target.Lowercase() )
    {
        m_settingsStartCookTarget = target.Lowercase();
        m_settingsDirty = true;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CWorkbenchApp::SaveConfig( CORE::CDataNode& globalConfig ) const
{GUCEF_TRACE;

    CORE::CDataNode* section = globalConfig.Structure( AppName, '/' );
    section->SetAttribute( "thumbnailCache", m_settingsThumbnailCache );
    section->SetAttribute( "captureTileSize", m_settingsTileSize );
    section->SetAttribute( "startCookTarget", m_settingsStartCookTarget );
    m_recentLocations.Save( *section );
    // the legacy node Layout is not written: the layout belongs to the Catalog (Workspaces/catalog/Layout)
    section->DelChild( "Layout" );
    SaveSession( *section );
    CWorkbenchPreferences preferences( m_preferences );
    preferences.settingsVersion = CWorkbenchPreferences::CurrentSettingsVersion;
    preferences.Save( *section );
    m_photoboothLimits.Save( *section );
    CORE::CDataNode* appArgs = globalConfig.Structure( "Main/AppArgs", '/' );
    appArgs->SetAttribute( "minimalLogLevel", m_minimalLogLevel );
    appArgs->SetAttribute( "logFile", m_settingsLogFile );
    return m_videoSettings.SaveConfig( globalConfig ) && m_generalSettings.SaveConfig( globalConfig ) && m_audioSettings.SaveConfig( globalConfig ) && m_sourcesSettings.Save( globalConfig );
}

/*-------------------------------------------------------------------------*/

bool
CWorkbenchApp::LoadConfig( const CORE::CDataNode& globalConfig )
{GUCEF_TRACE;

    // the command line goes over the settings: only what it did not give is taken from them
    const CORE::CDataNode* section = globalConfig.FindChild( AppName );
    if ( GUCEF_NULL != section )
    {
        m_settingsThumbnailCache = section->GetAttributeValueOrChildValueByName( "thumbnailCache" ).AsString( CORE::CString::Empty, true );
        m_settingsTileSize = section->GetAttributeValueOrChildValueByName( "captureTileSize" ).AsUInt32( DefaultTileSize, true );
        // what the settings say is kept as it is: a value that is no cook target is reported, and ignored, when the start target is chosen
        const CORE::CString startCookTarget = section->GetAttributeValueOrChildValueByName( "startCookTarget" ).AsString( CORE::CString::Empty, true ).Trim( true ).Trim( false );
        m_settingsStartCookTarget = startCookTarget.IsNULLOrEmpty() ? CWorkbenchStartTargetResolver::DefaultTarget : startCookTarget;
        if ( m_thumbnailCacheFolder.IsNULLOrEmpty() )
            m_thumbnailCacheFolder = m_settingsThumbnailCache;
        if ( DefaultTileSize == m_tileSize )
            m_tileSize = m_settingsTileSize;
        m_recentLocations.Load( *section );
        // the recent assets and the modes wait for the shell
        m_loadedSession.Clear();
        m_loadedSession.SetName( "Session" );
        const CORE::CDataNode* recentAssets = section->FindChild( CWorkbenchAssetContext::RecentAssetsNodeName );
        if ( GUCEF_NULL != recentAssets )
            m_loadedSession.AddChild( *recentAssets );
        const CORE::CDataNode* workspaces = section->FindChild( "Workspaces" );
        if ( GUCEF_NULL != workspaces )
            m_loadedSession.AddChild( *workspaces );
        // the legacy window settings, once: the layout becomes the Catalog's, the legacy workspace leaves the records
        const CORE::CDataNode* legacyLayout = section->FindChild( "Layout" );
        CORE::CDataNode* sessionWorkspaces = m_loadedSession.FindChild( "Workspaces" );
        if ( GUCEF_NULL == sessionWorkspaces && GUCEF_NULL != legacyLayout )
            sessionWorkspaces = m_loadedSession.AddChild( "Workspaces" );
        if ( GUCEF_NULL != sessionWorkspaces && CCatalogWorkspace::MigrateLegacySettings( legacyLayout, *sessionWorkspaces ) )
            GUCEF_LOG( CORE::LOGLEVEL_NORMAL, AppName << ": The legacy window layout is the layout of the Catalog" );
        m_preferences.Load( *section );
        m_photoboothLimits.Load( *section );
    }
    const CORE::CDataNode* appArgs = globalConfig.Search( "Main/AppArgs", '/', true, true );
    if ( GUCEF_NULL != appArgs )
    {
        m_minimalLogLevel = appArgs->GetAttributeValueOrChildValueByName( "minimalLogLevel" ).AsInt32( m_minimalLogLevel, true );
        m_settingsLogFile = appArgs->GetAttributeValueOrChildValueByName( "logFile" ).AsString( CORE::CString::Empty, true );
        if ( m_logFile.IsNULLOrEmpty() )
            m_logFile = m_settingsLogFile;
    }
    m_videoSettings.LoadConfig( globalConfig );
    m_generalSettings.LoadConfig( globalConfig );
    m_audioSettings.LoadConfig( globalConfig );
    if ( m_preferences.settingsVersion < 1 )
    {
        // settings of before the developer console of the workbench: what they say about the console was never a choice
        m_generalSettings.SetDeveloperConsole( true );
    }
    if ( m_preferences.settingsVersion < 2 )
    {
        // the 60 seconds of before were the default, not a choice: the scene of a pack gets the time it needs
        m_preferences.maxSceneSeconds = CWorkbenchPreferences::DefaultMaxSceneSeconds;
    }
    m_preferences.settingsVersion = CWorkbenchPreferences::CurrentSettingsVersion;
    const CORE::CDataNode* toolSet = globalConfig.FindChild( ASSETSTORE::CAssetToolSetSettings::SectionName );
    if ( GUCEF_NULL != toolSet )
    {
        m_toolSetSection = *toolSet;
        m_hasToolSetSection = true;
    }
    if ( !m_sourcesSettings.Load( globalConfig ) )
        GUCEF_WARNING_LOG( CORE::LOGLEVEL_IMPORTANT, AppName << ": The settings of the asset sources cannot be read completely, defaults are used for what is wrong" );
    m_credentials.ApplySettings( m_sourcesSettings );
    return true;
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CWorkbenchApp::GetClassTypeName( void ) const
{GUCEF_TRACE;

    return ClassTypeName;
}

/*-------------------------------------------------------------------------*/

void
CWorkbenchApp::OnWorkStartTrigger( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData )
{GUCEF_TRACE;

    if ( m_started )
        return;
    m_started = true;

    TEventCallback callback( this, &CWorkbenchApp::OnPulse );
    SubscribeTo( CORE::CCoreGlobal::Instance()->GetPulseGenerator().GetPointerAlways(), CORE::CPulseGenerator::PulseEvent, callback );
    Start();
}

/*-------------------------------------------------------------------------*/

void
CWorkbenchApp::Start( void )
{GUCEF_TRACE;

    // the watch first: mounting an archive can hang as well as drawing
    if ( 0 != m_captureDeadlineMs && !CCaptureDeadlineTaskConsumer::Start( m_captureDeadlineMs ) )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, AppName << ": The deadline of the capture cannot be watched" );
        Stop( 4 );
        return;
    }
    if ( m_mountSpecs.empty() && m_capturing && !m_photobooth.IsAsked() )
    {
        GUCEF_WARNING_LOG( CORE::LOGLEVEL_IMPORTANT, AppName << ": There is nothing mounted, give --mount <mountPoint>=<folder or archive>" );
    }
    else
    if ( m_mountSpecs.empty() && m_openLocations.empty() )
    {
        GUCEF_LOG( CORE::LOGLEVEL_NORMAL, AppName << ": Nothing is open: use the buttons of the Content tab, Ctrl+O, or give a path on the command line" );
    }
    if ( m_capturing && !m_openLocations.empty() )
    {
        GUCEF_WARNING_LOG( CORE::LOGLEVEL_IMPORTANT, AppName << ": The paths on the command line are for the workbench with a window; --capture takes its mounts from --mount" );
    }
    m_mounter.MountAll( m_mountSpecs );
    if ( m_capturing && !m_photobooth.IsAsked() && 0 == m_mounter.GetMountCount() )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, AppName << ": Nothing could be mounted, there is nothing to capture" );
        Stop( 4 );
        return;
    }
    if ( !CreateWorkbenchWindow() )
    {
        Stop( m_headless ? 4 : 2 );
        return;
    }
    if ( m_capturing ? !StartCapture() : !StartInteractive() )
    {
        Stop( m_capturing ? 5 : ( m_headless ? 4 : 3 ) );
        return;
    }
    Int32 headlessExitCode = 4;
    if ( m_headless && !StartHeadless( headlessExitCode ) )
        Stop( headlessExitCode );
    else
    if ( !m_headless && !m_capturing )
        StartAgentAccess();
}

/*-------------------------------------------------------------------------*/

void
CWorkbenchApp::StartAgentAccess( void )
{GUCEF_TRACE;

    if ( GUCEF_NULL == m_shell || GUCEF_NULL != m_agentAccess )
        return;
    CWorkbenchAgentAccess::SOptions options;
    if ( !m_stateDir.IsNULLOrEmpty() )
        options.stateDir = m_stateDir;
    m_agentAccess = GUCEF_NEW CWorkbenchAgentAccess( *m_shell, options );
    if ( GUCEF_NULL != m_layer && GUCEF_NULL != m_layer->GetGeneralPage() )
        m_layer->GetGeneralPage()->SetAgentAccess( m_agentAccess );
    // a start that fails is told in the strip and the log; the workbench works on without it
    m_agentAccess->ApplySettings( m_preferences.agentAccess );
}

/*-------------------------------------------------------------------------*/

UInt32
CWorkbenchApp::GetPulseIntervalMs( void ) const
{GUCEF_TRACE;

    return GUCEF_NULL != m_headlessHost && !m_stopRequested ? m_headlessHost->GetPulseIntervalMs() : PulseIntervalMs;
}

/*-------------------------------------------------------------------------*/

void
CWorkbenchApp::SetTransportSettings( CWorkbenchHeadlessHost::SSettings& settings ) const
{GUCEF_TRACE;

    settings.profile = m_mcpProfile;
    settings.tokenFile = m_mcpTokenFile;
    settings.tlsCertificateFile = m_mcpTlsCert;
    settings.tlsKeyFile = m_mcpTlsKey;
    settings.tlsCaFile = m_mcpTlsCa;
    settings.bindAddress = m_mcpBind;
    settings.allowedHosts = m_mcpAllowedHosts;
}

/*-------------------------------------------------------------------------*/

bool
CWorkbenchApp::StartHeadless( Int32& exitCode )
{GUCEF_TRACE;

    exitCode = 4;
    CWorkbenchHeadlessHost::SSettings settings;
    if ( m_hasToolSetSection )
    {
        // strictly: a section with one wrong member changes nothing and the run does not start
        CORE::CString problem;
        if ( !settings.tools.LoadStrict( m_toolSetSection, problem ) )
        {
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, AppName << ": The settings are refused: " << problem );
            exitCode = 3;
            return false;
        }
    }
    if ( !m_mcpExposure.IsNULLOrEmpty() )
        settings.tools.exposureFile = m_mcpExposure;
    if ( !m_mcpGroups.IsNULLOrEmpty() && !settings.tools.exposureFile.IsNULLOrEmpty() )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, AppName << ": --mcp-groups does not go with the exposure file the settings name: the file says which groups are enabled" );
        exitCode = 2;
        return false;
    }
    settings.remoteStore = m_remoteStoreAsked;
    CWorkbenchHeadlessHost::ParseTransport( m_mcpSpec, settings.transport, settings.port );
    SetTransportSettings( settings );
    if ( !m_mcpGroups.IsNULLOrEmpty() )
        CWorkbenchHeadlessHost::ParseGroups( m_mcpGroups, settings.groups );
    settings.profile = m_mcpProfile;
    if ( !m_stateDir.IsNULLOrEmpty() )
        settings.stateDir = m_stateDir;
    settings.idlePulseHz = m_idlePulseHz;
    settings.activePulseIntervalMs = PulseIntervalMs;
    m_headlessHost = GUCEF_NEW CWorkbenchHeadlessHost( *m_shell, settings );
    CORE::CString error;
    if ( !m_headlessHost->Start( error ) )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, AppName << ": The MCP host did not start: " << error );
        GUCEF_DELETE m_headlessHost;
        m_headlessHost = GUCEF_NULL;
        return false;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

void
CWorkbenchApp::StepHeadless( void )
{GUCEF_TRACE;

    if ( GUCEF_NULL == m_headlessHost )
        return;
    if ( m_headlessHost->IsShutdownRequested() )
    {
        Stop( 0 );
        return;
    }
    // an idle session draws nothing; while an agent works the views and the forms are brought up to date by the frames
    if ( !m_headlessHost->Update() || m_window.IsNULL() || GUCEF_NULL == m_backend )
        return;
    const UInt64 now = MT::PrecisionTickCount();
    const UInt64 resolution = MT::PrecisionTimerResolution();
    if ( 0 != m_lastFrameTick && 0 != resolution && ( now - m_lastFrameTick ) * 1000 / resolution < 1000 / OffscreenFrameRate )
        return;
    m_lastFrameTick = now;
    CIdleFrameCallback idle;
    m_backend->DrawFrame( m_window, idle );
}

/*-------------------------------------------------------------------------*/

void
CWorkbenchApp::ApplyDrawingSettings( GUI::CVideoSettings& settings, bool offscreen, bool capturing )
{GUCEF_TRACE;

    if ( capturing )
    {
        // the window is only the place that Ogre draws in
        settings.SetResolution( 320, 240, 32 );
        settings.SetVSyncState( false );
    }
    if ( offscreen )
    {
        // a window that is on no screen draws the frames it paces itself, at its frequency. A capture draws its pictures
        // itself; every other run needs the frames, as the views and the forms are brought up to date by them
        if ( capturing )
            settings.SetFrequency( 0 );
        else
        if ( 0 == settings.GetFrequency() )
            settings.SetFrequency( OffscreenFrameRate );
    }
}

/*-------------------------------------------------------------------------*/

bool
CWorkbenchApp::ChooseStartTarget( void )
{GUCEF_TRACE;

    m_backend = GUCEF_NULL;
    m_startTargetNotes.clear();

    // the cook target of the window: the command line, the settings, the other backend when that one cannot make the window. A capture
    // is made by the backend of the target it was asked for or not at all
    CWorkbenchGlobal* global = CWorkbenchGlobal::Instance();
    if ( GUCEF_NULL == global )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, AppName << ": The stage backends are not available" );
        return false;
    }
    CWorkbenchStartTargetResolver resolver;
    const bool resolved = m_capturing ? resolver.Resolve( global->GetStageBackendRegistry(), m_cookTarget, CORE::CString::Empty, STAGEUSE_CAPTURES, false )
                                      : resolver.Resolve( global->GetStageBackendRegistry(), m_cookTarget, m_settingsStartCookTarget );
    m_startTargetNotes = resolver.GetNotes();
    for ( size_t i=0; i<m_startTargetNotes.size(); ++i )
        GUCEF_WARNING_LOG( CORE::LOGLEVEL_IMPORTANT, AppName << ": " << m_startTargetNotes[ i ] );
    if ( !resolved )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, AppName << ": The window cannot be made: " << resolver.GetProblem() );
        return false;
    }
    m_backend = resolver.GetBackend();
    // the resource groups of the mounts belong to the line that draws the window
    m_mounter.SetResourceLocations( m_backend->GetResourceLocations() );
    m_backend->SetBloomDefaults( m_bloomEnabled, m_bloomExposureEv );
    GUCEF_LOG( CORE::LOGLEVEL_NORMAL, AppName << ": The window shows the cook target " << resolver.GetTarget() << " (" << m_backend->GetDisplayName() << ")" );
    return true;
}

/*-------------------------------------------------------------------------*/

void
CWorkbenchApp::ReportStartTargetNotes( CWorkbenchShell& shell ) const
{GUCEF_TRACE;

    GUI::CReportViewForm* report = shell.GetReport();
    if ( GUCEF_NULL == report )
        return;
    for ( size_t i=0; i<m_startTargetNotes.size(); ++i )
        report->AddEntry( GUI::CReportViewForm::SEVERITY_WARNING, CORE::CString::Empty, "Cook target", m_startTargetNotes[ i ] );
}

/*-------------------------------------------------------------------------*/

bool
CWorkbenchApp::CreateWorkbenchWindow( void )
{GUCEF_TRACE;

    if ( !ChooseStartTarget() )
        return false;

    GUI::TWindowManagerBackendPtr backend = GUI::CGuiGlobal::Instance()->GetWindowManager().GetBackend( m_backend->GetWindowBackendName() );
    if ( backend.IsNULL() )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, AppName << ": There is no window backend " << m_backend->GetWindowBackendName() << " (is its plugin loaded?)" );
        m_backend = GUCEF_NULL;
        return false;
    }

    // the backend's own headless surface where there is no display to make a window on, and where it was asked for
    const bool offscreen = IsOffscreen();
    LeaveDisplayWhenOffscreen();
    CORE::CValueList params;
    if ( offscreen )
        m_backend->GetOffscreenWindowParameters( params );

    GUI::CVideoSettings windowSettings( m_videoSettings );
    if ( !m_renderer.IsNULLOrEmpty() )
        windowSettings.SetRenderer( m_renderer );
    // the surface without a display is one of OpenGL: the automatic choice could take another render system
    if ( offscreen && windowSettings.GetRenderer().IsNULLOrEmpty() )
        windowSettings.SetRenderer( "OpenGL" );
    ApplyDrawingSettings( windowSettings, offscreen, m_capturing );
    // a headless run draws its frames itself, and only while an agent works (StepHeadless())
    if ( m_headless )
        windowSettings.SetFrequency( 0 );
    if ( offscreen && !windowSettings.GetRenderer().IsNULLOrEmpty() && !windowSettings.GetRenderer().Equals( "OpenGL", false ) )
        GUCEF_WARNING_LOG( CORE::LOGLEVEL_IMPORTANT, AppName << ": Without a display only the renderer OpenGL can draw, " << windowSettings.GetRenderer() << " needs a window" );
    m_window = backend->CreateWindowContext( WindowTitle, windowSettings, &params );
    if ( m_window.IsNULL() )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, AppName << ": The window could not be made" );
        m_backend = GUCEF_NULL;
        return false;
    }

    CORE::CString::StringVector renderers;
    backend->GetAvailableRenderers( renderers );
    GUCEF_SYSTEM_LOG( CORE::LOGLEVEL_IMPORTANT, AppName << ": Renderers " << CORE::CString().Combine( renderers, ',' ) << ", asked for "
        << ( windowSettings.GetRenderer().IsNULLOrEmpty() ? CORE::CString( "automatic" ) : windowSettings.GetRenderer() ) << ", drawing with " << m_window->GetProperty( "RENDERER" ) );

    TEventCallback callback( this, &CWorkbenchApp::OnCloseRequest );
    SubscribeTo( m_window.GetPointerAlways(), GUI::CWindowContext::WindowContextCloseRequestEvent, callback );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CWorkbenchApp::StartCapture( void )
{GUCEF_TRACE;

    m_capture = GUCEF_NEW CAssetCapture( m_window, *m_backend );
    if ( !m_capture->Initialize( m_tileSize ) )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, AppName << ": The render path of the capture cannot be made" );
        return false;
    }
    if ( m_photobooth.IsAsked() )
    {
        m_capture->SetPreferCookedFlag( &m_preferences.preferCookedOutput );
        return true;
    }
    // a source or intermediate capture shows the file that is asked for, not the cooked output a store may have of it
    if ( "source" == m_captureStage || "intermediate" == m_captureStage )
        m_capture->SetPreferCookedFlag( &m_neverPreferCooked );
    m_captureResult.Start( m_captureStage, m_tileSize );
    const CORE::CString folder = CORE::RelativePath( m_captureFolder );
    if ( !CORE::DirExists( folder ) && !CORE::CreateDirs( folder ) )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, AppName << ": The folder " << folder << " cannot be made" );
        return false;
    }
    GUCEF_LOG( CORE::LOGLEVEL_NORMAL, AppName << ": Capturing " << (UInt32) m_captureAssets.size() << " assets to " << folder << ", views of " << m_tileSize << " pixels" );
    return true;
}

/*-------------------------------------------------------------------------*/

void
CWorkbenchApp::CaptureNext( void )
{GUCEF_TRACE;

    if ( m_nextCapture >= (UInt32) m_captureAssets.size() )
    {
        m_captureResult.SetComplete();
        SaveCaptureResult();
        Stop( 0 == m_captureFailures ? 0 : 3 );
        return;
    }
    const CORE::CString asset = m_captureAssets[ m_nextCapture++ ];
    IMAGE::TPixelMapPtr sheet;
    bool done = false;
    CViewPresetTracker::EPreset viewPreset = CViewPresetTracker::PRESET_FRAME;
    const bool fourViews = !m_viewName.IsNULLOrEmpty() && CViewPresetTracker::TryParsePreset( m_viewName, viewPreset ) && CViewPresetTracker::PRESET_FOUR_VIEWS == viewPreset;
    CAssetCapture::SSheetInfo info;
    CORE::CString reason = "the asset cannot be loaded or drawn";
    try
    {
        if ( m_capture->CaptureContactSheet( m_mounter, asset, sheet, fourViews, &info ) )
        {
            const CORE::CString name = CAssetCapture::MakeSheetFileName( asset );
            const CORE::CString file = CORE::CombinePath( CORE::RelativePath( m_captureFolder ), name );
            done = CAssetCapture::WritePng( sheet, file );
            if ( done )
            {
                GUCEF_LOG( CORE::LOGLEVEL_IMPORTANT, AppName << ": Wrote " << file << " (" << sheet->GetWidthInPixels() << "x" << sheet->GetHeightInPixels() << ") for " << asset );
                m_captureResult.AddSheet( asset, name, info, fourViews );
            }
            else
                reason = "the sheet cannot be written";
        }
    }
    catch ( const std::exception& e )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, AppName << ": The capture of " << asset << " failed: " << e.what() );
        reason = "the asset cannot be loaded or drawn: an exception";
    }
    if ( !done )
    {
        ++m_captureFailures;
        m_captureResult.AddFailure( asset, reason );
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, AppName << ": No contact sheet for " << asset );
    }
    SaveCaptureResult();
}

/*-------------------------------------------------------------------------*/

void
CWorkbenchApp::SaveCaptureResult( void )
{GUCEF_TRACE;

    if ( m_captureResultFile.IsNULLOrEmpty() )
        return;
    CORE::CString problem;
    if ( !m_captureResult.Save( CORE::RelativePath( m_captureResultFile ), problem ) )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, AppName << ": The result of the capture cannot be written: " << problem );
        ++m_captureFailures;
    }
}

/*-------------------------------------------------------------------------*/

void
CWorkbenchApp::TakeCommandLinePhoto( void )
{GUCEF_TRACE;

    CPhotoboothResult result;
    CWorkbenchGlobal* global = CWorkbenchGlobal::Instance();
    if ( GUCEF_NULL == global )
    {
        Stop( m_photobooth.Run( m_mounter, *m_capture, m_preferences, m_photoboothLimits, result ) );
        return;
    }
    // settings that name another cook target than the window's are served by a hidden window of that target's backend, in this process
    CWorkbenchCapturePass pass( global->GetStageBackendRegistry(), m_capture, m_tileSize );
    GUI::CVideoSettings passSettings( m_videoSettings );
    if ( !m_renderer.IsNULLOrEmpty() )
        passSettings.SetRenderer( m_renderer );
    pass.SetWindowSettings( passSettings, IsOffscreen() );
    Stop( m_photobooth.Run( m_mounter, *m_capture, m_preferences, m_photoboothLimits, result, &pass ) );
}

/*-------------------------------------------------------------------------*/

bool
CWorkbenchApp::StartInteractive( void )
{GUCEF_TRACE;

    m_gui = GUI::CGuiGlobal::Instance()->GetGuiManager().CreateGUIContext( m_backend->GetGuiDriverName(), m_window );
    GUI::CGUIContext* context = m_gui.IsNULL() ? GUCEF_NULL : m_gui->AsGUIContext();
    if ( GUCEF_NULL == context )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, AppName << ": There is no GUI driver " << m_backend->GetGuiDriverName() << " (is its plugin loaded?)" );
        return false;
    }

    // the forms follow the real resolution of the window
    context->SetLogicalResolution( 0, 0 );
    if ( !GUI::CGuiGlobal::Instance()->MountData() || !context->RegisterFont( FontName, GUI::CGuiGlobal::DefaultUiFontPath, FontPixelSize ) )
        GUCEF_WARNING_LOG( CORE::LOGLEVEL_IMPORTANT, AppName << ": The font of the forms cannot be made (is the plugin fontpluginFREETYPE loaded?)" );
    CORE::CDataNode theme;
    GUI::BuildDarkTheme( theme, FontName );
    context->SetTheme( theme );

    // the thumbnails are made by a render path of their own, the size of a thumbnail tile
    m_capture = GUCEF_NEW CAssetCapture( m_window, *m_backend );
    if ( !m_capture->Initialize( ThumbnailTileSize ) )
    {
        GUCEF_WARNING_LOG( CORE::LOGLEVEL_IMPORTANT, AppName << ": The render path of the thumbnails cannot be made, the content browser shows no thumbnails" );
        GUCEF_DELETE m_capture;
        m_capture = GUCEF_NULL;
    }

    CORE::CString cache = m_thumbnailCacheFolder;
    if ( cache.IsNULLOrEmpty() )
        cache = "$CACHEDIR$/AssetWorkbench/thumbnails";
    m_shell = GUCEF_NEW CWorkbenchShell( m_mounter, m_backend );
    if ( !m_shell->Initialize( *context, m_capture, cache ) )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, AppName << ": The forms of the workbench cannot be made" );
        return false;
    }
    // what the choice of the start target had to say comes before the report view could take it
    ReportStartTargetNotes( *m_shell );
    if ( !CreateInput() && !m_headless )
        GUCEF_WARNING_LOG( CORE::LOGLEVEL_IMPORTANT, AppName << ": The window has no input, the workbench cannot be used" );
    // the sounds of the previews: the device of the audio settings, the null driver without a screen
    if ( !m_shell->StartAudio( m_audioSettings, m_headless ) )
        GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, AppName << ": No audio device opens, the effects and sounds play without sound" );
    // the layout of the last session comes back, and is kept again when the user shapes it
    m_shell->SetPreferences( &m_preferences );
    m_shell->SetPhotoboothLimits( m_photoboothLimits );
    m_shell->SetPackPresentationOverride( m_presentationOverride );
    m_shell->SetResourceViewOverride( m_resourceViewOverride );
    m_shell->SetResourceViewStartPath( m_resourcePath );
    m_shell->SetPresentationKindOverride( m_presentationKind );
    TEventCallback preferencesCallback( this, &CWorkbenchApp::OnSettingsApplied );
    SubscribeTo( m_shell, CWorkbenchShell::PreferencesChangedEvent, preferencesCallback );
    TEventCallback quitCallback( this, &CWorkbenchApp::OnQuitApproved );
    SubscribeTo( m_shell, CWorkbenchShell::QuitApprovedEvent, quitCallback );
    TEventCallback startTargetCallback( this, &CWorkbenchApp::OnStartTargetChosen );
    SubscribeTo( m_shell, CWorkbenchShell::StartTargetChosenEvent, startTargetCallback );

    // the windows of "Show in target" are made like the main window, each on the line of its own cook target
    CWorkbenchGlobal* workbenchGlobal = CWorkbenchGlobal::Instance();
    if ( GUCEF_NULL != workbenchGlobal )
    {
        const bool offscreen = IsOffscreen();
        GUI::CVideoSettings targetWindowSettings( m_videoSettings );
        if ( !m_renderer.IsNULLOrEmpty() )
            targetWindowSettings.SetRenderer( m_renderer );
        if ( offscreen && targetWindowSettings.GetRenderer().IsNULLOrEmpty() )
            targetWindowSettings.SetRenderer( "OpenGL" );
        ApplyDrawingSettings( targetWindowSettings, offscreen, false );
        if ( m_headless )
            targetWindowSettings.SetFrequency( 0 );
        m_targetWindows = GUCEF_NEW CWorkbenchTargetWindowSet( workbenchGlobal->GetStageBackendRegistry(), m_mounter );
        m_targetWindows->SetWindowSettings( targetWindowSettings, offscreen );
        m_targetWindows->SetInputEnabled( !m_offscreen );
        m_targetWindows->SetPreferCookedFlag( &m_preferences.preferCookedOutput );
        m_targetWindows->SetCameraSource( &m_shell->GetController() );
        m_shell->SetTargetWindows( m_targetWindows );
    }
    m_shell->SetCredentials( &m_credentials );
    m_shell->SetAuthManager( &AUTH::CAuthGlobal::Instance()->GetManager() );

    // the settings window, the developer console, the help and the tooltips; then the private store plugins, before the sources look for stores
    m_layer = GUCEF_NEW CWorkbenchSettingsLayer( *m_shell, m_preferences );
    m_layer->SetVideoSettings( m_videoSettings );
    m_layer->SetGeneralSettings( m_generalSettings );
    m_layer->SetAudioSettings( m_audioSettings );
    if ( !m_layer->Create() )
    {
        GUCEF_WARNING_LOG( CORE::LOGLEVEL_IMPORTANT, AppName << ": The settings window, the console or the help cannot be made, the workbench works without them" );
    }
    else
    {
        CORE::CString::StringVector renderers;
        GUI::TWindowManagerBackendPtr backend = GUI::CGuiGlobal::Instance()->GetWindowManager().GetBackend( m_backend->GetWindowBackendName() );
        if ( !backend.IsNULL() )
            backend->GetAvailableRenderers( renderers );
        m_layer->SetRenderers( renderers, m_window->GetProperty( "RENDERER" ) );
        m_layer->SetWindow( m_backend->GetWindowBackendName(), m_window );
        m_layer->ApplyGeneralSettings();
        TEventCallback settingsCallback( this, &CWorkbenchApp::OnSettingsApplied );
        SubscribeTo( m_layer, CWorkbenchSettingsLayer::SettingsAppliedEvent, settingsCallback );
    }
    m_layer->LoadPrivatePlugins();
    if ( !m_shell->InitializeSources( m_sourcesSettings ) )
        GUCEF_WARNING_LOG( CORE::LOGLEVEL_IMPORTANT, AppName << ": The primary store is not available, the asset sources show it" );
    m_layer->BindSources();
    ConfigureStoreConnection();

    // the places of the command line are opened as the dialogs do, then the asset of --open
    m_shell->SetRecentLocations( &m_recentLocations );
    TEventCallback recentCallback( this, &CWorkbenchApp::OnRecentLocationsChanged );
    SubscribeTo( &m_recentLocations, GUI::CRecentLocations::ChangedEvent, recentCallback );
    for ( size_t i=0; i<m_openLocations.size(); ++i )
        m_shell->OpenLocation( m_openLocations[ i ] );
    if ( !m_openPath.IsNULLOrEmpty() )
    {
        // a pack (a folder of the VFS) shows its presentation, as the user asked for it by naming it; an asset is shown as it is
        if ( VFS::CVfsGlobal::Instance()->GetVfs().DirExists( CAssetMounter::NormalizePath( m_openPath ) ) )
            m_shell->OpenPack( m_openPath, true );
        else
            m_shell->OpenAsset( m_openPath );
    }
    if ( !m_viewName.IsNULLOrEmpty() && !m_shell->ApplyViewPreset( m_viewName ) )
        GUCEF_WARNING_LOG( CORE::LOGLEVEL_IMPORTANT, AppName << ": There is no view preset " << m_viewName );
    // what the command line named is shown at once; from here on the interface opens in the background and keeps drawing
    RestoreSession();
    // --layout: a layout name is the Catalog in its fold state
    if ( !m_layoutName.IsNULLOrEmpty() && !m_shell->ApplyCatalogLayout( m_layoutName ) )
        GUCEF_WARNING_LOG( CORE::LOGLEVEL_IMPORTANT, AppName << ": There is no layout " << m_layoutName );
    if ( m_photoboothMode && GUCEF_NULL != m_shell->GetPhotobooth() )
        m_shell->GetPhotobooth()->SetOn( true );
    m_shell->SetAsyncOpenEnabled( true );
    GUCEF_LOG( CORE::LOGLEVEL_NORMAL, AppName << ": Started, drawing with " << m_window->GetProperty( "RENDERER" ) );
    return true;
}

/*-------------------------------------------------------------------------*/

void
CWorkbenchApp::OnStartTargetChosen( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData )
{GUCEF_TRACE;

    const CORE::TCloneableString* target = static_cast< const CORE::TCloneableString* >( eventData );
    if ( GUCEF_NULL != target && SetStartCookTarget( target->GetData() ) )
        GUCEF_LOG( CORE::LOGLEVEL_NORMAL, AppName << ": The main window opens on the cook target " << m_settingsStartCookTarget << " at the next start" );
}

/*-------------------------------------------------------------------------*/

bool
CWorkbenchApp::CreateInput( void )
{GUCEF_TRACE;

    GUI::CGUIContext* context = m_gui.IsNULL() ? GUCEF_NULL : m_gui->AsGUIContext();
    if ( GUCEF_NULL == context || m_offscreen )
        return false;
    return m_windowInput.Attach( *context, m_window );
}

/*-------------------------------------------------------------------------*/

void
CWorkbenchApp::KeepRecentLocations( void )
{GUCEF_TRACE;

    // only the list of recent places and the layout of the window are written to the settings file of the user: the rest of the file stays as it is
    CORE::CConfigStore& configStore = CORE::CCoreGlobal::Instance()->GetConfigStore();
    const CORE::CString file = configStore.GetConsolidatedConfigFile();
    if ( file.IsNULLOrEmpty() )
        return;
    CORE::CDStoreCodecRegistry::TDStoreCodecPtr codec;
    if ( !CORE::CCoreGlobal::Instance()->GetDStoreCodecRegistry().TryLookup( configStore.GetConsolidatedConfigFileCodecType(), codec, false ) || codec.IsNULL() )
    {
        GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, AppName << ": There is no codec to keep the recent places in the settings with" );
        return;
    }
    CORE::CDataNode settings;
    if ( !codec->BuildDataTree( &settings, file ) )
        settings.SetName( AppName );
    CORE::CDataNode* section = settings.Structure( AppName, '/' );
    if ( GUCEF_NULL != section )
    {
        // what the settings window changes is kept with them: the video, general and audio settings, the stores and the preferences
        m_preferences.settingsVersion = CWorkbenchPreferences::CurrentSettingsVersion;
        m_preferences.Save( *section );
        if ( m_settingsDirty )
        {
            section->SetAttribute( "startCookTarget", m_settingsStartCookTarget );
            m_videoSettings.SaveConfig( settings );
            m_generalSettings.SaveConfig( settings );
            m_audioSettings.SaveConfig( settings );
        }
    }
    if ( GUCEF_NULL != section )
    {
        SaveSession( *section );
        // the legacy node Layout is not written: the layout belongs to the Catalog (Workspaces/catalog/Layout)
        section->DelChild( "Layout" );
    }
    if ( GUCEF_NULL == section || !m_recentLocations.Save( *section ) || !codec->StoreDataTree( &settings, file ) )
    {
        GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, AppName << ": The recent places, the layout and the settings cannot be kept in the settings file " << file );
    }
    m_settingsDirty = false;
}

/*-------------------------------------------------------------------------*/

void
CWorkbenchApp::SaveSession( CORE::CDataNode& section ) const
{GUCEF_TRACE;

    if ( GUCEF_NULL == m_shell || GUCEF_NULL == m_shell->GetFrame() )
    {
        // the shell is not there (yet): what was loaded is kept as it was
        const CORE::CDataNode* recentAssets = m_loadedSession.FindChild( CWorkbenchAssetContext::RecentAssetsNodeName );
        const CORE::CDataNode* workspaces = m_loadedSession.FindChild( "Workspaces" );
        if ( GUCEF_NULL != recentAssets )
        {
            section.DelChild( CWorkbenchAssetContext::RecentAssetsNodeName );
            section.AddChild( *recentAssets );
        }
        if ( GUCEF_NULL != workspaces )
        {
            section.DelChild( "Workspaces" );
            section.AddChild( *workspaces );
        }
        return;
    }
    m_shell->GetAssetContext().SaveRecentAssets( section );
    CORE::CDataNode* workspaces = section.Structure( "Workspaces", '/' );
    if ( GUCEF_NULL != workspaces )
        m_shell->GetFrame()->GetWorkspaces().Save( *workspaces );
}

/*-------------------------------------------------------------------------*/

void
CWorkbenchApp::RestoreSession( void )
{GUCEF_TRACE;

    if ( GUCEF_NULL == m_shell || GUCEF_NULL == m_shell->GetFrame() )
        return;
    m_shell->GetAssetContext().LoadRecentAssets( m_loadedSession );
    GUI::CWorkspaceManager& workspaces = m_shell->GetFrame()->GetWorkspaces();
    const CORE::CDataNode* saved = m_loadedSession.FindChild( "Workspaces" );
    if ( GUCEF_NULL != saved )
        workspaces.Load( *saved );

    // the mode of the command line (--mode, --photobooth-mode), else the mode of the last session, the Catalog
    // on the first start
    CORE::CString startId = workspaces.GetLoadedActiveId();
    if ( startId.IsNULLOrEmpty() || GUCEF_NULL == workspaces.Find( startId ) )
        startId = CCatalogWorkspace::WorkspaceId;
    if ( !m_startMode.IsNULLOrEmpty() )
    {
        if ( GUCEF_NULL != workspaces.Find( m_startMode ) )
            startId = m_startMode;
        else
            GUCEF_WARNING_LOG( CORE::LOGLEVEL_IMPORTANT, AppName << ": There is no mode " << m_startMode << ": the window starts in " << startId );
    }
    CORE::CString argument;
    const CORE::CString& shown = m_shell->GetAssetContext().GetShownPath();
    if ( CCatalogWorkspace::WorkspaceId == startId && !m_openPath.IsNULLOrEmpty() && !shown.IsNULLOrEmpty() && CCatalogWorkspace::IsViewerKind( m_shell->GetAssetContext().GetShownKind() ) )
        argument = "viewer:" + shown;
    if ( !m_openPath.IsNULLOrEmpty() && !VFS::CVfsGlobal::Instance()->GetVfs().DirExists( CAssetMounter::NormalizePath( m_openPath ) ) &&
         CWorkbenchHandoff::IsOriginalGone( m_openPath ) && GUCEF_NULL != m_shell->GetHandoff() )
    {
        // an asset of the command line that is not there: the handoff asks to reprocess it and continues in the mode
        m_shell->GetHandoff()->HandOff( startId, m_openPath );
    }
    else
    if ( startId != workspaces.GetActiveId() && !workspaces.SwitchTo( startId, argument ) )
        GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, AppName << ": The window cannot start in the mode " << startId );

    // a change of the mode or of the recent assets is kept in the settings of the user, a layout the user shaped once it is quiet
    TEventCallback sessionCallback( this, &CWorkbenchApp::OnRecentLocationsChanged );
    SubscribeTo( &workspaces, GUI::CWorkspaceManager::WorkspaceChangedEvent, sessionCallback );
    TEventCallback layoutCallback( this, &CWorkbenchApp::OnLayoutChanged );
    SubscribeTo( &workspaces, GUI::CWorkspaceManager::LayoutChangedEvent, layoutCallback );
    SubscribeTo( &m_shell->GetAssetContext(), CWorkbenchAssetContext::RecentAssetsChangedEvent, sessionCallback );
}

/*-------------------------------------------------------------------------*/

void
CWorkbenchApp::OnRecentLocationsChanged( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData )
{GUCEF_TRACE;

    // kept in the settings of the user from the next pulse on
    m_recentDirty = true;
}

/*-------------------------------------------------------------------------*/

void
CWorkbenchApp::OnLayoutChanged( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData )
{GUCEF_TRACE;

    // kept in the settings of the user once the user let go of the splitter: not for every pixel of a drag
    m_layoutDirty = true;
    m_layoutChangedTick = MT::PrecisionTickCount();
}

/*-------------------------------------------------------------------------*/

void
CWorkbenchApp::OnSettingsApplied( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData )
{GUCEF_TRACE;

    if ( GUCEF_NULL == m_layer )
        return;
    // what the window applied is the application's now, and is kept in the settings of the user from the next pulse on
    m_videoSettings = m_layer->GetVideoSettings();
    m_generalSettings = m_layer->GetGeneralSettings();
    m_audioSettings = m_layer->GetAudioSettings();
    m_settingsDirty = true;
    // the audio of the previews opens the device of the applied settings
    if ( GUCEF_NULL != m_shell )
        m_shell->StartAudio( m_audioSettings, m_headless );
    if ( GUCEF_NULL != m_agentAccess )
    {
        m_agentAccess->ApplySettings( m_preferences.agentAccess );
        // Apply leaves the window open: its page shows the endpoint as it is after it
        if ( GUCEF_NULL != m_layer->GetGeneralPage() )
            m_layer->GetGeneralPage()->ShowAgentState();
    }
}

/*-------------------------------------------------------------------------*/

void
CWorkbenchApp::OnCloseRequest( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData )
{GUCEF_TRACE;

    RequestClose();
}

/*-------------------------------------------------------------------------*/

bool
CWorkbenchApp::RequestClose( void )
{GUCEF_TRACE;

    // what is not saved is asked about first; the answer stops the workbench (OnQuitApproved)
    if ( GUCEF_NULL != m_shell && !m_shell->RequestQuit() )
    {
        GUCEF_LOG( CORE::LOGLEVEL_NORMAL, AppName << ": The window is asked to close; the rig edits that are not saved are asked about first" );
        return false;
    }
    Stop( 0 );
    return true;
}

/*-------------------------------------------------------------------------*/

void
CWorkbenchApp::OnQuitApproved( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData )
{GUCEF_TRACE;

    Stop( 0 );
}

/*-------------------------------------------------------------------------*/

void
CWorkbenchApp::Stop( Int32 exitCode )
{GUCEF_TRACE;

    // the program sees it and takes the workbench down outside of the pulses (see Shutdown())
    if ( m_stopRequested )
        return;
    m_stopRequested = true;
    m_exitCode = exitCode;
}

/*-------------------------------------------------------------------------*/

void
CWorkbenchApp::OnPulse( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData )
{GUCEF_TRACE;

    // a stop is the program's to carry out, outside of this notification (see Shutdown())
    if ( m_stopRequested )
        return;
    const UInt64 frequency = MT::PrecisionTimerResolution();
    // a headless run keeps nothing of its session in the settings of the user
    if ( m_headless )
    {
        m_recentDirty = false;
        m_layoutDirty = false;
        m_settingsDirty = false;
    }
    if ( m_recentDirty || m_settingsDirty || ( m_layoutDirty && ( 0 == frequency || ( MT::PrecisionTickCount() - m_layoutChangedTick ) * 1000 / frequency >= LayoutQuietTimeInMs ) ) )
    {
        m_recentDirty = false;
        m_layoutDirty = false;
        KeepRecentLocations();
    }
    if ( m_capturing && GUCEF_NULL != m_capture )
    {
        if ( m_photobooth.IsAsked() )
            TakeCommandLinePhoto();
        else
            CaptureNext();
    }
    else
    if ( GUCEF_NULL != m_shell )
    {
        m_shell->Update( ThumbnailBudgetInMs );
        if ( GUCEF_NULL != m_targetWindows )
            m_targetWindows->Update();
        StepScript();
        StepHeadless();
        if ( GUCEF_NULL != m_agentAccess )
            m_agentAccess->Update();
    }
}

/*-------------------------------------------------------------------------*/

void
CWorkbenchApp::ConfigureStoreConnection( void )
{GUCEF_TRACE;

    CWorkbenchStoreConnection* connection = m_shell->GetStoreConnection();
    if ( GUCEF_NULL == connection )
        return;
    // the settings of the owner (worker.lan:47400 by default), the store the last session ended connected to, then what the command line says for this run
    const bool reconnect = m_storeEndpoint.IsNULLOrEmpty() && m_storePairCode.IsEmpty() && m_preferences.ShouldReconnectAtStart();
    CWorkbenchStoreConnection::SSettings settings = connection->GetSettings();
    settings.endpoint = m_storeEndpoint.IsNULLOrEmpty() ? m_preferences.remoteEndpoint : m_storeEndpoint;
    settings.pairingPort = m_preferences.remotePairingPort;
    settings.lanDiscovery = m_preferences.remoteLanDiscovery;
    connection->SetSettings( settings );

    if ( m_storePairOnly && m_storePairCode.IsEmpty() )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, AppName << ": --store-pair-only needs --store-pair-code" );
        Stop( 2 );
        return;
    }
    // a run that asks for a remote store works on it only (the headless host)
    m_remoteStoreAsked = !m_storePairCode.IsEmpty() || reconnect || !m_storeEndpoint.IsNULLOrEmpty() || m_preferences.remoteConnectAtStart;
    if ( !m_storePairCode.IsEmpty() )
    {
        // a pairing only run does not connect afterwards: its outcome is that this computer is paired
        m_storeScriptStarted = connection->Pair( m_storePairCode, !m_storePairOnly );
        m_storePairCode.Clear();
        if ( !m_storeScriptStarted )
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, AppName << ": The pairing did not start: " << connection->GetErrorText() );
    }
    else
    if ( reconnect )
    {
        // a pool task: the window shows at once, on the store of this computer until the remote store is there
        m_storeScriptStarted = m_shell->ReconnectLastSession();
    }
    else
    if ( !m_storeEndpoint.IsNULLOrEmpty() || m_preferences.remoteConnectAtStart )
    {
        if ( connection->IsPaired() )
            m_storeScriptStarted = connection->Connect();
        else
            GUCEF_WARNING_LOG( CORE::LOGLEVEL_IMPORTANT, AppName << ": This computer is not paired with a store service, so it does not connect: use --store-pair-code or Settings, Remote store" );
    }
    // there is nobody to choose among the stores a run without a window would find
    if ( !m_storeScriptStarted && m_preferences.remoteLanDiscovery && !m_headless )
        connection->Discover();
}

/*-------------------------------------------------------------------------*/

bool
CWorkbenchApp::StepStoreConnection( void )
{GUCEF_TRACE;

    // the script of the command line goes on once the connection to the remote store was made or has failed
    if ( !m_storeScriptStarted || m_storeScriptDone )
        return true;
    CWorkbenchStoreConnection* connection = m_shell->GetStoreConnection();
    if ( GUCEF_NULL == connection )
    {
        m_storeScriptDone = true;
        return true;
    }
    const CWorkbenchStoreConnection::TState state = connection->GetState();
    if ( CWorkbenchStoreConnection::STATE_CONNECTED == state )
    {
        // a few frames for the sources tab to take the store and ask it
        if ( ++m_storeScriptFrames < 30 )
            return false;
        m_storeScriptDone = true;
        return true;
    }
    if ( CWorkbenchStoreConnection::STATE_DISCONNECTED == state || ++m_storeScriptFrames > ScriptWaitPulses )
    {
        if ( !connection->GetErrorText().IsNULLOrEmpty() )
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, AppName << ": The remote store is not connected: " << connection->GetErrorText() );
        m_storeScriptDone = true;
        return true;
    }
    return false;
}

/*-------------------------------------------------------------------------*/

void
CWorkbenchApp::FinishPairOnly( void )
{GUCEF_TRACE;

    // the outcome of --store-pair-only, in the log and as the exit code (0: paired, 8: not paired)
    CWorkbenchStoreConnection* connection = m_shell->GetStoreConnection();
    if ( GUCEF_NULL != connection && connection->IsPaired() )
    {
        GUCEF_LOG( CORE::LOGLEVEL_IMPORTANT, AppName << ": PAIRING OK: this computer is paired with the store service (" << connection->GetStateText() << ")" );
        Stop( 0 );
        return;
    }
    GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, AppName << ": PAIRING FAILED: " <<
        ( GUCEF_NULL == connection || connection->GetErrorText().IsNULLOrEmpty() ? CORE::CString( "no reason was given" ) : connection->GetErrorText() ) );
    Stop( 8 );
}

/*-------------------------------------------------------------------------*/

void
CWorkbenchApp::StepScript( void )
{GUCEF_TRACE;

    if ( m_storePairOnly )
    {
        // not tied to frames: the window may draw slowly. The pairing has its own time limit, this one only catches a task that never ends
        CWorkbenchStoreConnection* pairing = m_shell->GetStoreConnection();
        if ( GUCEF_NULL != pairing && m_storeScriptStarted && CWorkbenchStoreConnection::STATE_PAIRING == pairing->GetState() )
        {
            const UInt64 resolution = MT::PrecisionTimerResolution();
            if ( 0 == m_pairOnlyStartTick )
                m_pairOnlyStartTick = MT::PrecisionTickCount();
            if ( 0 == resolution || ( MT::PrecisionTickCount() - m_pairOnlyStartTick ) / resolution < PairOnlyTimeoutInSeconds )
                return;
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, AppName << ": The pairing did not end within " << PairOnlyTimeoutInSeconds << " seconds" );
        }
        FinishPairOnly();
        return;
    }
    // the steps of --ingest, --search and --screenshot: ingest, search, let the forms settle, write the window
    if ( !StepStoreConnection() )
        return;
    CAssetSourcesPane* sources = m_shell->GetSources();
    if ( GUCEF_NULL == sources || ( m_ingestPaths.empty() && m_searchText.IsNULLOrEmpty() && m_screenshotFile.IsNULLOrEmpty() && m_commandLines.empty() ) )
        return;
    switch ( m_scriptStage )
    {
        case 0:
        {
            // the sources are shown in Import and Conversion
            if ( ( !m_ingestPaths.empty() || !m_searchText.IsNULLOrEmpty() ) && GUCEF_NULL != m_shell->GetFrame() )
                m_shell->GetFrame()->GetWorkspaces().SwitchTo( CImportWorkspace::WorkspaceId );
            for ( size_t i=0; i<m_ingestPaths.size(); ++i )
                if ( !sources->AddDiskPack( m_ingestPaths[ i ] ) )
                    GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, AppName << ": " << m_ingestPaths[ i ] << " cannot be added to the primary store" );
            m_scriptStage = 1;
            break;
        }
        case 1:
        {
            // the ingests have ended when the transfer queue holds an ended ingest for each of them
            GUI::CITransferQueueModel::TEntryVector entries;
            sources->GetTransferModel()->GetEntries( entries );
            UInt32 ended = 0;
            for ( size_t i=0; i<entries.size(); ++i )
                if ( entries[ i ].id.HasSubstr( CAssetStoreTransferModel::IngestIdPrefix ) == 0 && entries[ i ].IsEnded() )
                    ++ended;
            if ( ended >= sources->GetStartedIngestCount() || ++m_scriptFrames > ScriptWaitPulses )
            {
                m_scriptFrames = 0;
                sources->GetSearchForm()->SetText( m_searchText );
                sources->GetSearchForm()->Search();
                m_scriptStage = 2;
            }
            break;
        }
        case 2:
        {
            if ( !sources->GetSearchForm()->IsSearching() || ++m_scriptFrames > ScriptWaitPulses )
            {
                m_scriptStage = 3;
                m_scriptFrames = 0;
            }
            break;
        }
        case 3:
        {
            if ( !m_resultActionsDone )
            {
                // the actions on the results of the search: thumbnails, open, download
                m_resultActionsDone = true;
                GUI::CAssetSearchForm* form = sources->GetSearchForm();
                if ( m_resultThumbnails )
                    form->SetThumbnailView( true );
                CORE::CString key;
                for ( UInt32 i=0; i<form->GetShownRowCount() && key.IsNULLOrEmpty(); ++i )
                    if ( 0 != form->GetShownRow( i ).key.HasSubstr( "pack:" ) )
                        key = form->GetShownRow( i ).key;
                if ( !key.IsNULLOrEmpty() && ( m_openResult || !m_downloadFolder.IsNULLOrEmpty() ) )
                {
                    form->SelectResult( key );
                    if ( m_openResult )
                        sources->OpenResult( key );
                    CORE::CString message;
                    if ( !m_downloadFolder.IsNULLOrEmpty() && !sources->DownloadSelected( m_downloadFolder, message ) )
                        GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, AppName << ": The download cannot start: " << message );
                }
            }
            // what is opening (a pack with its presentation, the files of a remote result) is waited for, as long as the other steps wait
            if ( ( m_shell->IsOpening() || sources->IsRemoteOpenBusy() || ( GUCEF_NULL != sources->GetFetchJobs() && sources->GetFetchJobs()->GetActiveCount() > 0 ) ) && ++m_openWaitPulses < OpenWaitPulses )
            {
                m_scriptFrames = 0;
                break;
            }
            // the commands of the command line, on what is shown, then the frames for the forms to show what they did
            if ( !m_commandsDone )
            {
                // one after the other: a command that starts work (reading a rig, a conversion, an open) is waited for before the next one runs
                CWorkbenchConsoleCommands* commands = GUCEF_NULL != m_layer ? m_layer->GetCommands() : GUCEF_NULL;
                while ( m_commandIndex < (UInt32) m_commandLines.size() )
                {
                    if ( m_shell->IsBusy() && ++m_commandWaitPulses < OpenWaitPulses )
                        break;
                    // "wait <seconds>": work that the shell does not count as busy (a job of a service, a pack that opens on a server) gets that long
                    if ( 0 != m_commandPauseUntilTick )
                    {
                        if ( MT::PrecisionTickCount() < m_commandPauseUntilTick )
                            break;
                        m_commandPauseUntilTick = 0;
                    }
                    m_commandWaitPulses = 0;
                    const CORE::CString& line = m_commandLines[ m_commandIndex++ ];
                    if ( 0 == line.HasSubstr( "wait ", true ) )
                    {
                        const UInt32 seconds = CORE::StringToUInt32( line.CutChars( 5, true ).Trim( true ).Trim( false ), 0 );
                        m_commandPauseUntilTick = MT::PrecisionTickCount() + (UInt64) seconds * MT::PrecisionTimerResolution();
                        GUCEF_LOG( CORE::LOGLEVEL_NORMAL, AppName << ": The script waits " << seconds << " s" );
                        continue;
                    }
                    // what the console answers goes to the log too: a script has no one who reads the console
                    GUI::CTextbox* output = GUCEF_NULL != m_layer && GUCEF_NULL != m_layer->GetConsole() ? m_layer->GetConsole()->GetWidgetAs< GUI::CTextbox >( "Output" ) : GUCEF_NULL;
                    const size_t linesBefore = GUCEF_NULL != output ? output->GetText().size() : 0;
                    if ( GUCEF_NULL == commands || !commands->Run( line ) )
                    {
                        GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, AppName << ": The command \"" << line << "\" is not a command of the console" );
                    }
                    else
                    {
                        GUCEF_LOG( CORE::LOGLEVEL_NORMAL, AppName << ": Ran the command \"" << line << "\"" );
                    }
                    if ( GUCEF_NULL != output )
                    {
                        const GUI::CTextbox::TStringVector lines = output->GetText();
                        for ( size_t l=linesBefore; l<lines.size(); ++l )
                            GUCEF_LOG( CORE::LOGLEVEL_NORMAL, AppName << ": Console: " << lines[ l ] );
                    }
                }
                if ( m_commandIndex < (UInt32) m_commandLines.size() || ( 0 != m_commandPauseUntilTick && MT::PrecisionTickCount() < m_commandPauseUntilTick ) || ( m_shell->IsBusy() && ++m_commandWaitPulses < OpenWaitPulses ) )
                {
                    m_scriptFrames = 0;
                    break;
                }
                m_commandsDone = true;
                m_scriptFrames = 0;
            }
            // a few frames for the forms to lay out and draw what arrived
            if ( ++m_scriptFrames < 20 )
                break;
            // an effect plays on: the picture is taken this long after it is shown
            if ( m_screenshotDelayInMs > 0 )
            {
                if ( 0 == m_screenshotDelayStart )
                    m_screenshotDelayStart = MT::PrecisionTickCount();
                if ( ( MT::PrecisionTickCount() - m_screenshotDelayStart ) * 1000 / MT::PrecisionTimerResolution() < m_screenshotDelayInMs )
                    break;
            }
            if ( !m_screenshotFile.IsNULLOrEmpty() && !m_window.IsNULL() && GUCEF_NULL != m_backend )
            {
                IMAGE::TPixelMapPtr pixels;
                if ( m_backend->CaptureWindowFrame( m_window, pixels ) && !pixels.IsNULL() && CAssetCapture::WritePng( pixels, CORE::RelativePath( m_screenshotFile ) ) )
                {
                    GUCEF_LOG( CORE::LOGLEVEL_IMPORTANT, AppName << ": Wrote the window to " << m_screenshotFile << " (" << pixels->GetWidthInPixels() << "x" << pixels->GetHeightInPixels() << ")" );
                }
                else
                {
                    GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, AppName << ": The window cannot be written to " << m_screenshotFile );
                    Stop( 6 );
                    return;
                }
            }
            if ( !m_screenshotFile.IsNULLOrEmpty() )
                Stop( 0 );
            m_scriptStage = 4;
            break;
        }
        default:
        {
            break;
        }
    }
}

/*-------------------------------------------------------------------------*/

void
CWorkbenchApp::Shutdown( void )
{GUCEF_TRACE;

    // the order of an Ogre application: the input, the workbench and its GUI, the render paths, then the window; the Root goes
    // when the Ogre support library unloads. The MCP host of a headless run goes first: its calls work on the workbench
    if ( GUCEF_NULL != m_headlessHost )
    {
        m_headlessHost->Stop();
        GUCEF_DELETE m_headlessHost;
        m_headlessHost = GUCEF_NULL;
    }
    if ( GUCEF_NULL != m_agentAccess )
    {
        if ( GUCEF_NULL != m_layer && GUCEF_NULL != m_layer->GetGeneralPage() )
            m_layer->GetGeneralPage()->SetAgentAccess( GUCEF_NULL );
        m_agentAccess->Shutdown();
        GUCEF_DELETE m_agentAccess;
        m_agentAccess = GUCEF_NULL;
    }
    m_windowInput.Detach();
    if ( GUCEF_NULL != m_targetWindows )
    {
        // the windows of the other lines go before the shell, whose camera they follow
        if ( GUCEF_NULL != m_shell )
            m_shell->SetTargetWindows( GUCEF_NULL );
        GUCEF_DELETE m_targetWindows;
        m_targetWindows = GUCEF_NULL;
    }
    if ( GUCEF_NULL != m_shell )
    {
        // the photobooth gives the view back first, which tells that its settings are to be kept
        if ( GUCEF_NULL != m_shell->GetPhotobooth() )
            m_shell->GetPhotobooth()->SetOn( false );
        // a change of the layout that is not kept yet is kept now, while the window is still there to read it from
        if ( m_layoutDirty || m_settingsDirty )
        {
            m_layoutDirty = false;
            KeepRecentLocations();
        }
        GUCEF_DELETE m_layer;
        m_layer = GUCEF_NULL;
        m_shell->Shutdown();
        GUCEF_DELETE m_shell;
        m_shell = GUCEF_NULL;
    }
    m_gui.Unlink();
    if ( GUCEF_NULL != m_capture )
    {
        m_capture->Shutdown();
        GUCEF_DELETE m_capture;
        m_capture = GUCEF_NULL;
    }
    if ( !m_window.IsNULL() )
    {
        UnsubscribeFrom( *m_window );
        if ( GUCEF_NULL != m_backend )
        {
            GUI::TWindowManagerBackendPtr backend = GUI::CGuiGlobal::Instance()->GetWindowManager().GetBackend( m_backend->GetWindowBackendName() );
            if ( !backend.IsNULL() )
                backend->DestroyWindowContext( m_window );
        }
        m_window.Unlink();
    }
    m_backend = GUCEF_NULL;
    m_mounter.UnmountAll();
    // the saved passwords are locked again when the workbench ends
    m_credentials.Shutdown();
    // the run is through its own teardown: the watch of its deadline ends with it
    if ( 0 != m_captureDeadlineMs )
        CCaptureDeadlineTaskConsumer::Stop();
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETWORKBENCH */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
