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

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#include "gucefAGENTIC_HttpJson.h"
#include "gucefAGENTIC_COpenAiChatModel.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace AGENTIC {

namespace {

CORE::CDataNode*
AddMessage( CORE::CDataNode& messages, const CORE::CString& role, const CORE::CString& content )
{
    CORE::CDataNode* message = messages.AddChild( CORE::CString::Empty, GUCEF_DATATYPE_OBJECT );
    message->SetAttribute( "role", role );
    message->SetAttribute( "content", content );
    return message;
}

/*-------------------------------------------------------------------------*/

/** Not every server gives its calls an id, and a result is paired with its call by it */
void
EnsureCallIds( TToolCallVector& calls )
{
    for ( size_t i=0; i<calls.size(); ++i )
    {
        if ( calls[ i ].id.IsNULLOrEmpty() )
            calls[ i ].id = "call_" + CORE::UInt32ToString( (UInt32) i );
        if ( calls[ i ].arguments.IsNULLOrEmpty() )
            calls[ i ].arguments = "{}";
    }
}

/*-------------------------------------------------------------------------*/

/** The text of a member that is a string; a null gives an empty text */
CORE::CString
StringMember( const CORE::CDataNode& object, const char* name )
{
    const CORE::CVariant value = object.GetAttributeValue( name );
    return value.IsString() ? value.AsString() : CORE::CString::Empty;
}

/*-------------------------------------------------------------------------*/

class COpenAiStreamState : public CChatStreamState
{
    public:

    COpenAiStreamState( CIChatDeltaSink& sink, CChatModelResult& result )
        : CChatStreamState( sink, result ), m_calls()
    {
    }

    virtual bool OnEvent( const CORE::CDataNode& event ) GUCEF_VIRTUAL_OVERRIDE
    {
        const CORE::CString model = StringMember( event, "model" );
        if ( !model.IsNULLOrEmpty() )
            m_result.model = model;
        TakeUsage( event.FindChild( "usage" ), "prompt_tokens", "completion_tokens" );
        const CORE::CDataNode* choices = event.FindChild( "choices" );
        const CORE::CDataNode* choice = GUCEF_NULL != choices ? choices->GetFirstChild() : GUCEF_NULL;
        if ( GUCEF_NULL == choice )
            return true;
        const CORE::CString finish = StringMember( *choice, "finish_reason" );
        if ( !finish.IsNULLOrEmpty() )
            stopReason = finish;
        const CORE::CDataNode* delta = choice->FindChild( "delta" );
        if ( GUCEF_NULL == delta )
            return true;
        refusal += StringMember( *delta, "refusal" );

        // a tool call arrives in pieces, told apart by their index
        const CORE::CDataNode* calls = delta->FindChild( "tool_calls" );
        const CORE::CDataNode* piece = GUCEF_NULL != calls ? calls->GetFirstChild() : GUCEF_NULL;
        while ( GUCEF_NULL != piece )
        {
            CToolCall& call = m_calls[ piece->GetAttributeValue( "index" ).AsUInt32() ];
            const CORE::CString id = StringMember( *piece, "id" );
            if ( !id.IsNULLOrEmpty() )
                call.id = id;
            const CORE::CDataNode* function = piece->FindChild( "function" );
            if ( GUCEF_NULL != function )
            {
                const CORE::CString name = StringMember( *function, "name" );
                if ( !name.IsNULLOrEmpty() )
                    call.name = name;
                call.arguments += StringMember( *function, "arguments" );
            }
            piece = piece->GetNext();
        }
        return Deliver( StringMember( *delta, "content" ) );
    }

    virtual void Complete( void ) GUCEF_VIRTUAL_OVERRIDE
    {
        std::map< UInt32, CToolCall >::const_iterator i = m_calls.begin();
        while ( i != m_calls.end() )
        {
            m_result.toolCalls.push_back( (*i).second );
            ++i;
        }
        EnsureCallIds( m_result.toolCalls );
    }

    private:

    std::map< UInt32, CToolCall > m_calls;
};

} /* anonymous namespace */

/*-------------------------------------------------------------------------*/

