/*
 *  Launcher_TestApp: GUCEF test application for the Launcher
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

#ifndef GUCEF_TEST_FRAMEWORK_H
#include "gucef_test_framework.h"
#define GUCEF_TEST_FRAMEWORK_H
#endif /* GUCEF_TEST_FRAMEWORK_H ? */

#include "Launcher_CNewsActionRunner.h"
#include "TestNewsActionRunner.h"

using namespace GUCEF;

#define ERRORHERE       GUCEF_TESTFW_ERRORHERE
#define ASSERT_TRUE(t)  GUCEF_TESTFW_ASSERT_TRUE(t)
#define ASSERT_FALSE(t) GUCEF_TESTFW_ASSERT_FALSE(t)


namespace {

/** Records what the runner passes on; nothing is opened or started */
class CRecordingHandler : public LAUNCHER::CINewsActionHandler
{
    public:

    CORE::CString::StringVector calls;
    bool answer;

    CRecordingHandler( void ) : LAUNCHER::CINewsActionHandler(), calls(), answer( true ) {}

    virtual bool SelectProduct( const CORE::CString& productId, CORE::CString& reason ) GUCEF_VIRTUAL_OVERRIDE
    {
        calls.push_back( "select:" + productId );
        if ( !answer )
            reason = "no such product";
        return answer;
    }

    virtual bool InstallProduct( const CORE::CString& productId, CORE::CString& reason ) GUCEF_VIRTUAL_OVERRIDE
    {
        calls.push_back( "install:" + productId );
        if ( !answer )
            reason = "cannot install";
        return answer;
    }

    virtual bool OpenUrl( const CORE::CString& url, CORE::CString& reason ) GUCEF_VIRTUAL_OVERRIDE
    {
        calls.push_back( "url:" + url );
        return answer;
    }

    virtual bool ShowReleaseNotes( const CORE::CString& target, bool isLink, CORE::CString& reason ) GUCEF_VIRTUAL_OVERRIDE
    {
        calls.push_back( CORE::CString( isLink ? "notes-link:" : "notes-product:" ) + target );
        return answer;
    }
};

PRODMAN::CResolvedNewsItem
Item( const char* kind, const char* target, const char* store = "" )
{
    PRODMAN::CResolvedNewsItem item;
    item.SetId( "news-1" );
    item.SetTitle( "A title" );
    item.SetActionKind( kind );
    item.SetActionTarget( target );
    item.SetActionStore( store );
    return item;
}

}

