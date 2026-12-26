/*
 *  AssetWorkbenchLib: the MCP host of a workbench that runs without a window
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

#ifndef GUCEF_CORE_CSTANDARDOUTPUTWRITER_H
#include "gucefCORE_CStandardOutputWriter.h"
#define GUCEF_CORE_CSTANDARDOUTPUTWRITER_H
#endif /* GUCEF_CORE_CSTANDARDOUTPUTWRITER_H ? */

#ifndef GUCEF_CORE_CLONEABLES_H
#include "cloneables.h"
#define GUCEF_CORE_CLONEABLES_H
#endif /* GUCEF_CORE_CLONEABLES_H ? */

#ifndef GUCEF_COM_CJSONRPCENDPOINT_H
#include "gucefCOM_CJsonRpcEndpoint.h"
#define GUCEF_COM_CJSONRPCENDPOINT_H
#endif /* GUCEF_COM_CJSONRPCENDPOINT_H ? */

#ifndef ASSETWORKBENCHLIB_CASSETSOURCESPANE_H
#include "AssetWorkbenchLib_CAssetSourcesPane.h"
#define ASSETWORKBENCHLIB_CASSETSOURCESPANE_H
#endif /* ASSETWORKBENCHLIB_CASSETSOURCESPANE_H ? */

#ifndef ASSETWORKBENCHLIB_CWORKBENCHSHELL_H
#include "AssetWorkbenchLib_CWorkbenchShell.h"
#define ASSETWORKBENCHLIB_CWORKBENCHSHELL_H
#endif /* ASSETWORKBENCHLIB_CWORKBENCHSHELL_H ? */

#ifndef ASSETWORKBENCHLIB_CWORKBENCHAUTOMATION_H
#include "AssetWorkbenchLib_CWorkbenchAutomation.h"
#define ASSETWORKBENCHLIB_CWORKBENCHAUTOMATION_H
#endif /* ASSETWORKBENCHLIB_CWORKBENCHAUTOMATION_H ? */

#ifndef ASSETWORKBENCHLIB_CWORKBENCHAUTOMATIONINBOX_H
#include "AssetWorkbenchLib_CWorkbenchAutomationInbox.h"
#define ASSETWORKBENCHLIB_CWORKBENCHAUTOMATIONINBOX_H
#endif /* ASSETWORKBENCHLIB_CWORKBENCHAUTOMATIONINBOX_H ? */

#ifndef ASSETWORKBENCHLIB_CWORKBENCHTOOLCATALOGUE_H
#include "AssetWorkbenchLib_CWorkbenchToolCatalogue.h"
#define ASSETWORKBENCHLIB_CWORKBENCHTOOLCATALOGUE_H
#endif /* ASSETWORKBENCHLIB_CWORKBENCHTOOLCATALOGUE_H ? */

#ifndef ASSETWORKBENCHLIB_CWORKBENCHSTATEFOLDER_H
#include "AssetWorkbenchLib_CWorkbenchStateFolder.h"
#define ASSETWORKBENCHLIB_CWORKBENCHSTATEFOLDER_H
#endif /* ASSETWORKBENCHLIB_CWORKBENCHSTATEFOLDER_H ? */


#ifndef ASSETWORKBENCHLIB_CPHOTOBOOTHFILES_H
#include "AssetWorkbenchLib_CPhotoboothFiles.h"
#define ASSETWORKBENCHLIB_CPHOTOBOOTHFILES_H
#endif /* ASSETWORKBENCHLIB_CPHOTOBOOTHFILES_H ? */

#ifndef GUCEF_COM_CMCPTCPTRANSPORT_H
#include "gucefCOM_CMcpTcpTransport.h"
#define GUCEF_COM_CMCPTCPTRANSPORT_H
#endif /* GUCEF_COM_CMCPTCPTRANSPORT_H ? */

#ifndef GUCEF_WEB_CMCPHTTPTRANSPORTSETTINGS_H
#include "gucefWEB_CMcpHttpTransportSettings.h"
#define GUCEF_WEB_CMCPHTTPTRANSPORTSETTINGS_H
#endif /* GUCEF_WEB_CMCPHTTPTRANSPORTSETTINGS_H ? */

