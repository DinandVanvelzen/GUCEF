/*
 *  gucefMcpImage: MCP server with a tool that makes pictures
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

#ifndef GUCEF_CORE_CCOREGLOBAL_H
#include "gucefCORE_CCoreGlobal.h"
#define GUCEF_CORE_CCOREGLOBAL_H
#endif /* GUCEF_CORE_CCOREGLOBAL_H ? */

#ifndef GUCEF_CORE_CGUCEFAPPLICATION_H
#include "CGUCEFApplication.h"
#define GUCEF_CORE_CGUCEFAPPLICATION_H
#endif /* GUCEF_CORE_CGUCEFAPPLICATION_H ? */

#ifndef GUCEF_CORE_CPLUGINCONTROL_H
#include "CPluginControl.h"
#define GUCEF_CORE_CPLUGINCONTROL_H
#endif /* GUCEF_CORE_CPLUGINCONTROL_H ? */

#ifndef GUCEF_CORE_CPLATFORMNATIVECONSOLELOGGER_H
#include "gucefCORE_CPlatformNativeConsoleLogger.h"
#define GUCEF_CORE_CPLATFORMNATIVECONSOLELOGGER_H
#endif /* GUCEF_CORE_CPLATFORMNATIVECONSOLELOGGER_H ? */

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#ifndef GUCEF_CORE_DVCPPFILEUTILS_H
#include "dvcppfileutils.h"
#define GUCEF_CORE_DVCPPFILEUTILS_H
#endif /* GUCEF_CORE_DVCPPFILEUTILS_H ? */

#ifndef GUCEF_CORE_CDSTORECODECREGISTRY_H
#include "CDStoreCodecRegistry.h"
#define GUCEF_CORE_CDSTORECODECREGISTRY_H
#endif /* GUCEF_CORE_CDSTORECODECREGISTRY_H ? */

#ifndef GUCEF_CORE_CTASKMANAGER_H
#include "gucefCORE_CTaskManager.h"
#define GUCEF_CORE_CTASKMANAGER_H
#endif /* GUCEF_CORE_CTASKMANAGER_H ? */

#ifndef GUCEF_COM_CCOMGLOBAL_H
#include "gucefCOM_CComGlobal.h"
#define GUCEF_COM_CCOMGLOBAL_H
#endif /* GUCEF_COM_CCOMGLOBAL_H ? */

#ifndef GUCEF_COM_CMCPSERVER_H
#include "gucefCOM_CMcpServer.h"
#define GUCEF_COM_CMCPSERVER_H
#endif /* GUCEF_COM_CMCPSERVER_H ? */

#ifndef GUCEF_COM_CMCPCONFIGURABLEACCESSPOLICY_H
#include "gucefCOM_CMcpConfigurableAccessPolicy.h"
#define GUCEF_COM_CMCPCONFIGURABLEACCESSPOLICY_H
#endif /* GUCEF_COM_CMCPCONFIGURABLEACCESSPOLICY_H ? */

#ifndef GUCEF_WEB_CWEBGLOBAL_H
#include "gucefWEB_CWebGlobal.h"
#define GUCEF_WEB_CWEBGLOBAL_H
#endif /* GUCEF_WEB_CWEBGLOBAL_H ? */

#ifndef GUCEF_WEB_CMCPSTREAMABLEHTTPTRANSPORT_H
#include "gucefWEB_CMcpStreamableHttpTransport.h"
#define GUCEF_WEB_CMCPSTREAMABLEHTTPTRANSPORT_H
#endif /* GUCEF_WEB_CMCPSTREAMABLEHTTPTRANSPORT_H ? */

#ifndef GUCEF_WEB_CMCPHTTPSERVING_H
#include "gucefWEB_CMcpHttpServing.h"
#define GUCEF_WEB_CMCPHTTPSERVING_H
#endif /* GUCEF_WEB_CMCPHTTPSERVING_H ? */

#ifndef GUCEF_WEB_CMCPSTATICBEARERAUTHENTICATOR_H
#include "gucefWEB_CMcpStaticBearerAuthenticator.h"
#define GUCEF_WEB_CMCPSTATICBEARERAUTHENTICATOR_H
#endif /* GUCEF_WEB_CMCPSTATICBEARERAUTHENTICATOR_H ? */

#ifndef GUCEF_WEB_CHTTPLOGREDACTION_H
#include "gucefWEB_CHttpLogRedaction.h"
#define GUCEF_WEB_CHTTPLOGREDACTION_H
#endif /* GUCEF_WEB_CHTTPLOGREDACTION_H ? */

