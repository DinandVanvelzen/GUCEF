/*
 *  GUPPatchingService: headless updater of the products of a machine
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

#ifndef GUCEF_CORE_CCOREGLOBAL_H
#include "gucefCORE_CCoreGlobal.h"
#define GUCEF_CORE_CCOREGLOBAL_H
#endif /* GUCEF_CORE_CCOREGLOBAL_H ? */

#ifndef GUCEF_CORE_CGUCEFAPPLICATION_H
#include "CGUCEFApplication.h"
#define GUCEF_CORE_CGUCEFAPPLICATION_H
#endif /* GUCEF_CORE_CGUCEFAPPLICATION_H ? */

#ifndef GUCEF_CORE_CLOGMANAGER_H
#include "CLogManager.h"
#define GUCEF_CORE_CLOGMANAGER_H
#endif /* GUCEF_CORE_CLOGMANAGER_H ? */

#ifndef GUCEF_CORE_CONFIGSTORE_H
#include "CConfigStore.h"
#define GUCEF_CORE_CONFIGSTORE_H
#endif /* GUCEF_CORE_CONFIGSTORE_H ? */

#ifndef GUCEF_CORE_CPLUGINCONTROL_H
#include "CPluginControl.h"
#define GUCEF_CORE_CPLUGINCONTROL_H
#endif /* GUCEF_CORE_CPLUGINCONTROL_H ? */

#ifndef GUCEF_CORE_CFILEACCESS_H
#include "CFileAccess.h"
#define GUCEF_CORE_CFILEACCESS_H
#endif /* GUCEF_CORE_CFILEACCESS_H ? */

#ifndef GUCEF_CORE_CROLLINGFILEACCESS_H
#include "gucefCORE_CRollingFileAccess.h"
#define GUCEF_CORE_CROLLINGFILEACCESS_H
#endif /* GUCEF_CORE_CROLLINGFILEACCESS_H ? */

#ifndef GUCEF_CORE_CSTDLOGGER_H
#include "CStdLogger.h"
#define GUCEF_CORE_CSTDLOGGER_H
#endif /* GUCEF_CORE_CSTDLOGGER_H ? */

#ifndef GUCEF_CORE_CPLATFORMNATIVECONSOLELOGGER_H
#include "gucefCORE_CPlatformNativeConsoleLogger.h"
#define GUCEF_CORE_CPLATFORMNATIVECONSOLELOGGER_H
#endif /* GUCEF_CORE_CPLATFORMNATIVECONSOLELOGGER_H ? */

#ifndef GUCEF_CORE_CSERVICESTOPSIGNALS_H
#include "gucefCORE_CServiceStopSignals.h"
#define GUCEF_CORE_CSERVICESTOPSIGNALS_H
#endif /* GUCEF_CORE_CSERVICESTOPSIGNALS_H ? */

#ifndef GUCEF_CORE_PROCESSARGUMENTS_H
#include "gucefCORE_ProcessArguments.h"
#define GUCEF_CORE_PROCESSARGUMENTS_H
#endif /* GUCEF_CORE_PROCESSARGUMENTS_H ? */

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#ifndef GUCEF_CORE_DVCPPFILEUTILS_H
#include "dvcppfileutils.h"
#define GUCEF_CORE_DVCPPFILEUTILS_H
#endif /* GUCEF_CORE_DVCPPFILEUTILS_H ? */

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_VFS_CVFSGLOBAL_H
#include "gucefVFS_CVfsGlobal.h"
#define GUCEF_VFS_CVFSGLOBAL_H
#endif /* GUCEF_VFS_CVFSGLOBAL_H ? */

#ifndef GUCEF_WEB_CWEBGLOBAL_H
#include "gucefWEB_CWebGlobal.h"
#define GUCEF_WEB_CWEBGLOBAL_H
#endif /* GUCEF_WEB_CWEBGLOBAL_H ? */

#ifndef GUCEF_PRODMAN_CPRODMANGLOBAL_H
#include "gucefPRODMAN_CProdManGlobal.h"
#define GUCEF_PRODMAN_CPRODMANGLOBAL_H
#endif /* GUCEF_PRODMAN_CPRODMANGLOBAL_H ? */

#ifndef GUCEF_VFSPLUGIN_PATCHER_CPATCHERVIEWGLOBAL_H
#include "vfspluginPATCHER_CPatcherViewGlobal.h"
#define GUCEF_VFSPLUGIN_PATCHER_CPATCHERVIEWGLOBAL_H
#endif /* GUCEF_VFSPLUGIN_PATCHER_CPATCHERVIEWGLOBAL_H ? */

#ifndef GUCEF_OSMAIN_H
#include "gucef_osmain.h"
#define GUCEF_OSMAIN_H
#endif /* GUCEF_OSMAIN_H ? */

#include "GUPPatchingService_CCommandLine.h"
#include "GUPPatchingService_CPatchingServiceApp.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

/** SIGTERM and SIGINT (and the console control events): noted async-signal-safely, the service stops at its next tick */
void
NoteStopSignal( int signal )
{
    ::GUCEF::CORE::CServiceStopSignals::NoteSignal( signal );
}

