/*
 *  gucefMcpDevices: MCP server with tools that list and control the devices of a home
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
#define GUCEF_CORE_CGUCEFAPPLICATION_H
#endif /* GUCEF_CORE_CGUCEFAPPLICATION_H ? */

#ifndef GUCEF_CORE_CPLATFORMNATIVECONSOLELOGGER_H
#include "gucefCORE_CPlatformNativeConsoleLogger.h"
#define GUCEF_CORE_CPLATFORMNATIVECONSOLELOGGER_H
#endif /* GUCEF_CORE_CPLATFORMNATIVECONSOLELOGGER_H ? */

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#include "gucefMcpDevices_CDevicesService.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

using namespace GUCEF;
using namespace GUCEFMcpDevices;

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

static void
PrintUsage( void )
{
    GUCEF_SYSTEM_LOG( CORE::LOGLEVEL_NORMAL,
        "gucefMcpDevices: MCP server (streamable HTTP) with the tools devices_list, device_get and device_command over the\n"
        "devices of a Home Assistant, WiiM streamers and a Russound controller it controls directly; at least one of them. Options:\n"
        "  --token-file PATH        file with the bearer token clients present (required)\n"
        "  --token-file-mode MODE   owner-only (default; made when missing) or mounted-secret (a Kubernetes Secret volume)\n"
        "  --ha-url URL             the WebSocket API of Home Assistant, ws://HOST:PORT/api/websocket\n"
        "  --ha-token-file PATH     file with a long-lived access token of Home Assistant (required with --ha-url)\n"
        "  --ha-ca-file PATH        for wss://: the certificate authorities to trust, PEM\n"
        "  --ha-ignore LIST         entities Home Assistant leaves to another backend: entity ids, INTEGRATION:UNIQUE_ID\n"
        "                           or whole integrations; \"linkplay\" makes the WiiM backend serve every WiiM\n"
        "  --wiim-hosts LIST        WiiM streamers to control directly: HOST[:PORT] separated by commas\n"
        "  --wiim-scheme SCHEME     https (default) or http\n"
        "  --wiim-ca-file PATH      the certificate of the streamers (or its authority), PEM, to verify them\n"
        "  --wiim-tls-name NAME     the name their certificate is verified for; the hosts are then IPv4 addresses\n"
        "  --wiim-allow-unverified-tls   HTTPS to the streamers without verifying their self-signed certificate;\n"
        "                           for a closed network\n"
        "  --russound-host HOST     the serial-to-TCP bridge of the RS-232 control port of a Russound controller (RNET)\n"
        "  --russound-port PORT     the TCP port of that bridge (required with --russound-host)\n"
        "  --russound-controllers N controllers chained on the RNET bus, 1 to 6, default 1\n"
        "  --russound-zones N       zones per controller, 1 to 8, default 6\n"
        "  --russound-zone-names LIST    comma separated zone names, controller 1 first\n"
        "  --russound-source-names LIST  comma separated source names in the order of the source numbers\n"
        "  --command-types LIST     the capability types that take commands, default light,switch,media_player;\n"
        "                           other devices can only be looked at\n"
        "  --listen ADDRESS:PORT    default 127.0.0.1:38795\n"
        "  --tls-cert FILE --tls-key FILE   serve HTTPS\n"
        "  --allow-non-loopback     plain HTTP on an address other machines reach; for a network that is closed otherwise\n"
        "  --allowed-host NAME      a host name clients reach this server by, besides localhost (repeatable)" );
}

/*-------------------------------------------------------------------------*/

/** The number in the text; 0 when it is not a number of 1 to 65535, which the settings refuse */
static UInt16
ParsePortOrCount( const CORE::CString& text )
{
    const char* digits = text.C_String();
    if ( GUCEF_NULL == digits || '\0' == *digits || strlen( digits ) > 5 )
        return 0;
    for ( const char* d=digits; '\0' != *d; ++d )
        if ( *d < '0' || *d > '9' )
            return 0;
    const long number = atol( digits );
    return ( number >= 1 && number <= 65535 ) ? (UInt16) number : (UInt16) 0;
}

/*-------------------------------------------------------------------------*/

