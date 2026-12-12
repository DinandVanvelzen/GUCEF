/*
 *  gucefAGENTIC: GUCEF module providing agents that use language models and tools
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

#ifndef GUCEF_AGENTIC_HTTPJSON_H
#define GUCEF_AGENTIC_HTTPJSON_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_AGENTIC_MACROS_H
#include "gucefAGENTIC_macros.h"
#define GUCEF_AGENTIC_MACROS_H
#endif /* GUCEF_AGENTIC_MACROS_H ? */

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

#ifndef GUCEF_CORE_CDATANODE_H
#include "CDataNode.h"
#define GUCEF_CORE_CDATANODE_H
#endif /* GUCEF_CORE_CDATANODE_H ? */

#ifndef GUCEF_CORE_CDYNAMICBUFFER_H
#include "CDynamicBuffer.h"
#define GUCEF_CORE_CDYNAMICBUFFER_H
#endif /* GUCEF_CORE_CDYNAMICBUFFER_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace AGENTIC {

/*-------------------------------------------------------------------------//
//                                                                         //
//      TYPES                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

struct GUCEF_AGENTIC_EXPORT_CPP SHttpReply
{
    Int32 statusCode;
    CORE::CDynamicBuffer body;
    CORE::CString error;         /**< why there is no response, or for a status other than 2xx the start of its text */

    SHttpReply( void );
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

/** The start of a buffer as text, at most maxLength bytes */
GUCEF_AGENTIC_EXPORT_CPP CORE::CString BufferAsText( const CORE::CDynamicBuffer& buffer, UInt32 maxLength );

/**
 *  One HTTP exchange. Blocks until the response is complete or the timeout passed: call it from a worker thread.
 *  @param body         the request body; GUCEF_NULL: none
 *  @param contentType  its content type, for example "application/json" or "multipart/form-data; boundary=x"
 *  @param followRedirects  false: a redirect is the response, and the request goes to no other address than url
 *  @return true when a response was received, whatever its status; false with reply.error when not
 */
GUCEF_AGENTIC_EXPORT_CPP bool HttpExchange( const CORE::CString& method              ,
                   const CORE::CString& url                 ,
                   const CORE::CString::StringMap& headers  ,
                   const CORE::CDynamicBuffer* body         ,
                   const CORE::CString& contentType         ,
                   UInt32 timeoutInMs                       ,
                   SHttpReply& reply                        ,
                   bool followRedirects = true              );

/**
 *  An exchange with a JSON body (GUCEF_NULL: none) and a JSON response. Needs the JSON codec plugin.
 *  An error response is described by the message in its JSON ({"error": {"message": ...}} of the model APIs,
 *  {"errcode": ..., "error": ...} of Matrix) when it has one, else by the start of its text.
 *  @param statusCode  receives the HTTP status when not GUCEF_NULL
 *  @param followRedirects  false: a redirect is an error response, and the request goes to no other address than url
 *  @return true for a 2xx status with a JSON response in root; false with error otherwise
 */
GUCEF_AGENTIC_EXPORT_CPP bool JsonExchange( const CORE::CString& method              ,
                   const CORE::CString& url                 ,
                   const CORE::CString::StringMap& headers  ,
                   const CORE::CDataNode* body              ,
                   UInt32 timeoutInMs                       ,
                   CORE::CDataNode& root                    ,
                   CORE::CString& error                     ,
                   Int32* statusCode = GUCEF_NULL           ,
                   bool followRedirects = true              );

/** Writes the JSON of a data tree (the conventions of COM::CJsonRpcEndpoint) as text; false when it cannot be written */
GUCEF_AGENTIC_EXPORT_CPP bool JsonToText( const CORE::CDataNode& node, CORE::CString& text );

/*-------------------------------------------------------------------------*/

}; /* namespace AGENTIC */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_AGENTIC_HTTPJSON_H ? */
