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

#include <fstream>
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

#ifndef GUCEF_CORE_CASYNC_H
#include "gucefCORE_CASync.h"
#define GUCEF_CORE_CASYNC_H
#endif /* GUCEF_CORE_CASYNC_H ? */

#ifndef GUCEF_CORE_CDSTORECODECREGISTRY_H
#include "CDStoreCodecRegistry.h"
#define GUCEF_CORE_CDSTORECODECREGISTRY_H
#endif /* GUCEF_CORE_CDSTORECODECREGISTRY_H ? */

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
#include "gucefAGENTIC_CModelGateway.h"
#include "gucefChatHub_LlmBot.h"
#include "gucefChatHub_CWipeService.h"
#include "gucefChatHub_CScopedChatBackend.h"
#include "gucefChatHub_CBackendRegistry.h"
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

const char* ThreadPoolName = "gucefChatHubMultiBackendTest";

SChatMessage
Said( const char* who, EChatScope scope, const char* text )
{
    SChatMessage m;
    m.text = text;
    m.senderName = who;
    m.accountId = who;
    m.accountVerified = true;
    m.scope = scope;
    m.addressed = CHATSCOPE_PRIVATE != scope;
    m.replyTarget = CHATSCOPE_PRIVATE == scope ? CORE::CString( "!dm" ) : CORE::CString( "!room" );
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
        RespondJson( response, 200, "{\"model\":\"fake-model\",\"choices\":[{\"message\":{\"role\":\"assistant\",\"content\":\"" + answer +
                     "\"},\"finish_reason\":\"stop\"}],\"usage\":{\"prompt_tokens\":5,\"completion_tokens\":7}}" );
    }

    CORE::CString LastBody( void ) { MT::CScopeMutex l( lock ); return bodies.empty() ? CORE::CString::Empty : bodies.back(); }
    UInt32 Count( void ) { MT::CScopeMutex l( lock ); return (UInt32) bodies.size(); }

    MT::CMutex lock;
    std::vector< CORE::CString > bodies;
};

/*-------------------------------------------------------------------------*/

/** Parses JSON text into a data tree, through a file */
bool
ParseJson( const char* json, CORE::CDataNode& root )
{
    CORE::CDStoreCodecRegistry::TDStoreCodecPtr codec;
    if ( !CORE::CCoreGlobal::Instance()->GetDStoreCodecRegistry().TryLookup( "json", codec, false ) )
        return false;
    const CORE::CString path = CORE::RelativePath( "$CURWORKDIR$/gucefChatHub_TestApp_multibackend.json" );
    {
        std::ofstream out( path.C_String() );
        out << json;
    }
    const bool parsed = codec->BuildDataTree( &root, path );
    CORE::DeleteFile( path );
    return parsed;
}

/*-------------------------------------------------------------------------*/

/** A cancel query a test sets */
class CFlagCancel : public WEB::CIHttpClientCancelQuery
{
    public:

    CFlagCancel( void ) : flag( false ) {}
    virtual bool IsCancelRequested( void ) const GUCEF_VIRTUAL_OVERRIDE { return flag; }
    volatile bool flag;
};

/*-------------------------------------------------------------------------*/

/** Waiters of the gateway on the thread pool: each takes a slot, notes that it got it, holds it a moment and gives it back */
class CGatewayWaiters
{
    public:

    struct SWaiter
    {
        CORE::CString name;
        AGENTIC::CModelCallContext context;
        bool done;
        bool got;
        CORE::CString error;
    };

    CGatewayWaiters( AGENTIC::CModelGateway& gateway, const CORE::CString& pool ) : m_gateway( gateway ), m_pool( pool ), m_lock(), waiters(), order() {}

    void Add( const CORE::CString& name, const CORE::CString& owner, Int32 priority, const WEB::CIHttpClientCancelQuery* cancel = GUCEF_NULL, UInt32 timeoutInMs = 0 )
    {
        SWaiter waiter;
        waiter.name = name;
        waiter.context.owner = owner;
        waiter.context.priority = priority;
        waiter.context.what = name;
        waiter.context.cancel = cancel;
        waiter.context.queueTimeoutInMs = timeoutInMs;
        waiter.done = false;
        waiter.got = false;
        UInt32 index = 0;
        {
            MT::CScopeMutex lock( m_lock );
            waiters.push_back( waiter );
            index = (UInt32) waiters.size() - 1;
        }
        CORE::CASync async( ThreadPoolName );
        async.QueueMemberCallback( this, &CGatewayWaiters::Run, index );
        async.Submit();
    }

