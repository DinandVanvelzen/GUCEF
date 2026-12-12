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

#ifndef GUCEF_TEST_FRAMEWORK_H
#include "gucef_test_framework.h"
#define GUCEF_TEST_FRAMEWORK_H
#endif /* GUCEF_TEST_FRAMEWORK_H ? */

#include "gucefChatHub_CImageBot.h"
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

const char* ThreadPoolName = "gucefChatHubImageTest";

/** The picture tool: records the arguments of each call, can be held until released, and can fail */
class CFakeImageTool : public AGENTIC::CIAgentToolProvider
{
    public:

    CFakeImageTool( void ) : hold( false ), fail( false ), lock(), arguments() {}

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
        {
            MT::CScopeMutex l( lock );
            arguments.push_back( call.name + " " + call.arguments );
        }
        while ( hold && ( GUCEF_NULL == cancel || !cancel->IsCancelRequested() ) )
            MT::ThreadDelay( 10 );
        if ( fail )
        {
            result = "The model server at http://10.0.0.1:1234 did not answer";
            return false;
        }
        AGENTIC::CAgentAttachment picture;
        picture.mimeType = "image/png";
        picture.data.CopyFrom( 8, "\x89PNG\r\n\x1A\n" );
        attachments.push_back( picture );
        result = "The picture is made";
        return true;
    }

    UInt32 Calls( void ) { MT::CScopeMutex l( lock ); return (UInt32) arguments.size(); }
    CORE::CString Arguments( UInt32 i ) { MT::CScopeMutex l( lock ); return i < arguments.size() ? arguments[ i ] : CORE::CString::Empty; }

    volatile bool hold;
    volatile bool fail;
    MT::CMutex lock;
    std::vector< CORE::CString > arguments;
};

/*-------------------------------------------------------------------------*/

/** The value of "seed" in the JSON arguments of a call */
CORE::CString
SeedOf( const CORE::CString& arguments )
{
    const std::string text = arguments.STL_String();
    const size_t at = text.find( "\"seed\":" );
    if ( std::string::npos == at )
        return CORE::CString::Empty;
    size_t end = at + 7;
    while ( end < text.size() && text[ end ] >= '0' && text[ end ] <= '9' )
        ++end;
    return CORE::CString( text.substr( at + 7, end - at - 7 ) );
}

/*-------------------------------------------------------------------------*/

SChatMessage
Message( const char* who, EChatScope scope, const char* text, bool addressed )
{
    SChatMessage m;
    m.text = text;
    m.senderName = who;
    m.accountId = who;
    m.accountVerified = true;
    m.scope = scope;
    m.addressed = CHATSCOPE_PRIVATE != scope && addressed;
    m.replyTarget = CHATSCOPE_PRIVATE == scope ? CORE::CString( "!dm" ) : CORE::CString( "!room" );
    m.conversationKey = CHATSCOPE_PRIVATE == scope ? "private:" + CORE::CString( who ) : CORE::CString( "!room" );
    m.roomName = CHATSCOPE_PRIVATE == scope ? CORE::CString::Empty : CORE::CString( "#family" );
    return m;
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

/** An image bot with the fake tool for alice, also in rooms */
SBotSettings
ImageBotSettings( CFakeImageTool* tool )
{
    SBotSettings settings;
    settings.kind = BOTKIND_IMAGE;
    settings.nick = "imagegenerator";
    settings.displayName = "ImageGenerator";
    SBotToolSource source;
    source.name = "images";
    source.provider = AGENTIC::CIAgentToolProviderPtr( tool );
    source.users.push_back( "alice" );
    source.inRooms = true;
    settings.toolSources.push_back( source );
    return settings;
}

/*-------------------------------------------------------------------------*/

CORE::CString
LastReply( CFakeBackend* backend )
{
    std::vector< CFakeBackend::SReply > replies = backend->GetReplies();
    return replies.empty() ? CORE::CString::Empty : replies.back().text;
}

} /* anonymous namespace */