#include "gucefMcpImage_CSdServerImageGenerator.h"
#include "gucefMcpImage_Tools.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

using namespace GUCEF;

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

struct SOptions
{
    CORE::CString listen;
    bool allowNonLoopback;
    CORE::CString::StringVector allowedHosts;
    CORE::CString tokenFile;
    CORE::CString tokenFileMode;
    CORE::CString tlsCert;
    CORE::CString tlsKey;
    GUCEFMcpImage::SSdServerSettings generator;
    GUCEFMcpImage::SImageToolSettings tool;
    bool help;

    SOptions( void ) : listen( "127.0.0.1:38796" ), allowNonLoopback( false ), allowedHosts(), tokenFile(), tokenFileMode( "owner-only" ),
                       tlsCert(), tlsKey(), generator(), tool(), help( false ) {}
};

/*-------------------------------------------------------------------------*/

static void
PrintUsage( void )
{
    GUCEF_SYSTEM_LOG( CORE::LOGLEVEL_NORMAL,
        "gucefMcpImage: MCP server (streamable HTTP) with the tool image_generate, which makes pictures with the server of\n"
        "stable-diffusion.cpp (sd-server). Options:\n"
        "  --token-file PATH        file with the bearer token clients present (required)\n"
        "  --token-file-mode MODE   owner-only (default; made when missing) or mounted-secret (a Kubernetes Secret volume)\n"
        "  --listen ADDRESS:PORT    default 127.0.0.1:38796\n"
        "  --tls-cert FILE --tls-key FILE   serve HTTPS\n"
        "  --allow-non-loopback     plain HTTP on an address other machines reach; for a network that is closed otherwise\n"
        "  --allowed-host NAME      a host name clients reach this server by, besides localhost (repeatable)\n"
        "  --sd-url URL             sd-server, default http://127.0.0.1:1234\n"
        "  --steps N                sampling steps, default 8; set them for the model the server has loaded\n"
        "  --cfg X                  guidance scale, default 1.0 (distilled models)\n"
        "  --sampler NAME           sample method, such as euler; default: that of the server\n"
        "  --scheduler NAME         such as discrete; default: that of the server\n"
        "  --flow-shift X           default: that of the model\n"
        "  --format png|jpeg|webp   default png\n"
        "  --quality N              0 to 100 for jpeg and webp, default 95\n"
        "  --timeout-secs N         the longest one picture may take, queue included; default 600\n"
        "  --max-waiting N          pictures asked for at once, the next one is refused as busy; default 4" );
}

/*-------------------------------------------------------------------------*/

static bool
ParseOptions( int argc, char* argv[], SOptions& options )
{
    for ( int i=1; i<argc; ++i )
    {
        const char* name = argv[ i ];
        if ( 0 == strcmp( name, "--help" ) )
        {
            options.help = true;
            continue;
        }
        if ( 0 == strcmp( name, "--allow-non-loopback" ) )
        {
            options.allowNonLoopback = true;
            continue;
        }
        if ( i+1 >= argc )
        {
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, "gucefMcpImage: Unknown option, or one without its value: " + CORE::CString( name ) );
            return false;
        }
        const CORE::CString value( argv[ ++i ] );
        const UInt32 number = CORE::StringToUInt32( value, 0 );
        const Float32 decimal = (Float32) CORE::StringToDouble( value, -1.0 );
        if ( 0 == strcmp( name, "--listen" ) )
            options.listen = value;
        else if ( 0 == strcmp( name, "--allowed-host" ) )
            options.allowedHosts.push_back( value );
        else if ( 0 == strcmp( name, "--token-file" ) )
            options.tokenFile = value;
        else if ( 0 == strcmp( name, "--token-file-mode" ) )
            options.tokenFileMode = value;
        else if ( 0 == strcmp( name, "--tls-cert" ) )
            options.tlsCert = value;
        else if ( 0 == strcmp( name, "--tls-key" ) )
            options.tlsKey = value;
        else if ( 0 == strcmp( name, "--sd-url" ) )
            options.generator.baseUrl = value;
        else if ( 0 == strcmp( name, "--steps" ) && number >= 1 && number <= 200 )
            options.generator.steps = number;
        else if ( 0 == strcmp( name, "--cfg" ) && decimal > 0.0f && decimal <= 30.0f )
            options.generator.cfgScale = decimal;
        else if ( 0 == strcmp( name, "--sampler" ) )
            options.generator.sampleMethod = value;
        else if ( 0 == strcmp( name, "--scheduler" ) )
            options.generator.scheduler = value;
        else if ( 0 == strcmp( name, "--flow-shift" ) && decimal >= 0.0f && decimal <= 100.0f )
            options.generator.flowShift = decimal;
        else if ( 0 == strcmp( name, "--format" ) && ( value == "png" || value == "jpeg" || value == "webp" ) )
            options.generator.outputFormat = value;
        else if ( 0 == strcmp( name, "--quality" ) && number <= 100 && value.Length() > 0 )
            options.generator.outputQuality = number;
        else if ( 0 == strcmp( name, "--timeout-secs" ) && number >= 10 )
            options.generator.timeoutInMs = number * 1000;
        else if ( 0 == strcmp( name, "--max-waiting" ) && number >= 1 && number <= 64 )
            options.tool.maxWaiting = number;
        else
        {
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, "gucefMcpImage: Unknown option or value: " + CORE::CString( name ) );
            return false;
        }
    }
    return true;
}

