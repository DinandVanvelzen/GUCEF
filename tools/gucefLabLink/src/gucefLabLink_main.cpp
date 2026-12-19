/*
 *  gucefLabLink: links the machines of a home network to its k3s cluster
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

#include <stdio.h>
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

#ifndef GUCEF_CORE_CPLUGINMETADATA_H
#include "gucefCORE_CPluginMetaData.h"
#define GUCEF_CORE_CPLUGINMETADATA_H
#endif /* GUCEF_CORE_CPLUGINMETADATA_H ? */

#ifndef GUCEF_CORE_CPLATFORMNATIVECONSOLELOGGER_H
#include "gucefCORE_CPlatformNativeConsoleLogger.h"
#define GUCEF_CORE_CPLATFORMNATIVECONSOLELOGGER_H
#endif /* GUCEF_CORE_CPLATFORMNATIVECONSOLELOGGER_H ? */

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_CORE_DVCPPFILEUTILS_H
#include "dvcppfileutils.h"
#define GUCEF_CORE_DVCPPFILEUTILS_H
#endif /* GUCEF_CORE_DVCPPFILEUTILS_H ? */

#ifndef GUCEF_CORE_DVCPPOSWRAP_H
#include "DVCPPOSWRAP.h"
#define GUCEF_CORE_DVCPPOSWRAP_H
#endif /* GUCEF_CORE_DVCPPOSWRAP_H ? */

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#ifndef GUCEF_MT_DVMTOSWRAP_H
#include "gucefMT_dvmtoswrap.h"
#define GUCEF_MT_DVMTOSWRAP_H
#endif /* GUCEF_MT_DVMTOSWRAP_H ? */

#ifndef GUCEF_COM_CCOMGLOBAL_H
#include "gucefCOM_CComGlobal.h"
#define GUCEF_COM_CCOMGLOBAL_H
#endif /* GUCEF_COM_CCOMGLOBAL_H ? */

#ifndef GUCEF_DRN_CDRNGLOBAL_H
#include "gucefDRN_CDRNGlobal.h"
#define GUCEF_DRN_CDRNGLOBAL_H
#endif /* GUCEF_DRN_CDRNGLOBAL_H ? */

#ifndef GUCEF_CORE_CSTANDARDOUTPUTWRITER_H
#include "gucefCORE_CStandardOutputWriter.h"
#define GUCEF_CORE_CSTANDARDOUTPUTWRITER_H
#endif /* GUCEF_CORE_CSTANDARDOUTPUTWRITER_H ? */

#ifndef GUCEF_DRN_CDRNCRYPTO_H
#include "gucefDRN_CDRNCrypto.h"
#define GUCEF_DRN_CDRNCRYPTO_H
#endif /* GUCEF_DRN_CDRNCRYPTO_H ? */

#if ( GUCEF_PLATFORM == GUCEF_PLATFORM_LINUX ) || ( GUCEF_PLATFORM == GUCEF_PLATFORM_MACOS )
  #include <unistd.h>
#endif

#include "gucefLabLink_Cluster.h"
#include "gucefLabLink_CiGatewayTokens.h"
#include "gucefLabLink_Machine.h"
#include "gucefLabLink_GrantHub.h"
#include "gucefLabLink_PlatformDefaults.h"
#include "gucefLabLink_ServiceHost.h"
#include "gucefLabLink_WebCommands.h"
#include "gucefLabLink_FleetCommands.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

