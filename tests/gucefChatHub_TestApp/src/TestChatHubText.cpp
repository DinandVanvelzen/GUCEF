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
//      TESTS                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

void
PerformChatHubTextTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( "ChatHubText" );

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
