/*
 *  AssetWorkbenchLib: the MCP server of the workbench with its transports, the session tools and the asset tools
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

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_CORE_CCOREGLOBAL_H
#include "gucefCORE_CCoreGlobal.h"
#define GUCEF_CORE_CCOREGLOBAL_H
#endif /* GUCEF_CORE_CCOREGLOBAL_H ? */

#ifndef GUCEF_CORE_CTASKMANAGER_H
#include "gucefCORE_CTaskManager.h"
#define GUCEF_CORE_CTASKMANAGER_H
#endif /* GUCEF_CORE_CTASKMANAGER_H ? */

#ifndef GUCEF_COM_CCOMGLOBAL_H
#include "gucefCOM_CComGlobal.h"
#define GUCEF_COM_CCOMGLOBAL_H
#endif /* GUCEF_COM_CCOMGLOBAL_H ? */

#ifndef GUCEF_COM_CMCPSTDIOTRANSPORT_H
#include "gucefCOM_CMcpStdioTransport.h"
#define GUCEF_COM_CMCPSTDIOTRANSPORT_H
#endif /* GUCEF_COM_CMCPSTDIOTRANSPORT_H ? */

#ifndef GUCEF_COM_CMCPTCPTRANSPORT_H
#include "gucefCOM_CMcpTcpTransport.h"
#define GUCEF_COM_CMCPTCPTRANSPORT_H
#endif /* GUCEF_COM_CMCPTCPTRANSPORT_H ? */

#ifndef GUCEF_WEB_CWEBGLOBAL_H
#include "gucefWEB_CWebGlobal.h"
#define GUCEF_WEB_CWEBGLOBAL_H
#endif /* GUCEF_WEB_CWEBGLOBAL_H ? */

#ifndef GUCEF_WEB_CMCPSTREAMABLEHTTPTRANSPORT_H
#include "gucefWEB_CMcpStreamableHttpTransport.h"
#define GUCEF_WEB_CMCPSTREAMABLEHTTPTRANSPORT_H
#endif /* GUCEF_WEB_CMCPSTREAMABLEHTTPTRANSPORT_H ? */

#ifndef ASSETWORKBENCHLIB_CWORKBENCHAGENTAUTHENTICATOR_H
#include "AssetWorkbenchLib_CWorkbenchAgentAuthenticator.h"
#define ASSETWORKBENCHLIB_CWORKBENCHAGENTAUTHENTICATOR_H
#endif /* ASSETWORKBENCHLIB_CWORKBENCHAGENTAUTHENTICATOR_H ? */

#ifndef ASSETWORKBENCHLIB_CWORKBENCHSTORECONNECTION_H
#include "AssetWorkbenchLib_CWorkbenchStoreConnection.h"
#define ASSETWORKBENCHLIB_CWORKBENCHSTORECONNECTION_H
#endif /* ASSETWORKBENCHLIB_CWORKBENCHSTORECONNECTION_H ? */

#ifndef ASSETWORKBENCHLIB_CWORKBENCHTOOLSACCESSPOLICY_H
#include "AssetWorkbenchLib_CWorkbenchToolsAccessPolicy.h"
#define ASSETWORKBENCHLIB_CWORKBENCHTOOLSACCESSPOLICY_H
#endif /* ASSETWORKBENCHLIB_CWORKBENCHTOOLSACCESSPOLICY_H ? */

#ifndef ASSETWORKBENCHLIB_CWORKBENCHTOOLCATALOGUE_H
#include "AssetWorkbenchLib_CWorkbenchToolCatalogue.h"
#define ASSETWORKBENCHLIB_CWORKBENCHTOOLCATALOGUE_H
#endif /* ASSETWORKBENCHLIB_CWORKBENCHTOOLCATALOGUE_H ? */

#ifndef GUCEF_ASSETSTORE_CASSETFINDANDIMPORTPROMPT_H
#include "gucefASSETSTORE_CAssetFindAndImportPrompt.h"
#define GUCEF_ASSETSTORE_CASSETFINDANDIMPORTPROMPT_H
#endif /* GUCEF_ASSETSTORE_CASSETFINDANDIMPORTPROMPT_H ? */

#include "AssetWorkbenchLib_CWorkbenchMcpHost.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETWORKBENCH {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

