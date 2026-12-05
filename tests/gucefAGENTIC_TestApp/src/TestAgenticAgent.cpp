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

#ifndef GUCEF_CORE_DVCPPFILEUTILS_H
#include "dvcppfileutils.h"
#define GUCEF_CORE_DVCPPFILEUTILS_H
#endif /* GUCEF_CORE_DVCPPFILEUTILS_H ? */

#include "dvcppstringutils.h"
#include "gucefAGENTIC_CFileAgentSessionStore.h"
#include "gucefAGENTIC_CToolLoopAgent.h"
#include "gucefAGENTIC_CMcpToolProvider.h"
#include "TestAgenticSupport.h"
#include "TestAgenticMcpServer.h"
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

class CRecordingEvents : public CIAgentEventSink
{
    public:

    CRecordingEvents( void ) : text(), started(), done(), allSucceeded( true ) {}

    virtual bool OnAgentText( const CORE::CString& piece ) GUCEF_VIRTUAL_OVERRIDE { text += piece; return true; }
    virtual void OnAgentToolStarted( const CToolCall& call ) GUCEF_VIRTUAL_OVERRIDE { started.push_back( call.name ); }
    virtual void OnAgentToolDone( const CToolCall& call, bool succeeded ) GUCEF_VIRTUAL_OVERRIDE
    {
        done.push_back( call.name );
        allSucceeded = allSucceeded && succeeded;
    }

    CORE::CString text;
    std::vector< CORE::CString > started;
    std::vector< CORE::CString > done;
    bool allSucceeded;
};

/*-------------------------------------------------------------------------*/

/** A response, not streamed, of an OpenAI style API that asks for one tool */
CORE::CString
AsksFor( const char* tool )
{
    return CORE::CString( "{\"choices\":[{\"message\":{\"role\":\"assistant\",\"content\":\"\",\"tool_calls\":[{\"id\":\"c1\",\"type\":\"function\",\"function\":{\"name\":\"" ) +
           tool + "\",\"arguments\":\"{}\"}}]},\"finish_reason\":\"tool_calls\"}],\"usage\":{\"prompt_tokens\":10,\"completion_tokens\":2}}";
}

const char* SaysItPassed = "{\"choices\":[{\"message\":{\"role\":\"assistant\",\"content\":\"It passed.\"},\"finish_reason\":\"stop\"}],\"usage\":{\"prompt_tokens\":20,\"completion_tokens\":3}}";

/*-------------------------------------------------------------------------*/

