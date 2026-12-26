/*
 *  AssetWorkbenchLib: the agent access of the running workbench: the GUI host of the MCP server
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

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#ifndef GUCEF_CORE_DVCPPFILEUTILS_H
#include "dvcppfileutils.h"
#define GUCEF_CORE_DVCPPFILEUTILS_H
#endif /* GUCEF_CORE_DVCPPFILEUTILS_H ? */

#ifndef GUCEF_CORE_CRANDOM_H
#include "gucefCORE_CRandom.h"
#define GUCEF_CORE_CRANDOM_H
#endif /* GUCEF_CORE_CRANDOM_H ? */


#ifndef GUCEF_CORE_CLONEABLES_H
#include "cloneables.h"
#define GUCEF_CORE_CLONEABLES_H
#endif /* GUCEF_CORE_CLONEABLES_H ? */

#ifndef GUCEF_COM_CMCPSERVER_H
#include "gucefCOM_CMcpServer.h"
#define GUCEF_COM_CMCPSERVER_H
#endif /* GUCEF_COM_CMCPSERVER_H ? */

#ifndef GUCEF_COM_CMCPOPERATIONTASK_H
#include "gucefCOM_CMcpOperationTask.h"
#define GUCEF_COM_CMCPOPERATIONTASK_H
#endif /* GUCEF_COM_CMCPOPERATIONTASK_H ? */

#ifndef GUCEF_COM_CJSONRPCENDPOINT_H
#include "gucefCOM_CJsonRpcEndpoint.h"
#define GUCEF_COM_CJSONRPCENDPOINT_H
#endif /* GUCEF_COM_CJSONRPCENDPOINT_H ? */

#ifndef GUCEF_WEB_CIMCPHTTPAUTHENTICATOR_H
#include "gucefWEB_CIMcpHttpAuthenticator.h"
#define GUCEF_WEB_CIMCPHTTPAUTHENTICATOR_H
#endif /* GUCEF_WEB_CIMCPHTTPAUTHENTICATOR_H ? */

#ifndef GUCEF_GUI_CGUICONTEXT_H
#include "gucefGUI_CGUIContext.h"
#define GUCEF_GUI_CGUICONTEXT_H
#endif /* GUCEF_GUI_CGUICONTEXT_H ? */

#ifndef GUCEF_GUI_CGUIGLOBAL_H
#include "gucefGUI_CGuiGlobal.h"
#define GUCEF_GUI_CGUIGLOBAL_H
#endif /* GUCEF_GUI_CGUIGLOBAL_H ? */

#ifndef GUCEF_GUI_CWIDGETTYPEREGISTRY_H
#include "gucefGUI_CWidgetTypeRegistry.h"
#define GUCEF_GUI_CWIDGETTYPEREGISTRY_H
#endif /* GUCEF_GUI_CWIDGETTYPEREGISTRY_H ? */

#ifndef GUCEF_GUI_CSTATUSSTRIPFORM_H
#include "gucefGUI_CStatusStripForm.h"
#define GUCEF_GUI_CSTATUSSTRIPFORM_H
#endif /* GUCEF_GUI_CSTATUSSTRIPFORM_H ? */

#ifndef GUCEF_GUI_CTIMELINEFORM_H
#include "gucefGUI_CTimelineForm.h"
#define GUCEF_GUI_CTIMELINEFORM_H
#endif /* GUCEF_GUI_CTIMELINEFORM_H ? */

#ifndef GUCEF_GUI_CSECRETINPUT_H
#include "gucefGUI_CSecretInput.h"
#define GUCEF_GUI_CSECRETINPUT_H
#endif /* GUCEF_GUI_CSECRETINPUT_H ? */

#ifndef GUCEF_GUI_CTRANSFORMGIZMOCONTROLLER_H
#include "gucefGUI_CTransformGizmoController.h"
#define GUCEF_GUI_CTRANSFORMGIZMOCONTROLLER_H
#endif /* GUCEF_GUI_CTRANSFORMGIZMOCONTROLLER_H ? */

#ifndef GUCEF_ASSETSTORE_CASSETTOOLSPROFILE_H
#include "gucefASSETSTORE_CAssetToolsProfile.h"
#define GUCEF_ASSETSTORE_CASSETTOOLSPROFILE_H
#endif /* GUCEF_ASSETSTORE_CASSETTOOLSPROFILE_H ? */

#ifndef GUCEF_ASSETSTORE_CASSETTOOLSEXPOSURE_H
#include "gucefASSETSTORE_CAssetToolsExposure.h"
#define GUCEF_ASSETSTORE_CASSETTOOLSEXPOSURE_H
#endif /* GUCEF_ASSETSTORE_CASSETTOOLSEXPOSURE_H ? */

#ifndef GUCEF_ASSETSTORE_CASSETPACKINDEXLOADER_H
#include "gucefASSETSTORE_CAssetPackIndexLoader.h"
#define GUCEF_ASSETSTORE_CASSETPACKINDEXLOADER_H
#endif /* GUCEF_ASSETSTORE_CASSETPACKINDEXLOADER_H ? */

#ifndef GUCEF_ASSETSTORE_CASSETPACKRECORD_H
#include "gucefASSETSTORE_CAssetPackRecord.h"
#define GUCEF_ASSETSTORE_CASSETPACKRECORD_H
#endif /* GUCEF_ASSETSTORE_CASSETPACKRECORD_H ? */

#ifndef ASSETCONVERTERLIB_CVFSPATHS_H
#include "AssetConverterLib_CVfsPaths.h"
#define ASSETCONVERTERLIB_CVFSPATHS_H
#endif /* ASSETCONVERTERLIB_CVFSPATHS_H ? */

#ifndef ASSETWORKBENCHLIB_CPACKPROJECTSESSION_H
#include "AssetWorkbenchLib_CPackProjectSession.h"
#define ASSETWORKBENCHLIB_CPACKPROJECTSESSION_H
#endif /* ASSETWORKBENCHLIB_CPACKPROJECTSESSION_H ? */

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

#ifndef ASSETWORKBENCHLIB_CWORKBENCHMCPHOST_H
#include "AssetWorkbenchLib_CWorkbenchMcpHost.h"
#define ASSETWORKBENCHLIB_CWORKBENCHMCPHOST_H
#endif /* ASSETWORKBENCHLIB_CWORKBENCHMCPHOST_H ? */

#ifndef ASSETWORKBENCHLIB_CWORKBENCHTOOL_H
#include "AssetWorkbenchLib_CWorkbenchTool.h"
#define ASSETWORKBENCHLIB_CWORKBENCHTOOL_H
#endif /* ASSETWORKBENCHLIB_CWORKBENCHTOOL_H ? */

#ifndef ASSETWORKBENCHLIB_CWORKBENCHTOOLCOMMAND_H
#include "AssetWorkbenchLib_CWorkbenchToolCommand.h"
#define ASSETWORKBENCHLIB_CWORKBENCHTOOLCOMMAND_H
#endif /* ASSETWORKBENCHLIB_CWORKBENCHTOOLCOMMAND_H ? */

#ifndef ASSETWORKBENCHLIB_CWORKBENCHTOOLCATALOGUE_H
#include "AssetWorkbenchLib_CWorkbenchToolCatalogue.h"
#define ASSETWORKBENCHLIB_CWORKBENCHTOOLCATALOGUE_H
#endif /* ASSETWORKBENCHLIB_CWORKBENCHTOOLCATALOGUE_H ? */

#ifndef ASSETWORKBENCHLIB_CWORKBENCHAGENTAUTHENTICATOR_H
#include "AssetWorkbenchLib_CWorkbenchAgentAuthenticator.h"
#define ASSETWORKBENCHLIB_CWORKBENCHAGENTAUTHENTICATOR_H
#endif /* ASSETWORKBENCHLIB_CWORKBENCHAGENTAUTHENTICATOR_H ? */

#ifndef ASSETWORKBENCHLIB_CWORKBENCHAGENTACTIVITYFORM_H
#include "AssetWorkbenchLib_CWorkbenchAgentActivityForm.h"
#define ASSETWORKBENCHLIB_CWORKBENCHAGENTACTIVITYFORM_H
#endif /* ASSETWORKBENCHLIB_CWORKBENCHAGENTACTIVITYFORM_H ? */

#ifndef ASSETWORKBENCHLIB_CWORKBENCHAGENTCONFIRMFORM_H
#include "AssetWorkbenchLib_CWorkbenchAgentConfirmForm.h"
#define ASSETWORKBENCHLIB_CWORKBENCHAGENTCONFIRMFORM_H
#endif /* ASSETWORKBENCHLIB_CWORKBENCHAGENTCONFIRMFORM_H ? */

#ifndef ASSETWORKBENCHLIB_CWORKBENCHHELP_H
#include "AssetWorkbenchLib_CWorkbenchHelp.h"
#define ASSETWORKBENCHLIB_CWORKBENCHHELP_H
#endif /* ASSETWORKBENCHLIB_CWORKBENCHHELP_H ? */

#ifndef ASSETWORKBENCHLIB_CWORKBENCHWEIGHTPAINT_H
#include "AssetWorkbenchLib_CWorkbenchWeightPaint.h"
#define ASSETWORKBENCHLIB_CWORKBENCHWEIGHTPAINT_H
#endif /* ASSETWORKBENCHLIB_CWORKBENCHWEIGHTPAINT_H ? */

#ifndef ASSETWORKBENCHLIB_CWORKBENCHANIMATION_H
#include "AssetWorkbenchLib_CWorkbenchAnimation.h"
#define ASSETWORKBENCHLIB_CWORKBENCHANIMATION_H
#endif /* ASSETWORKBENCHLIB_CWORKBENCHANIMATION_H ? */

#ifndef ASSETWORKBENCHLIB_CCATALOGWORKSPACE_H
#include "AssetWorkbenchLib_CCatalogWorkspace.h"
#define ASSETWORKBENCHLIB_CCATALOGWORKSPACE_H
#endif /* ASSETWORKBENCHLIB_CCATALOGWORKSPACE_H ? */

#ifndef ASSETWORKBENCHLIB_CIMPORTWORKSPACE_H
#include "AssetWorkbenchLib_CImportWorkspace.h"
#define ASSETWORKBENCHLIB_CIMPORTWORKSPACE_H
#endif /* ASSETWORKBENCHLIB_CIMPORTWORKSPACE_H ? */

#ifndef ASSETWORKBENCHLIB_CRIGGINGWORKSPACE_H
#include "AssetWorkbenchLib_CRiggingWorkspace.h"
#define ASSETWORKBENCHLIB_CRIGGINGWORKSPACE_H
#endif /* ASSETWORKBENCHLIB_CRIGGINGWORKSPACE_H ? */

#ifndef ASSETWORKBENCHLIB_CANIMATORWORKSPACE_H
#include "AssetWorkbenchLib_CAnimatorWorkspace.h"
#define ASSETWORKBENCHLIB_CANIMATORWORKSPACE_H
#endif /* ASSETWORKBENCHLIB_CANIMATORWORKSPACE_H ? */

#include "AssetWorkbenchLib_CWorkbenchAgentResumeTaskConsumer.h"
#ifndef ASSETWORKBENCHLIB_CWORKBENCHSTATEFOLDER_H
#include "AssetWorkbenchLib_CWorkbenchStateFolder.h"
#define ASSETWORKBENCHLIB_CWORKBENCHSTATEFOLDER_H
#endif /* ASSETWORKBENCHLIB_CWORKBENCHSTATEFOLDER_H ? */