COpenAiCompatibleChatModel::COpenAiCompatibleChatModel( const CChatModelSettings& settings )
    : CHttpChatModel( settings )
{
}

/*-------------------------------------------------------------------------*/

COpenAiCompatibleChatModel::~COpenAiCompatibleChatModel()
{
}

/*-------------------------------------------------------------------------*/

const char*
COpenAiCompatibleChatModel::GetPath( void ) const
{GUCEF_TRACE;

    return "/chat/completions";
}

/*-------------------------------------------------------------------------*/

const char*
COpenAiCompatibleChatModel::GetMaxTokensName( void ) const
{GUCEF_TRACE;

    return "max_tokens";
}

/*-------------------------------------------------------------------------*/

void
COpenAiCompatibleChatModel::AddVendorMembers( bool stream, CORE::CDataNode& body ) const
{GUCEF_TRACE;
}

/*-------------------------------------------------------------------------*/

void
COpenAiCompatibleChatModel::BuildRequest( const CChatRequest& request        ,
                                          bool stream                        ,
                                          CORE::CDataNode& body              ,
                                          CORE::CString::StringMap& headers  ) const
{GUCEF_TRACE;

    const CChatModelSettings& settings = GetSettings();
    if ( !settings.model.IsNULLOrEmpty() )
        body.SetAttribute( "model", settings.model );
    body.SetAttribute( GetMaxTokensName(), settings.maxTokens );

    CORE::CDataNode* messages = body.AddChild( "messages", GUCEF_DATATYPE_ARRAY );
    if ( !request.system.IsNULLOrEmpty() )
        AddMessage( *messages, "system", request.system );
    for ( size_t i=0; i<request.messages.size(); ++i )
    {
        const CChatMessage& source = request.messages[ i ];
        CORE::CDataNode* message = AddMessage( *messages, source.role, source.content );
        if ( CChatMessage::RoleTool == source.role )
            message->SetAttribute( "tool_call_id", source.toolCallId );
        if ( source.toolCalls.empty() )
            continue;
        CORE::CDataNode* calls = message->AddChild( "tool_calls", GUCEF_DATATYPE_ARRAY );
        for ( size_t c=0; c<source.toolCalls.size(); ++c )
        {
            CORE::CDataNode* call = calls->AddChild( CORE::CString::Empty, GUCEF_DATATYPE_OBJECT );
            call->SetAttribute( "id", source.toolCalls[ c ].id );
            call->SetAttribute( "type", CORE::CString( "function" ) );
            CORE::CDataNode* function = call->AddChild( "function", GUCEF_DATATYPE_OBJECT );
            function->SetAttribute( "name", source.toolCalls[ c ].name );
            function->SetAttribute( "arguments", source.toolCalls[ c ].arguments );
        }
    }

    if ( !request.tools.empty() )
    {
        CORE::CDataNode* tools = body.AddChild( "tools", GUCEF_DATATYPE_ARRAY );
        for ( size_t i=0; i<request.tools.size(); ++i )
        {
            CORE::CDataNode* tool = tools->AddChild( CORE::CString::Empty, GUCEF_DATATYPE_OBJECT );
            tool->SetAttribute( "type", CORE::CString( "function" ) );
            CORE::CDataNode* function = tool->AddChild( "function", GUCEF_DATATYPE_OBJECT );
            function->SetAttribute( "name", request.tools[ i ].name );
            function->SetAttribute( "description", request.tools[ i ].description );
            CORE::CDataNode schema( request.tools[ i ].inputSchema );
            schema.SetName( "parameters" );
            function->AddChild( schema );
        }
    }

    if ( stream )
        body.SetAttribute( "stream", true );
    AddVendorMembers( stream, body );

    if ( !settings.apiKey.IsNULLOrEmpty() )
        headers[ "Authorization" ] = "Bearer " + settings.apiKey;
}

/*-------------------------------------------------------------------------*/

