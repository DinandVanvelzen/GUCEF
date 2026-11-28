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

#ifndef GUCEF_CORE_H
#include "gucefCORE.h"
#define GUCEF_CORE_H
#endif /* GUCEF_CORE_H ? */

#ifndef GUCEF_VFS_H
#include "gucefVFS.h"
#define GUCEF_VFS_H
#endif /* GUCEF_VFS_H ? */

#ifndef GUCEF_IMAGE_CIMAGEGLOBAL_H
#include "gucefIMAGE_CImageGlobal.h"
#define GUCEF_IMAGE_CIMAGEGLOBAL_H
#endif /* GUCEF_IMAGE_CIMAGEGLOBAL_H ? */

#ifndef GUCEF_INPUT_CINPUTGLOBAL_H
#include "gucefINPUT_CInputGlobal.h"
#define GUCEF_INPUT_CINPUTGLOBAL_H
#endif /* GUCEF_INPUT_CINPUTGLOBAL_H ? */

#ifndef GUCEF_GUI_CGUIGLOBAL_H
#include "gucefGUI_CGuiGlobal.h"
#define GUCEF_GUI_CGUIGLOBAL_H
#endif /* GUCEF_GUI_CGUIGLOBAL_H ? */

#ifndef GUCEF_COMCORE_CCOMCOREGLOBAL_H
#include "gucefCOMCORE_CComCoreGlobal.h"
#define GUCEF_COMCORE_CCOMCOREGLOBAL_H
#endif /* GUCEF_COMCORE_CCOMCOREGLOBAL_H ? */

#ifndef GUCEF_WEB_CWEBGLOBAL_H
#include "gucefWEB_CWebGlobal.h"
#define GUCEF_WEB_CWEBGLOBAL_H
#endif /* GUCEF_WEB_CWEBGLOBAL_H ? */

#ifndef GUCEF_AUTH_CAUTHGLOBAL_H
#include "gucefAUTH_CAuthGlobal.h"
#define GUCEF_AUTH_CAUTHGLOBAL_H
#endif /* GUCEF_AUTH_CAUTHGLOBAL_H ? */

#ifndef GUCEF_PRODMAN_CPRODMANGLOBAL_H
#include "gucefPRODMAN_CProdManGlobal.h"
#define GUCEF_PRODMAN_CPRODMANGLOBAL_H
#endif /* GUCEF_PRODMAN_CPRODMANGLOBAL_H ? */

#ifndef GUCEF_PRODMANGUI_CPRODMANGUIGLOBAL_H
#include "gucefPRODMANGUI_CPRODMANGuiGlobal.h"
#define GUCEF_PRODMANGUI_CPRODMANGUIGLOBAL_H
#endif /* GUCEF_PRODMANGUI_CPRODMANGUIGLOBAL_H ? */

#ifndef GUCEF_CORE_PROCESSARGUMENTS_H
#include "gucefCORE_ProcessArguments.h"
#define GUCEF_CORE_PROCESSARGUMENTS_H
#endif /* GUCEF_CORE_PROCESSARGUMENTS_H ? */

#ifndef GUCEF_OSMAIN_H
#include "gucef_osmain.h"
#define GUCEF_OSMAIN_H
#endif /* GUCEF_OSMAIN_H ? */

#include "Launcher_CLauncherApp.h"
#include "Launcher_CLauncherCommandLine.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

/** A file beside the executable: the defaults of the settings and the plugin list live there */
GUCEF::CORE::CString
BesideExecutable( const GUCEF::CORE::CString& fileName )
{GUCEF_TRACE;

    return GUCEF::CORE::RelativePath( GUCEF::CORE::CombinePath( "$MODULEDIR$", fileName ) );
}

/*-------------------------------------------------------------------------*/

/** SIGINT and SIGTERM (and the console control events): noted async-signal-safely, the launcher ends at its next pulse */
void
NoteStopSignal( int signal )
{
    GUCEF::CORE::CGUCEFApplication::RequestStopFromSignal( signal );
}

}; /* anonymous namespace */

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

