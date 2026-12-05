/*
 *  gucefAGENTIC_TestApp: tests of the gucefAGENTIC module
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

#ifndef GUCEF_TEST_FRAMEWORK_H
#include "gucef_test_framework.h"
#define GUCEF_TEST_FRAMEWORK_H
#endif /* GUCEF_TEST_FRAMEWORK_H ? */

#ifndef GUCEF_COM_CJSONRPCENDPOINT_H
#include "gucefCOM_CJsonRpcEndpoint.h"
#define GUCEF_COM_CJSONRPCENDPOINT_H
#endif /* GUCEF_COM_CJSONRPCENDPOINT_H ? */

#include "gucefAGENTIC_CIChatModel.h"
#include "gucefAGENTIC_HttpJson.h"
#include "TestAgenticSupport.h"
#include "TestAgentic.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

using namespace GUCEF;
using namespace GUCEF::AGENTIC;
using AGENTICTEST::Contains;

/*-------------------------------------------------------------------------//
//                                                                         //
//      MACROS                                                             //
//                                                                         //
//-------------------------------------------------------------------------*/

#define ERRORHERE       GUCEF_TESTFW_ERRORHERE
#define ASSERT_TRUE(t)  GUCEF_TESTFW_ASSERT_TRUE(t)
#define ASSERT_FALSE(t) GUCEF_TESTFW_ASSERT_FALSE(t)

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

class CCollectingDeltas : public CIChatDeltaSink
{
    public:

    CCollectingDeltas( void ) : pieces(), stopAfter( 0 ) {}

    virtual bool OnChatDelta( const CORE::CString& text ) GUCEF_VIRTUAL_OVERRIDE
    {
        pieces.push_back( text );
        return 0 == stopAfter || pieces.size() < stopAfter;
    }

    std::vector< CORE::CString > pieces;
    size_t stopAfter;
};

/*-------------------------------------------------------------------------*/

CChatRequest
Question( const char* text )
{
    CChatRequest request;
    request.messages.push_back( CChatMessage( CChatMessage::RoleUser, text ) );
    return request;
}

/*-------------------------------------------------------------------------*/

/** A question with a tool that takes one argument */
CChatRequest
QuestionWithTool( void )
{
    CChatRequest request = Question( "did the build pass?" );
    CChatTool tool;
    tool.name = "ci_status";
    tool.description = "The result of the last build";
    COM::CJsonRpcEndpoint::ParseJsonText( "{\"type\":\"object\",\"properties\":{\"job\":{\"type\":\"string\"}}}", tool.inputSchema );
    request.tools.push_back( tool );
    return request;
}

/*-------------------------------------------------------------------------*/

/** The request with the answer of the model and the results of its calls added */
CChatRequest
WithResults( const CChatRequest& request, const CChatModelResult& result )
{
    CChatRequest next = request;
    next.messages.push_back( result.ToMessage() );
    for ( size_t i=0; i<result.toolCalls.size(); ++i )
        next.messages.push_back( CChatMessage::ToolResult( result.toolCalls[ i ].id, "passed", i > 0 ) );
    return next;
}

/*-------------------------------------------------------------------------*/

const CORE::CDataNode*
Item( const CORE::CDataNode* array, UInt32 index )
{
    const CORE::CDataNode* item = GUCEF_NULL != array ? array->GetFirstChild() : GUCEF_NULL;
    while ( GUCEF_NULL != item && index > 0 )
    {
        item = item->GetNext();
        --index;
    }
    return item;
}

/*-------------------------------------------------------------------------*/

CORE::CString
Value( const CORE::CDataNode* node, const char* name )
{
    return GUCEF_NULL != node ? node->GetAttributeValue( name ).AsString() : CORE::CString::Empty;
}

/*-------------------------------------------------------------------------*/

