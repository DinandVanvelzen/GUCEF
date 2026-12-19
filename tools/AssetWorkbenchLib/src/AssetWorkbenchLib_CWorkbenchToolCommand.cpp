/*
 *  AssetWorkbenchLib: the command of a call of an MCP tool of the workbench, run on the main thread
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

#ifndef GUCEF_CORE_CDEFERREDTASK_H
#include "gucefCORE_CDeferredTask.h"
#define GUCEF_CORE_CDEFERREDTASK_H
#endif /* GUCEF_CORE_CDEFERREDTASK_H ? */

#ifndef GUCEF_CORE_CGENERICCALLBACKTASKCONSUMER_H
#include "gucefCORE_CGenericCallbackTaskConsumer.h"
#define GUCEF_CORE_CGENERICCALLBACKTASKCONSUMER_H
#endif /* GUCEF_CORE_CGENERICCALLBACKTASKCONSUMER_H ? */

#ifndef ASSETWORKBENCHLIB_CIWORKBENCHSESSIONHOST_H
#include "AssetWorkbenchLib_CIWorkbenchSessionHost.h"
#define ASSETWORKBENCHLIB_CIWORKBENCHSESSIONHOST_H
#endif /* ASSETWORKBENCHLIB_CIWORKBENCHSESSIONHOST_H ? */

#ifndef ASSETWORKBENCHLIB_CWORKBENCHAUTOMATION_H
#include "AssetWorkbenchLib_CWorkbenchAutomation.h"
#define ASSETWORKBENCHLIB_CWORKBENCHAUTOMATION_H
#endif /* ASSETWORKBENCHLIB_CWORKBENCHAUTOMATION_H ? */

#ifndef ASSETWORKBENCHLIB_CWORKBENCHTOOLCATALOGUE_H
#include "AssetWorkbenchLib_CWorkbenchToolCatalogue.h"
#define ASSETWORKBENCHLIB_CWORKBENCHTOOLCATALOGUE_H
#endif /* ASSETWORKBENCHLIB_CWORKBENCHTOOLCATALOGUE_H ? */

#ifndef ASSETWORKBENCHLIB_CWORKBENCHCAPABILITYGATE_H
#include "AssetWorkbenchLib_CWorkbenchCapabilityGate.h"
#define ASSETWORKBENCHLIB_CWORKBENCHCAPABILITYGATE_H
#endif /* ASSETWORKBENCHLIB_CWORKBENCHCAPABILITYGATE_H ? */

#ifndef ASSETWORKBENCHLIB_CWORKBENCHGLOBAL_H
#include "AssetWorkbenchLib_CWorkbenchGlobal.h"
#define ASSETWORKBENCHLIB_CWORKBENCHGLOBAL_H
#endif /* ASSETWORKBENCHLIB_CWORKBENCHGLOBAL_H ? */

#ifndef ASSETWORKBENCHLIB_CWORKBENCHSTAGEBACKENDREGISTRY_H
#include "AssetWorkbenchLib_CWorkbenchStageBackendRegistry.h"
#define ASSETWORKBENCHLIB_CWORKBENCHSTAGEBACKENDREGISTRY_H
#endif /* ASSETWORKBENCHLIB_CWORKBENCHSTAGEBACKENDREGISTRY_H ? */

#include "AssetWorkbenchLib_CWorkbenchToolCommand.h"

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

const CORE::CString CWorkbenchToolCommand::FinishPoolName = "AssetWorkbench.McpFinish";

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

/** The end of a result with pictures, on a task of the pool: the content gate of FinishResult() asks the asset store service */
class CFinishTask : public CORE::CDeferredTask
{
    public:

    CFinishTask( const CWorkbenchToolRuntimePtr& runtime, const COM::CMcpRequestContextPtr& context, bool isJob, const CORE::CFutureResultSource& job,
                 const COM::CMcpToolResult& result, const ASSETSTORE::CAssetToolContext::TContentTagVector& tags )
        : CORE::CDeferredTask()
        , m_runtime( runtime )
        , m_context( context )
        , m_isJob( isJob )
        , m_job( job )
        , m_result( result )
        , m_tags( tags )
    {
    }