#ifndef GUCEF_ASSETSTORE_CASSETTOOLSPROFILE_H
#include "gucefASSETSTORE_CAssetToolsProfile.h"
#define GUCEF_ASSETSTORE_CASSETTOOLSPROFILE_H
#endif /* GUCEF_ASSETSTORE_CASSETTOOLSPROFILE_H ? */

#include "AssetWorkbenchLib_CWorkbenchHeadlessHost.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETWORKBENCH {

/*-------------------------------------------------------------------------//
//                                                                         //
//      GLOBAL VARS                                                        //
//                                                                         //
//-------------------------------------------------------------------------*/

const CORE::CString CWorkbenchHeadlessHost::TransportStdio = "stdio";
const CORE::CString CWorkbenchHeadlessHost::TransportTcp = "tcp";
const CORE::CString CWorkbenchHeadlessHost::TransportHttps = "https";
const CORE::CString CWorkbenchHeadlessHost::EndpointFileName = "mcp-endpoint.json";

namespace {

const char* const LoopbackBindAddress = "127.0.0.1";

/** Whether the text is an IPv4 address in dotted form */
bool
IsDottedIPv4( const CORE::CString& text )
{GUCEF_TRACE;

    const CORE::CString::StringVector parts = text.ParseElements( '.', true );
    if ( 4 != parts.size() )
        return false;
    for ( size_t i=0; i<parts.size(); ++i )
    {
        if ( parts[ i ].IsNULLOrEmpty() || parts[ i ].Length() > 3 )
            return false;
        for ( UInt32 c=0; c<parts[ i ].Length(); ++c )
            if ( parts[ i ][ c ] < '0' || parts[ i ][ c ] > '9' )
                return false;
        if ( CORE::StringToUInt32( parts[ i ], 256 ) > 255 )
            return false;
    }
    return true;
}

/** Whether the text can be the host of a URL and of a Host field: a name or IPv4 address without port, user or path */
bool
IsHostName( const CORE::CString& text )
{GUCEF_TRACE;

    const UInt32 bytes = text.ByteSize() > 0 ? text.ByteSize() - 1 : 0;
    if ( 0 == bytes || bytes > 253 )
        return false;
    for ( UInt32 i=0; i<bytes; ++i )
    {
        const char c = text.C_String()[ i ];
        if ( !( ( c >= 'a' && c <= 'z' ) || ( c >= 'A' && c <= 'Z' ) || ( c >= '0' && c <= '9' ) || '.' == c || '-' == c || '_' == c ) )
            return false;
    }
    return true;
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CWorkbenchHeadlessHost::SSettings::SSettings( void )
    : transport( TransportStdio )
    , port( 0 )
    , tokenFile()
    , tlsCertificateFile()
    , tlsKeyFile()
    , tlsCaFile()
    , bindAddress()
    , allowedHosts()
    , stateDir( "$APPDATADIR$/AssetWorkbench/headless" )
    , groups()
    , profile()
    , tools()
    , remoteStore( false )
    , idlePulseHz( 10 )
    , activePulseIntervalMs( 4 )
    , idleAfterMs( 2000 )
{GUCEF_TRACE;

    groups.insert( CWorkbenchToolCatalogue::GroupSession );
    groups.insert( CWorkbenchToolCatalogue::GroupRig );
    groups.insert( CWorkbenchToolCatalogue::GroupAnim );
}

/*-------------------------------------------------------------------------*/

bool
CWorkbenchHeadlessHost::ParseTransport( const CORE::CString& spec, CORE::CString& transport, UInt16& port )
{GUCEF_TRACE;

    port = 0;
    if ( TransportStdio == spec || TransportTcp == spec || TransportHttps == spec )
    {
        transport = spec;
        return true;
    }
    const CORE::CString name = 0 == spec.HasSubstr( TransportHttps + ":", true ) ? TransportHttps : TransportTcp;
    if ( 0 != spec.HasSubstr( name + ":", true ) )
        return false;
    const CORE::CString number = spec.CutChars( name.Length() + 1, true );
    if ( number.IsNULLOrEmpty() || number.Length() > 5 )
        return false;
    for ( UInt32 i=0; i<number.Length(); ++i )
        if ( number[ i ] < '0' || number[ i ] > '9' )
            return false;
    const UInt32 value = CORE::StringToUInt32( number, 70000 );
    if ( value > 65535 )
        return false;
    transport = name;
    port = (UInt16) value;
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CWorkbenchHeadlessHost::CheckTransportSettings( const SSettings& settings, CORE::CString& problem )
{GUCEF_TRACE;

    const bool https = TransportHttps == settings.transport;
    if ( !https && TransportTcp != settings.transport && TransportStdio != settings.transport )
    {
        problem = "the transport " + settings.transport + " is not stdio, tcp or https";
        return false;
    }
    if ( !https )
    {
        if ( !settings.tlsCertificateFile.IsNULLOrEmpty() || !settings.tlsKeyFile.IsNULLOrEmpty() || !settings.tlsCaFile.IsNULLOrEmpty() ||
             !settings.bindAddress.IsNULLOrEmpty() || !settings.allowedHosts.empty() )
        {
            problem = "the TLS files, the bind address and the allowed hosts go with --mcp https only: stdio and tcp never leave this computer";
            return false;
        }
        return true;
    }
    if ( settings.tlsCertificateFile.IsNULLOrEmpty() || settings.tlsKeyFile.IsNULLOrEmpty() )
    {
        problem = "--mcp https needs the certificate and the private key (--mcp-tls-cert and --mcp-tls-key): it is not served without TLS";
        return false;
    }
    const CORE::CString bind = settings.bindAddress.IsNULLOrEmpty() ? CORE::CString( LoopbackBindAddress ) : settings.bindAddress;
    if ( !IsDottedIPv4( bind ) )
    {
        problem = "the bind address \"" + bind + "\" is not an IPv4 address";
        return false;
    }
    for ( size_t i=0; i<settings.allowedHosts.size(); ++i )
    {
        if ( !IsHostName( settings.allowedHosts[ i ] ) )
        {
            problem = "\"" + settings.allowedHosts[ i ] + "\" is not a host name: a name or IPv4 address without port or path";
            return false;
        }
    }
    if ( !COM::CMcpTcpTransport::IsLoopbackAddress( bind ) && settings.allowedHosts.empty() )
    {
        problem = "the bind address " + bind + " is not a loopback address: name the host names clients use (--mcp-allowed-host)";
        return false;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CWorkbenchHeadlessHost::ParseGroups( const CORE::CString& list, CORE::CString::StringSet& groups )
{GUCEF_TRACE;

    groups.clear();
    if ( "none" == list )
        return true;
    CORE::CString::StringVector names = list.ParseElements( ',', false );
    for ( size_t i=0; i<names.size(); ++i )
    {
        const CORE::CString name = names[ i ].Trim( true ).Trim( false );
        if ( CWorkbenchToolCatalogue::GroupSession != name && CWorkbenchToolCatalogue::GroupRig != name && CWorkbenchToolCatalogue::GroupAnim != name &&
             CWorkbenchToolCatalogue::GroupPublish != name && ASSETSTORE::CAssetToolsExposure::GroupStore != name && ASSETSTORE::CAssetToolsExposure::GroupCatalog != name &&
             ASSETSTORE::CAssetToolsExposure::GroupConvert != name && ASSETSTORE::CAssetToolsExposure::GroupAuthor != name )
            return false;
        groups.insert( name );
    }
    return true;
}

/*-------------------------------------------------------------------------*/

ASSETSTORE::CAssetToolsExposure
CWorkbenchHeadlessHost::MakeExposure( const CORE::CString::StringSet& groups )
{GUCEF_TRACE;

    ASSETSTORE::CAssetToolsExposure exposure;
    exposure.m_sessionEnabled = groups.count( ASSETSTORE::CAssetToolsExposure::GroupSession ) > 0;
    exposure.m_rigEnabled = groups.count( ASSETSTORE::CAssetToolsExposure::GroupRig ) > 0;
    exposure.m_animEnabled = groups.count( ASSETSTORE::CAssetToolsExposure::GroupAnim ) > 0;
    exposure.m_publishEnabled = groups.count( ASSETSTORE::CAssetToolsExposure::GroupPublish ) > 0;
    exposure.m_storeEnabled = groups.count( ASSETSTORE::CAssetToolsExposure::GroupStore ) > 0;
    exposure.m_catalogEnabled = groups.count( ASSETSTORE::CAssetToolsExposure::GroupCatalog ) > 0;
    exposure.m_convertEnabled = groups.count( ASSETSTORE::CAssetToolsExposure::GroupConvert ) > 0;
    exposure.m_authorEnabled = groups.count( ASSETSTORE::CAssetToolsExposure::GroupAuthor ) > 0;
    exposure.m_origin = "the groups of the command line";
    return exposure;
}

/*-------------------------------------------------------------------------*/

CWorkbenchHeadlessHost::CWorkbenchHeadlessHost( CWorkbenchShell& shell, const SSettings& settings )
    : CORE::CObserver()
    , m_shell( shell )
    , m_settings( settings )
    , m_roots()
    , m_automation( GUCEF_NULL )
    , m_inbox( GUCEF_NULL )
    , m_host( GUCEF_NULL )
    , m_endpointFile()
    , m_started( false )
    , m_shutdownRequested( false )
    , m_active( true )
    , m_lastExecuted( 0 )
    , m_lastActivityMs( 0 )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CWorkbenchHeadlessHost::~CWorkbenchHeadlessHost()
{GUCEF_TRACE;

    Stop();
}

/*-------------------------------------------------------------------------*/

bool
CWorkbenchHeadlessHost::Start( CORE::CString& error )
{GUCEF_TRACE;

    if ( m_started )
        return true;
    if ( !CheckTransportSettings( m_settings, error ) )
        return false;
    const bool tcp = TransportTcp == m_settings.transport;
    const bool https = TransportHttps == m_settings.transport;
    const bool stdio = TransportStdio == m_settings.transport;
    const CORE::CString stateDir = CORE::RelativePath( m_settings.stateDir );
    if ( !stdio && !CORE::DirExists( stateDir ) && !CORE::CreateDirs( stateDir ) )
    {
        error = "the state folder " + stateDir + " cannot be made";
        return false;
    }

    m_automation = GUCEF_NEW CWorkbenchAutomation( m_shell );
    m_inbox = GUCEF_NEW CWorkbenchAutomationInbox( *m_automation );
    CWorkbenchMcpHost::SSettings hostSettings;
    hostSettings.session.host = "headless";
    hostSettings.tools = m_settings.tools;
    hostSettings.tools.name = "workbench";
    if ( !m_settings.profile.IsNULLOrEmpty() )
        hostSettings.tools.profile = m_settings.profile;
    if ( hostSettings.tools.exposureFile.IsNULLOrEmpty() )
    {
        hostSettings.session.groups = m_settings.groups;
        hostSettings.fixedExposure = true;
        hostSettings.exposure = MakeExposure( m_settings.groups );
    }
    else
    {
        // the file of the owner says it all, for the session tools as well
        hostSettings.session.groups.clear();
        hostSettings.tools.exposureFile = CORE::RelativePath( hostSettings.tools.exposureFile );
        if ( !CORE::FileExists( hostSettings.tools.exposureFile ) )
            GUCEF_WARNING_LOG( CORE::LOGLEVEL_IMPORTANT, "WorkbenchHeadlessHost: There is no exposure file " << hostSettings.tools.exposureFile << ": only the read tools are offered" );
    }
    CORE::CString::StringVector protectedFolders;
    CWorkbenchToolRoots::GetWorkbenchFolders( m_shell, protectedFolders );
    protectedFolders.push_back( stateDir );
    if ( https )
    {
        // the private key is nothing an agent may reach through a tool root
        protectedFolders.push_back( CORE::StripFilename( CPhotoboothFiles::GetFullDiskPath( m_settings.tlsKeyFile ) ) );
    }
    m_roots.SetProtectedFolders( protectedFolders );
    CORE::CString rootProblem;
    if ( !m_roots.Mount( hostSettings.tools.roots, rootProblem ) )
        GUCEF_WARNING_LOG( CORE::LOGLEVEL_IMPORTANT, "WorkbenchHeadlessHost: Not every tool root of the settings can be used: " << rootProblem );
    hostSettings.tools.roots = m_roots.GetRoots();
    const CORE::CString auditDir = CORE::CombinePath( stateDir, "audit/mcp" );
    if ( hostSettings.tools.auditFile.IsNULLOrEmpty() && ( CORE::DirExists( auditDir ) || CORE::CreateDirs( auditDir ) ) )
        hostSettings.tools.auditFile = CORE::CombinePath( auditDir, "audit.jsonl" );
    m_host = GUCEF_NEW CWorkbenchMcpHost( *m_inbox, hostSettings );

    bool added = false;
    if ( tcp )
    {
        const CORE::CString tokenFile = m_settings.tokenFile.IsNULLOrEmpty() ? CORE::CombinePath( stateDir, "mcp-token" ) : CORE::RelativePath( m_settings.tokenFile );
        m_settings.tokenFile = tokenFile;
        added = m_host->AddTcpTransport( m_settings.port, tokenFile, error );
    }
    else
    if ( https )
    {
        added = AddHttpsTransport( error );
    }
    else
    {
        added = m_host->AddStdioTransport( error );
    }
    if ( !added )
    {
        Stop();
        return false;
    }

    CAssetSourcesPane* sources = m_shell.GetSources();
    // a run on a remote store never writes into the store of this process while the remote one is away
    const ASSETSTORE::TAssetStoreServicePtr localService = GUCEF_NULL == sources || m_settings.remoteStore ? ASSETSTORE::TAssetStoreServicePtr() : sources->GetOwnServicePtr();
    m_host->AttachStoreConnection( m_shell.GetStoreConnection(), localService );

    TEventCallback onShutdown( this, &CWorkbenchHeadlessHost::OnShutdownRequested );
    SubscribeTo( &m_host->GetServer(), COM::CMcpServer::ShutdownRequestedEvent, onShutdown );

    // the stdio transport claims standard output for itself when it starts: whoever held it for the protocol lets go here
    if ( stdio && CORE::CStandardOutputWriter::IsClaimed() )
        CORE::CStandardOutputWriter::ReleaseClaim();
    if ( !m_host->Start( error ) )
    {
        Stop();
        return false;
    }
    m_started = true;
    if ( !stdio && !WriteEndpointFile( error ) )
    {
        Stop();
        return false;
    }
    m_lastActivityMs = CWorkbenchToolRuntime::NowMs();
    m_lastExecuted = m_inbox->GetExecutedCount();
    GUCEF_SYSTEM_LOG( CORE::LOGLEVEL_IMPORTANT, "WorkbenchHeadlessHost: Serving MCP over " << m_settings.transport <<
                      ( tcp ? " on 127.0.0.1:" + CORE::UInt32ToString( GetTcpPort() ) + ", endpoint file " + m_endpointFile : CORE::CString::Empty ) <<
                      ( https ? " at " + GetHttpsUrl() + ", endpoint file " + m_endpointFile : CORE::CString::Empty ) <<
                      ", idle at " << m_settings.idlePulseHz << " pulses per second" );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CWorkbenchHeadlessHost::AddHttpsTransport( CORE::CString& error )
{GUCEF_TRACE;

    m_settings.tlsCertificateFile = CPhotoboothFiles::GetFullDiskPath( m_settings.tlsCertificateFile );
    m_settings.tlsKeyFile = CPhotoboothFiles::GetFullDiskPath( m_settings.tlsKeyFile );
    if ( !CORE::FileExists( m_settings.tlsCertificateFile ) || !CORE::FileExists( m_settings.tlsKeyFile ) )
    {
        error = "there is no certificate file " + m_settings.tlsCertificateFile + " or no private key file " + m_settings.tlsKeyFile;
        return false;
    }
    if ( !m_settings.tlsCaFile.IsNULLOrEmpty() )
    {
        m_settings.tlsCaFile = CPhotoboothFiles::GetFullDiskPath( m_settings.tlsCaFile );
        if ( !CORE::FileExists( m_settings.tlsCaFile ) )
        {
            error = "there is no CA certificate file " + m_settings.tlsCaFile;
            return false;
        }
    }
    const CORE::CString tokenFile = m_settings.tokenFile.IsNULLOrEmpty() ? CORE::CombinePath( CORE::RelativePath( m_settings.stateDir ), "mcp-token" ) : CORE::RelativePath( m_settings.tokenFile );
    m_settings.tokenFile = tokenFile;

    WEB::CMcpHttpTransportSettings transport;
    transport.bindAddress = m_settings.bindAddress.IsNULLOrEmpty() ? CORE::CString( LoopbackBindAddress ) : m_settings.bindAddress;
    transport.port = m_settings.port;
    transport.path = "/mcp";
    transport.allowedHosts = m_settings.allowedHosts;
    transport.tls.SetCertificateChainPath( m_settings.tlsCertificateFile );
    transport.tls.SetPrivateKeyPath( m_settings.tlsKeyFile );
    return m_host->AddHttpTransport( transport, tokenFile, "headless-https", error );
}

/*-------------------------------------------------------------------------*/

CORE::CString
CWorkbenchHeadlessHost::GetHttpsUrl( void ) const
{GUCEF_TRACE;

    const UInt16 port = GetHttpsPort();
    if ( 0 == port )
        return CORE::CString::Empty;
    const CORE::CString host = !m_settings.allowedHosts.empty() ? m_settings.allowedHosts[ 0 ] :
                               ( m_settings.bindAddress.IsNULLOrEmpty() ? CORE::CString( LoopbackBindAddress ) : m_settings.bindAddress );
    return "https://" + host + ":" + CORE::UInt32ToString( port ) + "/mcp";
}

/*-------------------------------------------------------------------------*/

bool
CWorkbenchHeadlessHost::WriteEndpointFile( CORE::CString& error )
{GUCEF_TRACE;

    CORE::CDataNode endpoint( CORE::CString::Empty, GUCEF_DATATYPE_OBJECT );
    endpoint.SetAttribute( "transport", m_settings.transport );
    if ( TransportHttps == m_settings.transport )
    {
        endpoint.SetAttribute( "host", !m_settings.allowedHosts.empty() ? m_settings.allowedHosts[ 0 ] :
                                       ( m_settings.bindAddress.IsNULLOrEmpty() ? CORE::CString( LoopbackBindAddress ) : m_settings.bindAddress ) );
        endpoint.SetAttribute( "port", (UInt32) GetHttpsPort() );
        endpoint.SetAttribute( "url", GetHttpsUrl() );
        if ( !m_settings.tlsCaFile.IsNULLOrEmpty() )
            endpoint.SetAttribute( "caFile", m_settings.tlsCaFile );
    }
    else
    {
        endpoint.SetAttribute( "host", CORE::CString( LoopbackBindAddress ) );
        endpoint.SetAttribute( "port", (UInt32) GetTcpPort() );
    }
    endpoint.SetAttribute( "tokenFile", m_settings.tokenFile );
    CORE::CString text;
    const CORE::CString file = CORE::CombinePath( CORE::RelativePath( m_settings.stateDir ), EndpointFileName );
    CWorkbenchStateFolder stateFolder;
    CORE::CString folderProblem;
    if ( !COM::CJsonRpcEndpoint::ToJsonText( endpoint, text ) || !stateFolder.Open( CORE::RelativePath( m_settings.stateDir ), folderProblem ) ||
         !stateFolder.Write( EndpointFileName, text ) )
    {
        error = "the endpoint file " + file + " cannot be written" + ( folderProblem.IsNULLOrEmpty() ? CORE::CString::Empty : ": " + folderProblem );
        return false;
    }
    m_endpointFile = file;
    return true;
}

/*-------------------------------------------------------------------------*/

void
CWorkbenchHeadlessHost::Stop( void )
{GUCEF_TRACE;

    UnsubscribeAllFromObserver();
    if ( GUCEF_NULL != m_host )
    {
        const bool stdio = TransportStdio == m_settings.transport;
        m_host->Stop();
        GUCEF_DELETE m_host;
        m_host = GUCEF_NULL;
        // what is logged from here on stays off the standard output the agent read
        if ( stdio && m_started )
            CORE::CStandardOutputWriter::ClaimExclusive();
    }
    if ( GUCEF_NULL != m_inbox )
    {
        m_inbox->Close();
        GUCEF_DELETE m_inbox;
        m_inbox = GUCEF_NULL;
    }
    GUCEF_DELETE m_automation;
    m_automation = GUCEF_NULL;
    m_roots.Unmount();
    if ( !m_endpointFile.IsNULLOrEmpty() )
    {
        CWorkbenchStateFolder stateFolder;
        CORE::CString folderProblem;
        if ( !stateFolder.Open( CORE::RelativePath( m_settings.stateDir ), folderProblem ) || !stateFolder.Remove( EndpointFileName ) )
            GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "WorkbenchHeadlessHost: The endpoint file " << m_endpointFile << " cannot be removed " << folderProblem );
        m_endpointFile.Clear();
    }
    if ( m_started )
        GUCEF_SYSTEM_LOG( CORE::LOGLEVEL_NORMAL, "WorkbenchHeadlessHost: Stopped" );
    m_started = false;
}

/*-------------------------------------------------------------------------*/

bool
CWorkbenchHeadlessHost::IsStarted( void ) const
{GUCEF_TRACE;

    return m_started;
}

/*-------------------------------------------------------------------------*/

bool
CWorkbenchHeadlessHost::IsShutdownRequested( void ) const
{GUCEF_TRACE;

    return m_shutdownRequested;
}

/*-------------------------------------------------------------------------*/

bool
CWorkbenchHeadlessHost::Update( void )
{GUCEF_TRACE;

    if ( !m_started )
        return false;
    const UInt64 now = CWorkbenchToolRuntime::NowMs();
    const UInt32 executed = m_inbox->GetExecutedCount();
    const CRigEditSession& rig = m_shell.GetRigEditSession();
    if ( executed != m_lastExecuted || m_host->GetServer().GetInFlightCount() > 0 || m_shell.IsBusy() || m_shell.IsOpening() ||
         rig.IsLoading() || rig.IsSolvingWeights() )
    {
        m_lastExecuted = executed;
        m_lastActivityMs = now;
    }
    const bool active = now - m_lastActivityMs < (UInt64) m_settings.idleAfterMs;
    if ( active != m_active )
        GUCEF_DEBUG_LOG( CORE::LOGLEVEL_NORMAL, "WorkbenchHeadlessHost: " << ( active ? "Active" : "Idle" ) );
    m_active = active;
    return active;
}

/*-------------------------------------------------------------------------*/

bool
CWorkbenchHeadlessHost::IsActive( void ) const
{GUCEF_TRACE;

    return m_active;
}

/*-------------------------------------------------------------------------*/

UInt32
CWorkbenchHeadlessHost::GetPulseIntervalMs( void ) const
{GUCEF_TRACE;

    if ( m_active || 0 == m_settings.idlePulseHz )
        return m_settings.activePulseIntervalMs;
    return m_settings.idlePulseHz >= 1000 ? 1 : 1000 / m_settings.idlePulseHz;
}

/*-------------------------------------------------------------------------*/

UInt16
CWorkbenchHeadlessHost::GetTcpPort( void ) const
{GUCEF_TRACE;

    return GUCEF_NULL == m_host ? 0 : m_host->GetTcpPort();
}

/*-------------------------------------------------------------------------*/

UInt16
CWorkbenchHeadlessHost::GetHttpsPort( void ) const
{GUCEF_TRACE;

    return GUCEF_NULL == m_host ? 0 : m_host->GetHttpPort();
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CWorkbenchHeadlessHost::GetEndpointFile( void ) const
{GUCEF_TRACE;

    return m_endpointFile;
}

/*-------------------------------------------------------------------------*/

CWorkbenchMcpHost*
CWorkbenchHeadlessHost::GetMcpHost( void ) const
{GUCEF_TRACE;

    return m_host;
}

/*-------------------------------------------------------------------------*/

void
CWorkbenchHeadlessHost::OnShutdownRequested( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData )
{GUCEF_TRACE;

    const CORE::TCloneableString* reason = static_cast< const CORE::TCloneableString* >( eventData );
    GUCEF_SYSTEM_LOG( CORE::LOGLEVEL_NORMAL, "WorkbenchHeadlessHost: The server asks to stop" << ( GUCEF_NULL == reason ? CORE::CString::Empty : ": " + reason->GetData() ) );
    m_shutdownRequested = true;
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CWorkbenchHeadlessHost::GetClassTypeName( void ) const
{GUCEF_TRACE;

    static const CORE::CString classTypeName = "GUCEF::ASSETWORKBENCH::CWorkbenchHeadlessHost";
    return classTypeName;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETWORKBENCH */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
