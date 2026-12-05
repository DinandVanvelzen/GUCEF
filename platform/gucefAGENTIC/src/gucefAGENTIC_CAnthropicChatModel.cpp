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

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#include <map>

#ifndef GUCEF_COM_CJSONRPCENDPOINT_H
#include "gucefCOM_CJsonRpcEndpoint.h"
#define GUCEF_COM_CJSONRPCENDPOINT_H
#endif /* GUCEF_COM_CJSONRPCENDPOINT_H ? */

#include "gucefAGENTIC_HttpJson.h"
#include "gucefAGENTIC_CAnthropicChatModel.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace AGENTIC {

static const char* AnthropicApiVersion = "2026-10-21";
/** server-side fallback to another model when a safety classifier declines a request */
static const char* AnthropicFallbackBeta = "server-side-fallback-2026-07-01";

/*-------------------------------------------------------------------------*/

namespace {

/** The JSON text of arguments as a member "input" of a tool_use block; text that is not an object counts as none */
void
AddToolInput( CORE::CDataNode& block, const CORE::CString& arguments )
{
    CORE::CDataNode input( GUCEF_DATATYPE_OBJECT );
    if ( arguments.IsNULLOrEmpty() || !COM::CJsonRpcEndpoint::ParseJsonText( arguments, input ) || GUCEF_DATATYPE_OBJECT != input.GetNodeType() )
        input = CORE::CDataNode( GUCEF_DATATYPE_OBJECT );
    input.SetName( "input" );
    block.AddChild( input );
}

/*-------------------------------------------------------------------------*/

CORE::CDataNode*
AddBlock( CORE::CDataNode& content, const char* type )
{
    CORE::CDataNode* block = content.AddChild( CORE::CString::Empty, GUCEF_DATATYPE_OBJECT );
    block->SetAttribute( "type", CORE::CString( type ) );
    return block;
}

/*-------------------------------------------------------------------------*/

void
AddAssistantMessage( CORE::CDataNode& messages, const CChatMessage& source )
{
    CORE::CDataNode* message = messages.AddChild( CORE::CString::Empty, GUCEF_DATATYPE_OBJECT );
    message->SetAttribute( "role", source.role );
    if ( !source.vendorContent.IsNULLOrEmpty() )
    {
        CORE::CDataNode content( GUCEF_DATATYPE_ARRAY );
        if ( COM::CJsonRpcEndpoint::ParseJsonText( source.vendorContent, content ) && GUCEF_DATATYPE_ARRAY == content.GetNodeType() )
        {
            content.SetName( "content" );
            message->AddChild( content );
            return;
        }
    }
    if ( source.toolCalls.empty() )
    {
        message->SetAttribute( "content", source.content );
        return;
    }
    CORE::CDataNode* content = message->AddChild( "content", GUCEF_DATATYPE_ARRAY );
    if ( !source.content.IsNULLOrEmpty() )
        AddBlock( *content, "text" )->SetAttribute( "text", source.content );
    for ( size_t i=0; i<source.toolCalls.size(); ++i )
    {
        CORE::CDataNode* block = AddBlock( *content, "tool_use" );
        block->SetAttribute( "id", source.toolCalls[ i ].id );
        block->SetAttribute( "name", source.toolCalls[ i ].name );
        AddToolInput( *block, source.toolCalls[ i ].arguments );
    }
}

/*-------------------------------------------------------------------------*/

/** Builds the content blocks of a streamed answer */
class CAnthropicStreamState : public CChatStreamState
{
    public:

    CAnthropicStreamState( CIChatDeltaSink& sink, CChatModelResult& result )
        : CChatStreamState( sink, result ), m_blocks()
    {
    }

    virtual bool OnEvent( const CORE::CDataNode& event ) GUCEF_VIRTUAL_OVERRIDE
    {
        const CORE::CString type = event.GetAttributeValue( "type" ).AsString();
        if ( "message_start" == type )
        {
            const CORE::CDataNode* message = event.FindChild( "message" );
            if ( GUCEF_NULL != message )
            {
                m_result.model = message->GetAttributeValue( "model" ).AsString();
                TakeUsage( message->FindChild( "usage" ), "input_tokens", "output_tokens" );
            }
        }
        else
        if ( "content_block_start" == type )
        {
            const CORE::CDataNode* block = event.FindChild( "content_block" );
            if ( GUCEF_NULL != block )
                m_blocks[ event.GetAttributeValue( "index" ).AsUInt32() ].start = *block;
        }
        else
        if ( "content_block_delta" == type )
        {
            const CORE::CDataNode* delta = event.FindChild( "delta" );
            if ( GUCEF_NULL == delta )
                return true;
            SBlock& block = m_blocks[ event.GetAttributeValue( "index" ).AsUInt32() ];
            const CORE::CString deltaType = delta->GetAttributeValue( "type" ).AsString();
            if ( "text_delta" == deltaType )
            {
                const CORE::CString piece = delta->GetAttributeValue( "text" ).AsString();
                block.text += piece;
                // only text is the answer; thinking is left out
                return Deliver( piece );
            }
            if ( "thinking_delta" == deltaType )
                block.thinking += delta->GetAttributeValue( "thinking" ).AsString();
            else
            if ( "signature_delta" == deltaType )
                block.signature += delta->GetAttributeValue( "signature" ).AsString();
            else
            if ( "input_json_delta" == deltaType )
                block.inputJson += delta->GetAttributeValue( "partial_json" ).AsString();
        }
        else
        if ( "message_delta" == type )
        {
            const CORE::CDataNode* delta = event.FindChild( "delta" );
            if ( GUCEF_NULL != delta )
                stopReason = delta->GetAttributeValue( "stop_reason" ).AsString();
            TakeUsage( event.FindChild( "usage" ), "input_tokens", "output_tokens" );
        }
        else
        if ( "message_stop" == type )
            ended = true;
        return true;
    }

