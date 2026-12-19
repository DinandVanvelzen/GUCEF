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

#ifndef GUCEF_MT_CSCOPEMUTEX_H
#include "gucefMT_CScopeMutex.h"
#define GUCEF_MT_CSCOPEMUTEX_H
#endif /* GUCEF_MT_CSCOPEMUTEX_H ? */

#ifndef GUCEF_MT_DVMTOSWRAP_H
#include "gucefMT_dvmtoswrap.h"
#define GUCEF_MT_DVMTOSWRAP_H
#endif /* GUCEF_MT_DVMTOSWRAP_H ? */

#ifndef GUCEF_CORE_CCOREGLOBAL_H
#include "gucefCORE_CCoreGlobal.h"
#define GUCEF_CORE_CCOREGLOBAL_H
#endif /* GUCEF_CORE_CCOREGLOBAL_H ? */

#ifndef GUCEF_CORE_CTASKMANAGER_H
#include "gucefCORE_CTaskManager.h"
#define GUCEF_CORE_CTASKMANAGER_H
#endif /* GUCEF_CORE_CTASKMANAGER_H ? */

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#ifndef GUCEF_WEB_CWEBGLOBAL_H
#include "gucefWEB_CWebGlobal.h"
#define GUCEF_WEB_CWEBGLOBAL_H
#endif /* GUCEF_WEB_CWEBGLOBAL_H ? */

#ifndef GUCEF_TEST_FRAMEWORK_H
#include "gucef_test_framework.h"
#define GUCEF_TEST_FRAMEWORK_H
#endif /* GUCEF_TEST_FRAMEWORK_H ? */

#include "gucefChatHub_TextUtils.h"
#include "gucefChatHub_CMatrixBackend.h"
#include "TestChatHubSupport.h"
#include "TestChatHub.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

using namespace GUCEF;
using namespace GUCEFChatHub;
using namespace CHATHUBTEST;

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

static const char* ThreadPoolName = "gucefChatHubTest";

/** The messages and the state the sink of the backend is told */
class CCollectingSink : public IChatBackendSink
{
    public:

    CCollectingSink( void ) : lock(), messages(), calls(), endedCalls(), connected( 0 ), disconnected( 0 ) {}

    virtual void OnChatConnected( void ) GUCEF_VIRTUAL_OVERRIDE { MT::CScopeMutex l( lock ); ++connected; }
    virtual void OnChatDisconnected( void ) GUCEF_VIRTUAL_OVERRIDE { MT::CScopeMutex l( lock ); ++disconnected; }
    virtual void OnChatMessage( const SChatMessage& message ) GUCEF_VIRTUAL_OVERRIDE { MT::CScopeMutex l( lock ); messages.push_back( message ); }

    virtual void OnChatCall( const SChatCall& call ) GUCEF_VIRTUAL_OVERRIDE { MT::CScopeMutex l( lock ); calls.push_back( call ); }
    virtual void OnChatCallEnded( const CORE::CString& callId ) GUCEF_VIRTUAL_OVERRIDE { MT::CScopeMutex l( lock ); endedCalls.push_back( callId ); }

    UInt32 MessageCount( void ) { MT::CScopeMutex l( lock ); return (UInt32) messages.size(); }
    UInt32 CallEventCount( void ) { MT::CScopeMutex l( lock ); return (UInt32) ( calls.size() + endedCalls.size() ); }

    MT::CMutex lock;
    std::vector< SChatMessage > messages;
    std::vector< SChatCall > calls;
    std::vector< CORE::CString > endedCalls;
    UInt32 connected;
    UInt32 disconnected;
};

/*-------------------------------------------------------------------------*/

/**
 *  A Matrix server with what the backend uses. The account of the bot is @bot:test.local with the password "pw".
 *  Rooms: !own (the room "botroom" of the bot), !fam (the shared room "family"), !dm (a chat of two, the bot was in it
 *  before), !inv (a chat the bot is invited to). The sync request answers at once; the first has no events (what is in
 *  it is from before the bot started), the later ones the responses the test queued.
 */
class CFakeMatrix : public IFakeHttpHandler
{
    public:

    CFakeMatrix( void ) : lock(), queued(), requestLog(), sent(), uploads(), typingCount( 0 ), loginCount( 0 ), syncCount( 0 ), unauthorized( 0 ), nextBatchNumber( 1 ) {}

