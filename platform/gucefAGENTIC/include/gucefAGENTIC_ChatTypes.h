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

#ifndef GUCEF_AGENTIC_CHATTYPES_H
#define GUCEF_AGENTIC_CHATTYPES_H

#include <vector>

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

/** A tool a model may call */
class GUCEF_AGENTIC_EXPORT_CPP CChatTool
{
    public:

    CORE::CString name;
    CORE::CString description;
    CORE::CDataNode inputSchema;        /**< a JSON Schema object with "type": "object" */

    CChatTool( void );
};
typedef std::vector< CChatTool > TChatToolVector;

/*-------------------------------------------------------------------------*/

/** A call of a tool that a model asks for */
class GUCEF_AGENTIC_EXPORT_CPP CToolCall
{
    public:

    CORE::CString id;                   /**< pairs the result with the call */
    CORE::CString name;
    CORE::CString arguments;            /**< the JSON text of the arguments object, as the model wrote it */
};
typedef std::vector< CToolCall > TToolCallVector;

/*-------------------------------------------------------------------------*/

/**
 *  A file a tool made for the person who asked, such as a picture. The application shows it to that person; the model
 *  only gets the text result of the call.
 */
class GUCEF_AGENTIC_EXPORT_CPP CAgentAttachment
{
    public:

    CORE::CString mimeType;             /**< "image/png", "image/jpeg", ... */
    CORE::CString description;          /**< what it shows, in a few words; may be empty */
    CORE::CDynamicBuffer data;

    CAgentAttachment( void );
};
typedef std::vector< CAgentAttachment > TAgentAttachmentVector;

/*-------------------------------------------------------------------------*/

/** One message of a conversation, in a form every vendor can be given */
class GUCEF_AGENTIC_EXPORT_CPP CChatMessage
{
    public:

    static const CORE::CString RoleUser;        /**< "user" */
    static const CORE::CString RoleAssistant;   /**< "assistant" */
    static const CORE::CString RoleTool;        /**< "tool": the result of one tool call */

    CORE::CString role;
    CORE::CString content;
    TToolCallVector toolCalls;          /**< assistant: the tools it asked for */
    CORE::CString toolCallId;           /**< tool: the call this is the result of */
    bool isError;                       /**< tool: the call failed and content says why */
    CORE::CString vendorContent;        /**< assistant: the message in the vendor's own JSON form, given back to that vendor as is; empty: none */
    bool fromOutside;                   /**< assistant: written after content from outside was read (CAgentResult::readOutside); see CToolLoopAgent */

    CChatMessage( void );
    CChatMessage( const CORE::CString& role, const CORE::CString& content );

    static CChatMessage ToolResult( const CORE::CString& toolCallId, const CORE::CString& content, bool isError );
};
typedef std::vector< CChatMessage > TChatMessageVector;

/*-------------------------------------------------------------------------*/

/** What a model is asked */
class GUCEF_AGENTIC_EXPORT_CPP CChatRequest
{
    public:

    CORE::CString system;
    TChatMessageVector messages;
    TChatToolVector tools;              /**< empty: the model can only answer with text */

    CChatRequest( void );
    CChatRequest( const CORE::CString& system, const TChatMessageVector& messages );
};

/*-------------------------------------------------------------------------*/

/**
 *  How to reach a model. The vendors:
 *    "anthropic"          the Anthropic Messages API: baseUrl https://api.anthropic.com/v1
 *    "openai"             the OpenAI chat completions API (max_completion_tokens): baseUrl https://api.openai.com/v1
 *    "openai-compatible"  a chat completions API with max_tokens: Google Gemini
 *                         (https://generativelanguage.googleapis.com/v1beta/openai), xAI Grok (https://api.x.ai/v1)
 *    "llamacpp"           llama.cpp llama-server, an openai-compatible API that also takes enable_thinking.
 *                         Tool calls need the server to run with its chat template engine (--jinja)
 */
class GUCEF_AGENTIC_EXPORT_CPP CChatModelSettings
{
    public:

    CORE::CString vendor;
    CORE::CString baseUrl;              /**< up to and including the API version, without the last slash */
    CORE::CString model;                /**< empty: not sent, the server's default model (llama-server) */
    CORE::CString apiKey;               /**< empty: no authentication */
    CORE::CString effort;               /**< anthropic: low, medium, high, xhigh or max; empty: the model's default */
    UInt32 maxTokens;
    bool thinking;                      /**< llamacpp: let a reasoning model think first */
    UInt32 timeoutInMs;

    CChatModelSettings( void );
};

/*-------------------------------------------------------------------------*/

/** What a model answered */
class GUCEF_AGENTIC_EXPORT_CPP CChatModelResult
{
    public:

    CORE::CString answer;               /**< the text; can be empty when there are tool calls */
    TToolCallVector toolCalls;          /**< the tools the model asks for before it goes on */
    CORE::CString vendorContent;        /**< see CChatMessage::vendorContent; filled in when there are tool calls */
    CORE::CString model;                /**< the model that answered, as the API reports it */
    CORE::CString error;                /**< why there is no answer, for the log and for the person who asked */
    bool refused;                       /**< the model declined to answer */
    UInt32 inputTokens;
    UInt32 outputTokens;

    CChatModelResult( void );

    /** The answer as the next message of the conversation */
    CChatMessage ToMessage( void ) const;
};

/*-------------------------------------------------------------------------*/

}; /* namespace AGENTIC */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_AGENTIC_CHATTYPES_H ? */