    virtual void Complete( void ) GUCEF_VIRTUAL_OVERRIDE
    {
        CORE::CDataNode content( GUCEF_DATATYPE_ARRAY );
        TBlockMap::const_iterator i = m_blocks.begin();
        while ( i != m_blocks.end() )
        {
            const SBlock& source = (*i).second;
            const CORE::CString type = source.start.GetAttributeValue( "type" ).AsString();
            if ( type.IsNULLOrEmpty() )
            {
                ++i;
                continue;
            }
            if ( "tool_use" == type )
            {
                CToolCall call;
                call.id = source.start.GetAttributeValue( "id" ).AsString();
                call.name = source.start.GetAttributeValue( "name" ).AsString();
                call.arguments = source.inputJson.IsNULLOrEmpty() ? CORE::CString( "{}" ) : source.inputJson;
                m_result.toolCalls.push_back( call );

                CORE::CDataNode* block = AddBlock( content, "tool_use" );
                block->SetAttribute( "id", call.id );
                block->SetAttribute( "name", call.name );
                AddToolInput( *block, call.arguments );
            }
            else
            if ( "text" == type )
            {
                const CORE::CString text = source.start.GetAttributeValue( "text" ).AsString() + source.text;
                // the API refuses a text block without text
                if ( !text.IsNULLOrEmpty() )
                    AddBlock( content, "text" )->SetAttribute( "text", text );
            }
            else
            if ( "thinking" == type )
            {
                CORE::CDataNode* block = AddBlock( content, "thinking" );
                block->SetAttribute( "thinking", source.start.GetAttributeValue( "thinking" ).AsString() + source.thinking );
                block->SetAttribute( "signature", source.start.GetAttributeValue( "signature" ).AsString() + source.signature );
            }
            else
            {
                // blocks without deltas, redacted thinking for one, are given back as they came
                CORE::CDataNode block( source.start );
                block.SetName( CORE::CString::Empty );
                content.AddChild( block );
            }
            ++i;
        }
        if ( !m_result.toolCalls.empty() )
            JsonToText( content, m_result.vendorContent );
    }

    private:

    struct SBlock
    {
        CORE::CDataNode start;
        CORE::CString text;
        CORE::CString thinking;
        CORE::CString signature;
        CORE::CString inputJson;
    };
    typedef std::map< UInt32, SBlock > TBlockMap;

    TBlockMap m_blocks;
};

} /* anonymous namespace */

/*-------------------------------------------------------------------------*/

CAnthropicChatModel::CAnthropicChatModel( const CChatModelSettings& settings )
    : CHttpChatModel( settings )
{
}

/*-------------------------------------------------------------------------*/

CAnthropicChatModel::~CAnthropicChatModel()
{
}

/*-------------------------------------------------------------------------*/

const char*
CAnthropicChatModel::GetPath( void ) const
{GUCEF_TRACE;

    return "/messages";
}

/*-------------------------------------------------------------------------*/