static bool
ParseOptions( int argc, char* argv[], SDevicesServiceSettings& settings, bool& help )
{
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
        if ( 0 == strcmp( name, "--wiim-allow-unverified-tls" ) )
        {
            settings.wiimAllowUnverifiedTls = true;
            continue;
        }
        if ( i+1 >= argc )
        {
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, "gucefMcpDevices: Unknown option, or one without its value: " + CORE::CString( name ) );
            return false;
        }
        const CORE::CString value( argv[ ++i ] );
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
        else if ( 0 == strcmp( name, "--ha-url" ) )
            settings.homeAssistantUrl = value;
        else if ( 0 == strcmp( name, "--ha-token-file" ) )
            settings.homeAssistantTokenFile = value;
        else if ( 0 == strcmp( name, "--ha-ca-file" ) )
            settings.homeAssistantCaFile = value;
        else if ( 0 == strcmp( name, "--ha-ignore" ) )
            settings.homeAssistantIgnore = value;
        else if ( 0 == strcmp( name, "--wiim-hosts" ) )
            settings.wiimHosts = value;
        else if ( 0 == strcmp( name, "--wiim-scheme" ) )
            settings.wiimScheme = value.Lowercase();
        else if ( 0 == strcmp( name, "--wiim-ca-file" ) )
            settings.wiimCaFile = value;
        else if ( 0 == strcmp( name, "--wiim-tls-name" ) )
            settings.wiimTlsServerName = value;
        else if ( 0 == strcmp( name, "--russound-host" ) )
            settings.russoundHost = value;
        else if ( 0 == strcmp( name, "--russound-port" ) )
            settings.russoundPort = ParsePortOrCount( value );
        else if ( 0 == strcmp( name, "--russound-controllers" ) )
            settings.russoundControllers = ParsePortOrCount( value );
        else if ( 0 == strcmp( name, "--russound-zones" ) )
            settings.russoundZonesPerController = ParsePortOrCount( value );
        else if ( 0 == strcmp( name, "--russound-zone-names" ) )
            settings.russoundZoneNames = value;
        else if ( 0 == strcmp( name, "--russound-source-names" ) )
            settings.russoundSourceNames = value;
        else if ( 0 == strcmp( name, "--command-types" ) && settings.SetCommandTypes( value ) )
            continue;
        else
        {
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, "gucefMcpDevices: Unknown option or value: " + CORE::CString( name ) );
            return false;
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
Serve( const SDevicesServiceSettings& settings, int argc, char* argv[] )
{
    CDevicesService service;
    CORE::CString problem;
    if ( !service.Start( settings, problem ) )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, "gucefMcpDevices: " + problem );
        return 4;
    }
    CORE::CString types;
    for ( CORE::CString::StringSet::const_iterator i=settings.commandTypes.begin(); i!=settings.commandTypes.end(); ++i )
    {
        if ( !types.IsNULLOrEmpty() )
            types += ",";
        types += (*i);
    }
    CORE::CString sources = settings.homeAssistantUrl;
    if ( !settings.wiimHosts.IsNULLOrEmpty() )
        sources += ( sources.IsNULLOrEmpty() ? "" : " and " ) + CORE::CString( "the WiiM streamers " ) + settings.wiimHosts;
    if ( !settings.russoundHost.IsNULLOrEmpty() )
        sources += ( sources.IsNULLOrEmpty() ? "" : " and " ) + CORE::CString( "the Russound controller behind " ) + settings.russoundHost + ":" +
                   CORE::UInt16ToString( settings.russoundPort );
    GUCEF_SYSTEM_LOG( CORE::LOGLEVEL_NORMAL, "gucefMcpDevices: Serving on " + settings.listen + "; devices of " + sources +
                      "; commands for " + types );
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
    SDevicesServiceSettings settings;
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
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, "gucefMcpDevices: " + problem );
        PrintUsage();
    }
    else
    if ( !CDevicesService::LoadPlugins( problem ) )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, "gucefMcpDevices: " + problem );
        exitCode = 3;
    }
    else
        exitCode = Serve( settings, argc, argv );

    CORE::CCoreGlobal::Instance()->GetLogManager().ClearLoggers();
    return exitCode;
}
GUCEF_OSMAIN_END

/*-------------------------------------------------------------------------*/