using namespace GUCEF;
using namespace GUCEFLabLink;

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  The command line, --name value or --name=value.
 *
 *  Commands (each does its work and ends):
 *    --init                 cluster: makes the lab secret when there is none and prints it
 *    --set-secret SECRET    machine: keeps the lab secret of the cluster
 *    --approve NAME|ID      cluster: approves a machine that asked for access
 *    --revoke NAME|ID       cluster: takes an approval back; the machine's token is refused from then on, its CI gateway token is removed
 *    --list                 cluster: the machines that asked for access; "ci-token" after those that have a CI gateway token,
 *                           "ci-deploy" after those whose gateway token may also deploy
 *
 *  Service (without a command):
 *    --role cluster|machine default: cluster on a k3s server node (/etc/systemd/system/k3s.service), else machine
 *    --state-dir DIR        default /var/lib/gucef-lablink
 *    --allow CIDR           an address range peers may be in, repeatable; none: every address
 *    --cluster-name NAME    cluster: default the host name
 *    --lab-port N, --access-port N   default 47810, 47811
 *    --no-mdns, --no-broadcast, --broadcast-port N (default 47812)
 *    --join-command PATH    cluster: agent-node/join-command.sh; without it machines cannot join
 *    --k3s-bin PATH         cluster: default /usr/local/bin/k3s
 *    --mcp-dir DIR          cluster: default /var/lib/gucef-mcp
 *    --machine-name NAME    machine: the name it gives itself; default the host name
 *    --join-script PATH     machine: agent-node/join.sh; with it the machine joins the cluster when it is no node yet
 *    --permanent            machine: join as a node that is always on, not an ephemeral one
 *    --node-marker PATH     machine: exists on a k3s node; default /etc/rancher/k3s/gucef-node-joined (join.sh)
 *    --claude-user NAME     machine: whose Claude Code gets the MCP services
 *    --claude-command PATH, --claude-home DIR   machine: default the claude and the home of that user
 *    --local-node NAME      machine: the node name of this machine, whose MCP service is registered locally
 *    --refresh SECONDS      machine: how often it visits the cluster again, default 600
 *    --retry SECONDS        machine: how often it tries again after a failure or while it waits for approval, default 30
 *    --db TYPE              cluster: where the nodes are kept, vfstables (default), postgresql or none (memory only)
 *    --db-dir DIR           cluster, vfstables: the directory, default db in the state directory
 *    --db-host HOST, --db-port N, --db-name NAME, --db-user NAME, --db-ssl-mode MODE, --db-schema NAME, --db-password-file PATH
 *                           cluster, postgresql: the server; the password is read from the file only
 *    --history-days N, --history-max N   cluster: how long and how many of the events of the nodes are kept, default 30 and 20000
 *    --no-report            machine: do not report this node to the cluster
 *    --report-interval SECONDS   machine: how often it reports, default 20 (5 to 300); cluster: the interval its nodes are told
 *    --ci-registry FILE     cluster: the CI registry approved machines get (JSON, at most 64 KiB); default ci.json in the state
 *                           directory; without the file the hub hands out no CI configuration
 *    --ci-gateway-url URL   cluster: the CI gateway the machines are told; default https://<cluster name>:8792
 *    --ci-gateway-tokens FILE  cluster: the SHA-256 of every gateway token, for the gateway (mode 0600); default
 *                           ci/gateway-tokens in the state directory. A directory outside the state directory has to exist
 *    --ci-gateway-user NAME cluster: the user the gateway runs as, who is given that file; default the account of the hub
 *    --ci-deploy-machines A,B   cluster: names or machine ids of approved machines whose gateway token may also deploy
 *                           (scope "build,deploy" in the hash file), repeatable; default none: every machine may only build
 *    --no-ci                machine: do not ask the cluster for the CI configuration (<mcp dir>/ci)
 *    --runner SPEC          cluster: a CI solution (any number, repeatable) whose build runner an approved machine can set up by itself
 *                           (RunnerConfig): name=NAME,url=URL,token-file=FILE,labels=A;B,machines=X;Y. NAME is what the runner setup on the
 *                           machine looks for (forgejo, jenkins, ...); token-file holds the registration token or secret on its first
 *                           line (mode 0600); labels are what the runner registers with, for example gucef-macos:host; machines are the
 *                           names or machine ids of approved machines that get it, * is every approved machine, none by default
 *    --no-runner            machine: do not ask the cluster for the runner configuration (<mcp dir>/runner)
 *    --no-llm               machine: do not ask the cluster for the LLM servers (<mcp dir>/lab/endpoints and llm-api-key)
 *    --no-enroll            cluster: hand out no pairing codes to the update service of machines; machine: do not ask for one
 *    --enroll-window SECONDS  cluster: how long a pairing code is valid, default 120
 *    --patch-service PATH   machine: the program GUPPatchingService whose pairing with the hub is kept up to date; the enrollment
 *                           only happens while it is there; default /opt/gup-patching/current/bin/GUPPatchingService
 *    --patch-config FILE    machine: the settings file of that program; default /etc/gup-patching/GUPPatchingService.json
 *    --patch-systemctl PATH, --patch-unit NAME   machine: after a pairing "PATH restart NAME" makes the running update service read its
 *                           settings; default /usr/bin/systemctl and gup-patching.service (empty PATH: not done)
 *    --web and its options, the user commands of the website: see gucefLabLink_WebCommands.h
 *    --no-patch, --patch-... and the commands of the fleet (--fleet-...): see gucefLabLink_FleetCommands.h
 */
struct SOptions
{
    SSettings settings;
    CORE::CString::StringVector ranges;
    CORE::CString role;
    CORE::CString command;
    CORE::CString commandArgument;
    SFleetCommandOptions fleet;
    bool help;

