/*
 *  gucefChatHub_TestApp: tests of the gucefChatHub chat hub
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

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

#ifndef GUCEF_TEST_FRAMEWORK_H
#include "gucef_test_framework.h"
#define GUCEF_TEST_FRAMEWORK_H
#endif /* GUCEF_TEST_FRAMEWORK_H ? */

#ifndef GUCEF_MT_CSCOPEMUTEX_H
#include "gucefMT_CScopeMutex.h"
#define GUCEF_MT_CSCOPEMUTEX_H
#endif /* GUCEF_MT_CSCOPEMUTEX_H ? */

#include "gucefChatHub_TextUtils.h"
#include "gucefChatHub_LlmVendorClient.h"
#include "TestChatHubSupport.h"
#include "TestChatHub.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

using namespace GUCEF;
using namespace GUCEFChatHub;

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

/** A model API that answers every request with one prepared response */
class CFakeStreamingModel : public CHATHUBTEST::IFakeHttpHandler
{
    public:

    CFakeStreamingModel( void ) : lock(), status( 200 ), answer(), lastBody() {}

    virtual void OnHttpRequest( const WEB::CHttpRequestData& request, WEB::CHttpResponseData& response ) GUCEF_VIRTUAL_OVERRIDE
    {
        MT::CScopeMutex scope( lock );
        lastBody = CHATHUBTEST::BodyOf( request );
        CHATHUBTEST::RespondBytes( response, status, 200 == status ? "text/event-stream" : "application/json", answer );
    }

    void Answer( int newStatus, const CORE::CString& body ) { MT::CScopeMutex scope( lock ); status = newStatus; answer = body; }
    CORE::CString LastBody( void ) { MT::CScopeMutex scope( lock ); return lastBody; }

    MT::CMutex lock;
    int status;
    CORE::CString answer;
    CORE::CString lastBody;
};

/*-------------------------------------------------------------------------*/

class CCollectingDeltas : public ILlmDeltaSink
{
    public:

    CCollectingDeltas( void ) : pieces(), stopAfter( 0 ) {}

    virtual bool OnLlmDelta( const CORE::CString& text ) GUCEF_VIRTUAL_OVERRIDE
    {
        pieces.push_back( text );
        return 0 == stopAfter || pieces.size() < stopAfter;
    }

    std::vector< CORE::CString > pieces;
    size_t stopAfter;
};

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      TESTS                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

