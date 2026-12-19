/*
 *  AssetToolsMcp: the asset tools as an MCP server over stdio, on a local asset store service or a remote one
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

#include "gucef_essentials.h"
#include "CDynamicBuffer.h"
#include "CFileAccess.h"
#include "CPluginControl.h"
#include "CConfigStore.h"
#include "CStdLogger.h"
#include "CObserver.h"
#include "dvcppfileutils.h"
#include "dvcppstringutils.h"
#include "DVCPPOSWRAP.h"
#include "gucefCORE_CCoreGlobal.h"
#include "CGUCEFApplication.h"
#include "gucefCORE_CPlatformNativeConsoleLogger.h"
#include "gucefCORE_CStandardOutputWriter.h"
#include "CDStoreCodecRegistry.h"
#include "gucefCORE_CTEventHandlerFunctor.h"
#include "gucefCORE_CServiceStopSignals.h"
#include "CTimer.h"
#include "CLogManager.h"
#include "gucefVFS_CVfsGlobal.h"
#include "gucefVFS_CVFS.h"
#include "gucefCOM_CComGlobal.h"
#include "gucefCOM_CMcpServer.h"
#include "gucefCOM_CMcpServerSettings.h"
#include "gucefCOM_CJsonRpcEndpoint.h"
#include "gucefCOM_CMcpTransportSetup.h"
#include "gucefWEB_CWebGlobal.h"
#include "gucefASSETSTORE_CAssetStoreGlobal.h"
#include "gucefASSETSTORE_CAssetStoreServiceConfig.h"
#include "gucefASSETSTORE_CAssetToolSet.h"
#include "gucefASSETSTORE_CAssetToolSetSettings.h"
#include "gucefASSETSTORE_CAssetToolsProfile.h"
#include "gucefASSETSTORE_CAssetToolsAuditAnnotator.h"
#include "gucefASSETSTORE_CRemoteAssetStoreService.h"
#include "gucefASSETSTORE_CRemoteAssetStoreServiceSettings.h"
#include "gucefASSETSTORE_CAssetStoreServiceKeeper.h"
#include "gucefAUTH_CFileCredentialStore.h"
#include "gucefAUTH_CSecretString.h"
#include "AssetStoreConverterHook_CPipelineConverterHook.h"
#include "AssetStoreConverterHook_CConverterHookSettings.h"
#include "AssetStoreConverterHook_CPipelineOperationSettings.h"
#include "AssetStoreConverterHook_CWorkbenchProcessRenderHook.h"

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

namespace {

/** The service of the remote mode is found on the local network instead of at an address */
const char* const RemoteLan = "lan";
const char* const DefaultCredentialsSlot = "assettools-mcp";
const char* const DefaultServiceName = "gucef.assetstore";
const char* const DefaultSessionName = "assetstore";
const UInt32 DefaultPairingPort = 47401;
const int ExitNotPaired = 8;

/** The options of the command line */
struct SOptions
{
    COM::CMcpTransportSetup transportSetup;     /**< --mcp-config and --mcp-transport */
    CORE::CString configFile;
    CORE::CString bootstrapFile;    /**< the plugins of the local mode; empty: the one next to the program */
    CORE::CString logFile;
    CORE::CString profile;
    CORE::CString remote;           /**< host:port of the session listener of the service, or "lan" */
    CORE::CString dataDir;          /**< the state of the remote mode: the credential store of the device */
    AUTH::CSecretString pairCode;
    CORE::CString pairingEndpoint;  /**< host:port of the pairing listener; default the host of remote on port 47401 */
    CORE::CString deviceName;
    bool pairOnly;
    bool help;

    SOptions( void ) : configFile(), bootstrapFile(), logFile(), profile(), remote(), dataDir(), pairCode(), pairingEndpoint(), deviceName(), pairOnly( false ), help( false ) {}
};

/** "tcp://host:port" or "host:port" as "host:port" */
CORE::CString
WithoutScheme( const CORE::CString& endpoint )
{GUCEF_TRACE;

    CORE::CString text = endpoint.Trim( true ).Trim( false );
    if ( 0 == text.HasSubstr( "tcp://" ) )
        text = text.SubstrToIndex( 6, false );
    while ( text.Length() > 0 && '/' == text[ text.Length() - 1 ] )
        text = text.CutChars( 1, false );
    return text;
}

