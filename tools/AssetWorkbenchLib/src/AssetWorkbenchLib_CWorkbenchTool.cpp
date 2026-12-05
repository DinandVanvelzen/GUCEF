/*
 *  AssetWorkbenchLib: the base of the MCP tools of the session of the workbench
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

#ifndef GUCEF_COM_CMCPJOBBRIDGE_H
#include "gucefCOM_CMcpJobBridge.h"
#define GUCEF_COM_CMCPJOBBRIDGE_H
#endif /* GUCEF_COM_CMCPJOBBRIDGE_H ? */

#ifndef ASSETWORKBENCHLIB_CWORKBENCHAGENTAUTHENTICATOR_H
#include "AssetWorkbenchLib_CWorkbenchAgentAuthenticator.h"
#define ASSETWORKBENCHLIB_CWORKBENCHAGENTAUTHENTICATOR_H
#endif /* ASSETWORKBENCHLIB_CWORKBENCHAGENTAUTHENTICATOR_H ? */

#ifndef ASSETWORKBENCHLIB_CWORKBENCHSESSIONJOBTASKDATA_H
#include "AssetWorkbenchLib_CWorkbenchSessionJobTaskData.h"
#define ASSETWORKBENCHLIB_CWORKBENCHSESSIONJOBTASKDATA_H
#endif /* ASSETWORKBENCHLIB_CWORKBENCHSESSIONJOBTASKDATA_H ? */

#ifndef ASSETWORKBENCHLIB_CWORKBENCHSESSIONJOBRESULTBUILDER_H
#include "AssetWorkbenchLib_CWorkbenchSessionJobResultBuilder.h"
#define ASSETWORKBENCHLIB_CWORKBENCHSESSIONJOBRESULTBUILDER_H
#endif /* ASSETWORKBENCHLIB_CWORKBENCHSESSIONJOBRESULTBUILDER_H ? */

#ifndef ASSETWORKBENCHLIB_CWORKBENCHAUTOMATION_H
#include "AssetWorkbenchLib_CWorkbenchAutomation.h"
#define ASSETWORKBENCHLIB_CWORKBENCHAUTOMATION_H
#endif /* ASSETWORKBENCHLIB_CWORKBENCHAUTOMATION_H ? */

#ifndef ASSETWORKBENCHLIB_CWORKBENCHTOOLCATALOGUE_H
#include "AssetWorkbenchLib_CWorkbenchToolCatalogue.h"
#define ASSETWORKBENCHLIB_CWORKBENCHTOOLCATALOGUE_H
#endif /* ASSETWORKBENCHLIB_CWORKBENCHTOOLCATALOGUE_H ? */

#ifndef ASSETWORKBENCHLIB_CWORKBENCHTOOLCOMMAND_H
#include "AssetWorkbenchLib_CWorkbenchToolCommand.h"
#define ASSETWORKBENCHLIB_CWORKBENCHTOOLCOMMAND_H
#endif /* ASSETWORKBENCHLIB_CWORKBENCHTOOLCOMMAND_H ? */

#include "AssetWorkbenchLib_CWorkbenchTool.h"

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