const CORE::CEvent CWorkbenchMcpHost::ToolSetsReleasingEvent = "GUCEF::ASSETWORKBENCH::CWorkbenchMcpHost::ToolSetsReleasingEvent";

/*-------------------------------------------------------------------------*/

void
CWorkbenchMcpHost::RegisterEvents( void )
{GUCEF_TRACE;

    ToolSetsReleasingEvent.Initialize();
}

/*-------------------------------------------------------------------------*/

CWorkbenchMcpHost::SSettings::SSettings( void )
    : serverName( "gucef-asset-workbench" )
    , session()
    , tools()
    , fixedExposure( false )
    , exposure()
    , threadPoolName( "AssetWorkbench.Mcp" )
    , workerThreads( 4 )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CWorkbenchMcpHost::CWorkbenchMcpHost( CWorkbenchAutomationInbox& inbox, const SSettings& settings, CORE::PulseGeneratorPtr pulseGenerator )
    : CORE::CObservingNotifier()
    , m_inbox( inbox )
    , m_settings( settings )
    , m_server( pulseGenerator.IsNULL() ? CORE::CCoreGlobal::Instance()->GetPulseGenerator() : pulseGenerator )
    , m_service()
    , m_localService()
    , m_connection( GUCEF_NULL )
    , m_toolSet( GUCEF_NULL )
    , m_assetToolSet( GUCEF_NULL )
    , m_audit( GUCEF_NULL )
    , m_tcp( GUCEF_NULL )
    , m_http( GUCEF_NULL )
    , m_sessionHost( GUCEF_NULL )
    , m_confirmation( GUCEF_NULL )
    , m_started( false )
    , m_exposureTimer( pulseGenerator.IsNULL() ? CORE::CCoreGlobal::Instance()->GetPulseGenerator() : pulseGenerator, settings.tools.exposureCheckIntervalMs )
{GUCEF_TRACE;

    RegisterEvents();
    TEventCallback onExposureTimer( this, &CWorkbenchMcpHost::OnExposureTimer );
    SubscribeTo( &m_exposureTimer, CORE::CTimer::TimerUpdateEvent, onExposureTimer );
    COM::CMcpImplementationInfo info;
    info.name = settings.serverName;
    info.title = "GUCEF asset workbench";
    info.version = "0.1.0";
    m_server.SetServerInfo( info );
    if ( !settings.threadPoolName.IsNULLOrEmpty() )
    {
        CORE::ThreadPoolPtr pool = CORE::CCoreGlobal::Instance()->GetTaskManager().GetOrCreateThreadPool( settings.threadPoolName, true );
        COM::CMcpServerSettings serverSettings = m_server.GetSettings();
        serverSettings.m_threadPoolName = settings.threadPoolName;
        if ( !pool.IsNULL() && m_server.SetSettings( serverSettings ) )
        {
            if ( pool->GetDesiredMinNrOfWorkerThreads() < settings.workerThreads )
                pool->SetDesiredMinNrOfWorkerThreads( settings.workerThreads );
        }
        else
        {
            GUCEF_WARNING_LOG( CORE::LOGLEVEL_IMPORTANT, "WorkbenchMcpHost: The thread pool " << settings.threadPoolName << " cannot be used" );
        }
    }
    TEventCallback onClosed( this, &CWorkbenchMcpHost::OnChannelClosed );
    SubscribeTo( &m_server, COM::CMcpServer::ChannelClosedEvent, onClosed );
}

/*-------------------------------------------------------------------------*/