void
PerformChatHubTextTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( "ChatHubText" );

    GUCEF_TESTFW_TESTCASE( "Test: a streamed answer arrives piece by piece, of the OpenAI style and of the Anthropic API" )
        try
        {
            ASSERT_TRUE( CHATHUBTEST::EnsureJsonCodec() );
            CFakeStreamingModel model;
            CHATHUBTEST::CFakeHttpServer server( &model );
            ASSERT_TRUE( server.Start() );

            SLlmSettings settings;
            settings.vendor = "llamacpp";
            settings.baseUrl = server.GetUrl() + "/v1";
            TChatTurnVector turns( 1 );
            turns[ 0 ].role = "user";
            turns[ 0 ].content = "hello";

            model.Answer( 200, ": comment\n\n"
                               "data: {\"model\":\"m1\",\"choices\":[{\"delta\":{\"role\":\"assistant\",\"content\":null},\"finish_reason\":null}]}\n\n"
                               "data: {\"model\":\"m1\",\"choices\":[{\"delta\":{\"content\":\"Good \"}}]}\n\n"
                               "data: {\"model\":\"m1\",\"choices\":[{\"delta\":{\"content\":\"morning.\"},\"finish_reason\":\"stop\"}]}\n\n"
                               "data: {\"model\":\"m1\",\"choices\":[],\"usage\":{\"prompt_tokens\":7,\"completion_tokens\":3}}\n\n"
                               "data: [DONE]\n\n" );
            CCollectingDeltas sink;
            SLlmResult result;
            ASSERT_TRUE( ChatStream( settings, "be brief", turns, sink, GUCEF_NULL, result ) );
            ASSERT_TRUE( result.answer == "Good morning." && result.model == "m1" );
            ASSERT_TRUE( 2 == sink.pieces.size() && sink.pieces[ 0 ] == "Good " );
            ASSERT_TRUE( 7 == result.inputTokens && 3 == result.outputTokens );
            ASSERT_TRUE( CHATHUBTEST::Contains( model.LastBody(), "\"stream\"" ) && CHATHUBTEST::Contains( model.LastBody(), "include_usage" ) );

            // the sink says stop
            CCollectingDeltas stopping;
            stopping.stopAfter = 1;
            ASSERT_FALSE( ChatStream( settings, "", turns, stopping, GUCEF_NULL, result ) );
            ASSERT_TRUE( 1 == stopping.pieces.size() && result.answer == "Good " );

            // a stream that breaks off, an error in the stream and an error status
            model.Answer( 200, "data: {\"choices\":[{\"delta\":{\"content\":\"Good\"}}]}\n\n" );
            CCollectingDeltas broken;
            ASSERT_FALSE( ChatStream( settings, "", turns, broken, GUCEF_NULL, result ) );
            ASSERT_TRUE( result.answer == "Good" && !result.error.IsNULLOrEmpty() );
            model.Answer( 200, "data: {\"error\":{\"message\":\"out of memory\"}}\n\n" );
            ASSERT_FALSE( ChatStream( settings, "", turns, broken, GUCEF_NULL, result ) );
            ASSERT_TRUE( CHATHUBTEST::Contains( result.error, "out of memory" ) );
            model.Answer( 503, "{\"error\":{\"message\":\"loading\"}}" );
            CCollectingDeltas none;
            ASSERT_FALSE( ChatStream( settings, "", turns, none, GUCEF_NULL, result ) );
            ASSERT_TRUE( CHATHUBTEST::Contains( result.error, "503" ) && CHATHUBTEST::Contains( result.error, "loading" ) && none.pieces.empty() );

            settings.vendor = "anthropic";
            model.Answer( 200, "event: message_start\ndata: {\"type\":\"message_start\",\"message\":{\"model\":\"claude\",\"usage\":{\"input_tokens\":11,\"output_tokens\":1}}}\n\n"
                               "event: content_block_delta\ndata: {\"type\":\"content_block_delta\",\"delta\":{\"type\":\"thinking_delta\",\"thinking\":\"hmm\"}}\n\n"
                               "event: ping\ndata: {\"type\":\"ping\"}\n\n"
                               "event: content_block_delta\ndata: {\"type\":\"content_block_delta\",\"delta\":{\"type\":\"text_delta\",\"text\":\"Hello.\"}}\n\n"
                               "event: message_delta\ndata: {\"type\":\"message_delta\",\"delta\":{\"stop_reason\":\"end_turn\"},\"usage\":{\"output_tokens\":4}}\n\n"
                               "event: message_stop\ndata: {\"type\":\"message_stop\"}\n\n" );
            CCollectingDeltas claude;
            ASSERT_TRUE( ChatStream( settings, "", turns, claude, GUCEF_NULL, result ) );
            ASSERT_TRUE( result.answer == "Hello." && result.model == "claude" && 1 == claude.pieces.size() );
            ASSERT_TRUE( 11 == result.inputTokens && 4 == result.outputTokens );

            model.Answer( 200, "data: {\"type\":\"message_delta\",\"delta\":{\"stop_reason\":\"refusal\"}}\n\ndata: {\"type\":\"message_stop\"}\n\n" );
            ASSERT_FALSE( ChatStream( settings, "", turns, claude, GUCEF_NULL, result ) );
            ASSERT_TRUE( result.refused );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Test: a line is addressed to a bot by its name with a colon or comma, with an @, or by an @name further on; not by a sentence that starts with the name" )
        try
        {
            CORE::CString rest;
            ASSERT_TRUE( IsAddressedTo( "claude: hello", "claude", rest ) && rest == "hello" );
            ASSERT_TRUE( IsAddressedTo( "Claude, hello there", "claude", rest ) && rest == "hello there" );
            ASSERT_TRUE( IsAddressedTo( "@claude what is 2+2", "claude", rest ) && rest == "what is 2+2" );
            ASSERT_TRUE( IsAddressedTo( "  claude:  ", "claude", rest ) && rest.IsNULLOrEmpty() );
            ASSERT_TRUE( IsAddressedTo( "please ask @claude about it", "claude", rest ) && rest == "please ask @claude about it" );
            ASSERT_FALSE( IsAddressedTo( "claude is great", "claude", rest ) );
            ASSERT_FALSE( IsAddressedTo( "hello everyone", "claude", rest ) );
            ASSERT_FALSE( IsAddressedTo( "claude: hello", "", rest ) );

            CORE::CString::StringVector nicks;
            nicks.push_back( "gpt" );
            nicks.push_back( "gemini" );
            CORE::CString addressee;
            ASSERT_TRUE( StartsWithAddressOf( "Gemini: and you?", nicks, addressee ) && addressee == "gemini" );
            ASSERT_FALSE( StartsWithAddressOf( "gptx: no", nicks, addressee ) );
            ASSERT_FALSE( StartsWithAddressOf( "nobody: no", nicks, addressee ) );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Test: a text is split into lines that fit an IRC message, at breaks and spaces, never inside a UTF-8 character" )
        try
        {
            std::vector< std::string > lines;
            SplitForIrc( "one\n\ntwo\r\nthree", 400, lines );
            ASSERT_TRUE( 3 == lines.size() && "one" == lines[ 0 ] && "two" == lines[ 1 ] && "three" == lines[ 2 ] );

            lines.clear();
            SplitForIrc( "aaaa bbbb cccc dddd", 9, lines );
            ASSERT_TRUE( 2 == lines.size() && "aaaa bbbb" == lines[ 0 ] && "cccc dddd" == lines[ 1 ] );

            // 10 two byte characters at 8 bytes per line (the smallest): 4 characters per line, none cut in two
            std::string accented;
            for ( int i=0; i<10; ++i )
                accented += "\xC3\xA9";
            lines.clear();
            SplitForIrc( accented, 8, lines );
            ASSERT_TRUE( 3 == lines.size() );
            size_t total = 0;
            for ( size_t i=0; i<lines.size(); ++i )
            {
                ASSERT_TRUE( lines[ i ].size() <= 8 && 0 == lines[ i ].size() % 2 );
                total += lines[ i ].size();
            }
            ASSERT_TRUE( 20 == total );

            ASSERT_TRUE( "a b" == TrimWhitespace( " \t a b \r\n" ) );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/