    virtual void OnHttpRequest( const WEB::CHttpRequestData& request, WEB::CHttpResponseData& response ) GUCEF_VIRTUAL_OVERRIDE
    {
        const CORE::CString method = request.requestType.Uppercase();
        const CORE::CString path = request.requestUri;
        const CORE::CString query = request.requestUriParams;
        CORE::CString auth;
        WEB::CHttpRequestData::TStringMap::const_iterator a = request.otherHeaders.find( "authorization" );
        if ( a != request.otherHeaders.end() )
            auth = (*a).second;

        MT::CScopeMutex l( lock );
        requestLog += method + " " + path + ( query.IsNULLOrEmpty() ? CORE::CString::Empty : "?" + query ) + "\n";

        if ( method == "POST" && Contains( path, "/_matrix/client/v3/login" ) )
        {
            ++loginCount;
            const CORE::CString body = BodyOf( request );
            if ( !Contains( body, "\"password\":\"pw\"" ) && !Contains( body, "\"password\": \"pw\"" ) )
            {
                RespondJson( response, 403, "{\"errcode\":\"M_FORBIDDEN\",\"error\":\"Invalid username or password\"}" );
                return;
            }
            RespondJson( response, 200, "{\"access_token\":\"tok-bot\",\"user_id\":\"@bot:test.local\",\"device_id\":\"chathub-bot\"}" );
            return;
        }

        if ( auth != "Bearer tok-bot" )
        {
            ++unauthorized;
            RespondJson( response, 401, "{\"errcode\":\"M_UNKNOWN_TOKEN\",\"error\":\"Unrecognised access token\"}" );
            return;
        }

        if ( method == "POST" && Contains( path, "/_matrix/client/v3/join/" ) )
        {
            if ( Contains( path, "botroom" ) )
                RespondJson( response, 200, "{\"room_id\":\"!own:test.local\"}" );
            else
            if ( Contains( path, "family" ) )
                RespondJson( response, 200, "{\"room_id\":\"!fam:test.local\"}" );
            else
            if ( Contains( path, "inv" ) )
                RespondJson( response, 200, "{\"room_id\":\"!inv:test.local\"}" );
            else
                RespondJson( response, 404, "{\"errcode\":\"M_NOT_FOUND\",\"error\":\"Room not found\"}" );
            return;
        }

        if ( method == "GET" && Contains( path, "/_matrix/client/v3/sync" ) )
        {
            ++syncCount;
            if ( !Contains( query, "since=" ) )
            {
                // the state of the rooms, and an old message that the bot must not answer
                RespondJson( response, 200,
                    "{\"next_batch\":\"s1\",\"rooms\":{"
                    "\"invite\":{\"!inv:test.local\":{\"invite_state\":{\"events\":[]}}},"
                    "\"join\":{"
                    "\"!own:test.local\":{\"summary\":{\"m.joined_member_count\":3},\"timeline\":{\"events\":[]}},"
                    "\"!fam:test.local\":{\"summary\":{\"m.joined_member_count\":4},\"timeline\":{\"events\":[]}},"
                    "\"!dm:test.local\":{\"summary\":{\"m.joined_member_count\":2},\"timeline\":{\"events\":["
                    "{\"type\":\"m.room.message\",\"sender\":\"@alice:test.local\",\"event_id\":\"$old\",\"content\":{\"msgtype\":\"m.text\",\"body\":\"from before\"}}]}}"
                    "}}}" );
                return;
            }
            if ( !queued.empty() )
            {
                const CORE::CString next = queued.front();
                queued.erase( queued.begin() );
                ++nextBatchNumber;
                RespondJson( response, 200, next );
                return;
            }
            // nothing happens: a held request ends at its timeout
            MT::ThreadDelay( 50 );
            RespondJson( response, 200, "{\"next_batch\":\"s" + CORE::UInt32ToString( nextBatchNumber ) + "\"}" );
            return;
        }

        if ( method == "PUT" && ( Contains( path, "/send/m.room.message/" ) || Contains( path, "/send/m.call." ) ) )
        {
            sent.push_back( path + "\n" + BodyOf( request ) );
            RespondJson( response, 200, "{\"event_id\":\"$sent\"}" );
            return;
        }

        if ( method == "POST" && Contains( path, "/_matrix/media/v3/upload" ) )
        {
            uploads.push_back( request.contentRepresentation + " " + CORE::UInt32ToString( request.content.GetDataSize() ) );
            RespondJson( response, 200, "{\"content_uri\":\"mxc://test.local/pic1\"}" );
            return;
        }
        if ( method == "PUT" && Contains( path, "/typing/" ) )
        {
            ++typingCount;
            RespondJson( response, 200, "{}" );
            return;
        }

        if ( method == "GET" && Contains( path, "/media/download/test.local/abc123" ) )
        {
            if ( Contains( path, "/_matrix/client/v1/" ) )
                RespondBytes( response, 200, "audio/ogg", "OggS-fake-voice-message" );
            else
                RespondJson( response, 404, "{\"errcode\":\"M_UNRECOGNIZED\"}" );
            return;
        }

        RespondJson( response, 404, "{\"errcode\":\"M_UNRECOGNIZED\",\"error\":\"unknown\"}" );
    }

    void Queue( const CORE::CString& json )
    {
        MT::CScopeMutex l( lock );
        queued.push_back( json );
    }

    UInt32 SentCount( void ) { MT::CScopeMutex l( lock ); return (UInt32) sent.size(); }
    CORE::CString Sent( UInt32 index ) { MT::CScopeMutex l( lock ); return index < sent.size() ? sent[ index ] : CORE::CString::Empty; }
    CORE::CString Log( void ) { MT::CScopeMutex l( lock ); return requestLog; }
    CORE::CString Upload( UInt32 index ) { MT::CScopeMutex l( lock ); return index < uploads.size() ? uploads[ index ] : CORE::CString::Empty; }
    UInt32 Typing( void ) { MT::CScopeMutex l( lock ); return typingCount; }

    MT::CMutex lock;
    std::vector< CORE::CString > queued;
    CORE::CString requestLog;
    std::vector< CORE::CString > sent;
    std::vector< CORE::CString > uploads;
    UInt32 typingCount;
    UInt32 loginCount;
    UInt32 syncCount;
    UInt32 unauthorized;
    UInt32 nextBatchNumber;
};