/** A VFS path without a leading separator, as the shell shows it */
CORE::CString
TrimPath( const CORE::CString& path )
{
    return ( !path.IsNULLOrEmpty() && '/' == path.C_String()[ 0 ] ) ? CORE::CString( path.C_String() + 1 ) : path;
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CWorkbenchTool::SCall::SCall( void )
    : clientName()
    , channelId( 0 )
    , seatId( 0 )
    , requestId()
    , holdSinceMs( 0 )
    , released( false )
    , confirmed( false )
    , attempt( 0 )
    , postedMs( 0 )
    , deadlineMs( 0 )
    , gateChecked( false )
    , gateAllowed( false )
    , gateReason()
    , gatePath()
    , gateTag()
    , state( CORE::CString::Empty, GUCEF_DATATYPE_OBJECT )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CWorkbenchTool::CWorkbenchTool( CWorkbenchToolRuntimePtr runtime, const CORE::CString& name )
    : ASSETSTORE::CAssetToolBase( runtime->GetContext(), name )
    , m_runtime( runtime )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CWorkbenchTool::~CWorkbenchTool()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

bool
CWorkbenchTool::GetDescriptor( COM::CMcpToolDescriptor& descriptor ) const
{GUCEF_TRACE;

    return CWorkbenchToolCatalogue::BuildDescriptor( m_name, descriptor );
}

/*-------------------------------------------------------------------------*/

const CWorkbenchToolRuntimePtr&
CWorkbenchTool::GetRuntime( void ) const
{GUCEF_TRACE;

    return m_runtime;
}

/*-------------------------------------------------------------------------*/

CORE::CString
CWorkbenchTool::SanitiseClientName( const CORE::CString& name )
{GUCEF_TRACE;

    CORE::CString clean;
    const char* text = name.C_String();
    const UInt32 bytes = name.ByteSize() > 0 ? name.ByteSize() - 1 : 0;
    for ( UInt32 i=0; i<bytes && clean.ByteSize() <= 64; ++i )
    {
        const char c = text[ i ];
        if ( ( c >= 'a' && c <= 'z' ) || ( c >= 'A' && c <= 'Z' ) || ( c >= '0' && c <= '9' ) || '.' == c || '_' == c || '-' == c )
            clean += c;
    }
    return clean.IsNULLOrEmpty() ? CORE::CString( "unnamed" ) : clean;
}

/*-------------------------------------------------------------------------*/

CORE::CString
CWorkbenchTool::GetClientName( const COM::CMcpRequestContext& context )
{GUCEF_TRACE;

    // a client names itself in the request; a legacy client over HTTP does not, so its User-Agent stands in
    CORE::CString name = context.GetMeta().GetClientInfo().name;
    if ( name.IsNULLOrEmpty() )
    {
        const CORE::CString::StringVector& scopes = context.GetPrincipal().scopes;
        for ( size_t i=0; i<scopes.size(); ++i )
            if ( 0 == scopes[ i ].HasSubstr( CWorkbenchAgentAuthenticator::UserAgentScopePrefix ) )
                name = scopes[ i ].CutChars( CWorkbenchAgentAuthenticator::UserAgentScopePrefix.Length(), true );
    }
    return SanitiseClientName( name );
}

/*-------------------------------------------------------------------------*/

bool
CWorkbenchTool::Validate( const CORE::CDataNode& arguments, CORE::CString& problem ) const
{GUCEF_TRACE;

    return true;
}

/*-------------------------------------------------------------------------*/

bool
CWorkbenchTool::MakesPictures( void ) const
{GUCEF_TRACE;

    return false;
}

/*-------------------------------------------------------------------------*/

bool
CWorkbenchTool::Prepare( const CORE::CDataNode& arguments, SCall& call, CORE::CString& code, CORE::CString& problem )
{GUCEF_TRACE;

    return true;
}

/*-------------------------------------------------------------------------*/

bool
CWorkbenchTool::RunsAsJob( const CORE::CDataNode& arguments ) const
{GUCEF_TRACE;

    return false;
}

/*-------------------------------------------------------------------------*/

void
CWorkbenchTool::CancelRun( CWorkbenchAutomation& automation, SCall& call )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

void
CWorkbenchTool::RevertRun( CWorkbenchAutomation& automation, SCall& call )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

void
CWorkbenchTool::SetProgress( SCall& call, UInt64 done, UInt64 total, const CORE::CString& note )
{GUCEF_TRACE;

    call.state.SetAttribute( "progressDone", done );
    call.state.SetAttribute( "progressTotal", total );
    call.state.SetAttribute( "progressNote", note );
}

/*-------------------------------------------------------------------------*/

COM::EMcpExecuteResult
CWorkbenchTool::StartJob( COM::CMcpRequestContext& context, const CORE::CDataNode& arguments, const SCall& call,
                          COM::CMcpJobBridge& bridge, const CORE::CString& taskTypeName, COM::CMcpToolResult& result, SCallState& state )
{GUCEF_TRACE;

    const COM::CMcpPrincipal& principal = context.GetPrincipal();
    const CORE::CString requestKey = GetStringArgument( arguments, "requestKey" );
    const CORE::CString digest = ASSETSTORE::CAssetToolContext::DigestArguments( arguments );

    CWorkbenchSessionJobTaskData data( taskTypeName );
    data.kind = m_name;
    data.resultKey = ASSETSTORE::CAssetToolContext::MakeHandle();
    data.clientName = call.clientName;
    data.channelId = call.channelId;
    data.seatId = call.seatId;
    data.requestId = call.requestId;
    data.arguments = arguments;
    data.state = call.state;

    CORE::CJobDefinition definition;
    definition.SetTaskTypeName( taskTypeName );
    definition.SetLaneName( CWorkbenchSessionJobTaskData::LaneName );
    CORE::CDataNode payload;
    data.ToPayload( payload );
    definition.SetPayload( payload );

    COM::CMcpJobInfo job;
    CORE::CString error;
    COM::CIMcpJobResultBuilderPtr builder( GUCEF_NEW CWorkbenchSessionJobResultBuilder( m_runtime ) );
    switch ( bridge.StartJob( principal, m_name, definition, requestKey, digest, job, error ) )
    {
        case COM::CMcpJobBridge::JOBSTART_STARTED:
        {
            m_runtime->GetJobs().Bind( job.jobId, data.resultKey );
            // job_result of the asset tools gives the result of the tool as well
            bridge.SetResultBuilder( job.jobId, builder );
            break;
        }
        case COM::CMcpJobBridge::JOBSTART_REPEATED:
        {
            break;
        }
        case COM::CMcpJobBridge::JOBSTART_KEY_CONFLICT:
        {
            SetToolError( result, "invalid-arguments", "The requestKey was used before with other arguments: use a new key", false );
            return COM::MCP_EXECUTE_COMPLETE;
        }
        case COM::CMcpJobBridge::JOBSTART_BUSY:
        {
            SetToolError( result, "busy", "Too many jobs of this caller are not done yet: wait for one to end. " + error, true );
            return COM::MCP_EXECUTE_COMPLETE;
        }
        default:
        {
            SetToolError( result, "failed", "The session job could not be started: " + error, false );
            return COM::MCP_EXECUTE_COMPLETE;
        }
    }
    state.finished = true;
    return bridge.Wait( context, job.jobId, GetWaitMs( arguments ), result, builder );
}

/*-------------------------------------------------------------------------*/

COM::EMcpExecuteResult
CWorkbenchTool::Compute( COM::CMcpRequestContext& context      ,
                         const CORE::CDataNode& arguments      ,
                         COM::CMcpToolResult& result           ,
                         COM::CMcpInputRequired& inputRequired ,
                         SCallState& state                     )
{GUCEF_TRACE;

    if ( m_runtime->IsClosed() )
    {
        SetToolError( result, "backend-unavailable", "The session tools are being stopped; try again later", true );
        return COM::MCP_EXECUTE_COMPLETE;
    }
    CORE::CString problem;
    if ( !Validate( arguments, problem ) )
    {
        SetToolError( result, "invalid-arguments", problem, false );
        return COM::MCP_EXECUTE_COMPLETE;
    }
    CORE::CString nextAllowed;
    if ( MakesPictures() && !m_context.TakeCaptureQuota( context.GetPrincipal().subject, nextAllowed ) )
    {
        SetToolError( result, "busy", "The captures of this minute are used up; the next one is allowed at " + nextAllowed, true );
        return COM::MCP_EXECUTE_COMPLETE;
    }
    if ( CWorkbenchToolCatalogue::GroupRead != CWorkbenchToolCatalogue::GetGroup( m_name ) &&
         !m_context.TakeSessionEditQuota( context.GetPrincipal().subject, nextAllowed ) )
    {
        SetToolError( result, "busy", "The session edits of this hour are used up; the next one is allowed at " + nextAllowed, true );
        return COM::MCP_EXECUTE_COMPLETE;
    }
    COM::CIMcpToolPtr self = m_runtime->GetTool( m_name );
    if ( self.IsNULL() )
    {
        SetToolError( result, "backend-unavailable", "The session tools are being stopped; try again later", true );
        return COM::MCP_EXECUTE_COMPLETE;
    }

    SCall call;
    call.clientName = GetClientName( context );
    call.channelId = context.GetChannelId();
    call.seatId = CWorkbenchToolRuntime::GetSeatId( context.GetPrincipal().transport, call.channelId, call.clientName );
    call.requestId = context.GetRequestId().AsString();
    call.postedMs = CWorkbenchToolRuntime::NowMs();
    call.deadlineMs = call.postedMs + GetWaitMs( arguments );
    if ( MakesPictures() )
    {
        // the licence of the open asset is asked here, on the pool: the main thread asks no service
        const CWorkbenchToolRuntime::SOpenAsset open = m_runtime->GetOpenAsset();
        call.gateChecked = true;
        call.gatePath = open.vfsPath;
        call.gateTag.storeAssetId = open.storeAssetId;
        call.gateTag.storePackId = open.storePackId;
        call.gateTag.stage = open.stage;
        if ( open.storeAssetId.IsNULLOrEmpty() && open.storePackId.IsNULLOrEmpty() )
        {
            call.gateAllowed = false;
            call.gateReason = "the open asset was not opened from the store, so its licence cannot be checked";
        }
        else
        {
            call.gateAllowed = m_context.GetGate().IsAllowed( CORE::CString::Empty, open.storePackId, open.storeAssetId, open.stage, call.gateReason );
        }
    }

    CORE::CString code;
    if ( !Prepare( arguments, call, code, problem ) )
    {
        SetToolError( result, code, problem, "backend-unavailable" == code || "busy" == code );
        return COM::MCP_EXECUTE_COMPLETE;
    }

    COM::CMcpJobBridge* bridge = GUCEF_NULL;
    CORE::CString taskTypeName;
    if ( RunsAsJob( arguments ) && m_runtime->GetJobHost( bridge, taskTypeName ) )
        return StartJob( context, arguments, call, *bridge, taskTypeName, result, state );

    CWorkbenchToolCommand command( self, m_runtime, context.GetSharedPtr(), arguments, call );
    command.SetAuthor( CWorkbenchAutomation::MakeAgentAuthor( call.clientName ) );
    if ( !m_runtime->Post( command ) )
    {
        SetToolError( result, "backend-unavailable", "The workbench takes no calls now; try again later", true );
        return COM::MCP_EXECUTE_COMPLETE;
    }
    state.finished = true;
    return COM::MCP_EXECUTE_DEFERRED;
}

/*-------------------------------------------------------------------------*/

void
CWorkbenchTool::AddSnapshot( CWorkbenchAutomation& automation, CORE::CDataNode& document ) const
{GUCEF_TRACE;

    CWorkbenchAutomation::SSessionInfo info;
    CORE::CString message;
    automation.GetSessionInfo( info, message );
    CORE::CDataNode* session = document.AddChild( "session", GUCEF_DATATYPE_OBJECT );
    session->SetAttribute( "revision", info.rig.revision );
    CORE::CDataNode* openAsset = session->AddChild( "openAsset", GUCEF_DATATYPE_OBJECT );
    const CWorkbenchToolRuntime::SOpenAsset open = m_runtime->GetOpenAsset();
    const bool fromStore = !info.openAsset.IsNULLOrEmpty() && TrimPath( open.vfsPath ) == TrimPath( info.openAsset );
    SetTextOrNull( *openAsset, "storeAssetId", fromStore ? open.storeAssetId : CORE::CString::Empty );
    SetTextOrNull( *openAsset, "storePackId", fromStore ? open.storePackId : CORE::CString::Empty );
    SetTextOrNull( *openAsset, "assetPath", info.openAsset );
    SetTextOrNull( *openAsset, "stage", fromStore ? open.stage : CORE::CString::Empty );
    session->SetAttribute( "mode", info.mode );
    session->SetAttribute( "dirty", info.rigDirty || info.clipDirty || info.rig.modified );
    CORE::CDataNode* workingCopy = session->AddChild( "workingCopy", GUCEF_DATATYPE_OBJECT );
    // the files of the working copies that are not published, and the rig steps that are not saved into them yet
    TWorkbenchChangeSetPtr changeSet = m_runtime->GetChangeSet();
    workingCopy->SetAttribute( "pendingChanges", changeSet.IsNULL() ? (UInt32) 0 : changeSet->CountAllChanges() );
    workingCopy->SetAttribute( "unsavedSteps", info.rig.modified ? info.rig.appliedCount : (UInt32) 0 );
}

/*-------------------------------------------------------------------------*/

void
CWorkbenchTool::SetToolError( COM::CMcpToolResult& result, const CORE::CString& code, const CORE::CString& message, bool retryable ) const
{GUCEF_TRACE;

    m_context.SetError( result, code, message, retryable );
}

/*-------------------------------------------------------------------------*/

void
CWorkbenchTool::SetAutomationError( COM::CMcpToolResult& result, UInt32 status, const CORE::CString& message ) const
{GUCEF_TRACE;

    switch ( status )
    {
        case CWorkbenchAutomationResult::STATUS_INVALID_ARGUMENT: SetToolError( result, "invalid-arguments", message, false ); break;
        case CWorkbenchAutomationResult::STATUS_NOT_FOUND: SetToolError( result, "not-found", message, false ); break;
        case CWorkbenchAutomationResult::STATUS_NOT_POSSIBLE: SetToolError( result, "not-possible", message, true ); break;
        case CWorkbenchAutomationResult::STATUS_NOT_OWN_CHANGE: SetToolError( result, "not-own-change", message, false ); break;
        case CWorkbenchAutomationResult::STATUS_CANCELLED: SetToolError( result, "cancelled", message, true ); break;
        default: SetToolError( result, "failed", message, false ); break;
    }
}

/*-------------------------------------------------------------------------*/

CORE::CString
CWorkbenchTool::GetDetail( const CORE::CDataNode& arguments )
{GUCEF_TRACE;

    const CORE::CString detail = GetStringArgument( arguments, "detail" );
    return detail.IsNULLOrEmpty() ? CORE::CString( "brief" ) : detail;
}

/*-------------------------------------------------------------------------*/

UInt32
CWorkbenchTool::GetWaitMs( const CORE::CDataNode& arguments ) const
{GUCEF_TRACE;

    const CWorkbenchToolRuntime::SSettings& settings = m_runtime->GetSettings();
    const UInt32 asked = GetUInt32Argument( arguments, "waitMs", settings.defaultWaitMs );
    return asked > settings.maxWaitMs ? settings.maxWaitMs : asked;
}

/*-------------------------------------------------------------------------*/

bool
CWorkbenchTool::GetVector3( const CORE::CDataNode& arguments, const CORE::CString& name, Float64* values )
{GUCEF_TRACE;

    const CORE::CDataNode* list = arguments.FindChild( name );
    if ( GUCEF_NULL == list )
        return false;
    UInt32 count = 0;
    for ( CORE::CDataNode::const_iterator i = list->ConstBegin(); i != list->ConstEnd() && count < 3; ++i, ++count )
        values[ count ] = (*i)->GetValue().AsFloat64( 0.0, true );
    return 3 == count;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETWORKBENCH */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