bool
ParseOptions( int argc, char** argv, SOptions& options )
{GUCEF_TRACE;

    for ( int i=1; i<argc; ++i )
    {
        const CORE::CString argument = argv[ i ];
        if ( "--help" == argument || "-h" == argument )
            options.help = true;
        else
        if ( COM::CMcpTransportSetup::IsOption( argument ) && i + 1 < argc )
        {
            CORE::CString problem;
            if ( !options.transportSetup.ConsumeArgument( argument, argv[ ++i ], problem ) )
                return false;
        }
        else
        if ( "--config" == argument && i + 1 < argc )
            options.configFile = argv[ ++i ];
        else
        if ( "--bootstrap" == argument && i + 1 < argc )
            options.bootstrapFile = argv[ ++i ];
        else
        if ( "--log-file" == argument && i + 1 < argc )
            options.logFile = argv[ ++i ];
        else
        if ( "--mcp-profile" == argument && i + 1 < argc )
        {
            options.profile = argv[ ++i ];
            if ( !ASSETSTORE::CAssetToolsProfile::IsKnown( options.profile ) )
                return false;
        }
        else
        if ( "--remote" == argument && i + 1 < argc )
            options.remote = WithoutScheme( argv[ ++i ] );
        else
        if ( "--data-dir" == argument && i + 1 < argc )
            options.dataDir = argv[ ++i ];
        else
        if ( "--pair-code" == argument && i + 1 < argc )
            options.pairCode = AUTH::CSecretString( CORE::CString( argv[ ++i ] ) );
        else
        if ( "--pairing-endpoint" == argument && i + 1 < argc )
            options.pairingEndpoint = WithoutScheme( argv[ ++i ] );
        else
        if ( "--device-name" == argument && i + 1 < argc )
            options.deviceName = argv[ ++i ];
        else
        if ( "--pair-only" == argument )
            options.pairOnly = true;
        else
            return false;
    }
    if ( options.help )
        return true;
    const bool remote = !options.remote.IsNULLOrEmpty();
    // the remote mode keeps its state in the data folder; its pairing options mean nothing without it
    if ( remote && options.dataDir.IsNULLOrEmpty() )
        return false;
    // the bootstrap file names the plugins of the local service
    if ( remote && !options.bootstrapFile.IsNULLOrEmpty() )
        return false;
    if ( !remote && ( options.pairOnly || !options.pairCode.IsEmpty() || !options.pairingEndpoint.IsNULLOrEmpty() || !options.deviceName.IsNULLOrEmpty() || !options.dataDir.IsNULLOrEmpty() ) )
        return false;
    if ( options.pairOnly && options.pairCode.IsEmpty() )
        return false;
    if ( options.configFile.IsNULLOrEmpty() )
        options.configFile = CORE::GetEnv( "GUCEF_ASSETTOOLS_CONFIG" );
    // the local mode needs the settings of its service, the remote mode has usable defaults
    return remote || !options.configFile.IsNULLOrEmpty();
}

/** Loads a plugin of the folder of the program, the debug name first in a debug build */
bool
LoadPlugin( const CORE::CString& pluginName )
{GUCEF_TRACE;

    #ifdef GUCEF_DEBUG_MODE
    const CORE::CString firstPath = "$MODULEDIR$/" + pluginName + "_d";
    const CORE::CString secondPath = "$MODULEDIR$/" + pluginName;
    #else
    const CORE::CString firstPath = "$MODULEDIR$/" + pluginName;
    const CORE::CString secondPath = "$MODULEDIR$/" + pluginName + "_d";
    #endif
    CORE::CPluginControl& pluginControl = CORE::CCoreGlobal::Instance()->GetPluginControl();
    return pluginControl.AddPluginFromDir( firstPath, "AssetToolsMcp", true ) || pluginControl.AddPluginFromDir( secondPath, "AssetToolsMcp", true );
}

bool
EnsureJsonCodec( void )
{GUCEF_TRACE;

    CORE::CDStoreCodecRegistry::TDStoreCodecPtr codec;
    if ( CORE::CCoreGlobal::Instance()->GetDStoreCodecRegistry().TryLookup( "json", codec, false ) )
        return true;
    LoadPlugin( "dstorepluginJSONPARSER" );
    return CORE::CCoreGlobal::Instance()->GetDStoreCodecRegistry().TryLookup( "json", codec, false );
}

/** The bootstrap file of the local mode: the one given, else AssetToolsMcp_bootstrap.ini next to the program (in a debug
 *  build AssetToolsMcp_bootstrap_d.ini first). Empty when there is none */
CORE::CString
FindBootstrapFile( const CORE::CString& given )
{GUCEF_TRACE;

    if ( !given.IsNULLOrEmpty() )
    {
        const CORE::CString path = CORE::RelativePath( given );
        return CORE::FileExists( path ) ? path : CORE::CString::Empty;
    }
    #ifdef GUCEF_DEBUG_MODE
    static const char* names[] = { "AssetToolsMcp_bootstrap_d.ini", "AssetToolsMcp_bootstrap.ini" };
    #else
    static const char* names[] = { "AssetToolsMcp_bootstrap.ini" };
    #endif
    for ( size_t i=0; i<sizeof( names ) / sizeof( names[ 0 ] ); ++i )
    {
        const CORE::CString path = CORE::CombinePath( CORE::ModuleDir(), names[ i ] );
        if ( CORE::FileExists( path ) )
            return path;
    }
    return CORE::CString::Empty;
}

/**
 *  Loads the plugins of the bootstrap file through the config store, as every GUCEF application does: the groups in the
 *  order of the file, a plugin with "LoadFailAllowed"="false" that does not load fails the whole. Without a bootstrap
 *  file (and none asked for) only the plugins the settings name are loaded
 */