    bool Run( UInt32 index )
    {
        AGENTIC::CModelCallContext context;
        CORE::CString name;
        {
            MT::CScopeMutex lock( m_lock );
            context = waiters[ index ].context;
            name = waiters[ index ].name;
        }
        AGENTIC::CModelGatewayLease lease;
        CORE::CString error;
        const bool got = m_gateway.Acquire( m_pool, context, lease, error );
        if ( got )
        {
            {
                MT::CScopeMutex lock( m_lock );
                order.push_back( name );
            }
            MT::ThreadDelay( 30 );
            m_gateway.Release( lease );
        }
        MT::CScopeMutex lock( m_lock );
        waiters[ index ].got = got;
        waiters[ index ].error = error;
        waiters[ index ].done = true;
        return true;
    }

    bool WaitAllDone( UInt32 timeoutInMs )
    {
        for ( UInt32 waited=0; waited<timeoutInMs; waited+=10 )
        {
            {
                MT::CScopeMutex lock( m_lock );
                bool all = true;
                for ( size_t i=0; i<waiters.size(); ++i )
                    all = all && waiters[ i ].done;
                if ( all )
                    return true;
            }
            MT::ThreadDelay( 10 );
        }
        return false;
    }

    CORE::CString Order( void )
    {
        MT::CScopeMutex lock( m_lock );
        CORE::CString text;
        for ( size_t i=0; i<order.size(); ++i )
            text += ( i > 0 ? "," : "" ) + order[ i ];
        return text;
    }

    SWaiter Get( size_t index ) { MT::CScopeMutex lock( m_lock ); return waiters[ index ]; }

    private:

    AGENTIC::CModelGateway& m_gateway;
    CORE::CString m_pool;
    MT::CMutex m_lock;

    public:

    std::vector< SWaiter > waiters;
    std::vector< CORE::CString > order;
};

/*-------------------------------------------------------------------------*/

AGENTIC::CModelGatewaySettings
OnePool( const char* name, const char* urls, UInt32 slots )
{
    AGENTIC::CModelGatewaySettings settings;
    AGENTIC::CModelGatewayPoolSettings pool;
    pool.name = name;
    pool.slotsPerUrl = slots;
    std::string all( urls );
    size_t at = 0;
    while ( at <= all.size() )
    {
        const size_t comma = all.find( ',', at );
        const std::string url = all.substr( at, std::string::npos == comma ? std::string::npos : comma - at );
        if ( !url.empty() )
            pool.urls.push_back( CORE::CString( url ) );
        if ( std::string::npos == comma )
            break;
        at = comma + 1;
    }
    settings.pools.push_back( pool );
    return settings;
}

/*-------------------------------------------------------------------------*/