const CORE::CDataNode*
Child( const CORE::CDataNode* node, const char* name )
{
    return GUCEF_NULL != node ? node->FindChild( name ) : GUCEF_NULL;
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      TESTS                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

void
PerformAgenticChatModelTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( "AgenticChatModel" );

    GUCEF_TESTFW_TESTCASE( "Test: a streamed answer arrives piece by piece, of the OpenAI style and of the Anthropic API" )
        try
        {
            ASSERT_TRUE( AGENTICTEST::EnsureJsonCodec() );
            AGENTICTEST::CFakeModelApi api;
            AGENTICTEST::CFakeHttpServer server( &api );
            ASSERT_TRUE( server.Start() );

            CChatModelSettings settings;
            settings.vendor = "llamacpp";
            settings.baseUrl = server.GetUrl() + "/v1";
            CIChatModelPtr model = CreateChatModel( settings );
            ASSERT_TRUE( !model.IsNULL() );
            CChatRequest request = Question( "hello" );

            api.Answer( 200, ": comment\n\n"
                               "data: {\"model\":\"m1\",\"choices\":[{\"delta\":{\"role\":\"assistant\",\"content\":null},\"finish_reason\":null}]}\n\n"
                               "data: {\"model\":\"m1\",\"choices\":[{\"delta\":{\"content\":\"Good \"}}]}\n\n"
                               "data: {\"model\":\"m1\",\"choices\":[{\"delta\":{\"content\":\"morning.\"},\"finish_reason\":\"stop\"}]}\n\n"
                               "data: {\"model\":\"m1\",\"choices\":[],\"usage\":{\"prompt_tokens\":7,\"completion_tokens\":3}}\n\n"
                               "data: [DONE]\n\n" );
            CCollectingDeltas sink;
            CChatModelResult result;
            ASSERT_TRUE( model->ChatStream( request, sink, GUCEF_NULL, result ) );
            ASSERT_TRUE( result.answer == "Good morning." && result.model == "m1" );
            ASSERT_TRUE( 2 == sink.pieces.size() && sink.pieces[ 0 ] == "Good " );
            ASSERT_TRUE( 7 == result.inputTokens && 3 == result.outputTokens );
            ASSERT_TRUE( Contains( api.LastBody(), "\"stream\"" ) && Contains( api.LastBody(), "include_usage" ) );

            // the sink says stop
            CCollectingDeltas stopping;
            stopping.stopAfter = 1;
            ASSERT_FALSE( model->ChatStream( request, stopping, GUCEF_NULL, result ) );
            ASSERT_TRUE( 1 == stopping.pieces.size() && result.answer == "Good " );

            // a stream that breaks off, an error in the stream and an error status
            api.Answer( 200, "data: {\"choices\":[{\"delta\":{\"content\":\"Good\"}}]}\n\n" );
            CCollectingDeltas broken;
            ASSERT_FALSE( model->ChatStream( request, broken, GUCEF_NULL, result ) );
            ASSERT_TRUE( result.answer == "Good" && !result.error.IsNULLOrEmpty() );
            api.Answer( 200, "data: {\"error\":{\"message\":\"out of memory\"}}\n\n" );
            ASSERT_FALSE( model->ChatStream( request, broken, GUCEF_NULL, result ) );
            ASSERT_TRUE( Contains( result.error, "out of memory" ) );
            api.Answer( 503, "{\"error\":{\"message\":\"loading\"}}" );
            CCollectingDeltas none;
            ASSERT_FALSE( model->ChatStream( request, none, GUCEF_NULL, result ) );
            ASSERT_TRUE( Contains( result.error, "503" ) && Contains( result.error, "loading" ) && none.pieces.empty() );

            settings.vendor = "anthropic";
            model = CreateChatModel( settings );
            api.Answer( 200, "event: message_start\ndata: {\"type\":\"message_start\",\"message\":{\"model\":\"claude\",\"usage\":{\"input_tokens\":11,\"output_tokens\":1}}}\n\n"
                               "event: content_block_delta\ndata: {\"type\":\"content_block_delta\",\"delta\":{\"type\":\"thinking_delta\",\"thinking\":\"hmm\"}}\n\n"
                               "event: ping\ndata: {\"type\":\"ping\"}\n\n"
                               "event: content_block_delta\ndata: {\"type\":\"content_block_delta\",\"delta\":{\"type\":\"text_delta\",\"text\":\"Hello.\"}}\n\n"
                               "event: message_delta\ndata: {\"type\":\"message_delta\",\"delta\":{\"stop_reason\":\"end_turn\"},\"usage\":{\"output_tokens\":4}}\n\n"
                               "event: message_stop\ndata: {\"type\":\"message_stop\"}\n\n" );
            CCollectingDeltas claude;
            ASSERT_TRUE( model->ChatStream( request, claude, GUCEF_NULL, result ) );
            ASSERT_TRUE( result.answer == "Hello." && result.model == "claude" && 1 == claude.pieces.size() );
            ASSERT_TRUE( 11 == result.inputTokens && 4 == result.outputTokens );

            api.Answer( 200, "data: {\"type\":\"message_delta\",\"delta\":{\"stop_reason\":\"refusal\"}}\n\ndata: {\"type\":\"message_stop\"}\n\n" );
            ASSERT_FALSE( model->ChatStream( request, claude, GUCEF_NULL, result ) );
            ASSERT_TRUE( result.refused );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Test: a llama.cpp model asks for tools, streamed in pieces, and is given their results" )
        try
        {
            ASSERT_TRUE( AGENTICTEST::EnsureJsonCodec() );
            AGENTICTEST::CFakeModelApi api;
            AGENTICTEST::CFakeHttpServer server( &api );
            ASSERT_TRUE( server.Start() );
            CChatModelSettings settings;
            settings.vendor = "llamacpp";
            settings.baseUrl = server.GetUrl() + "/v1";
            CIChatModelPtr model = CreateChatModel( settings );

            api.Answer( 200, "data: {\"choices\":[{\"delta\":{\"role\":\"assistant\",\"content\":null}}]}\n\n"
                             "data: {\"choices\":[{\"delta\":{\"tool_calls\":[{\"index\":0,\"id\":\"c1\",\"type\":\"function\",\"function\":{\"name\":\"ci_status\",\"arguments\":\"{\"}}]}}]}\n\n"
                             "data: {\"choices\":[{\"delta\":{\"tool_calls\":[{\"index\":0,\"function\":{\"arguments\":\"\\\"job\\\":\\\"main\\\"}\"}}]}}]}\n\n"
                             "data: {\"choices\":[{\"delta\":{\"tool_calls\":[{\"index\":1,\"id\":\"c2\",\"function\":{\"name\":\"ci_status\",\"arguments\":\"{}\"}}]}}]}\n\n"
                             "data: {\"choices\":[{\"delta\":{},\"finish_reason\":\"tool_calls\"}]}\n\n"
                             "data: [DONE]\n\n" );
            const CChatRequest request = QuestionWithTool();
            CCollectingDeltas sink;
            CChatModelResult result;
            ASSERT_TRUE( model->ChatStream( request, sink, GUCEF_NULL, result ) );
            ASSERT_TRUE( sink.pieces.empty() && 2 == result.toolCalls.size() );
            ASSERT_TRUE( result.toolCalls[ 0 ].id == "c1" && result.toolCalls[ 0 ].name == "ci_status" );
            ASSERT_TRUE( result.toolCalls[ 0 ].arguments == "{\"job\":\"main\"}" && result.toolCalls[ 1 ].id == "c2" );

            api.Answer( 200, "data: {\"choices\":[{\"delta\":{\"content\":\"It passed.\"},\"finish_reason\":\"stop\"}]}\n\ndata: [DONE]\n\n" );
            const CChatRequest followUp = WithResults( request, result );
            ASSERT_TRUE( model->ChatStream( followUp, sink, GUCEF_NULL, result ) );
            ASSERT_TRUE( result.answer == "It passed." && result.toolCalls.empty() );

            CORE::CDataNode sent;
            ASSERT_TRUE( COM::CJsonRpcEndpoint::ParseJsonText( api.LastBody(), sent ) );
            const CORE::CDataNode* messages = Child( &sent, "messages" );
            const CORE::CDataNode* call = Item( Child( Item( messages, 1 ), "tool_calls" ), 0 );
            ASSERT_TRUE( Value( call, "id" ) == "c1" && Value( Child( call, "function" ), "arguments" ) == "{\"job\":\"main\"}" );
            ASSERT_TRUE( Value( Item( messages, 2 ), "role" ) == "tool" && Value( Item( messages, 2 ), "tool_call_id" ) == "c1" );
            ASSERT_TRUE( Value( Item( messages, 2 ), "content" ) == "passed" && Value( Item( messages, 3 ), "tool_call_id" ) == "c2" );
            const CORE::CDataNode* function = Child( Item( Child( &sent, "tools" ), 0 ), "function" );
            ASSERT_TRUE( Value( function, "name" ) == "ci_status" && Value( Child( function, "parameters" ), "type" ) == "object" );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Test: a tool call that is not streamed, and one that is cut off because the tokens ran out" )
        try
        {
            ASSERT_TRUE( AGENTICTEST::EnsureJsonCodec() );
            AGENTICTEST::CFakeModelApi api;
            AGENTICTEST::CFakeHttpServer server( &api );
            ASSERT_TRUE( server.Start() );
            CChatModelSettings settings;
            settings.vendor = "openai";
            settings.baseUrl = server.GetUrl() + "/v1";
            CIChatModelPtr model = CreateChatModel( settings );

            api.Answer( 200, "{\"model\":\"m\",\"choices\":[{\"message\":{\"role\":\"assistant\",\"content\":null,\"tool_calls\":[{\"id\":\"c9\",\"type\":\"function\",\"function\":{\"name\":\"ci_status\",\"arguments\":\"{\\\"job\\\":\\\"main\\\"}\"}}]},\"finish_reason\":\"tool_calls\"}]}" );
            CChatModelResult result;
            ASSERT_TRUE( model->Chat( QuestionWithTool(), result ) );
            ASSERT_TRUE( result.answer.IsNULLOrEmpty() && 1 == result.toolCalls.size() );
            ASSERT_TRUE( result.toolCalls[ 0 ].id == "c9" && result.toolCalls[ 0 ].arguments == "{\"job\":\"main\"}" );

            api.Answer( 200, "{\"choices\":[{\"message\":{\"role\":\"assistant\",\"tool_calls\":[{\"id\":\"c9\",\"function\":{\"name\":\"ci_status\",\"arguments\":\"{\\\"jo\"}}]},\"finish_reason\":\"length\"}]}" );
            ASSERT_FALSE( model->Chat( QuestionWithTool(), result ) );
            ASSERT_TRUE( result.toolCalls.empty() && !result.error.IsNULLOrEmpty() );

            ASSERT_TRUE( CreateChatModel( CChatModelSettings() ).IsNULL() );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Test: an Anthropic model asks for a tool and gets its thinking back unchanged with the result" )
        try
        {
            ASSERT_TRUE( AGENTICTEST::EnsureJsonCodec() );
            AGENTICTEST::CFakeModelApi api;
            AGENTICTEST::CFakeHttpServer server( &api );
            ASSERT_TRUE( server.Start() );
            CChatModelSettings settings;
            settings.vendor = "anthropic";
            settings.model = "claude";
            settings.baseUrl = server.GetUrl() + "/v1";
            CIChatModelPtr model = CreateChatModel( settings );

            api.Answer( 200, "data: {\"type\":\"message_start\",\"message\":{\"model\":\"claude\",\"usage\":{\"input_tokens\":11}}}\n\n"
                             "data: {\"type\":\"content_block_start\",\"index\":0,\"content_block\":{\"type\":\"thinking\",\"thinking\":\"\",\"signature\":\"\"}}\n\n"
                             "data: {\"type\":\"content_block_delta\",\"index\":0,\"delta\":{\"type\":\"thinking_delta\",\"thinking\":\"look it up\"}}\n\n"
                             "data: {\"type\":\"content_block_delta\",\"index\":0,\"delta\":{\"type\":\"signature_delta\",\"signature\":\"sig==\"}}\n\n"
                             "data: {\"type\":\"content_block_start\",\"index\":1,\"content_block\":{\"type\":\"text\",\"text\":\"\"}}\n\n"
                             "data: {\"type\":\"content_block_delta\",\"index\":1,\"delta\":{\"type\":\"text_delta\",\"text\":\"One moment.\"}}\n\n"
                             "data: {\"type\":\"content_block_start\",\"index\":2,\"content_block\":{\"type\":\"tool_use\",\"id\":\"t1\",\"name\":\"ci_status\",\"input\":{}}}\n\n"
                             "data: {\"type\":\"content_block_delta\",\"index\":2,\"delta\":{\"type\":\"input_json_delta\",\"partial_json\":\"{\\\"job\\\":\"}}\n\n"
                             "data: {\"type\":\"content_block_delta\",\"index\":2,\"delta\":{\"type\":\"input_json_delta\",\"partial_json\":\"\\\"main\\\"}\"}}\n\n"
                             "data: {\"type\":\"content_block_start\",\"index\":3,\"content_block\":{\"type\":\"tool_use\",\"id\":\"t2\",\"name\":\"ci_status\",\"input\":{}}}\n\n"
                             "data: {\"type\":\"message_delta\",\"delta\":{\"stop_reason\":\"tool_use\"},\"usage\":{\"output_tokens\":20}}\n\n"
                             "data: {\"type\":\"message_stop\"}\n\n" );
            const CChatRequest request = QuestionWithTool();
            CCollectingDeltas sink;
            CChatModelResult result;
            ASSERT_TRUE( model->ChatStream( request, sink, GUCEF_NULL, result ) );
            ASSERT_TRUE( result.answer == "One moment." && 2 == result.toolCalls.size() );
            ASSERT_TRUE( result.toolCalls[ 0 ].arguments == "{\"job\":\"main\"}" && result.toolCalls[ 1 ].arguments == "{}" );

            api.Answer( 200, "{\"model\":\"claude\",\"stop_reason\":\"end_turn\",\"content\":[{\"type\":\"text\",\"text\":\"It passed.\"}]}" );
            ASSERT_TRUE( model->Chat( WithResults( request, result ), result ) );
            ASSERT_TRUE( result.answer == "It passed." );

            CORE::CDataNode sent;
            ASSERT_TRUE( COM::CJsonRpcEndpoint::ParseJsonText( api.LastBody(), sent ) );
            const CORE::CDataNode* messages = Child( &sent, "messages" );
            const CORE::CDataNode* content = Child( Item( messages, 1 ), "content" );
            ASSERT_TRUE( Value( Item( content, 0 ), "thinking" ) == "look it up" && Value( Item( content, 0 ), "signature" ) == "sig==" );
            ASSERT_TRUE( Value( Item( content, 1 ), "text" ) == "One moment." );
            ASSERT_TRUE( Value( Item( content, 2 ), "id" ) == "t1" && Value( Child( Item( content, 2 ), "input" ), "job" ) == "main" );
            ASSERT_TRUE( Contains( api.LastBody(), "\"input\":{}" ) );
            // both results in one user message
            const CORE::CDataNode* results = Child( Item( messages, 2 ), "content" );
            ASSERT_TRUE( Value( Item( messages, 2 ), "role" ) == "user" && GUCEF_NULL == Item( messages, 3 ) );
            ASSERT_TRUE( Value( Item( results, 0 ), "tool_use_id" ) == "t1" && Value( Item( results, 1 ), "tool_use_id" ) == "t2" );
            ASSERT_TRUE( Contains( api.LastBody(), "is_error" ) );
            ASSERT_TRUE( Value( Child( Item( Child( &sent, "tools" ), 0 ), "input_schema" ), "type" ) == "object" );

            // not streamed
            api.Answer( 200, "{\"model\":\"claude\",\"stop_reason\":\"tool_use\",\"content\":[{\"type\":\"tool_use\",\"id\":\"t3\",\"name\":\"ci_status\",\"input\":{\"job\":\"main\"}}]}" );
            ASSERT_TRUE( model->Chat( request, result ) );
            ASSERT_TRUE( 1 == result.toolCalls.size() && result.toolCalls[ 0 ].arguments == "{\"job\":\"main\"}" );
            ASSERT_TRUE( Contains( result.vendorContent, "tool_use" ) );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/