bool
LoadBootstrap( const CORE::CString& given, CORE::CString& problem )
{GUCEF_TRACE;

    const CORE::CString bootstrapPath = FindBootstrapFile( given );
    if ( bootstrapPath.IsNULLOrEmpty() )
    {
        if ( !given.IsNULLOrEmpty() )
        {
            problem = "the bootstrap file " + given + " does not exist";
            return false;
        }
        GUCEF_LOG( CORE::LOGLEVEL_IMPORTANT, "AssetToolsMcp: There is no AssetToolsMcp_bootstrap.ini next to the program: only the plugins the settings name are loaded" );
        return true;
    }
    CORE::CConfigStore& configStore = CORE::CCoreGlobal::Instance()->GetConfigStore();
    configStore.SetBootstrapConfigFile( bootstrapPath );
    if ( !configStore.LoadConfig() )
    {
        problem = "the bootstrap file " + bootstrapPath + " cannot be loaded, or a plugin it requires did not load (see the log)";
        return false;
    }
    GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "AssetToolsMcp: the plugins of " << bootstrapPath << " are loaded" );
    return true;
}

/** Whether a plugin of this name (or its debug name) is in a group of the plugin control already */
bool
IsPluginKnown( const CORE::CString& pluginName )
{GUCEF_TRACE;

    CORE::CPluginControl& pluginControl = CORE::CCoreGlobal::Instance()->GetPluginControl();
    CORE::CString::StringSet groups;
    pluginControl.GetAvailablePluginGroups( groups );
    for ( CORE::CString::StringSet::const_iterator g = groups.begin(); g != groups.end(); ++g )
    {
        CORE::CString::StringSet modules;
        pluginControl.GetAvailablePluginsForGroup( (*g), modules );
        if ( modules.find( pluginName ) != modules.end() || modules.find( pluginName + "_d" ) != modules.end() )
            return true;
    }
    return false;
}

/**
 *  The settings file: a JSON object with the sections below, nothing else. The sections of the local service (AssetStoreService,
 *  ConverterHook, PipelineOperations, RenderHook) are refused in the remote mode, and RemoteAssetStore outside it. No file in the remote
 *  mode: the defaults
 */
bool
ReadSettingsFile( const CORE::CString& path, bool remote, CORE::CDataNode& settings, CORE::CString& problem )
{GUCEF_TRACE;

    if ( remote && path.IsNULLOrEmpty() )
    {
        settings = CORE::CDataNode( "settings", GUCEF_DATATYPE_OBJECT );
        return true;
    }
    CORE::CDynamicBuffer content;
    if ( !CORE::FileExists( path ) || !content.LoadContentFromFile( path, 0, 4194304 ) )
    {
        problem = "the settings file " + path + " cannot be read";
        return false;
    }
    CORE::CString text;
    text.Set( (const char*) content.GetConstBufferPtr(), content.GetDataSize() );
    if ( !COM::CJsonRpcEndpoint::ParseJsonText( text, settings ) || GUCEF_DATATYPE_OBJECT != settings.GetNodeType() )
    {
        problem = "the settings file " + path + " is no JSON object";
        return false;
    }
    static const char* common[] = { "Plugins", "AssetToolSet", "McpServer" };
    static const char* local[] = { "AssetStoreService", "ConverterHook", "PipelineOperations", "RenderHook" };
    static const char* remoteOnly[] = { "RemoteAssetStore" };
    CORE::CDataNode::const_iterator i = settings.ConstBegin();
    while ( i != settings.ConstEnd() )
    {
        const CORE::CString& name = (*i)->GetName();
        bool isCommon = false;
        bool isLocal = false;
        bool isRemote = false;
        for ( UInt32 k=0; k<sizeof( common ) / sizeof( common[ 0 ] ); ++k )
            isCommon = isCommon || name == common[ k ];
        for ( UInt32 k=0; k<sizeof( local ) / sizeof( local[ 0 ] ); ++k )
            isLocal = isLocal || name == local[ k ];
        for ( UInt32 k=0; k<sizeof( remoteOnly ) / sizeof( remoteOnly[ 0 ] ); ++k )
            isRemote = isRemote || name == remoteOnly[ k ];
        if ( !isCommon && !isLocal && !isRemote )
        {
            problem = "the settings file has the unknown section \"" + name + "\"";
            return false;
        }
        if ( remote && isLocal )
        {
            problem = "the section \"" + name + "\" configures the local service; with --remote the service of the server does that";
            return false;
        }
        if ( !remote && isRemote )
        {
            problem = "the section \"" + name + "\" is for the remote mode (--remote)";
            return false;
        }
        ++i;
    }
    if ( settings.GetAttCount() > 0 )
    {
        problem = "the settings file has members outside its sections";
        return false;
    }
    return true;
}

/** Mounts the folder of every root that has one, where the tools and the converter expect it; the mount names are kept */
bool
MountRoots( const ASSETSTORE::TAssetToolRootVector& roots, CORE::CString::StringVector& mounted, CORE::CString& problem )
{GUCEF_TRACE;

    VFS::CVFS& vfs = VFS::CVfsGlobal::Instance()->GetVfs();
    for ( size_t i=0; i<roots.size(); ++i )
    {
        const ASSETSTORE::CAssetToolRoot& root = roots[ i ];
        if ( root.diskPath.IsNULLOrEmpty() )
            continue;
        const CORE::CString name = "assettools-root-" + root.id;
        bool already = false;
        for ( size_t m=0; m<mounted.size(); ++m )
            already = already || mounted[ m ] == name;
        if ( already )
            continue;
        CORE::CreateDirs( root.diskPath );
        const bool writable = root.AllowsWrites() || ASSETSTORE::CAssetToolRoot::KindIntermediate == root.kind ||
                              ASSETSTORE::CAssetToolRoot::KindOutput == root.kind || ASSETSTORE::CAssetToolRoot::KindWork == root.kind;
        if ( !vfs.AddRoot( root.diskPath, name, writable, false, root.vfsPath ) )
        {
            problem = "the folder of the root " + root.id + " cannot be mounted";
            return false;
        }
        mounted.push_back( name );
    }
    return true;
}