/*-------------------------------------------------------------------------*/

SBotSettings
TestBot( void )
{
    SBotSettings bot;
    bot.nick = "bot";
    bot.password = "pw";
    bot.displayName = "Bot";
    bot.room = "botroom";
    bot.channels.push_back( "family" );
    return bot;
}

/*-------------------------------------------------------------------------*/

SMatrixSettings
TestServer( const CORE::CString& url )
{
    SMatrixSettings server;
    server.homeserverUrl = url + "/";
    server.serverName = "test.local";
    server.syncTimeoutInMs = 1000;
    server.requestTimeoutInMs = 5000;
    return server;
}

/*-------------------------------------------------------------------------*/

/** Pulses the backend until the condition holds: the messages arrive on the thread that pulses */
template< typename TCondition >
bool
PulseUntil( CMatrixBackend& backend, TCondition condition, UInt32 timeoutInMs )
{
    UInt32 waitedInMs = 0;
    while ( waitedInMs < timeoutInMs )
    {
        backend.Pulse();
        if ( condition() )
            return true;
        MT::ThreadDelay( 25 );
        waitedInMs += 25;
    }
    backend.Pulse();
    return condition();
}

/*-------------------------------------------------------------------------*/

/** What an account in volatile mode does in a room of the bot that is not for the bot: a message, an edit, a reaction; and bob */
const char* SyncOfVolatileAccount =
    "{\"next_batch\":\"s3\",\"rooms\":{\"join\":{"
    "\"!fam:test.local\":{\"timeline\":{\"events\":["
    "{\"type\":\"m.room.message\",\"sender\":\"@alice:test.local\",\"event_id\":\"$v1\",\"content\":{\"msgtype\":\"m.text\",\"body\":\"not for the bot\"}},"
    "{\"type\":\"m.room.message\",\"sender\":\"@alice:test.local\",\"event_id\":\"$v2\",\"content\":{\"msgtype\":\"m.text\",\"body\":\"* edited\","
    "\"m.relates_to\":{\"rel_type\":\"m.replace\",\"event_id\":\"$v1\"}}},"
    "{\"type\":\"m.reaction\",\"sender\":\"@alice:test.local\",\"event_id\":\"$v3\",\"content\":{\"m.relates_to\":{\"rel_type\":\"m.annotation\",\"event_id\":\"$8\",\"key\":\"+1\"}}},"
    "{\"type\":\"m.room.message\",\"sender\":\"@bob:test.local\",\"event_id\":\"$v4\",\"content\":{\"msgtype\":\"m.text\",\"body\":\"bob talks\"}}"
    "]}}}}}";