/*-------------------------------------------------------------------------*/

/** A file beside the executable: the default place of the settings, also for a Windows service that gets no arguments */
GUCEF::CORE::CString
BesideExecutable( const GUCEF::CORE::CString& fileName )
{GUCEF_TRACE;

    return GUCEF::CORE::RelativePath( GUCEF::CORE::CombinePath( "$MODULEDIR$", fileName ) );
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

GUCEF_OSSERVICEMAIN_BEGIN( "GUPPatchingService" )
{GUCEF_TRACE;

    using namespace GUCEF;
    typedef GUPPATCHINGSERVICE::CPatchingServiceApp TApp;
    typedef GUPPATCHINGSERVICE::CCommandLine TCommandLine;

    GUCEF_OSMAIN_SIGNAL_HANDLER( NoteStopSignal );

    // the systems whose plugins the bootstrap file loads; the web module gives the http and https URIs of repositories
    CORE::CCoreGlobal::Instance();
    VFS::CVfsGlobal::Instance();
    WEB::CWebGlobal::Instance();
    PRODMAN::CProdManGlobal::Instance();

    CORE::CLogManager& logManager = CORE::CCoreGlobal::Instance()->GetLogManager();

    CORE::CString::StringVector arguments;
    CORE::GetProcessArguments( argc, argv, arguments );
    TCommandLine commandLine;
    CORE::CString usageError;
    const bool parsed = commandLine.Parse( arguments, usageError );
    const bool isVerb = parsed && TCommandLine::VERB_NONE != commandLine.verb;

    // a verb answers on the console: only its answers, unless --verbose asks for the log too
    CORE::CPlatformNativeConsoleLogger console;
    const bool answersOnly = ( isVerb || !parsed || commandLine.help ) && !commandLine.verbose;
    if ( ( GUCEF_APP_TYPE_CONSOLE == GUCEF_APP_TYPE || !parsed || commandLine.help || isVerb ) && GUCEF_NULL != console.GetLogger() )
    {
        console.GetLogger()->SetFormatAsConsoleUI( answersOnly );
        logManager.AddLogger( console.GetLogger() );
    }

    Int32 exitCode = TApp::ExitOk;
    if ( !parsed || commandLine.help )
    {
        if ( !parsed )
            GUCEF_CONSOLE_LOG( CORE::LOGLEVEL_IMPORTANT, TApp::AppName << ": " << usageError );
        CORE::CString::StringVector usage;
        TCommandLine::GetUsage( usage );
        for ( size_t i=0; i<usage.size(); ++i )
            GUCEF_CONSOLE_LOG( CORE::LOGLEVEL_IMPORTANT, usage[ i ] );
        logManager.FlushLogs();
        logManager.RemoveLogger( console.GetLogger() );
        return parsed ? TApp::ExitOk : TApp::ExitUsage;
    }
    if ( TCommandLine::VERB_LAUNCH == commandLine.verb )
    {
        GUCEF_CONSOLE_LOG( CORE::LOGLEVEL_IMPORTANT, "launch " << commandLine.target << ": not available: the target settings have no launch plan in this version" );
        logManager.FlushLogs();
        logManager.RemoveLogger( console.GetLogger() );
        return TApp::ExitUsage;
    }

    // the files: given ones, else the defaults beside the executable
    #ifdef GUCEF_DEBUG_MODE
    const CORE::CString bootstrapName = CORE::CString( TApp::AppName ) + "_bootstrap_d.ini";
    #else
    const CORE::CString bootstrapName = CORE::CString( TApp::AppName ) + "_bootstrap.ini";
    #endif
    const CORE::CString bootstrapPath = commandLine.bootstrapConfigPath.IsNULLOrEmpty() ? BesideExecutable( bootstrapName ) : CORE::RelativePath( commandLine.bootstrapConfigPath );
    const CORE::CString configPath = commandLine.configPath.IsNULLOrEmpty() ? BesideExecutable( CORE::CString( TApp::AppName ) + ".json" ) : CORE::RelativePath( commandLine.configPath );

    CORE::CFileAccess* logAccess = GUCEF_NULL;
    CORE::CRollingFileAccess* rollingLogAccess = GUCEF_NULL;
    CORE::CStdLogger* fileLogger = GUCEF_NULL;
    TApp* app = GUCEF_NULL;
    try
    {
        if ( !CORE::FileExists( configPath ) )
        {
            GUCEF_CONSOLE_LOG( CORE::LOGLEVEL_IMPORTANT, TApp::AppName << ": the settings file \"" << configPath << "\" is not there" );
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_CRITICAL, TApp::AppName << ": the settings file \"" << configPath << "\" is not there" );
            exitCode = TApp::ExitFailure;
        }
        else
        {
            // made before the settings are loaded: it is one of the global configurables, and its start waits for the VFS
            app = GUCEF_NEW TApp( commandLine, configPath );

            CORE::CConfigStore& configStore = CORE::CCoreGlobal::Instance()->GetConfigStore();
            if ( CORE::FileExists( bootstrapPath ) )
                configStore.SetBootstrapConfigFile( bootstrapPath );
            else
                GUCEF_WARNING_LOG( CORE::LOGLEVEL_IMPORTANT, TApp::AppName << ": the bootstrap file \"" << bootstrapPath << "\" is not there: no plugins are loaded" );
            configStore.SetConfigFile( configPath );
            const bool loaded = configStore.LoadConfig();

            // the release views of the repositories: the tool links the plugin, its archive type is there either way
            VFSPLUGIN::PATCHERVIEW::CPatcherViewGlobal::Instance();

            // a load that failed anywhere leaves the VFS uninitialised, so the work would never start: it is a failure as a whole
            CORE::CString error;
            const bool configured = app->IsConfigured( error );
            if ( !configured || !loaded )
            {
                if ( !loaded )
                    error = "the bootstrap file \"" + bootstrapPath + "\" or the settings file \"" + configPath + "\" could not be loaded whole" +
                            ( configured ? CORE::CString( " (the log has the reason)" ) : " (" + error + ")" );
                GUCEF_CONSOLE_LOG( CORE::LOGLEVEL_IMPORTANT, TApp::AppName << ": " << error );
                GUCEF_ERROR_LOG( CORE::LOGLEVEL_CRITICAL, TApp::AppName << ": " << error );
                exitCode = TApp::ExitFailure;
            }
            else
            {
                // the log file: the command line, the settings, else one beside the executable (per verb, so a verb does not overwrite the service's)
                const PRODMAN::CUpdateServiceSettings& settings = app->GetSettings();
                CORE::CString logFile = commandLine.logFile;
                if ( logFile.IsNULLOrEmpty() && !isVerb )
                    logFile = settings.logging.logFile;
                if ( logFile.IsNULLOrEmpty() )
                    logFile = BesideExecutable( CORE::CString( TApp::AppName ) + ( isVerb ? CORE::CString( "_" ) + ( commandLine.applySelfUpdate ? "apply-self-update" : TCommandLine::VerbToString( commandLine.verb ) ) : CORE::CString::Empty ) + "_log.txt" );
                logFile = CORE::RelativePath( logFile );
                logManager.SetMinLogLevel( commandLine.minimalLogLevel >= 0 ? commandLine.minimalLogLevel : settings.logging.minimalLogLevel );
                if ( isVerb )
                {
                    logAccess = GUCEF_NEW CORE::CFileAccess( logFile, "w" );
                    fileLogger = GUCEF_NEW CORE::CStdLogger( *logAccess );
                }
                else
                {
                    rollingLogAccess = GUCEF_NEW CORE::CRollingFileAccess( logFile, "w" );
                    rollingLogAccess->SetMaxRolloverFilesBeforeDeletion( settings.logging.maxRolloverFiles );
                    fileLogger = GUCEF_NEW CORE::CStdLogger( *rollingLogAccess );
                }
                logManager.AddLogger( fileLogger );
                logManager.FlushBootstrapLogEntriesToLogs();
                GUCEF_LOG( CORE::LOGLEVEL_NORMAL, TApp::AppName << ": " << TCommandLine::VerbToString( commandLine.verb ) << " with the settings \"" << configPath << "\", log \"" << logFile << "\"" );

                if ( TCommandLine::VERB_VALIDATE == commandLine.verb )
                {
                    exitCode = app->RunValidate();
                }
                else
                {
                    CORE::CGUCEFApplication& application = CORE::CCoreGlobal::Instance()->GetApplication();
                    // the application keeps its arguments in the environment: the pairing code stays out of it
                    application.main( TCommandLine::VERB_PAIR == commandLine.verb ? 1 : argc, argv, true );
                    app->Finish();
                    exitCode = app->GetExitCode();
                }
            }
        }
    }
    catch ( ... )
    {
        GUCEF_CONSOLE_LOG( CORE::LOGLEVEL_CRITICAL, TApp::AppName << ": an exception ended the tool" );
        exitCode = TApp::ExitFailure;
    }

    if ( GUCEF_NULL != app )
    {
        app->Finish();
        GUCEF_DELETE app;
        app = GUCEF_NULL;
    }

    // the plugins go while everything they use is alive; the release view type of the linked plugin with them
    CORE::CCoreGlobal::Instance()->GetPluginControl().UnloadAll();
    VFSPLUGIN::PATCHERVIEW::CPatcherViewGlobal::Deinstance();

    GUCEF_LOG( CORE::LOGLEVEL_NORMAL, TApp::AppName << ": exit code " << exitCode );
    logManager.FlushLogs();
    if ( GUCEF_NULL != fileLogger )
    {
        logManager.RemoveLogger( fileLogger );
        GUCEF_DELETE fileLogger;
        GUCEF_DELETE logAccess;
        GUCEF_DELETE rollingLogAccess;
    }
    logManager.RemoveLogger( console.GetLogger() );
    return exitCode;
}
GUCEF_OSSERVICEMAIN_END

/*-------------------------------------------------------------------------*/
