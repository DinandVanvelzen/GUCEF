/*
 *  gupProjectGeneratorSvc: always-on ProjectGen with the project information in memory and an MCP interface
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

#include <string.h>
#include <stdlib.h>

#ifndef GUCEF_CORE_CCOREGLOBAL_H
#include "gucefCORE_CCoreGlobal.h"
#define GUCEF_CORE_CCOREGLOBAL_H
#endif /* GUCEF_CORE_CCOREGLOBAL_H ? */

#ifndef GUCEF_CORE_CGUCEFAPPLICATION_H
#include "CGUCEFApplication.h"
#include "DVCPPOSWRAP.h"
#include "dvcppfileutils.h"
#define GUCEF_CORE_CGUCEFAPPLICATION_H
#endif /* GUCEF_CORE_CGUCEFAPPLICATION_H ? */

#ifndef GUCEF_CORE_CPLATFORMNATIVECONSOLELOGGER_H
#include "gucefCORE_CPlatformNativeConsoleLogger.h"
#define GUCEF_CORE_CPLATFORMNATIVECONSOLELOGGER_H
#endif /* GUCEF_CORE_CPLATFORMNATIVECONSOLELOGGER_H ? */

#ifndef GUCEF_CORE_CCONFIGSTORE_H
#include "CConfigStore.h"
#define GUCEF_CORE_CCONFIGSTORE_H
#endif /* GUCEF_CORE_CCONFIGSTORE_H ? */

#ifndef GUCEF_CORE_CGLOBALCONFIGVALUELIST_H
#include "gucefCORE_CGlobalConfigValueList.h"
#define GUCEF_CORE_CGLOBALCONFIGVALUELIST_H
#endif /* GUCEF_CORE_CGLOBALCONFIGVALUELIST_H ? */

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#include "gupProjectGeneratorSvc_CService.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

using namespace GUCEF;
using namespace GUPProjectGeneratorSvc;

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

static void
PrintUsage( void )
{
    GUCEF_SYSTEM_LOG( CORE::LOGLEVEL_NORMAL,
        "gupProjectGeneratorSvc: keeps the project information of ProjectGen in memory, follows the changes made to the tree and answers\n"
        "questions about the modules over MCP (streamable HTTP, bearer token). It writes to the tree only when told to. Options:\n"
        "  --root-dir PATH          a dir the modules are below (repeatable; default: rootDir of the config)\n"
        "  --config PATH            a ProjectGenerator ini: platform definitions and the params of the generators\n"
        "  --param KEY=VALUE        a param of ProjectGenerator, over those of the config (repeatable), such as outputDir or cmakegen:TargetsDir\n"
        "  --generators LIST        generators regenerate and generated_files_stale use, separated by ;\n"
        "  --scratch-dir PATH       where generated files are made before they are compared (required; emptied by each generation)\n"
        "  --allow-tree-writes      regenerate writes the generated files to the tree; without it only the scratch dir is written\n"
        "  --no-watch               do not follow the changes on disk: the tools refresh and verify_all find them\n"
        "  --debounce-ms N          changes are read after the tree was quiet that long, default 500\n"
        "  --verify-interval SECS   check all module dirs for missed changes that often, default 900, 0 for never\n"
        "  --watch-ignore NAME      a dir name (any depth) or path relative to a root dir that is not watched (repeatable)\n"
        "  --git PATH               the git program, default git\n"
        "  --token-file PATH        file with the bearer token clients present (required)\n"
        "  --token-file-mode MODE   owner-only (default; made when missing) or mounted-secret\n"
        "  --listen ADDRESS:PORT    default 127.0.0.1:38797\n"
        "  --tls-cert FILE --tls-key FILE   serve HTTPS\n"
        "  --allow-non-loopback     plain HTTP on an address other machines reach\n"
        "  --allowed-host NAME      a host name clients reach this server by, besides localhost (repeatable)" );
}

/*-------------------------------------------------------------------------*/