void
CAnthropicChatModel::BuildRequest( const CChatRequest& request        ,
                                   bool stream                        ,
                                   CORE::CDataNode& body              ,
                                   CORE::CString::StringMap& headers  ) const
{GUCEF_TRACE;

    const CChatModelSettings& settings = GetSettings();
    body.SetAttribute( "model", settings.model );
    body.SetAttribute( "max_tokens", settings.maxTokens );
    if ( !request.system.IsNULLOrEmpty() )
        body.SetAttribute( "system", request.system );
    if ( !request.tools.empty() )
    {
        CORE::CDataNode* tools = body.AddChild( "tools", GUCEF_DATATYPE_ARRAY );
        for ( size_t i=0; i<request.tools.size(); ++i )
        {
            CORE::CDataNode* tool = tools->AddChild( CORE::CString::Empty, GUCEF_DATATYPE_OBJECT );
            tool->SetAttribute( "name", request.tools[ i ].name );
            tool->SetAttribute( "description", request.tools[ i ].description );
            CORE::CDataNode schema( request.tools[ i ].inputSchema );
            schema.SetName( "input_schema" );
            tool->AddChild( schema );
        }
    }

    CORE::CDataNode* messages = body.AddChild( "messages", GUCEF_DATATYPE_ARRAY );
    CORE::CDataNode* toolResults = GUCEF_NULL;
    for ( size_t i=0; i<request.messages.size(); ++i )
    {
        const CChatMessage& source = request.messages[ i ];
        if ( CChatMessage::RoleTool == source.role )
        {
            // the results of one answer go back together, in one user message
            if ( GUCEF_NULL == toolResults )
            {
                CORE::CDataNode* message = messages->AddChild( CORE::CString::Empty, GUCEF_DATATYPE_OBJECT );
                message->SetAttribute( "role", CChatMessage::RoleUser );
                toolResults = message->AddChild( "content", GUCEF_DATATYPE_ARRAY );
            }
            CORE::CDataNode* block = AddBlock( *toolResults, "tool_result" );
            block->SetAttribute( "tool_use_id", source.toolCallId );
            block->SetAttribute( "content", source.content );
            if ( source.isError )
                block->SetAttribute( "is_error", true );
            continue;
        }
        toolResults = GUCEF_NULL;
        if ( CChatMessage::RoleAssistant == source.role )
        {
            AddAssistantMessage( *messages, source );
            continue;
        }
        CORE::CDataNode* message = messages->AddChild( CORE::CString::Empty, GUCEF_DATATYPE_OBJECT );
        message->SetAttribute( "role", source.role );
        message->SetAttribute( "content", source.content );
    }

    if ( !settings.effort.IsNULLOrEmpty() )
    {
        CORE::CDataNode* outputConfig = body.AddChild( "output_config", GUCEF_DATATYPE_OBJECT );
        outputConfig->SetAttribute( "effort", settings.effort );
    }
    // a request a safety classifier declines is answered by a fallback model the API picks
    body.SetAttribute( "fallbacks", CORE::CString( "default" ) );
    if ( stream )
        body.SetAttribute( "stream", true );

    headers[ "x-api-key" ] = settings.apiKey;
    headers[ "anthropic-version" ] = AnthropicApiVersion;
    headers[ "anthropic-beta" ] = AnthropicFallbackBeta;
}

/*-------------------------------------------------------------------------*/

bool
CAnthropicChatModel::ParseResponse( const CORE::CDataNode& response, CChatModelResult& result, CORE::CString& stopReason ) const
{GUCEF_TRACE;

    result.model = response.GetAttributeValue( "model" ).AsString();
    const CORE::CDataNode* usage = response.FindChild( "usage" );
    if ( GUCEF_NULL != usage )
    {
        result.inputTokens = usage->GetAttributeValue( "input_tokens" ).AsUInt32();
        result.outputTokens = usage->GetAttributeValue( "output_tokens" ).AsUInt32();
    }
    stopReason = response.GetAttributeValue( "stop_reason" ).AsString();
    if ( "refusal" == stopReason )
    {
        result.refused = true;
        result.error = "the model declined to answer";
        return false;
    }

    // the answer is the text blocks of the content; thinking blocks are left out
    const CORE::CDataNode* content = response.FindChild( "content" );
    const CORE::CDataNode* block = GUCEF_NULL != content ? content->GetFirstChild() : GUCEF_NULL;
    while ( GUCEF_NULL != block )
    {
        const CORE::CString type = block->GetAttributeValue( "type" ).AsString();
        if ( "text" == type )
            result.answer += block->GetAttributeValue( "text" ).AsString();
        else
        if ( "tool_use" == type )
        {
            CToolCall call;
            call.id = block->GetAttributeValue( "id" ).AsString();
            call.name = block->GetAttributeValue( "name" ).AsString();
            const CORE::CDataNode* input = block->FindChild( "input" );
            if ( GUCEF_NULL == input || !JsonToText( *input, call.arguments ) )
                call.arguments = "{}";
            result.toolCalls.push_back( call );
        }
        block = block->GetNext();
    }
    if ( !result.toolCalls.empty() )
        JsonToText( *content, result.vendorContent );
    return true;
}

/*-------------------------------------------------------------------------*/

CChatStreamState*
CAnthropicChatModel::CreateStreamState( CIChatDeltaSink& sink, CChatModelResult& result ) const
{GUCEF_TRACE;

    return GUCEF_NEW CAnthropicStreamState( sink, result );
}

/*-------------------------------------------------------------------------*/

bool
CAnthropicChatModel::IsOutOfTokens( const CORE::CString& stopReason ) const
{GUCEF_TRACE;

    return "max_tokens" == stopReason;
}

/*-------------------------------------------------------------------------*/

}; /* namespace AGENTIC */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