CWorkbenchMcpHost::~CWorkbenchMcpHost()
{GUCEF_TRACE;

    Stop();
    UnsubscribeAllFromObserver();
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CWorkbenchMcpHost::GetClassTypeName( void ) const
{GUCEF_TRACE;

    static const CORE::CString classTypeName = "GUCEF::ASSETWORKBENCH::CWorkbenchMcpHost";
    return classTypeName;
}

/*-------------------------------------------------------------------------*/

COM::CMcpServer&
CWorkbenchMcpHost::GetServer( void )
{GUCEF_TRACE;

    return m_server;
}

/*-------------------------------------------------------------------------*/

CWorkbenchToolSet*
CWorkbenchMcpHost::GetToolSet( void ) const
{GUCEF_TRACE;

    return m_toolSet;
}

/*-------------------------------------------------------------------------*/

ASSETSTORE::CAssetToolSet*
CWorkbenchMcpHost::GetAssetToolSet( void ) const
{GUCEF_TRACE;

    return m_assetToolSet;
}

/*-------------------------------------------------------------------------*/

const ASSETSTORE::TAssetStoreServicePtr&
CWorkbenchMcpHost::GetService( void ) const
{GUCEF_TRACE;

    return m_service;
}

/*-------------------------------------------------------------------------*/

bool
CWorkbenchMcpHost::IsStarted( void ) const
{GUCEF_TRACE;

    return m_started;
}

/*-------------------------------------------------------------------------*/

bool
CWorkbenchMcpHost::AddStdioTransport( CORE::CString& error )
{GUCEF_TRACE;

    if ( m_started )
    {
        error = "transports are added before the start";
        return false;
    }
    COM::CIMcpTransportPtr transport = COM::CComGlobal::Instance()->GetMcpTransportFactory().Create( COM::CIMcpTransport::StdioTransportName );
    if ( transport.IsNULL() || !m_server.AddTransport( transport ) )
    {
        error = "the stdio transport was refused";
        return false;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CWorkbenchMcpHost::AddTcpTransport( UInt16 port, const CORE::CString& tokenFile, CORE::CString& error )
{GUCEF_TRACE;

    if ( m_started || GUCEF_NULL != m_tcp )
    {
        error = m_started ? "transports are added before the start" : "there is a TCP transport already";
        return false;
    }
    COM::CIMcpTransportPtr transport = COM::CComGlobal::Instance()->GetMcpTransportFactory().Create( COM::CIMcpTransport::TcpTransportName );
    COM::CMcpTcpTransport* tcp = transport.IsNULL() ? GUCEF_NULL : static_cast< COM::CMcpTcpTransport* >( transport.GetPointerAlways() );
    if ( GUCEF_NULL == tcp )
    {
        error = "the TCP transport cannot be made";
        return false;
    }
    tcp->SetBindAddress( "127.0.0.1" );
    tcp->SetPort( port );
    tcp->SetRequireToken( true );
    tcp->SetAllowNonLoopback( false );
    tcp->SetTokenFile( tokenFile );
    if ( !m_server.AddTransport( transport ) )
    {
        error = "the TCP transport was refused";
        return false;
    }
    m_tcp = tcp;
    return true;
}

/*-------------------------------------------------------------------------*/

UInt16
CWorkbenchMcpHost::GetTcpPort( void ) const
{GUCEF_TRACE;

    return GUCEF_NULL == m_tcp ? 0 : m_tcp->GetBoundPort();
}

/*-------------------------------------------------------------------------*/

bool
CWorkbenchMcpHost::AddHttpTransport( UInt16 port, const CORE::CString& tokenFile, CORE::CString& error )
{GUCEF_TRACE;

    WEB::CMcpHttpTransportSettings settings;
    settings.bindAddress = "127.0.0.1";
    settings.port = port;
    settings.path = "/mcp";
    settings.allowNonLoopback = false;
    return AddHttpTransport( settings, tokenFile, "agent-access", error );
}

/*-------------------------------------------------------------------------*/

bool
CWorkbenchMcpHost::AddHttpTransport( const WEB::CMcpHttpTransportSettings& settings ,
                                     const CORE::CString& tokenFile                 ,
                                     const CORE::CString& tokenLabel                ,
                                     CORE::CString& error                           )
{GUCEF_TRACE;

    if ( m_started || GUCEF_NULL != m_http )
    {
        error = m_started ? "transports are added before the start" : "there is an HTTP transport already";
        return false;
    }
    // gucefWEB registers the transport with the factory of gucefCOM
    WEB::CWebGlobal::Instance();
    COM::CIMcpTransportPtr transport = COM::CComGlobal::Instance()->GetMcpTransportFactory().Create( COM::CIMcpTransport::StreamableHttpTransportName );
    WEB::CMcpStreamableHttpTransport* http = transport.IsNULL() ? GUCEF_NULL : static_cast< WEB::CMcpStreamableHttpTransport* >( transport.GetPointerAlways() );
    if ( GUCEF_NULL == http )
    {
        error = "the streamable HTTP transport cannot be made";
        return false;
    }
    WEB::CMcpHttpTransportSettings transportSettings( settings );
    // plain HTTP never leaves this computer
    transportSettings.allowNonLoopback = false;
    http->SetSettings( transportSettings );
    CWorkbenchAgentAuthenticator* authenticator = GUCEF_NEW CWorkbenchAgentAuthenticator();
    authenticator->SetTokenFile( tokenFile );
    authenticator->SetTokenLabel( tokenLabel );
    http->SetAuthenticator( WEB::CIMcpHttpAuthenticatorPtr( CORE::CTSharedPtr< WEB::CIMcpHttpAuthenticator, MT::CMutex >( authenticator ) ) );
    if ( !m_server.AddTransport( transport ) )
    {
        error = "the streamable HTTP transport was refused";
        return false;
    }
    m_http = http;
    return true;
}

/*-------------------------------------------------------------------------*/

UInt16
CWorkbenchMcpHost::GetHttpPort( void ) const
{GUCEF_TRACE;

    return GUCEF_NULL == m_http ? 0 : m_http->GetBoundPort();
}

/*-------------------------------------------------------------------------*/

void
CWorkbenchMcpHost::SetSessionHost( CIWorkbenchSessionHost* host, ASSETSTORE::CIAssetToolConfirmation* confirmation )
{GUCEF_TRACE;

    m_sessionHost = host;
    m_confirmation = confirmation;
    ApplySessionHost();
}

/*-------------------------------------------------------------------------*/

void
CWorkbenchMcpHost::ApplySessionHost( void )
{GUCEF_TRACE;

    if ( GUCEF_NULL != m_toolSet )
    {
        CWorkbenchToolRuntimePtr runtime = m_toolSet->GetRuntime();
        runtime->SetSessionHost( m_sessionHost );
        runtime->GetContext().SetConfirmation( m_confirmation );
    }
    if ( GUCEF_NULL != m_assetToolSet )
        m_assetToolSet->GetContext().SetConfirmation( m_confirmation );
}

/*-------------------------------------------------------------------------*/

void
CWorkbenchMcpHost::ReloadExposure( void )
{GUCEF_TRACE;

    // an exposure that was given directly has no file to read again
    if ( GUCEF_NULL == m_toolSet || m_settings.fixedExposure )
        return;
    CWorkbenchToolRuntimePtr runtime = m_toolSet->GetRuntime();
    runtime->GetContext().GetExposureControl().Reload();
    if ( GUCEF_NULL != m_assetToolSet )
        m_assetToolSet->GetContext().GetExposureControl().Reload();
    AnnounceSessionToolsChanged();
}

/*-------------------------------------------------------------------------*/

void
CWorkbenchMcpHost::OnExposureTimer( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData )
{GUCEF_TRACE;

    // the asset tools watch the file for themselves
    if ( GUCEF_NULL != m_toolSet && m_toolSet->GetRuntime()->GetContext().GetExposureControl().CheckForChange() )
        AnnounceSessionToolsChanged();
}

/*-------------------------------------------------------------------------*/

void
CWorkbenchMcpHost::AnnounceSessionToolsChanged( void )
{GUCEF_TRACE;

    CWorkbenchToolRuntimePtr runtime = m_toolSet->GetRuntime();
    // which prompts are offered follows the tools: they are announced as changed too
    m_toolSet->AnnouncePrompts();
    COM::CMcpPromptEntryPtr find;
    if ( m_server.GetPromptRegistry().TryGet( ASSETSTORE::CAssetFindAndImportPrompt::PromptName, find ) )
    {
        CORE::CString promptError;
        m_server.GetPromptRegistry().Register( find->prompt, promptError );
    }
    // registering a tool again is what tells the clients that the list changed
    COM::CIMcpToolPtr tool = runtime->GetTool( "session_info" );
    if ( !tool.IsNULL() )
    {
        CORE::CString error;
        m_server.GetToolRegistry().Unregister( "session_info" );
        if ( !m_server.GetToolRegistry().Register( tool, error ) )
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, "WorkbenchMcpHost: session_info could not be registered again: " << error );
    }
}

/*-------------------------------------------------------------------------*/

bool
CWorkbenchMcpHost::RegisterToolSets( CORE::CString& error )
{GUCEF_TRACE;

    m_toolSet = GUCEF_NEW CWorkbenchToolSet( m_inbox, m_service, m_settings.tools, m_settings.session );
    if ( m_settings.fixedExposure )
        m_toolSet->GetRuntime()->GetContext().GetExposureControl().SetState( m_settings.exposure );
    if ( !m_toolSet->RegisterInto( m_server, error ) )
    {
        GUCEF_DELETE m_toolSet;
        m_toolSet = GUCEF_NULL;
        return false;
    }
    ASSETSTORE::CAssetToolContext* assetContext = GUCEF_NULL;
    if ( !m_service.IsNULL() )
    {
        m_assetToolSet = GUCEF_NEW ASSETSTORE::CAssetToolSet( m_service, m_settings.tools );
        if ( m_settings.fixedExposure )
            m_assetToolSet->GetContext().GetExposureControl().SetState( m_settings.exposure );
        // the tools of the working copies are the session's: the asset tools of the same names are left out
        CORE::CString::StringSet hostTools;
        CWorkbenchToolSet::GetSessionToolNames( hostTools );
        m_assetToolSet->SetHostTools( hostTools );
        CORE::CString assetError;
        if ( m_assetToolSet->RegisterInto( m_server, assetError ) )
        {
            assetContext = &m_assetToolSet->GetContext();
            CORE::CString jobError;
            if ( !m_toolSet->AttachJobs( *m_assetToolSet, jobError ) )
                GUCEF_WARNING_LOG( CORE::LOGLEVEL_IMPORTANT, "WorkbenchMcpHost: The long session tools wait in the inbox, without jobs: " << jobError );
        }
        else
        {
            // the session tools serve on without the store
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, "WorkbenchMcpHost: The asset tools were not registered: " << assetError );
            GUCEF_DELETE m_assetToolSet;
            m_assetToolSet = GUCEF_NULL;
        }
    }
    if ( !m_settings.tools.auditFile.IsNULLOrEmpty() )
    {
        // with or without a store: the session tools note facts of their calls in their own context
        ASSETSTORE::CAssetToolContext& sessionContext = m_toolSet->GetRuntime()->GetContext();
        m_audit = GUCEF_NEW ASSETSTORE::CAssetToolsAuditAnnotator( GUCEF_NULL != assetContext ? *assetContext : sessionContext, m_settings.session.host );
        m_audit->AddNoteContext( sessionContext );
        if ( m_audit->GetLog().OpenRollingFile( m_settings.tools.auditFile, 16777216, 8 ) )
            m_audit->Attach( m_server );
        else
            GUCEF_WARNING_LOG( CORE::LOGLEVEL_IMPORTANT, "WorkbenchMcpHost: The audit file cannot be opened; the requests are not audited" );
    }
    m_server.SetAccessPolicy( COM::CIMcpAccessPolicyPtr( GUCEF_NEW CWorkbenchToolsAccessPolicy( m_toolSet->GetRuntime(), assetContext ) ) );
    m_server.SetInstructions( GUCEF_NULL == m_assetToolSet ? CWorkbenchToolSet::Instructions : CWorkbenchToolSet::Instructions + " " + ASSETSTORE::CAssetToolSet::Instructions );
    ApplySessionHost();
    return true;
}

/*-------------------------------------------------------------------------*/

void
CWorkbenchMcpHost::UnregisterToolSets( void )
{GUCEF_TRACE;

    if ( GUCEF_NULL != m_toolSet )
        NotifyObservers( ToolSetsReleasingEvent );

    // the session tools go first, so no call starts a session job any more; the scheduler of the asset tools then stops and
    // cancels the session jobs that run, and only then the task type of the session jobs is taken out
    if ( GUCEF_NULL != m_toolSet )
        m_toolSet->Unregister( 5000 );
    if ( GUCEF_NULL != m_audit )
    {
        GUCEF_DELETE m_audit;
        m_audit = GUCEF_NULL;
    }
    if ( GUCEF_NULL != m_assetToolSet )
    {
        m_assetToolSet->Unregister( 5000 );
        GUCEF_DELETE m_assetToolSet;
        m_assetToolSet = GUCEF_NULL;
    }
    if ( GUCEF_NULL != m_toolSet )
    {
        m_toolSet->DetachJobs();
        GUCEF_DELETE m_toolSet;
        m_toolSet = GUCEF_NULL;
    }
    m_server.SetAccessPolicy( COM::CIMcpAccessPolicyPtr() );
}

/*-------------------------------------------------------------------------*/

bool
CWorkbenchMcpHost::Start( CORE::CString& error )
{GUCEF_TRACE;

    if ( m_started )
        return true;
    if ( !RegisterToolSets( error ) )
        return false;
    if ( !m_server.Start() )
    {
        error = "a transport of the MCP server did not start, the log names the reason";
        UnregisterToolSets();
        return false;
    }
    m_started = true;
    m_exposureTimer.SetEnabled( true );
    GUCEF_SYSTEM_LOG( CORE::LOGLEVEL_NORMAL, "WorkbenchMcpHost: Started (" << m_settings.session.host << ")" << ( GUCEF_NULL == m_tcp ? CORE::CString::Empty : " on TCP port " + CORE::UInt32ToString( GetTcpPort() ) ) <<
                      ( GUCEF_NULL == m_http ? CORE::CString::Empty : " on HTTP port " + CORE::UInt32ToString( GetHttpPort() ) ) <<
                      ( GUCEF_NULL == m_assetToolSet ? ", without the asset tools" : ", with the asset tools" ) );
    return true;
}

/*-------------------------------------------------------------------------*/

void
CWorkbenchMcpHost::Stop( void )
{GUCEF_TRACE;

    if ( !m_started )
        return;
    m_exposureTimer.SetEnabled( false );
    m_server.Stop( true );
    UnregisterToolSets();
    m_started = false;
}

/*-------------------------------------------------------------------------*/

void
CWorkbenchMcpHost::SetService( const ASSETSTORE::TAssetStoreServicePtr& service )
{GUCEF_TRACE;

    if ( service == m_service )
        return;
    m_service = service;
    if ( !m_started )
        return;
    UnregisterToolSets();
    CORE::CString error;
    if ( !RegisterToolSets( error ) )
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, "WorkbenchMcpHost: The tools were not registered again: " << error );
}