void
PerformNewsActionRunnerTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( "Launcher.NewsActionRunner" );

    GUCEF_TESTFW_TESTCASE( "News actions: each action of the fixed set reaches its function of the handler" )
    try
    {
        CRecordingHandler handler;
        LAUNCHER::CNewsActionRunner runner( &handler );
        CORE::CString reason;
        ASSERT_TRUE( runner.Run( Item( "select-product", "mygame" ), reason ) );
        ASSERT_TRUE( runner.Run( Item( "install-product", "mygame-dlc" ), reason ) );
        ASSERT_TRUE( runner.Run( Item( "open-url", "https://example.org/news/1" ), reason ) );
        ASSERT_TRUE( runner.Run( Item( "open-store-page", "https://shop.example.org/app/1", "somestore" ), reason ) );
        ASSERT_TRUE( runner.Run( Item( "open-release-notes", "mygame" ), reason ) );
        ASSERT_TRUE( runner.Run( Item( "open-release-notes", "https://example.org/notes" ), reason ) );
        ASSERT_TRUE( 6 == handler.calls.size() );
        ASSERT_TRUE( handler.calls[ 0 ] == "select:mygame" && handler.calls[ 1 ] == "install:mygame-dlc" );
        ASSERT_TRUE( handler.calls[ 2 ] == "url:https://example.org/news/1" && handler.calls[ 3 ] == "url:https://shop.example.org/app/1" );
        ASSERT_TRUE( handler.calls[ 4 ] == "notes-product:mygame" && handler.calls[ 5 ] == "notes-link:https://example.org/notes" );
        ASSERT_TRUE( 6 == runner.GetAcceptedCount() && 0 == runner.GetRefusedCount() && runner.GetLastReason().IsNULLOrEmpty() );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "News actions: an action that is not in the set is refused and calls nothing" )
    try
    {
        CRecordingHandler handler;
        LAUNCHER::CNewsActionRunner runner( &handler );
        CORE::CString reason;
        static const char* const kinds[] = { "run-command", "exec", "open-file", "shell", "download-and-run", "Select-Product", "select-product ", "install_product", "none", "script" };
        for ( UInt32 i=0; i<10; ++i )
        {
            reason.Clear();
            ASSERT_FALSE( runner.Run( Item( kinds[ i ], "mygame" ), reason ) );
            ASSERT_FALSE( reason.IsNULLOrEmpty() );
            ASSERT_FALSE( LAUNCHER::CNewsActionRunner::IsKnownKind( kinds[ i ] ) );
        }
        ASSERT_TRUE( handler.calls.empty() );
        ASSERT_TRUE( 0 == runner.GetAcceptedCount() && 10 == runner.GetRefusedCount() );
        ASSERT_TRUE( LAUNCHER::CNewsActionRunner::IsKnownKind( "open-url" ) && LAUNCHER::CNewsActionRunner::IsKnownKind( "install-product" ) );
        ASSERT_FALSE( LAUNCHER::CNewsActionRunner::IsKnownKind( "" ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "News actions: no action, an empty target and a target that is not plain are refused" )
    try
    {
        CRecordingHandler handler;
        LAUNCHER::CNewsActionRunner runner( &handler );
        CORE::CString reason;
        ASSERT_FALSE( runner.Run( Item( "", "" ), reason ) );
        ASSERT_TRUE( reason == "no action" );
        ASSERT_FALSE( runner.Run( Item( "select-product", "" ), reason ) );
        ASSERT_FALSE( runner.Run( Item( "select-product", "my game" ), reason ) );
        ASSERT_FALSE( runner.Run( Item( "install-product", "../../etc" ), reason ) );
        ASSERT_FALSE( runner.Run( Item( "install-product", "game;rm" ), reason ) );
        ASSERT_FALSE( runner.Run( Item( "open-url", "javascript:alert(1)" ), reason ) );
        ASSERT_FALSE( runner.Run( Item( "open-url", "file:///etc/passwd" ), reason ) );
        ASSERT_FALSE( runner.Run( Item( "open-url", "https://user@host.example/" ), reason ) );
        ASSERT_FALSE( runner.Run( Item( "open-url", "https://example.org/a b" ), reason ) );
        ASSERT_FALSE( runner.Run( Item( "open-url", "ftp://example.org/" ), reason ) );
        ASSERT_FALSE( runner.Run( Item( "open-release-notes", "notes of the game" ), reason ) );
        ASSERT_FALSE( runner.Run( Item( "open-store-page", "https://shop.example.org/app/1", "" ), reason ) );
        ASSERT_TRUE( handler.calls.empty() && 0 == runner.GetAcceptedCount() && 12 == runner.GetRefusedCount() );
        ASSERT_TRUE( LAUNCHER::CNewsActionRunner::IsPlainProductId( "my-game_2.0" ) );
        ASSERT_FALSE( LAUNCHER::CNewsActionRunner::IsPlainProductId( "" ) || LAUNCHER::CNewsActionRunner::IsPlainProductId( "a/b" ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "News actions: a store page of another store than the one of the program is refused under a store" )
    try
    {
        CRecordingHandler handler;
        LAUNCHER::CNewsActionRunner runner( &handler );
        CORE::CString reason;
        // direct: any store page the pack carries
        ASSERT_TRUE( "direct" == runner.GetActiveStore() );
        ASSERT_TRUE( runner.Run( Item( "open-store-page", "https://shop.example.org/app/1", "storeb" ), reason ) );
        runner.SetActiveStore( "storea" );
        ASSERT_FALSE( runner.Run( Item( "open-store-page", "https://shop.example.org/app/1", "storeb" ), reason ) );
        ASSERT_FALSE( reason.IsNULLOrEmpty() );
        ASSERT_TRUE( runner.Run( Item( "open-store-page", "https://shop.example.org/app/1", "storea" ), reason ) );
        ASSERT_TRUE( 2 == handler.calls.size() );
        runner.SetActiveStore( "" );
        ASSERT_TRUE( "direct" == runner.GetActiveStore() );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "News actions: a handler that says no is passed on with its reason, and without a handler nothing runs" )
    try
    {
        CRecordingHandler handler;
        handler.answer = false;
        LAUNCHER::CNewsActionRunner runner( &handler );
        CORE::CString reason;
        ASSERT_FALSE( runner.Run( Item( "select-product", "mygame" ), reason ) );
        ASSERT_TRUE( reason == "no such product" && runner.GetLastReason() == "no such product" );
        ASSERT_FALSE( runner.Run( Item( "open-url", "https://example.org/" ), reason ) );
        ASSERT_FALSE( reason.IsNULLOrEmpty() );
        ASSERT_TRUE( 0 == runner.GetAcceptedCount() && 2 == runner.GetRefusedCount() );

        runner.SetHandler( GUCEF_NULL );
        ASSERT_FALSE( runner.Run( Item( "select-product", "mygame" ), reason ) );
        ASSERT_TRUE( GUCEF_NULL == runner.GetHandler() );

        // IsAllowed has no side effects
        runner.SetHandler( &handler );
        handler.calls.clear();
        ASSERT_TRUE( runner.IsAllowed( Item( "install-product", "mygame" ), reason ) );
        ASSERT_FALSE( runner.IsAllowed( Item( "exec", "mygame" ), reason ) );
        ASSERT_TRUE( handler.calls.empty() );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}