    CFinishTask( const CFinishTask& src )
        : CORE::CDeferredTask( src )
        , m_runtime( src.m_runtime )
        , m_context( src.m_context )
        , m_isJob( src.m_isJob )
        , m_job( src.m_job )
        , m_result( src.m_result )
        , m_tags( src.m_tags )
    {
    }

    virtual CORE::CICloneable* Clone( void ) const GUCEF_VIRTUAL_OVERRIDE
    {
        return GUCEF_NEW CFinishTask( *this );
    }

    virtual void Invoke( void ) GUCEF_VIRTUAL_OVERRIDE
    {
        m_runtime->GetContext().FinishResult( m_result, m_tags );
        if ( m_isJob )
            m_job.Complete( GUCEF_NEW COM::CMcpToolResult( m_result ), true );
        else
            m_context->CompleteWithToolResult( m_result );
    }

    private:

    CFinishTask& operator=( const CFinishTask& src );

    CWorkbenchToolRuntimePtr m_runtime;
    COM::CMcpRequestContextPtr m_context;
    bool m_isJob;
    CORE::CFutureResultSource m_job;
    COM::CMcpToolResult m_result;
    ASSETSTORE::CAssetToolContext::TContentTagVector m_tags;
};

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CWorkbenchToolCommand::CWorkbenchToolCommand( const COM::CIMcpToolPtr& tool                  ,
                                              const CWorkbenchToolRuntimePtr& runtime         ,
                                              const COM::CMcpRequestContextPtr& context       ,
                                              const CORE::CDataNode& arguments                ,
                                              const CWorkbenchTool::SCall& call               )
    : CWorkbenchAutomationCommand( "mcp " + context->GetTargetName() )
    , m_tool( tool )
    , m_runtime( runtime )
    , m_context( context )
    , m_isJob( false )
    , m_job()
    , m_resultKey()
    , m_arguments( arguments )
    , m_call( call )
    , m_hasResult( false )
    , m_handedOn( false )
    , m_result()
    , m_tags()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CWorkbenchToolCommand::CWorkbenchToolCommand( const COM::CIMcpToolPtr& tool                  ,
                                              const CWorkbenchToolRuntimePtr& runtime         ,
                                              const CORE::CFutureResultSource& job            ,
                                              const CORE::CString& resultKey                  ,
                                              const CORE::CDataNode& arguments                ,
                                              const CWorkbenchTool::SCall& call               )
    : CWorkbenchAutomationCommand( "job " + static_cast< const CWorkbenchTool* >( tool.GetPointerAlways() )->GetName() )
    , m_tool( tool )
    , m_runtime( runtime )
    , m_context()
    , m_isJob( true )
    , m_job( job )
    , m_resultKey( resultKey )
    , m_arguments( arguments )
    , m_call( call )
    , m_hasResult( false )
    , m_handedOn( false )
    , m_result()
    , m_tags()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CWorkbenchToolCommand::CWorkbenchToolCommand( const CWorkbenchToolCommand& src )
    : CWorkbenchAutomationCommand( src )
    , m_tool( src.m_tool )
    , m_runtime( src.m_runtime )
    , m_context( src.m_context )
    , m_isJob( src.m_isJob )
    , m_job( src.m_job )
    , m_resultKey( src.m_resultKey )
    , m_arguments( src.m_arguments )
    , m_call( src.m_call )
    , m_hasResult( false )
    , m_handedOn( false )
    , m_result()
    , m_tags()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CWorkbenchToolCommand::~CWorkbenchToolCommand()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CORE::CICloneable*
CWorkbenchToolCommand::Clone( void ) const
{GUCEF_TRACE;

    return GUCEF_NEW CWorkbenchToolCommand( *this );
}

/*-------------------------------------------------------------------------*/