/*-------------------------------------------------------------------------*/

static bool
EnsureJsonCodec( void )
{
    CORE::CDStoreCodecRegistry::TDStoreCodecPtr codec;
    if ( CORE::CCoreGlobal::Instance()->GetDStoreCodecRegistry().TryLookup( "json", codec, false ) )
        return true;
    #ifdef GUCEF_DEBUG_MODE
    const CORE::CString firstPluginPath = "$MODULEDIR$/dstorepluginJSONPARSER_d";
    const CORE::CString secondPluginPath = "$MODULEDIR$/dstorepluginJSONPARSER";
    #else
    const CORE::CString firstPluginPath = "$MODULEDIR$/dstorepluginJSONPARSER";
    const CORE::CString secondPluginPath = "$MODULEDIR$/dstorepluginJSONPARSER_d";
    #endif
    CORE::CPluginControl& pluginControl = CORE::CCoreGlobal::Instance()->GetPluginControl();
    if ( !pluginControl.AddPluginFromDir( firstPluginPath, "gucefMcpImage", true ) )
        pluginControl.AddPluginFromDir( secondPluginPath, "gucefMcpImage", true );
    return CORE::CCoreGlobal::Instance()->GetDStoreCodecRegistry().TryLookup( "json", codec, false );
}

/*-------------------------------------------------------------------------*/

static COM::CIMcpTransportPtr
MakeTransport( const SOptions& options, CORE::CString& problem )
{
    WEB::CMcpHttpTransportSettings settings;
    if ( !WEB::CMcpHttpServing::SplitListen( options.listen, settings.bindAddress, settings.port ) )
    {
        problem = "\"" + options.listen + "\" is not ADDRESS:PORT";
        return COM::CIMcpTransportPtr();
    }
    settings.allowNonLoopback = options.allowNonLoopback;
    settings.allowedHosts.push_back( "localhost" );
    settings.allowedHosts.push_back( "127.0.0.1" );
    for ( size_t i=0; i<options.allowedHosts.size(); ++i )
        settings.allowedHosts.push_back( options.allowedHosts[ i ] );
    if ( !options.tlsCert.IsNULLOrEmpty() )
    {
        settings.tls.SetCertificateChainPath( options.tlsCert );
        settings.tls.SetPrivateKeyPath( options.tlsKey );
        settings.tls.AddAlpnProtocol( "http/1.1" );
    }

    COM::CIMcpTransportPtr transport = COM::CComGlobal::Instance()->GetMcpTransportFactory().Create( COM::CIMcpTransport::StreamableHttpTransportName );
    WEB::CIMcpHttpAuthenticatorPtr authenticator = WEB::CWebGlobal::Instance()->GetMcpHttpAuthenticatorFactory().Create( WEB::CIMcpHttpAuthenticator::StaticBearerAuthenticatorName );
    if ( transport.IsNULL() || authenticator.IsNULL() )
    {
        problem = "the streamable HTTP transport or its bearer authenticator is not available";
        return COM::CIMcpTransportPtr();
    }
    WEB::CMcpStaticBearerAuthenticator* bearer = static_cast< WEB::CMcpStaticBearerAuthenticator* >( authenticator.GetPointerAlways() );
    bearer->SetTokenLabel( "images" );
    if ( options.tokenFileMode == "mounted-secret" )
    {
        CORE::CDynamicBuffer content;
        if ( !CORE::ReadMountedSecretFile( options.tokenFile, content, problem ) )
            return COM::CIMcpTransportPtr();
        const CORE::CString token = CORE::CString( std::string( content.GetDataSize() > 0 ? (const char*) content.GetConstBufferPtr() : "", content.GetDataSize() ) ).Trim( true ).Trim( false );
        if ( token.IsNULLOrEmpty() )
        {
            problem = "the token file is empty";
            return COM::CIMcpTransportPtr();
        }
        WEB::CHttpLogRedaction::AddSecret( token );
        bearer->SetToken( token );
    }
    else
        bearer->SetTokenFile( options.tokenFile );

    WEB::CMcpStreamableHttpTransport* http = static_cast< WEB::CMcpStreamableHttpTransport* >( transport.GetPointerAlways() );
    http->SetSettings( settings );
    http->SetAuthenticator( authenticator );
    return transport;
}

