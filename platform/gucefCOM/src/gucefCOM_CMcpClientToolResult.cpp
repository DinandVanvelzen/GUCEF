/*
 *  gucefCOM: GUCEF module providing communication implementations
 *  for standardized protocols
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

#ifndef GUCEF_COM_CJSONRPCENDPOINT_H
#include "gucefCOM_CJsonRpcEndpoint.h"
#define GUCEF_COM_CJSONRPCENDPOINT_H
#endif /* GUCEF_COM_CJSONRPCENDPOINT_H ? */

#include "gucefCOM_CMcpClientToolResult.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace COM {

/*-------------------------------------------------------------------------//
//                                                                         //
//      GLOBAL VARS                                                        //
//                                                                         //
//-------------------------------------------------------------------------*/

const CORE::CString CMcpClientToolResult::TaskStatusWorking = "working";
const CORE::CString CMcpClientToolResult::TaskStatusInputRequired = "input_required";
const CORE::CString CMcpClientToolResult::TaskStatusCompleted = "completed";
const CORE::CString CMcpClientToolResult::TaskStatusFailed = "failed";
const CORE::CString CMcpClientToolResult::TaskStatusCancelled = "cancelled";

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

const char*
McpClientErrorClassToString( EMcpClientErrorClass errorClass )
{GUCEF_TRACE;

    switch ( errorClass )
    {
        case MCPCLIENT_ERROR_NONE:      return "none";
        case MCPCLIENT_ERROR_TRANSPORT: return "transport";
        case MCPCLIENT_ERROR_AUTH:      return "auth";
        case MCPCLIENT_ERROR_PROTOCOL:  return "protocol";
        case MCPCLIENT_ERROR_TOOL:      return "tool";
        default:                        return "unknown";
    }
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CMcpClientToolResult::CMcpClientToolResult( void )
    : errorClass( MCPCLIENT_ERROR_NONE )
    , errorMessage()
    , rpcErrorCode( 0 )
    , httpStatus( 0 )
    , hasToolResult( false )
    , isError( false )
    , text()
    , content( GUCEF_DATATYPE_ARRAY )
    , structuredContent()
    , hasStructuredContent( false )
    , isTask( false )
    , taskId()
    , taskStatus()
    , taskStatusMessage()
    , pollIntervalMs( 0 )
    , ttlMs( 0 )
    , result( GUCEF_DATATYPE_OBJECT )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

void
CMcpClientToolResult::Clear( void )
{GUCEF_TRACE;

    errorClass = MCPCLIENT_ERROR_NONE;
    errorMessage.Clear();
    rpcErrorCode = 0;
    httpStatus = 0;
    hasToolResult = false;
    isError = false;
    text.Clear();
    content = CORE::CDataNode( GUCEF_DATATYPE_ARRAY );
    structuredContent = CORE::CDataNode();
    hasStructuredContent = false;
    isTask = false;
    taskId.Clear();
    taskStatus.Clear();
    taskStatusMessage.Clear();
    pollIntervalMs = 0;
    ttlMs = 0;
    result = CORE::CDataNode( GUCEF_DATATYPE_OBJECT );
}

/*-------------------------------------------------------------------------*/

bool
CMcpClientToolResult::IsSuccess( void ) const
{GUCEF_TRACE;

    return MCPCLIENT_ERROR_NONE == errorClass || MCPCLIENT_ERROR_TOOL == errorClass;
}

/*-------------------------------------------------------------------------*/

bool
CMcpClientToolResult::IsTransient( void ) const
{GUCEF_TRACE;

    return MCPCLIENT_ERROR_TRANSPORT == errorClass;
}

/*-------------------------------------------------------------------------*/

bool
CMcpClientToolResult::IsTaskFinal( void ) const
{GUCEF_TRACE;

    return taskStatus == TaskStatusCompleted || taskStatus == TaskStatusFailed || taskStatus == TaskStatusCancelled;
}

/*-------------------------------------------------------------------------*/

void
CMcpClientToolResult::SetError( EMcpClientErrorClass newErrorClass, const CORE::CString& message, Int32 newRpcErrorCode )
{GUCEF_TRACE;

    errorClass = newErrorClass;
    errorMessage = message;
    rpcErrorCode = newRpcErrorCode;
}

/*-------------------------------------------------------------------------*/

void
CMcpClientToolResult::SetToolResult( const CORE::CDataNode& toolResult )
{GUCEF_TRACE;

    hasToolResult = true;
    text.Clear();
    content = CORE::CDataNode( GUCEF_DATATYPE_ARRAY );
    const CORE::CDataNode* contentNode = CJsonRpcEndpoint::FindJsonMemberNode( toolResult, "content" );
    if ( GUCEF_NULL != contentNode && GUCEF_DATATYPE_ARRAY == contentNode->GetNodeType() )
    {
        content = *contentNode;
        bool first = true;
        for ( CORE::CDataNode::const_iterator i = contentNode->ConstBegin(); i != contentNode->ConstEnd(); ++i )
        {
            const CORE::CDataNode* block = (*i);
            const CORE::CDataNode::TKeyValuePair* type = block->GetAttribute( "type" );
            const CORE::CDataNode::TKeyValuePair* blockText = block->GetAttribute( "text" );
            if ( GUCEF_NULL == type || GUCEF_NULL == blockText || (*type).second.AsString() != "text" )
                continue;
            if ( !first )
                text += "\n";
            text += (*blockText).second.AsString();
            first = false;
        }
    }

    hasStructuredContent = CJsonRpcEndpoint::GetJsonMember( toolResult, "structuredContent", structuredContent );
    if ( !hasStructuredContent )
        structuredContent = CORE::CDataNode();

    const CORE::CDataNode::TKeyValuePair* isErrorAttribute = toolResult.GetAttribute( "isError" );
    isError = GUCEF_NULL != isErrorAttribute && (*isErrorAttribute).second.AsBool( false, true );
    if ( isError )
    {
        errorClass = MCPCLIENT_ERROR_TOOL;
        errorMessage = text;
    }
}

/*-------------------------------------------------------------------------*/

void
CMcpClientToolResult::SetTask( const CORE::CDataNode& task )
{GUCEF_TRACE;

    isTask = true;
    taskId = task.GetAttributeValueOrChildValueByName( "taskId" ).AsString( CORE::CString::Empty, true );
    taskStatus = task.GetAttributeValueOrChildValueByName( "status" ).AsString( CORE::CString::Empty, true );
    taskStatusMessage = task.GetAttributeValueOrChildValueByName( "statusMessage" ).AsString( CORE::CString::Empty, true );
    pollIntervalMs = task.GetAttributeValueOrChildValueByName( "pollIntervalMs" ).AsUInt32( 0, true );
    ttlMs = task.GetAttributeValueOrChildValueByName( "ttlMs" ).AsUInt64( 0, true );

    // a task that failed outside its tool carries a JSON-RPC style error object, a completed one the tool result
    const CORE::CDataNode* error = CJsonRpcEndpoint::FindJsonMemberNode( task, "error" );
    if ( GUCEF_NULL != error )
    {
        const CORE::CDataNode::TKeyValuePair* message = error->GetAttribute( "message" );
        if ( GUCEF_NULL != message )
            taskStatusMessage = (*message).second.AsString();
    }
    const CORE::CDataNode* toolResult = CJsonRpcEndpoint::FindJsonMemberNode( task, "result" );
    if ( GUCEF_NULL != toolResult && GUCEF_DATATYPE_OBJECT == toolResult->GetNodeType() )
        SetToolResult( *toolResult );
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace COM */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
