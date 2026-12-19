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

#include <string>
#include <vector>

#include <sys/stat.h>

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

#ifndef GUCEF_CORE_DVCPPFILEUTILS_H
#include "dvcppfileutils.h"
#define GUCEF_CORE_DVCPPFILEUTILS_H
#endif /* GUCEF_CORE_DVCPPFILEUTILS_H ? */

#ifndef GUCEF_WEB_CWEBGLOBAL_H
#include "gucefWEB_CWebGlobal.h"
#define GUCEF_WEB_CWEBGLOBAL_H
#endif /* GUCEF_WEB_CWEBGLOBAL_H ? */

#ifndef GUCEF_TEST_FRAMEWORK_H
#include "gucef_test_framework.h"
#define GUCEF_TEST_FRAMEWORK_H
#endif /* GUCEF_TEST_FRAMEWORK_H ? */

#include "gucefAGENTIC_CFileAgentSessionStore.h"
#include "gucefChatHub_LlmBot.h"
#include "gucefChatHub_CImageBot.h"
#include "gucefChatHub_CMatrixWiper.h"
#include "gucefChatHub_CWipeService.h"
#include "TestChatHubSupport.h"
#include "TestChatHub.h"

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
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

using namespace GUCEF;
using namespace GUCEFChatHub;
using namespace CHATHUBTEST;

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

const char* ThreadPoolName = "gucefChatHubWipeTest";

SChatMessage
Said( const char* who, EChatScope scope, const char* text, const char* target = GUCEF_NULL )
{
    SChatMessage m;
    m.text = text;
    m.senderName = who;
    m.accountId = who;
    m.accountVerified = true;
    m.scope = scope;
    m.addressed = CHATSCOPE_PRIVATE != scope;
    m.replyTarget = GUCEF_NULL != target ? CORE::CString( target ) : ( CHATSCOPE_PRIVATE == scope ? CORE::CString( "!dm" ) : CORE::CString( "!room" ) );
    m.conversationKey = CHATSCOPE_PRIVATE == scope ? "private:" + CORE::CString( who ) : m.replyTarget;
    m.roomName = CHATSCOPE_PRIVATE == scope ? CORE::CString::Empty : CORE::CString( "#family" );
    return m;
}

/*-------------------------------------------------------------------------*/

CORE::CString
LastReply( CFakeBackend* backend )
{
    std::vector< CFakeBackend::SReply > replies = backend->GetReplies();
    return replies.empty() ? CORE::CString::Empty : replies.back().text;
}

/*-------------------------------------------------------------------------*/

void
PumpFor( UInt32 durationInMs )
{
    for ( UInt32 waitedInMs=0; waitedInMs<durationInMs; waitedInMs+=20 )
    {
        CORE::CCoreGlobal::Instance()->GetPulseGenerator()->ForceDirectPulse();
        MT::ThreadDelay( 20 );
    }
}

/*-------------------------------------------------------------------------*/

bool
WaitForReplyCount( CFakeBackend* backend, UInt32 count, UInt32 timeoutInMs )
{
    for ( UInt32 waitedInMs=0; waitedInMs<timeoutInMs; waitedInMs+=20 )
    {
        CORE::CCoreGlobal::Instance()->GetPulseGenerator()->ForceDirectPulse();
        if ( backend->GetReplyCount() >= count )
            return true;
        MT::ThreadDelay( 20 );
    }
    return backend->GetReplyCount() >= count;
}

/*-------------------------------------------------------------------------*/

AGENTIC::CChatMessage
Turn( const char* role, const char* content )
{
    AGENTIC::CChatMessage turn;
    turn.role = role;
    turn.content = content;
    return turn;
}

/*-------------------------------------------------------------------------*/

/** The code in "... !wipe voiceprint confirm 123456 within ..." */
CORE::CString
CodeOf( const CORE::CString& reply )
{
    const std::string text = reply.STL_String();
    const std::string marker = "confirm ";
    const size_t at = text.find( marker );
    if ( std::string::npos == at )
        return CORE::CString::Empty;
    const size_t end = text.find( ' ', at + marker.size() );
    return CORE::CString( text.substr( at + marker.size(), std::string::npos == end ? std::string::npos : end - at - marker.size() ) );
}

/*-------------------------------------------------------------------------*/

/** A model of the OpenAI API: answers "answer N" and keeps the bodies it was sent */
class CFakeModel : public IFakeHttpHandler
{
    public:

    CFakeModel( void ) : lock(), bodies() {}

    virtual void OnHttpRequest( const WEB::CHttpRequestData& request, WEB::CHttpResponseData& response ) GUCEF_VIRTUAL_OVERRIDE
    {
        MT::CScopeMutex l( lock );
        bodies.push_back( BodyOf( request ) );
        const CORE::CString answer = "answer " + CORE::UInt32ToString( (UInt32) bodies.size() );
        if ( Contains( bodies.back(), "stream_options" ) )
        {
            RespondBytes( response, 200, "text/event-stream",
                          "data: {\"model\":\"fake-model\",\"choices\":[{\"delta\":{\"content\":\"" + answer + "\"}}]}\n\n"
                          "data: {\"model\":\"fake-model\",\"choices\":[{\"delta\":{},\"finish_reason\":\"stop\"}],\"usage\":{\"prompt_tokens\":5,\"completion_tokens\":7}}\n\n"
                          "data: [DONE]\n\n" );
            return;
        }
        RespondJson( response, 200, "{\"model\":\"fake-model\",\"choices\":[{\"message\":{\"role\":\"assistant\",\"content\":\"" + answer +
                     "\"},\"finish_reason\":\"stop\"}],\"usage\":{\"prompt_tokens\":5,\"completion_tokens\":7}}" );
    }

    CORE::CString LastBody( void ) { MT::CScopeMutex l( lock ); return bodies.empty() ? CORE::CString::Empty : bodies.back(); }

    MT::CMutex lock;
    std::vector< CORE::CString > bodies;
};

/*-------------------------------------------------------------------------*/

/** The picture tool: one small PNG per call */
class CFakePictureTool : public AGENTIC::CIAgentToolProvider
{
    public:

    virtual bool ListTools( AGENTIC::TChatToolVector& tools, CORE::CString& error ) GUCEF_VIRTUAL_OVERRIDE
    {
        AGENTIC::CChatTool tool;
        tool.name = CImageBot::ToolName;
        tools.push_back( tool );
        return true;
    }

    virtual bool CallTool( const AGENTIC::CToolCall& call, const WEB::CIHttpClientCancelQuery* cancel, CORE::CString& result ) GUCEF_VIRTUAL_OVERRIDE
    {
        result = "no picture";
        return false;
    }

    virtual bool CallToolWithAttachments( const AGENTIC::CToolCall& call, const WEB::CIHttpClientCancelQuery* cancel, CORE::CString& result,
                                          UInt32& inputTokens, UInt32& outputTokens, AGENTIC::TAgentAttachmentVector& attachments ) GUCEF_VIRTUAL_OVERRIDE
    {
        AGENTIC::CAgentAttachment picture;
        picture.mimeType = "image/png";
        picture.data.CopyFrom( 8, "\x89PNG\r\n\x1A\n" );
        attachments.push_back( picture );
        result = "The picture is made";
        return true;
    }
};

/*-------------------------------------------------------------------------*/

/**
 *  The Synapse admin API and the login, with what a wipe of alice uses. Rooms of alice: !dm1 (with bot, where she asks),
 *  !dm2 (with imagegenerator), !fam (a room of four). The media id "bad" cannot be deleted; one redaction of alice fails.
 */
class CFakeSynapse : public IFakeHttpHandler
{
    public:

    CFakeSynapse( void ) : lock(), log(), ownMediaCalls( 0 ), statusCalls( 0 ), reportBeforePurge( false ), purgeFails( false ), holdPurge( false ), askingBackend( GUCEF_NULL ) {}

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
        log += method + " " + path + ( query.IsNULLOrEmpty() ? CORE::CString::Empty : "?" + query ) + "\n";

        if ( method == "POST" && Contains( path, "/_matrix/client/v3/login" ) )
        {
            if ( !Contains( BodyOf( request ), "apw" ) )
            {
                RespondJson( response, 403, "{\"errcode\":\"M_FORBIDDEN\"}" );
                return;
            }
            RespondJson( response, 200, "{\"access_token\":\"tok-admin\",\"user_id\":\"@hub-admin:test.local\"}" );
            return;
        }
        if ( auth != "Bearer tok-admin" )
        {
            RespondJson( response, 401, "{\"errcode\":\"M_UNKNOWN_TOKEN\"}" );
            return;
        }
        if ( method == "GET" && Contains( path, "/_synapse/admin/v2/users/" ) )
        {
            if ( Contains( path, "alice" ) )
                RespondJson( response, 200, "{\"name\":\"@alice:test.local\",\"admin\":false}" );
            else
            if ( Contains( path, "root" ) )
                RespondJson( response, 200, "{\"name\":\"@root:test.local\",\"admin\":true}" );
            else
                RespondJson( response, 404, "{\"errcode\":\"M_NOT_FOUND\"}" );
            return;
        }
        if ( method == "GET" && Contains( path, "/joined_rooms" ) )
        {
            RespondJson( response, 200, "{\"joined_rooms\":[\"!dm1:test.local\",\"!dm2:test.local\",\"!fam:test.local\"],\"total\":3}" );
            return;
        }
        if ( method == "GET" && Contains( path, "/members" ) )
        {
            if ( Contains( path, "dm1" ) )
                RespondJson( response, 200, "{\"members\":[\"@alice:test.local\",\"@bot:test.local\"],\"total\":2}" );
            else
            if ( Contains( path, "dm2" ) )
                RespondJson( response, 200, "{\"members\":[\"@imagegenerator:test.local\",\"@alice:test.local\"],\"total\":2}" );
            else
                RespondJson( response, 200, "{\"members\":[\"@alice:test.local\",\"@bob:test.local\",\"@bot:test.local\",\"@carol:test.local\"],\"total\":4}" );
            return;
        }
        if ( method == "DELETE" && Contains( path, "/_synapse/admin/v1/media/" ) )
        {
            if ( Contains( path, "/bad" ) )
                RespondJson( response, 403, "{\"errcode\":\"M_FORBIDDEN\"}" );
            else
                RespondJson( response, 200, "{\"deleted_media\":[\"x\"],\"total\":1}" );
            return;
        }
        if ( method == "DELETE" && Contains( path, "/media" ) && Contains( path, "/users/" ) )
        {
            ++ownMediaCalls;
            RespondJson( response, 200, 1 == ownMediaCalls ? "{\"deleted_media\":[\"u1\",\"u2\"],\"total\":2}" : "{\"deleted_media\":[],\"total\":0}" );
            return;
        }
        if ( method == "POST" && Contains( path, "/redact" ) && Contains( path, "/_synapse/admin/v1/user/" ) )
        {
            RespondJson( response, 200, "{\"redact_id\":\"r1\"}" );
            return;
        }
        if ( method == "GET" && Contains( path, "/redact_status/" ) )
        {
            ++statusCalls;
            RespondJson( response, 200, 1 == statusCalls ? "{\"status\":\"active\"}" : "{\"status\":\"complete\",\"failed_redactions\":{\"$x\":\"refused\"}}" );
            return;
        }
        if ( method == "DELETE" && Contains( path, "/_synapse/admin/v2/rooms/" ) )
        {
            if ( Contains( path, "dm1" ) && GUCEF_NULL != askingBackend )
                reportBeforePurge = !askingBackend->GetTextsNow().empty();
            purged.push_back( path );
            RespondJson( response, 200, Contains( path, "dm1" ) ? "{\"delete_id\":\"d1\"}" : "{\"delete_id\":\"d2\"}" );
            return;
        }
        if ( method == "GET" && Contains( path, "/delete_status/" ) )
        {
            if ( holdPurge )
                RespondJson( response, 200, "{\"status\":\"active\"}" );
            else
            if ( purgeFails && Contains( path, "d2" ) )
                RespondJson( response, 200, "{\"status\":\"failed\",\"error\":\"boom\"}" );
            else
                RespondJson( response, 200, "{\"status\":\"complete\"}" );
            return;
        }
        RespondJson( response, 404, "{\"errcode\":\"M_UNRECOGNIZED\"}" );
    }

    CORE::CString Log( void ) { MT::CScopeMutex l( lock ); return log; }
    std::vector< CORE::CString > Purged( void ) { MT::CScopeMutex l( lock ); return purged; }

    MT::CMutex lock;
    CORE::CString log;
    std::vector< CORE::CString > purged;
    UInt32 ownMediaCalls;
    UInt32 statusCalls;
    bool reportBeforePurge;
    bool purgeFails;
    bool holdPurge;             /**< true: a purge stays "active" */
    CFakeBackend* askingBackend;
};

/*-------------------------------------------------------------------------*/

/** Whether text holds part, as sent or percent-decoded by the HTTP server */
bool
HasEither( const CORE::CString& text, const char* encoded, const char* decoded )
{
    return Contains( text, encoded ) || Contains( text, decoded );
}

/*-------------------------------------------------------------------------*/

SMatrixPostedEvent
Posted( const char* account, const char* bot, const char* room, const char* eventId, const char* media )
{
    SMatrixPostedEvent entry;
    entry.account = account;
    entry.bot = bot;
    entry.roomId = room;
    entry.eventId = eventId;
    entry.mediaUri = media;
    entry.atUnixSecs = 1000;
    return entry;
}

/*-------------------------------------------------------------------------*/