/**
 *  Ends the main loop of the application when the server asks to stop (stdin closed) or a stop signal came. The stop
 *  of the application takes the mounts and the plugins away, so the server, the tools and the service close before it:
 *  the service saves its state and closes its database. That happens on a pulse of its own, not inside a call of the
 *  server
 */
class CShutdownListener : public CORE::CObserver
{
    public:

    CShutdownListener( COM::CMcpServer& server, ASSETSTORE::CAssetStoreServiceKeeper& keeper, ASSETSTORE::CAssetToolSet& toolSet,
                       ASSETSTORE::CIAssetStoreService& service, ASSETSTORECONVERTER::CWorkbenchProcessRenderHook* renderHook )
        : CORE::CObserver()
        , m_server( server )
        , m_keeper( keeper )
        , m_toolSet( toolSet )
        , m_service( service )
        , m_renderHook( renderHook )
        , m_signals( CORE::CCoreGlobal::Instance()->GetPulseGenerator() )
        , m_timer( CORE::CCoreGlobal::Instance()->GetPulseGenerator(), 10 )
        , m_requested( false )
        , m_closed( false )
    {
        typedef CORE::CTEventHandlerFunctor< CShutdownListener > TEventCallback;
        TEventCallback onShutdownRequested( this, &CShutdownListener::OnStopRequested );
        SubscribeTo( &server, COM::CMcpServer::ShutdownRequestedEvent, onShutdownRequested );
        TEventCallback onStopSignal( this, &CShutdownListener::OnStopRequested );
        SubscribeTo( &m_signals, CORE::CServiceStopSignals::StopRequestedEvent, onStopSignal );
        TEventCallback onTimer( this, &CShutdownListener::OnTimer );
        SubscribeTo( &m_timer, CORE::CTimer::TimerUpdateEvent, onTimer );
    }

    virtual ~CShutdownListener() GUCEF_VIRTUAL_OVERRIDE
    {
        m_timer.SetEnabled( false );
        UnsubscribeAllFromObserver();
    }

    void OnStopRequested( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData )
    {GUCEF_TRACE;

        if ( m_requested )
            return;
        m_requested = true;
        GUCEF_SYSTEM_LOG( CORE::LOGLEVEL_NORMAL, "AssetToolsMcp: Stopping" );
        m_timer.SetEnabled( true );
    }

    private:

    void OnTimer( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData )
    {GUCEF_TRACE;

        if ( !m_requested || m_closed )
            return;
        m_closed = true;
        m_timer.SetEnabled( false );
        // a capture that runs is ended first: the calls that wait for it are what the server waits for
        if ( GUCEF_NULL != m_renderHook )
            m_renderHook->RequestStop();
        m_server.Stop( true );
        m_keeper.Stop();
        m_toolSet.Unregister( 5000 );
        m_service.Close();
        CORE::CCoreGlobal::Instance()->GetApplication().Stop();
    }

    COM::CMcpServer& m_server;
    ASSETSTORE::CAssetStoreServiceKeeper& m_keeper;
    ASSETSTORE::CAssetToolSet& m_toolSet;
    ASSETSTORE::CIAssetStoreService& m_service;
    ASSETSTORECONVERTER::CWorkbenchProcessRenderHook* m_renderHook;
    CORE::CServiceStopSignals m_signals;
    CORE::CTimer m_timer;
    bool m_requested;
    bool m_closed;
};

void
PrintUsage( void )
{GUCEF_TRACE;

    GUCEF_SYSTEM_LOG( CORE::LOGLEVEL_NORMAL, "AssetToolsMcp: the asset tools as an MCP server over stdio. Options: --config FILE (or "
                                             "GUCEF_ASSETTOOLS_CONFIG), --log-file FILE, --mcp-profile find|rig|anim|publish|workflow|full (the tool profile; "
                                             "default that of the exposure file), --bootstrap FILE (the plugins of the local mode; default "
                                             "AssetToolsMcp_bootstrap.ini next to the program), --help. The settings file is a JSON object with the "
                                             "sections Plugins (names of further plugins next to the program), AssetToolSet, AssetStoreService, "
                                             "ConverterHook, PipelineOperations, RenderHook and McpServer. RenderHook configures the contact sheets of render_sheet "
                                             "(workbench: the AssetWorkbench executable, by default the one next to this program; directory: the captures, by default "
                                             "$CACHEDIR$/AssetToolsMcp/captures; captureTimeoutMs, maxCacheBytes, ...). "
                                             "Remote mode, the tools on the asset store service of a server: --remote HOST:PORT|lan (its session "
                                             "listener, or found on the local network) --data-dir DIR (the credential store of this device in DIR/credentials) "
                                             "[--pair-code CODE] (pairs first when this device is not paired: the code of a pairing window of the server, "
                                             "AssetStoreService --admin pair-open --kind relay --roles owner,mcp) [--pairing-endpoint HOST:PORT] (default the host "
                                             "of --remote on port 47401) [--device-name NAME] [--pair-only] (pair, also again, and exit: 0 paired, 8 not); "
                                             "--config is optional then, its sections Plugins, AssetToolSet, McpServer and RemoteAssetStore (the settings of "
                                             "the remote service: endpoint, credentialsDirectory, credentialsKeyFile, credentialsSlot, reconnectBaseMs, "
                                             "reconnectMaxMs, lanDiscovery, ...). The service is opened again by itself while it cannot be reached or "
                                             "refuses the link. Exit codes: 0 after the input ended, 2 bad "
                                             "options, 3 no JSON codec, a plugin of the bootstrap file or settings refused, 4 the service or the transport did not start, 8 the pairing of "
                                             "--pair-only did not work" );
    GUCEF_SYSTEM_LOG( CORE::LOGLEVEL_NORMAL, "In place of stdio:\n" + COM::CMcpTransportSetup::GetUsage() );
}