static bool
ParseUInt32( const CORE::CString& text, UInt32& number )
{
    const char* digits = text.C_String();
    if ( GUCEF_NULL == digits || '\0' == *digits || strlen( digits ) > 9 )
        return false;
    for ( const char* d=digits; '\0' != *d; ++d )
        if ( *d < '0' || *d > '9' )
            return false;
    number = (UInt32) atol( digits );
    return true;
}

/*-------------------------------------------------------------------------*/

/** Loads the ini: the platform definitions and the params in [Bootstrap\Main\AppArgs] */
static bool
LoadIni( const CORE::CString& path, SServiceSettings& settings )
{
    if ( !CORE::FileExists( path ) )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, "gupProjectGeneratorSvc: The config file does not exist: " + path );
        return false;
    }

    CORE::CConfigStore& configStore = CORE::CCoreGlobal::Instance()->GetConfigStore();
    configStore.SetBootstrapConfigFile( path );
    configStore.SetConfigFile( path );

    CORE::CGlobalConfigValueList globalCfg;
    globalCfg.SetConfigNamespace( "Bootstrap/Main/AppArgs" );
    globalCfg.SetAllowDuplicates( false );
    globalCfg.SetAllowMultipleValues( true );

    CORE::CDataNode loaded;
    if ( !configStore.LoadConfig( &loaded ) )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, "gupProjectGeneratorSvc: The config file could not be loaded: " + path );
        return false;
    }
    settings.config = loaded;
    CORE::CValueList fromIni = globalCfg;
    settings.params.SetMultiple( fromIni );
    return true;
}

/*-------------------------------------------------------------------------*/

static bool
ParseOptions( int argc, char* argv[], SServiceSettings& settings, bool& help )
{
    CORE::CString configPath;
    CORE::CValueList overrides;
    overrides.SetAllowDuplicates( false );
    overrides.SetAllowMultipleValues( true );

    for ( int i=1; i<argc; ++i )
    {
        const char* name = argv[ i ];
        if ( 0 == strcmp( name, "--help" ) )
        {
            help = true;
            continue;
        }
        if ( 0 == strcmp( name, "--allow-non-loopback" ) )
        {
            settings.allowNonLoopback = true;
            continue;
        }
        if ( 0 == strcmp( name, "--allow-tree-writes" ) )
        {
            settings.allowTreeWrites = true;
            continue;
        }
        if ( 0 == strcmp( name, "--no-watch" ) )
        {
            settings.watch = false;
            continue;
        }
        if ( i+1 >= argc )
        {
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, "gupProjectGeneratorSvc: Unknown option, or one without its value: " + CORE::CString( name ) );
            return false;
        }
        const CORE::CString value( argv[ ++i ] );
        UInt32 number = 0;
        if ( 0 == strcmp( name, "--listen" ) )
            settings.listen = value;
        else if ( 0 == strcmp( name, "--allowed-host" ) )
            settings.allowedHosts.push_back( value );
        else if ( 0 == strcmp( name, "--token-file" ) )
            settings.tokenFile = value;
        else if ( 0 == strcmp( name, "--token-file-mode" ) )
            settings.tokenFileMode = value;
        else if ( 0 == strcmp( name, "--tls-cert" ) )
            settings.tlsCert = value;
        else if ( 0 == strcmp( name, "--tls-key" ) )
            settings.tlsKey = value;
        else if ( 0 == strcmp( name, "--root-dir" ) )
            settings.rootDirs.push_back( value );
        else if ( 0 == strcmp( name, "--config" ) )
            configPath = value;
        else if ( 0 == strcmp( name, "--generators" ) )
            settings.generators = value.ParseElements( ';', false );
        else if ( 0 == strcmp( name, "--scratch-dir" ) )
            settings.scratchDir = value;
        else if ( 0 == strcmp( name, "--git" ) )
            settings.gitExecutable = value;
        else if ( 0 == strcmp( name, "--watch-ignore" ) )
            settings.ignoredDirs.insert( value );
        else if ( 0 == strcmp( name, "--debounce-ms" ) && ParseUInt32( value, number ) )
            settings.debounceMs = number;
        else if ( 0 == strcmp( name, "--verify-interval" ) && ParseUInt32( value, number ) )
            settings.verifyIntervalSecs = number;
        else if ( 0 == strcmp( name, "--param" ) && value.HasChar( '=', true ) > 0 )
        {
            const Int32 eq = value.HasChar( '=', true );
            overrides.Set( value.SubstrToIndex( (UInt32) eq, true ), value.CutChars( (UInt32) eq + 1, true ) );
        }
        else
        {
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, "gupProjectGeneratorSvc: Unknown option or value: " + CORE::CString( name ) );
            return false;
        }
    }

    if ( !configPath.IsNULLOrEmpty() && !LoadIni( configPath, settings ) )
        return false;
    settings.params.SetMultiple( overrides );

    // the root dirs of the config apply when none were given
    if ( settings.rootDirs.empty() )
    {
        CORE::CString::StringVector fromConfig = settings.params.GetValueAlways( "rootDir" ).AsString().ParseElements( ';', false );
        for ( size_t i=0; i<fromConfig.size(); ++i )
        {
            if ( !fromConfig[ i ].IsNULLOrEmpty() )
                settings.rootDirs.push_back( CORE::RelativePath( fromConfig[ i ], true ) );
        }
    }
    return true;
}