const char* SyncWithEvents =
    "{\"next_batch\":\"s2\",\"rooms\":{\"join\":{"
    // the room of the bot: a message, a mention of someone else, its own message, a recording, an edit
    "\"!own:test.local\":{\"timeline\":{\"events\":["
    "{\"type\":\"m.room.message\",\"sender\":\"@alice:test.local\",\"event_id\":\"$1\",\"content\":{\"msgtype\":\"m.text\",\"body\":\"hello bot\"}},"
    "{\"type\":\"m.room.message\",\"sender\":\"@alice:test.local\",\"event_id\":\"$3\",\"content\":{\"msgtype\":\"m.text\",\"body\":\"hi\",\"m.mentions\":{\"user_ids\":[\"@bob:test.local\"]}}},"
    "{\"type\":\"m.room.message\",\"sender\":\"@bot:test.local\",\"event_id\":\"$4\",\"content\":{\"msgtype\":\"m.text\",\"body\":\"my own words\"}},"
    "{\"type\":\"m.room.message\",\"sender\":\"@alice:test.local\",\"event_id\":\"$5\",\"content\":{\"msgtype\":\"m.audio\",\"body\":\"Voice message\",\"url\":\"mxc://test.local/abc123\","
    "\"info\":{\"mimetype\":\"audio/ogg\",\"size\":23,\"duration\":4200}}},"
    "{\"type\":\"m.room.message\",\"sender\":\"@alice:test.local\",\"event_id\":\"$6\",\"content\":{\"msgtype\":\"m.text\",\"body\":\"* hello bot (edited)\","
    "\"m.relates_to\":{\"rel_type\":\"m.replace\",\"event_id\":\"$1\"}}},"
    // a call into a room of three or more is not for the bot
    "{\"type\":\"m.call.invite\",\"sender\":\"@alice:test.local\",\"event_id\":\"$18\",\"content\":{\"call_id\":\"c-room\",\"version\":\"1\",\"lifetime\":60000,\"offer\":{\"type\":\"offer\",\"sdp\":\"v=0\"}}}"
    "]}},"
    // the shared room: a message to everybody, one that addresses the bot by name, one by mention, a recording
    "\"!fam:test.local\":{\"timeline\":{\"events\":["
    "{\"type\":\"m.room.message\",\"sender\":\"@alice:test.local\",\"event_id\":\"$7\",\"content\":{\"msgtype\":\"m.text\",\"body\":\"hello everyone\"}},"
    "{\"type\":\"m.room.message\",\"sender\":\"@bob:test.local\",\"event_id\":\"$8\",\"content\":{\"msgtype\":\"m.text\",\"body\":\"bot: what time is it\"}},"
    "{\"type\":\"m.room.message\",\"sender\":\"@alice:test.local\",\"event_id\":\"$9\",\"content\":{\"msgtype\":\"m.text\",\"body\":\"somebody tell me the weather\","
    "\"m.mentions\":{\"user_ids\":[\"@bot:test.local\"]}}},"
    "{\"type\":\"m.room.message\",\"sender\":\"@alice:test.local\",\"event_id\":\"$10\",\"content\":{\"msgtype\":\"m.audio\",\"body\":\"Voice message\",\"url\":\"mxc://test.local/abc123\"}}"
    "]}},"
    // the chat of two
    "\"!dm:test.local\":{\"timeline\":{\"events\":["
    "{\"type\":\"m.room.message\",\"sender\":\"@alice:test.local\",\"event_id\":\"$11\",\"content\":{\"msgtype\":\"m.text\",\"body\":\"just between us\"}}"
    "]}},"
    // the chat the bot was invited to is joined and has two members
    "\"!inv:test.local\":{\"summary\":{\"m.joined_member_count\":2},\"timeline\":{\"events\":["
    "{\"type\":\"m.room.message\",\"sender\":\"@carol:test.local\",\"event_id\":\"$12\",\"content\":{\"msgtype\":\"m.text\",\"body\":\"hello from a new chat\"}},"
    // a call, one that waited longer than its lifetime, one of a bot of the hub is not tested here; then the caller hangs up another
    "{\"type\":\"m.call.invite\",\"sender\":\"@carol:test.local\",\"event_id\":\"$14\",\"unsigned\":{\"age\":120},\"content\":{\"call_id\":\"c1\",\"party_id\":\"p1\",\"version\":\"1\",\"lifetime\":60000,"
    "\"offer\":{\"type\":\"offer\",\"sdp\":\"v=0\\r\\nm=audio 9 UDP/TLS/RTP/SAVPF 111\\r\\n\"}}},"
    "{\"type\":\"m.call.invite\",\"sender\":\"@carol:test.local\",\"event_id\":\"$15\",\"unsigned\":{\"age\":90000},\"content\":{\"call_id\":\"c-old\",\"party_id\":\"p1\",\"version\":\"1\",\"lifetime\":60000,"
    "\"offer\":{\"type\":\"offer\",\"sdp\":\"v=0\"}}},"
    "{\"type\":\"m.call.candidates\",\"sender\":\"@carol:test.local\",\"event_id\":\"$16\",\"content\":{\"call_id\":\"c1\",\"version\":\"1\"}},"
    "{\"type\":\"m.call.hangup\",\"sender\":\"@carol:test.local\",\"event_id\":\"$17\",\"content\":{\"call_id\":\"c1\",\"version\":\"1\"}}"
    "]}},"
    // a room the bot knows nothing about
    "\"!other:test.local\":{\"timeline\":{\"events\":["
    "{\"type\":\"m.room.message\",\"sender\":\"@alice:test.local\",\"event_id\":\"$13\",\"content\":{\"msgtype\":\"m.text\",\"body\":\"bot: are you listening\"}}"
    "]}}"
    "}}}";

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      TESTS                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