#include "AssetWorkbenchLib_CWorkbenchAgentAccess.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETWORKBENCH {

const CORE::CString CWorkbenchAgentAccess::TokenFileName = "agent-access.token";
const CORE::CString CWorkbenchAgentAccess::ExposureFileName = "agent-exposure.json";
const CORE::CString CWorkbenchAgentAccess::EndpointFileName = "agent-access.json";
const CORE::CString CWorkbenchAgentAccess::ConnectionName = "gucef-workbench";

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

CORE::CString
TrimPath( const CORE::CString& path )
{
    return ( !path.IsNULLOrEmpty() && '/' == path.C_String()[ 0 ] ) ? CORE::CString( path.C_String() + 1 ) : path;
}

/** The error of a tool result for people: "<code>: <message>", shortened */
CORE::CString
ErrorText( const COM::CMcpToolResult& result )
{
    const CORE::CDataNode* error = result.structuredContent.FindChild( "error" );
    if ( GUCEF_NULL == error )
        return "error";
    CORE::CString text = error->GetAttributeValueOrChildValueByName( "code" ).AsString( "error", true );
    const CORE::CString message = error->GetAttributeValueOrChildValueByName( "message" ).AsString( CORE::CString::Empty, true );
    if ( !message.IsNULLOrEmpty() )
        text += ": " + ( message.Length() > 160 ? message.SubstrToIndex( 160, true ) + "..." : message );
    return text;
}

CORE::CString
AssetName( const CORE::CString& path )
{
    return path.IsNULLOrEmpty() ? CORE::CString::Empty : CWorkbenchAgentActivityLog::CleanName( ASSETCONVERTER::CVfsPaths::NameOf( path ) );
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CWorkbenchAgentAccess::SOptions::SOptions( void )
    : stateDir( "$APPDATADIR$/AssetWorkbench/agent" )
    , inboxWaitMs( 5000 )
    , confirmTimeoutMs( 240000 )
    , userActiveMs( 30000 )
    , presenceMs( 120000 )
    , pulseGenerator()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CWorkbenchAgentAccess::SQuestion::SQuestion( void )
    : command( GUCEF_NULL )
    , request()
    , key()
    , tool()
    , clientName()
    , change()
    , assetPath()
    , askedMs( 0 )
    , blockedSinceMs( 0 )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CWorkbenchAgentAccess::CWorkbenchAgentAccess( CWorkbenchShell& shell, const SOptions& options )
    : CORE::CObservingNotifier()
    , CIWorkbenchSessionHost()
    , m_shell( &shell )
    , m_options( options )
    , m_settings()
    , m_applied( false )
    , m_roots()
    , m_rootProblem()
    , m_automation( GUCEF_NULL )
    , m_inbox( GUCEF_NULL )
    , m_host( GUCEF_NULL )
    , m_confirmation()
    , m_activity()
    , m_form( GUCEF_NULL )
    , m_confirmForm( GUCEF_NULL )
    , m_problem()
    , m_stateDir()
    , m_endpointFile()
    , m_localService( GUCEF_NULL )
    , m_paused( false )
    , m_driveView( false )
    , m_publishedHold( HOLD_NONE )
    , m_held()
    , m_questions()
    , m_asking( false )
    , m_poolHolds()
    , m_resumes()
    , m_channels()
    , m_clientName()
    , m_lastCallMs( 0 )
    , m_inputSerial( 0 )
    , m_lastInputMs( 0 )
    , m_shownPath()
    , m_modeId()
    , m_packOfShown( CORE::TASKSTATUS_UNDEFINED )
    , m_shownAssetPath()
    , m_turnKey()
    , m_turnRigCursor( 0 )
    , m_turnClipSerial( 0 )
    , m_indicator( 0xFFFFFFFF )
    , m_indicatorClientRevision( 0 )
    , m_clientRevision( 0 )
{GUCEF_TRACE;

    m_stateDir = CORE::RelativePath( m_options.stateDir );
    CWorkbenchAgentResumeTaskConsumer::AcquireFactory();
    GUI::CGUIContext* context = m_shell->GetGUIContext();
    CWorkbenchFrame* frame = m_shell->GetFrame();
    if ( GUCEF_NULL != context )
    {
        m_inputSerial = context->GetUserInputSerial();
        m_confirmForm = GUCEF_NEW CWorkbenchAgentConfirmForm( context );
        if ( m_confirmForm->Build() )
        {
            TEventCallback callback( this, &CWorkbenchAgentAccess::OnConfirmAnswered );
            SubscribeTo( m_confirmForm, CWorkbenchAgentConfirmForm::AnsweredEvent, callback );
        }
        else
        {
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, "WorkbenchAgentAccess: The dialog of the confirmations cannot be made" );
        }
    }
    if ( GUCEF_NULL != frame )
    {
        GUI::CWidget* host = frame->GetDrawerPageHost( CWorkbenchFrame::DRAWERPAGE_AGENT );
        m_form = GUCEF_NEW CWorkbenchAgentActivityForm();
        if ( GUCEF_NULL != host && m_form->Build( host ) )
        {
            host->SetProperty( GUI::EWidgetProperty_HelpTopic, CWorkbenchHelp::TopicOverview );
            m_form->SetAccess( this );
            TEventCallback callback( this, &CWorkbenchAgentAccess::OnSettingsRequested );
            SubscribeTo( m_form, CWorkbenchAgentActivityForm::SettingsRequestedEvent, callback );
            m_form->Update( true );
        }
        else
        {
            GUCEF_DELETE m_form;
            m_form = GUCEF_NULL;
        }
        GUI::CStatusStripForm* strip = frame->GetStatusStrip();
        if ( GUCEF_NULL != strip )
        {
            TEventCallback callback( this, &CWorkbenchAgentAccess::OnStripAction );
            SubscribeTo( strip, GUI::CStatusStripForm::CellActionEvent, callback );
        }
    }
}

/*-------------------------------------------------------------------------*/

CWorkbenchAgentAccess::~CWorkbenchAgentAccess()
{GUCEF_TRACE;

    Shutdown();
}

/*-------------------------------------------------------------------------*/

void
CWorkbenchAgentAccess::Shutdown( void )
{GUCEF_TRACE;

    if ( GUCEF_NULL == m_shell )
        return;
    StopHost( "the workbench closes" );
    CWorkbenchFrame* frame = m_shell->GetFrame();
    GUI::CStatusStripForm* strip = GUCEF_NULL != frame ? frame->GetStatusStrip() : GUCEF_NULL;
    if ( GUCEF_NULL != strip )
    {
        strip->SetCellText( CWorkbenchShell::StatusCellAgent, CORE::CString::Empty );
        strip->SetCellBadge( CWorkbenchShell::StatusCellAgent, CORE::CString::Empty );
        strip->SetCellAction( CWorkbenchShell::StatusCellAgent, CORE::CString::Empty );
    }
    UnsubscribeAllFromObserver();
    if ( GUCEF_NULL != m_form )
        m_form->SetAccess( GUCEF_NULL );
    GUCEF_DELETE m_form;
    m_form = GUCEF_NULL;
    GUCEF_DELETE m_confirmForm;
    m_confirmForm = GUCEF_NULL;
    CWorkbenchAgentResumeTaskConsumer::ReleaseFactory();
    m_shell = GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

bool
CWorkbenchAgentAccess::ApplySettings( const CWorkbenchAgentAccessSettings& newSettings )
{GUCEF_TRACE;

    if ( GUCEF_NULL == m_shell )
        return false;
    CWorkbenchAgentAccessSettings settings( newSettings );
    settings.Normalise();
    if ( m_applied && settings == m_settings && ( !settings.enabled || IsRunning() ) )
        return true;
    const bool restart = !m_applied || settings.NeedsRestart( m_settings ) || ( settings.enabled && !IsRunning() );
    const bool rootsChanged = !settings.HasSameUploadRoots( m_settings );
    m_settings = settings;
    m_applied = true;
    bool ok = true;
    if ( !settings.enabled )
    {
        if ( GUCEF_NULL != m_host )
            GUCEF_SYSTEM_LOG( CORE::LOGLEVEL_NORMAL, "WorkbenchAgentAccess: Turned off" );
        StopHost( "agent access was turned off" );
        m_problem.Clear();
    }
    else
    if ( restart )
    {
        StopHost( "agent access was changed" );
        ok = StartHost();
    }
    else
    {
        if ( rootsChanged )
        {
            // the tools let go of the folders before the mounts change; the agents stay connected
            m_host->SetToolRoots( ASSETSTORE::TAssetToolRootVector() );
            MountUploadRoots();
            m_host->SetToolRoots( GetToolRoots() );
        }
        CORE::CString problem;
        if ( WriteExposure( problem ) )
            m_host->ReloadExposure();
        else
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, "WorkbenchAgentAccess: " << problem );
    }
    UpdateIndicator( true );
    if ( GUCEF_NULL != m_form )
        m_form->Update( true );
    return ok;
}

/*-------------------------------------------------------------------------*/