/*-------------------------------------------------------------------------*/

void
CWorkbenchMcpHost::SetToolRoots( const ASSETSTORE::TAssetToolRootVector& roots )
{GUCEF_TRACE;

    m_settings.tools.roots = roots;
    if ( !m_started )
        return;
    UnregisterToolSets();
    CORE::CString error;
    if ( !RegisterToolSets( error ) )
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, "WorkbenchMcpHost: The tools were not registered again: " << error );
}

/*-------------------------------------------------------------------------*/

void
CWorkbenchMcpHost::AttachStoreConnection( CWorkbenchStoreConnection* connection, const ASSETSTORE::TAssetStoreServicePtr& localService )
{GUCEF_TRACE;

    if ( GUCEF_NULL != m_connection )
        UnsubscribeFrom( m_connection );
    m_connection = connection;
    m_localService = localService;
    if ( GUCEF_NULL != connection )
    {
        TEventCallback onReady( this, &CWorkbenchMcpHost::OnServiceReady );
        TEventCallback onLost( this, &CWorkbenchMcpHost::OnServiceLost );
        SubscribeTo( connection, CWorkbenchStoreConnection::ServiceReadyEvent, onReady );
        SubscribeTo( connection, CWorkbenchStoreConnection::ServiceLostEvent, onLost );
    }
    const ASSETSTORE::TAssetStoreServicePtr remote = GUCEF_NULL == connection ? ASSETSTORE::TAssetStoreServicePtr() : connection->GetService();
    SetService( remote.IsNULL() ? localService : remote );
}

/*-------------------------------------------------------------------------*/

void
CWorkbenchMcpHost::OnServiceReady( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData )
{GUCEF_TRACE;

    if ( GUCEF_NULL != m_connection )
        SetService( m_connection->GetService() );
}

/*-------------------------------------------------------------------------*/

void
CWorkbenchMcpHost::OnServiceLost( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData )
{GUCEF_TRACE;

    SetService( m_localService );
}

/*-------------------------------------------------------------------------*/

void
CWorkbenchMcpHost::OnChannelClosed( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData )
{GUCEF_TRACE;

    const COM::TMcpChannelEventData* info = static_cast< const COM::TMcpChannelEventData* >( eventData );
    if ( GUCEF_NULL != info && GUCEF_NULL != m_toolSet )
    {
        CWorkbenchToolRuntimePtr runtime = m_toolSet->GetRuntime();
        runtime->ReleaseSeat( info->GetData().channelId );
    }
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETWORKBENCH */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