TSpeakerGatePtr
GateWithVoiceprintOf( const char* account, SPEECH::TVoiceprintStorePtr& store )
{
    store = SPEECH::TVoiceprintStorePtr( GUCEF_NEW SPEECH::CMemoryVoiceprintStore() );
    SPEECH::CVoiceprint voiceprint;
    voiceprint.speakerId = account;
    voiceprint.modelId = "test-model";
    voiceprint.mean.push_back( 1.0f );
    voiceprint.enrolmentCount = 6;
    voiceprint.totalSpeechMs = 6000;
    voiceprint.consistency = 0.9f;
    voiceprint.createdAtUnixSecs = 1000;
    store->Store( voiceprint );
    TEnrolmentWindowsPtr windows( GUCEF_NEW CMemoryEnrolmentWindows() );
    return TSpeakerGatePtr( GUCEF_NEW CSpeakerGate( SPEECH::CISpeakerEmbedderBackendPtr(), SPEECH::CSpeakerVerifierSettings(), store, windows, 6 ) );
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      TESTS                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

void
PerformChatHubWipeTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( "ChatHubWipe" );

    GUCEF_TESTFW_TESTCASE( "Test: the report of a wipe counts what was removed, in singular and plural, leaves out zero, and says what failed" )
        try
        {
            SWipeReport empty;
            ASSERT_TRUE( FormatWipeReport( empty ) == "Nothing to wipe." );
            ASSERT_TRUE( empty.IsEmpty() );

            SWipeReport report;
            report.chatEntries = 124;
            report.images = 17;
            report.rooms = 3;
            report.savedConversations = 2;
            report.tasks = 1;
            report.voiceprintEnrolled = true;
            ASSERT_TRUE( FormatWipeReport( report ) == "Wiped: 124 chat entries, 17 images, 3 rooms, 2 saved conversations, 1 task. "
                                                       "Not removed: your voiceprint (send !wipe voiceprint to remove it)." );

            SWipeReport one;
            one.chatEntries = 1;
            one.images = 1;
            one.rooms = 1;
            one.savedConversations = 1;
            one.tasks = 2;
            one.ownMessageRooms = 1;
            ASSERT_TRUE( FormatWipeReport( one ) == "Wiped: 1 chat entry, your messages in 1 room, 1 image, 1 room, 1 saved conversation, 2 tasks." );

            SWipeReport failed;
            failed.images = 5;
            failed.failures.push_back( SWipeFailure( 12, "image", "images", "could not be deleted", "server refused" ) );
            failed.failures.push_back( SWipeFailure( 1, "image", "images", "could not be deleted", "" ) );
            failed.failures.push_back( SWipeFailure( 0, "private chat", "private chats", "could not be removed", "the server did not answer" ) );
            failed.notes.push_back( "The IRC server's own logs are outside the hub." );
            failed.removingThisChat = true;
            ASSERT_TRUE( FormatWipeReport( failed ) == "Wiped: 5 images. 12 images could not be deleted: server refused. 1 image could not be deleted. "
                                                       "The private chats could not be removed: the server did not answer. The IRC server's own logs are outside the hub. "
                                                       "This private chat will be removed now." );

            SWipeReport nothingDone;
            nothingDone.failures.push_back( SWipeFailure( 2, "picture", "pictures", "could not be deleted", "server refused" ) );
            ASSERT_TRUE( FormatWipeReport( nothingDone ) == "Nothing was wiped. 2 pictures could not be deleted: server refused." );

            SWipeReport voice;
            voice.voiceprintRemoved = true;
            voice.voiceprintEnrolled = true;
            ASSERT_TRUE( FormatWipeReport( voice ) == "Wiped: your voiceprint." );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Test: the commands are recognised, the turns of one person leave a room memory with the answers to them, and Matrix ids are checked" )
        try
        {
            ASSERT_TRUE( CWipeService::CommandOf( Said( "alice", CHATSCOPE_PRIVATE, "  !WIPE " ) ) == "!wipe" );
            ASSERT_TRUE( CWipeService::CommandOf( Said( "alice", CHATSCOPE_PRIVATE, "!forgetme" ) ) == "!forgetme" );
            ASSERT_TRUE( CWipeService::CommandOf( Said( "alice", CHATSCOPE_PRIVATE, "!wipe   voiceprint  confirm 123" ) ) == "!wipe voiceprint confirm 123" );
            ASSERT_TRUE( CWipeService::CommandOf( Said( "alice", CHATSCOPE_PRIVATE, "!wiped" ) ).IsNULLOrEmpty() );
            ASSERT_TRUE( CWipeService::CommandOf( Said( "alice", CHATSCOPE_PRIVATE, "please !wipe" ) ).IsNULLOrEmpty() );

            AGENTIC::TChatMessageVector history;
            history.push_back( Turn( "user", "alice: hi" ) );
            history.push_back( Turn( "assistant", "hello alice" ) );
            history.push_back( Turn( "user", "bob: yo" ) );
            history.push_back( Turn( "assistant", "hello bob" ) );
            history.push_back( Turn( "user", "carol: one\nalice: two" ) );
            history.push_back( Turn( "assistant", "to both" ) );
            history.push_back( Turn( "user", "bob: again" ) );
            history.push_back( Turn( "user", "malice: not alice" ) );
            ASSERT_TRUE( 4 == CWipeService::RemoveTurnsOf( history, "alice: " ) );
            ASSERT_TRUE( 3 == history.size() );
            if ( 3 == history.size() )
            {
                ASSERT_TRUE( history[ 0 ].content == "bob: yo" && history[ 1 ].content == "hello bob" );
                ASSERT_TRUE( history[ 2 ].role == "user" && history[ 2 ].content == "bob: again\nmalice: not alice" );
            }
            ASSERT_TRUE( 0 == CWipeService::RemoveTurnsOf( history, "alice: " ) && 3 == history.size() );
            ASSERT_TRUE( 0 == CWipeService::RemoveTurnsOf( history, "" ) );

            ASSERT_TRUE( CMatrixWiper::IsLocalPart( "alice" ) && CMatrixWiper::IsLocalPart( "a.b_c=d-e/f+g" ) );
            ASSERT_FALSE( CMatrixWiper::IsLocalPart( "@alice:other.example" ) );
            ASSERT_FALSE( CMatrixWiper::IsLocalPart( "Alice" ) );
            ASSERT_FALSE( CMatrixWiper::IsLocalPart( "al ice" ) );
            ASSERT_FALSE( CMatrixWiper::IsLocalPart( "" ) );
            ASSERT_TRUE( CMatrixWiper::LocalMediaIdOf( "mxc://test.local/abc", "test.local" ) == "abc" );
            ASSERT_TRUE( CMatrixWiper::LocalMediaIdOf( "mxc://other.example/abc", "test.local" ).IsNULLOrEmpty() );
            ASSERT_TRUE( CMatrixWiper::LocalMediaIdOf( "mxc://test.local/a/b", "test.local" ).IsNULLOrEmpty() );
            ASSERT_TRUE( CMatrixWiper::LocalMediaIdOf( "https://test.local/abc", "test.local" ).IsNULLOrEmpty() );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Test: the index of posted messages keeps ids per account in an owner-only file, caps them, and forgets what is done" )
        try
        {
            const CORE::CString dir = CORE::RelativePath( "$CURWORKDIR$/gucefChatHub_TestApp_wipeindex" );
            CORE::DeleteDir( dir, true );
            const CORE::CString path = CORE::CombinePath( dir, "wipe-events.txt" );
            {
                CMatrixEventIndex index( path );
                ASSERT_TRUE( index.Load() );
                index.Record( Posted( "alice", "bot", "!fam:test.local", "$1", "" ) );
                index.Record( Posted( "alice", "imagegenerator", "!dm2:test.local", "$2", "mxc://test.local/pic" ) );
                index.Record( Posted( "bob", "bot", "!fam:test.local", "$3", "" ) );
                index.Record( Posted( "alice", "bot", "!fam:test.local", "$bad\tid", "" ) );
                index.Record( Posted( "", "bot", "!fam:test.local", "$4", "" ) );
                ASSERT_TRUE( 3 == index.GetCount() );
                ASSERT_TRUE( index.Flush() );
            }
#if GUCEF_PLATFORM == GUCEF_PLATFORM_LINUX
            struct stat info;
            ASSERT_TRUE( 0 == stat( path.C_String(), &info ) && 0 == ( info.st_mode & 077 ) );
#endif
            CMatrixEventIndex again( path );
            ASSERT_TRUE( again.Load() );
            TMatrixPostedEventVector alice = again.EntriesOf( "alice" );
            ASSERT_TRUE( 2 == alice.size() );
            if ( 2 == alice.size() )
                ASSERT_TRUE( alice[ 1 ].mediaUri == "mxc://test.local/pic" && alice[ 1 ].bot == "imagegenerator" && 1000 == alice[ 1 ].atUnixSecs );
            TMatrixPostedEventVector first;
            first.push_back( alice[ 0 ] );
            ASSERT_TRUE( 1 == again.Remove( first ) );
            std::set< CORE::CString > rooms;
            rooms.insert( "!dm2:test.local" );
            ASSERT_TRUE( 1 == again.RemoveRooms( "alice", rooms ) );
            ASSERT_TRUE( 1 == again.GetCount() && 1 == again.EntriesOf( "bob" ).size() );

            // an account keeps its newest MaxPerAccount
            CMatrixEventIndex memory( CORE::CString::Empty );
            for ( UInt32 i=0; i<CMatrixEventIndex::MaxPerAccount + 5; ++i )
                memory.Record( Posted( "carol", "bot", "!fam:test.local", ( "$e" + CORE::UInt32ToString( i ) ).C_String(), "" ) );
            ASSERT_TRUE( CMatrixEventIndex::MaxPerAccount == memory.GetCount() );
            ASSERT_TRUE( memory.EntriesOf( "carol" )[ 0 ].eventId == "$e5" );
            CORE::DeleteDir( dir, true );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Test: !wipe acts at once only in a private chat, only for the sender, never for a bot or the admin account, and without a server part says what stays" )
        try
        {
            CFakeBackend backend;
            SWipeSettings settings;
            CWipeService wipe( settings, AGENTIC::CIAgentSessionStorePtr(), TSpeakerGatePtr(), GUCEF_NULL, ThreadPoolName );
            wipe.AddParticipant( GUCEF_NULL, "bot", &backend );

            // in a room: refused, and nothing else happens
            ASSERT_TRUE( wipe.HandleMessage( Said( "alice", CHATSCOPE_SHARED_ROOM, "!wipe" ), backend ) );
            ASSERT_TRUE( Contains( LastReply( &backend ), "private chat" ) && !Contains( LastReply( &backend ), "Wiped" ) );

            // not vouched for
            SChatMessage unverified = Said( "alice", CHATSCOPE_PRIVATE, "!wipe" );
            unverified.accountVerified = false;
            ASSERT_TRUE( wipe.HandleMessage( unverified, backend ) );
            ASSERT_TRUE( Contains( LastReply( &backend ), "does not vouch" ) );

            // a bot or the admin account
            ASSERT_TRUE( wipe.HandleMessage( Said( "bot", CHATSCOPE_PRIVATE, "!wipe" ), backend ) );
            ASSERT_TRUE( LastReply( &backend ) == "The accounts of the bots are not wiped." );
            ASSERT_TRUE( wipe.HandleMessage( Said( "hub-admin", CHATSCOPE_PRIVATE, "!forgetme" ), backend ) );
            ASSERT_TRUE( LastReply( &backend ) == "The administration account is not wiped." );

            // other messages are not for the service
            ASSERT_FALSE( wipe.HandleMessage( Said( "alice", CHATSCOPE_PRIVATE, "hello" ), backend ) );

            // at once, without a code; no server part
            ASSERT_TRUE( wipe.HandleMessage( Said( "alice", CHATSCOPE_PRIVATE, "!wipe" ), backend ) );
            ASSERT_TRUE( LastReply( &backend ) == "Nothing to wipe. What the chat server itself keeps is outside the hub." );
            ASSERT_FALSE( wipe.IsRunning( "alice" ) );

            backend.systemName = "IRC";
            ASSERT_TRUE( wipe.HandleMessage( Said( "alice", CHATSCOPE_PRIVATE, "!wipe" ), backend ) );
            ASSERT_TRUE( Contains( LastReply( &backend ), "The IRC server's own logs are outside the hub." ) );

            backend.systemName = "Matrix";
            backend.serverWipe = true;
            ASSERT_TRUE( wipe.HandleMessage( Said( "alice", CHATSCOPE_PRIVATE, "!wipe" ), backend ) );
            ASSERT_TRUE( Contains( LastReply( &backend ), "is not enabled here" ) );
            ASSERT_TRUE( backend.GetTextsNow().empty() && backend.GetRedactions().empty() );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Test: room turns carry the account when its name is not its id, and a wipe removes the room turns of the sender's own account in the sender's own backend only" )
        try
        {
            // the prefix of a room turn
            ASSERT_TRUE( CWipeService::RoomTurnPrefix( "", "alice", "alice", true ) == "alice: " );
            ASSERT_TRUE( CWipeService::RoomTurnPrefix( "", "Alice", "alice", true ) == "Alice: " );
            ASSERT_TRUE( CWipeService::RoomTurnPrefix( "irc", "alice", "irc/alice", true ) == "alice: " );
            ASSERT_TRUE( CWipeService::RoomTurnPrefix( "", "alice", "@alice:evil.org", true ) == "alice [@alice:evil.org]: " );
            ASSERT_TRUE( CWipeService::RoomTurnPrefix( "irc", "alice", "irc/bob", true ) == "alice [irc/bob]: " );
            ASSERT_TRUE( CWipeService::RoomTurnPrefix( "", "alice", "alice", false ) == "alice [unverified]: " );
            ASSERT_TRUE( CWipeService::RoomTurnPrefix( "", "", "alice", true ).IsNULLOrEmpty() );

            CORE::ThreadPoolPtr pool = CORE::CCoreGlobal::Instance()->GetTaskManager().GetOrCreateThreadPool( ThreadPoolName, true );
            ASSERT_TRUE( !pool.IsNULL() );
            pool->SetDesiredMinNrOfWorkerThreads( 4 );
            pool->SetDesiredMaxTotalNrOfThreads( 4 );

            const CORE::CString sessionsDir = CORE::RelativePath( "$CURWORKDIR$/gucefChatHub_TestApp_wipescopes" );
            CORE::DeleteDir( sessionsDir, true );
            AGENTIC::CIAgentSessionStorePtr sessions( GUCEF_NEW AGENTIC::CFileAgentSessionStore( sessionsDir ) );
            AGENTIC::TChatMessageVector room;
            room.push_back( Turn( "user", "alice: local secret" ) );
            room.push_back( Turn( "assistant", "about the local secret" ) );
            room.push_back( Turn( "user", "alice [@alice:evil.org]: remote words" ) );
            room.push_back( Turn( "assistant", "about the remote words" ) );
            ASSERT_TRUE( sessions->Save( "bot\n!room", room ) );
            AGENTIC::TChatMessageVector ircRoom;
            ircRoom.push_back( Turn( "user", "alice: irc secret" ) );
            ircRoom.push_back( Turn( "assistant", "about the irc secret" ) );
            ircRoom.push_back( Turn( "user", "bob: irc question" ) );
            ircRoom.push_back( Turn( "assistant", "about the irc question" ) );
            ASSERT_TRUE( sessions->Save( "ircbot\nirc/#family", ircRoom ) );

            CFakeBackend backend;
            CFakeBackend ircBackend;
            SWipeSettings settings;
            CWipeService wipe( settings, sessions, TSpeakerGatePtr(), GUCEF_NULL, ThreadPoolName );
            wipe.AddParticipant( GUCEF_NULL, "bot", &backend );
            wipe.AddParticipant( GUCEF_NULL, "ircbot", &ircBackend, "irc" );

            // the account of another server with the name of a local account: only its own turns go. The store is
            // scanned on the pool and the report comes on the pulse
            SChatMessage remote = Said( "alice", CHATSCOPE_PRIVATE, "!wipe" );
            remote.accountId = "@alice:evil.org";
            remote.conversationKey = "private:@alice:evil.org";
            ASSERT_TRUE( wipe.HandleMessage( remote, backend ) );
            ASSERT_TRUE( 0 == backend.GetReplyCount() );
            for ( UInt32 waited=0; waited<15000 && ( wipe.IsRunning( "@alice:evil.org" ) || 0 == backend.GetReplyCount() ); waited+=20 )
            {
                wipe.PulseVolatile();
                MT::ThreadDelay( 20 );
            }
            ASSERT_FALSE( wipe.IsRunning( "@alice:evil.org" ) );
            ASSERT_TRUE( 1 == backend.GetReplyCount() && Contains( LastReply( &backend ), "Wiped: 2 chat entries" ) );
            AGENTIC::TChatMessageVector loaded;
            ASSERT_TRUE( sessions->Load( "bot\n!room", loaded ) && 2 == loaded.size() );
            if ( 2 == loaded.size() )
                ASSERT_TRUE( loaded[ 0 ].content == "alice: local secret" );
            ASSERT_TRUE( sessions->Load( "ircbot\nirc/#family", loaded ) && 4 == loaded.size() );

            SChatMessage ircAlice = Said( "irc/alice", CHATSCOPE_PRIVATE, "!wipe" );
            ircAlice.senderName = "alice";
            // alice of IRC: the IRC room only, not the room of the other backend where an "alice" also spoke
            ASSERT_TRUE( wipe.HandleMessage( ircAlice, ircBackend ) );
            for ( UInt32 waited=0; waited<15000 && ( wipe.IsRunning( "irc/alice" ) || 0 == ircBackend.GetReplyCount() ); waited+=20 )
            {
                wipe.PulseVolatile();
                MT::ThreadDelay( 20 );
            }
            ASSERT_TRUE( 1 == ircBackend.GetReplyCount() && Contains( LastReply( &ircBackend ), "Wiped: 2 chat entries" ) );
            ASSERT_TRUE( sessions->Load( "ircbot\nirc/#family", loaded ) && 2 == loaded.size() );
            if ( 2 == loaded.size() )
                ASSERT_TRUE( loaded[ 0 ].content == "bob: irc question" );
            ASSERT_TRUE( sessions->Load( "bot\n!room", loaded ) && 2 == loaded.size() );

            // a wipe right after the last one waits for the cooldown
            ASSERT_TRUE( wipe.HandleMessage( ircAlice, ircBackend ) );
            ASSERT_TRUE( 2 == ircBackend.GetReplyCount() && Contains( LastReply( &ircBackend ), "a moment ago" ) );
            ASSERT_FALSE( wipe.IsRunning( "irc/alice" ) );
            ASSERT_TRUE( wipe.Stop( 5000 ) );
            CORE::DeleteDir( sessionsDir, true );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_LONG_TESTCASE( "Test: !wipe leaves the voiceprint; !wipe voiceprint asks for a code and removes it only with the right code in time" )
        try
        {
            CFakeBackend backend;
            SWipeSettings settings;
            settings.confirmSeconds = 1;
            SPEECH::TVoiceprintStorePtr store;
            TSpeakerGatePtr gate = GateWithVoiceprintOf( "alice", store );
            CWipeService wipe( settings, AGENTIC::CIAgentSessionStorePtr(), gate, GUCEF_NULL, ThreadPoolName );
            wipe.AddParticipant( GUCEF_NULL, "bot", &backend );
            SPEECH::CVoiceprint voiceprint;

            ASSERT_TRUE( wipe.HandleMessage( Said( "alice", CHATSCOPE_PRIVATE, "!wipe" ), backend ) );
            ASSERT_TRUE( Contains( LastReply( &backend ), "Not removed: your voiceprint (send !wipe voiceprint to remove it)." ) );
            ASSERT_TRUE( store->Load( "alice", voiceprint ) );

            // in a room: refused
            ASSERT_TRUE( wipe.HandleMessage( Said( "alice", CHATSCOPE_OWN_ROOM, "!wipe voiceprint" ), backend ) );
            ASSERT_TRUE( Contains( LastReply( &backend ), "private chat" ) );

            // a wrong code removes nothing and ends the request
            ASSERT_TRUE( wipe.HandleMessage( Said( "alice", CHATSCOPE_PRIVATE, "!wipe voiceprint" ), backend ) );
            CORE::CString code = CodeOf( LastReply( &backend ) );
            ASSERT_TRUE( 6 == code.Length() );
            const CORE::CString wrong = code == "000000" ? "111111" : "000000";
            ASSERT_TRUE( wipe.HandleMessage( Said( "alice", CHATSCOPE_PRIVATE, ( "!wipe voiceprint confirm " + wrong ).C_String() ), backend ) );
            ASSERT_TRUE( Contains( LastReply( &backend ), "not the code" ) && store->Load( "alice", voiceprint ) );
            ASSERT_TRUE( wipe.HandleMessage( Said( "alice", CHATSCOPE_PRIVATE, ( "!wipe voiceprint confirm " + code ).C_String() ), backend ) );
            ASSERT_TRUE( Contains( LastReply( &backend ), "no request" ) && store->Load( "alice", voiceprint ) );

            // anything else cancels
            ASSERT_TRUE( wipe.HandleMessage( Said( "alice", CHATSCOPE_PRIVATE, "!wipe voiceprint" ), backend ) );
            code = CodeOf( LastReply( &backend ) );
            ASSERT_FALSE( wipe.HandleMessage( Said( "alice", CHATSCOPE_PRIVATE, "what is the weather" ), backend ) );
            ASSERT_TRUE( wipe.HandleMessage( Said( "alice", CHATSCOPE_PRIVATE, ( "!wipe voiceprint confirm " + code ).C_String() ), backend ) );
            ASSERT_TRUE( Contains( LastReply( &backend ), "no request" ) && store->Load( "alice", voiceprint ) );

            // too late
            ASSERT_TRUE( wipe.HandleMessage( Said( "alice", CHATSCOPE_PRIVATE, "!wipe voiceprint" ), backend ) );
            code = CodeOf( LastReply( &backend ) );
            MT::ThreadDelay( 2100 );
            ASSERT_TRUE( wipe.HandleMessage( Said( "alice", CHATSCOPE_PRIVATE, ( "!wipe voiceprint confirm " + code ).C_String() ), backend ) );
            ASSERT_TRUE( Contains( LastReply( &backend ), "expired" ) && store->Load( "alice", voiceprint ) );

            // bob cannot use the code of alice
            ASSERT_TRUE( wipe.HandleMessage( Said( "alice", CHATSCOPE_PRIVATE, "!wipe voiceprint" ), backend ) );
            code = CodeOf( LastReply( &backend ) );
            ASSERT_TRUE( wipe.HandleMessage( Said( "bob", CHATSCOPE_PRIVATE, ( "!wipe voiceprint confirm " + code ).C_String() ), backend ) );
            ASSERT_TRUE( Contains( LastReply( &backend ), "no request" ) && store->Load( "alice", voiceprint ) );

            // the right code in time
            ASSERT_TRUE( wipe.HandleMessage( Said( "alice", CHATSCOPE_PRIVATE, ( "!wipe voiceprint confirm " + code ).C_String() ), backend ) );
            ASSERT_TRUE( LastReply( &backend ) == "Wiped: your voiceprint." );
            ASSERT_FALSE( store->Load( "alice", voiceprint ) );

            ASSERT_TRUE( wipe.HandleMessage( Said( "alice", CHATSCOPE_PRIVATE, "!wipe voiceprint" ), backend ) );
            ASSERT_TRUE( LastReply( &backend ) == "You have no voiceprint enrolled." );
            ASSERT_TRUE( wipe.HandleMessage( Said( "alice", CHATSCOPE_PRIVATE, "!wipe" ), backend ) );
            ASSERT_FALSE( Contains( LastReply( &backend ), "voiceprint" ) );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Test: !wipe makes the bots forget the conversations, room turns, saved sessions and remembered prompts of the sender only" )
        try
        {
            GUCEF_TESTFW_SKIP_IF( !EnsureJsonCodec(), "the JSON codec plugin is not next to the test application" );
            CORE::CCoreGlobal::Instance();
            WEB::CWebGlobal::Instance();
            CORE::ThreadPoolPtr pool = CORE::CCoreGlobal::Instance()->GetTaskManager().GetOrCreateThreadPool( ThreadPoolName, true );
            ASSERT_TRUE( !pool.IsNULL() );
            pool->SetDesiredMinNrOfWorkerThreads( 4 );
            pool->SetDesiredMaxTotalNrOfThreads( 4 );

            CFakeModel model;
            CFakeHttpServer http( &model );
            ASSERT_TRUE( http.Start() );

            const CORE::CString sessionsDir = CORE::RelativePath( "$CURWORKDIR$/gucefChatHub_TestApp_wipesessions" );
            CORE::DeleteDir( sessionsDir, true );
            AGENTIC::CIAgentSessionStorePtr sessions( GUCEF_NEW AGENTIC::CFileAgentSessionStore( sessionsDir ) );
            AGENTIC::TChatMessageVector saved;
            saved.push_back( Turn( "user", "the old secret of alice" ) );
            saved.push_back( Turn( "assistant", "noted" ) );
            ASSERT_TRUE( sessions->Save( "bot\nprivate:alice", saved ) );
            saved[ 0 ].content = "the old question of bob";
            ASSERT_TRUE( sessions->Save( "bot\nprivate:bob", saved ) );
            AGENTIC::TChatMessageVector room;
            room.push_back( Turn( "user", "alice: my room secret" ) );
            room.push_back( Turn( "assistant", "about the secret" ) );
            room.push_back( Turn( "user", "bob: my room question" ) );
            room.push_back( Turn( "assistant", "about the question" ) );
            ASSERT_TRUE( sessions->Save( "bot\n!room", room ) );
            ASSERT_TRUE( sessions->Save( "other\n!room", room ) );

            SBotSettings settings;
            settings.nick = "bot";
            settings.password = "pw";
            settings.displayName = "Bot";
            settings.llm.vendor = "llamacpp";
            settings.llm.timeoutInMs = 10000;
            settings.llm.baseUrl = http.GetUrl() + "/v1";
            settings.sessions = sessions;
            CFakeBackend* backend = GUCEF_NEW CFakeBackend();
            CLlmBot bot( settings, backend, SSpeechSettings(), ThreadPoolName );

            SBotSettings imageSettings;
            imageSettings.kind = BOTKIND_IMAGE;
            imageSettings.nick = "imagegenerator";
            imageSettings.displayName = "ImageGenerator";
            SBotToolSource source;
            source.name = "images";
            source.provider = AGENTIC::CIAgentToolProviderPtr( GUCEF_NEW CFakePictureTool() );
            source.users.push_back( "alice" );
            source.users.push_back( "bob" );
            source.inRooms = true;
            imageSettings.toolSources.push_back( source );
            CFakeBackend* imageBackend = GUCEF_NEW CFakeBackend();
            CImageBot imageBot( imageSettings, imageBackend, ThreadPoolName );

            SWipeSettings wipeSettings;
            CWipeService wipe( wipeSettings, sessions, TSpeakerGatePtr(), GUCEF_NULL, ThreadPoolName );
            wipe.AddParticipant( &bot, "bot", backend );
            wipe.AddParticipant( &imageBot, "imagegenerator", imageBackend );
            bot.SetWipeService( &wipe );
            imageBot.SetWipeService( &wipe );
            ASSERT_TRUE( bot.Start() );
            ASSERT_TRUE( imageBot.Start() );

            // alice in private (with what was saved), bob in the room (with what was saved), pictures of both
            backend->sink->OnChatMessage( Said( "alice", CHATSCOPE_PRIVATE, "remember the word pumpkin" ) );
            ASSERT_TRUE( WaitForReplyCount( backend, 1, 15000 ) );
            ASSERT_TRUE( Contains( model.LastBody(), "the old secret of alice" ) );
            backend->sink->OnChatMessage( Said( "bob", CHATSCOPE_OWN_ROOM, "what is new" ) );
            ASSERT_TRUE( WaitForReplyCount( backend, 2, 15000 ) );
            ASSERT_TRUE( Contains( model.LastBody(), "alice: my room secret" ) );
            // the answer in the room says for whom it is: the backend notes it for that account
            ASSERT_TRUE( backend->GetReplies().back().account == "bob" );
            imageBackend->sink->OnChatMessage( Said( "alice", CHATSCOPE_PRIVATE, "a red fox" ) );
            imageBackend->sink->OnChatMessage( Said( "bob", CHATSCOPE_PRIVATE, "a blue bird" ) );
            ASSERT_TRUE( WaitForReplyCount( imageBackend, 2, 15000 ) );
            std::vector< CFakeBackend::SImage > images = imageBackend->GetImages();
            std::set< CORE::CString > imageAccounts;
            for ( size_t i=0; i<images.size(); ++i )
                imageAccounts.insert( images[ i ].account );
            ASSERT_TRUE( 2 == images.size() && 2 == imageAccounts.size() && imageAccounts.count( "alice" ) && imageAccounts.count( "bob" ) );
            ASSERT_TRUE( imageBot.RemembersPrompt( "private:alice" ) && imageBot.RemembersPrompt( "private:bob" ) );

            // the help mentions it
            backend->sink->OnChatMessage( Said( "alice", CHATSCOPE_PRIVATE, "!help" ) );
            ASSERT_TRUE( WaitForReplyCount( backend, 3, 5000 ) && Contains( LastReply( backend ), "!wipe" ) );
            imageBackend->sink->OnChatMessage( Said( "alice", CHATSCOPE_PRIVATE, "!help" ) );
            ASSERT_TRUE( WaitForReplyCount( imageBackend, 3, 5000 ) && Contains( LastReply( imageBackend ), "!wipe" ) );

            // the image bot passes it on in a room when it is addressed: refused there
            imageBackend->sink->OnChatMessage( Said( "alice", CHATSCOPE_SHARED_ROOM, "imagegenerator: !wipe" ) );
            ASSERT_TRUE( WaitForReplyCount( imageBackend, 4, 5000 ) && Contains( LastReply( imageBackend ), "private chat" ) );
            ASSERT_TRUE( imageBot.RemembersPrompt( "private:alice" ) );

            // the wipe: 4 turns of the private chat (2 saved, 2 new), 2 of the room of bot, 2 of the room file of "other",
            // 1 remembered prompt; 1 saved conversation
            const UInt32 before = backend->GetReplyCount();
            backend->sink->OnChatMessage( Said( "alice", CHATSCOPE_PRIVATE, "!wipe" ) );
            ASSERT_TRUE( WaitForReplyCount( backend, before + 1, 5000 ) );
            ASSERT_TRUE( LastReply( backend ) == "Wiped: 9 chat entries, 1 saved conversation. What the chat server itself keeps is outside the hub." );

            AGENTIC::TChatMessageVector loaded;
            ASSERT_TRUE( sessions->Load( "bot\nprivate:alice", loaded ) && loaded.empty() );
            ASSERT_TRUE( sessions->Load( "bot\nprivate:bob", loaded ) && 2 == loaded.size() );
            ASSERT_TRUE( sessions->Load( "bot\n!room", loaded ) );
            bool aliceInRoom = false;
            for ( size_t i=0; i<loaded.size(); ++i )
                aliceInRoom = aliceInRoom || Contains( loaded[ i ].content, "alice" ) || Contains( loaded[ i ].content, "secret" );
            ASSERT_FALSE( aliceInRoom );
            ASSERT_TRUE( !loaded.empty() && Contains( loaded[ 0 ].content, "bob: my room question" ) );
            ASSERT_TRUE( sessions->Load( "other\n!room", loaded ) && 2 == loaded.size() );
            ASSERT_FALSE( imageBot.RemembersPrompt( "private:alice" ) );
            ASSERT_TRUE( imageBot.RemembersPrompt( "private:bob" ) );

            // what alice asks next is a new conversation; bob's room goes on without her turns
            backend->sink->OnChatMessage( Said( "alice", CHATSCOPE_PRIVATE, "what was the word" ) );
            ASSERT_TRUE( WaitForReplyCount( backend, before + 2, 15000 ) );
            ASSERT_FALSE( Contains( model.LastBody(), "pumpkin" ) || Contains( model.LastBody(), "old secret" ) );
            backend->sink->OnChatMessage( Said( "bob", CHATSCOPE_OWN_ROOM, "and now" ) );
            ASSERT_TRUE( WaitForReplyCount( backend, before + 3, 15000 ) );
            ASSERT_TRUE( Contains( model.LastBody(), "bob: my room question" ) && !Contains( model.LastBody(), "my room secret" ) );

            // a follow-up picture of alice has nothing to follow
            const UInt32 imageReplies = imageBackend->GetReplyCount();
            imageBackend->sink->OnChatMessage( Said( "alice", CHATSCOPE_PRIVATE, "again" ) );
            ASSERT_TRUE( WaitForReplyCount( imageBackend, imageReplies + 1, 5000 ) && Contains( LastReply( imageBackend ), "no earlier picture" ) );

            ASSERT_TRUE( bot.Stop( 15000 ) );
            ASSERT_TRUE( imageBot.Stop( 15000 ) );
            http.Stop();
            CORE::DeleteDir( sessionsDir, true );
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

    GUCEF_TESTFW_TESTCASE( "Test: on Matrix !wipe redacts what the bots posted for the sender, deletes pictures and uploads, redacts the sender's messages, and purges the private chats with this one last" )
        try
        {
            GUCEF_TESTFW_SKIP_IF( !EnsureJsonCodec(), "the JSON codec plugin is not next to the test application" );
            CORE::CCoreGlobal::Instance();
            WEB::CWebGlobal::Instance();
            CORE::ThreadPoolPtr pool = CORE::CCoreGlobal::Instance()->GetTaskManager().GetOrCreateThreadPool( ThreadPoolName, true );
            ASSERT_TRUE( !pool.IsNULL() );
            pool->SetDesiredMinNrOfWorkerThreads( 4 );
            pool->SetDesiredMaxTotalNrOfThreads( 4 );

            CFakeSynapse synapse;
            CFakeHttpServer http( &synapse );
            ASSERT_TRUE( http.Start() );

            CFakeBackend botBackend;
            botBackend.systemName = "Matrix";
            botBackend.serverWipe = true;
            botBackend.privateChats.insert( "!dm1:test.local" );
            CFakeBackend imageBackend;
            imageBackend.systemName = "Matrix";
            imageBackend.serverWipe = true;
            imageBackend.privateChats.insert( "!dm2:test.local" );
            synapse.askingBackend = &botBackend;

            CMatrixEventIndex index( CORE::CString::Empty );
            index.Record( Posted( "alice", "bot", "!fam:test.local", "$b1", "" ) );
            index.Record( Posted( "alice", "bot", "!dm1:test.local", "$b2", "" ) );
            index.Record( Posted( "alice", "imagegenerator", "!dm2:test.local", "$i1", "mxc://test.local/pic1" ) );
            index.Record( Posted( "alice", "imagegenerator", "!fam:test.local", "$i2", "mxc://test.local/bad" ) );
            index.Record( Posted( "bob", "bot", "!fam:test.local", "$b3", "mxc://test.local/bobpic" ) );

            SMatrixWipeSettings matrixSettings;
            matrixSettings.homeserverUrl = http.GetUrl();
            matrixSettings.serverName = "test.local";
            matrixSettings.adminAccount = "hub-admin";
            matrixSettings.adminPassword = "apw";
            matrixSettings.requestTimeoutInMs = 5000;
            matrixSettings.statusPollInMs = 50;
            matrixSettings.statusTimeoutInMs = 5000;
            CMatrixWiper wiper( matrixSettings, &index );
            ASSERT_TRUE( wiper.IsEnabled() );

            SWipeSettings wipeSettings;
            CWipeService wipe( wipeSettings, AGENTIC::CIAgentSessionStorePtr(), TSpeakerGatePtr(), &wiper, ThreadPoolName );
            wipe.AddParticipant( GUCEF_NULL, "bot", &botBackend );
            wipe.AddParticipant( GUCEF_NULL, "imagegenerator", &imageBackend );

            ASSERT_TRUE( wipe.HandleMessage( Said( "alice", CHATSCOPE_PRIVATE, "!wipe", "!dm1:test.local" ), botBackend ) );
            ASSERT_TRUE( Contains( LastReply( &botBackend ), "Wiping your data" ) );
            ASSERT_TRUE( wipe.IsRunning( "alice" ) );
            // a repeat while it runs is ignored
            const UInt32 replies = botBackend.GetReplyCount();
            ASSERT_TRUE( wipe.HandleMessage( Said( "alice", CHATSCOPE_PRIVATE, "!wipe", "!dm1:test.local" ), botBackend ) );
            ASSERT_TRUE( replies == botBackend.GetReplyCount() );

            for ( UInt32 waited=0; waited<20000 && wipe.IsRunning( "alice" ); waited+=50 )
                MT::ThreadDelay( 50 );
            ASSERT_FALSE( wipe.IsRunning( "alice" ) );

            // the answers of the bots outside the purged chats are redacted by the bot that posted them
            std::vector< CORE::CString > redacted = botBackend.GetRedactions();
            ASSERT_TRUE( 1 == redacted.size() && redacted[ 0 ] == "!fam:test.local $b1" );
            redacted = imageBackend.GetRedactions();
            ASSERT_TRUE( 1 == redacted.size() && redacted[ 0 ] == "!fam:test.local $i2" );

            const CORE::CString log = synapse.Log();
            // percent-encoded ids
            ASSERT_TRUE( HasEither( log, "GET /_synapse/admin/v2/users/%40alice%3Atest.local", "GET /_synapse/admin/v2/users/@alice:test.local" ) );
            ASSERT_TRUE( Contains( log, "DELETE /_synapse/admin/v1/media/test.local/pic1" ) );
            ASSERT_TRUE( Contains( log, "DELETE /_synapse/admin/v1/media/test.local/bad" ) );
            ASSERT_FALSE( Contains( log, "bobpic" ) );
            ASSERT_TRUE( HasEither( log, "DELETE /_synapse/admin/v1/users/%40alice%3Atest.local/media", "DELETE /_synapse/admin/v1/users/@alice:test.local/media" ) );
            ASSERT_TRUE( HasEither( log, "POST /_synapse/admin/v1/user/%40alice%3Atest.local/redact", "POST /_synapse/admin/v1/user/@alice:test.local/redact" ) );
            ASSERT_TRUE( 2 == synapse.ownMediaCalls );
            ASSERT_FALSE( Contains( log, "bob%3A" ) || Contains( log, "@bob:test.local/" ) );

            // the private chat with the image bot, then this one after the report
            std::vector< CORE::CString > purged = synapse.Purged();
            ASSERT_TRUE( 2 == purged.size() );
            if ( 2 == purged.size() )
            {
                ASSERT_TRUE( HasEither( purged[ 0 ], "%21dm2%3Atest.local", "!dm2:test.local" ) );
                ASSERT_TRUE( HasEither( purged[ 1 ], "%21dm1%3Atest.local", "!dm1:test.local" ) );
            }
            ASSERT_FALSE( HasEither( log, "DELETE /_synapse/admin/v2/rooms/%21fam", "DELETE /_synapse/admin/v2/rooms/!fam" ) );
            ASSERT_TRUE( synapse.reportBeforePurge );

            // the report: what was removed, what was not
            std::vector< CORE::CString > texts = botBackend.GetTextsNow();
            ASSERT_TRUE( 1 == texts.size() );
            if ( 1 == texts.size() )
            {
                ASSERT_TRUE( Contains( texts[ 0 ], "!dm1:test.local Wiped: 2 chat entries, your messages in 3 rooms, 3 images, 1 room." ) );
                ASSERT_TRUE( Contains( texts[ 0 ], "1 picture could not be deleted: the server refused." ) );
                ASSERT_TRUE( Contains( texts[ 0 ], "1 message of yours could not be removed: server refused." ) );
                ASSERT_TRUE( Contains( texts[ 0 ], "This private chat will be removed now." ) );
                ASSERT_FALSE( Contains( texts[ 0 ], "http" ) || Contains( texts[ 0 ], "tok-admin" ) );
            }

            // the index keeps bob, and what is not done for alice
            ASSERT_TRUE( 1 == index.EntriesOf( "bob" ).size() );
            TMatrixPostedEventVector left = index.EntriesOf( "alice" );
            ASSERT_TRUE( 1 == left.size() && left[ 0 ].eventId == "$i2" );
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

    GUCEF_TESTFW_TESTCASE( "Test: on Matrix a wipe of a server administrator does not touch the server, and a failed purge is reported" )
        try
        {
            GUCEF_TESTFW_SKIP_IF( !EnsureJsonCodec(), "the JSON codec plugin is not next to the test application" );
            CORE::ThreadPoolPtr pool = CORE::CCoreGlobal::Instance()->GetTaskManager().GetOrCreateThreadPool( ThreadPoolName, true );
            pool->SetDesiredMinNrOfWorkerThreads( 4 );
            pool->SetDesiredMaxTotalNrOfThreads( 4 );

            CFakeSynapse synapse;
            synapse.purgeFails = true;
            CFakeHttpServer http( &synapse );
            ASSERT_TRUE( http.Start() );
            CFakeBackend botBackend;
            botBackend.systemName = "Matrix";
            botBackend.serverWipe = true;
            botBackend.privateChats.insert( "!dm1:test.local" );
            CFakeBackend imageBackend;
            imageBackend.serverWipe = true;
            imageBackend.privateChats.insert( "!dm2:test.local" );

            SMatrixWipeSettings matrixSettings;
            matrixSettings.homeserverUrl = http.GetUrl();
            matrixSettings.serverName = "test.local";
            matrixSettings.adminAccount = "hub-admin";
            matrixSettings.adminPassword = "apw";
            matrixSettings.statusPollInMs = 50;
            matrixSettings.statusTimeoutInMs = 5000;
            CMatrixWiper wiper( matrixSettings, GUCEF_NULL );
            CWipeService wipe( SWipeSettings(), AGENTIC::CIAgentSessionStorePtr(), TSpeakerGatePtr(), &wiper, ThreadPoolName );
            wipe.AddParticipant( GUCEF_NULL, "bot", &botBackend );
            wipe.AddParticipant( GUCEF_NULL, "imagegenerator", &imageBackend );

            ASSERT_TRUE( wipe.HandleMessage( Said( "root", CHATSCOPE_PRIVATE, "!wipe", "!dm9:test.local" ), botBackend ) );
            for ( UInt32 waited=0; waited<20000 && wipe.IsRunning( "root" ); waited+=50 )
                MT::ThreadDelay( 50 );
            std::vector< CORE::CString > texts = botBackend.GetTextsNow();
            ASSERT_TRUE( 1 == texts.size() && Contains( texts[ 0 ], "server administrators are not wiped" ) );
            ASSERT_FALSE( Contains( synapse.Log(), "DELETE" ) || Contains( synapse.Log(), "redact" ) );

            ASSERT_TRUE( wipe.HandleMessage( Said( "alice", CHATSCOPE_PRIVATE, "!wipe", "!dm1:test.local" ), botBackend ) );
            for ( UInt32 waited=0; waited<20000 && wipe.IsRunning( "alice" ); waited+=50 )
                MT::ThreadDelay( 50 );
            texts = botBackend.GetTextsNow();
            ASSERT_TRUE( 2 == texts.size() );
            if ( 2 == texts.size() )
                ASSERT_TRUE( Contains( texts[ 1 ], "1 private chat with a bot could not be removed: the server could not finish it." ) &&
                             Contains( texts[ 1 ], "This private chat will be removed now." ) );
            ASSERT_TRUE( wipe.Stop( 5000 ) );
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

    GUCEF_TESTFW_TESTCASE( "Test: the administration account of the server part of a backend is not wiped, and Stop with no time to wait does not wait for a running wipe" )
        try
        {
            GUCEF_TESTFW_SKIP_IF( !EnsureJsonCodec(), "the JSON codec plugin is not next to the test application" );
            CORE::ThreadPoolPtr pool = CORE::CCoreGlobal::Instance()->GetTaskManager().GetOrCreateThreadPool( ThreadPoolName, true );
            pool->SetDesiredMinNrOfWorkerThreads( 4 );
            pool->SetDesiredMaxTotalNrOfThreads( 4 );

            CFakeSynapse synapse;
            CFakeHttpServer http( &synapse );
            ASSERT_TRUE( http.Start() );
            CFakeBackend botBackend;
            botBackend.systemName = "Matrix";
            botBackend.serverWipe = true;
            botBackend.privateChats.insert( "!dm1:test.local" );
            CFakeBackend imageBackend;
            imageBackend.serverWipe = true;
            imageBackend.privateChats.insert( "!dm2:test.local" );

            SMatrixWipeSettings matrixSettings;
            matrixSettings.homeserverUrl = http.GetUrl();
            matrixSettings.serverName = "test.local";
            matrixSettings.adminAccount = "synapse-admin";
            matrixSettings.adminPassword = "apw";
            matrixSettings.statusPollInMs = 50;
            matrixSettings.statusTimeoutInMs = 3000;
            CMatrixWiper wiper( matrixSettings, GUCEF_NULL );
            CWipeService wipe( SWipeSettings(), AGENTIC::CIAgentSessionStorePtr(), TSpeakerGatePtr(), &wiper, ThreadPoolName );
            wipe.AddParticipant( GUCEF_NULL, "bot", &botBackend );
            wipe.AddParticipant( GUCEF_NULL, "imagegenerator", &imageBackend );

            ASSERT_TRUE( wipe.HandleMessage( Said( "synapse-admin", CHATSCOPE_PRIVATE, "!wipe", "!dm1:test.local" ), botBackend ) );
            ASSERT_TRUE( LastReply( &botBackend ) == "The administration account is not wiped." );
            ASSERT_FALSE( wipe.IsRunning( "synapse-admin" ) );
            ASSERT_FALSE( Contains( synapse.Log(), "synapse-admin" ) );

            // a wipe that waits for a purge of the server
            {
                MT::CScopeMutex l( synapse.lock );
                synapse.holdPurge = true;
            }
            ASSERT_TRUE( wipe.HandleMessage( Said( "alice", CHATSCOPE_PRIVATE, "!wipe", "!dm1:test.local" ), botBackend ) );
            ASSERT_TRUE( wipe.IsRunning( "alice" ) );
            for ( UInt32 waited=0; waited<15000 && !Contains( synapse.Log(), "delete_status" ); waited+=20 )
                MT::ThreadDelay( 20 );
            ASSERT_TRUE( Contains( synapse.Log(), "delete_status" ) );
            const UInt64 before = MT::PrecisionTickCount();
            ASSERT_FALSE( wipe.Stop( 0 ) );
            ASSERT_TRUE( ( MT::PrecisionTickCount() - before ) < 2 * MT::PrecisionTimerResolution() );
            {
                MT::CScopeMutex l( synapse.lock );
                synapse.holdPurge = false;
            }
            ASSERT_TRUE( wipe.Stop( 20000 ) );
            ASSERT_FALSE( wipe.IsRunning( "alice" ) );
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