/** SIGTERM and SIGINT: only noted, the program closes what it has before it stops the application */
void
StopSignalHandler( int signal )
{
    CORE::CServiceStopSignals::NoteSignal( signal );
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

/*
 *      Application entry point
 */
GUCEF_OSMAIN_BEGIN
{GUCEF_TRACE;

    GUCEF_OSMAIN_SIGNAL_HANDLER( StopSignalHandler );

    SOptions options;
    const bool optionsValid = ParseOptions( argc, argv, options );

    // standard output belongs to the protocol: the claim makes the console logger write to standard error
    CORE::CStandardOutputWriter::ClaimExclusive();
    CORE::CPlatformNativeConsoleLogger console;
    CORE::CCoreGlobal::Instance()->GetLogManager().AddLogger( console.GetLogger() );
    CORE::CStandardOutputWriter::ReleaseClaim();
    CORE::CFileAccess* logFile = GUCEF_NULL;
    CORE::CStdLogger* fileLogger = GUCEF_NULL;
    if ( !options.logFile.IsNULLOrEmpty() )
    {
        logFile = GUCEF_NEW CORE::CFileAccess( options.logFile, "w" );
        fileLogger = GUCEF_NEW CORE::CStdLogger( *logFile );
        CORE::CCoreGlobal::Instance()->GetLogManager().AddLogger( fileLogger );
    }
    CORE::CCoreGlobal::Instance()->GetLogManager().FlushBootstrapLogEntriesToLogs();

    // the systems whose plugins the bootstrap file loads
    if ( optionsValid && !options.help && options.remote.IsNULLOrEmpty() )
    {
        COM::CComGlobal::Instance();
        VFS::CVfsGlobal::Instance();
        ASSETSTORE::CAssetStoreGlobal::Instance();
    }

    int exitCode = 0;
    CORE::CDataNode settings;
    CORE::CString problem;
    if ( !optionsValid || options.help )
    {
        PrintUsage();
        exitCode = options.help ? 0 : 2;
    }
    else
    if ( options.remote.IsNULLOrEmpty() && !LoadBootstrap( options.bootstrapFile, problem ) )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, "AssetToolsMcp: " << problem );
        exitCode = 3;
    }
    else
    if ( !EnsureJsonCodec() )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, "AssetToolsMcp: The JSON codec plugin dstorepluginJSONPARSER is not available" );
        exitCode = 3;
    }
    else
    if ( !ReadSettingsFile( options.configFile, !options.remote.IsNULLOrEmpty(), settings, problem ) )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, "AssetToolsMcp: " << problem );
        exitCode = 3;
    }
    else
    {
        COM::CComGlobal::Instance();
        ASSETSTORE::CAssetStoreGlobal::Instance();
        CORE::CDataNodeSerializableSettings serializerSettings;

        // the plugins the settings name
        CORE::CString::StringVector plugins;
        settings.GetValuesOfChildByName( "Plugins", plugins );
        for ( size_t p=0; p<plugins.size(); ++p )
            if ( !IsPluginKnown( plugins[ p ] ) && !LoadPlugin( plugins[ p ] ) )
                GUCEF_WARNING_LOG( CORE::LOGLEVEL_IMPORTANT, "AssetToolsMcp: The plugin " << plugins[ p ] << " was not loaded" );

        // the settings of every part, the tool set strictly
        ASSETSTORE::CAssetToolSetSettings toolSetSettings;
        const CORE::CDataNode* toolSetNode = settings.FindChild( "AssetToolSet" );
        ASSETSTORECONVERTER::CConverterHookSettings hookSettings;
        const CORE::CDataNode* hookNode = settings.FindChild( "ConverterHook" );
        ASSETSTORECONVERTER::CPipelineOperationSettings operationSettings;
        const CORE::CDataNode* operationNode = settings.FindChild( "PipelineOperations" );
        ASSETSTORE::CAssetStoreServiceConfig serviceConfig;
        const CORE::CDataNode* serviceNode = settings.FindChild( "AssetStoreService" );
        COM::CMcpServerSettings serverSettings;
        serverSettings.serverName = "gucef-asset-tools";
        const CORE::CDataNode* serverNode = settings.FindChild( "McpServer" );
        const bool remote = !options.remote.IsNULLOrEmpty();
        ASSETSTORE::CRemoteAssetStoreServiceSettings remoteSettings;
        CORE::CDataNode remoteNode( "RemoteAssetStore", GUCEF_DATATYPE_OBJECT );
        bool settingsValid = true;
        if ( GUCEF_NULL != toolSetNode && !toolSetSettings.LoadStrict( *toolSetNode, problem ) )
            settingsValid = false;
        if ( !options.profile.IsNULLOrEmpty() )
            toolSetSettings.profile = options.profile;
        if ( settingsValid && GUCEF_NULL != hookNode && !hookSettings.Deserialize( *hookNode, serializerSettings ) )
        {
            problem = "the section ConverterHook is refused";
            settingsValid = false;
        }
        if ( settingsValid && GUCEF_NULL != operationNode && ( !operationSettings.Deserialize( *operationNode, serializerSettings ) || !operationSettings.IsValid( problem ) ) )
        {
            if ( problem.IsNULLOrEmpty() )
                problem = "the section PipelineOperations is refused";
            settingsValid = false;
        }
        if ( settingsValid && GUCEF_NULL != serviceNode && !serviceConfig.Deserialize( *serviceNode, serializerSettings ) )
        {
            problem = "the section AssetStoreService is refused";
            settingsValid = false;
        }
        if ( settingsValid && GUCEF_NULL != serverNode && !serverSettings.LoadConfig( *serverNode ) )
        {
            problem = "the section McpServer is refused";
            settingsValid = false;
        }
        ASSETSTORECONVERTER::CCaptureSettings captureSettings;
        const CORE::CDataNode* captureNode = settings.FindChild( "RenderHook" );
        if ( settingsValid && GUCEF_NULL != captureNode && !captureSettings.LoadStrict( *captureNode, problem ) )
            settingsValid = false;
        if ( captureSettings.directory.IsNULLOrEmpty() )
            captureSettings.directory = "$CACHEDIR$/AssetToolsMcp/captures";
        if ( settingsValid && remote )
        {
            // the settings of the remote service: the section, with the defaults of this program for what it leaves out and the command line over both
            const CORE::CDataNode* section = settings.FindChild( "RemoteAssetStore" );
            if ( GUCEF_NULL != section )
                remoteNode.Copy( *section );
            remoteNode.SetName( "RemoteAssetStore" );
            if ( RemoteLan == options.remote )
            {
                remoteNode.SetAttribute( "endpoint", CORE::CString::Empty );
                remoteNode.SetAttribute( "lanDiscovery", true );
            }
            else
                remoteNode.SetAttribute( "endpoint", "tcp://" + options.remote );
            if ( remoteNode.GetAttributeValueOrChildValueByName( "credentialsDirectory" ).AsString().IsNULLOrEmpty() )
                remoteNode.SetAttribute( "credentialsDirectory", CORE::CombinePath( options.dataDir, "credentials" ) );
            if ( remoteNode.GetAttributeValueOrChildValueByName( "credentialsSlot" ).AsString().IsNULLOrEmpty() )
                remoteNode.SetAttribute( "credentialsSlot", DefaultCredentialsSlot );
            if ( remoteNode.GetAttributeValueOrChildValueByName( "clientKind" ).AsString().IsNULLOrEmpty() )
                remoteNode.SetAttribute( "clientKind", "mcp" );
            // the keeper opens the service on a thread of the pool and a stop waits for that: the connection keeps trying by itself after
            // the wait of Open(), so a short wait is enough
            if ( remoteNode.GetAttributeValueOrChildValueByName( "connectTimeoutMs" ).AsString().IsNULLOrEmpty() )
                remoteNode.SetAttribute( "connectTimeoutMs", (UInt32) 3000 );
            if ( !remoteSettings.LoadConfig( remoteNode ) )
            {
                problem = "the section RemoteAssetStore is refused (see the log)";
                settingsValid = false;
            }
        }

        CORE::CString::StringVector mounts;
        ASSETSTORECONVERTER::CPipelineConverterHook* hook = GUCEF_NULL;
        ASSETSTORECONVERTER::CWorkbenchProcessRenderHook* renderHook = GUCEF_NULL;
        AUTH::CFileCredentialStore* credentialStore = GUCEF_NULL;
        ASSETSTORE::TAssetStoreServicePtr service;
        if ( !settingsValid )
        {
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, "AssetToolsMcp: The settings are refused: " << problem );
            exitCode = 3;
        }
        else
        if ( !MountRoots( toolSetSettings.roots, mounts, problem ) || !MountRoots( operationSettings.roots, mounts, problem ) )
        {
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, "AssetToolsMcp: " << problem );
            exitCode = 4;
        }
        else
        if ( remote && !LoadPlugin( "codecspluginMONOCYPHER" ) )
        {
            // the device key, its signatures and the encryption of the links to the service come from this plugin
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, "AssetToolsMcp: The codec plugin codecspluginMONOCYPHER is not available; the remote mode needs it" );
            exitCode = 3;
        }
        else
        if ( remote )
        {
            // contact sheets of the server above the size of an image are scaled down here, which takes an image codec
            if ( !options.pairOnly && !IsPluginKnown( "imgpluginFreeImage" ) && !LoadPlugin( "imgpluginFreeImage" ) )
                GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "AssetToolsMcp: no image codec plugin: a sheet above the size of an image is rendered again with smaller tiles" );

            // this device: paired once with a code of the owner, then known by the credentials in the data folder (the key of the service pinned in them)
            CORE::CreateDirs( remoteSettings.credentialsDirectory );
            credentialStore = GUCEF_NEW AUTH::CFileCredentialStore( remoteSettings.credentialsDirectory );
            if ( !remoteSettings.credentialsKeyFile.IsNULLOrEmpty() )
                credentialStore->SetKeyFile( remoteSettings.credentialsKeyFile );
            CORE::CString deviceId;
            const bool paired = ASSETSTORE::CRemoteAssetStoreService::HasDeviceCredentials( *credentialStore, remoteSettings.credentialsSlot, deviceId );
            if ( options.pairOnly || ( !paired && !options.pairCode.IsEmpty() ) )
            {
                CORE::CString pairingEndpoint;
                if ( !options.pairingEndpoint.IsNULLOrEmpty() )
                    pairingEndpoint = "tcp://" + options.pairingEndpoint;
                else
                if ( RemoteLan != options.remote )
                {
                    const Int32 colon = options.remote.HasChar( ':', false );
                    pairingEndpoint = "tcp://" + ( colon > 0 ? options.remote.SubstrToIndex( (UInt32) colon, true ) : options.remote ) + ":" + CORE::ToString( DefaultPairingPort );
                }
                CORE::CString deviceName = options.deviceName;
                if ( deviceName.IsNULLOrEmpty() )
                {
                    deviceName = "AssetToolsMcp on " + CORE::GetHostname();
                    if ( deviceName.Length() > 64 )
                        deviceName = deviceName.SubstrToIndex( 64, true );
                }
                GUCEF_LOG( CORE::LOGLEVEL_IMPORTANT, "AssetToolsMcp: pairing this device as \"" << deviceName << "\" with " <<
                           ( pairingEndpoint.IsNULLOrEmpty() ? CORE::CString( "the service found on the local network" ) : pairingEndpoint ) );
                CORE::CString fingerprint;
                CORE::CString pairingError;
                const bool pairedNow = ASSETSTORE::CRemoteAssetStoreService::PairDevice( pairingEndpoint, options.pairCode, DefaultServiceName, DefaultSessionName,
                                                                                        deviceName, remoteSettings.clientKind, remoteSettings.lanDiscovery,
                                                                                        remoteSettings.lanServiceType, *credentialStore, remoteSettings.credentialsSlot,
                                                                                        fingerprint, pairingError );
                options.pairCode.Clear();
                if ( pairedNow )
                {
                    GUCEF_LOG( CORE::LOGLEVEL_IMPORTANT, "AssetToolsMcp: this device is paired (device key " << fingerprint << ")" );
                }
                else
                {
                    GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, "AssetToolsMcp: the pairing did not work: " << pairingError );
                }
                if ( options.pairOnly )
                    exitCode = pairedNow ? 0 : ExitNotPaired;
            }
            else
            if ( !paired )
            {
                GUCEF_WARNING_LOG( CORE::LOGLEVEL_IMPORTANT, "AssetToolsMcp: this device is not paired with the asset store service: start it once with --pair-code "
                                   "(or run --pair-only); until then the tools answer that the service is unavailable, and the credentials are looked for again" );
            }
            else
            if ( !options.pairCode.IsEmpty() )
            {
                GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "AssetToolsMcp: this device is paired already (device " << deviceId << "); --pair-code is not used (--pair-only pairs again)" );
                options.pairCode.Clear();
            }
            // the store was for the pairing: the service opens one of its own; nothing keeps the codecs of the store until the plugins unload
            GUCEF_DELETE credentialStore;
            credentialStore = GUCEF_NULL;
            if ( !options.pairOnly )
            {
                serviceConfig = ASSETSTORE::CAssetStoreServiceConfig();
                serviceConfig.implementationId = ASSETSTORE::CAssetStoreServiceConfig::RemoteImplementationId;
                serviceConfig.implementationSettings = remoteNode;
                CORE::CString serviceError;
                service = ASSETSTORE::CAssetStoreGlobal::Instance()->CreateService( serviceConfig, serviceError );
                if ( service.IsNULL() )
                {
                    GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, "AssetToolsMcp: The remote asset store service cannot be made: " << serviceError );
                    exitCode = 4;
                }
                else
                {
                    // the keeper opens it once the server runs, on a thread of the pool: the protocol answers at once, the tools answer that the
                    // service is unavailable until it is connected
                    GUCEF_LOG( CORE::LOGLEVEL_IMPORTANT, "AssetToolsMcp: connecting to the asset store service" << ( RemoteLan == options.remote ? CORE::CString( " on the local network" ) : " at " + options.remote ) );
                }
            }
        }
        else
        {
            // the service of this process with the converter pipeline as its converter
            hook = GUCEF_NEW ASSETSTORECONVERTER::CPipelineConverterHook( hookSettings );
            hook->SetOperationSettings( operationSettings );
            serviceConfig.implementationId = ASSETSTORE::CAssetStoreServiceConfig::LocalImplementationId;
            serviceConfig.converterHook = hook;
            // contact sheets of the assets, made by the workbench as a child process when there is one
            renderHook = GUCEF_NEW ASSETSTORECONVERTER::CWorkbenchProcessRenderHook();
            CORE::CString renderProblem;
            if ( renderHook->Initialize( captureSettings, renderProblem ) )
            {
                renderHook->SetConverterRoots( operationSettings.roots );
                serviceConfig.renderHook = renderHook;
            }
            else
            {
                GUCEF_LOG( CORE::LOGLEVEL_IMPORTANT, "AssetToolsMcp: No contact sheets: " << renderProblem );
                GUCEF_DELETE renderHook;
                renderHook = GUCEF_NULL;
            }
            CORE::CString serviceError;
            service = ASSETSTORE::CAssetStoreGlobal::Instance()->CreateService( serviceConfig, serviceError );
            if ( service.IsNULL() || ASSETSTORE::ASSETSTORE_STATUS_OK != service->Open() )
            {
                GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, "AssetToolsMcp: The asset store service did not open: " <<
                                 ( service.IsNULL() ? serviceError : service->GetStatusMessage() ) );
                exitCode = 4;
                if ( !service.IsNULL() )
                    service->Close();
                service.Unlink();
            }
            if ( GUCEF_NULL != renderHook && !service.IsNULL() )
                renderHook->SetService( service.GetPointerAlways() );
        }

        if ( !service.IsNULL() && 0 == exitCode )
        {
            // gucefWEB registers the Streamable HTTP transport in the transport factory of gucefCOM
            if ( options.transportSetup.HasAny() )
                WEB::CWebGlobal::Instance();

            COM::CMcpServer server;
            server.SetSettings( serverSettings );
            COM::CMcpImplementationInfo info;
            info.name = serverSettings.serverName;
            info.title = "GUCEF asset tools";
            info.version = "0.1.0";
            server.SetServerInfo( info );

            ASSETSTORE::CAssetToolSet toolSet( service, toolSetSettings );
            CORE::CString registerError;
            COM::CIMcpTransportPtr transport = COM::CComGlobal::Instance()->GetMcpTransportFactory().Create( "stdio" );
            CORE::CDataNode transportConfig( GUCEF_DATATYPE_OBJECT );
            transportConfig.SetAttribute( "type", CORE::CVariant( "stdio" ) );
            if ( !toolSet.RegisterInto( server, registerError ) )
            {
                GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, "AssetToolsMcp: The asset tools were not registered: " << registerError );
                exitCode = 4;
            }
            else
            if ( options.transportSetup.HasAny() ? !options.transportSetup.Apply( server, registerError )
                                                 : ( transport.IsNULL() || !transport->LoadConfig( transportConfig ) || !server.AddTransport( transport ) ) )
            {
                GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, "AssetToolsMcp: The transports cannot be made " << registerError );
                exitCode = 4;
            }
            else
            {
                // the audit of the requests, with the client name and the facts the tools noted
                ASSETSTORE::CAssetToolsAuditAnnotator audit( toolSet.GetContext(), ASSETSTORE::CAssetToolsAuditAnnotator::HostStandalone );
                if ( !toolSetSettings.auditFile.IsNULLOrEmpty() )
                {
                    if ( audit.GetLog().OpenRollingFile( toolSetSettings.auditFile, 16777216, 8 ) )
                        audit.Attach( server );
                    else
                        GUCEF_WARNING_LOG( CORE::LOGLEVEL_IMPORTANT, "AssetToolsMcp: The audit file cannot be opened; the requests are not audited" );
                }
                // the remote service is kept usable without a person: opened again while it is not, with a backoff
                ASSETSTORE::CAssetStoreServiceKeeper keeper( service, server.GetPulseGenerator(), remoteSettings.reconnectBaseMs, remoteSettings.reconnectMaxMs );
                if ( remote )
                    keeper.Start();
                CShutdownListener shutdownListener( server, keeper, toolSet, *service, renderHook );
                if ( server.Start() )
                {
                    exitCode = CORE::CCoreGlobal::Instance()->GetApplication().main( argc, argv, true );
                    server.Stop( true );
                }
                else
                {
                    GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, "AssetToolsMcp: The stdio transport did not start" );
                    exitCode = 4;
                }
                keeper.Stop();
            }
            if ( GUCEF_NULL != renderHook )
                renderHook->RequestStop();
            toolSet.Unregister( 5000 );
        }
        if ( GUCEF_NULL != renderHook )
            renderHook->Shutdown();
        if ( !service.IsNULL() )
        {
            service->Close();
            service.Unlink();
        }
        GUCEF_DELETE renderHook;
        GUCEF_DELETE hook;
        GUCEF_DELETE credentialStore;
        VFS::CVFS& vfs = VFS::CVfsGlobal::Instance()->GetVfs();
        for ( size_t m=0; m<mounts.size(); ++m )
            vfs.UnmountArchiveByName( mounts[ m ] );
    }

    // The plugins go here, in order, while everything they use is alive: the paths that never ran the application (help,
    // a refused setting) leave them loaded, and unloading left to the exit handlers releases providers such as an asset
    // cooker after their code is gone
    CORE::CCoreGlobal::Instance()->GetPluginControl().UnloadAll();

    CORE::CLogStreamScope::FlushLogs();
    if ( GUCEF_NULL != fileLogger )
    {
        CORE::CCoreGlobal::Instance()->GetLogManager().RemoveLogger( fileLogger );
        GUCEF_DELETE fileLogger;
        GUCEF_DELETE logFile;
    }
    return exitCode;
}
GUCEF_OSMAIN_END

/*-------------------------------------------------------------------------*/
