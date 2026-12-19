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

#ifndef _WIN32
#include <dirent.h>
#endif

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

#include "gucefAGENTIC_CFileAgentSessionStore.h"
#include "gucefAGENTIC_CDelegatedTasks.h"
#include "gucefChatHub_LlmBot.h"
#include "gucefChatHub_CMatrixWiper.h"
#include "gucefChatHub_CWipeService.h"
#include "gucefChatHub_CVolatileAccounts.h"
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

const char* ThreadPoolName = "gucefChatHubVolatileTest";

SChatMessage
Said( const char* who, EChatScope scope, const char* text, const char* target = GUCEF_NULL, const char* eventId = "" )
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
    m.eventId = eventId;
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
WaitForTexts( CFakeBackend* backend, size_t count, UInt32 timeoutInMs )
{
    for ( UInt32 waitedInMs=0; waitedInMs<timeoutInMs; waitedInMs+=20 )
    {
        if ( backend->GetTextsNow().size() >= count )
            return true;
        MT::ThreadDelay( 20 );
    }
    return backend->GetTextsNow().size() >= count;
}

/*-------------------------------------------------------------------------*/

/** The number of entries in a directory, without . and ..; 0 when it does not exist */
UInt32
CountEntries( const CORE::CString& directory )
{
    UInt32 count = 0;
    #ifndef _WIN32
    DIR* dir = opendir( directory.C_String() );
    if ( GUCEF_NULL == dir )
        return 0;
    for ( struct dirent* entry = readdir( dir ); GUCEF_NULL != entry; entry = readdir( dir ) )
    {
        const std::string name = entry->d_name;
        if ( "." != name && ".." != name )
            ++count;
    }
    closedir( dir );
    #else
    AGENTIC::CFileAgentSessionStore store( directory );
    CORE::CString::StringVector keys;
    store.ListKeys( keys );
    count = (UInt32) keys.size();
    #endif
    return count;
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

/** A model of the OpenAI API: answers "answer N" and keeps the bodies it was sent */
class CFakeModel : public IFakeHttpHandler
{
    public:

    CFakeModel( void ) : lock(), bodies(), hold( false ), arrived( 0 ) {}

    virtual void OnHttpRequest( const WEB::CHttpRequestData& request, WEB::CHttpResponseData& response ) GUCEF_VIRTUAL_OVERRIDE
    {
        {
            MT::CScopeMutex l( lock );
            ++arrived;
        }
        while ( IsHeld() )
            MT::ThreadDelay( 10 );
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
    bool IsHeld( void ) { MT::CScopeMutex l( lock ); return hold; }
    void SetHold( bool held ) { MT::CScopeMutex l( lock ); hold = held; }
    UInt32 Arrived( void ) { MT::CScopeMutex l( lock ); return arrived; }

    MT::CMutex lock;
    std::vector< CORE::CString > bodies;
    bool hold;          /**< true: a request waits */
    UInt32 arrived;
};

/*-------------------------------------------------------------------------*/

/** The Synapse admin API and the login for alice, with the bodies of the redactions kept; the media "bad" cannot be deleted */
class CFakeSynapse : public IFakeHttpHandler
{
    public:

    CFakeSynapse( void ) : lock(), log(), purged(), redactBodies(), userRedactions(), userLogin( false ), loggedOut( false ), holdStatus( false ) {}

    virtual void OnHttpRequest( const WEB::CHttpRequestData& request, WEB::CHttpResponseData& response ) GUCEF_VIRTUAL_OVERRIDE
    {
        const CORE::CString method = request.requestType.Uppercase();
        const CORE::CString path = request.requestUri;
        CORE::CString auth;
        WEB::CHttpRequestData::TStringMap::const_iterator a = request.otherHeaders.find( "authorization" );
        if ( a != request.otherHeaders.end() )
            auth = (*a).second;

        MT::CScopeMutex l( lock );
        log += method + " " + path + "\n";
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
        if ( auth == "Bearer tok-alice" )
        {
            // what the hub does as alice with the token the admin API gave it; the event "$gone" is not there
            if ( method == "PUT" && Contains( path, "/redact/" ) )
            {
                userRedactions.push_back( path );
                if ( Contains( path, "gone" ) )
                    RespondJson( response, 404, "{\"errcode\":\"M_NOT_FOUND\"}" );
                else
                    RespondJson( response, 200, "{\"event_id\":\"$redaction\"}" );
                return;
            }
            if ( method == "POST" && Contains( path, "/_matrix/client/v3/logout" ) )
            {
                loggedOut = true;
                RespondJson( response, 200, "{}" );
                return;
            }
            RespondJson( response, 404, "{\"errcode\":\"M_UNRECOGNIZED\"}" );
            return;
        }
        if ( auth != "Bearer tok-admin" )
        {
            RespondJson( response, 401, "{\"errcode\":\"M_UNKNOWN_TOKEN\"}" );
            return;
        }
        if ( method == "POST" && Contains( path, "/_synapse/admin/v1/users/" ) && Contains( path, "/login" ) )
        {
            if ( userLogin && Contains( path, "alice" ) )
                RespondJson( response, 200, "{\"access_token\":\"tok-alice\"}" );
            else
                RespondJson( response, 404, "{\"errcode\":\"M_UNRECOGNIZED\"}" );
            return;
        }
        if ( method == "GET" && Contains( path, "/_synapse/admin/v2/users/" ) )
        {
            if ( Contains( path, "alice" ) || Contains( path, "bob" ) )
                RespondJson( response, 200, "{\"name\":\"@alice:test.local\",\"admin\":false}" );
            else
                RespondJson( response, 404, "{\"errcode\":\"M_NOT_FOUND\"}" );
            return;
        }
        if ( method == "GET" && Contains( path, "/joined_rooms" ) )
        {
            RespondJson( response, 200, "{\"joined_rooms\":[\"!dm1:test.local\"],\"total\":1}" );
            return;
        }
        if ( method == "GET" && Contains( path, "/members" ) )
        {
            RespondJson( response, 200, "{\"members\":[\"@alice:test.local\",\"@bot:test.local\"],\"total\":2}" );
            return;
        }
        if ( method == "DELETE" && Contains( path, "/_synapse/admin/v1/media/" ) )
        {
            RespondJson( response, 200, "{\"deleted_media\":[\"x\"],\"total\":1}" );
            return;
        }
        if ( method == "DELETE" && Contains( path, "/media" ) && Contains( path, "/users/" ) )
        {
            RespondJson( response, 200, "{\"deleted_media\":[],\"total\":0}" );
            return;
        }
        if ( method == "POST" && Contains( path, "/redact" ) && Contains( path, "/_synapse/admin/v1/user/" ) )
        {
            redactBodies.push_back( BodyOf( request ) );
            RespondJson( response, 200, "{\"redact_id\":\"r1\"}" );
            return;
        }
        if ( method == "GET" && Contains( path, "/redact_status/" ) )
        {
            RespondJson( response, 200, holdStatus ? "{\"status\":\"active\"}" : "{\"status\":\"complete\"}" );
            return;
        }
        if ( method == "DELETE" && Contains( path, "/_synapse/admin/v2/rooms/" ) )
        {
            purged.push_back( path );
            RespondJson( response, 200, "{\"delete_id\":\"d1\"}" );
            return;
        }
        if ( method == "GET" && Contains( path, "/delete_status/" ) )
        {
            RespondJson( response, 200, holdStatus ? "{\"status\":\"active\"}" : "{\"status\":\"complete\"}" );
            return;
        }
        RespondJson( response, 404, "{\"errcode\":\"M_UNRECOGNIZED\"}" );
    }

    CORE::CString Log( void ) { MT::CScopeMutex l( lock ); return log; }
    std::vector< CORE::CString > RedactBodies( void ) { MT::CScopeMutex l( lock ); return redactBodies; }
    size_t PurgedCount( void ) { MT::CScopeMutex l( lock ); return purged.size(); }
    std::vector< CORE::CString > UserRedactions( void ) { MT::CScopeMutex l( lock ); return userRedactions; }
    bool LoggedOut( void ) { MT::CScopeMutex l( lock ); return loggedOut; }
    void SetUserLogin( bool on ) { MT::CScopeMutex l( lock ); userLogin = on; }
    void SetHoldStatus( bool on ) { MT::CScopeMutex l( lock ); holdStatus = on; }

    MT::CMutex lock;
    CORE::CString log;
    std::vector< CORE::CString > purged;
    std::vector< CORE::CString > redactBodies;
    std::vector< CORE::CString > userRedactions;
    bool userLogin;             /**< true: the admin API gives a token of alice */
    bool loggedOut;
    bool holdStatus;            /**< true: redactions and purges of the admin API stay "active" */
};

/*-------------------------------------------------------------------------*/

/** A bot that notes on which thread it is told that volatile mode ended */
class CVolatileWatcher : public IWipeParticipant
{
    public:

    CVolatileWatcher( void ) : lock(), endedOnThread( 0 ), ended( false ) {}

    virtual void ForgetAccount( const SWipeSubject& subject, std::map< CORE::CString, UInt32 >& removedTurns, SWipeReport& report ) GUCEF_VIRTUAL_OVERRIDE
    {
    }

    virtual void OnVolatileChanged( const CORE::CString& accountId, bool on ) GUCEF_VIRTUAL_OVERRIDE
    {
        if ( on )
            return;
        MT::CScopeMutex l( lock );
        endedOnThread = MT::GetCurrentThreadID();
        ended = true;
    }

    bool Ended( void ) { MT::CScopeMutex l( lock ); return ended; }

    MT::CMutex lock;
    TThreadId endedOnThread;
    bool ended;
};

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

bool
WaitWhileRunning( CWipeService& wipe, const char* account, UInt32 timeoutInMs )
{
    for ( UInt32 waited=0; waited<timeoutInMs && wipe.IsRunning( account ); waited+=50 )
        MT::ThreadDelay( 50 );
    return !wipe.IsRunning( account );
}

/*-------------------------------------------------------------------------*/

bool
ReadFile( const CORE::CString& path, CORE::CString& text )
{
    text.Clear();
    if ( !CORE::FileExists( path ) )
        return false;
    return CORE::LoadTextFileAsString( path, text );
}

/*-------------------------------------------------------------------------*/

/** Everything a Matrix test needs: a fake server, a wiper over an index with a file, and the service with volatile mode */
struct SMatrixSetup
{
    CFakeSynapse synapse;
    CFakeHttpServer http;
    CFakeBackend backend;
    TVolatileAccountsPtr accounts;
    CMatrixEventIndex index;
    CMatrixWiper* wiper;
    CWipeService* wipe;

    explicit SMatrixSetup( const CORE::CString& indexPath )
        : synapse(), http( &synapse ), backend(), accounts(), index( indexPath ), wiper( GUCEF_NULL ), wipe( GUCEF_NULL )
    {
    }

    ~SMatrixSetup()
    {
        http.Stop();
        GUCEF_DELETE wipe;
        GUCEF_DELETE wiper;
    }

    bool Start( UInt32 idleMinutes )
    {
        if ( !http.Start() )
            return false;
        SVolatileSettings settings;
        settings.enabled = true;
        settings.idleMinutes = idleMinutes;
        accounts = TVolatileAccountsPtr( GUCEF_NEW CVolatileAccounts( settings ) );
        index.SetVolatileAccounts( accounts );
        SMatrixWipeSettings matrix;
        matrix.homeserverUrl = http.GetUrl();
        matrix.serverName = "test.local";
        matrix.adminAccount = "hub-admin";
        matrix.adminPassword = "apw";
        matrix.requestTimeoutInMs = 5000;
        matrix.statusPollInMs = 50;
        matrix.statusTimeoutInMs = 5000;
        wiper = GUCEF_NEW CMatrixWiper( matrix, &index );
        wipe = GUCEF_NEW CWipeService( SWipeSettings(), AGENTIC::CIAgentSessionStorePtr(), TSpeakerGatePtr(), wiper, ThreadPoolName );
        backend.systemName = "Matrix";
        backend.serverWipe = true;
        backend.privateChats.insert( "!dm1:test.local" );
        wipe->AddParticipant( GUCEF_NULL, "bot", &backend );
        wipe->SetVolatile( accounts, GUCEF_NULL, &index );
        return true;
    }
};

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      TESTS                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

void
PerformChatHubVolatileTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( "ChatHubVolatile" );

    GUCEF_TESTFW_TESTCASE( "Test: volatile accounts are looked up without regard to case, end through ending, expire when idle, and the session store keeps their private conversations out of its directory" )
        try
        {
            SVolatileSettings off;
            CVolatileAccounts disabled( off );
            ASSERT_FALSE( disabled.IsEnabled() );
            ASSERT_FALSE( disabled.Activate( "alice" ) );
            // an account a backend makes volatile by its configuration: volatile without !volatile, for good
            disabled.Pin( "web/Vera" );
            ASSERT_TRUE( disabled.IsVolatile( "web/vera" ) && disabled.IsPinned( "WEB/VERA" ) && disabled.IsMemoryOnly( "web/vera" ) );
            ASSERT_FALSE( disabled.BeginEnding( "web/vera" ) );
            disabled.End( "web/vera" );
            ASSERT_TRUE( disabled.IsVolatile( "web/vera" ) && disabled.List().empty() && disabled.TakeIdle().empty() );

            SVolatileSettings on;
            on.enabled = true;
            on.idleMinutes = 30;
            CVolatileAccounts accounts( on );
            ASSERT_TRUE( 1800 == accounts.GetIdleSeconds() );
            ASSERT_TRUE( accounts.Activate( "Alice" ) );
            ASSERT_FALSE( accounts.Activate( "alice" ) );
            ASSERT_TRUE( accounts.IsVolatile( "ALICE" ) && accounts.IsMemoryOnly( "alice" ) );
            ASSERT_FALSE( accounts.IsVolatile( "bob" ) || accounts.IsMemoryOnly( "bob" ) );
            ASSERT_FALSE( accounts.IsEnding( "alice" ) );
            ASSERT_TRUE( accounts.BeginEnding( "alice" ) );
            ASSERT_FALSE( accounts.BeginEnding( "alice" ) );
            ASSERT_TRUE( accounts.IsVolatile( "alice" ) && accounts.IsEnding( "alice" ) );
            accounts.End( "alice" );
            ASSERT_FALSE( accounts.IsVolatile( "alice" ) );

            // idle: only the accounts that are on and have been quiet
            accounts.SetIdleSeconds( 1 );
            ASSERT_TRUE( accounts.Activate( "quiet" ) && accounts.Activate( "busy" ) );
            ASSERT_TRUE( accounts.TakeIdle().empty() );
            MT::ThreadDelay( 2200 );
            accounts.Touch( "busy" );
            CORE::CString::StringVector idle = accounts.TakeIdle();
            ASSERT_TRUE( 1 == idle.size() && idle[ 0 ] == "quiet" );
            ASSERT_TRUE( accounts.IsEnding( "quiet" ) && !accounts.IsEnding( "busy" ) );
            ASSERT_TRUE( accounts.TakeIdle().empty() );
            accounts.SetIdleSeconds( 0 );
            MT::ThreadDelay( 1200 );
            ASSERT_TRUE( accounts.TakeIdle().empty() );

            // the session store
            const CORE::CString dir = CORE::RelativePath( "$CURWORKDIR$/gucefChatHub_TestApp_volatilestore" );
            CORE::DeleteDir( dir, true );
            AGENTIC::CIAgentSessionStorePtr behind( GUCEF_NEW AGENTIC::CFileAgentSessionStore( dir ) );
            AGENTIC::TChatMessageVector old;
            old.push_back( Turn( "user", "kept before" ) );
            ASSERT_TRUE( behind->Save( "bot\nprivate:carol", old ) );
            ASSERT_TRUE( 1 == CountEntries( dir ) );

            TVolatileAccountsPtr shared( GUCEF_NEW CVolatileAccounts( on ) );
            CVolatileSessionStore store( behind, shared );
            AGENTIC::TChatMessageVector turns;
            turns.push_back( Turn( "user", "volatile secret" ) );
            turns.push_back( Turn( "assistant", "noted" ) );

            // not volatile: through to the directory
            ASSERT_TRUE( store.Save( "bot\nprivate:bob", turns ) );
            ASSERT_TRUE( 2 == CountEntries( dir ) );

            // volatile: memory only, the directory does not change, what was kept before is read and left alone
            ASSERT_TRUE( shared->Activate( "alice" ) && shared->Activate( "carol" ) );
            ASSERT_TRUE( store.Save( "bot\nprivate:alice", turns ) );
            ASSERT_TRUE( 2 == CountEntries( dir ) && 1 == store.GetMemoryCount() );
            AGENTIC::TChatMessageVector loaded;
            ASSERT_TRUE( store.Load( "bot\nprivate:alice", loaded ) && 2 == loaded.size() && loaded[ 0 ].content == "volatile secret" );
            ASSERT_TRUE( store.Load( "bot\nprivate:carol", loaded ) && 1 == loaded.size() && loaded[ 0 ].content == "kept before" );
            ASSERT_TRUE( store.Save( "bot\nprivate:carol", turns ) );
            ASSERT_TRUE( store.Load( "bot\nprivate:carol", loaded ) && 2 == loaded.size() );
            ASSERT_TRUE( behind->Load( "bot\nprivate:carol", loaded ) && 1 == loaded.size() && loaded[ 0 ].content == "kept before" );
            ASSERT_TRUE( 2 == CountEntries( dir ) );
            CORE::CString::StringVector keys;
            ASSERT_TRUE( store.ListKeys( keys ) && 2 == keys.size() );

            // a room is shared: it goes to the directory whoever speaks
            ASSERT_TRUE( store.Save( "bot\n!room", turns ) );
            ASSERT_TRUE( 3 == CountEntries( dir ) );

            // saving nothing removes what is kept in both places: that is what a wipe does
            ASSERT_TRUE( store.Save( "bot\nprivate:carol", AGENTIC::TChatMessageVector() ) );
            ASSERT_TRUE( behind->Load( "bot\nprivate:carol", loaded ) && loaded.empty() );
            ASSERT_TRUE( 2 == CountEntries( dir ) && 1 == store.GetMemoryCount() );
            ASSERT_TRUE( 1 == store.DropAccount( "ALICE" ) && 0 == store.GetMemoryCount() );
            ASSERT_TRUE( store.Load( "bot\nprivate:alice", loaded ) && loaded.empty() );

            ASSERT_TRUE( "alice" == CVolatileSessionStore::PrivateAccountOf( "bot\nprivate:alice" ) );
            ASSERT_TRUE( CVolatileSessionStore::PrivateAccountOf( "bot\n!room" ).IsNULLOrEmpty() );
            CORE::DeleteDir( dir, true );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Test: the background tasks of a volatile owner are left out of the state file, those of others stay" )
        try
        {
            GUCEF_TESTFW_SKIP_IF( !EnsureJsonCodec(), "the JSON codec plugin is not next to the test application" );
            const CORE::CString dir = CORE::RelativePath( "$CURWORKDIR$/gucefChatHub_TestApp_volatiletasks" );
            CORE::DeleteDir( dir, true );
            ASSERT_TRUE( CORE::CreateDirs( dir ) );
            const CORE::CString stateFile = CORE::CombinePath( dir, "tasks.json" );
            const CORE::CString state =
                "{\"format\":\"GUCEF.DelegatedTasks\",\"version\":1,\"nextNumber\":3,\"tasks\":["
                "{\"id\":\"T1\",\"owner\":\"alice\",\"kind\":\"code\",\"title\":\"first\",\"state\":\"done\",\"report\":\"report of alice\",\"reported\":false,\"origin\":{}},"
                "{\"id\":\"T2\",\"owner\":\"bob\",\"kind\":\"code\",\"title\":\"second\",\"state\":\"done\",\"report\":\"report of bob\",\"reported\":false,\"origin\":{}}]}";
            ASSERT_TRUE( CORE::WriteStringAsTextFile( stateFile, state ) );

            SVolatileSettings on;
            on.enabled = true;
            CVolatileAccounts accounts( on );
            AGENTIC::CDelegatedTasks tasks;
            ASSERT_TRUE( tasks.SetStateFile( stateFile ) );
            AGENTIC::TDelegatedTaskVector listed;
            tasks.GetTasksOf( "alice", listed );
            ASSERT_TRUE( 1 == listed.size() );

            // nothing is volatile yet: a rewrite keeps both
            tasks.SetPersistence( &accounts );
            tasks.RewriteState();
            CORE::CString text;
            ASSERT_TRUE( ReadFile( stateFile, text ) && Contains( text, "report of alice" ) && Contains( text, "report of bob" ) );

            ASSERT_TRUE( accounts.Activate( "Alice" ) );
            tasks.RewriteState();
            ASSERT_TRUE( ReadFile( stateFile, text ) );
            ASSERT_FALSE( Contains( text, "report of alice" ) || Contains( text, "first" ) );
            ASSERT_TRUE( Contains( text, "report of bob" ) );
            // the task is still there in memory
            tasks.GetTasksOf( "alice", listed );
            ASSERT_TRUE( 1 == listed.size() );
            CORE::DeleteDir( dir, true );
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

    GUCEF_TESTFW_TESTCASE( "Test: a bot keeps the conversations of a volatile account in memory only, still answers in context, leaves its turns out of rooms on disk, and forgets all of it at !volatile off" )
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

            const CORE::CString dir = CORE::RelativePath( "$CURWORKDIR$/gucefChatHub_TestApp_volatilesessions" );
            CORE::DeleteDir( dir, true );
            AGENTIC::CIAgentSessionStorePtr behind( GUCEF_NEW AGENTIC::CFileAgentSessionStore( dir ) );
            SVolatileSettings volatileSettings;
            volatileSettings.enabled = true;
            TVolatileAccountsPtr accounts( GUCEF_NEW CVolatileAccounts( volatileSettings ) );
            CVolatileSessionStore* volatileStore = GUCEF_NEW CVolatileSessionStore( behind, accounts );
            AGENTIC::CIAgentSessionStorePtr sessions( volatileStore );

            SBotSettings settings;
            settings.nick = "bot";
            settings.password = "pw";
            settings.displayName = "Bot";
            settings.llm.vendor = "llamacpp";
            settings.llm.timeoutInMs = 10000;
            settings.llm.baseUrl = http.GetUrl() + "/v1";
            settings.sessions = sessions;
            settings.volatileAccounts = accounts;
            CFakeBackend* backend = GUCEF_NEW CFakeBackend();
            CLlmBot bot( settings, backend, SSpeechSettings(), ThreadPoolName );
            CWipeService wipe( SWipeSettings(), sessions, TSpeakerGatePtr(), GUCEF_NULL, ThreadPoolName );
            wipe.AddParticipant( &bot, "bot", backend );
            wipe.SetVolatile( accounts, volatileStore, GUCEF_NULL );
            bot.SetWipeService( &wipe );
            ASSERT_TRUE( bot.Start() );

            // the mode is off: alice is saved like anyone
            backend->sink->OnChatMessage( Said( "alice", CHATSCOPE_PRIVATE, "!volatile" ) );
            ASSERT_TRUE( WaitForReplyCount( backend, 1, 5000 ) && Contains( LastReply( backend ), "Volatile mode is off" ) );

            // on: what it says, for a chat server whose content the hub cannot remove
            backend->sink->OnChatMessage( Said( "alice", CHATSCOPE_PRIVATE, "!volatile on" ) );
            ASSERT_TRUE( WaitForReplyCount( backend, 2, 5000 ) );
            ASSERT_TRUE( Contains( LastReply( backend ), "Volatile mode is on for your account" ) );
            ASSERT_TRUE( Contains( LastReply( backend ), "outside the hub" ) && Contains( LastReply( backend ), "memory only" ) && Contains( LastReply( backend ), "restarts" ) );
            ASSERT_FALSE( Contains( LastReply( backend ), "Warning:" ) );
            ASSERT_TRUE( accounts->IsVolatile( "alice" ) );

            // the conversation works, in context, and nothing of it is on disk
            backend->sink->OnChatMessage( Said( "alice", CHATSCOPE_PRIVATE, "remember the word pumpkin" ) );
            ASSERT_TRUE( WaitForReplyCount( backend, 3, 15000 ) );
            backend->sink->OnChatMessage( Said( "alice", CHATSCOPE_PRIVATE, "what was the word" ) );
            ASSERT_TRUE( WaitForReplyCount( backend, 4, 15000 ) );
            ASSERT_TRUE( Contains( model.LastBody(), "pumpkin" ) );
            ASSERT_TRUE( 0 == CountEntries( dir ) );
            ASSERT_TRUE( 1 == volatileStore->GetMemoryCount() );

            // bob is not affected: his conversation is kept
            backend->sink->OnChatMessage( Said( "bob", CHATSCOPE_PRIVATE, "hello from bob" ) );
            ASSERT_TRUE( WaitForReplyCount( backend, 5, 15000 ) );
            ASSERT_TRUE( 1 == CountEntries( dir ) );
            AGENTIC::TChatMessageVector loaded;
            ASSERT_TRUE( behind->Load( "bot\nprivate:bob", loaded ) && !loaded.empty() );

            // a room: the turns of alice are in the memory and out of the file
            backend->sink->OnChatMessage( Said( "bob", CHATSCOPE_OWN_ROOM, "room talk of bob" ) );
            ASSERT_TRUE( WaitForReplyCount( backend, 6, 15000 ) );
            backend->sink->OnChatMessage( Said( "alice", CHATSCOPE_OWN_ROOM, "room secret of alice" ) );
            ASSERT_TRUE( WaitForReplyCount( backend, 7, 15000 ) );
            backend->sink->OnChatMessage( Said( "bob", CHATSCOPE_OWN_ROOM, "and again bob" ) );
            ASSERT_TRUE( WaitForReplyCount( backend, 8, 15000 ) );
            ASSERT_TRUE( Contains( model.LastBody(), "room secret of alice" ) );
            ASSERT_TRUE( 2 == CountEntries( dir ) );
            ASSERT_TRUE( behind->Load( "bot\n!room", loaded ) && !loaded.empty() );
            bool bobSeen = false;
            bool aliceSeen = false;
            for ( size_t i=0; i<loaded.size(); ++i )
            {
                bobSeen = bobSeen || Contains( loaded[ i ].content, "room talk of bob" );
                aliceSeen = aliceSeen || Contains( loaded[ i ].content, "secret of alice" ) || Contains( loaded[ i ].content, "alice:" );
            }
            ASSERT_TRUE( bobSeen );
            ASSERT_FALSE( aliceSeen );

            // status
            backend->sink->OnChatMessage( Said( "alice", CHATSCOPE_PRIVATE, "!volatile" ) );
            ASSERT_TRUE( WaitForReplyCount( backend, 9, 5000 ) && Contains( LastReply( backend ), "Volatile mode is on for your account: it ends by itself after 30 minutes" ) );
            backend->sink->OnChatMessage( Said( "alice", CHATSCOPE_PRIVATE, "!volatile on" ) );
            ASSERT_TRUE( WaitForReplyCount( backend, 10, 5000 ) && Contains( LastReply( backend ), "already on" ) );

            // off: the bot forgets it, and says what
            backend->sink->OnChatMessage( Said( "alice", CHATSCOPE_PRIVATE, "!volatile off" ) );
            ASSERT_TRUE( WaitForReplyCount( backend, 12, 5000 ) );
            ASSERT_TRUE( Contains( LastReply( backend ), "Volatile mode is off." ) && Contains( LastReply( backend ), "6 chat entries forgotten from memory" ) );
            ASSERT_FALSE( accounts->IsVolatile( "alice" ) );
            ASSERT_TRUE( 0 == volatileStore->GetMemoryCount() );
            backend->sink->OnChatMessage( Said( "alice", CHATSCOPE_PRIVATE, "off" ) );
            ASSERT_TRUE( WaitForReplyCount( backend, 13, 15000 ) );
            ASSERT_FALSE( Contains( model.LastBody(), "pumpkin" ) );

            // and from now on alice is saved like anyone
            ASSERT_TRUE( 3 == CountEntries( dir ) );
            backend->sink->OnChatMessage( Said( "alice", CHATSCOPE_PRIVATE, "!volatile off" ) );
            ASSERT_TRUE( WaitForReplyCount( backend, 14, 5000 ) && Contains( LastReply( backend ), "not on" ) );

            ASSERT_TRUE( bot.Stop( 15000 ) );
            http.Stop();
            CORE::DeleteDir( dir, true );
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

    GUCEF_TESTFW_TESTCASE( "Test: on Matrix !volatile on warns about what stays on the server disk, keeps ids out of the index file, and !volatile off redacts the bot answers and the own messages, deletes pictures and reports counts" )
        try
        {
            GUCEF_TESTFW_SKIP_IF( !EnsureJsonCodec(), "the JSON codec plugin is not next to the test application" );
            CORE::CCoreGlobal::Instance();
            WEB::CWebGlobal::Instance();
            CORE::ThreadPoolPtr pool = CORE::CCoreGlobal::Instance()->GetTaskManager().GetOrCreateThreadPool( ThreadPoolName, true );
            ASSERT_TRUE( !pool.IsNULL() );
            pool->SetDesiredMinNrOfWorkerThreads( 4 );
            pool->SetDesiredMaxTotalNrOfThreads( 4 );

            const CORE::CString dir = CORE::RelativePath( "$CURWORKDIR$/gucefChatHub_TestApp_volatileindex" );
            CORE::DeleteDir( dir, true );
            const CORE::CString indexFile = CORE::CombinePath( dir, "events.txt" );
            SMatrixSetup m( indexFile );
            ASSERT_TRUE( m.Start( 30 ) );

            // not in a room, not for the bots
            ASSERT_TRUE( m.wipe->HandleMessage( Said( "alice", CHATSCOPE_SHARED_ROOM, "!volatile on", "!fam:test.local" ), m.backend ) );
            ASSERT_TRUE( Contains( LastReply( &m.backend ), "private chat" ) && !m.accounts->IsVolatile( "alice" ) );
            ASSERT_TRUE( m.wipe->HandleMessage( Said( "bot", CHATSCOPE_PRIVATE, "!volatile on", "!dm1:test.local" ), m.backend ) );
            ASSERT_TRUE( Contains( LastReply( &m.backend ), "not for this account" ) && !m.accounts->IsVolatile( "bot" ) );

            // on: the warning for the Matrix backend, and the limits
            ASSERT_TRUE( m.wipe->HandleMessage( Said( "alice", CHATSCOPE_PRIVATE, "!volatile on", "!dm1:test.local", "$u0" ), m.backend ) );
            const CORE::CString onReply = LastReply( &m.backend );
            ASSERT_TRUE( Contains( onReply, "Volatile mode is on for your account" ) );
            ASSERT_TRUE( Contains( onReply, "Warning: the hub redacts the chat afterwards through the server, but it cannot properly wipe data on disk" ) );
            ASSERT_TRUE( Contains( onReply, "Synapse database" ) && Contains( onReply, "write-ahead logs" ) && Contains( onReply, "backups" ) && Contains( onReply, "media store" ) );
            ASSERT_TRUE( Contains( onReply, "federated" ) && Contains( onReply, "your own client history" ) );
            ASSERT_TRUE( Contains( onReply, "after 30 minutes" ) && Contains( onReply, "!volatile off" ) && Contains( onReply, "shuts down" ) );
            ASSERT_TRUE( Contains( onReply, "restarts" ) && Contains( onReply, "!wipe" ) && Contains( onReply, "does not encrypt memory" ) );
            ASSERT_TRUE( m.accounts->IsVolatile( "alice" ) );
            // the same text from the static helper, and a chat server that is not Matrix has no such warning
            ASSERT_TRUE( CWipeService::VolatileOnText( m.backend, true, 30 ) == onReply );
            CFakeBackend irc;
            irc.systemName = "IRC";
            ASSERT_FALSE( Contains( CWipeService::VolatileOnText( irc, false, 30 ), "Warning:" ) );
            ASSERT_TRUE( Contains( CWipeService::VolatileOnText( irc, false, 30 ), "IRC and its logs) is outside the hub" ) );
            ASSERT_TRUE( Contains( CWipeService::VolatileOnText( m.backend, false, 30 ), "Removal from the Matrix server is not set up" ) );
            ASSERT_TRUE( Contains( CWipeService::VolatileOnText( m.backend, false, 30 ), "Warning:" ) );

            // what the bot posts for alice and what alice says are kept in memory; the file has bob only
            m.index.Record( Posted( "alice", "bot", "!dm1:test.local", "$b1", "mxc://test.local/pic1" ) );
            m.index.Record( Posted( "bob", "bot", "!dm1:test.local", "$bob1", "" ) );
            ASSERT_FALSE( m.wipe->HandleMessage( Said( "alice", CHATSCOPE_PRIVATE, "hello there", "!dm1:test.local", "$u1" ), m.backend ) );
            ASSERT_FALSE( m.wipe->HandleMessage( Said( "bob", CHATSCOPE_PRIVATE, "hello bob there", "!dm1:test.local", "$bobmsg" ), m.backend ) );
            ASSERT_TRUE( m.index.Flush() );
            CORE::CString file;
            ASSERT_TRUE( ReadFile( indexFile, file ) );
            ASSERT_TRUE( Contains( file, "$bob1" ) );
            ASSERT_FALSE( Contains( file, "alice" ) || Contains( file, "$b1" ) || Contains( file, "$u0" ) || Contains( file, "$u1" ) || Contains( file, "pic1" ) );
            ASSERT_TRUE( 1 == m.index.EntriesOf( "alice" ).size() && 1 == m.index.EntriesOf( "bob" ).size() );
            ASSERT_TRUE( 2 == m.index.VolatileEntriesOf( "alice", true ).size() );
            ASSERT_TRUE( m.index.VolatileEntriesOf( "bob", true ).empty() );

            // a wipe of the index file's account at shutdown of the process leaves nothing of alice either
            ASSERT_TRUE( m.wipe->HandleMessage( Said( "alice", CHATSCOPE_PRIVATE, "!volatile", "!dm1:test.local", "$u1b" ), m.backend ) );
            ASSERT_TRUE( Contains( LastReply( &m.backend ), "Volatile mode is on for your account: it ends by itself after 30 minutes" ) );
            ASSERT_TRUE( m.wipe->HandleMessage( Said( "bob", CHATSCOPE_PRIVATE, "!volatile", "!dm1:test.local" ), m.backend ) );
            ASSERT_TRUE( Contains( LastReply( &m.backend ), "Volatile mode is off for your account" ) );
            ASSERT_TRUE( m.wipe->HandleMessage( Said( "bob", CHATSCOPE_PRIVATE, "!volatile off", "!dm1:test.local" ), m.backend ) );
            ASSERT_TRUE( Contains( LastReply( &m.backend ), "not on" ) );

            // off: the end is done on the server, then reported with counts
            ASSERT_TRUE( m.wipe->HandleMessage( Said( "alice", CHATSCOPE_PRIVATE, "!volatile off", "!dm1:test.local", "$u2" ), m.backend ) );
            ASSERT_TRUE( Contains( LastReply( &m.backend ), "Ending volatile mode" ) );
            ASSERT_TRUE( WaitForTexts( &m.backend, 1, 20000 ) );
            ASSERT_TRUE( WaitWhileRunning( *m.wipe, "alice", 20000 ) );

            std::vector< CORE::CString > texts = m.backend.GetTextsNow();
            ASSERT_TRUE( 1 == texts.size() );
            if ( 1 == texts.size() )
            {
                // 1 answer of the bot and the 4 messages of alice that were noted ($u0, $u1, $u1b, $u2: the command messages count too)
                ASSERT_TRUE( Contains( texts[ 0 ], "!dm1:test.local Volatile mode is off." ) );
                ASSERT_TRUE( Contains( texts[ 0 ], "5 messages redacted on the chat server" ) );
                ASSERT_TRUE( Contains( texts[ 0 ], "1 picture deleted" ) );
                ASSERT_FALSE( Contains( texts[ 0 ], "http" ) || Contains( texts[ 0 ], "tok-admin" ) );
            }
            std::vector< CORE::CString > redacted = m.backend.GetRedactions();
            ASSERT_TRUE( 1 == redacted.size() && redacted[ 0 ] == "!dm1:test.local $b1" );
            std::vector< CORE::CString > bodies = m.synapse.RedactBodies();
            ASSERT_TRUE( 1 == bodies.size() );
            if ( 1 == bodies.size() )
                ASSERT_TRUE( Contains( bodies[ 0 ], "!dm1:test.local" ) && Contains( bodies[ 0 ], "\"limit\":4" ) );
            const CORE::CString log = m.synapse.Log();
            ASSERT_TRUE( Contains( log, "DELETE /_synapse/admin/v1/media/test.local/pic1" ) );
            ASSERT_FALSE( Contains( log, "bob" ) );
            ASSERT_TRUE( 0 == m.synapse.PurgedCount() );

            ASSERT_FALSE( m.accounts->IsVolatile( "alice" ) );
            ASSERT_TRUE( m.index.VolatileEntriesOf( "alice", true ).empty() && m.index.VolatileEntriesOf( "alice", false ).empty() );
            ASSERT_TRUE( m.index.EntriesOf( "alice" ).empty() );
            // the others are not touched
            ASSERT_TRUE( 1 == m.index.EntriesOf( "bob" ).size() );
            ASSERT_TRUE( m.index.Flush() && ReadFile( indexFile, file ) && Contains( file, "$bob1" ) );
            CORE::DeleteDir( dir, true );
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

    GUCEF_TESTFW_TESTCASE( "Test: on Matrix volatile mode ends by itself after the idle time, not while the account is active, and at the shutdown of the hub" )
        try
        {
            GUCEF_TESTFW_SKIP_IF( !EnsureJsonCodec(), "the JSON codec plugin is not next to the test application" );
            CORE::CCoreGlobal::Instance();
            WEB::CWebGlobal::Instance();
            CORE::ThreadPoolPtr pool = CORE::CCoreGlobal::Instance()->GetTaskManager().GetOrCreateThreadPool( ThreadPoolName, true );
            ASSERT_TRUE( !pool.IsNULL() );
            pool->SetDesiredMinNrOfWorkerThreads( 4 );
            pool->SetDesiredMaxTotalNrOfThreads( 4 );

            // idle
            {
                SMatrixSetup m( CORE::CString::Empty );
                ASSERT_TRUE( m.Start( 30 ) );
                m.accounts->SetIdleSeconds( 3 );
                ASSERT_TRUE( m.wipe->HandleMessage( Said( "alice", CHATSCOPE_PRIVATE, "!volatile on", "!dm1:test.local", "$u0" ), m.backend ) );
                m.index.Record( Posted( "alice", "bot", "!dm1:test.local", "$b1", "" ) );
                MT::ThreadDelay( 1300 );
                ASSERT_FALSE( m.wipe->HandleMessage( Said( "alice", CHATSCOPE_PRIVATE, "still here", "!dm1:test.local", "$u1" ), m.backend ) );
                MT::ThreadDelay( 1300 );
                m.wipe->PulseVolatile();
                ASSERT_TRUE( m.accounts->IsVolatile( "alice" ) && !m.accounts->IsEnding( "alice" ) );
                ASSERT_TRUE( m.backend.GetTextsNow().empty() );
                MT::ThreadDelay( 3300 );
                m.wipe->PulseVolatile();
                ASSERT_TRUE( WaitForTexts( &m.backend, 1, 20000 ) );
                ASSERT_TRUE( WaitWhileRunning( *m.wipe, "alice", 20000 ) );
                std::vector< CORE::CString > texts = m.backend.GetTextsNow();
                ASSERT_TRUE( 1 == texts.size() );
                if ( 1 == texts.size() )
                {
                    ASSERT_TRUE( Contains( texts[ 0 ], "Volatile mode is off after 3 seconds without a message from you." ) );
                    ASSERT_TRUE( Contains( texts[ 0 ], "3 messages redacted on the chat server" ) );
                }
                ASSERT_FALSE( m.accounts->IsVolatile( "alice" ) );
                std::vector< CORE::CString > redacted = m.backend.GetRedactions();
                ASSERT_TRUE( 1 == redacted.size() && redacted[ 0 ] == "!dm1:test.local $b1" );
            }

            // shutdown of the hub
            {
                SMatrixSetup m( CORE::CString::Empty );
                ASSERT_TRUE( m.Start( 30 ) );
                ASSERT_TRUE( m.wipe->HandleMessage( Said( "alice", CHATSCOPE_PRIVATE, "!volatile on", "!dm1:test.local", "$u0" ), m.backend ) );
                ASSERT_TRUE( m.wipe->HandleMessage( Said( "bob", CHATSCOPE_PRIVATE, "!volatile on", "!dm1:test.local", "$v0" ), m.backend ) );
                m.index.Record( Posted( "alice", "bot", "!dm1:test.local", "$b1", "" ) );
                m.wipe->EndVolatileOnShutdown( 20000 );
                ASSERT_FALSE( m.accounts->IsVolatile( "alice" ) || m.accounts->IsVolatile( "bob" ) );
                std::vector< CORE::CString > texts = m.backend.GetTextsNow();
                ASSERT_TRUE( 2 == texts.size() );
                for ( size_t i=0; i<texts.size(); ++i )
                    ASSERT_TRUE( Contains( texts[ i ], "Volatile mode is off: the hub is shutting down." ) );
                std::vector< CORE::CString > redacted = m.backend.GetRedactions();
                ASSERT_TRUE( 1 == redacted.size() && redacted[ 0 ] == "!dm1:test.local $b1" );
                ASSERT_TRUE( 2 == m.synapse.RedactBodies().size() );
                // done once: nothing more happens
                m.wipe->EndVolatileOnShutdown( 20000 );
                ASSERT_TRUE( 2 == m.backend.GetTextsNow().size() );
            }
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

    GUCEF_TESTFW_TESTCASE( "Test: on Matrix the end of volatile mode redacts each own message by its id as the user and logs out; without a user token the bulk call escapes the room id; own ids are capped apart from bot posts" )
        try
        {
            GUCEF_TESTFW_SKIP_IF( !EnsureJsonCodec(), "the JSON codec plugin is not next to the test application" );
            CORE::CCoreGlobal::Instance();
            WEB::CWebGlobal::Instance();
            CORE::ThreadPoolPtr pool = CORE::CCoreGlobal::Instance()->GetTaskManager().GetOrCreateThreadPool( ThreadPoolName, true );
            ASSERT_TRUE( !pool.IsNULL() );
            pool->SetDesiredMinNrOfWorkerThreads( 4 );
            pool->SetDesiredMaxTotalNrOfThreads( 4 );

            SMatrixSetup m( CORE::CString::Empty );
            m.synapse.SetUserLogin( true );
            ASSERT_TRUE( m.Start( 30 ) );
            ASSERT_TRUE( m.wipe->HandleMessage( Said( "alice", CHATSCOPE_PRIVATE, "!volatile on", "!dm1:test.local", "$u0" ), m.backend ) );
            m.index.RecordOwn( "alice", "!fam:test.local", "$f1" );
            m.index.RecordOwn( "alice", "!fam:test.local", "$gone" );
            ASSERT_TRUE( m.wipe->HandleMessage( Said( "alice", CHATSCOPE_PRIVATE, "!volatile off", "!dm1:test.local", "$u2" ), m.backend ) );
            ASSERT_TRUE( WaitForTexts( &m.backend, 1, 20000 ) );
            ASSERT_TRUE( WaitWhileRunning( *m.wipe, "alice", 20000 ) );
            std::vector< CORE::CString > texts = m.backend.GetTextsNow();
            ASSERT_TRUE( 1 == texts.size() );
            if ( 1 == texts.size() )
            {
                // $gone is not on the server: nothing to remove, and no failure
                ASSERT_TRUE( Contains( texts[ 0 ], "3 messages redacted on the chat server" ) );
                ASSERT_FALSE( Contains( texts[ 0 ], "could not" ) );
            }
            std::vector< CORE::CString > redactions = m.synapse.UserRedactions();
            ASSERT_TRUE( 4 == redactions.size() );
            CORE::CString all;
            for ( size_t i=0; i<redactions.size(); ++i )
                all += redactions[ i ] + "\n";
            ASSERT_TRUE( Contains( all, "u0/" ) && Contains( all, "f1/" ) && Contains( all, "gone/" ) && Contains( all, "u2/" ) );
            ASSERT_TRUE( Contains( all, "/_matrix/client/v3/rooms/" ) && Contains( all, "chathubvolatile" ) );
            ASSERT_TRUE( m.synapse.RedactBodies().empty() );
            ASSERT_TRUE( m.synapse.LoggedOut() );
            ASSERT_TRUE( m.index.VolatileEntriesOf( "alice", true ).empty() );

            // no token of the user: the bulk call of the admin API, with the room id as a JSON string
            m.synapse.SetUserLogin( false );
            ASSERT_TRUE( m.wipe->HandleMessage( Said( "alice", CHATSCOPE_PRIVATE, "!volatile on", "!dm1:test.local" ), m.backend ) );
            m.index.RecordOwn( "alice", "!we\"ird:test.local", "$w1" );
            ASSERT_TRUE( m.wipe->HandleMessage( Said( "alice", CHATSCOPE_PRIVATE, "!volatile off", "!dm1:test.local" ), m.backend ) );
            ASSERT_TRUE( WaitForTexts( &m.backend, 2, 20000 ) );
            ASSERT_TRUE( WaitWhileRunning( *m.wipe, "alice", 20000 ) );
            std::vector< CORE::CString > bodies = m.synapse.RedactBodies();
            ASSERT_TRUE( 1 == bodies.size() );
            if ( 1 == bodies.size() )
                ASSERT_TRUE( Contains( bodies[ 0 ], "\"rooms\":[\"!we\\\"ird:test.local\"]" ) && Contains( bodies[ 0 ], "\"limit\":1" ) );

            // the own messages of an account are capped on their own: many bot posts do not push them out
            CMatrixEventIndex memory( CORE::CString::Empty );
            memory.SetVolatileAccounts( m.accounts );
            ASSERT_TRUE( m.accounts->Activate( "carol" ) );
            for ( UInt32 i=0; i<3; ++i )
                memory.RecordOwn( "carol", "!fam:test.local", "$o" + CORE::UInt32ToString( i ) );
            for ( UInt32 i=0; i<CMatrixEventIndex::MaxPerAccount + 5; ++i )
                memory.Record( Posted( "carol", "bot", "!fam:test.local", ( "$p" + CORE::UInt32ToString( i ) ).C_String(), "" ) );
            ASSERT_TRUE( 3 == memory.VolatileEntriesOf( "carol", true ).size() );
            ASSERT_TRUE( CMatrixEventIndex::MaxPerAccount == memory.VolatileEntriesOf( "carol", false ).size() );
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

    GUCEF_TESTFW_TESTCASE( "Test: while volatile mode ends only a private or addressed message gets an answer, the bots hear of the end on the pulse thread, and an end during a wipe leaves the wipe running" )
        try
        {
            GUCEF_TESTFW_SKIP_IF( !EnsureJsonCodec(), "the JSON codec plugin is not next to the test application" );
            CORE::CCoreGlobal::Instance();
            WEB::CWebGlobal::Instance();
            CORE::ThreadPoolPtr pool = CORE::CCoreGlobal::Instance()->GetTaskManager().GetOrCreateThreadPool( ThreadPoolName, true );
            ASSERT_TRUE( !pool.IsNULL() );
            pool->SetDesiredMinNrOfWorkerThreads( 4 );
            pool->SetDesiredMaxTotalNrOfThreads( 4 );

            {
                SMatrixSetup m( CORE::CString::Empty );
                ASSERT_TRUE( m.Start( 30 ) );
                CVolatileWatcher watcher;
                m.wipe->AddParticipant( &watcher, "watcher", &m.backend );
                ASSERT_TRUE( m.wipe->HandleMessage( Said( "alice", CHATSCOPE_PRIVATE, "!volatile on", "!dm1:test.local", "$u0" ), m.backend ) );

                // the end waits for the redaction of the server
                m.synapse.SetHoldStatus( true );
                ASSERT_TRUE( m.wipe->HandleMessage( Said( "alice", CHATSCOPE_PRIVATE, "!volatile off", "!dm1:test.local", "$u1" ), m.backend ) );
                for ( UInt32 waited=0; waited<15000 && !Contains( m.synapse.Log(), "redact_status" ); waited+=20 )
                    MT::ThreadDelay( 20 );
                ASSERT_TRUE( Contains( m.synapse.Log(), "redact_status" ) && m.accounts->IsEnding( "alice" ) );
                const UInt32 replies = m.backend.GetReplyCount();
                SChatMessage chatter = Said( "alice", CHATSCOPE_SHARED_ROOM, "just chatting", "!fam:test.local" );
                chatter.addressed = false;
                ASSERT_TRUE( m.wipe->HandleMessage( chatter, m.backend ) );
                ASSERT_TRUE( replies == m.backend.GetReplyCount() );
                ASSERT_TRUE( m.wipe->HandleMessage( Said( "alice", CHATSCOPE_SHARED_ROOM, "bot: are you there", "!fam:test.local" ), m.backend ) );
                ASSERT_TRUE( replies + 1 == m.backend.GetReplyCount() );

                m.synapse.SetHoldStatus( false );
                ASSERT_TRUE( WaitForTexts( &m.backend, 1, 20000 ) );
                ASSERT_TRUE( WaitWhileRunning( *m.wipe, "alice", 20000 ) );
                // the end was done on the pool: the bots hear of it on the next pulse, on the thread that pulses
                ASSERT_FALSE( watcher.Ended() );
                for ( UInt32 waited=0; waited<5000 && !watcher.Ended(); waited+=20 )
                {
                    m.wipe->PulseVolatile();
                    MT::ThreadDelay( 20 );
                }
                ASSERT_TRUE( watcher.Ended() && watcher.endedOnThread == MT::GetCurrentThreadID() );
            }

            {
                SMatrixSetup m( CORE::CString::Empty );
                m.synapse.SetUserLogin( true );
                ASSERT_TRUE( m.Start( 30 ) );
                ASSERT_TRUE( m.wipe->HandleMessage( Said( "alice", CHATSCOPE_PRIVATE, "!volatile on", "!dm1:test.local", "$u0" ), m.backend ) );

                // a wipe that waits for the server; volatile mode ends by itself meanwhile
                m.synapse.SetHoldStatus( true );
                ASSERT_TRUE( m.wipe->HandleMessage( Said( "alice", CHATSCOPE_PRIVATE, "!wipe", "!dm1:test.local" ), m.backend ) );
                for ( UInt32 waited=0; waited<15000 && !Contains( m.synapse.Log(), "_status" ); waited+=20 )
                    MT::ThreadDelay( 20 );
                ASSERT_TRUE( m.wipe->IsRunning( "alice" ) );
                m.accounts->SetIdleSeconds( 1 );
                MT::ThreadDelay( 1300 );
                m.wipe->PulseVolatile();
                for ( UInt32 waited=0; waited<15000 && m.accounts->IsVolatile( "alice" ); waited+=20 )
                    MT::ThreadDelay( 20 );
                ASSERT_FALSE( m.accounts->IsVolatile( "alice" ) );
                MT::ThreadDelay( 200 );
                ASSERT_TRUE( m.wipe->IsRunning( "alice" ) );
                m.synapse.SetHoldStatus( false );
                ASSERT_TRUE( WaitWhileRunning( *m.wipe, "alice", 20000 ) );
            }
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

    GUCEF_TESTFW_TESTCASE( "Test: an answer that is still being made when volatile mode ends is not posted" )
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
            SVolatileSettings volatileSettings;
            volatileSettings.enabled = true;
            TVolatileAccountsPtr accounts( GUCEF_NEW CVolatileAccounts( volatileSettings ) );
            const CORE::CString dir = CORE::RelativePath( "$CURWORKDIR$/gucefChatHub_TestApp_volatilelate" );
            CORE::DeleteDir( dir, true );
            AGENTIC::CIAgentSessionStorePtr behind( GUCEF_NEW AGENTIC::CFileAgentSessionStore( dir ) );
            CVolatileSessionStore* volatileStore = GUCEF_NEW CVolatileSessionStore( behind, accounts );
            AGENTIC::CIAgentSessionStorePtr sessions( volatileStore );

            SBotSettings settings;
            settings.nick = "bot";
            settings.password = "pw";
            settings.displayName = "Bot";
            settings.llm.vendor = "llamacpp";
            settings.llm.timeoutInMs = 20000;
            settings.llm.baseUrl = http.GetUrl() + "/v1";
            settings.sessions = sessions;
            settings.volatileAccounts = accounts;
            CFakeBackend* backend = GUCEF_NEW CFakeBackend();
            CLlmBot bot( settings, backend, SSpeechSettings(), ThreadPoolName );
            CWipeService wipe( SWipeSettings(), sessions, TSpeakerGatePtr(), GUCEF_NULL, ThreadPoolName );
            wipe.AddParticipant( &bot, "bot", backend );
            wipe.SetVolatile( accounts, volatileStore, GUCEF_NULL );
            bot.SetWipeService( &wipe );
            ASSERT_TRUE( bot.Start() );

            backend->sink->OnChatMessage( Said( "alice", CHATSCOPE_PRIVATE, "!volatile on" ) );
            ASSERT_TRUE( WaitForReplyCount( backend, 1, 5000 ) && accounts->IsVolatile( "alice" ) );

            // the question reaches the model, which takes its time
            model.SetHold( true );
            backend->sink->OnChatMessage( Said( "alice", CHATSCOPE_PRIVATE, "tell me the secret word" ) );
            for ( UInt32 waited=0; waited<15000 && 0 == model.Arrived(); waited+=20 )
                PumpFor( 20 );
            ASSERT_TRUE( 1 == model.Arrived() );

            backend->sink->OnChatMessage( Said( "alice", CHATSCOPE_PRIVATE, "!volatile off" ) );
            for ( UInt32 waited=0; waited<10000 && accounts->IsVolatile( "alice" ); waited+=20 )
                PumpFor( 20 );
            ASSERT_FALSE( accounts->IsVolatile( "alice" ) );
            PumpFor( 300 );
            const UInt32 replies = backend->GetReplyCount();

            // the answer arrives after the end: it is dropped
            model.SetHold( false );
            PumpFor( 2500 );
            ASSERT_TRUE( replies == backend->GetReplyCount() );
            std::vector< CFakeBackend::SReply > all = backend->GetReplies();
            for ( size_t i=0; i<all.size(); ++i )
                ASSERT_FALSE( Contains( all[ i ].text, "answer" ) );

            ASSERT_TRUE( bot.Stop( 15000 ) );
            http.Stop();
            CORE::DeleteDir( dir, true );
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

    GUCEF_TESTFW_TESTCASE( "Test: on Matrix a normal !wipe of a volatile account works: bot answers and own messages go, the memory-only ids are forgotten" )
        try
        {
            GUCEF_TESTFW_SKIP_IF( !EnsureJsonCodec(), "the JSON codec plugin is not next to the test application" );
            CORE::CCoreGlobal::Instance();
            WEB::CWebGlobal::Instance();
            CORE::ThreadPoolPtr pool = CORE::CCoreGlobal::Instance()->GetTaskManager().GetOrCreateThreadPool( ThreadPoolName, true );
            ASSERT_TRUE( !pool.IsNULL() );
            pool->SetDesiredMinNrOfWorkerThreads( 4 );
            pool->SetDesiredMaxTotalNrOfThreads( 4 );

            SMatrixSetup m( CORE::CString::Empty );
            ASSERT_TRUE( m.Start( 30 ) );
            ASSERT_TRUE( m.wipe->HandleMessage( Said( "alice", CHATSCOPE_PRIVATE, "!volatile on", "!dm1:test.local", "$u0" ), m.backend ) );
            m.index.Record( Posted( "alice", "bot", "!fam:test.local", "$b1", "mxc://test.local/pic1" ) );
            m.index.Record( Posted( "alice", "bot", "!dm1:test.local", "$b2", "" ) );

            ASSERT_TRUE( m.wipe->HandleMessage( Said( "alice", CHATSCOPE_PRIVATE, "!wipe", "!dm1:test.local", "$u1" ), m.backend ) );
            ASSERT_TRUE( Contains( LastReply( &m.backend ), "Wiping your data" ) );
            ASSERT_TRUE( WaitWhileRunning( *m.wipe, "alice", 20000 ) );
            std::vector< CORE::CString > texts = m.backend.GetTextsNow();
            ASSERT_TRUE( 1 == texts.size() );
            if ( 1 == texts.size() )
                ASSERT_TRUE( Contains( texts[ 0 ], "Wiped:" ) );
            // the bot answer outside the private chat is redacted, the private chat itself is purged
            std::vector< CORE::CString > redacted = m.backend.GetRedactions();
            ASSERT_TRUE( 1 == redacted.size() && redacted[ 0 ] == "!fam:test.local $b1" );
            ASSERT_TRUE( 1 == m.synapse.PurgedCount() );
            ASSERT_TRUE( Contains( m.synapse.Log(), "DELETE /_synapse/admin/v1/media/test.local/pic1" ) );
            ASSERT_TRUE( m.index.EntriesOf( "alice" ).empty() && m.index.VolatileEntriesOf( "alice", true ).empty() );
            // the mode is a setting of the account: it stays on
            ASSERT_TRUE( m.accounts->IsVolatile( "alice" ) );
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