/*-------------------------------------------------------------------------*/

static void
StopSignalHandler( int signal )
{
    CORE::CGUCEFApplication::RequestStopFromSignal( signal );
}

/*-------------------------------------------------------------------------*/

static int
Serve( const SServiceSettings& settings, int argc, char* argv[] )
{
    CService service;
    CORE::CString problem;
    if ( !service.Start( settings, problem ) )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, "gupProjectGeneratorSvc: " + problem );
        return 4;
    }
    GUCEF_SYSTEM_LOG( CORE::LOGLEVEL_NORMAL, "gupProjectGeneratorSvc: Serving on " + settings.listen + "; " + CORE::UInt32ToString( (UInt32) settings.rootDirs.size() ) +
                      " root dir(s); " + ( settings.watch ? "watching the tree" : "not watching the tree" ) + "; " +
                      ( settings.allowTreeWrites ? "regenerate writes to the tree" : "regenerate writes to the scratch dir only" ) );
    const int exitCode = CORE::CCoreGlobal::Instance()->GetApplication().main( argc, argv, true );
    service.Stop();
    return exitCode;
}

/*-------------------------------------------------------------------------*/

/*
 *      Application entry point
 */
GUCEF_OSMAIN_BEGIN
{GUCEF_TRACE;

    GUCEF_OSMAIN_SIGNAL_HANDLER( StopSignalHandler );

    CORE::CPlatformNativeConsoleLogger console;
    CORE::CCoreGlobal::Instance()->GetLogManager().AddLogger( console.GetLogger() );
    CORE::CCoreGlobal::Instance()->GetLogManager().FlushBootstrapLogEntriesToLogs();

    int exitCode = 2;
    SServiceSettings settings;
    bool help = false;
    CORE::CString problem;
    const bool valid = ParseOptions( argc, argv, settings, help );
    if ( !valid || help )
    {
        PrintUsage();
        exitCode = valid ? 0 : 2;
    }
    else
    if ( !settings.IsUsable( problem ) )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, "gupProjectGeneratorSvc: " + problem );
        PrintUsage();
    }
    else
    if ( !CService::LoadPlugins( problem ) )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, "gupProjectGeneratorSvc: " + problem );
        exitCode = 3;
    }
    else
        exitCode = Serve( settings, argc, argv );

    CORE::CCoreGlobal::Instance()->GetLogManager().ClearLoggers();
    return exitCode;
}
GUCEF_OSMAIN_END

/*-------------------------------------------------------------------------*/
