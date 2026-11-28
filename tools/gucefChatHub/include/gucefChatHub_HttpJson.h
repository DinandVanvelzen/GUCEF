/*
 *  gucefChatHub: chat hub with LLM bots for the family chat servers (IRC, Matrix)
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

#ifndef GUCEF_CHATHUB_HTTPJSON_H
#define GUCEF_CHATHUB_HTTPJSON_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

#ifndef GUCEF_CORE_CDATANODE_H
#include "gucefCORE_CDataNode.h"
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

namespace GUCEFChatHub {

/*-------------------------------------------------------------------------//
//                                                                         //
//      TYPES                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

struct SHttpReply
{
    GUCEF::Int32 statusCode;
    GUCEF::CORE::CDynamicBuffer body;
    GUCEF::CORE::CString error;         /**< why there is no response, or for a status other than 2xx the start of its text */

    SHttpReply( void );
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

/** The start of a buffer as text, at most maxLength bytes */
GUCEF::CORE::CString BufferAsText( const GUCEF::CORE::CDynamicBuffer& buffer, GUCEF::UInt32 maxLength );

/**
 *  One HTTP exchange. Blocks until the response is complete or the timeout passed: call it from a worker thread.
 *  @param body         the request body; GUCEF_NULL: none
 *  @param contentType  its content type, for example "application/json" or "multipart/form-data; boundary=x"
 *  @return true when a response was received, whatever its status; false with reply.error when not
 */
bool HttpExchange( const GUCEF::CORE::CString& method              ,
                   const GUCEF::CORE::CString& url                 ,
                   const GUCEF::CORE::CString::StringMap& headers  ,
                   const GUCEF::CORE::CDynamicBuffer* body         ,
                   const GUCEF::CORE::CString& contentType         ,
                   GUCEF::UInt32 timeoutInMs                       ,
                   SHttpReply& reply                               );

/**
 *  An exchange with a JSON body (GUCEF_NULL: none) and a JSON response. Needs the JSON codec plugin.
 *  An error response is described by the message in its JSON ({"error": {"message": ...}} of the model APIs,
 *  {"errcode": ..., "error": ...} of Matrix) when it has one, else by the start of its text.
 *  @param statusCode  receives the HTTP status when not GUCEF_NULL
 *  @return true for a 2xx status with a JSON response in root; false with error otherwise
 */
bool JsonExchange( const GUCEF::CORE::CString& method              ,
                   const GUCEF::CORE::CString& url                 ,
                   const GUCEF::CORE::CString::StringMap& headers  ,
                   const GUCEF::CORE::CDataNode* body              ,
                   GUCEF::UInt32 timeoutInMs                       ,
                   GUCEF::CORE::CDataNode& root                    ,
                   GUCEF::CORE::CString& error                     ,
                   GUCEF::Int32* statusCode = GUCEF_NULL           );

/** Writes the JSON of a data tree as text; false when the JSON codec is not available */
bool JsonToText( const GUCEF::CORE::CDataNode& node, GUCEF::CORE::CString& text );

/*-------------------------------------------------------------------------*/

}; /* namespace GUCEFChatHub */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_CHATHUB_HTTPJSON_H ? */
