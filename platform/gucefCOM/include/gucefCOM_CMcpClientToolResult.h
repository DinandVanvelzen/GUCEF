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

#ifndef GUCEF_COM_CMCPCLIENTTOOLRESULT_H
#define GUCEF_COM_CMCPCLIENTTOOLRESULT_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CDATANODE_H
#include "CDataNode.h"
#define GUCEF_CORE_CDATANODE_H
#endif /* GUCEF_CORE_CDATANODE_H ? */

#ifndef GUCEF_COM_MACROS_H
#include "gucefCOM_macros.h"
#define GUCEF_COM_MACROS_H
#endif /* GUCEF_COM_MACROS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace COM {

/*-------------------------------------------------------------------------//
//                                                                         //
//      TYPES                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

/** What kind of failure a request of a CMcpClient ended with, for the decision to try again */
enum EMcpClientErrorClass
{
    MCPCLIENT_ERROR_NONE        ,   /**< the request succeeded */
    MCPCLIENT_ERROR_TRANSPORT   ,   /**< no connection, TLS, a timeout, HTTP 5xx or 429, a busy or rate limited server: transient */
    MCPCLIENT_ERROR_AUTH        ,   /**< HTTP 401 or 403, or a token file that cannot be used: permanent until the token file changes */
    MCPCLIENT_ERROR_PROTOCOL    ,   /**< a malformed or refused request or response, a JSON-RPC error, a response too large: permanent */
    MCPCLIENT_ERROR_TOOL            /**< the tool answered with a result that has isError: the request itself succeeded */
};

GUCEF_COM_PUBLIC_CPP const char* McpClientErrorClassToString( EMcpClientErrorClass errorClass );

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  What a request of a CMcpClient came back with: how it ended and, for tools/call and tasks/get, the tool result or
 *  the task. A tools/call that the server turned into a task (the tasks extension) has isTask set and the task fields
 *  filled in; tasks/get fills in the task fields and, once the task completed, the tool result as well.
 */
class GUCEF_COM_PUBLIC_CPP CMcpClientToolResult
{
    public:

    static const CORE::CString TaskStatusWorking;           /**< "working" */
    static const CORE::CString TaskStatusInputRequired;     /**< "input_required" */
    static const CORE::CString TaskStatusCompleted;         /**< "completed" */
    static const CORE::CString TaskStatusFailed;            /**< "failed" */
    static const CORE::CString TaskStatusCancelled;         /**< "cancelled" */

    // how the request ended
    EMcpClientErrorClass errorClass;
    CORE::CString errorMessage;         /**< what went wrong; never holds the token */
    Int32 rpcErrorCode;                 /**< the code of a JSON-RPC error response, 0 when the server sent none */
    Int32 httpStatus;                   /**< the HTTP status of the response, 0 for none or another transport */

    // the tool result
    bool hasToolResult;                 /**< whether the members below were filled in from a tool result */
    bool isError;                       /**< the isError of the tool result */
    CORE::CString text;                 /**< the text content blocks, joined with a line feed */
    CORE::CDataNode content;            /**< the content array as received */
    CORE::CDataNode structuredContent;  /**< see hasStructuredContent */
    bool hasStructuredContent;

    // the task
    bool isTask;                        /**< the result is a task of the tasks extension */
    CORE::CString taskId;
    CORE::CString taskStatus;           /**< one of the TaskStatus* values */
    CORE::CString taskStatusMessage;    /**< the statusMessage of the task, or the error message of a failed task */
    UInt32 pollIntervalMs;              /**< how often the server asks to be polled, 0 when it did not say */
    UInt64 ttlMs;                       /**< how long the server keeps the task, 0 when it did not say */

    CORE::CDataNode result;             /**< the whole result object as received */

    CMcpClientToolResult( void );

    void Clear( void );

    /** The request got a result: no error, or only a tool error (isError) */
    bool IsSuccess( void ) const;

    /** Trying again later can succeed: a transport error */
    bool IsTransient( void ) const;

    /** The task is at its end: completed, failed or cancelled */
    bool IsTaskFinal( void ) const;

    /**
     *  Fills in the tool result members from a CallToolResult object: content, structuredContent, isError.
     *  Sets errorClass to MCPCLIENT_ERROR_TOOL for isError.
     */
    void SetToolResult( const CORE::CDataNode& toolResult );

    /** Fills in the task members from a Task object: taskId, status, statusMessage, pollIntervalMs, ttlMs */
    void SetTask( const CORE::CDataNode& task );

    void SetError( EMcpClientErrorClass errorClass, const CORE::CString& message, Int32 rpcErrorCode = 0 );
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace COM */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_COM_CMCPCLIENTTOOLRESULT_H ? */