    SOptions( void ) : settings(), ranges(), role(), command(), commandArgument(), fleet(), help( false ) {}
};

/*-------------------------------------------------------------------------*/

/**
 *  One CI solution of --runner: name=NAME,url=URL,token-file=FILE,labels=A;B[,machines=X;Y][,os=A;B][,arch=A;B] (the pairs are
 *  separated by commas, the items by semicolons; without machines, os and arch every approved machine gets it; {os} and {arch}
 *  in a label become the os and arch of the machine)
 */
static bool
ParseRunnerSpec( const CORE::CString& spec, SRunnerSettings& runner, CORE::CString& problem )
{GUCEF_TRACE;

    runner = SRunnerSettings();
    CORE::CString::StringVector pairs = spec.ParseElements( ',', false );
    for ( size_t p=0; p<pairs.size(); ++p )
    {
        const CORE::CString pair = StripText( pairs[ p ] );
        if ( pair.IsNULLOrEmpty() )
            continue;
        const Int32 equals = pair.HasChar( '=', 0, true );
        if ( equals <= 0 )
        {
            problem = "expected name=...,url=...,token-file=...,labels=A;B[,machines=X;Y][,os=A;B][,arch=A;B]";
            return false;
        }
        const CORE::CString key = pair.SubstrFromRange( 0, (UInt32) equals );
        const CORE::CString value = pair.CutChars( (UInt32) equals + 1, true );
        if ( key == "name" ) runner.name = value;
        else if ( key == "url" ) runner.url = value;
        else if ( key == "token-file" ) runner.tokenFile = value;
        else if ( key == "labels" || key == "machines" || key == "os" || key == "arch" )
        {
            CORE::CString::StringVector items = value.ParseElements( ';', false );
            for ( size_t i=0; i<items.size(); ++i )
            {
                const CORE::CString item = StripText( items[ i ] );
                if ( item.IsNULLOrEmpty() )
                    continue;
                if ( key == "labels" )
                    runner.labels.push_back( item );
                else if ( key == "os" )
                    runner.operatingSystems.insert( item.Lowercase() );
                else if ( key == "arch" )
                    runner.architectures.insert( item.Lowercase() );
                else
                    runner.machines.insert( item );
            }
        }
        else
        {
            problem = "unknown setting " + key;
            return false;
        }
    }
    if ( !CGrantHub::IsRunnerName( runner.name ) )
    {
        problem = "name=NAME is needed: 1 to 32 letters, digits, - and _";
        return false;
    }
    if ( runner.url.IsNULLOrEmpty() || runner.tokenFile.IsNULLOrEmpty() )
    {
        problem = "url=URL and token-file=FILE are needed";
        return false;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

static bool
ParseOptions( int argc, char* argv[], SOptions& options )
{
    for ( int i=1; i<argc; ++i )
    {
        CORE::CString arg = argv[ i ];
        CORE::CString value;
        const char* equals = ::strchr( argv[ i ], '=' );
        if ( arg.Length() > 2 && 0 == ::strncmp( argv[ i ], "--", 2 ) && GUCEF_NULL != equals )
        {
            value = equals + 1;
            arg = CORE::CString( argv[ i ], (UInt32) ( equals - argv[ i ] ) );
        }
        const bool flag = arg == "--init" || arg == "--list" || arg == "--no-mdns" || arg == "--no-broadcast" || arg == "--permanent" || arg == "--no-report" || arg == "--no-ci" || arg == "--no-enroll" || arg == "--no-runner" || arg == "--no-llm" ||
                          arg == "--help" || arg == "--console" || CWebCommands::IsFlag( arg ) || CFleetCommands::IsFlag( arg );
        if ( !flag && value.IsNULLOrEmpty() )
        {
            if ( i+1 >= argc )
                return false;
            value = argv[ ++i ];
        }

        SSettings& s = options.settings;
        if ( arg == "--init" || arg == "--list" ) options.command = arg;
        else if ( arg == "--set-secret" || arg == "--approve" || arg == "--revoke" ) { options.command = arg; options.commandArgument = value; }
        else if ( arg == "--role" ) options.role = value;
        else if ( arg == "--state-dir" ) s.stateDir = value;
        else if ( arg == "--allow" ) options.ranges.push_back( value );
        else if ( arg == "--cluster-name" ) s.clusterName = value;
        else if ( arg == "--machine-name" ) s.machineName = value;
        else if ( arg == "--lab-port" ) s.labPort = (UInt16) CORE::StringToUInt32( value );
        else if ( arg == "--access-port" ) s.accessPort = (UInt16) CORE::StringToUInt32( value );
        else if ( arg == "--no-mdns" ) s.useMdns = false;
        else if ( arg == "--no-broadcast" ) s.useBroadcast = false;
        else if ( arg == "--broadcast-port" ) s.broadcastPort = (UInt16) CORE::StringToUInt32( value );
        else if ( arg == "--join-command" ) s.joinCommand = value;
        else if ( arg == "--k3s-bin" ) s.k3sBin = value;
        else if ( arg == "--mcp-dir" ) s.mcpDir = value;
        else if ( arg == "--join-script" ) { s.joinScript = value; s.join = true; }
        else if ( arg == "--permanent" ) s.ephemeral = false;
        else if ( arg == "--node-marker" ) s.nodeMarkerFile = value;
        else if ( arg == "--claude-user" ) s.claudeUser = value;
        else if ( arg == "--claude-command" ) s.claudeCommand = value;
        else if ( arg == "--claude-home" ) s.claudeHome = value;
        else if ( arg == "--local-node" ) s.localMcpNode = value;
        else if ( arg == "--refresh" ) s.refreshIntervalInSecs = CORE::StringToUInt32( value, 600 );
        else if ( arg == "--retry" ) s.retryIntervalInSecs = CORE::StringToUInt32( value, 30 );
        else if ( arg == "--db" ) s.dbType = value;
        else if ( arg == "--db-dir" ) s.dbDirectory = value;
        else if ( arg == "--db-host" ) s.dbHost = value;
        else if ( arg == "--db-port" ) s.dbPort = (UInt16) CORE::StringToUInt32( value );
        else if ( arg == "--db-name" ) s.dbName = value;
        else if ( arg == "--db-user" ) s.dbUser = value;
        else if ( arg == "--db-ssl-mode" ) s.dbSslMode = value;
        else if ( arg == "--db-schema" ) s.dbSchema = value;
        else if ( arg == "--db-password-file" ) s.dbPasswordFile = value;
        else if ( arg == "--history-days" ) s.eventRetentionInDays = CORE::StringToUInt32( value, 30 );
        else if ( arg == "--history-max" ) s.maxStoredEvents = CORE::StringToUInt32( value, 20000 );
        else if ( arg == "--no-report" ) s.report = false;
        else if ( arg == "--report-interval" ) s.reportIntervalInSecs = CORE::StringToUInt32( value, 20 );
        else if ( arg == "--ci-registry" ) s.ciRegistryFile = value;
        else if ( arg == "--ci-gateway-url" ) s.ciGatewayUrl = value;
        else if ( arg == "--ci-gateway-tokens" ) s.ciGatewayTokensFile = value;
        else if ( arg == "--ci-gateway-user" ) s.ciGatewayUser = value;
        else if ( arg == "--ci-deploy-machines" )
        {
            CORE::CString::StringVector machines = value.ParseElements( ',', false );
            for ( size_t m=0; m<machines.size(); ++m )
            {
                const CORE::CString machine = StripText( machines[ m ] );
                if ( !machine.IsNULLOrEmpty() )
                    s.ciDeployMachines.insert( machine );
            }
        }
        else if ( arg == "--runner" )
        {
            SRunnerSettings runner;
            CORE::CString problem;
            if ( !ParseRunnerSpec( value, runner, problem ) )
            {
                fprintf( stderr, "ERROR: --runner %s: %s\n", value.C_String(), problem.C_String() );
                return false;
            }
            for ( size_t r=0; r<s.runners.size(); ++r )
            {
                if ( s.runners[ r ].name == runner.name )
                {
                    fprintf( stderr, "ERROR: --runner %s: there is a runner of that name already\n", runner.name.C_String() );
                    return false;
                }
            }
            s.runners.push_back( runner );
        }
        else if ( arg == "--no-runner" ) s.runner = false;
        else if ( arg == "--no-llm" ) s.llm = false;
        else if ( arg == "--no-ci" ) s.ci = false;
        else if ( arg == "--no-enroll" ) { s.enroll.grant = false; s.enroll.enabled = false; }
        else if ( arg == "--patch-service" ) s.enroll.serviceCommand = value;
        else if ( arg == "--patch-config" ) s.enroll.serviceConfig = value;
        else if ( arg == "--patch-systemctl" ) s.enroll.restartCommand = value;
        else if ( arg == "--patch-unit" ) s.enroll.restartUnit = value;
        else if ( arg == "--enroll-window" ) s.enroll.windowSeconds = CORE::StringToUInt32( value, 120 );
        else if ( CWebCommands::ParseOption( arg, value, s.web, options.command, options.commandArgument ) ) continue;
        else if ( CFleetCommands::ParseOption( arg, value, s.patch, options.fleet, options.command, options.commandArgument ) ) continue;
        else if ( arg == "--help" ) options.help = true;
        else if ( arg == "--console" ) continue;     // read by the entry point of the framework
        else return false;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

static void
PrintUsage( void )
{
    fprintf( stdout, "gucefLabLink: links the machines of a home network to its k3s cluster.\n"
                     "Commands: --init, --set-secret SECRET, --approve NAME|ID, --revoke NAME|ID, --list.\n"
                     "Service: --role cluster|machine, --state-dir DIR, --allow CIDR (repeatable), --cluster-name NAME, --lab-port N,\n"
                     "  --access-port N, --no-mdns, --no-broadcast, --broadcast-port N, --join-command PATH, --k3s-bin PATH, --mcp-dir DIR,\n"
                     "  --machine-name NAME, --join-script PATH, --permanent, --node-marker PATH, --claude-user NAME, --claude-command PATH, --claude-home DIR,\n"
                     "  --local-node NAME, --refresh SECONDS, --retry SECONDS, --no-report, --report-interval SECONDS,\n"
                     "  --db vfstables|postgresql|none, --db-dir DIR, --db-host HOST, --db-port N, --db-name NAME, --db-user NAME, --db-ssl-mode MODE,\n"
                     "  --db-schema NAME, --db-password-file PATH, --history-days N, --history-max N,\n"
                     "  --ci-registry FILE, --ci-gateway-url URL, --ci-gateway-tokens FILE, --ci-gateway-user NAME, --ci-deploy-machines A,B, --no-ci,\n"
                     "  --runner SPEC, --no-runner, --no-llm,\n"
                     "  --no-enroll, --enroll-window SECONDS, --patch-service PATH, --patch-config FILE, --patch-systemctl PATH, --patch-unit NAME\n" );
    fprintf( stdout, "%s", CWebCommands::Usage() );
    fprintf( stdout, "%s", CFleetCommands::Usage() );
}

/*-------------------------------------------------------------------------*/

static CORE::CString
HostName( void )
{
    #if ( GUCEF_PLATFORM == GUCEF_PLATFORM_LINUX ) || ( GUCEF_PLATFORM == GUCEF_PLATFORM_MACOS )
    char name[ 256 ];
    if ( 0 == ::gethostname( name, sizeof( name ) - 1 ) )
    {
        name[ sizeof( name ) - 1 ] = '\0';
        return CORE::CString( name ).Lowercase();
    }
    #endif
    return CORE::GetEnv( "COMPUTERNAME" ).Lowercase();
}

/*-------------------------------------------------------------------------*/

/** Loads a codec plugin next to the program, as a codec plugin (no trial of the other plugin kinds) */
static bool
LoadCodecPlugin( const CORE::CString& moduleName )
{
    CORE::CPluginMetaData metaData;
    metaData.SetFullModulePath( CORE::RelativePath( "$MODULEDIR$" ) );
    metaData.SetModuleFilename( moduleName );
    metaData.SetPluginType( "GucefStandardCodecPlugin" );
    return CORE::CCoreGlobal::Instance()->GetPluginControl().AddPluginMetaData( metaData, "gucefLabLink", true );
}

/*-------------------------------------------------------------------------*/

/** codecspluginMONOCYPHER: the key agreement and ciphers of DRN */
static bool
LoadCryptography( void )
{
    // the build that runs asks for its own flavor first: a failed load is logged as an error, which a command shows as a problem
    #ifdef NDEBUG
    if ( !LoadCodecPlugin( "codecspluginMONOCYPHER" ) )
        LoadCodecPlugin( "codecspluginMONOCYPHER_d" );
    #else
    if ( !LoadCodecPlugin( "codecspluginMONOCYPHER_d" ) )
        LoadCodecPlugin( "codecspluginMONOCYPHER" );
    #endif
    return DRN::CDRNCrypto::IsKeyAgreementAvailable() && DRN::CDRNCrypto::IsCipherAvailable( "xchacha20-poly1305" );
}

/*-------------------------------------------------------------------------*/

/** The approvals command line: --list, --approve, --revoke. @return the exit code */
static int
ChangeApprovals( CStore& store, const SSettings& settings, const CORE::CString& command, const CORE::CString& who )
{
    CORE::CString problem;
    GUCEF::vector< SApproval > approvals;
    if ( !store.LoadApprovals( approvals, problem ) )
    {
        fprintf( stderr, "gucefLabLink: %s\n", problem.C_String() );
        return 1;
    }
    CCiGatewayTokens ciTokens( store, settings.ciGatewayTokensFile, settings.ciGatewayUser );
    // without the option the command line keeps the scopes of the hash file; the service applies its own within a minute
    if ( !settings.ciDeployMachines.empty() )
        ciTokens.SetDeployMachines( settings.ciDeployMachines );
    if ( command == "--list" )
    {
        // the machines that have a gateway token of the CI get "ci-token" after their id, "ci-deploy" when it may also deploy
        CCiGatewayTokens::TTokenMap tokens;
        if ( !ciTokens.Load( tokens, problem ) )
            fprintf( stderr, "gucefLabLink: the gateway tokens of the CI cannot be read: %s\n", problem.C_String() );
        CCiGatewayTokens::TScopeMap scopes;
        if ( !ciTokens.LoadScopes( scopes, problem ) )
            fprintf( stderr, "gucefLabLink: the scopes of the CI gateway tokens cannot be read: %s\n", problem.C_String() );
        if ( approvals.empty() )
            fprintf( stdout, "No machine asked for access.\n" );
        for ( size_t i=0; i<approvals.size(); ++i )
        {
            const bool hasToken = tokens.find( approvals[ i ].machineId ) != tokens.end();
            CCiGatewayTokens::TScopeMap::const_iterator scope = scopes.find( approvals[ i ].machineId );
            const bool mayDeploy = hasToken && scope != scopes.end() && (*scope).second.HasSubstr( CCiGatewayTokens::ScopeDeploy ) >= 0;
            fprintf( stdout, "%-9s %-24s %-16s %-8s %s%s%s\n", approvals[ i ].state.C_String(), approvals[ i ].name.C_String(),
                     approvals[ i ].address.C_String(), approvals[ i ].os.C_String(), approvals[ i ].machineId.C_String(),
                     hasToken ? " ci-token" : "", mayDeploy ? " ci-deploy" : "" );
        }
        return 0;
    }

    UInt32 matches = 0;
    CORE::CString::StringVector matchedIds;
    for ( size_t i=0; i<approvals.size(); ++i )
    {
        if ( approvals[ i ].name != who && approvals[ i ].machineId != who )
            continue;
        ++matches;
        matchedIds.push_back( approvals[ i ].machineId );
        if ( command == "--approve" )
            approvals[ i ].state = AccessApproved;
        else
        {
            approvals[ i ].state = AccessRefused;
            approvals[ i ].token.Clear();
        }
    }
    if ( 0 == matches )
    {
        fprintf( stderr, "gucefLabLink: no machine \"%s\" asked for access (see --list)\n", who.C_String() );
        return 1;
    }
    if ( matches > 1 && command == "--approve" )
    {
        fprintf( stderr, "gucefLabLink: %u machines are called \"%s\": approve one by its id (see --list)\n", matches, who.C_String() );
        return 1;
    }
    if ( !store.SaveApprovals( approvals, problem ) )
    {
        fprintf( stderr, "gucefLabLink: %s\n", problem.C_String() );
        return 1;
    }
    fprintf( stdout, "%s %s. It is told on its next request.\n", who.C_String(), command == "--approve" ? "is approved" : "is refused from now on" );
    if ( command == "--revoke" )
    {
        // its gateway token of the CI goes with it, so the gateway refuses it as well
        UInt32 removed = 0;
        if ( !ciTokens.Remove( matchedIds, removed, problem ) )
        {
            fprintf( stderr, "gucefLabLink: the CI gateway token cannot be removed: %s (the service removes it within a minute)\n", problem.C_String() );
            return 1;
        }
        if ( removed > 0 )
            fprintf( stdout, "Its CI gateway token is removed.\n" );
    }
    return 0;
}

/*-------------------------------------------------------------------------*/

/** SIGTERM and SIGINT: only the async-signal-safe stop request */
static void
StopSignalHandler( int signal )
{
    CORE::CGUCEFApplication::RequestStopFromSignal( signal );
}

/*-------------------------------------------------------------------------*/

/** The options of the configuration file alone: settings the option parser knows, no commands */
static bool
ParseFileOptions( CServiceHost& host, CORE::CString& problem )
{GUCEF_TRACE;

    SOptions fileOptions;
    if ( ParseOptions( host.GetFileArgc(), host.GetFileArgv(), fileOptions ) && fileOptions.command.IsNULLOrEmpty() && !fileOptions.help )
        return true;
    problem = "the configuration file " + host.GetConfigFile() + " holds an option that is not known, has no value, or is a command";
    return false;
}

/*-------------------------------------------------------------------------*/

/** The end of a command: one that failed shows the last lines of its log. @return exitCode */
static int
FinishCommand( CServiceHost& host, int exitCode )
{GUCEF_TRACE;

    if ( 0 != exitCode )
        host.PrintCommandLogTail( 50 );
    return exitCode;
}

/*-------------------------------------------------------------------------*/

/*
 *      Application entry point
 *      Windows: the service gucefLabLink (infra/k3s/lablink/install.ps1), running once its role has started;
 *      --console runs it in a console. Linux: a plain program, which systemd runs as the service gucef-lablink.
 */
#if ( GUCEF_PLATFORM == GUCEF_PLATFORM_MSWIN )
  /* started by the service control manager: the entry point registered its status handle */
  #define GUCEF_LABLINK_IS_WINDOWS_SERVICE    ( GUCEF_NULL != g_win32ServiceStatusHandle )
GUCEF_OSSERVICEMAIN_BEGIN_EX( "gucefLabLink", GUCEF_OSSERVICE_OPTION_REPORT_RUNNING_LATER )
#else
  #define GUCEF_LABLINK_IS_WINDOWS_SERVICE    ( false )
GUCEF_OSMAIN_BEGIN
#endif
{GUCEF_TRACE;

    GUCEF_OSMAIN_SIGNAL_HANDLER( StopSignalHandler );

    // the options of the configuration file, then those of the command line (see gucefLabLink_ServiceHost.h)
    CServiceHost host( GUCEF_LABLINK_IS_WINDOWS_SERVICE );
    SOptions options;
    ApplyPlatformDefaults( options.settings );
    CORE::CString optionsProblem;
    const bool optionsValid = host.Prepare( argc, argv ) && ParseFileOptions( host, optionsProblem ) && ParseOptions( host.GetArgc(), host.GetArgv(), options );
    host.StartLogging( options.settings.stateDir );

    // a command (--list, --approve, ...) logs to a file and keeps the console for its answer; when it fails the last lines of that log are shown
    const bool isCommand = optionsValid && !options.help && !options.command.IsNULLOrEmpty();
    if ( isCommand )
        host.StartCommandLogging( options.settings.stateDir );

    // a service writes its log to standard error, which systemd keeps in the journal
    if ( CORE::GetEnv( "GUCEF_CONSOLE_LOGGER" ).IsNULLOrEmpty() )
        CORE::GUCEFSetEnv( "GUCEF_CONSOLE_LOGGER", "stderr" );
    CORE::CPlatformNativeConsoleLogger console;
    const bool consoleLogged = host.UsesConsoleLog() && !isCommand;
    if ( consoleLogged )
        CORE::CCoreGlobal::Instance()->GetLogManager().AddLogger( console.GetLogger() );
    CORE::CCoreGlobal::Instance()->GetLogManager().FlushBootstrapLogEntriesToLogs();

    if ( !optionsValid || options.help )
    {
        if ( !host.GetProblem().IsNULLOrEmpty() || !optionsProblem.IsNULLOrEmpty() )
        {
            const CORE::CString why = host.GetProblem().IsNULLOrEmpty() ? optionsProblem : host.GetProblem();
            fprintf( stderr, "gucefLabLink: %s\n", why.C_String() );
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, "gucefLabLink: " << why );
        }
        PrintUsage();
        CServiceHost::PrintUsage();
        return options.help ? 0 : 2;
    }
    CORE::CString problem;
    if ( !options.settings.allowedRanges.Set( options.ranges, problem ) )
    {
        fprintf( stderr, "gucefLabLink: %s\n", problem.C_String() );
        return FinishCommand( host, 2 );
    }
    if ( options.settings.clusterName.IsNULLOrEmpty() )
        options.settings.clusterName = HostName();

    CStore store( options.settings.stateDir );
    COM::CComGlobal::Instance();
    DRN::CDRNGlobal::Instance();
    if ( !LoadCryptography() )
    {
        fprintf( stderr, "gucefLabLink: the cryptography of DRN is not available: codecspluginMONOCYPHER is missing\n" );
        return FinishCommand( host, 3 );
    }

    // the commands
    if ( options.command == "--init" )
    {
        CORE::CString secret;
        if ( !store.ReadSecret( secret, problem ) )
        {
            secret = MakeLabSecret();
            if ( secret.IsNULLOrEmpty() || !store.WriteSecret( secret, problem ) )
            {
                fprintf( stderr, "gucefLabLink: cannot make the lab secret: %s\n", problem.C_String() );
                return FinishCommand( host, 1 );
            }
        }
        fprintf( stdout, "The lab secret, for the machines that link without approval:\n\n  %s\n\n"
                         "On such a machine: sudo gucefLabLink --set-secret <secret>\n", secret.C_String() );
        return FinishCommand( host, 0 );
    }
    if ( options.command == "--set-secret" )
    {
        if ( StripText( options.commandArgument ).Length() < 32 || !store.WriteSecret( options.commandArgument, problem ) )
        {
            fprintf( stderr, "gucefLabLink: %s\n", problem.IsNULLOrEmpty() ? "that is not a lab secret" : problem.C_String() );
            return FinishCommand( host, 1 );
        }
        fprintf( stdout, "The lab secret is kept in %s.\n", store.GetPath( "secret" ).C_String() );
        return FinishCommand( host, 0 );
    }
    if ( options.command == "--approve" || options.command == "--revoke" || options.command == "--list" )
        return FinishCommand( host, ChangeApprovals( store, options.settings, options.command, options.commandArgument ) );
    if ( CWebCommands::IsCommand( options.command ) )
        return FinishCommand( host, CWebCommands::Run( store, options.settings.web, options.command, options.commandArgument, options.role ) );
    if ( CFleetCommands::IsCommand( options.command ) )
    {
        // the lines go to the terminal only: the answer to --fleet-pair holds the code of the window, which is never logged
        CORE::CString::StringVector lines;
        const int fleetExitCode = CFleetCommands::Run( store, options.fleet, options.command, options.commandArgument, lines );
        CORE::CStandardOutputWriter out;
        if ( out.Start() )
        {
            for ( size_t i=0; i<lines.size(); ++i )
                out.WriteLine( lines[ i ] );
            out.Stop( true );
        }
        return FinishCommand( host, fleetExitCode );
    }

    // the service
    CORE::CString role = options.role;
    if ( role.IsNULLOrEmpty() )
        role = DefaultRole();
    #if ( GUCEF_PLATFORM == GUCEF_PLATFORM_MSWIN )
    if ( GUCEF_LABLINK_IS_WINDOWS_SERVICE )
        Win32ReportStatus( SERVICE_START_PENDING );     // the start goes on: the role starts
    #endif
    int exitCode = 0;
    CClusterRole* cluster = GUCEF_NULL;
    CMachineRole* machine = GUCEF_NULL;
    if ( role == "cluster" )
    {
        cluster = GUCEF_NEW CClusterRole( options.settings, store );
        if ( !cluster->Start( problem ) )
            exitCode = 4;
    }
    else
    if ( role == "machine" )
    {
        machine = GUCEF_NEW CMachineRole( options.settings, store );
        if ( !machine->Start( problem ) )
            exitCode = 4;
    }
    else
    {
        problem = "the role is cluster or machine, not " + role;
        exitCode = 2;
    }

    #if ( GUCEF_PLATFORM == GUCEF_PLATFORM_MSWIN )
    // GUCEF_OSSERVICE_OPTION_REPORT_RUNNING_LATER: the service runs once its role has started
    if ( 0 == exitCode && GUCEF_LABLINK_IS_WINDOWS_SERVICE )
        Win32ReportStatus( SERVICE_RUNNING );
    #endif
    if ( 0 == exitCode )
    {
        CORE::PulseGeneratorPtr pulseGenerator = CORE::CCoreGlobal::Instance()->GetPulseGenerator();
        while ( !CORE::CGUCEFApplication::IsStopRequestedFromSignal() )
        {
            pulseGenerator->ForceDirectPulse();
            if ( GUCEF_NULL != machine )
                machine->Update();
            if ( GUCEF_NULL != cluster )
                cluster->Update();
            MT::ThreadDelay( 10 );
        }
        GUCEF_SYSTEM_LOG( CORE::LOGLEVEL_NORMAL, "gucefLabLink: Stopping" );
    }
    else
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, "gucefLabLink: " << problem );
    }

    GUCEF_DELETE cluster;
    GUCEF_DELETE machine;
    CORE::CCoreGlobal::Instance()->GetLogManager().FlushLogs();
    if ( consoleLogged )
        CORE::CCoreGlobal::Instance()->GetLogManager().RemoveLogger( console.GetLogger() );
    return exitCode;
}
#if ( GUCEF_PLATFORM == GUCEF_PLATFORM_MSWIN )
GUCEF_OSSERVICEMAIN_END
#else
GUCEF_OSMAIN_END
#endif

/*-------------------------------------------------------------------------*/