bool
CWorkbenchToolCommand::IsCancellationRequested( void ) const
{GUCEF_TRACE;

    // a session job looks at its cancellation itself, so the work it started is stopped
    if ( m_isJob )
        return false;
    return m_context->IsCancellationRequested();
}

/*-------------------------------------------------------------------------*/

void
CWorkbenchToolCommand::ReportProgress( void )
{GUCEF_TRACE;

    if ( !m_isJob || !m_call.state.IsAttribute( "progressTotal" ) )
        return;
    m_runtime->GetJobs().SetProgress( m_resultKey                                                     ,
                                      m_call.state.GetAttributeValue( "progressDone" ).AsUInt64( 0 )   ,
                                      m_call.state.GetAttributeValue( "progressTotal" ).AsUInt64( 0 )  ,
                                      m_call.state.GetAttributeValue( "progressNote" ).AsString()      );
}

/*-------------------------------------------------------------------------*/

void
CWorkbenchToolCommand::Execute( CWorkbenchAutomation& automation, CWorkbenchAutomationResult& result )
{GUCEF_TRACE;

    CWorkbenchTool* tool = static_cast< CWorkbenchTool* >( m_tool.GetPointerAlways() );
    ASSETSTORE::CAssetToolContext& context = m_runtime->GetContext();
    m_result = COM::CMcpToolResult();
    m_tags.clear();
    result.status = CWorkbenchAutomationResult::STATUS_OK;
    if ( m_runtime->IsClosed() )
    {
        context.SetError( m_result, "backend-unavailable", "The session tools were stopped; try again later", true );
        m_hasResult = true;
        return;
    }
    if ( m_isJob && m_job.IsCancellationRequested() )
    {
        tool->CancelRun( automation, m_call );
        tool->RevertRun( automation, m_call );
        context.SetError( m_result, "cancelled", "The job was cancelled", true );
        m_hasResult = true;
        return;
    }
    const UInt64 now = CWorkbenchToolRuntime::NowMs();
    const CWorkbenchToolRuntime::SSettings& settings = m_runtime->GetSettings();
    if ( 0 == m_call.attempt && !m_call.released && now - m_call.postedMs > (UInt64) settings.inboxWaitMs )
    {
        context.SetError( m_result, "busy", "The workbench did not get to the call within " + CORE::UInt32ToString( settings.inboxWaitMs ) + " ms (inbox-wait); try again", true );
        m_hasResult = true;
        return;
    }
    if ( 0 == m_call.attempt )
    {
        // a tool that needs a capability the target lacks, or a target that is not loaded or has no window, answers with that
        CWorkbenchGlobal* global = CWorkbenchGlobal::Instance();
        CORE::CString unavailable;
        if ( !CWorkbenchCapabilityGate::CheckToolCall( automation.GetShell().GetBackend(), GUCEF_NULL != global ? &global->GetStageBackendRegistry() : GUCEF_NULL,
                                                       tool->GetName(), m_arguments, unavailable ) )
        {
            context.SetError( m_result, "not-possible", unavailable, false );
            m_hasResult = true;
            return;
        }
    }
    CIWorkbenchSessionHost* host = m_runtime->GetSessionHost();
    const bool write = GUCEF_NULL != host && IsWriteCall( tool->GetName(), m_arguments );
    if ( write )
    {
        const CORE::CString hold = host->GetWriteHold();
        if ( !hold.IsNULLOrEmpty() )
        {
            if ( 0 == m_call.holdSinceMs )
                m_call.holdSinceMs = now;
            if ( now - m_call.holdSinceMs < (UInt64) settings.inboxWaitMs )
            {
                host->HoldCommand( *this );
                m_handedOn = true;
                return;
            }
            if ( m_call.attempt > 0 )
                tool->CancelRun( automation, m_call );
            context.SetError( m_result, "busy", hold + ": " + ( "paused" == hold ? "the person paused the agent" :
                              ( "modal-dialog" == hold ? "the person has a dialog open" : "the person is editing" ) ) + ( m_call.attempt > 0 ? ", the rest of the call was stopped" : "" ) +
                              "; try again later", true );
            m_hasResult = true;
            return;
        }
        m_call.holdSinceMs = 0;
    }
    if ( 0 == m_call.attempt && CWorkbenchToolCatalogue::IsWriteTool( tool->GetName() ) )
    {
        CORE::CString holder;
        if ( !m_runtime->TakeSeat( m_call.seatId, m_call.clientName, now, holder ) )
        {
            context.SetError( m_result, "busy", "seat-taken: " + holder + " is changing the session; read tools still work", true );
            m_hasResult = true;
            return;
        }
    }
    if ( write && 0 == m_call.attempt )
    {
        if ( !m_call.confirmed && host->NeedsConfirmation( *this ) )
        {
            host->ConfirmCommand( *this );
            m_handedOn = true;
            return;
        }
        CORE::CString code;
        CORE::CString reason;
        if ( !host->MayRun( tool->GetName(), m_arguments, code, reason ) )
        {
            context.SetError( m_result, code, reason, true );
            m_hasResult = true;
            return;
        }
    }
    if ( GUCEF_NULL != host )
        host->OnTurnStarting( *this );
    const bool audited = !m_isJob && CWorkbenchToolCatalogue::IsWriteTool( tool->GetName() );
    if ( audited && 0 == m_call.attempt )
    {
        const CWorkbenchToolRuntime::SOpenAsset open = m_runtime->GetOpenAsset();
        if ( !open.storeAssetId.IsNULLOrEmpty() )
            context.AddAuditNote( *m_context, "openAsset", open.storeAssetId );
        context.AddAuditNote( *m_context, "revisionBefore", CORE::UInt32ToString( automation.GetShell().GetRigEditSession().GetRevision() ) );
        // also for a client that names itself outside of the request (the User-Agent of the HTTP transport)
        if ( !m_call.clientName.IsNULLOrEmpty() )
            context.AddAuditNote( *m_context, "authorClient", m_call.clientName );
    }
    const bool lastTurn = now >= m_call.deadlineMs;
    const CWorkbenchTool::EStep step = tool->Run( automation, m_arguments, m_call, lastTurn, m_result, m_tags );
    ReportProgress();
    if ( audited && ( CWorkbenchTool::STEP_WAIT != step || lastTurn ) )
        context.AddAuditNote( *m_context, "revisionAfter", CORE::UInt32ToString( automation.GetShell().GetRigEditSession().GetRevision() ) );
    if ( CWorkbenchTool::STEP_WAIT == step && !lastTurn )
    {
        if ( GUCEF_NULL != host )
            host->OnTurnEnded( *this, GUCEF_NULL );
        CWorkbenchToolCommand next( *this );
        ++next.m_call.attempt;
        if ( m_runtime->Post( next ) )
        {
            m_handedOn = true;
            return;
        }
        m_result = COM::CMcpToolResult();
        m_tags.clear();
        context.SetError( m_result, "backend-unavailable", "The session tools were stopped; try again later", true );
    }
    m_hasResult = true;
}