CAgentRequest
BuildQuestion( const CIAgentToolProviderPtr& tools )
{
    CAgentRequest request;
    request.system = "be brief";
    request.messages.push_back( CChatMessage( CChatMessage::RoleUser, "did the build pass?" ) );
    request.tools.push_back( tools );
    return request;
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      TESTS                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

void
PerformAgenticAgentTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( "AgenticAgent" );

    GUCEF_TESTFW_TESTCASE( "Test: the agent calls a tool of an MCP server and answers with what it found" )
        try
        {
            ASSERT_TRUE( AGENTICTEST::EnsureJsonCodec() );
            AGENTICTEST::CTestMcpServer mcp;
            ASSERT_TRUE( mcp.Start() );
            AGENTICTEST::CFakeModelApi api;
            AGENTICTEST::CFakeHttpServer server( &api );
            ASSERT_TRUE( server.Start() );
            CChatModelSettings settings;
            settings.vendor = "llamacpp";
            settings.baseUrl = server.GetUrl() + "/v1";
            CToolLoopAgent agent( CreateChatModel( settings ) );
            CIAgentToolProviderPtr tools( GUCEF_NEW CMcpToolProvider( mcp.CreateClient() ) );

            // only the tool that changes nothing is offered
            TChatToolVector offered;
            CORE::CString error;
            ASSERT_TRUE( tools->ListTools( offered, error ) );
            ASSERT_TRUE( 1 == offered.size() && offered[ 0 ].name == "build_status" );

            api.Answer( 200, AsksFor( "build_status" ) );
            api.ThenAnswer( 200, SaysItPassed );
            CAgentRun run;
            CAgentResult result;
            ASSERT_TRUE( agent.Run( BuildQuestion( tools ), run, GUCEF_NULL, result ) );
            ASSERT_TRUE( result.answer == "It passed." );
            ASSERT_TRUE( 30 == result.inputTokens && 5 == result.outputTokens );
            ASSERT_TRUE( 1 == result.toolsUsed.size() && 1 == mcp.GetStatusCalls() );
            ASSERT_TRUE( Contains( api.LastBody(), "build 41 of main passed" ) );

            // a tool that was not offered cannot be called by naming it
            api.Answer( 200, AsksFor( "start_build" ) );
            api.ThenAnswer( 200, SaysItPassed );
            CAgentRun second;
            ASSERT_TRUE( agent.Run( BuildQuestion( tools ), second, GUCEF_NULL, result ) );
            ASSERT_TRUE( 0 == mcp.GetStartCalls() && result.toolsUsed.empty() );
            ASSERT_TRUE( Contains( api.LastBody(), "There is no tool" ) );
            CToolCall direct;
            direct.name = "start_build";
            CORE::CString output;
            ASSERT_FALSE( tools->CallTool( direct, GUCEF_NULL, output ) );
            ASSERT_TRUE( 0 == mcp.GetStartCalls() );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Test: a followed run streams what is said before and after a tool" )
        try
        {
            ASSERT_TRUE( AGENTICTEST::EnsureJsonCodec() );
            AGENTICTEST::CTestMcpServer mcp;
            ASSERT_TRUE( mcp.Start() );
            AGENTICTEST::CFakeModelApi api;
            AGENTICTEST::CFakeHttpServer server( &api );
            ASSERT_TRUE( server.Start() );
            CChatModelSettings settings;
            settings.vendor = "llamacpp";
            settings.baseUrl = server.GetUrl() + "/v1";
            CToolLoopAgent agent( CreateChatModel( settings ) );
            CIAgentToolProviderPtr tools( GUCEF_NEW CMcpToolProvider( mcp.CreateClient() ) );

            api.Answer( 200, "data: {\"choices\":[{\"delta\":{\"content\":\"Let me look.\"}}]}\n\n"
                             "data: {\"choices\":[{\"delta\":{\"tool_calls\":[{\"index\":0,\"id\":\"c1\",\"function\":{\"name\":\"build_status\",\"arguments\":\"{}\"}}]},\"finish_reason\":\"tool_calls\"}]}\n\n"
                             "data: [DONE]\n\n" );
            api.ThenAnswer( 200, "data: {\"choices\":[{\"delta\":{\"content\":\"It passed.\"},\"finish_reason\":\"stop\"}]}\n\ndata: [DONE]\n\n" );
            CRecordingEvents events;
            CAgentRun run;
            CAgentResult result;
            ASSERT_TRUE( agent.Run( BuildQuestion( tools ), run, &events, result ) );
            ASSERT_TRUE( events.text == "Let me look. It passed." && result.answer == "Let me look. It passed." );
            ASSERT_TRUE( 1 == events.started.size() && 1 == events.done.size() && events.allSucceeded );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Test: a run ends when the model never stops asking, when it is cancelled, and goes on without tools that cannot be reached" )
        try
        {
            ASSERT_TRUE( AGENTICTEST::EnsureJsonCodec() );
            AGENTICTEST::CTestMcpServer mcp;
            ASSERT_TRUE( mcp.Start() );
            AGENTICTEST::CFakeModelApi api;
            AGENTICTEST::CFakeHttpServer server( &api );
            ASSERT_TRUE( server.Start() );
            CChatModelSettings settings;
            settings.vendor = "llamacpp";
            settings.baseUrl = server.GetUrl() + "/v1";
            CToolLoopAgent agent( CreateChatModel( settings ) );
            CIAgentToolProviderPtr tools( GUCEF_NEW CMcpToolProvider( mcp.CreateClient() ) );

            api.Answer( 200, AsksFor( "build_status" ) );
            CAgentRun run;
            run.maxModelCalls = 3;
            CAgentResult result;
            ASSERT_FALSE( agent.Run( BuildQuestion( tools ), run, GUCEF_NULL, result ) );
            ASSERT_TRUE( 3 == mcp.GetStatusCalls() && !result.error.IsNULLOrEmpty() );

            CAgentRun cancelled;
            cancelled.Cancel();
            ASSERT_FALSE( agent.Run( BuildQuestion( tools ), cancelled, GUCEF_NULL, result ) );
            ASSERT_TRUE( 3 == mcp.GetStatusCalls() );

            CIAgentToolProviderPtr gone( GUCEF_NEW CMcpToolProvider( mcp.CreateClient( "wrong-token" ) ) );
            api.Answer( 200, SaysItPassed );
            CAgentRun third;
            ASSERT_TRUE( agent.Run( BuildQuestion( gone ), third, GUCEF_NULL, result ) );
            ASSERT_FALSE( Contains( api.LastBody(), "build_status" ) );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Test: A session store keeps the text of conversations for the next process, and forgets what is emptied" )
        try
        {
            const CORE::CString directory = CORE::RelativePath( "$CURWORKDIR$/gucefAGENTIC_TestApp_sessions" );
            const CORE::CString key = "jarvis\n!room:home.example/@alice:home.example";
            TChatMessageVector kept;
            {
                CFileAgentSessionStore store( directory );
                ASSERT_TRUE( store.Save( key, TChatMessageVector() ) );
                ASSERT_TRUE( store.Load( key, kept ) && kept.empty() );

                TChatMessageVector messages( 3 );
                messages[ 0 ].role = CChatMessage::RoleUser;
                messages[ 0 ].content = "Did the \"last\" build pass?\nAnd the one before: \xc3\xa9";
                messages[ 1 ] = CChatMessage::ToolResult( "call1", "not kept", false );
                messages[ 2 ].role = CChatMessage::RoleAssistant;
                messages[ 2 ].content = "42";
                messages[ 2 ].fromOutside = true;
                ASSERT_TRUE( store.Save( key, messages ) );

                // one message is a list too
                ASSERT_TRUE( store.Save( "another", TChatMessageVector( 1, messages[ 0 ] ) ) );
            }
            CFileAgentSessionStore store( directory );
            ASSERT_TRUE( store.Load( key, kept ) );
            ASSERT_TRUE( 2 == kept.size() );
            ASSERT_TRUE( kept[ 0 ].role == "user" && kept[ 0 ].content == "Did the \"last\" build pass?\nAnd the one before: \xc3\xa9" );
            ASSERT_TRUE( kept[ 1 ].role == "assistant" && kept[ 1 ].content == "42" );
            ASSERT_TRUE( kept[ 1 ].fromOutside && !kept[ 0 ].fromOutside );
            ASSERT_TRUE( store.Load( "another", kept ) && 1 == kept.size() );
            ASSERT_TRUE( store.Load( "nothing is kept of this", kept ) && kept.empty() );

            // a file that is not what it should be is reported, not taken as a conversation
            ASSERT_TRUE( CORE::WriteStringAsTextFile( store.PathOf( "another" ), "not json" ) );
            ASSERT_FALSE( store.Load( "another", kept ) );

            ASSERT_TRUE( store.Save( key, TChatMessageVector() ) && store.Save( "another", TChatMessageVector() ) );
            ASSERT_FALSE( CORE::FileExists( store.PathOf( key ) ) );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/