bool
CWorkbenchAgentAccess::StartHost( void )
{GUCEF_TRACE;

    m_problem.Clear();
    m_stateDir = CORE::RelativePath( m_options.stateDir );
    if ( !CORE::DirExists( m_stateDir ) && !CORE::CreateDirs( m_stateDir ) )
    {
        m_problem = "the state folder " + m_stateDir + " cannot be made";
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, "WorkbenchAgentAccess: " << m_problem );
        return false;
    }
    CORE::SetOwnerOnlyAccess( m_stateDir );
    if ( !WriteExposure( m_problem ) )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, "WorkbenchAgentAccess: " << m_problem );
        return false;
    }

    const CORE::PulseGeneratorPtr pulseGenerator = m_options.pulseGenerator.IsNULL() ? CORE::CCoreGlobal::Instance()->GetPulseGenerator() : m_options.pulseGenerator;
    m_automation = GUCEF_NEW CWorkbenchAutomation( *m_shell );
    m_inbox = GUCEF_NEW CWorkbenchAutomationInbox( *m_automation, pulseGenerator );
    CWorkbenchMcpHost::SSettings hostSettings;
    hostSettings.session.host = "gui";
    hostSettings.session.inboxWaitMs = m_options.inboxWaitMs;
    hostSettings.tools.name = "workbench";
    hostSettings.threadPoolName = "AssetWorkbench.Agent";
    hostSettings.workerThreads = WorkerThreads;
    hostSettings.tools.exposureFile = GetExposureFile();
    MountUploadRoots();
    hostSettings.tools.roots = GetToolRoots();
    const CORE::CString auditDir = CORE::CombinePath( m_stateDir, "audit/mcp" );
    if ( CORE::DirExists( auditDir ) || CORE::CreateDirs( auditDir ) )
        hostSettings.tools.auditFile = CORE::CombinePath( auditDir, "audit.jsonl" );
    m_host = GUCEF_NEW CWorkbenchMcpHost( *m_inbox, hostSettings, pulseGenerator );
    m_host->SetSessionHost( this, &m_confirmation );

    TEventCallback opened( this, &CWorkbenchAgentAccess::OnChannelOpened );
    SubscribeTo( &m_host->GetServer(), COM::CMcpServer::ChannelOpenedEvent, opened );
    TEventCallback closed( this, &CWorkbenchAgentAccess::OnChannelClosed );
    SubscribeTo( &m_host->GetServer(), COM::CMcpServer::ChannelClosedEvent, closed );
    TEventCallback started( this, &CWorkbenchAgentAccess::OnRequestStarted );
    SubscribeTo( &m_host->GetServer(), COM::CMcpServer::RequestStartedEvent, started );
    TEventCallback audit( this, &CWorkbenchAgentAccess::OnAudit );
    SubscribeTo( &m_host->GetServer(), COM::CMcpServer::AuditEvent, audit );
    TEventCallback transportError( this, &CWorkbenchAgentAccess::OnTransportError );
    SubscribeTo( &m_host->GetServer(), COM::CMcpServer::TransportErrorEvent, transportError );
    TEventCallback releasing( this, &CWorkbenchAgentAccess::OnToolSetsReleasing );
    SubscribeTo( m_host, CWorkbenchMcpHost::ToolSetsReleasingEvent, releasing );

    CORE::CString error;
    const bool tcp = CWorkbenchAgentAccessSettings::TransportTcp == m_settings.transport;
    bool ok = tcp ? m_host->AddTcpTransport( (UInt16) m_settings.port, GetTokenFile(), error )
                  : m_host->AddHttpTransport( (UInt16) m_settings.port, GetTokenFile(), error );
    if ( ok )
    {
        CAssetSourcesPane* sources = m_shell->GetSources();
        const ASSETSTORE::TAssetStoreServicePtr localService = GUCEF_NULL == sources ? ASSETSTORE::TAssetStoreServicePtr() : sources->GetOwnServicePtr();
        m_localService = localService.IsNULL() ? GUCEF_NULL : localService.GetPointerAlways();
        m_host->AttachStoreConnection( m_shell->GetStoreConnection(), localService );
        ok = m_host->Start( error );
    }
    if ( !ok )
    {
        const CORE::CString problem = m_problem.IsNULLOrEmpty() ? error : m_problem;
        StopHost( "the endpoint did not start" );
        m_problem = problem;
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, "WorkbenchAgentAccess: The endpoint did not start: " << m_problem );
        return false;
    }
    m_modeId = m_shell->GetFrame()->GetWorkspaces().GetActiveId();
    m_shownPath.Clear();

    // where a client finds the endpoint; the token stays in its own file
    CORE::CDataNode endpoint( CORE::CString::Empty, GUCEF_DATATYPE_OBJECT );
    endpoint.SetAttribute( "transport", m_settings.transport );
    endpoint.SetAttribute( "host", "127.0.0.1" );
    endpoint.SetAttribute( "port", (UInt32) GetPort() );
    endpoint.SetAttribute( "url", GetEndpoint() );
    endpoint.SetAttribute( "tokenFile", GetTokenFile() );
    CORE::CString text;
    const CORE::CString file = CORE::CombinePath( m_stateDir, EndpointFileName );
    CWorkbenchStateFolder stateFolder;
    CORE::CString folderProblem;
    if ( COM::CJsonRpcEndpoint::ToJsonText( endpoint, text ) && stateFolder.Open( m_stateDir, folderProblem ) && stateFolder.Write( EndpointFileName, text ) )
        m_endpointFile = file;
    else
        GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "WorkbenchAgentAccess: The endpoint file " << file << " cannot be written " << folderProblem );
    GUCEF_SYSTEM_LOG( CORE::LOGLEVEL_IMPORTANT, "WorkbenchAgentAccess: Listening on " << GetEndpoint() << " (" << m_settings.transport << "), token file " << GetTokenFile() );
    ++m_clientRevision;
    return true;
}

/*-------------------------------------------------------------------------*/

void
CWorkbenchAgentAccess::MountUploadRoots( void )
{GUCEF_TRACE;

    CORE::CString::StringVector protectedFolders;
    CWorkbenchToolRoots::GetWorkbenchFolders( *m_shell, protectedFolders );
    protectedFolders.push_back( m_stateDir );
    m_roots.SetProtectedFolders( protectedFolders );
    m_roots.Mount( m_settings.uploadRoots, m_rootProblem );
}

/*-------------------------------------------------------------------------*/

ASSETSTORE::TAssetToolRootVector
CWorkbenchAgentAccess::GetToolRoots( void )
{GUCEF_TRACE;

    ASSETSTORE::TAssetToolRootVector roots( m_roots.GetRoots() );
    ASSETSTORE::CAssetToolRoot projectRoot;
    m_packProjectFolder.Clear();
    const CPackProjectSession* session = GUCEF_NULL == m_shell ? GUCEF_NULL : m_shell->GetPackProjectSession();
    if ( GUCEF_NULL != session && session->GetToolRoot( projectRoot ) )
    {
        m_packProjectFolder = projectRoot.vfsPath;
        if ( GUCEF_NULL == ASSETSTORE::CAssetToolRoot::Find( roots, projectRoot.id ) )
            roots.push_back( projectRoot );
        else
            GUCEF_WARNING_LOG( CORE::LOGLEVEL_IMPORTANT, "WorkbenchAgentAccess: An upload folder has the name " << projectRoot.id << ": the tools do not reach the open pack project" );
    }
    return roots;
}

/*-------------------------------------------------------------------------*/

void
CWorkbenchAgentAccess::SyncPackProjectRoot( void )
{GUCEF_TRACE;

    CPackProjectSession* session = m_shell->GetPackProjectSession();
    ASSETSTORE::CAssetToolRoot projectRoot;
    if ( GUCEF_NULL != session )
        session->SetAgentName( m_channels.size() > 1 ? CORE::CString::Empty : m_clientName );
    if ( GUCEF_NULL == session || !session->GetToolRoot( projectRoot ) )
        projectRoot.vfsPath.Clear();
    if ( projectRoot.vfsPath != m_packProjectFolder )
        m_host->SetToolRoots( GetToolRoots() );
}

/*-------------------------------------------------------------------------*/

void
CWorkbenchAgentAccess::StopHost( const CORE::CString& reason )
{GUCEF_TRACE;

    CancelWaiting( reason );
    if ( GUCEF_NULL != m_host )
    {
        // the server cancels what is in flight and closes every channel; the seat goes with the tool set
        m_host->Stop();
        UnsubscribeFrom( &m_host->GetServer() );
        UnsubscribeFrom( m_host );
        m_host->SetSessionHost( GUCEF_NULL, GUCEF_NULL );
        GUCEF_DELETE m_host;
        m_host = GUCEF_NULL;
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
    m_rootProblem.Clear();
    m_confirmation.Clear();
    m_publishedHold = HOLD_NONE;
    if ( !m_endpointFile.IsNULLOrEmpty() )
    {
        CWorkbenchStateFolder stateFolder;
        CORE::CString folderProblem;
        if ( !stateFolder.Open( m_stateDir, folderProblem ) || !stateFolder.Remove( EndpointFileName ) )
            GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "WorkbenchAgentAccess: The endpoint file " << m_endpointFile << " cannot be removed " << folderProblem );
        m_endpointFile.Clear();
    }
    m_channels.clear();
    m_clientName.Clear();
    m_lastCallMs = 0;
    m_localService = GUCEF_NULL;
    m_turnKey.Clear();
    m_packOfShown = CORE::CFutureResult( CORE::TASKSTATUS_UNDEFINED );
    ++m_clientRevision;
}

/*-------------------------------------------------------------------------*/

void
CWorkbenchAgentAccess::CompleteRequestWithError( const COM::CMcpRequestContextPtr& context, const CORE::CString& code, const CORE::CString& reason )
{GUCEF_TRACE;

    if ( context.IsNULL() || context->IsCompleted() || GUCEF_NULL == m_host || GUCEF_NULL == m_host->GetToolSet() )
        return;
    ASSETSTORE::CAssetToolContext& tools = m_host->GetToolSet()->GetRuntime()->GetContext();
    COM::CMcpToolResult result;
    tools.SetError( result, code, reason, true );
    const ASSETSTORE::CAssetToolContext::TContentTagVector tags;
    tools.FinishResult( result, tags );
    COM::CMcpRequestContextPtr completed( context );
    completed->CompleteWithToolResult( result );
}

/*-------------------------------------------------------------------------*/

void
CWorkbenchAgentAccess::CancelWaiting( const CORE::CString& reason )
{GUCEF_TRACE;

    if ( GUCEF_NULL != m_confirmForm )
        m_confirmForm->Close();
    m_asking = false;
    TCommandVector held;
    held.swap( m_held );
    for ( size_t i=0; i<held.size(); ++i )
    {
        held[ i ]->Cancel( reason );
        GUCEF_DELETE held[ i ];
    }
    TQuestionVector questions;
    questions.swap( m_questions );
    for ( size_t i=0; i<questions.size(); ++i )
    {
        if ( GUCEF_NULL != questions[ i ].command )
        {
            questions[ i ].command->Cancel( reason );
            GUCEF_DELETE questions[ i ].command;
        }
        else
        {
            CompleteRequestWithError( questions[ i ].request.context, "busy", "The call was not run: " + reason );
        }
    }
    TRequestVector holds;
    holds.swap( m_poolHolds );
    CWorkbenchAgentConfirmation::SRequest request;
    while ( m_confirmation.TakeDeferred( request ) )
        holds.push_back( request );
    for ( size_t i=0; i<holds.size(); ++i )
        CompleteRequestWithError( holds[ i ].context, "busy", "The call was not run: " + reason );
    AwaitResumes();
}

/*-------------------------------------------------------------------------*/

void
CWorkbenchAgentAccess::AwaitResumes( void )
{GUCEF_TRACE;

    for ( size_t i=0; i<m_resumes.size(); ++i )
    {
        if ( m_resumes[ i ].HasNoFuture() || m_resumes[ i ].IsReady() )
            continue;
        m_resumes[ i ].RequestCancellation();
        if ( !m_resumes[ i ].Await( 5000 ).IsReady() )
            GUCEF_WARNING_LOG( CORE::LOGLEVEL_IMPORTANT, "WorkbenchAgentAccess: A call that was run again did not end in time" );
    }
    m_resumes.clear();
}

/*-------------------------------------------------------------------------*/

void
CWorkbenchAgentAccess::Resume( const CWorkbenchAgentConfirmation::SRequest& request )
{GUCEF_TRACE;

    if ( GUCEF_NULL == m_host || request.context.IsNULL() )
        return;
    COM::CMcpToolEntryPtr entry;
    if ( !m_host->GetServer().GetToolRegistry().TryGet( request.tool, entry ) || entry.IsNULL() )
    {
        CompleteRequestWithError( request.context, "backend-unavailable", "The tool " + request.tool + " is not there any more" );
        return;
    }
    // the call runs again on a pool, the outcome into its request context
    COM::CMcpOperationTaskData data;
    data.operation = COM::CMcpOperationTaskData::OPERATION_TOOL_CALL;
    data.context = request.context;
    data.toolEntry = entry;
    data.arguments = request.arguments;
    CORE::ThreadPoolPtr pool = CORE::CCoreGlobal::Instance()->GetTaskManager().GetOrCreateThreadPool( CWorkbenchToolCommand::FinishPoolName );
    const CORE::CFutureResult future = pool.IsNULL() ? CORE::CFutureResult( CORE::TASKSTATUS_UNDEFINED ) : pool->QueueTask( CWorkbenchAgentResumeTaskConsumer::TaskType, &data );
    if ( future.HasNoFuture() )
    {
        CompleteRequestWithError( request.context, "busy", "The call could not be run again; try again" );
        return;
    }
    m_resumes.push_back( future );
}

/*-------------------------------------------------------------------------*/