bool
COpenAiCompatibleChatModel::ParseResponse( const CORE::CDataNode& response, CChatModelResult& result, CORE::CString& stopReason ) const
{GUCEF_TRACE;

    result.model = StringMember( response, "model" );
    const CORE::CDataNode* usage = response.FindChild( "usage" );
    if ( GUCEF_NULL != usage )
    {
        result.inputTokens = usage->GetAttributeValue( "prompt_tokens" ).AsUInt32();
        result.outputTokens = usage->GetAttributeValue( "completion_tokens" ).AsUInt32();
    }

    const CORE::CDataNode* choices = response.FindChild( "choices" );
    const CORE::CDataNode* choice = GUCEF_NULL != choices ? choices->GetFirstChild() : GUCEF_NULL;
    const CORE::CDataNode* reply = GUCEF_NULL != choice ? choice->FindChild( "message" ) : GUCEF_NULL;
    if ( GUCEF_NULL == reply )
    {
        result.error = "the response has no message";
        return false;
    }
    stopReason = StringMember( *choice, "finish_reason" );
    const CORE::CString refusal = StringMember( *reply, "refusal" );
    if ( !refusal.IsNULLOrEmpty() )
    {
        result.refused = true;
        result.error = "the model declined to answer: " + refusal;
        return false;
    }
    result.answer = StringMember( *reply, "content" );

    const CORE::CDataNode* calls = reply->FindChild( "tool_calls" );
    const CORE::CDataNode* entry = GUCEF_NULL != calls ? calls->GetFirstChild() : GUCEF_NULL;
    while ( GUCEF_NULL != entry )
    {
        const CORE::CDataNode* function = entry->FindChild( "function" );
        if ( GUCEF_NULL != function )
        {
            CToolCall call;
            call.id = StringMember( *entry, "id" );
            call.name = StringMember( *function, "name" );
            call.arguments = StringMember( *function, "arguments" );
            result.toolCalls.push_back( call );
        }
        entry = entry->GetNext();
    }
    EnsureCallIds( result.toolCalls );
    return true;
}

/*-------------------------------------------------------------------------*/

CChatStreamState*
COpenAiCompatibleChatModel::CreateStreamState( CIChatDeltaSink& sink, CChatModelResult& result ) const
{GUCEF_TRACE;

    return GUCEF_NEW COpenAiStreamState( sink, result );
}

/*-------------------------------------------------------------------------*/

bool
COpenAiCompatibleChatModel::IsOutOfTokens( const CORE::CString& stopReason ) const
{GUCEF_TRACE;

    return "length" == stopReason;
}

/*-------------------------------------------------------------------------*/

COpenAiChatModel::COpenAiChatModel( const CChatModelSettings& settings )
    : COpenAiCompatibleChatModel( settings )
{
}

/*-------------------------------------------------------------------------*/

COpenAiChatModel::~COpenAiChatModel()
{
}

/*-------------------------------------------------------------------------*/

const char*
COpenAiChatModel::GetMaxTokensName( void ) const
{GUCEF_TRACE;

    return "max_completion_tokens";
}

/*-------------------------------------------------------------------------*/

static void
AskForStreamUsage( CORE::CDataNode& body )
{
    CORE::CDataNode* streamOptions = body.AddChild( "stream_options", GUCEF_DATATYPE_OBJECT );
    streamOptions->SetAttribute( "include_usage", true );
}

/*-------------------------------------------------------------------------*/

void
COpenAiChatModel::AddVendorMembers( bool stream, CORE::CDataNode& body ) const
{GUCEF_TRACE;

    if ( stream )
        AskForStreamUsage( body );
}

/*-------------------------------------------------------------------------*/

CLlamaCppChatModel::CLlamaCppChatModel( const CChatModelSettings& settings )
    : COpenAiCompatibleChatModel( settings )
{
}

/*-------------------------------------------------------------------------*/

CLlamaCppChatModel::~CLlamaCppChatModel()
{
}

/*-------------------------------------------------------------------------*/

void
CLlamaCppChatModel::AddVendorMembers( bool stream, CORE::CDataNode& body ) const
{GUCEF_TRACE;

    CORE::CDataNode* templateArgs = body.AddChild( "chat_template_kwargs", GUCEF_DATATYPE_OBJECT );
    templateArgs->SetAttribute( "enable_thinking", GetSettings().thinking );
    if ( stream )
        AskForStreamUsage( body );
}

/*-------------------------------------------------------------------------*/

}; /* namespace AGENTIC */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