/*-------------------------------------------------------------------------*/

static void
StopSignalHandler( int signal )
{
    CORE::CGUCEFApplication::RequestStopFromSignal( signal );
}

/*-------------------------------------------------------------------------*/

static int
Serve( const SOptions& options, int argc, char* argv[] )
{
    COM::CComGlobal::Instance();
    WEB::CWebGlobal::Instance();

    GUCEFMcpImage::CSdServerImageGenerator generator( options.generator );

    COM::CMcpServer server;
    COM::CMcpImplementationInfo info;
    info.name = "gucefMcpImage";
    info.title = "Pictures";
    info.version = "1.0.0";
    server.SetServerInfo( info );
    server.SetInstructions( "image_generate makes a picture from a description and shows it to the person who asked." );

    COM::CMcpConfigurableAccessPolicy* policy = GUCEF_NEW COM::CMcpConfigurableAccessPolicy();
    policy->GetDefaultRules().SetAllowReadOnlyTools( true );
    server.SetAccessPolicy( COM::CIMcpAccessPolicyPtr( policy ) );

    CORE::CString problem;
    if ( !GUCEFMcpImage::RegisterImageTools( server, generator, options.tool, problem ) )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, "gucefMcpImage: " + problem );
        return 4;
    }

    // a picture holds a thread for as long as it takes: room for all that may wait, and for the other requests
    const UInt32 threads = options.tool.maxWaiting + 2;
    CORE::ThreadPoolPtr threadPool = CORE::CCoreGlobal::Instance()->GetTaskManager().GetOrCreateThreadPool( server.GetSettings().threadPoolName, true );
    if ( !threadPool.IsNULL() )
    {
        threadPool->SetDesiredMinNrOfWorkerThreads( threads );
        threadPool->SetDesiredMaxTotalNrOfThreads( threads );
    }

    COM::CIMcpTransportPtr transport = MakeTransport( options, problem );
    if ( transport.IsNULL() )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, "gucefMcpImage: " + problem );
        return 4;
    }
    server.AddTransport( transport );
    if ( !server.Start() )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, "gucefMcpImage: The server did not start, see the log above" );
        return 4;
    }
    GUCEF_SYSTEM_LOG( CORE::LOGLEVEL_NORMAL, "gucefMcpImage: Serving on " + options.listen + "; pictures from " + options.generator.baseUrl );
    const int exitCode = CORE::CCoreGlobal::Instance()->GetApplication().main( argc, argv, true );
    server.Stop( true );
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
    SOptions options;
    const bool valid = ParseOptions( argc, argv, options );
    if ( !valid || options.help )
    {
        PrintUsage();
        exitCode = valid ? 0 : 2;
    }
    else
    if ( options.tokenFile.IsNULLOrEmpty() || ( options.tokenFileMode != "owner-only" && options.tokenFileMode != "mounted-secret" ) )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, "gucefMcpImage: --token-file is required; --token-file-mode is owner-only or mounted-secret" );
        PrintUsage();
    }
    else
    if ( options.tlsCert.IsNULLOrEmpty() != options.tlsKey.IsNULLOrEmpty() )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, "gucefMcpImage: --tls-cert and --tls-key go together" );
    }
    else
    if ( !EnsureJsonCodec() )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, "gucefMcpImage: The JSON codec plugin dstorepluginJSONPARSER is not available" );
        exitCode = 3;
    }
    else
        exitCode = Serve( options, argc, argv );

    CORE::CCoreGlobal::Instance()->GetLogManager().ClearLoggers();
    return exitCode;
}
GUCEF_OSMAIN_END

/*-------------------------------------------------------------------------*/