GUCEF_OSMAIN_BEGIN
{GUCEF_TRACE;

    using namespace GUCEF;
    typedef LAUNCHER::CLauncherApp TApp;

    GUCEF_OSMAIN_SIGNAL_HANDLER( NoteStopSignal );

    // the systems whose plugins the bootstrap file loads
    CORE::CCoreGlobal::Instance();
    VFS::CVfsGlobal::Instance();
    IMAGE::CImageGlobal::Instance();
    INPUT::CInputGlobal::Instance();
    GUI::CGuiGlobal::Instance();
    COMCORE::CComCoreGlobal::Instance();
    WEB::CWebGlobal::Instance();
    AUTH::CAuthGlobal::Instance();
    PRODMAN::CProdManGlobal::Instance();
    PRODMANGUI::CPRODMANGuiGlobal::Instance();

    CORE::CLogManager& logManager = CORE::CCoreGlobal::Instance()->GetLogManager();
    CORE::CString::StringVector arguments;
    CORE::GetProcessArguments( argc, argv, arguments );
    LAUNCHER::CLauncherCommandLine commandLine;
    CORE::CString usageError;
    const bool parsed = commandLine.Parse( arguments, usageError );

    // the console: the usage and what a capture or a helper says, and the log when --console asks
    CORE::CPlatformNativeConsoleLogger console;
    if ( ( !parsed || commandLine.GetHelp() || commandLine.IsShot() || commandLine.GetConsole() ) && GUCEF_NULL != console.GetLogger() )
    {
        console.GetLogger()->SetFormatAsConsoleUI( !commandLine.GetConsole() );
        logManager.AddLogger( console.GetLogger() );
    }
    if ( !parsed || commandLine.GetHelp() )
    {
        if ( !parsed )
            GUCEF_CONSOLE_LOG( CORE::LOGLEVEL_IMPORTANT, TApp::AppName << ": " << usageError );
        CORE::CString::StringVector usage;
        LAUNCHER::CLauncherCommandLine::GetUsageLines( usage );
        for ( size_t i=0; i<usage.size(); ++i )
            GUCEF_CONSOLE_LOG( CORE::LOGLEVEL_IMPORTANT, usage[ i ] );
        logManager.FlushLogs();
        logManager.RemoveLogger( console.GetLogger() );
        return parsed ? TApp::EXIT_DONE : TApp::EXIT_USAGE;
    }

    // the plugins: the list beside the executable (or the one given)
    #ifdef GUCEF_DEBUG_MODE
    const CORE::CString bootstrapName = CORE::CString( TApp::AppName ) + "_bootstrap_d.ini";
    #else
    const CORE::CString bootstrapName = CORE::CString( TApp::AppName ) + "_bootstrap.ini";
    #endif
    const CORE::CString bootstrapPath = commandLine.GetBootstrapConfigPath().IsNULLOrEmpty() ? BesideExecutable( bootstrapName ) : CORE::RelativePath( commandLine.GetBootstrapConfigPath() );
    CORE::CConfigStore& configStore = CORE::CCoreGlobal::Instance()->GetConfigStore();
    if ( CORE::FileExists( bootstrapPath ) )
        configStore.SetBootstrapConfigFile( bootstrapPath );
    else
        GUCEF_WARNING_LOG( CORE::LOGLEVEL_IMPORTANT, TApp::AppName << ": The plugin list \"" << bootstrapPath << "\" is not there: no plugins are loaded" );

    // the settings: the defaults beside the executable with the file of the user over them (a given --config file replaces the file of the user).
    // The configuration store makes the file of the user from the defaults on the first start, and loading it is what lets the VFS start; a
    // capture and the helper of the self update do not make that file: they load the defaults themselves
    const CORE::CString defaultsPath = BesideExecutable( CORE::CString( TApp::AppName ) + "_DefaultConfig.json" );
    const bool givenConfig = !commandLine.GetConfigPath().IsNULLOrEmpty();
    const CORE::CString userPath = givenConfig ? CORE::RelativePath( commandLine.GetConfigPath() ) : CORE::RelativePath( "$APPCONFIGDIR$/" + CORE::CString( TApp::AppName ) + "/" + TApp::AppName + ".json" );
    const bool firstStart = !givenConfig && !commandLine.IsShot() && !commandLine.IsApplySelfUpdate() && !CORE::FileExists( userPath );

    // the launcher is made before the settings load: the trigger that starts it has to see the VFS become ready
    TApp* app = GUCEF_NEW TApp( commandLine );
    app->RegisterEventHandlers();
    if ( givenConfig )
        configStore.SetConfigFile( userPath );
    else
    if ( commandLine.IsShot() || commandLine.IsApplySelfUpdate() )
        configStore.SetConfigFile( defaultsPath );
    configStore.LoadConfig();

    CORE::CString reason;
    if ( !app->LoadSettings( defaultsPath, userPath, reason ) )
    {
        GUCEF_CONSOLE_LOG( CORE::LOGLEVEL_CRITICAL, TApp::AppName << ": the settings cannot be used: " << reason );
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_CRITICAL, TApp::AppName << ": the settings cannot be used: " << reason );
        GUCEF_DELETE app;
        return TApp::EXIT_FAILED;
    }

    // the log file of this run
    CORE::CString logFile = commandLine.GetLogFile();
    if ( logFile.IsNULLOrEmpty() )
        logFile = CORE::RelativePath( CORE::CombinePath( CORE::ResolveVars( app->GetSettings().GetDataDirectory() ), CORE::CString( TApp::AppName ) + "_Log.txt" ) );
    CORE::CFileAccess* logAccess = GUCEF_NULL;
    CORE::CStdLogger* fileLogger = GUCEF_NULL;
    if ( !commandLine.IsShot() && CORE::CreateDirs( CORE::StripFilename( logFile ) ) )
    {
        logAccess = GUCEF_NEW CORE::CFileAccess( logFile, "w" );
        fileLogger = GUCEF_NEW CORE::CStdLogger( *logAccess );
        logManager.AddLogger( fileLogger );
    }
    if ( commandLine.GetMinimalLogLevel() >= 0 )
        logManager.SetMinLogLevel( commandLine.GetMinimalLogLevel() );
    logManager.FlushBootstrapLogEntriesToLogs();

    app->SetFiles( userPath, bootstrapPath, logFile, !givenConfig );
    app->SetFirstStart( firstStart );

    // the application starts the work with its first cycle; the loop pulses it until the launcher has had enough: the windows cannot go inside a pulse
    CORE::CCoreGlobal::Instance()->GetApplication().main( argc, argv, false );
    CORE::PulseGeneratorPtr pulseGenerator = CORE::CCoreGlobal::Instance()->GetPulseGenerator();
    while ( !app->IsFinished() && !CORE::CGUCEFApplication::IsStopRequestedFromSignal() )
    {
        pulseGenerator->ForceDirectPulse();
        app->Pump();
        MT::PrecisionDelay( 4 );
    }
    const int exitCode = app->GetExitCode();
    app->Shutdown();
    GUCEF_DELETE app;
    CORE::CCoreGlobal::Instance()->GetApplication().Stop();

    if ( GUCEF_NULL != fileLogger )
    {
        logManager.RemoveLogger( fileLogger );
        GUCEF_DELETE fileLogger;
        GUCEF_DELETE logAccess;
    }
    logManager.RemoveLogger( console.GetLogger() );
    return exitCode;
}
GUCEF_OSMAIN_END

/*-------------------------------------------------------------------------*/