/*-------------------------------------------------------------------------*/

void
CWorkbenchToolCommand::Complete( const CWorkbenchAutomationResult& result )
{GUCEF_TRACE;

    if ( m_handedOn )
        return;
    if ( !m_hasResult )
    {
        m_result = COM::CMcpToolResult();
        m_tags.clear();
        m_runtime->GetContext().SetError( m_result, "failed", result.message.IsNULLOrEmpty() ? CORE::CString( "The call failed" ) : result.message, false );
    }
    Finish();
}

/*-------------------------------------------------------------------------*/

void
CWorkbenchToolCommand::Cancel( const CORE::CString& reason )
{GUCEF_TRACE;

    CWorkbenchAutomationCommand::Cancel( reason );
    m_result = COM::CMcpToolResult();
    m_tags.clear();
    m_runtime->GetContext().SetError( m_result, "busy", "The call was not run: " + reason, true );
    Finish();
}

/*-------------------------------------------------------------------------*/

void
CWorkbenchToolCommand::Finish( void )
{GUCEF_TRACE;

    CIWorkbenchSessionHost* host = m_runtime->GetSessionHost();
    if ( GUCEF_NULL != host )
        host->OnTurnEnded( *this, &m_result );
    if ( m_tags.empty() )
    {
        m_runtime->GetContext().FinishResult( m_result, m_tags );
        if ( m_isJob )
            m_job.Complete( GUCEF_NEW COM::CMcpToolResult( m_result ), true );
        else
            m_context->CompleteWithToolResult( m_result );
        return;
    }
    CORE::ThreadPoolPtr pool = CORE::CCoreGlobal::Instance()->GetTaskManager().GetOrCreateThreadPool( FinishPoolName );
    CFinishTask* task = GUCEF_NEW CFinishTask( m_runtime, m_context, m_isJob, m_job, m_result, m_tags );
    if ( pool.IsNULL() || !pool->QueueTask( CORE::CGenericCallbackTaskConsumer::TaskType, task, GUCEF_NULL, true ).HasAFuture() )
    {
        GUCEF_DELETE task;
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, "CWorkbenchToolCommand: The result of " << GetName() << " could not be finished on the pool" );
        m_result = COM::CMcpToolResult();
        m_tags.clear();
        m_runtime->GetContext().SetError( m_result, "busy", "The result could not be finished; try again", true );
        m_runtime->GetContext().FinishResult( m_result, m_tags );
        if ( m_isJob )
            m_job.Complete( GUCEF_NEW COM::CMcpToolResult( m_result ), true );
        else
            m_context->CompleteWithToolResult( m_result );
    }
}

