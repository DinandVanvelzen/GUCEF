/*
 *  AssetWorkbenchLib: the task consumer of a session job of the workbench tools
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

#ifndef GUCEF_MT_DVMTOSWRAP_H
#include "gucefMT_dvmtoswrap.h"
#define GUCEF_MT_DVMTOSWRAP_H
#endif /* GUCEF_MT_DVMTOSWRAP_H ? */

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_CORE_CTASK_H
#include "gucefCORE_CTask.h"
#define GUCEF_CORE_CTASK_H
#endif /* GUCEF_CORE_CTASK_H ? */

#ifndef GUCEF_CORE_CFUTURERESULTSOURCE_H
#include "gucefCORE_CFutureResultSource.h"
#define GUCEF_CORE_CFUTURERESULTSOURCE_H
#endif /* GUCEF_CORE_CFUTURERESULTSOURCE_H ? */

#ifndef GUCEF_ASSETSTORE_CASSETTOOLJOBTASKCONSUMER_H
#include "gucefASSETSTORE_CAssetToolJobTaskConsumer.h"
#define GUCEF_ASSETSTORE_CASSETTOOLJOBTASKCONSUMER_H
#endif /* GUCEF_ASSETSTORE_CASSETTOOLJOBTASKCONSUMER_H ? */

#ifndef ASSETWORKBENCHLIB_CWORKBENCHAUTOMATION_H
#include "AssetWorkbenchLib_CWorkbenchAutomation.h"
#define ASSETWORKBENCHLIB_CWORKBENCHAUTOMATION_H
#endif /* ASSETWORKBENCHLIB_CWORKBENCHAUTOMATION_H ? */

#ifndef ASSETWORKBENCHLIB_CWORKBENCHSESSIONJOBTASKDATA_H
#include "AssetWorkbenchLib_CWorkbenchSessionJobTaskData.h"
#define ASSETWORKBENCHLIB_CWORKBENCHSESSIONJOBTASKDATA_H
#endif /* ASSETWORKBENCHLIB_CWORKBENCHSESSIONJOBTASKDATA_H ? */

#ifndef ASSETWORKBENCHLIB_CWORKBENCHTOOLCOMMAND_H
#include "AssetWorkbenchLib_CWorkbenchToolCommand.h"
#define ASSETWORKBENCHLIB_CWORKBENCHTOOLCOMMAND_H
#endif /* ASSETWORKBENCHLIB_CWORKBENCHTOOLCOMMAND_H ? */

#include "AssetWorkbenchLib_CWorkbenchSessionJobTaskConsumer.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETWORKBENCH {

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

const UInt32 CycleDelayInMs = 20;

/** The longest a cancelled job waits for the main thread to say how far the work got */
const UInt32 CancelAnswerWaitInMs = 5000;

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CWorkbenchSessionJobTaskConsumer::CWorkbenchSessionJobTaskConsumer( void )
    : CORE::CTaskConsumer()
    , m_runtime()
    , m_taskTypeName()
    , m_kind()
    , m_resultKey()
    , m_future( CORE::TASKSTATUS_UNDEFINED )
    , m_cancelSent( false )
    , m_ended( false )
    , m_lastDone( 0 )
    , m_lastTotal( 0 )
    , m_lastNote()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CWorkbenchSessionJobTaskConsumer::CWorkbenchSessionJobTaskConsumer( const CWorkbenchToolRuntimePtr& runtime, const CORE::CString& taskTypeName )
    : CORE::CTaskConsumer()
    , m_runtime( runtime )
    , m_taskTypeName( taskTypeName )
    , m_kind()
    , m_resultKey()
    , m_future( CORE::TASKSTATUS_UNDEFINED )
    , m_cancelSent( false )
    , m_ended( false )
    , m_lastDone( 0 )
    , m_lastTotal( 0 )
    , m_lastNote()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CWorkbenchSessionJobTaskConsumer::~CWorkbenchSessionJobTaskConsumer()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CORE::CString
CWorkbenchSessionJobTaskConsumer::GetType( void ) const
{GUCEF_TRACE;

    return m_taskTypeName;
}

/*-------------------------------------------------------------------------*/