void
PreparePool( void )
{
    CORE::CCoreGlobal::Instance();
    WEB::CWebGlobal::Instance();
    CORE::ThreadPoolPtr pool = CORE::CCoreGlobal::Instance()->GetTaskManager().GetOrCreateThreadPool( ThreadPoolName, true );
    if ( !pool.IsNULL() )
    {
        pool->SetDesiredMinNrOfWorkerThreads( 8 );
        pool->SetDesiredMaxTotalNrOfThreads( 8 );
    }
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      TESTS                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

void
PerformChatHubMultiBackendTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Test: the single backend form is a list of one with the empty scope; the list form checks names, types and scopes" )
        try
        {
            GUCEF_TESTFW_SKIP_IF( !EnsureJsonCodec(), "the JSON codec plugin is not next to the test application" );
            CORE::CString problem;
            TBackendConfigVector backends;

            // the form of the configuration from before the list, as the infra renderer writes it
            CORE::CDataNode single;
            ASSERT_TRUE( ParseJson( "{ \"backend\": \"matrix\", \"matrix\": { \"homeserverUrl\": \"http://synapse:8008\", \"serverName\": \"chat.test\" } }", single ) );
            ASSERT_TRUE( LoadBackendConfigs( single, backends, problem ) );
            ASSERT_TRUE( 1 == backends.size() );
            ASSERT_TRUE( "matrix" == backends[ 0 ].name && "matrix" == backends[ 0 ].type && backends[ 0 ].scope.IsNULLOrEmpty() && backends[ 0 ].singleForm );
            ASSERT_TRUE( GUCEF_NULL != backends[ 0 ].node.FindChild( "matrix" ) );

            // no backend at all: irc, as it always was
            CORE::CDataNode none;
            ASSERT_TRUE( ParseJson( "{ \"server\": \"irc.test\" }", none ) );
            ASSERT_TRUE( LoadBackendConfigs( none, backends, problem ) && 1 == backends.size() && "irc" == backends[ 0 ].type );
            CORE::CDataNode unknown;
            ASSERT_TRUE( ParseJson( "{ \"backend\": \"telex\" }", unknown ) );
            ASSERT_FALSE( LoadBackendConfigs( unknown, backends, problem ) );
            ASSERT_TRUE( Contains( problem, "telex" ) );

            // the list: scope defaults to the name, one backend may keep its ids as they are
            CORE::CDataNode list;
            ASSERT_TRUE( ParseJson( "{ \"backends\": [ { \"name\": \"family\", \"type\": \"matrix\", \"scope\": \"\" },"
                                    "              { \"name\": \"irc\", \"type\": \"irc\", \"server\": \"irc.test\" },"
                                    "              { \"name\": \"web\", \"type\": \"plugin\", \"scope\": \"w\" } ] }", list ) );
            ASSERT_TRUE( LoadBackendConfigs( list, backends, problem ) );
            ASSERT_TRUE( 3 == backends.size() );
            ASSERT_TRUE( backends[ 0 ].scope.IsNULLOrEmpty() && "irc" == backends[ 1 ].scope && "w" == backends[ 2 ].scope );
            ASSERT_FALSE( backends[ 1 ].singleForm );
            ASSERT_TRUE( "irc.test" == backends[ 1 ].node.GetAttributeValue( "server" ).AsString() );

            CORE::CDataNode both;
            ASSERT_TRUE( ParseJson( "{ \"backend\": \"irc\", \"backends\": [ { \"name\": \"irc\", \"type\": \"irc\" } ] }", both ) );
            ASSERT_FALSE( LoadBackendConfigs( both, backends, problem ) );
            CORE::CDataNode twoUnscoped;
            ASSERT_TRUE( ParseJson( "{ \"backends\": [ { \"name\": \"a\", \"type\": \"irc\", \"scope\": \"\" }, { \"name\": \"b\", \"type\": \"irc\", \"scope\": \"\" } ] }", twoUnscoped ) );
            ASSERT_FALSE( LoadBackendConfigs( twoUnscoped, backends, problem ) );
            CORE::CDataNode sameName;
            ASSERT_TRUE( ParseJson( "{ \"backends\": [ { \"name\": \"a\", \"type\": \"irc\" }, { \"name\": \"A\", \"type\": \"matrix\" } ] }", sameName ) );
            ASSERT_FALSE( LoadBackendConfigs( sameName, backends, problem ) );
            CORE::CDataNode badName;
            ASSERT_TRUE( ParseJson( "{ \"backends\": [ { \"name\": \"a/b\", \"type\": \"irc\" } ] }", badName ) );
            ASSERT_FALSE( LoadBackendConfigs( badName, backends, problem ) );
            CORE::CDataNode badType;
            ASSERT_TRUE( ParseJson( "{ \"backends\": [ { \"name\": \"a\", \"type\": \"fax\" } ] }", badType ) );
            ASSERT_FALSE( LoadBackendConfigs( badType, backends, problem ) );

            // the kinds open with their own sections: an irc backend without a server does not
            SBackendConfig ircConfig;
            ircConfig.name = "irc";
            ircConfig.type = "irc";
            CBackendInstance* irc = CBackendRegistry::Instance().Create( ircConfig, problem );
            ASSERT_TRUE( GUCEF_NULL != irc );
            ASSERT_FALSE( irc->Open( SBackendHubContext(), problem ) );
            ASSERT_TRUE( Contains( problem, "server" ) );
            GUCEF_DELETE irc;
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

    GUCEF_TESTFW_TESTCASE( "Test: account scopes prefix the ids and conversation keys of a backend, keep private keys as private: plus the account, and lists match bare names on the unscoped backend only" )
        try
        {
            ASSERT_TRUE( "web/alice" == ScopedAccountId( "web", "alice" ) );
            ASSERT_TRUE( "alice" == ScopedAccountId( "", "alice" ) );
            ASSERT_TRUE( "private:web/alice" == ScopedConversationKey( "web", "private:alice" ) );
            ASSERT_TRUE( "web/#family" == ScopedConversationKey( "web", "#family" ) );
            ASSERT_TRUE( "private:alice" == ScopedConversationKey( "", "private:alice" ) );
            CORE::CString raw;
            ASSERT_TRUE( UnscopedAccountId( "web", "web/alice", raw ) && "alice" == raw );
            ASSERT_FALSE( UnscopedAccountId( "web", "irc/alice", raw ) );
            ASSERT_TRUE( UnscopedConversationKey( "web", "private:web/@a:b.c", raw ) && "private:@a:b.c" == raw );
            ASSERT_TRUE( UnscopedConversationKey( "web", "web/#family", raw ) && "#family" == raw );
            ASSERT_TRUE( IsValidAccountScope( "web-2_x" ) );
            ASSERT_FALSE( IsValidAccountScope( "" ) || IsValidAccountScope( "a/b" ) || IsValidAccountScope( "a b" ) );

            CORE::CString::StringVector users;
            users.push_back( "Dinand" );
            users.push_back( "web/alice" );
            ASSERT_TRUE( AccountListMatches( users, "dinand" ) );
            ASSERT_FALSE( AccountListMatches( users, "web/dinand" ) );
            ASSERT_TRUE( AccountListMatches( users, "WEB/Alice" ) );
            ASSERT_FALSE( AccountListMatches( users, "alice" ) || AccountListMatches( users, "irc/alice" ) );
            CORE::CString::StringVector everyoneOfWeb;
            everyoneOfWeb.push_back( "web/*" );
            ASSERT_TRUE( AccountListMatches( everyoneOfWeb, "web/bob" ) );
            ASSERT_FALSE( AccountListMatches( everyoneOfWeb, "webx/bob" ) || AccountListMatches( everyoneOfWeb, "bob" ) || AccountListMatches( everyoneOfWeb, "web/" ) );
            CORE::CString::StringVector everyone;
            everyone.push_back( "*" );
            ASSERT_TRUE( AccountListMatches( everyone, "irc/x" ) && AccountListMatches( everyone, "x" ) );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Test: two backends at once: a bot on both keeps the same account name apart in memory and in the session store, and the unscoped backend drops ids that look like another backend's" )
        try
        {
            GUCEF_TESTFW_SKIP_IF( !EnsureJsonCodec(), "the JSON codec plugin is not next to the test application" );
            PreparePool();
            CFakeModel model;
            CFakeHttpServer http( &model );
            ASSERT_TRUE( http.Start() );

            const CORE::CString dir = CORE::RelativePath( "$CURWORKDIR$/gucefChatHub_TestApp_multisessions" );
            CORE::DeleteDir( dir, true );
            AGENTIC::CIAgentSessionStorePtr sessions( GUCEF_NEW AGENTIC::CFileAgentSessionStore( dir ) );

            SBotSettings settings;
            settings.nick = "bot";
            settings.password = "pw";
            settings.displayName = "Bot";
            settings.llm.vendor = "llamacpp";
            settings.llm.timeoutInMs = 10000;
            settings.llm.baseUrl = http.GetUrl() + "/v1";
            settings.sessions = sessions;
            settings.gateway = AGENTIC::CModelGatewayPtr( GUCEF_NEW AGENTIC::CModelGateway() );

            // the same bot on two backends: one instance, one login, per backend
            CFakeBackend* ircFake = GUCEF_NEW CFakeBackend();
            CFakeBackend* webFake = GUCEF_NEW CFakeBackend();
            CScopedChatBackend* ircConnection = GUCEF_NEW CScopedChatBackend( ircFake, "irc" );
            CScopedChatBackend* webConnection = GUCEF_NEW CScopedChatBackend( webFake, "web" );
            SBotSettings ircSettings( settings );
            ircSettings.accountScope = "irc";
            SBotSettings webSettings( settings );
            webSettings.accountScope = "web";
            CLlmBot ircBot( ircSettings, ircConnection, SSpeechSettings(), ThreadPoolName );
            CLlmBot webBot( webSettings, webConnection, SSpeechSettings(), ThreadPoolName );
            ASSERT_TRUE( ircBot.Start() && webBot.Start() );

            ircFake->sink->OnChatMessage( Said( "alice", CHATSCOPE_PRIVATE, "remember the word pumpkin" ) );
            ASSERT_TRUE( WaitForReplyCount( ircFake, 1, 15000 ) );
            webFake->sink->OnChatMessage( Said( "alice", CHATSCOPE_PRIVATE, "remember the word turnip" ) );
            ASSERT_TRUE( WaitForReplyCount( webFake, 1, 15000 ) );
            ASSERT_FALSE( Contains( model.LastBody(), "pumpkin" ) );
            ircFake->sink->OnChatMessage( Said( "alice", CHATSCOPE_PRIVATE, "what was the word" ) );
            ASSERT_TRUE( WaitForReplyCount( ircFake, 2, 15000 ) );
            ASSERT_TRUE( Contains( model.LastBody(), "pumpkin" ) && !Contains( model.LastBody(), "turnip" ) );

            // a room of the same name on both is two conversations too
            ircFake->sink->OnChatMessage( Said( "bob", CHATSCOPE_OWN_ROOM, "the irc room talks of apples" ) );
            ASSERT_TRUE( WaitForReplyCount( ircFake, 3, 15000 ) );
            webFake->sink->OnChatMessage( Said( "bob", CHATSCOPE_OWN_ROOM, "and here" ) );
            ASSERT_TRUE( WaitForReplyCount( webFake, 2, 15000 ) );
            ASSERT_FALSE( Contains( model.LastBody(), "apples" ) );

            // the session store keeps them apart; the unscoped key of before is not used
            AGENTIC::TChatMessageVector loaded;
            ASSERT_TRUE( sessions->Load( CWipeService::SessionKeyOf( "bot", "private:irc/alice" ), loaded ) && 4 == loaded.size() );
            ASSERT_TRUE( sessions->Load( CWipeService::SessionKeyOf( "bot", "private:web/alice" ), loaded ) && 2 == loaded.size() );
            ASSERT_TRUE( sessions->Load( CWipeService::SessionKeyOf( "bot", "private:alice" ), loaded ) && loaded.empty() );
            ASSERT_TRUE( sessions->Load( CWipeService::SessionKeyOf( "bot", "irc/!room" ), loaded ) && 2 == loaded.size() );

            // the backend with the empty scope next to them: an id that would read as one of "web" is dropped
            CFakeBackend* plainFake = GUCEF_NEW CFakeBackend();
            CScopedChatBackend* plainConnection = GUCEF_NEW CScopedChatBackend( plainFake, "" );
            CORE::CString::StringVector others;
            others.push_back( "irc" );
            others.push_back( "web" );
            plainConnection->SetOtherScopes( others );
            CLlmBot plainBot( settings, plainConnection, SSpeechSettings(), ThreadPoolName );
            ASSERT_TRUE( plainBot.Start() );
            const UInt32 modelCalls = model.Count();
            plainFake->sink->OnChatMessage( Said( "web/alice", CHATSCOPE_PRIVATE, "what was the word" ) );
            PumpFor( 300 );
            ASSERT_TRUE( 0 == plainFake->GetReplyCount() && modelCalls == model.Count() );
            plainFake->sink->OnChatMessage( Said( "alice", CHATSCOPE_PRIVATE, "what was the word" ) );
            ASSERT_TRUE( WaitForReplyCount( plainFake, 1, 15000 ) );
            ASSERT_FALSE( Contains( model.LastBody(), "pumpkin" ) || Contains( model.LastBody(), "turnip" ) );

            // every model call of the three passed the shared gateway
            AGENTIC::TModelGatewayPoolStatusVector status;
            settings.gateway->GetStatus( status );
            ASSERT_TRUE( 1 == status.size() && status[ 0 ].served == (UInt64) model.Count() );

            ASSERT_TRUE( ircBot.Stop( 15000 ) && webBot.Stop( 15000 ) && plainBot.Stop( 15000 ) );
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

    GUCEF_TESTFW_TESTCASE( "Test: !wipe and !volatile are per backend account: wiping irc/alice leaves web/alice, volatile mode of one leaves the other" )
        try
        {
            GUCEF_TESTFW_SKIP_IF( !EnsureJsonCodec(), "the JSON codec plugin is not next to the test application" );
            PreparePool();
            CFakeModel model;
            CFakeHttpServer http( &model );
            ASSERT_TRUE( http.Start() );

            const CORE::CString dir = CORE::RelativePath( "$CURWORKDIR$/gucefChatHub_TestApp_multiwipe" );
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

            CFakeBackend* ircFake = GUCEF_NEW CFakeBackend();
            CFakeBackend* webFake = GUCEF_NEW CFakeBackend();
            CScopedChatBackend* ircConnection = GUCEF_NEW CScopedChatBackend( ircFake, "irc" );
            CScopedChatBackend* webConnection = GUCEF_NEW CScopedChatBackend( webFake, "web" );
            SBotSettings ircSettings( settings );
            ircSettings.accountScope = "irc";
            SBotSettings webSettings( settings );
            webSettings.accountScope = "web";
            CLlmBot ircBot( ircSettings, ircConnection, SSpeechSettings(), ThreadPoolName );
            CLlmBot webBot( webSettings, webConnection, SSpeechSettings(), ThreadPoolName );
            CWipeService wipe( SWipeSettings(), sessions, TSpeakerGatePtr(), GUCEF_NULL, ThreadPoolName );
            wipe.AddParticipant( &ircBot, "bot", ircConnection, "irc" );
            wipe.AddParticipant( &webBot, "bot", webConnection, "web" );
            wipe.SetVolatile( accounts, volatileStore, GUCEF_NULL );
            ircBot.SetWipeService( &wipe );
            webBot.SetWipeService( &wipe );
            ASSERT_TRUE( ircBot.Start() && webBot.Start() );

            ircFake->sink->OnChatMessage( Said( "alice", CHATSCOPE_PRIVATE, "remember the word pumpkin" ) );
            ASSERT_TRUE( WaitForReplyCount( ircFake, 1, 15000 ) );
            webFake->sink->OnChatMessage( Said( "alice", CHATSCOPE_PRIVATE, "remember the word turnip" ) );
            ASSERT_TRUE( WaitForReplyCount( webFake, 1, 15000 ) );

            // !wipe on irc: the irc account only
            ircFake->sink->OnChatMessage( Said( "alice", CHATSCOPE_PRIVATE, "!wipe" ) );
            ASSERT_TRUE( WaitForReplyCount( ircFake, 2, 5000 ) );
            ASSERT_TRUE( Contains( LastReply( ircFake ), "Wiped: 2 chat entries, 1 saved conversation" ) );
            AGENTIC::TChatMessageVector loaded;
            ASSERT_TRUE( behind->Load( CWipeService::SessionKeyOf( "bot", "private:irc/alice" ), loaded ) && loaded.empty() );
            ASSERT_TRUE( behind->Load( CWipeService::SessionKeyOf( "bot", "private:web/alice" ), loaded ) && 2 == loaded.size() );
            webFake->sink->OnChatMessage( Said( "alice", CHATSCOPE_PRIVATE, "what was the word" ) );
            ASSERT_TRUE( WaitForReplyCount( webFake, 2, 15000 ) );
            ASSERT_TRUE( Contains( model.LastBody(), "turnip" ) );

            // !volatile on web: the web account only
            webFake->sink->OnChatMessage( Said( "alice", CHATSCOPE_PRIVATE, "!volatile on" ) );
            ASSERT_TRUE( WaitForReplyCount( webFake, 3, 5000 ) && Contains( LastReply( webFake ), "Volatile mode is on" ) );
            ASSERT_TRUE( accounts->IsVolatile( "web/alice" ) );
            ASSERT_FALSE( accounts->IsVolatile( "irc/alice" ) || accounts->IsVolatile( "alice" ) );
            ircFake->sink->OnChatMessage( Said( "alice", CHATSCOPE_PRIVATE, "!volatile" ) );
            ASSERT_TRUE( WaitForReplyCount( ircFake, 3, 5000 ) && Contains( LastReply( ircFake ), "Volatile mode is off" ) );
            webFake->sink->OnChatMessage( Said( "alice", CHATSCOPE_PRIVATE, "!volatile off" ) );
            ASSERT_TRUE( WaitForReplyCount( webFake, 5, 5000 ) && Contains( LastReply( webFake ), "Volatile mode is off." ) );
            ASSERT_FALSE( accounts->IsVolatile( "web/alice" ) );

            ASSERT_TRUE( ircBot.Stop( 15000 ) && webBot.Stop( 15000 ) );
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

    GUCEF_TESTFW_TESTCASE( "Test: the model gateway keeps to the slots of a pool, lets owners take turns, puts interactive calls first, balances over the servers of a pool, and ends waits at a timeout or cancel" )
        try
        {
            PreparePool();
            AGENTIC::CModelGateway gateway( OnePool( "qwen", "http://a.test/v1", 1 ) );
            AGENTIC::CChatModelSettings model;
            model.vendor = "llamacpp";
            model.baseUrl = "http://A.test/v1/";
            ASSERT_TRUE( "qwen" == gateway.PoolOf( model ) );
            model.baseUrl = "http://other.test/v1";
            model.model = "big";
            ASSERT_TRUE( "llamacpp big" == gateway.PoolOf( model ) );

            AGENTIC::CModelCallContext holder;
            holder.owner = "x";
            AGENTIC::CModelGatewayLease held;
            CORE::CString error;
            ASSERT_TRUE( gateway.Acquire( "qwen", holder, held, error ) && held.IsHeld() && "http://a.test/v1" == held.url );

            // fairness: the chatty owner a asks three times before b asks once; they take turns
            CGatewayWaiters fair( gateway, "qwen" );
            fair.Add( "a1", "a", AGENTIC::MODELCALL_PRIORITY_TEXT );
            MT::ThreadDelay( 40 );
            fair.Add( "a2", "a", AGENTIC::MODELCALL_PRIORITY_TEXT );
            MT::ThreadDelay( 40 );
            fair.Add( "a3", "a", AGENTIC::MODELCALL_PRIORITY_TEXT );
            MT::ThreadDelay( 40 );
            fair.Add( "b1", "b", AGENTIC::MODELCALL_PRIORITY_TEXT );
            MT::ThreadDelay( 100 );
            AGENTIC::TModelGatewayPoolStatusVector status;
            gateway.GetStatus( status );
            ASSERT_TRUE( 1 == status[ 0 ].running && 4 == status[ 0 ].waiting && 1 == status[ 0 ].slots );
            ASSERT_TRUE( Contains( gateway.DescribeLoad(), "qwen: 1 of 1 slots busy, 4 waiting (4 text)" ) );
            gateway.Release( held );
            ASSERT_FALSE( held.IsHeld() );
            ASSERT_TRUE( fair.WaitAllDone( 5000 ) );
            ASSERT_TRUE( "a1,b1,a2,a3" == fair.Order() );

            // priority: an interactive turn goes before text that waited longer
            ASSERT_TRUE( gateway.Acquire( "qwen", holder, held, error ) );
            CGatewayWaiters priority( gateway, "qwen" );
            priority.Add( "text", "t", AGENTIC::MODELCALL_PRIORITY_TEXT );
            MT::ThreadDelay( 40 );
            priority.Add( "background", "g", AGENTIC::MODELCALL_PRIORITY_BACKGROUND );
            MT::ThreadDelay( 40 );
            priority.Add( "call", "c", AGENTIC::MODELCALL_PRIORITY_INTERACTIVE );
            MT::ThreadDelay( 100 );
            ASSERT_TRUE( Contains( gateway.DescribeLoad(), "3 waiting (1 interactive, 1 text, 1 background)" ) );
            gateway.Release( held );
            ASSERT_TRUE( priority.WaitAllDone( 5000 ) );
            ASSERT_TRUE( "call,text,background" == priority.Order() );

            // a wait ends at its timeout, and when it is cancelled; the slot stays with who has it
            ASSERT_TRUE( gateway.Acquire( "qwen", holder, held, error ) );
            CFlagCancel cancel;
            CGatewayWaiters ends( gateway, "qwen" );
            ends.Add( "late", "l", AGENTIC::MODELCALL_PRIORITY_TEXT, GUCEF_NULL, 150 );
            ends.Add( "stopped", "s", AGENTIC::MODELCALL_PRIORITY_TEXT, &cancel );
            MT::ThreadDelay( 100 );
            cancel.flag = true;
            ASSERT_TRUE( ends.WaitAllDone( 5000 ) );
            ASSERT_FALSE( ends.Get( 0 ).got || ends.Get( 1 ).got );
            ASSERT_TRUE( Contains( ends.Get( 0 ).error, "busy" ) && Contains( ends.Get( 1 ).error, "cancelled" ) );
            gateway.GetStatus( status );
            ASSERT_TRUE( 1 == status[ 0 ].timedOut && 1 == status[ 0 ].cancelled && 0 == status[ 0 ].waiting && 1 == status[ 0 ].running );
            gateway.Release( held );
            ASSERT_FALSE( gateway.Acquire( "nope", holder, held, error ) );

            // balancing: a pool of two servers with one slot each runs two calls at once, one on each
            AGENTIC::CModelGateway pair( OnePool( "pair", "http://one.test/v1, http://two.test/v1", 1 ) );
            AGENTIC::CModelGatewayLease first;
            AGENTIC::CModelGatewayLease second;
            ASSERT_TRUE( pair.Acquire( "pair", holder, first, error ) && pair.Acquire( "pair", holder, second, error ) );
            ASSERT_TRUE( first.url != second.url );
            AGENTIC::CModelCallContext quick;
            quick.queueTimeoutInMs = 50;
            AGENTIC::CModelGatewayLease third;
            ASSERT_FALSE( pair.Acquire( "pair", quick, third, error ) );
            pair.Release( first );
            ASSERT_TRUE( pair.Acquire( "pair", quick, third, error ) && third.url != second.url );
            pair.Release( second );
            pair.Release( third );
            ASSERT_TRUE( pair.IsIdle() );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Test: the model gateway leaves out a pool whose servers are all in an earlier pool, and a slot of it cannot be taken" )
        try
        {
            PreparePool();
            AGENTIC::CModelGatewaySettings settings = OnePool( "a", "http://a.test/v1", 1 );
            AGENTIC::CModelGatewayPoolSettings copy;
            copy.name = "b";
            copy.urls.push_back( "http://A.test/v1/" );
            copy.slotsPerUrl = 1;
            settings.pools.push_back( copy );
            AGENTIC::CModelGateway gateway( settings );

            AGENTIC::TModelGatewayPoolStatusVector status;
            gateway.GetStatus( status );
            ASSERT_TRUE( 1 == status.size() );
            AGENTIC::CModelCallContext context;
            context.owner = "x";
            context.queueTimeoutInMs = 200;
            AGENTIC::CModelGatewayLease lease;
            CORE::CString error;
            ASSERT_FALSE( gateway.Acquire( "b", context, lease, error ) );
            ASSERT_FALSE( lease.IsHeld() || error.IsNULLOrEmpty() );
            ASSERT_TRUE( gateway.Acquire( "a", context, lease, error ) && lease.IsHeld() );
            gateway.Release( lease );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Test: a bot waits for a busy model, !status shows the counts, !stop ends the wait without an error, and the next request is answered" )
        try
        {
            GUCEF_TESTFW_SKIP_IF( !EnsureJsonCodec(), "the JSON codec plugin is not next to the test application" );
            PreparePool();
            CFakeModel model;
            CFakeHttpServer http( &model );
            ASSERT_TRUE( http.Start() );

            AGENTIC::CModelGatewaySettings gatewaySettings;
            gatewaySettings.defaultSlots = 1;
            AGENTIC::CModelGatewayPtr gateway( GUCEF_NEW AGENTIC::CModelGateway( gatewaySettings ) );
            SBotSettings settings;
            settings.nick = "bot";
            settings.password = "pw";
            settings.displayName = "Bot";
            settings.llm.vendor = "llamacpp";
            settings.llm.timeoutInMs = 10000;
            settings.llm.baseUrl = http.GetUrl() + "/v1";
            settings.gateway = gateway;
            CFakeBackend* fake = GUCEF_NEW CFakeBackend();
            CLlmBot bot( settings, fake, SSpeechSettings(), ThreadPoolName );
            ASSERT_TRUE( bot.Start() );

            // another backend's request has the only slot
            AGENTIC::CModelCallContext other;
            other.owner = "web/private:bob";
            AGENTIC::CModelGatewayLease held;
            CORE::CString error;
            ASSERT_TRUE( gateway->Acquire( gateway->PoolOf( settings.llm ), other, held, error ) );

            fake->sink->OnChatMessage( Said( "alice", CHATSCOPE_PRIVATE, "hello" ) );
            PumpFor( 200 );
            ASSERT_TRUE( 0 == fake->GetReplyCount() );
            fake->sink->OnChatMessage( Said( "alice", CHATSCOPE_PRIVATE, "!status" ) );
            ASSERT_TRUE( WaitForReplyCount( fake, 1, 5000 ) );
            ASSERT_TRUE( Contains( LastReply( fake ), "1 of 1 slots busy, 1 waiting (1 text)" ) );
            fake->sink->OnChatMessage( Said( "alice", CHATSCOPE_PRIVATE, "!stop" ) );
            ASSERT_TRUE( WaitForReplyCount( fake, 2, 5000 ) && "Okay." == LastReply( fake ) );
            PumpFor( 500 );
            ASSERT_TRUE( 2 == fake->GetReplyCount() );
            ASSERT_TRUE( 0 == model.Count() );
            AGENTIC::TModelGatewayPoolStatusVector status;
            gateway->GetStatus( status );
            ASSERT_TRUE( 1 == status[ 0 ].cancelled && 0 == status[ 0 ].waiting );

            gateway->Release( held );
            fake->sink->OnChatMessage( Said( "alice", CHATSCOPE_PRIVATE, "hello again" ) );
            ASSERT_TRUE( WaitForReplyCount( fake, 3, 15000 ) );
            ASSERT_TRUE( Contains( LastReply( fake ), "answer 1" ) );

            ASSERT_TRUE( bot.Stop( 15000 ) );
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