bool
CWorkbenchToolCommand::IsWriteCall( const CORE::CString& toolName, const CORE::CDataNode& arguments )
{GUCEF_TRACE;

    return CWorkbenchToolCatalogue::IsWriteTool( toolName ) && !arguments.GetAttributeValueOrChildValueByName( "dryRun" ).AsBool( false, true );
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CWorkbenchToolCommand::GetToolName( void ) const
{GUCEF_TRACE;

    return static_cast< const CWorkbenchTool* >( m_tool.GetPointerAlways() )->GetName();
}

/*-------------------------------------------------------------------------*/

const CORE::CDataNode& CWorkbenchToolCommand::GetArguments( void ) const { return m_arguments; }
const CWorkbenchTool::SCall& CWorkbenchToolCommand::GetCall( void ) const { return m_call; }
const COM::CMcpRequestContextPtr& CWorkbenchToolCommand::GetRequestContext( void ) const { return m_context; }
bool CWorkbenchToolCommand::IsJob( void ) const { return m_isJob; }

/*-------------------------------------------------------------------------*/

bool
CWorkbenchToolCommand::IsAbandoned( void ) const
{GUCEF_TRACE;

    return m_isJob ? m_job.IsCancellationRequested() : m_context->IsCancellationRequested();
}

/*-------------------------------------------------------------------------*/

void
CWorkbenchToolCommand::Release( void )
{GUCEF_TRACE;

    m_call.released = true;
}

/*-------------------------------------------------------------------------*/

void
CWorkbenchToolCommand::SetConfirmed( void )
{GUCEF_TRACE;

    m_call.confirmed = true;
    m_call.released = true;
}

/*-------------------------------------------------------------------------*/

void
CWorkbenchToolCommand::Refuse( CWorkbenchAutomation& automation, const CORE::CString& code, const CORE::CString& message, bool retryable )
{GUCEF_TRACE;

    if ( m_call.attempt > 0 )
        static_cast< CWorkbenchTool* >( m_tool.GetPointerAlways() )->CancelRun( automation, m_call );
    m_result = COM::CMcpToolResult();
    m_tags.clear();
    m_runtime->GetContext().SetError( m_result, code, message, retryable );
    m_hasResult = true;
    Finish();
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETWORKBENCH */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