bool
CWorkbenchSessionJobTaskConsumer::OnTaskStart( CORE::CTaskPtr task )
{GUCEF_TRACE;

    // a pool may hand this consumer the next task: every task starts from nothing
    m_kind.Clear();
    m_resultKey.Clear();
    m_future = CORE::CFutureResult( CORE::TASKSTATUS_UNDEFINED );
    m_cancelSent = false;
    m_ended = false;
    m_lastDone = 0;
    m_lastTotal = 0;
    m_lastNote.Clear();

    if ( !CORE::CTaskConsumer::OnTaskStart( task ) )
        return false;
    const CWorkbenchSessionJobTaskData* data = task.IsNULL() ? GUCEF_NULL : CORE::CICloneable::CloneableAs< CWorkbenchSessionJobTaskData >( task->GetTaskData() );
    if ( GUCEF_NULL == data || m_runtime.IsNULL() )
    {
        if ( !task.IsNULL() )
            task->SetTaskStatusExtraInfo( "failed: the session job has no data or no tool set" );
        return false;
    }
    m_kind = data->kind;
    m_resultKey = data->resultKey;
    if ( m_runtime->IsClosed() )
    {
        task->SetTaskStatusExtraInfo( "backend-unavailable: the session tools were stopped" );
        return false;
    }
    COM::CIMcpToolPtr tool = m_runtime->GetTool( m_kind );
    if ( tool.IsNULL() )
    {
        task->SetTaskStatusExtraInfo( "failed: " + m_kind + " is not a tool of the session" );
        return false;
    }

    CWorkbenchTool::SCall call;
    call.clientName = data->clientName;
    call.channelId = data->channelId;
    call.seatId = data->seatId;
    call.requestId = data->requestId;
    call.postedMs = CWorkbenchToolRuntime::NowMs();
    call.deadlineMs = call.postedMs + m_runtime->GetSettings().jobTimeoutMs;
    call.state = data->state;
    CORE::CFutureResultSource completion;
    m_future = completion.GetFuture();
    CWorkbenchToolCommand command( tool, m_runtime, completion, m_resultKey, data->arguments, call );
    command.SetAuthor( CWorkbenchAutomation::MakeAgentAuthor( call.clientName ) );
    if ( !m_runtime->Post( command ) )
    {
        task->SetTaskStatusExtraInfo( "backend-unavailable: the workbench takes no work now" );
        return false;
    }
    GUCEF_DEBUG_LOG( CORE::LOGLEVEL_NORMAL, "WorkbenchSessionJob: " << m_kind << " started for " << call.clientName );
    return true;
}

/*-------------------------------------------------------------------------*/

void
CWorkbenchSessionJobTaskConsumer::ReportProgress( void )
{GUCEF_TRACE;

    UInt64 done = 0;
    UInt64 total = 0;
    CORE::CString note;
    if ( !m_runtime->GetJobs().GetProgress( m_resultKey, done, total, note ) )
        return;
    if ( done == m_lastDone && total == m_lastTotal && note == m_lastNote )
        return;
    m_lastDone = done;
    m_lastTotal = total;
    m_lastNote = note;
    ReportRunProgress( done, total, m_runtime->GetContext().GetRedaction().ForResult( note ).SubstrToIndex( 400, true ) );
}

/*-------------------------------------------------------------------------*/