/*-------------------------------------------------------------------------//
//                                                                         //
//      TESTS                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

void
PerformChatHubImageTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Test: the prompt and seed of a message to an image bot: new, again, variation, change:, empty, without an earlier picture, too long" )
        try
        {
            SImagePrompt p = ResolveImagePrompt( "  a fox reading a book ", CORE::CString::Empty, -1, 42, 2000 );
            ASSERT_TRUE( IMAGEPROMPT_NEW == p.kind && "a fox reading a book" == p.prompt && 42 == p.seed );

            p = ResolveImagePrompt( "", "a fox", 7, 42, 2000 );
            ASSERT_TRUE( IMAGEPROMPT_EMPTY == p.kind );

            p = ResolveImagePrompt( "again", "a fox", 7, 42, 2000 );
            ASSERT_TRUE( IMAGEPROMPT_SAME_SEED == p.kind && "a fox" == p.prompt && 7 == p.seed );

            p = ResolveImagePrompt( "Variation: a wolf", "a fox", 7, 42, 2000 );
            ASSERT_TRUE( IMAGEPROMPT_SAME_SEED == p.kind && "a wolf" == p.prompt && 7 == p.seed );

            p = ResolveImagePrompt( "again", CORE::CString::Empty, -1, 42, 2000 );
            ASSERT_TRUE( IMAGEPROMPT_NO_EARLIER == p.kind );

            p = ResolveImagePrompt( "change: in the snow", "a fox", 7, 42, 2000 );
            ASSERT_TRUE( IMAGEPROMPT_CHANGE == p.kind && "a fox, in the snow" == p.prompt && 7 == p.seed );

            p = ResolveImagePrompt( "change:", "a fox", 7, 42, 2000 );
            ASSERT_TRUE( IMAGEPROMPT_EMPTY == p.kind );

            // a word that only starts like a keyword is a new prompt
            p = ResolveImagePrompt( "againstall odds", "a fox", 7, 42, 2000 );
            ASSERT_TRUE( IMAGEPROMPT_NEW == p.kind && 42 == p.seed );

            p = ResolveImagePrompt( "abcdefghijk", CORE::CString::Empty, -1, 42, 10 );
            ASSERT_TRUE( IMAGEPROMPT_TOO_LONG == p.kind );
            p = ResolveImagePrompt( "change: 12345", "abcde", 7, 42, 10 );
            ASSERT_TRUE( IMAGEPROMPT_TOO_LONG == p.kind );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Test: an image bot makes a picture of what a person writes in a private chat, posts it with the seed, and reuses the seed for a follow-up" )
        try
        {
            CORE::ThreadPoolPtr pool = CORE::CCoreGlobal::Instance()->GetTaskManager().GetOrCreateThreadPool( ThreadPoolName, true );
            pool->SetDesiredMinNrOfWorkerThreads( 2 );
            pool->SetDesiredMaxTotalNrOfThreads( 2 );

            CFakeImageTool* tool = GUCEF_NEW CFakeImageTool();
            CFakeBackend* backend = GUCEF_NEW CFakeBackend();
            CImageBot bot( ImageBotSettings( tool ), backend, ThreadPoolName );
            ASSERT_TRUE( bot.Start() );

            backend->sink->OnChatMessage( Message( "alice", CHATSCOPE_PRIVATE, "a fox \"reading\" a book", false ) );
            ASSERT_TRUE( WaitForReplyCount( backend, 1, 10000 ) );
            ASSERT_TRUE( 1 == tool->Calls() && 1 == backend->GetImages().size() && "!dm" == backend->GetImages()[ 0 ].target );
            ASSERT_TRUE( Contains( tool->Arguments( 0 ), "image_generate {\"prompt\":\"a fox \\\"reading\\\" a book\",\"seed\":" ) );
            const CORE::CString seed = SeedOf( tool->Arguments( 0 ) );
            ASSERT_TRUE( !seed.IsNULLOrEmpty() && Contains( LastReply( backend ), "Seed " + seed ) );

            backend->sink->OnChatMessage( Message( "alice", CHATSCOPE_PRIVATE, "change: in the snow", false ) );
            ASSERT_TRUE( WaitForReplyCount( backend, 2, 10000 ) );
            ASSERT_TRUE( 2 == tool->Calls() && seed == SeedOf( tool->Arguments( 1 ) ) && Contains( tool->Arguments( 1 ), "a book, in the snow" ) );

            backend->sink->OnChatMessage( Message( "alice", CHATSCOPE_PRIVATE, "variation a wolf", false ) );
            ASSERT_TRUE( WaitForReplyCount( backend, 3, 10000 ) );
            ASSERT_TRUE( 3 == tool->Calls() && seed == SeedOf( tool->Arguments( 2 ) ) && Contains( tool->Arguments( 2 ), "\"prompt\":\"a wolf\"" ) );

            // a new prompt gets a new seed
            backend->sink->OnChatMessage( Message( "alice", CHATSCOPE_PRIVATE, "a castle", false ) );
            ASSERT_TRUE( WaitForReplyCount( backend, 4, 10000 ) );
            ASSERT_TRUE( 4 == tool->Calls() && seed != SeedOf( tool->Arguments( 3 ) ) );

            // nothing to make: the usage, and no call
            backend->sink->OnChatMessage( Message( "alice", CHATSCOPE_PRIVATE, "   ", false ) );
            ASSERT_TRUE( WaitForReplyCount( backend, 5, 2000 ) );
            ASSERT_TRUE( 4 == tool->Calls() && Contains( LastReply( backend ), "Write what the picture should show" ) );

            ASSERT_TRUE( bot.Stop( 5000 ) );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Test: an image bot ignores accounts its tool source is not for, unverified senders, and room chat that does not address it" )
        try
        {
            CFakeImageTool* tool = GUCEF_NEW CFakeImageTool();
            CFakeBackend* backend = GUCEF_NEW CFakeBackend();
            CImageBot bot( ImageBotSettings( tool ), backend, ThreadPoolName );
            ASSERT_TRUE( bot.Start() );

            backend->sink->OnChatMessage( Message( "bob", CHATSCOPE_PRIVATE, "a fox", false ) );
            SChatMessage unverified = Message( "alice", CHATSCOPE_PRIVATE, "a fox", false );
            unverified.accountVerified = false;
            backend->sink->OnChatMessage( unverified );
            backend->sink->OnChatMessage( Message( "alice", CHATSCOPE_SHARED_ROOM, "a fox", false ) );
            backend->sink->OnChatMessage( Message( "alice", CHATSCOPE_OWN_ROOM, "again", false ) );
            backend->sink->OnChatMessage( Message( "imagegenerator", CHATSCOPE_PRIVATE, "a fox", false ) );
            PumpFor( 600 );
            ASSERT_TRUE( 0 == tool->Calls() && 0 == backend->GetReplyCount() && 0 == backend->GetImages().size() );

            // addressed in the room, the text after the address is the prompt; the picture goes to the room
            backend->sink->OnChatMessage( Message( "alice", CHATSCOPE_OWN_ROOM, "ImageGenerator: a red kite", true ) );
            ASSERT_TRUE( WaitForReplyCount( backend, 1, 10000 ) );
            ASSERT_TRUE( 1 == tool->Calls() && Contains( tool->Arguments( 0 ), "\"prompt\":\"a red kite\"" ) );
            ASSERT_TRUE( 1 == backend->GetImages().size() && "!room" == backend->GetImages()[ 0 ].target );
            ASSERT_TRUE( "alice" == backend->GetReplies()[ 0 ].addressee );

            // a room message that does not address it changes nothing: "again" still follows up on the kite
            backend->sink->OnChatMessage( Message( "alice", CHATSCOPE_SHARED_ROOM, "a blue whale", false ) );
            backend->sink->OnChatMessage( Message( "alice", CHATSCOPE_SHARED_ROOM, "again", true ) );
            ASSERT_TRUE( WaitForReplyCount( backend, 2, 10000 ) );
            ASSERT_TRUE( 2 == tool->Calls() && Contains( tool->Arguments( 1 ), "\"prompt\":\"a red kite\"" ) );

            // a call is refused
            SChatCall call;
            call.callId = "c1";
            call.accountId = "alice";
            call.replyTarget = "!dm";
            backend->sink->OnChatCall( call );
            ASSERT_TRUE( Contains( LastReply( backend ), "do not take calls" ) );

            ASSERT_TRUE( bot.Stop( 5000 ) );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Test: an image bot makes one picture at a time per conversation, queues up to maxWaiting and refuses more; a failure is reported without the address of the server" )
        try
        {
            CFakeImageTool* tool = GUCEF_NEW CFakeImageTool();
            tool->hold = true;
            CFakeBackend* backend = GUCEF_NEW CFakeBackend();
            SBotSettings settings = ImageBotSettings( tool );
            settings.maxWaiting = 1;
            CImageBot bot( settings, backend, ThreadPoolName );
            ASSERT_TRUE( bot.Start() );

            backend->sink->OnChatMessage( Message( "alice", CHATSCOPE_PRIVATE, "one", false ) );
            backend->sink->OnChatMessage( Message( "alice", CHATSCOPE_PRIVATE, "two", false ) );
            backend->sink->OnChatMessage( Message( "alice", CHATSCOPE_PRIVATE, "three", false ) );
            PumpFor( 400 );
            ASSERT_TRUE( 1 == tool->Calls() );
            std::vector< CFakeBackend::SReply > replies = backend->GetReplies();
            ASSERT_TRUE( 2 == replies.size() && Contains( replies[ 0 ].text, "Queued: 1" ) && Contains( replies[ 1 ].text, "busy" ) );

            tool->fail = true;
            tool->hold = false;
            ASSERT_TRUE( WaitForReplyCount( backend, 4, 10000 ) );
            replies = backend->GetReplies();
            ASSERT_TRUE( 2 == tool->Calls() && Contains( tool->Arguments( 1 ), "\"prompt\":\"two\"" ) );
            ASSERT_TRUE( Contains( replies[ 2 ].text, "could not be made" ) && !Contains( replies[ 2 ].text, "http" ) );
            ASSERT_TRUE( 0 == backend->GetImages().size() );

            ASSERT_TRUE( bot.Stop( 5000 ) );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Test: an image bot cannot use a tool source with privateResults, needsVoice or a specialist" )
        try
        {
            SBotToolSource source;
            source.provider = AGENTIC::CIAgentToolProviderPtr( GUCEF_NEW CFakeImageTool() );
            CORE::CString reason;
            ASSERT_TRUE( CImageBot::CanUseToolSource( source, reason ) );
            source.privateResults = true;
            ASSERT_FALSE( CImageBot::CanUseToolSource( source, reason ) );
            source.privateResults = false;
            source.needsVoice = true;
            ASSERT_FALSE( CImageBot::CanUseToolSource( source, reason ) );
            source.needsVoice = false;
            source.specialist = "web";
            ASSERT_FALSE( CImageBot::CanUseToolSource( source, reason ) );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/