bool
CWorkbenchAgentAccess::WriteExposure( CORE::CString& problem )
{GUCEF_TRACE;

    CORE::CDataNode exposure( CORE::CString::Empty, GUCEF_DATATYPE_OBJECT );
    exposure.SetAttribute( "format", ASSETSTORE::CAssetToolsExposure::FormatName );
    exposure.SetAttribute( "version", (UInt32) ASSETSTORE::CAssetToolsExposure::FormatVersion );
    exposure.SetAttribute( "mcpEnabled", true );
    CORE::CDataNode* groups = exposure.AddChild( "toolGroups", GUCEF_DATATYPE_OBJECT );
    CORE::CString::StringVector names;
    CWorkbenchAgentAccessSettings::GetGroupNames( names );
    for ( size_t i=0; i<names.size(); ++i )
        groups->SetAttribute( names[ i ], m_settings.HasGroup( names[ i ] ) );
    exposure.SetAttribute( "profile", GetProfileInForce() );
    CORE::CString text;
    CWorkbenchStateFolder stateFolder;
    CORE::CString folderProblem;
    if ( !COM::CJsonRpcEndpoint::ToJsonText( exposure, text ) || !stateFolder.Open( m_stateDir, folderProblem ) || !stateFolder.Write( ExposureFileName, text ) )
    {
        problem = "the exposure file " + GetExposureFile() + " cannot be written" + ( folderProblem.IsNULLOrEmpty() ? CORE::CString::Empty : ": " + folderProblem );
        return false;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

CORE::CString
CWorkbenchAgentAccess::GetProfileInForce( void ) const
{GUCEF_TRACE;

    if ( !m_settings.followMode || GUCEF_NULL == m_shell || GUCEF_NULL == m_shell->GetFrame() )
        return m_settings.profile;
    const CORE::CString& mode = m_shell->GetFrame()->GetWorkspaces().GetActiveId();
    if ( CRiggingWorkspace::WorkspaceId == mode )
        return ASSETSTORE::CAssetToolsProfile::ProfileRig;
    if ( CAnimatorWorkspace::WorkspaceId == mode )
        return ASSETSTORE::CAssetToolsProfile::ProfileAnim;
    if ( CCatalogWorkspace::WorkspaceId == mode || CImportWorkspace::WorkspaceId == mode )
        return ASSETSTORE::CAssetToolsProfile::ProfileFind;
    return m_settings.profile;
}

/*-------------------------------------------------------------------------*/

const CWorkbenchAgentAccessSettings& CWorkbenchAgentAccess::GetSettings( void ) const { return m_settings; }
const CORE::CString& CWorkbenchAgentAccess::GetProblem( void ) const { return m_problem; }
const CORE::CString& CWorkbenchAgentAccess::GetClientName( void ) const { return m_clientName; }
CWorkbenchMcpHost* CWorkbenchAgentAccess::GetMcpHost( void ) const { return m_host; }
CWorkbenchAgentActivityLog& CWorkbenchAgentAccess::GetActivity( void ) { return m_activity; }
CWorkbenchAgentActivityForm* CWorkbenchAgentAccess::GetActivityForm( void ) const { return m_form; }
CWorkbenchAgentConfirmForm* CWorkbenchAgentAccess::GetConfirmForm( void ) const { return m_confirmForm; }
bool CWorkbenchAgentAccess::IsPaused( void ) const { return m_paused; }
bool CWorkbenchAgentAccess::IsDrivingView( void ) const { return m_driveView; }
UInt32 CWorkbenchAgentAccess::GetHeldCount( void ) const { return (UInt32) ( m_held.size() + m_poolHolds.size() ); }
UInt32 CWorkbenchAgentAccess::GetPendingConfirmationCount( void ) const { return (UInt32) m_questions.size(); }

/*-------------------------------------------------------------------------*/

bool
CWorkbenchAgentAccess::IsRunning( void ) const
{GUCEF_TRACE;

    return GUCEF_NULL != m_host && m_host->IsStarted();
}

/*-------------------------------------------------------------------------*/

CWorkbenchAgentAccess::EState
CWorkbenchAgentAccess::GetState( void ) const
{GUCEF_TRACE;

    if ( !m_settings.enabled )
        return STATE_OFF;
    if ( !IsRunning() )
        return m_problem.IsNULLOrEmpty() ? STATE_OFF : STATE_FAILED;
    if ( !m_channels.empty() || m_host->GetServer().GetInFlightCount() > 0 ||
         ( 0 != m_lastCallMs && CWorkbenchToolRuntime::NowMs() - m_lastCallMs < (UInt64) m_options.presenceMs ) )
        return STATE_CONNECTED;
    return STATE_LISTENING;
}

/*-------------------------------------------------------------------------*/

bool
CWorkbenchAgentAccess::IsBusy( void ) const
{GUCEF_TRACE;

    return IsRunning() && m_host->GetServer().GetInFlightCount() > 0;
}

/*-------------------------------------------------------------------------*/

UInt16
CWorkbenchAgentAccess::GetPort( void ) const
{GUCEF_TRACE;

    if ( GUCEF_NULL == m_host )
        return 0;
    return CWorkbenchAgentAccessSettings::TransportTcp == m_settings.transport ? m_host->GetTcpPort() : m_host->GetHttpPort();
}

/*-------------------------------------------------------------------------*/

CORE::CString
CWorkbenchAgentAccess::GetEndpoint( void ) const
{GUCEF_TRACE;

    const UInt16 port = GetPort();
    if ( 0 == port )
        return CORE::CString::Empty;
    if ( CWorkbenchAgentAccessSettings::TransportTcp == m_settings.transport )
        return "127.0.0.1:" + CORE::UInt32ToString( port );
    return "http://127.0.0.1:" + CORE::UInt32ToString( port ) + "/mcp";
}

/*-------------------------------------------------------------------------*/

CORE::CString
CWorkbenchAgentAccess::GetTokenFile( void ) const
{GUCEF_TRACE;

    return CORE::CombinePath( m_stateDir, TokenFileName );
}

/*-------------------------------------------------------------------------*/

CORE::CString
CWorkbenchAgentAccess::GetEndpointFile( void ) const
{GUCEF_TRACE;

    return m_endpointFile;
}

/*-------------------------------------------------------------------------*/

CORE::CString
CWorkbenchAgentAccess::GetExposureFile( void ) const
{GUCEF_TRACE;

    return CORE::CombinePath( m_stateDir, ExposureFileName );
}

/*-------------------------------------------------------------------------*/

CORE::CString
CWorkbenchAgentAccess::GetSeatHolder( void ) const
{GUCEF_TRACE;

    if ( !IsRunning() || GUCEF_NULL == m_host->GetToolSet() )
        return CORE::CString::Empty;
    UInt64 seat = 0;
    CORE::CString holder;
    return m_host->GetToolSet()->GetRuntime()->HasSeat( seat, holder ) ? holder : CORE::CString::Empty;
}

/*-------------------------------------------------------------------------*/

bool
CWorkbenchAgentAccess::ReleaseSeat( void )
{GUCEF_TRACE;

    if ( !IsRunning() || GUCEF_NULL == m_host->GetToolSet() )
        return false;
    CWorkbenchToolRuntimePtr runtime = m_host->GetToolSet()->GetRuntime();
    if ( !runtime->ReleaseSeatByUser() )
        return false;
    GUCEF_USER_LOG( CORE::LOGLEVEL_NORMAL, "Agent access: the seat was released" );
    ++m_clientRevision;
    return true;
}

/*-------------------------------------------------------------------------*/

CORE::CString
CWorkbenchAgentAccess::DescribeState( void ) const
{GUCEF_TRACE;

    CORE::CString text;
    switch ( GetState() )
    {
        case STATE_FAILED: return "Agent access failed: " + m_problem;
        case STATE_LISTENING: text = "Listening on " + GetEndpoint(); break;
        case STATE_CONNECTED: text = ( m_clientName.IsNULLOrEmpty() ? CORE::CString( "An agent" ) : m_clientName ) + " is connected to " + GetEndpoint(); break;
        default: return "Agent access is off";
    }
    const CORE::CString holder = GetSeatHolder();
    if ( !holder.IsNULLOrEmpty() )
        text += "; " + holder + " holds the seat";
    if ( m_paused )
        text += "; paused";
    if ( !m_rootProblem.IsNULLOrEmpty() )
        text += "; left out: " + m_rootProblem;
    return text;
}

/*-------------------------------------------------------------------------*/

void
CWorkbenchAgentAccess::SetPaused( bool paused )
{GUCEF_TRACE;

    if ( paused == m_paused )
        return;
    m_paused = paused;
    GUCEF_USER_LOG( CORE::LOGLEVEL_NORMAL, "Agent access: " << ( paused ? "paused" : "resumed" ) );
    m_publishedHold = GetHold( false );
    m_confirmation.SetHoldReason( HoldName( m_publishedHold ) );
    UpdateIndicator( true );
}

/*-------------------------------------------------------------------------*/

void
CWorkbenchAgentAccess::SetDriveView( bool drive )
{GUCEF_TRACE;

    if ( drive == m_driveView )
        return;
    m_driveView = drive;
    GUCEF_USER_LOG( CORE::LOGLEVEL_NORMAL, "Agent access: the agent may " << ( drive ? "" : "not " ) << "switch modes" );
}

/*-------------------------------------------------------------------------*/

bool
CWorkbenchAgentAccess::RotateToken( CORE::CString& message )
{GUCEF_TRACE;

    if ( !IsRunning() )
    {
        message = "Agent access is not running: turn it on and apply first";
        return false;
    }
    UInt8 random[ 32 ];
    if ( !CORE::CRandom::GetRandomBytes( random, sizeof( random ) ) )
    {
        message = "No random bytes are available for a token; the token stays";
        return false;
    }
    CORE::CString token;
    CORE::Base64UrlEncode( random, sizeof( random ), token, false );
    ::memset( random, 0, sizeof( random ) );
    // the new token is made as a file of the owner alone (which the VFS cannot do), then takes the place of the old one
    const CORE::CString nextName = TokenFileName + ".new";
    CORE::CString problem;
    CWorkbenchStateFolder stateFolder;
    if ( !stateFolder.Open( m_stateDir, problem ) || !stateFolder.Remove( nextName ) ||
         !CORE::CreateOwnerOnlyFile( GetTokenFile() + ".new", token.C_String(), token.ByteSize() - 1, problem ) ||
         !stateFolder.Replace( nextName, TokenFileName ) )
    {
        stateFolder.Remove( nextName );
        message = "The token file cannot be replaced; the token stays" + ( problem.IsNULLOrEmpty() ? CORE::CString::Empty : ": " + problem );
        return false;
    }
    GUCEF_SYSTEM_LOG( CORE::LOGLEVEL_IMPORTANT, "WorkbenchAgentAccess: The token was replaced; the endpoint is made anew" );
    StopHost( "the token was replaced" );
    const bool started = StartHost();
    UpdateIndicator( true );
    message = started ? "The token was replaced and every agent dropped. Copy the connection command again." :
                        "The token was replaced, but the endpoint did not start: " + m_problem;
    return started;
}

/*-------------------------------------------------------------------------*/

bool
CWorkbenchAgentAccess::MakeConnectionCommand( CORE::CString& command, CORE::CString& problem ) const
{GUCEF_TRACE;

    command.Clear();
    if ( !IsRunning() )
    {
        problem = "Agent access is not listening";
        return false;
    }
    if ( CWorkbenchAgentAccessSettings::TransportTcp == m_settings.transport )
    {
        CORE::CDataNode endpoint( CORE::CString::Empty, GUCEF_DATATYPE_OBJECT );
        endpoint.SetAttribute( "transport", m_settings.transport );
        endpoint.SetAttribute( "host", "127.0.0.1" );
        endpoint.SetAttribute( "port", (UInt32) GetPort() );
        endpoint.SetAttribute( "tokenFile", GetTokenFile() );
        return COM::CJsonRpcEndpoint::ToJsonText( endpoint, command );
    }
    CORE::CDynamicBuffer content;
    if ( !CORE::ReadOwnerOnlyFile( GetTokenFile(), content, problem ) )
        return false;
    const CORE::CString token = WEB::CIMcpHttpAuthenticator::GetTokenOfFileContent( content );
    if ( token.IsNULLOrEmpty() )
    {
        problem = "the token file is empty";
        return false;
    }
    command = "claude mcp add --transport http " + ConnectionName + " " + GetEndpoint() + " --header \"Authorization: Bearer " + token + "\"";
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CWorkbenchAgentAccess::CopyConnectionCommand( CORE::CString& message )
{GUCEF_TRACE;

    CORE::CString command;
    CORE::CString problem;
    if ( !MakeConnectionCommand( command, problem ) )
    {
        message = "Nothing was copied: " + problem;
        return false;
    }
    if ( !GUI::CSecretInput::WriteClipboardText( command ) )
    {
        message = "Nothing was copied: the clipboard is not available";
        return false;
    }
    message = CWorkbenchAgentAccessSettings::TransportTcp == m_settings.transport ?
              "Copied the endpoint; the token is read from " + GetTokenFile() :
              CORE::CString( "Copied. The command holds the token: treat it as a password." );
    GUCEF_SYSTEM_LOG( CORE::LOGLEVEL_NORMAL, "WorkbenchAgentAccess: The connection command was copied to the clipboard" );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CWorkbenchAgentAccess::ShowActivityEntry( UInt32 serial, CORE::CString& message )
{GUCEF_TRACE;

    const CWorkbenchAgentActivityLog::SEntry* entry = m_activity.FindSerial( serial );
    if ( GUCEF_NULL == m_shell || GUCEF_NULL == entry || !entry->CanShow() )
    {
        message = "There is nothing to show for this line";
        return false;
    }
    CWorkbenchAutomation automation( *m_shell );
    CORE::CString problem;
    message.Clear();
    if ( !entry->mode.IsNULLOrEmpty() && !CWorkbenchAutomationResult::IsSuccess( automation.SetMode( entry->mode, problem ) ) )
        message = problem;
    CORE::CString::StringVector joints;
    for ( size_t i=0; i<entry->joints.size(); ++i )
        if ( m_shell->GetModelView().GetSkeletonOverlay().FindJoint( entry->joints[ i ] ) >= 0 )
            joints.push_back( entry->joints[ i ] );
    if ( !joints.empty() && !CWorkbenchAutomationResult::IsSuccess( automation.SetSelection( joints, problem ) ) )
        message = problem;
    else
    if ( !entry->joints.empty() && joints.empty() )
        message = "The bones of this line are not in the model that is shown";
    if ( !entry->clip.IsNULLOrEmpty() && !CWorkbenchAutomationResult::IsSuccess( automation.ShowClip( entry->clip, 0.0f, problem ) ) )
        message = problem;
    return message.IsNULLOrEmpty();
}

/*-------------------------------------------------------------------------*/

bool
CWorkbenchAgentAccess::CanUndoToActivityEntry( UInt32 serial ) const
{GUCEF_TRACE;

    const CWorkbenchAgentActivityLog::SEntry* entry = const_cast< CWorkbenchAgentActivityLog& >( m_activity ).FindSerial( serial );
    if ( GUCEF_NULL == m_shell || GUCEF_NULL == entry || !entry->CanUndo() )
        return false;
    const CRigEditHistory* history = m_shell->GetRigEditSession().GetHistory();
    if ( 0 != entry->rigStep && GUCEF_NULL != history && history->IsApplied( entry->rigStep ) )
        return true;
    CWorkbenchAnimation* animation = m_shell->GetAnimation();
    return 0 != entry->clipStep && GUCEF_NULL != animation && animation->GetAuthoring().IsApplied( entry->clipStep );
}

/*-------------------------------------------------------------------------*/

bool
CWorkbenchAgentAccess::UndoToActivityEntry( UInt32 serial, CORE::CString& message )
{GUCEF_TRACE;

    if ( !CanUndoToActivityEntry( serial ) )
    {
        message = "The change of this line is not applied any more, or its document is not open";
        return false;
    }
    const CWorkbenchAgentActivityLog::SEntry* entry = m_activity.FindSerial( serial );
    const UInt64 rigStep = entry->rigStep;
    const UInt64 clipStep = entry->clipStep;
    // the person undoes, whoever made the steps
    CWorkbenchAutomation automation( *m_shell );
    UInt32 undone = 0;
    CORE::CString problem;
    const CRigEditHistory* history = m_shell->GetRigEditSession().GetHistory();
    while ( 0 != rigStep && GUCEF_NULL != history && history->IsApplied( rigStep ) )
    {
        UInt32 done = 0;
        if ( !CWorkbenchAutomationResult::IsSuccess( automation.UndoRig( 1, done, problem ) ) || 0 == done )
            break;
        ++undone;
        history = m_shell->GetRigEditSession().GetHistory();
    }
    CWorkbenchAnimation* animation = m_shell->GetAnimation();
    while ( 0 != clipStep && GUCEF_NULL != animation && animation->GetAuthoring().IsApplied( clipStep ) )
    {
        UInt32 done = 0;
        if ( !CWorkbenchAutomationResult::IsSuccess( automation.UndoClip( 1, done, problem ) ) || 0 == done )
            break;
        ++undone;
    }
    message = "Undid " + CORE::UInt32ToString( undone ) + ( 1 == undone ? " step" : " steps" ) + "; redo brings them back";
    GUCEF_USER_LOG( CORE::LOGLEVEL_NORMAL, "Agent page: " << message );
    m_activity.Touch();
    return undone > 0;
}

/*-------------------------------------------------------------------------*/

const char*
CWorkbenchAgentAccess::HoldName( EHold hold )
{GUCEF_TRACE;

    switch ( hold )
    {
        case HOLD_PAUSED: return "paused";
        case HOLD_MODAL: return "modal-dialog";
        case HOLD_EDITING: return "user-editing";
        default: return "";
    }
}

/*-------------------------------------------------------------------------*/

CWorkbenchAgentAccess::EHold
CWorkbenchAgentAccess::GetHold( bool withEditing ) const
{GUCEF_TRACE;

    if ( m_paused )
        return HOLD_PAUSED;
    if ( IsUserModalOpen() )
        return HOLD_MODAL;
    if ( withEditing && IsUserEditing() )
        return HOLD_EDITING;
    return HOLD_NONE;
}

/*-------------------------------------------------------------------------*/

bool
CWorkbenchAgentAccess::IsWaitingFull( void ) const
{GUCEF_TRACE;

    return m_held.size() + m_poolHolds.size() + m_questions.size() >= (size_t) MaxWaitingCalls;
}

/*-------------------------------------------------------------------------*/

bool
CWorkbenchAgentAccess::IsUserModalOpen( void ) const
{GUCEF_TRACE;

    GUI::CGUIContext* context = GUCEF_NULL == m_shell ? GUCEF_NULL : m_shell->GetGUIContext();
    if ( GUCEF_NULL == context )
        return false;
    const GUI::CWidget* modal = context->GetModalRoot();
    return GUCEF_NULL != modal && ( GUCEF_NULL == m_confirmForm || modal != m_confirmForm->GetRootWidget() );
}

/*-------------------------------------------------------------------------*/

bool
CWorkbenchAgentAccess::IsUserEditing( void ) const
{GUCEF_TRACE;

    if ( GUCEF_NULL == m_shell )
        return false;
    if ( m_shell->GetJointEditTool().GetGizmo().IsDragging() )
        return true;
    CWorkbenchWeightPaint* paint = m_shell->GetWeightPaint();
    if ( GUCEF_NULL != paint && paint->GetTool().IsStroking() )
        return true;
    if ( CWorkbenchShell::BONETOOL_NONE != m_shell->GetActiveBoneTool() )
        return true;
    const GUI::CTimelineForm* timeline = m_shell->GetTimeline();
    if ( GUCEF_NULL != timeline && timeline->IsDraggingKeys() )
        return true;

    // a text field with the focus in the forms of the rig or the clip
    GUI::CGUIContext* context = m_shell->GetGUIContext();
    GUI::CWidget* focus = GUCEF_NULL != context ? context->GetFocus() : GUCEF_NULL;
    if ( GUCEF_NULL == focus || CORE::StringToBool( focus->GetPropertyRef( GUI::EWidgetProperty_ReadOnly ), false ) )
        return false;
    GUI::CWidgetTypeRegistry& registry = GUI::CGuiGlobal::Instance()->GetWidgetTypeRegistry();
    const CORE::CString& type = focus->GetType();
    if ( !registry.IsA( type, "Editbox" ) && !registry.IsA( type, "TextEditor" ) && !registry.IsA( type, "Spinner" ) )
        return false;
    const GUI::CWorkspace* rigging = m_shell->GetRiggingWorkspace();
    const GUI::CWorkspace* animator = m_shell->GetAnimatorWorkspace();
    const GUI::CWidget* rigRoot = GUCEF_NULL != rigging ? rigging->GetRoot() : GUCEF_NULL;
    const GUI::CWidget* animRoot = GUCEF_NULL != animator ? animator->GetRoot() : GUCEF_NULL;
    for ( const GUI::CWidget* widget = focus; GUCEF_NULL != widget; widget = widget->GetParentWidget() )
        if ( widget == rigRoot || widget == animRoot )
            return widget->IsEffectivelyVisible();
    return false;
}

/*-------------------------------------------------------------------------*/

bool
CWorkbenchAgentAccess::IsUserActive( void ) const
{GUCEF_TRACE;

    return 0 != m_lastInputMs && CWorkbenchToolRuntime::NowMs() - m_lastInputMs < (UInt64) m_options.userActiveMs;
}

/*-------------------------------------------------------------------------*/

void
CWorkbenchAgentAccess::NoteUserInput( void )
{GUCEF_TRACE;

    GUI::CGUIContext* context = m_shell->GetGUIContext();
    if ( GUCEF_NULL != context && context->GetUserInputSerial() != m_inputSerial )
    {
        m_inputSerial = context->GetUserInputSerial();
        m_lastInputMs = CWorkbenchToolRuntime::NowMs();
    }
}

/*-------------------------------------------------------------------------*/

CORE::CString
CWorkbenchAgentAccess::GetWriteHold( void )
{GUCEF_TRACE;

    NoteUserInput();
    return HoldName( GetHold( true ) );
}

/*-------------------------------------------------------------------------*/

void
CWorkbenchAgentAccess::HoldCommand( const CWorkbenchToolCommand& command )
{GUCEF_TRACE;

    CWorkbenchToolCommand* held = static_cast< CWorkbenchToolCommand* >( command.Clone() );
    if ( IsWaitingFull() )
    {
        held->Refuse( *m_automation, "busy", "Too many calls wait for the person; try again later", true );
        GUCEF_DELETE held;
        return;
    }
    m_held.push_back( held );

    const CORE::CString key = CWorkbenchAgentActivityLog::MakeKey( command.GetCall().channelId, command.GetCall().requestId );
    CWorkbenchAgentActivityLog::SEntry& entry = m_activity.GetOrAdd( key );
    entry.tool = command.GetToolName();
    entry.clientName = command.GetCall().clientName;
    if ( entry.change.IsNULLOrEmpty() )
        CWorkbenchAgentActivityLog::Describe( command.GetToolName(), command.GetArguments(), entry );
    SetOutcome( key, "held: " + GetWriteHold() );
}

/*-------------------------------------------------------------------------*/

bool
CWorkbenchAgentAccess::NeedsConfirmation( const CWorkbenchToolCommand& command )
{GUCEF_TRACE;

    // changes of the open document; the publication tools are asked about by the confirmation of the tool context
    if ( CWorkbenchAgentAccessSettings::ConfirmEachWrite != m_settings.confirmWrites )
        return false;
    const CORE::CString& toolName = command.GetToolName();
    const CORE::CString group = CWorkbenchToolCatalogue::GetGroup( toolName );
    if ( CWorkbenchToolCatalogue::GroupRig != group && CWorkbenchToolCatalogue::GroupAnim != group )
        return false;

    // an agent undoes and redoes its own steps only: there is nothing to ask about a step of someone else
    if ( "rig_undo" == toolName && m_shell->GetRigEditSession().GetUndoAuthor() != command.GetAuthor() )
        return false;
    if ( "rig_redo" == toolName && m_shell->GetRigEditSession().GetRedoAuthor() != command.GetAuthor() )
        return false;
    return true;
}

/*-------------------------------------------------------------------------*/

void
CWorkbenchAgentAccess::ConfirmCommand( const CWorkbenchToolCommand& command )
{GUCEF_TRACE;

    SQuestion question;
    question.command = static_cast< CWorkbenchToolCommand* >( command.Clone() );
    if ( IsWaitingFull() )
    {
        question.command->Refuse( *m_automation, "busy", "Too many calls wait for the person; try again later", true );
        GUCEF_DELETE question.command;
        return;
    }
    question.key = CWorkbenchAgentActivityLog::MakeKey( command.GetCall().channelId, command.GetCall().requestId );
    question.tool = command.GetToolName();
    question.clientName = command.GetCall().clientName;
    question.change = CWorkbenchAgentActivityLog::DescribeChange( question.tool, command.GetArguments() );
    question.assetPath = GUCEF_NULL != m_shell ? m_shell->GetShownPath() : CORE::CString::Empty;
    question.askedMs = CWorkbenchToolRuntime::NowMs();
    m_questions.push_back( question );

    CWorkbenchAgentActivityLog::SEntry& entry = m_activity.GetOrAdd( question.key );
    entry.tool = question.tool;
    entry.clientName = question.clientName;
    entry.assetPath = question.assetPath;
    if ( entry.change.IsNULLOrEmpty() )
        CWorkbenchAgentActivityLog::Describe( question.tool, command.GetArguments(), entry );
    SetOutcome( question.key, "waiting for you" );
}

/*-------------------------------------------------------------------------*/

bool
CWorkbenchAgentAccess::MayRun( const CORE::CString& toolName, const CORE::CDataNode& arguments, CORE::CString& code, CORE::CString& reason )
{GUCEF_TRACE;

    if ( ( "mode_set" != toolName && "asset_open" != toolName ) || m_driveView || GUCEF_NULL == m_shell || GUCEF_NULL == m_shell->GetFrame() )
        return true;
    const CORE::CString mode = arguments.GetAttributeValueOrChildValueByName( "mode" ).AsString( CORE::CString::Empty, true );
    const CORE::CString& active = m_shell->GetFrame()->GetWorkspaces().GetActiveId();
    NoteUserInput();
    if ( mode.IsNULLOrEmpty() || mode == active || !IsUserActive() )
        return true;
    code = "user-active";
    reason = "The person is working in the " + active + " mode; try again later, or ask them to let the agent switch modes (page Agent)";
    return false;
}

/*-------------------------------------------------------------------------*/

void
CWorkbenchAgentAccess::OnTurnStarting( const CWorkbenchToolCommand& command )
{GUCEF_TRACE;

    m_turnKey = CWorkbenchAgentActivityLog::MakeKey( command.GetCall().channelId, command.GetCall().requestId );
    CWorkbenchAgentActivityLog::SEntry& entry = m_activity.GetOrAdd( m_turnKey );
    if ( entry.tool.IsNULLOrEmpty() )
    {
        entry.tool = command.GetToolName();
        entry.outcome = "running";
        entry.running = true;
    }
    entry.clientName = command.GetCall().clientName;
    if ( entry.change.IsNULLOrEmpty() && CWorkbenchToolCommand::IsWriteCall( command.GetToolName(), command.GetArguments() ) )
        CWorkbenchAgentActivityLog::Describe( command.GetToolName(), command.GetArguments(), entry );
    if ( entry.assetPath.IsNULLOrEmpty() )
        entry.assetPath = m_shell->GetShownPath();
    if ( !command.GetCall().clientName.IsNULLOrEmpty() && command.GetCall().clientName != m_clientName )
    {
        m_clientName = command.GetCall().clientName;
        ++m_clientRevision;
    }
    // the histories as they are before the turn: the steps it adds are the change of the line
    const CRigEditHistory* history = m_shell->GetRigEditSession().GetHistory();
    m_turnRigCursor = GUCEF_NULL != history ? history->GetCursor() : 0;
    CWorkbenchAnimation* animation = m_shell->GetAnimation();
    m_turnClipSerial = GUCEF_NULL != animation ? animation->GetAuthoring().GetUndoSerial() : 0;
}

/*-------------------------------------------------------------------------*/

void
CWorkbenchAgentAccess::OnTurnEnded( const CWorkbenchToolCommand& command, const COM::CMcpToolResult* result )
{GUCEF_TRACE;

    if ( GUCEF_NULL == m_shell )
        return;
    const CORE::CString key = CWorkbenchAgentActivityLog::MakeKey( command.GetCall().channelId, command.GetCall().requestId );
    CWorkbenchAgentActivityLog::SEntry& entry = m_activity.GetOrAdd( key );
    if ( entry.tool.IsNULLOrEmpty() )
        entry.tool = command.GetToolName();
    if ( key == m_turnKey )
    {
        const CRigEditHistory* history = m_shell->GetRigEditSession().GetHistory();
        if ( 0 == entry.rigStep && GUCEF_NULL != history && history->GetCursor() > m_turnRigCursor && history->GetAuthor( m_turnRigCursor ) == command.GetAuthor() )
            entry.rigStep = history->GetSerial( m_turnRigCursor );
        CWorkbenchAnimation* animation = m_shell->GetAnimation();
        if ( 0 == entry.clipStep && GUCEF_NULL != animation && animation->GetAuthoring().GetUndoSerial() != m_turnClipSerial &&
             animation->GetAuthoring().GetUndoAuthor() == command.GetAuthor() )
            entry.clipStep = animation->GetAuthoring().GetUndoSerial();
        m_turnKey.Clear();
    }
    if ( GUCEF_NULL != result )
    {
        entry.failed = result->isError;
        entry.outcome = result->isError ? ErrorText( *result ) : CORE::CString( "ok" );
        entry.running = false;
    }
    m_activity.Touch();
}

/*-------------------------------------------------------------------------*/

void
CWorkbenchAgentAccess::DescribeSession( CORE::CDataNode& document )
{GUCEF_TRACE;

    if ( GUCEF_NULL == m_shell || GUCEF_NULL == m_shell->GetFrame() )
        return;
    NoteUserInput();
    CORE::CDataNode* user = document.AddChild( "user", GUCEF_DATATYPE_OBJECT );
    user->SetAttribute( "mode", m_shell->GetFrame()->GetWorkspaces().GetActiveId() );
    user->SetAttribute( "gestureActive", IsUserEditing() );
    user->SetAttribute( "active", IsUserActive() );
    user->SetAttribute( "dialogOpen", IsUserModalOpen() );
    CORE::CDataNode* access = document.AddChild( "agentAccess", GUCEF_DATATYPE_OBJECT );
    access->SetAttribute( "paused", m_paused );
    access->SetAttribute( "mayDriveView", m_driveView );
    access->SetAttribute( "confirmWrites", m_settings.confirmWrites );
    access->SetAttribute( "followMode", m_settings.followMode );
}

/*-------------------------------------------------------------------------*/

void
CWorkbenchAgentAccess::SetOutcome( const CORE::CString& key, const CORE::CString& outcome )
{GUCEF_TRACE;

    CWorkbenchAgentActivityLog::SEntry* entry = m_activity.Find( key );
    if ( GUCEF_NULL == entry )
        return;
    entry->outcome = outcome;
    m_activity.Touch();
}

/*-------------------------------------------------------------------------*/

void
CWorkbenchAgentAccess::Update( void )
{GUCEF_TRACE;

    if ( GUCEF_NULL == m_shell )
        return;
    NoteUserInput();
    if ( IsRunning() )
    {
        const EHold poolHold = GetHold( false );
        if ( poolHold != m_publishedHold )
        {
            m_publishedHold = poolHold;
            m_confirmation.SetHoldReason( HoldName( poolHold ) );
        }
        TakeStartedCalls();
        TakeDeferredCalls();
        ProcessPoolHolds();
        ProcessHeldCommands();
        ProcessQuestions();
        for ( size_t i=m_resumes.size(); i>0; --i )
            if ( m_resumes[ i-1 ].IsReady() )
                m_resumes.erase( m_resumes.begin() + ( i-1 ) );

        const CORE::CString& mode = m_shell->GetFrame()->GetWorkspaces().GetActiveId();
        if ( mode != m_modeId )
        {
            m_modeId = mode;
            CORE::CString problem;
            if ( m_settings.followMode && WriteExposure( problem ) )
                m_host->ReloadExposure();
        }
        CAssetSourcesPane* sources = m_shell->GetSources();
        if ( GUCEF_NULL != sources && static_cast< const void* >( sources->GetOwnServicePtr().IsNULL() ? GUCEF_NULL : sources->GetOwnServicePtr().GetPointerAlways() ) != m_localService )
        {
            const ASSETSTORE::TAssetStoreServicePtr localService = sources->GetOwnServicePtr();
            m_localService = localService.IsNULL() ? GUCEF_NULL : localService.GetPointerAlways();
            m_host->AttachStoreConnection( m_shell->GetStoreConnection(), localService );
        }
        SyncPackProjectRoot();
        SyncOpenAsset();
    }
    UpdateIndicator( false );
    if ( GUCEF_NULL != m_form )
        m_form->Update();
}

/*-------------------------------------------------------------------------*/

void
CWorkbenchAgentAccess::TakeStartedCalls( void )
{GUCEF_TRACE;

    COM::CMcpRequestContextPtr context;
    CORE::CString tool;
    while ( m_confirmation.TakeStarted( context, tool ) )
    {
        // a call that already ended has its line from the audit
        const CORE::CString key = CWorkbenchAgentActivityLog::MakeKey( context->GetChannelId(), context->GetRequestId().AsString() );
        if ( context->IsCompleted() || GUCEF_NULL != m_activity.Find( key ) )
            continue;
        CWorkbenchAgentActivityLog::SEntry& entry = m_activity.GetOrAdd( key );
        entry.tool = CWorkbenchAgentActivityLog::CleanName( tool );
        entry.clientName = CWorkbenchTool::GetClientName( *context );
        entry.outcome = "running";
        entry.running = true;
        m_activity.Touch();
    }
}

/*-------------------------------------------------------------------------*/

void
CWorkbenchAgentAccess::TakeDeferredCalls( void )
{GUCEF_TRACE;

    CWorkbenchAgentConfirmation::SRequest request;
    while ( m_confirmation.TakeDeferred( request ) )
    {
        const CORE::CString key = CWorkbenchAgentActivityLog::MakeKey( request.context->GetChannelId(), request.context->GetRequestId().AsString() );
        if ( IsWaitingFull() )
        {
            m_confirmation.Decide( request, ASSETSTORE::CIAssetToolConfirmation::VERDICT_REFUSE, "busy", "Too many calls wait for the person; try again later" );
            Resume( request );
            continue;
        }
        if ( CWorkbenchAgentConfirmation::KIND_HOLD == request.kind )
        {
            m_poolHolds.push_back( request );
            CWorkbenchAgentActivityLog::SEntry& held = m_activity.GetOrAdd( key );
            held.tool = request.tool;
            held.clientName = CWorkbenchTool::GetClientName( *request.context );
            SetOutcome( key, "held: " + request.what );
            continue;
        }
        SQuestion question;
        question.request = request;
        question.key = key;
        question.tool = request.tool;
        question.clientName = CWorkbenchTool::GetClientName( *request.context );
        question.change = request.what;
        question.askedMs = CWorkbenchToolRuntime::NowMs();
        m_questions.push_back( question );
        CWorkbenchAgentActivityLog::SEntry& entry = m_activity.GetOrAdd( key );
        entry.tool = question.tool;
        entry.clientName = question.clientName;
        entry.change = request.what.Length() > 300 ? request.what.SubstrToIndex( 300, true ) + "..." : request.what;
        SetOutcome( key, "waiting for you" );
    }
}

/*-------------------------------------------------------------------------*/

void
CWorkbenchAgentAccess::ProcessPoolHolds( void )
{GUCEF_TRACE;

    if ( m_poolHolds.empty() )
        return;
    const UInt64 now = CWorkbenchToolRuntime::NowMs();
    for ( size_t i=0; i<m_poolHolds.size(); )
    {
        const CWorkbenchAgentConfirmation::SRequest request = m_poolHolds[ i ];
        if ( request.context->IsCancellationRequested() )
        {
            m_poolHolds.erase( m_poolHolds.begin() + i );
            continue;
        }
        const EHold hold = GetHold( false );
        if ( HOLD_NONE != hold && now - request.startedMs < (UInt64) m_options.inboxWaitMs )
        {
            ++i;
            continue;
        }
        m_poolHolds.erase( m_poolHolds.begin() + i );
        if ( HOLD_NONE == hold )
            m_confirmation.Decide( request, ASSETSTORE::CIAssetToolConfirmation::VERDICT_ALLOW, CORE::CString::Empty, CORE::CString::Empty );
        else
            m_confirmation.Decide( request, ASSETSTORE::CIAssetToolConfirmation::VERDICT_REFUSE, "busy",
                                   CORE::CString( HoldName( hold ) ) + ": " + ( HOLD_PAUSED == hold ? "the person paused the agent" : "the person has a dialog open" ) + "; try again later" );
        Resume( request );
    }
}

/*-------------------------------------------------------------------------*/

void
CWorkbenchAgentAccess::ProcessHeldCommands( void )
{GUCEF_TRACE;

    if ( m_held.empty() )
        return;
    const UInt64 now = CWorkbenchToolRuntime::NowMs();
    const bool free = HOLD_NONE == GetHold( true );
    for ( size_t i=0; i<m_held.size(); )
    {
        CWorkbenchToolCommand* command = m_held[ i ];
        const bool abandoned = command->IsAbandoned();
        if ( !abandoned && !free && now - command->GetCall().holdSinceMs < (UInt64) m_options.inboxWaitMs )
        {
            ++i;
            continue;
        }
        m_held.erase( m_held.begin() + i );
        // a job that was cancelled stops its work in its turn; a request that went away needs no turn
        if ( abandoned && !command->IsJob() )
        {
            command->Cancel( "the caller stopped it" );
        }
        else
        {
            command->Release();
            CWorkbenchToolRuntimePtr runtime = m_host->GetToolSet()->GetRuntime();
            if ( !runtime->Post( *command ) )
                command->Cancel( "the workbench takes no calls now" );
        }
        GUCEF_DELETE command;
    }
}

/*-------------------------------------------------------------------------*/

void
CWorkbenchAgentAccess::DeleteQuestion( size_t index )
{GUCEF_TRACE;

    GUCEF_DELETE m_questions[ index ].command;
    m_questions.erase( m_questions.begin() + index );
}

/*-------------------------------------------------------------------------*/

void
CWorkbenchAgentAccess::ProcessQuestions( void )
{GUCEF_TRACE;

    if ( m_questions.empty() )
        return;
    const UInt64 now = CWorkbenchToolRuntime::NowMs();
    if ( m_asking && ( GUCEF_NULL == m_confirmForm || !m_confirmForm->IsOpen() ) )
        m_asking = false;
    for ( size_t i=0; i<m_questions.size(); )
    {
        SQuestion& question = m_questions[ i ];
        const bool gone = GUCEF_NULL != question.command ? question.command->IsAbandoned() : question.request.context->IsCancellationRequested();
        const bool late = now - question.askedMs >= (UInt64) m_options.confirmTimeoutMs;
        if ( !gone && !late )
        {
            ++i;
            continue;
        }
        if ( 0 == i && m_asking )
        {
            m_confirmForm->Close();
            m_asking = false;
        }
        const CORE::CString code = gone ? CORE::CString( "cancelled" ) : CORE::CString( "not-confirmed" );
        const CORE::CString reason = gone ? CORE::CString( "The call was stopped while the person was asked" ) :
                                     "The person did not answer within " + CORE::UInt32ToString( m_options.confirmTimeoutMs / 1000 ) + " seconds: nothing was changed";
        SetOutcome( question.key, code + ": " + reason );
        if ( GUCEF_NULL != question.command )
        {
            question.command->Refuse( *m_automation, code, reason, true );
        }
        else
        if ( !gone )
        {
            m_confirmation.Decide( question.request, ASSETSTORE::CIAssetToolConfirmation::VERDICT_REFUSE, code, reason );
            Resume( question.request );
        }
        DeleteQuestion( i );
    }
    if ( m_questions.empty() || m_asking )
        return;
    SQuestion& next = m_questions.front();
    const EHold hold = GetHold( true );
    if ( HOLD_NONE == hold )
    {
        ShowQuestion();
        return;
    }
    // what keeps the person from being asked keeps the change from being made, for as long as other writes are held
    if ( 0 == next.blockedSinceMs )
    {
        next.blockedSinceMs = now;
        return;
    }
    if ( now - next.blockedSinceMs < (UInt64) m_options.inboxWaitMs )
        return;
    const CORE::CString reason = CORE::CString( HoldName( hold ) ) + ": the person cannot be asked now; try again later";
    SetOutcome( next.key, "busy: " + reason );
    if ( GUCEF_NULL != next.command )
    {
        next.command->Refuse( *m_automation, "busy", reason, true );
    }
    else
    {
        m_confirmation.Decide( next.request, ASSETSTORE::CIAssetToolConfirmation::VERDICT_REFUSE, "busy", reason );
        Resume( next.request );
    }
    DeleteQuestion( 0 );
}

/*-------------------------------------------------------------------------*/

void
CWorkbenchAgentAccess::ShowQuestion( void )
{GUCEF_TRACE;

    if ( m_questions.empty() || GUCEF_NULL == m_confirmForm )
        return;
    SQuestion& question = m_questions.front();
    question.blockedSinceMs = 0;
    const CORE::CString asset = AssetName( question.assetPath );
    // a whole sentence with and without a name: a publication or a removal names what it works on in the text below
    const CORE::CString heading = question.clientName + " asks to " + ( asset.IsNULLOrEmpty() ? CORE::CString( "make this change:" ) : "change " + asset + ":" );
    CORE::CString change = question.change + "\n\nTool: " + question.tool;
    if ( !question.assetPath.IsNULLOrEmpty() )
        change += "\nAsset: " + question.assetPath;
    if ( m_questions.size() > 1 )
        change += "\n" + CORE::UInt32ToString( (UInt32) m_questions.size() - 1 ) + " more questions wait";
    const CORE::CString hint = "Nothing changes until you allow it. Without an answer within " + CORE::UInt32ToString( m_options.confirmTimeoutMs / 1000 ) + " seconds it is refused.";
    m_asking = m_confirmForm->Open( heading, change, hint );
}

/*-------------------------------------------------------------------------*/

void
CWorkbenchAgentAccess::AnswerQuestion( bool allow )
{GUCEF_TRACE;

    if ( !m_asking || m_questions.empty() || !IsRunning() )
        return;
    m_asking = false;
    SQuestion& question = m_questions.front();
    const CORE::CString refusal = "The person denied the change: nothing was changed";
    SetOutcome( question.key, allow ? CORE::CString( "allowed" ) : "not-confirmed: " + refusal );
    if ( GUCEF_NULL != question.command )
    {
        CWorkbenchToolRuntimePtr runtime = m_host->GetToolSet()->GetRuntime();
        const COM::CMcpRequestContextPtr& context = question.command->GetRequestContext();
        if ( !context.IsNULL() )
        {
            ASSETSTORE::CAssetToolSet* assets = m_host->GetAssetToolSet();
            ( GUCEF_NULL != assets ? assets->GetContext() : runtime->GetContext() ).AddAuditNote( *context, "elicitationOutcome", allow ? "accepted" : "declined" );
        }
        if ( !allow )
        {
            question.command->Refuse( *m_automation, "not-confirmed", refusal, false );
        }
        else
        if ( TrimPath( question.assetPath ) != TrimPath( m_shell->GetShownPath() ) )
        {
            question.command->Refuse( *m_automation, "change-conflict", "The open asset changed while the person was asked; read it again", true );
        }
        else
        {
            question.command->SetConfirmed();
            if ( !runtime->Post( *question.command ) )
                question.command->Cancel( "the workbench takes no calls now" );
        }
    }
    else
    {
        m_confirmation.Decide( question.request, allow ? ASSETSTORE::CIAssetToolConfirmation::VERDICT_ALLOW : ASSETSTORE::CIAssetToolConfirmation::VERDICT_REFUSE,
                               "not-confirmed", refusal );
        Resume( question.request );
    }
    DeleteQuestion( 0 );
    UpdateIndicator( false );
}

/*-------------------------------------------------------------------------*/

void
CWorkbenchAgentAccess::SyncOpenAsset( void )
{GUCEF_TRACE;

    if ( GUCEF_NULL == m_host->GetToolSet() )
        return;
    const CORE::CString& shown = m_shell->GetShownPath();
    if ( shown != m_shownPath )
    {
        // an asset the person opened is the open asset of the session too, with its place in the store for the content gate
        m_shownPath = shown;
        m_packOfShown = CORE::CFutureResult( CORE::TASKSTATUS_UNDEFINED );
        CWorkbenchToolRuntimePtr runtime = m_host->GetToolSet()->GetRuntime();
        const CWorkbenchToolRuntime::SOpenAsset open = runtime->GetOpenAsset();
        if ( TrimPath( open.vfsPath ) == TrimPath( shown ) && !open.storeAssetId.IsNULLOrEmpty() )
            return;
        CWorkbenchToolRuntime::SOpenAsset next;
        next.vfsPath = shown;
        runtime->SetOpenAsset( next );
        CRigEditSession::SPlace place;
        ASSETSTORE::TAssetStoreServicePtr service = runtime->GetContext().GetServicePtr();
        if ( !shown.IsNULLOrEmpty() && !service.IsNULL() && m_shell->GetRigEditPlace( shown, place ) && !place.quickLook && !place.servicePath.IsNULLOrEmpty() )
        {
            m_shownAssetPath = place.assetPath;
            m_packOfShown = service->FindPackOfPathAsync( place.servicePath );
        }
        return;
    }
    if ( m_packOfShown.HasNoFuture() || !m_packOfShown.IsReady() )
        return;
    const CORE::CFutureResult answered = m_packOfShown;
    m_packOfShown = CORE::CFutureResult( CORE::TASKSTATUS_UNDEFINED );
    ASSETSTORE::CAssetPackRecord pack;
    if ( !ASSETSTORE::CIAssetStoreService::TryGetFutureResult( answered, pack ) || pack.m_packId.IsNULLOrEmpty() )
        return;
    // asset_open knows the very asset it opened: what it recorded meanwhile stays
    const CWorkbenchToolRuntime::SOpenAsset recorded = m_host->GetToolSet()->GetRuntime()->GetOpenAsset();
    if ( TrimPath( recorded.vfsPath ) == TrimPath( shown ) && !recorded.storeAssetId.IsNULLOrEmpty() )
        return;
    CWorkbenchToolRuntime::SOpenAsset open;
    open.vfsPath = shown;
    open.storePackId = pack.m_packId;
    open.storeAssetId = ASSETSTORE::CAssetPackIndexLoader::MakeResourceId( pack.m_packId, m_shownAssetPath );
    open.stage = CAssetMounter::NormalizePath( m_shell->GetStoreOriginal( shown ) ) == CAssetMounter::NormalizePath( shown ) ? "source" : "intermediate";
    CWorkbenchToolRuntimePtr runtime = m_host->GetToolSet()->GetRuntime();
    runtime->SetOpenAsset( open );
}

/*-------------------------------------------------------------------------*/

void
CWorkbenchAgentAccess::UpdateIndicator( bool force )
{GUCEF_TRACE;

    const EState state = GetState();
    UInt32 badge = 0;
    if ( !m_questions.empty() )
        badge = 1;
    else
    if ( !m_held.empty() || !m_poolHolds.empty() )
        badge = 3;
    else
    if ( IsBusy() )
        badge = 2;
    UInt64 seat = 0;
    CORE::CString holder;
    const bool seated = IsRunning() && GUCEF_NULL != m_host->GetToolSet() && m_host->GetToolSet()->GetRuntime()->HasSeat( seat, holder );
    const UInt32 shown = (UInt32) state | ( m_paused ? 0x10 : 0 ) | ( badge << 5 ) | ( seated ? 0x100 : 0 );
    if ( !force && shown == m_indicator && m_clientRevision == m_indicatorClientRevision )
        return;
    m_indicator = shown;
    m_indicatorClientRevision = m_clientRevision;
    CWorkbenchFrame* frame = GUCEF_NULL != m_shell ? m_shell->GetFrame() : GUCEF_NULL;
    GUI::CStatusStripForm* strip = GUCEF_NULL != frame ? frame->GetStatusStrip() : GUCEF_NULL;
    if ( GUCEF_NULL == strip )
        return;
    const bool running = STATE_LISTENING == state || STATE_CONNECTED == state;
    CORE::CString text;
    if ( STATE_FAILED == state )
        text = "Agent: failed";
    else
    if ( running && m_paused )
        text = "Agent paused";
    else
    if ( STATE_LISTENING == state )
        text = "Agent: listening";
    else
    if ( STATE_CONNECTED == state )
        text = "Agent: " + ( m_clientName.IsNULLOrEmpty() ? CORE::CString( "connected" ) : ( m_clientName.Length() > 24 ? m_clientName.SubstrToIndex( 24, true ) + "..." : m_clientName ) );
    const char* const badges[ 4 ] = { "", "asks", "busy", "held" };
    strip->SetCellText( CWorkbenchShell::StatusCellAgent, text );
    strip->SetCellBadge( CWorkbenchShell::StatusCellAgent, running ? badges[ badge ] : "" );
    strip->SetCellTooltip( CWorkbenchShell::StatusCellAgent, DescribeState() + ": click for the page Agent" );
    strip->SetCellAction( CWorkbenchShell::StatusCellAgent, running ? CORE::CString( m_paused ? "Resume" : "Pause" ) : CORE::CString::Empty,
                          m_paused ? "Lets the held and new changes of agents run again" : "Holds every change of agents; reading goes on" );
}

/*-------------------------------------------------------------------------*/

void
CWorkbenchAgentAccess::OnChannelOpened( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData )
{GUCEF_TRACE;

    const COM::TMcpChannelEventData* info = static_cast< const COM::TMcpChannelEventData* >( eventData );
    if ( GUCEF_NULL != info && COM::CIMcpTransport::StreamableHttpTransportName != info->GetData().transport )
    {
        m_channels[ info->GetData().channelId ] = CORE::CString::Empty;
        ++m_clientRevision;
    }
}

/*-------------------------------------------------------------------------*/

void
CWorkbenchAgentAccess::OnChannelClosed( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData )
{GUCEF_TRACE;

    const COM::TMcpChannelEventData* info = static_cast< const COM::TMcpChannelEventData* >( eventData );
    if ( GUCEF_NULL != info && m_channels.erase( info->GetData().channelId ) > 0 )
    {
        if ( m_channels.empty() && CWorkbenchAgentAccessSettings::TransportTcp == m_settings.transport )
            m_lastCallMs = 0;
        ++m_clientRevision;
    }
}

/*-------------------------------------------------------------------------*/

void
CWorkbenchAgentAccess::OnRequestStarted( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData )
{GUCEF_TRACE;

    const COM::TMcpRequestEventData* info = static_cast< const COM::TMcpRequestEventData* >( eventData );
    if ( GUCEF_NULL == info )
        return;
    // the line of a call is made where its tool is known: its turn, its start on the pool, its question or its end
    m_lastCallMs = CWorkbenchToolRuntime::NowMs();
}

/*-------------------------------------------------------------------------*/

void
CWorkbenchAgentAccess::OnAudit( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData )
{GUCEF_TRACE;

    const COM::TMcpAuditEventData* data = static_cast< const COM::TMcpAuditEventData* >( eventData );
    if ( GUCEF_NULL == data )
        return;
    const COM::CMcpAuditRecord& record = data->GetData();
    if ( COM::MCP_OUTCOME_REFUSED == record.outcome )
    {
        CWorkbenchAgentActivityLog::SEntry& entry = m_activity.Add();
        entry.outcome = "refused: " + record.refusalReason;
        entry.failed = true;
        m_activity.Touch();
        return;
    }
    m_lastCallMs = CWorkbenchToolRuntime::NowMs();
    CORE::CString name = record.clientName;
    for ( size_t i=0; name.IsNULLOrEmpty() && i<record.scopes.size(); ++i )
        if ( 0 == record.scopes[ i ].HasSubstr( CWorkbenchAgentAuthenticator::UserAgentScopePrefix ) )
            name = record.scopes[ i ].CutChars( CWorkbenchAgentAuthenticator::UserAgentScopePrefix.Length(), true );
    if ( !name.IsNULLOrEmpty() )
    {
        name = CWorkbenchTool::SanitiseClientName( name );
        TChannelNameMap::iterator channel = m_channels.find( record.channelId );
        if ( channel != m_channels.end() )
            (*channel).second = name;
        if ( name != m_clientName )
        {
            m_clientName = name;
            ++m_clientRevision;
        }
    }
    if ( COM::CMcpMethods::ToolsCall != record.method )
        return;
    CWorkbenchAgentActivityLog::SEntry& entry = m_activity.GetOrAdd( CWorkbenchAgentActivityLog::MakeKey( record.channelId, record.requestId ) );
    if ( entry.tool.IsNULLOrEmpty() )
        entry.tool = CWorkbenchAgentActivityLog::CleanName( record.target );
    if ( entry.clientName.IsNULLOrEmpty() )
        entry.clientName = name.IsNULLOrEmpty() ? m_clientName : name;
    entry.arguments = record.argumentsPreview;
    entry.durationMs = record.durationInMs;
    entry.running = false;
    const bool undecided = entry.outcome.IsNULLOrEmpty() || "running" == entry.outcome || "allowed" == entry.outcome || 0 == entry.outcome.HasSubstr( "held" );
    switch ( record.outcome )
    {
        case COM::MCP_OUTCOME_COMPLETE:
            if ( undecided )
                entry.outcome = "ok";
            break;
        case COM::MCP_OUTCOME_TOOL_ERROR:
            if ( !entry.failed && ( undecided || "ok" == entry.outcome ) )
                entry.outcome = "error";
            entry.failed = true;
            break;
        case COM::MCP_OUTCOME_PROTOCOL_ERROR:
            entry.outcome = "refused" + ( record.decisionReason.IsNULLOrEmpty() ? CORE::CString::Empty : ": " + record.decisionReason );
            entry.failed = true;
            break;
        default:
            entry.outcome = COM::McpRequestOutcomeToString( record.outcome );
            entry.failed = true;
            break;
    }
    m_activity.Touch();
}

/*-------------------------------------------------------------------------*/

void
CWorkbenchAgentAccess::OnTransportError( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData )
{GUCEF_TRACE;

    const CORE::TCloneableString* problem = static_cast< const CORE::TCloneableString* >( eventData );
    if ( GUCEF_NULL != problem && !IsRunning() )
        m_problem = problem->GetData();
}

/*-------------------------------------------------------------------------*/

void
CWorkbenchAgentAccess::OnToolSetsReleasing( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData )
{GUCEF_TRACE;

    // the tool sets that hold the waiting calls go: they are answered first
    CancelWaiting( "the tools are made anew; try again" );
    m_shownPath.Clear();
    m_packOfShown = CORE::CFutureResult( CORE::TASKSTATUS_UNDEFINED );
}

/*-------------------------------------------------------------------------*/

void
CWorkbenchAgentAccess::OnConfirmAnswered( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData )
{GUCEF_TRACE;

    const CORE::TCloneableBool* allow = static_cast< const CORE::TCloneableBool* >( eventData );
    AnswerQuestion( GUCEF_NULL != allow && allow->GetData() );
}

/*-------------------------------------------------------------------------*/

void
CWorkbenchAgentAccess::OnStripAction( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData )
{GUCEF_TRACE;

    const CORE::TCloneableString* cell = static_cast< const CORE::TCloneableString* >( eventData );
    if ( GUCEF_NULL != cell && CWorkbenchShell::StatusCellAgent == cell->GetData() )
        SetPaused( !m_paused );
}

/*-------------------------------------------------------------------------*/

void
CWorkbenchAgentAccess::OnSettingsRequested( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData )
{GUCEF_TRACE;

    if ( GUCEF_NULL != m_shell )
        m_shell->ExecuteAction( CWorkbenchShell::ActionSettings );
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CWorkbenchAgentAccess::GetClassTypeName( void ) const
{GUCEF_TRACE;

    static const CORE::CString classTypeName = "GUCEF::ASSETWORKBENCH::CWorkbenchAgentAccess";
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