bool
CWorkbenchSessionJobTaskConsumer::OnTaskCycle( CORE::CTaskPtr task )
{GUCEF_TRACE;

    if ( m_runtime.IsNULL() )
        return true;

    // asked to cancel: the work is told, and the task is not done (see the class description)
    if ( task->IsCancellationRequested() )
    {
        CancelWork();
        return false;
    }

    ReportProgress();
    if ( !m_future.IsReady() && !m_future.HasNoFuture() )
    {
        MT::ThreadDelay( CycleDelayInMs );
        return false;
    }

    m_ended = true;
    COM::CMcpToolResult result;
    CORE::CTaskPtr completed = m_future.GetResult( 0 );
    const COM::CMcpToolResult* data = completed.IsNULL() ? GUCEF_NULL : CORE::CICloneable::CloneableAs< COM::CMcpToolResult >( completed->GetTaskData() );
    if ( GUCEF_NULL == data )
    {
        ReportRunResultDocument( ASSETSTORE::CAssetToolJobTaskConsumer::FailureReferencePrefix + "failed:The workbench ended the work without a result" );
        task->SetTaskStatusExtraInfo( "failed: the workbench ended the work without a result" );
        return true;
    }
    result = *data;
    m_runtime->GetJobs().SetResult( m_resultKey, result );
    if ( result.isError )
    {
        const CORE::CDataNode* error = result.hasStructuredContent ? result.structuredContent.FindChild( "error" ) : GUCEF_NULL;
        CORE::CString code = GUCEF_NULL == error ? CORE::CString( "failed" ) : error->GetAttributeValueOrChildValueByName( "code" ).AsString( "failed", true );
        CORE::CString message = GUCEF_NULL == error ? CORE::CString::Empty : error->GetAttributeValueOrChildValueByName( "message" ).AsString( CORE::CString::Empty, true );
        message = m_runtime->GetContext().GetRedaction().ForResult( message ).SubstrToIndex( 400, true );
        ReportRunResultDocument( ASSETSTORE::CAssetToolJobTaskConsumer::FailureReferencePrefix + code + ":" + message );
        task->SetTaskStatusExtraInfo( code + ": " + message );
        return true;
    }
    task->SetTaskStatusExtraInfo( m_kind + " done" );
    return true;
}

/*-------------------------------------------------------------------------*/

void
CWorkbenchSessionJobTaskConsumer::CancelWork( void )
{GUCEF_TRACE;

    if ( m_cancelSent || m_ended )
        return;
    m_cancelSent = true;
    if ( !m_future.HasNoFuture() )
        m_future.RequestCancellation();
}

/*-------------------------------------------------------------------------*/

void
CWorkbenchSessionJobTaskConsumer::OnTaskEnding( CORE::CTaskPtr task, bool willBeForced )
{GUCEF_TRACE;

    // the run ends without this consumer having seen the work end: a cancellation. The main thread is either stopping the
    // work (it answers cancelled) or had carried it out already, which the run then reports
    if ( !willBeForced && !m_ended && !m_runtime.IsNULL() && !task.IsNULL() && task->IsCancellationRequested() && m_future.HasAFuture() )
    {
        CancelWork();
        const UInt64 started = MT::PrecisionTickCount();
        while ( !m_future.IsReady() && !m_runtime->IsClosed() && MT::PrecisionTimerTicksToMs( MT::PrecisionTickCount() - started ) < CancelAnswerWaitInMs )
            MT::ThreadDelay( 5 );
        if ( m_future.IsReady() )
        {
            CORE::CTaskPtr completed = m_future.GetResult( 0 );
            const COM::CMcpToolResult* data = completed.IsNULL() ? GUCEF_NULL : CORE::CICloneable::CloneableAs< COM::CMcpToolResult >( completed->GetTaskData() );
            if ( GUCEF_NULL != data && !data->isError )
            {
                m_ended = true;
                m_runtime->GetJobs().SetResult( m_resultKey, *data );
                ReportRunResultDocument( ASSETSTORE::CAssetToolJobTaskConsumer::CompletedReference );
                task->SetTaskStatusExtraInfo( m_kind + " done: the cancellation came after the work had ended" );
                GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "WorkbenchSessionJob: " << m_kind << " had been carried out when its cancellation arrived" );
            }
        }
    }
    CORE::CTaskConsumer::OnTaskEnding( task, willBeForced );
}

/*-------------------------------------------------------------------------*/

void
CWorkbenchSessionJobTaskConsumer::OnTaskEnded( CORE::CTaskPtr task, bool wasForced )
{GUCEF_TRACE;

    // a task that ends before the work did (a stop of the scheduler) leaves no work running on the main thread
    CancelWork();
    CORE::CTaskConsumer::OnTaskEnded( task, wasForced );
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CWorkbenchSessionJobTaskConsumer::GetClassTypeName( void ) const
{GUCEF_TRACE;

    static const CORE::CString classTypeName = "GUCEF::ASSETWORKBENCH::CWorkbenchSessionJobTaskConsumer";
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