void
PerformChatHubMatrixTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( "ChatHubMatrix" );

    GUCEF_TESTFW_TESTCASE( "Test: the helpers of the Matrix backend make aliases, local parts, URL parts, JSON strings and file names" )
        try
        {
            ASSERT_TRUE( CMatrixBackend::AliasOf( "claude", "home.example" ) == "#claude:home.example" );
            ASSERT_TRUE( CMatrixBackend::AliasOf( "#claude", "home.example" ) == "#claude:home.example" );
            ASSERT_TRUE( CMatrixBackend::AliasOf( "#claude:other.example", "home.example" ) == "#claude:other.example" );
            ASSERT_TRUE( CMatrixBackend::AliasOf( "", "home.example" ).IsNULLOrEmpty() );
            ASSERT_TRUE( CMatrixBackend::LocalPartOf( "@Alice:home.example" ) == "alice" );
            ASSERT_TRUE( CMatrixBackend::LocalPartOf( "@bob" ) == "bob" );
            // a user of another server is not the user of this one with the same name
            ASSERT_TRUE( CMatrixBackend::AccountOf( "@Alice:home.example", "home.example" ) == "alice" );
            ASSERT_TRUE( CMatrixBackend::AccountOf( "@alice:elsewhere.example", "home.example" ) == "@alice:elsewhere.example" );
            ASSERT_TRUE( CMatrixBackend::UrlEncode( "#family:home.example" ) == "%23family%3Ahome.example" );
            ASSERT_TRUE( CMatrixBackend::UrlEncode( "!abc:x y" ) == "%21abc%3Ax%20y" );
            ASSERT_TRUE( CMatrixBackend::JsonString( "a\"b\\c\nd\te" ) == "\"a\\\"b\\\\c\\nd\\te\"" );
            ASSERT_TRUE( CMatrixBackend::JsonString( CORE::CString( "\x01" ) ) == "\"\\u0001\"" );
            ASSERT_TRUE( CMatrixBackend::FileNameForMimeType( "audio/ogg" ) == "voice.ogg" );
            ASSERT_TRUE( CMatrixBackend::FileNameForMimeType( "audio/mpeg" ) == "voice.mp3" );
            ASSERT_TRUE( CMatrixBackend::FileNameForMimeType( "audio/mp4" ) == "voice.m4a" );
            ASSERT_TRUE( CMatrixBackend::FileNameForMimeType( "audio/x-wav" ) == "voice.wav" );
            ASSERT_TRUE( CMatrixBackend::FileNameForMimeType( "" ) == "voice.ogg" );

            // the size of a picture from its header, for the info of an m.image
            const unsigned char jpeg[ 21 ] = { 0xFF, 0xD8, 0xFF, 0xE0, 0, 4, 'J', 'F', 0xFF, 0xC0, 0, 11, 8, 0x03, 0x00, 0x05, 0x00, 3, 1, 0x22, 0 };
            CORE::CDynamicBuffer picture;
            picture.CopyFrom( sizeof( jpeg ), jpeg );
            UInt32 width = 0;
            UInt32 height = 0;
            ASSERT_TRUE( CMatrixBackend::ImageSize( picture, width, height ) && 1280 == width && 768 == height );
            const CORE::CString content = CMatrixBackend::ImageMessageJson( "mxc://x/y", "image/jpeg", picture, "" );
            ASSERT_TRUE( Contains( content, "\"body\":\"picture.jpg\"" ) && Contains( content, "\"w\":1280,\"h\":768" ) );
            CORE::CDynamicBuffer gif;
            gif.CopyFrom( 4, "GIF8" );
            ASSERT_FALSE( CMatrixBackend::ImageSize( gif, width, height ) );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Test: a message is for the bot in a chat of two, in its room unless it is for someone else, and in a shared room only when it addresses the bot; never from a bot" )
        try
        {
            CORE::CString::StringVector otherBots;
            otherBots.push_back( "gpt" );
            CMatrixBackend backend( TestBot(), TestServer( "http://127.0.0.1:1" ), otherBots, ThreadPoolName );
            backend.TestSetUserId( "@bot:test.local" );
            backend.TestSetRoom( "!own:test.local", CHATSCOPE_OWN_ROOM, "#botroom:test.local", 3 );
            backend.TestSetRoom( "!fam:test.local", CHATSCOPE_SHARED_ROOM, "#family:test.local", 4 );
            CORE::CString::StringVector none;
            CORE::CString::StringVector mentionsBot;
            mentionsBot.push_back( "@bot:test.local" );
            CORE::CString::StringVector mentionsBob;
            mentionsBob.push_back( "@bob:test.local" );
            SChatMessage m;

            // the room of the bot
            ASSERT_TRUE( backend.Classify( "!own:test.local", "@alice:test.local", "hello", none, false, m ) );
            ASSERT_TRUE( CHATSCOPE_OWN_ROOM == m.scope && m.text == "hello" && m.senderName == "alice" && m.accountId == "alice" );
            ASSERT_TRUE( m.conversationKey == "!own:test.local" && m.replyTarget == "!own:test.local" && m.roomName == "#botroom:test.local" );
            ASSERT_TRUE( backend.Classify( "!own:test.local", "@alice:test.local", "bot: hello", none, false, m ) && m.text == "hello" );
            ASSERT_TRUE( backend.Classify( "!own:test.local", "@alice:test.local", "x", mentionsBot, false, m ) );
            ASSERT_FALSE( backend.Classify( "!own:test.local", "@alice:test.local", "x", mentionsBob, false, m ) );
            ASSERT_FALSE( backend.Classify( "!own:test.local", "@alice:test.local", "gpt: are you there", none, false, m ) );
            ASSERT_FALSE( backend.Classify( "!own:test.local", "@gpt:test.local", "hello", none, false, m ) );
            ASSERT_FALSE( backend.Classify( "!own:test.local", "@bot:test.local", "my own words", none, false, m ) );
            ASSERT_TRUE( backend.Classify( "!own:test.local", "@alice:test.local", "", none, true, m ) && m.text.IsNULLOrEmpty() );

            // a shared room
            ASSERT_FALSE( backend.Classify( "!fam:test.local", "@alice:test.local", "hello everyone", none, false, m ) );
            ASSERT_TRUE( backend.Classify( "!fam:test.local", "@bob:test.local", "bot: what time is it", none, false, m ) );
            ASSERT_TRUE( CHATSCOPE_SHARED_ROOM == m.scope && m.text == "what time is it" && m.senderName == "bob" );
            ASSERT_TRUE( backend.Classify( "!fam:test.local", "@bob:test.local", "@bot what time is it", none, false, m ) && m.text == "what time is it" );
            ASSERT_TRUE( backend.Classify( "!fam:test.local", "@bob:test.local", "what time is it", mentionsBot, false, m ) && m.text == "what time is it" );
            ASSERT_FALSE( backend.Classify( "!fam:test.local", "@bob:test.local", "what time is it", mentionsBob, false, m ) );
            ASSERT_FALSE( backend.Classify( "!fam:test.local", "@bob:test.local", "", none, true, m ) );

            // a chat of two, and a room that is not one of the bot's
            backend.TestSetRoom( "!dm:test.local", CHATSCOPE_PRIVATE, "", 2 );
            backend.TestSetRoom( "!big:test.local", CHATSCOPE_PRIVATE, "", 5 );
            ASSERT_TRUE( backend.Classify( "!dm:test.local", "@alice:test.local", "just between us", none, false, m ) );
            ASSERT_TRUE( CHATSCOPE_PRIVATE == m.scope && m.conversationKey == "private:alice" && m.replyTarget == "!dm:test.local" && m.roomName.IsNULLOrEmpty() );
            ASSERT_FALSE( backend.Classify( "!big:test.local", "@alice:test.local", "bot: hello", none, false, m ) );
            ASSERT_FALSE( backend.Classify( "!unknown:test.local", "@alice:test.local", "bot: hello", none, false, m ) );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Test: the Matrix backend logs in, joins its rooms and the chats it is invited to, delivers only the messages that are for the bot, answers with a mention, shows typing and fetches a recording" )
        try
        {
            GUCEF_TESTFW_SKIP_IF( !EnsureJsonCodec(), "the JSON codec plugin is not next to the test application" );
            CORE::CCoreGlobal::Instance();
            WEB::CWebGlobal::Instance();
            CORE::ThreadPoolPtr pool = CORE::CCoreGlobal::Instance()->GetTaskManager().GetOrCreateThreadPool( ThreadPoolName, true );
            ASSERT_TRUE( !pool.IsNULL() );
            pool->SetDesiredMinNrOfWorkerThreads( 6 );
            pool->SetDesiredMaxTotalNrOfThreads( 6 );

            CFakeMatrix matrix;
            CFakeHttpServer http( &matrix );
            ASSERT_TRUE( http.Start() );

            CORE::CString::StringVector otherBots;
            CCollectingSink sink;
            CMatrixEventIndex index( CORE::CString::Empty );
            CMatrixBackend backend( TestBot(), TestServer( http.GetUrl() ), otherBots, ThreadPoolName );
            backend.SetSink( &sink );
            backend.SetEventIndex( &index );
            ASSERT_TRUE( backend.Connect() );

            // logged in, joined, and the state of the rooms learned
            ASSERT_TRUE( PulseUntil( backend, [&sink]() { return sink.connected > 0; }, 15000 ) );
            ASSERT_TRUE( backend.IsReady() );
            ASSERT_TRUE( 0 == sink.MessageCount() );
            const CORE::CString log = matrix.Log();
            ASSERT_TRUE( Contains( log, "botroom" ) && Contains( log, "family" ) );
            ASSERT_TRUE( Contains( log, "!inv:test.local" ) || Contains( log, "%21inv%3Atest.local" ) );

            // what happens next: twelve events in five rooms, six are for the bot
            matrix.Queue( SyncWithEvents );
            ASSERT_TRUE( PulseUntil( backend, [&sink]() { return sink.MessageCount() >= 6; }, 15000 ) );
            MT::ThreadDelay( 300 );
            backend.Pulse();
            ASSERT_TRUE( 6 == sink.MessageCount() );

            ASSERT_TRUE( sink.messages[ 0 ].text == "hello bot" && CHATSCOPE_OWN_ROOM == sink.messages[ 0 ].scope );
            ASSERT_TRUE( sink.messages[ 1 ].hasAudio && sink.messages[ 1 ].audio.source == "mxc://test.local/abc123" &&
                         sink.messages[ 1 ].audio.mimeType == "audio/ogg" && sink.messages[ 1 ].audio.fileName == "voice.ogg" &&
                         23 == sink.messages[ 1 ].audio.sizeInBytes && 4200 == sink.messages[ 1 ].audio.durationInMs && sink.messages[ 1 ].text.IsNULLOrEmpty() );
            ASSERT_TRUE( sink.messages[ 2 ].text == "what time is it" && CHATSCOPE_SHARED_ROOM == sink.messages[ 2 ].scope && sink.messages[ 2 ].senderName == "bob" );
            ASSERT_TRUE( sink.messages[ 3 ].text == "somebody tell me the weather" && CHATSCOPE_SHARED_ROOM == sink.messages[ 3 ].scope );
            ASSERT_TRUE( sink.messages[ 4 ].text == "just between us" && CHATSCOPE_PRIVATE == sink.messages[ 4 ].scope );
            ASSERT_TRUE( sink.messages[ 5 ].text == "hello from a new chat" && CHATSCOPE_PRIVATE == sink.messages[ 5 ].scope && sink.messages[ 5 ].senderName == "carol" );
            ASSERT_TRUE( sink.messages[ 5 ].replyTarget == "!inv:test.local" );

            // the call of the chat of two arrives with its offer, then ends; the one that waited too long and the one in a room do not
            ASSERT_TRUE( PulseUntil( backend, [&sink]() { return sink.CallEventCount() >= 2; }, 15000 ) );
            ASSERT_TRUE( 1 == sink.calls.size() && 1 == sink.endedCalls.size() );
            if ( 1 == sink.calls.size() && 1 == sink.endedCalls.size() )
            {
                const SChatCall& call = sink.calls[ 0 ];
                ASSERT_TRUE( call.callId == "c1" && call.partyId == "p1" && call.callVersion == "1" && call.senderName == "carol" );
                ASSERT_TRUE( call.replyTarget == "!inv:test.local" && call.conversationKey == "private:carol" && Contains( call.offerSdp, "m=audio 9" ) );
                ASSERT_TRUE( sink.endedCalls[ 0 ] == "c1" );
            }

            // answers: in a room with the name of the person and a mention of them, in a chat of two plain
            backend.SendTyping( "!own:test.local", true );
            backend.SendReply( "!own:test.local", CHATSCOPE_OWN_ROOM, "alice", "hi \"there\"", "alice" );
            backend.SendReply( "!inv:test.local", CHATSCOPE_PRIVATE, "carol", "plain answer", "carol" );
            ASSERT_TRUE( PulseUntil( backend, [&matrix]() { return matrix.SentCount() >= 2 && matrix.Typing() >= 1; }, 15000 ) );
            const CORE::CString first = matrix.Sent( 0 );
            ASSERT_TRUE( Contains( first, "!own:test.local" ) || Contains( first, "%21own%3Atest.local" ) );
            ASSERT_TRUE( Contains( first, "\"msgtype\":\"m.text\"" ) && Contains( first, "alice: hi \\\"there\\\"" ) );
            ASSERT_TRUE( Contains( first, "\"m.mentions\":{\"user_ids\":[\"@alice:test.local\"]}" ) );
            const CORE::CString second = matrix.Sent( 1 );
            ASSERT_TRUE( Contains( second, "\"body\":\"plain answer\"" ) && Contains( second, "\"m.mentions\":{}" ) );

            // the answer to the call and the end of one: events of the room, with the version and the id of the bot as the caller sent them
            ASSERT_TRUE( backend.SupportsCalls() );
            backend.AnswerCall( sink.calls[ 0 ], "v=0\r\na=ice-lite\r\n" );
            backend.EndCall( sink.calls[ 0 ], true, "user_hangup" );
            SChatCall unanswered = sink.calls[ 0 ];
            unanswered.callVersion = "0";
            backend.EndCall( unanswered, false, "user_busy" );
            ASSERT_TRUE( PulseUntil( backend, [&matrix]() { return matrix.SentCount() >= 5; }, 15000 ) );
            const CORE::CString answer = matrix.Sent( 2 );
            ASSERT_TRUE( Contains( answer, "/send/m.call.answer/" ) && ( Contains( answer, "!inv:test.local" ) || Contains( answer, "%21inv%3Atest.local" ) ) );
            ASSERT_TRUE( Contains( answer, "\"call_id\":\"c1\"" ) && Contains( answer, "\"party_id\":\"chathub-bot\"" ) && Contains( answer, "\"version\":\"1\"" ) );
            ASSERT_TRUE( Contains( answer, "\"answer\":{\"type\":\"answer\",\"sdp\":\"v=0\\r\\na=ice-lite\\r\\n\"}" ) );
            const CORE::CString hangup = matrix.Sent( 3 );
            ASSERT_TRUE( Contains( hangup, "/send/m.call.hangup/" ) && Contains( hangup, "\"reason\":\"user_hangup\"" ) );
            const CORE::CString reject = matrix.Sent( 4 );
            ASSERT_TRUE( Contains( reject, "/send/m.call.reject/" ) && Contains( reject, "\"version\":0" ) && !Contains( reject, "party_id" ) );

            // a picture: uploaded, then sent as an m.image of the room with its size
            const unsigned char png[ 24 ] = { 0x89, 'P', 'N', 'G', 0x0D, 0x0A, 0x1A, 0x0A, 0, 0, 0, 13, 'I', 'H', 'D', 'R', 0, 0, 4, 0, 0, 0, 3, 0 };
            CORE::CDynamicBuffer picture;
            picture.CopyFrom( sizeof( png ), png );
            ASSERT_TRUE( backend.SendImage( "!inv:test.local", "image/png", picture, "a red fox", "carol" ) );
            ASSERT_FALSE( backend.SendImage( "!inv:test.local", "image/png", CORE::CDynamicBuffer(), "nothing", "carol" ) );
            ASSERT_TRUE( PulseUntil( backend, [&matrix]() { return matrix.SentCount() >= 6; }, 15000 ) );
            ASSERT_TRUE( matrix.Upload( 0 ) == "image/png 24" );
            const CORE::CString image = matrix.Sent( 5 );
            ASSERT_TRUE( Contains( image, "/send/m.room.message/" ) && ( Contains( image, "!inv:test.local" ) || Contains( image, "%21inv%3Atest.local" ) ) );
            ASSERT_TRUE( Contains( image, "\"msgtype\":\"m.image\"" ) && Contains( image, "\"url\":\"mxc://test.local/pic1\"" ) );
            ASSERT_TRUE( Contains( image, "\"body\":\"a red fox\"" ) && Contains( image, "\"filename\":\"picture.png\"" ) );
            ASSERT_TRUE( Contains( image, "\"mimetype\":\"image/png\",\"size\":24,\"w\":1024,\"h\":768" ) );

            // what the bot posted is in the index with the account it answered: call events and typing are not.
            // The server has the last message before the backend has its reply, so wait for the entry
            ASSERT_TRUE( PulseUntil( backend, [&index]() { return index.GetCount() >= 3; }, 15000 ) );
            TMatrixPostedEventVector forAlice = index.EntriesOf( "alice" );
            ASSERT_TRUE( 1 == forAlice.size() && forAlice[ 0 ].roomId == "!own:test.local" && forAlice[ 0 ].eventId == "$sent" && forAlice[ 0 ].bot == "bot" );
            TMatrixPostedEventVector forCarol = index.EntriesOf( "carol" );
            ASSERT_TRUE( 2 == forCarol.size() );
            if ( 2 == forCarol.size() )
                ASSERT_TRUE( forCarol[ 0 ].mediaUri.IsNULLOrEmpty() && forCarol[ 1 ].mediaUri == "mxc://test.local/pic1" && forCarol[ 1 ].roomId == "!inv:test.local" );
            ASSERT_TRUE( 3 == index.GetCount() );
            ASSERT_TRUE( backend.IsPrivateChat( "!inv:test.local" ) && !backend.IsPrivateChat( "!own:test.local" ) );

            // a picture and an answer in a room are noted for the account the bot says they are for, not for whoever
            // addressed the bot last there (alice); an account of another server is mentioned by its own id
            backend.SendImage( "!own:test.local", "image/png", picture, "for dave", "dave" );
            backend.SendReply( "!own:test.local", CHATSCOPE_OWN_ROOM, "eve", "hi eve", "@eve:other.example" );
            ASSERT_TRUE( PulseUntil( backend, [&index]() { return index.GetCount() >= 5; }, 15000 ) );
            ASSERT_TRUE( 1 == index.EntriesOf( "dave" ).size() && 1 == index.EntriesOf( "alice" ).size() );
            ASSERT_TRUE( 1 == index.EntriesOf( "@eve:other.example" ).size() && index.EntriesOf( "eve" ).empty() );
            ASSERT_TRUE( PulseUntil( backend, [&matrix]() { return matrix.SentCount() >= 8; }, 15000 ) );
            ASSERT_TRUE( Contains( matrix.Sent( 6 ) + matrix.Sent( 7 ), "\"m.mentions\":{\"user_ids\":[\"@eve:other.example\"]}" ) );

            // every event of an account in volatile mode in a room of the bot is noted for the end of the mode: also
            // what is not for the bot, edits and reactions; nothing of other accounts
            SVolatileSettings volatileSettings;
            volatileSettings.enabled = true;
            TVolatileAccountsPtr volatileAccounts( GUCEF_NEW CVolatileAccounts( volatileSettings ) );
            ASSERT_TRUE( volatileAccounts->Activate( "alice" ) );
            index.SetVolatileAccounts( volatileAccounts );
            const size_t messagesBefore = sink.MessageCount();
            matrix.Queue( SyncOfVolatileAccount );
            ASSERT_TRUE( PulseUntil( backend, [&index]() { return index.VolatileEntriesOf( "alice", true ).size() >= 3; }, 15000 ) );
            TMatrixPostedEventVector noted = index.VolatileEntriesOf( "alice", true );
            ASSERT_TRUE( 3 == noted.size() );
            if ( 3 == noted.size() )
                ASSERT_TRUE( noted[ 0 ].eventId == "$v1" && noted[ 1 ].eventId == "$v2" && noted[ 2 ].eventId == "$v3" && noted[ 2 ].roomId == "!fam:test.local" );
            ASSERT_TRUE( index.VolatileEntriesOf( "bob", true ).empty() );
            ASSERT_TRUE( messagesBefore == sink.MessageCount() );
            index.SetVolatileAccounts( TVolatileAccountsPtr() );

            // the recording
            CORE::CDynamicBuffer bytes;
            CORE::CString error;
            ASSERT_TRUE( backend.FetchAudio( sink.messages[ 1 ].audio, bytes, error ) );
            ASSERT_TRUE( 23 == bytes.GetDataSize() && 0 == memcmp( bytes.GetConstBufferPtr(), "OggS-fake-voice-message", 23 ) );
            SChatAudio missing;
            missing.source = "not a media address";
            ASSERT_FALSE( backend.FetchAudio( missing, bytes, error ) );
            ASSERT_TRUE( 0 == matrix.unauthorized );

            // stopping ends the two threads
            backend.Disconnect( "test done" );
            ASSERT_FALSE( backend.IsReady() );
            http.Stop();
        }
        catch ( const GUCEF::TESTFW::STestSkipRequest& )
        {
            throw;      // a skip, handled by the test case
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_LONG_TESTCASE( "Test: the Matrix backend keeps trying to log in with a wrong password and reports nothing as connected" )
        try
        {
            GUCEF_TESTFW_SKIP_IF( !EnsureJsonCodec(), "the JSON codec plugin is not next to the test application" );
            CORE::CCoreGlobal::Instance();
            WEB::CWebGlobal::Instance();
            CORE::ThreadPoolPtr pool = CORE::CCoreGlobal::Instance()->GetTaskManager().GetOrCreateThreadPool( ThreadPoolName, true );
            pool->SetDesiredMinNrOfWorkerThreads( 6 );
            pool->SetDesiredMaxTotalNrOfThreads( 6 );

            CFakeMatrix matrix;
            CFakeHttpServer http( &matrix );
            ASSERT_TRUE( http.Start() );
            SBotSettings bot = TestBot();
            bot.password = "wrong";
            CORE::CString::StringVector otherBots;
            CCollectingSink sink;
            CMatrixBackend backend( bot, TestServer( http.GetUrl() ), otherBots, ThreadPoolName );
            backend.SetSink( &sink );
            ASSERT_TRUE( backend.Connect() );
            const bool connected = PulseUntil( backend, [&sink]() { return sink.connected > 0; }, 3000 );
            ASSERT_FALSE( connected );
            ASSERT_FALSE( backend.IsReady() );
            ASSERT_TRUE( matrix.loginCount >= 1 );
            backend.Disconnect( "test done" );
            http.Stop();
        }
        catch ( const GUCEF::TESTFW::STestSkipRequest& )
        {
            throw;      // a skip, handled by the test case
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/
