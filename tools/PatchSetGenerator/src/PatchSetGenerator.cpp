/*
 *  PatchSetGenerator: command line publisher of gucefPATCHER releases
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

#ifndef GUCEF_CORE_CSTDLOGGER_H
#include "CStdLogger.h"
#define GUCEF_CORE_CSTDLOGGER_H
#endif /* GUCEF_CORE_CSTDLOGGER_H ? */

#ifndef GUCEF_CORE_CPLATFORMNATIVECONSOLELOGGER_H
#include "gucefCORE_CPlatformNativeConsoleLogger.h"
#define GUCEF_CORE_CPLATFORMNATIVECONSOLELOGGER_H
#endif /* GUCEF_CORE_CPLATFORMNATIVECONSOLELOGGER_H ? */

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

#ifndef GUCEF_OSMAIN_H
#include "gucef_osmain.h"
#define GUCEF_OSMAIN_H
#endif /* GUCEF_OSMAIN_H ? */

#include "PatchSetGenerator_CPatchSetGeneratorApp.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

/** A config file: the given one, else the default name in the working directory or beside the tool */
GUCEF::CORE::CString
LookForConfigFile( const GUCEF::CORE::CString& given, const GUCEF::CORE::CString& defaultName )
{GUCEF_TRACE;

    if ( !given.IsNULLOrEmpty() )
    {
        const GUCEF::CORE::CString path = GUCEF::CORE::RelativePath( given );
        return GUCEF::CORE::FileExists( path ) ? path : GUCEF::CORE::CString::Empty;
    }
    const char* const folders[] = { "$CURWORKDIR$", "$MODULEDIR$" };
    for ( size_t i=0; i<sizeof( folders ) / sizeof( folders[ 0 ] ); ++i )
    {
        const GUCEF::CORE::CString path = GUCEF::CORE::RelativePath( GUCEF::CORE::CombinePath( folders[ i ], defaultName ) );
        if ( GUCEF::CORE::FileExists( path ) )
            return path;
    }
    return GUCEF::CORE::CString::Empty;
}

}

/*-------------------------------------------------------------------------*/

GUCEF_OSMAIN_BEGIN
{GUCEF_TRACE;

    using namespace GUCEF;
    typedef PATCHSETGENERATOR::CPatchSetGeneratorApp TApp;

    // the systems whose plugins the bootstrap config loads
    CORE::CCoreGlobal::Instance();
    VFS::CVfsGlobal::Instance();

    // the console, as the GUCEF_CONSOLE_LOGGER environment variable allows
    CORE::CLogManager& logManager = CORE::CCoreGlobal::Instance()->GetLogManager();
    CORE::CPlatformNativeConsoleLogger console;
    logManager.AddLogger( console.GetLogger() );

    Int32 exitCode = TApp::ExitUsage;
    try
    {
        CORE::CString::StringVector arguments;
        CORE::GetProcessArguments( argc, argv, arguments );
        TApp app( arguments );
        if ( !app.ParseCommandLine() )
        {
            TApp::LogUsage();
            logManager.FlushBootstrapLogEntriesToLogs();
            logManager.RemoveLogger( console.GetLogger() );
            return TApp::ExitUsage;
        }

        // the log file of the run
        logManager.SetMinLogLevel( app.GetMinimalLogLevel() );
        CORE::CFileAccess* logAccess = GUCEF_NULL;
        CORE::CStdLogger* logger = GUCEF_NULL;
        if ( !app.GetLogFile().IsNULLOrEmpty() )
        {
            logAccess = GUCEF_NEW CORE::CFileAccess( CORE::RelativePath( app.GetLogFile() ), "w" );
            logger = GUCEF_NEW CORE::CStdLogger( *logAccess );
            logManager.AddLogger( logger );
        }

        // the plugins: from the bootstrap config beside the tool, else straight from the directory of the tool
        #ifdef GUCEF_DEBUG_MODE
        const CORE::CString bootstrapName = CORE::CString( TApp::AppName ) + "_bootstrap_d.ini";
        #else
        const CORE::CString bootstrapName = CORE::CString( TApp::AppName ) + "_bootstrap.ini";
        #endif
        const CORE::CString bootstrapPath = LookForConfigFile( app.GetBootstrapConfigFile(), bootstrapName );
        if ( !app.GetBootstrapConfigFile().IsNULLOrEmpty() && bootstrapPath.IsNULLOrEmpty() )
        {
            GUCEF_CONSOLE_LOG( CORE::LOGLEVEL_IMPORTANT, TApp::AppName << ": the bootstrap config \"" << app.GetBootstrapConfigFile() << "\" is not there" );
            exitCode = TApp::ExitUsage;
        }
        else
        {
            if ( !bootstrapPath.IsNULLOrEmpty() )
            {
                CORE::CConfigStore& configStore = CORE::CCoreGlobal::Instance()->GetConfigStore();
                configStore.SetBootstrapConfigFile( bootstrapPath );
                if ( !configStore.LoadConfig() )
                    GUCEF_WARNING_LOG( CORE::LOGLEVEL_IMPORTANT, TApp::AppName << ": the bootstrap config \"" << bootstrapPath << "\" could not be loaded whole" );
            }
            app.EnsurePlugins();
            logManager.FlushBootstrapLogEntriesToLogs();

            exitCode = app.Run();
            app.Unmount();
        }

        logManager.FlushLogs();
        if ( GUCEF_NULL != logger )
        {
            logManager.RemoveLogger( logger );
            GUCEF_DELETE logger;
            GUCEF_DELETE logAccess;
        }
    }
    catch ( ... )
    {
        GUCEF_CONSOLE_LOG( CORE::LOGLEVEL_CRITICAL, "PatchSetGenerator: an exception ended the tool" );
        exitCode = TApp::ExitFailure;
    }

    logManager.RemoveLogger( console.GetLogger() );
    return exitCode;
}
GUCEF_OSMAIN_END

/*-------------------------------------------------------------------------*/
