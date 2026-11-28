/*
 *  gucefCORE_TestApp: GUCEF test application for the CORE module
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

#ifndef GUCEF_PLATFORM_H
#include "gucef_platform.h"
#define GUCEF_PLATFORM_H
#endif /* GUCEF_PLATFORM_H ? */

#if ( GUCEF_PLATFORM == GUCEF_PLATFORM_LINUX )
#include <sys/types.h>
#include <sys/wait.h>
#include <unistd.h>
#endif

#ifndef GUCEF_MT_DVMTOSWRAP_H
#include "gucefMT_dvmtoswrap.h"
#define GUCEF_MT_DVMTOSWRAP_H
#endif /* GUCEF_MT_DVMTOSWRAP_H ? */

#ifndef GUCEF_CORE_CSINGLEINSTANCE_H
#include "gucefCORE_CSingleInstance.h"
#define GUCEF_CORE_CSINGLEINSTANCE_H
#endif /* GUCEF_CORE_CSINGLEINSTANCE_H ? */

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_CORE_DVCPPFILEUTILS_H
#include "dvcppfileutils.h"
#define GUCEF_CORE_DVCPPFILEUTILS_H
#endif /* GUCEF_CORE_DVCPPFILEUTILS_H ? */

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#ifndef GUCEF_CORE_CSYSTEMUTCCLOCK_H
#include "gucefCORE_CSystemUtcClock.h"
#define GUCEF_CORE_CSYSTEMUTCCLOCK_H
#endif /* GUCEF_CORE_CSYSTEMUTCCLOCK_H ? */

#ifndef GUCEF_TEST_UNIQUE_H
#include "gucef_test_unique.h"
#define GUCEF_TEST_UNIQUE_H
#endif /* GUCEF_TEST_UNIQUE_H ? */

#ifndef GUCEF_TEST_FRAMEWORK_H
#include "gucef_test_framework.h"
#define GUCEF_TEST_FRAMEWORK_H
#endif /* GUCEF_TEST_FRAMEWORK_H ? */

#include "TestSingleInstance.h"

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

using namespace GUCEF;

typedef CORE::CSingleInstance::TArgumentsVector TArgumentsVector;

/*-------------------------------------------------------------------------*/

static CORE::CProcess::TStringVector
Args( const char* a = GUCEF_NULL, const char* b = GUCEF_NULL, const char* c = GUCEF_NULL )
{
    CORE::CProcess::TStringVector args;
    if ( GUCEF_NULL != a )
        args.push_back( a );
    if ( GUCEF_NULL != b )
        args.push_back( b );
    if ( GUCEF_NULL != c )
        args.push_back( c );
    return args;
}

/*-------------------------------------------------------------------------*/

static bool
Same( const CORE::CProcess::TStringVector& left, const CORE::CProcess::TStringVector& right )
{
    if ( left.size() != right.size() )
        return false;
    for ( size_t i=0; i<left.size(); ++i )
    {
        const UInt32 leftBytes = left[ i ].ByteSize();
        if ( leftBytes != right[ i ].ByteSize() )
            return false;
        if ( leftBytes > 0 && 0 != memcmp( left[ i ].C_String(), right[ i ].C_String(), leftBytes - 1 ) )
            return false;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

/** A string of the given number of bytes, made in one go: appending a character at a time is quadratic */
static CORE::CString
MakeFiller( UInt32 byteCount, char c )
{
    GUCEF::vector< char > buffer( byteCount, c );
    return CORE::CString( &buffer[ 0 ], byteCount );
}

/*-------------------------------------------------------------------------*/

static UInt64
CommandFileSize( const CORE::CSingleInstance& instance )
{
    return CORE::FileExists( instance.GetCommandFilePath() ) ? CORE::FileSize( instance.GetCommandFilePath() ) : 0;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      TESTS                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

void
PerformSingleInstanceTests( void )
{GUCEF_TRACE;

    GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "COMMENCING SingleInstance TESTS" );

    GUCEF_TESTFW_SUITE_SCOPE( "SingleInstance" );

    GUCEF_TESTFW_TESTCASE( "Test: The first instance is the primary, the second is not and hands its arguments over" )
        try
        {
            TESTFW::CScopedTestDir scratch( "gucefCORE_SingleInstance" );
            CORE::CSingleInstance first( "launcher", scratch.GetPath() );
            CORE::CSingleInstance second( "launcher", scratch.GetPath() );

            ASSERT_FALSE( first.IsPrimary() );
            ASSERT_TRUE( first.TryBecomePrimary() );
            ASSERT_TRUE( first.IsPrimary() );
            ASSERT_TRUE( first.TryBecomePrimary() );        // once more is not an error
            ASSERT_FALSE( second.TryBecomePrimary() );
            ASSERT_FALSE( second.IsPrimary() );

            // a program that is not the primary has nothing to poll
            TArgumentsVector received;
            ASSERT_FALSE( second.PollForwardedArguments( received ) );

            ASSERT_FALSE( first.PollForwardedArguments( received ) );
            ASSERT_TRUE( received.empty() );

            ASSERT_TRUE( second.ForwardArguments( Args( "--product", "mygame", "--play" ) ) );
            ASSERT_TRUE( first.PollForwardedArguments( received ) );
            ASSERT_TRUE( 1 == received.size() && Same( received[ 0 ], Args( "--product", "mygame", "--play" ) ) );

            // taken is taken
            TArgumentsVector again;
            ASSERT_FALSE( first.PollForwardedArguments( again ) );
            ASSERT_TRUE( again.empty() );
            ASSERT_TRUE( 0 == CommandFileSize( first ) );

            // another name is another program
            CORE::CSingleInstance other( "other-program", scratch.GetPath() );
            ASSERT_TRUE( other.TryBecomePrimary() );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Test: Arguments survive spaces, quotes, line breaks, empty values, other languages and look-alike records" )
        try
        {
            TESTFW::CScopedTestDir scratch( "gucefCORE_SingleInstance" );
            CORE::CSingleInstance first( "launcher", scratch.GetPath() );
            CORE::CSingleInstance second( "launcher", scratch.GetPath() );
            ASSERT_TRUE( first.TryBecomePrimary() );

            CORE::CProcess::TStringVector tricky;
            tricky.push_back( "a b  c" );
            tricky.push_back( "\"quoted\" and 'single'" );
            tricky.push_back( "line one\nline two\r\nline three\n" );
            tricky.push_back( "" );
            tricky.push_back( "--path=/home/me/Spiele/gr\xC3\xB6\xC3\x9F" "e \xE2\x82\xAC \xE6\x97\xA5\xE6\x9C\xAC" );
            tricky.push_back( "GSI1 5 2 3 3\nabcdef\n" );
            tricky.push_back( "\\ back\\slash $HOME %PATH% `cmd` ;&|" );
            const CORE::CString big = MakeFiller( 100000, 'a' );
            tricky.push_back( big );

            ASSERT_TRUE( second.ForwardArguments( tricky ) );
            ASSERT_TRUE( second.ForwardArguments( Args( "second" ) ) );
            ASSERT_TRUE( second.ForwardArguments( CORE::CProcess::TStringVector() ) );
            ASSERT_TRUE( second.ForwardArguments( Args( "", "" ) ) );

            TArgumentsVector received;
            ASSERT_TRUE( first.PollForwardedArguments( received ) );
            ASSERT_TRUE( 4 == received.size() );
            ASSERT_TRUE( Same( received[ 0 ], tricky ) );
            ASSERT_TRUE( received[ 0 ][ 4 ].Length() < received[ 0 ][ 4 ].ByteSize() - 1 );    // the code points are counted, not the bytes
            ASSERT_TRUE( Same( received[ 1 ], Args( "second" ) ) );
            ASSERT_TRUE( received[ 2 ].empty() );
            ASSERT_TRUE( Same( received[ 3 ], Args( "", "" ) ) );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Test: Several secondaries each add a record and the primary gets them in the order they were added" )
        try
        {
            TESTFW::CScopedTestDir scratch( "gucefCORE_SingleInstance" );
            CORE::CSingleInstance first( "launcher", scratch.GetPath() );
            ASSERT_TRUE( first.TryBecomePrimary() );
            for ( UInt32 i=0; i<20; ++i )
            {
                CORE::CSingleInstance secondary( "launcher", scratch.GetPath() );
                ASSERT_FALSE( secondary.TryBecomePrimary() );
                ASSERT_TRUE( secondary.ForwardArguments( Args( "--n", CORE::ToString( i ).C_String() ) ) );
            }
            TArgumentsVector received;
            ASSERT_TRUE( first.PollForwardedArguments( received ) );
            ASSERT_TRUE( 20 == received.size() );
            for ( UInt32 i=0; i<20 && i<received.size(); ++i )
                ASSERT_TRUE( Same( received[ i ], Args( "--n", CORE::ToString( i ).C_String() ) ) );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Test: After a release another instance becomes the primary and the lock goes with the object" )
        try
        {
            TESTFW::CScopedTestDir scratch( "gucefCORE_SingleInstance" );
            CORE::CSingleInstance first( "launcher", scratch.GetPath() );
            CORE::CSingleInstance second( "launcher", scratch.GetPath() );
            ASSERT_TRUE( first.TryBecomePrimary() );
            ASSERT_FALSE( second.TryBecomePrimary() );

            first.Release();
            ASSERT_FALSE( first.IsPrimary() );
            first.Release();    // nothing to give up
            ASSERT_TRUE( second.TryBecomePrimary() );
            ASSERT_FALSE( first.TryBecomePrimary() );

            // the old primary can forward to the new one
            ASSERT_TRUE( first.ForwardArguments( Args( "again" ) ) );
            TArgumentsVector received;
            ASSERT_TRUE( second.PollForwardedArguments( received ) && 1 == received.size() );

            second.Release();
            ASSERT_TRUE( first.TryBecomePrimary() );
            ASSERT_TRUE( first.IsPrimary() );

            // destroying the primary is a release
            {
                CORE::CSingleInstance third( "launcher", scratch.GetPath() );
                ASSERT_FALSE( third.TryBecomePrimary() );
                first.Release();
                ASSERT_TRUE( third.TryBecomePrimary() );
            }
            ASSERT_TRUE( second.TryBecomePrimary() );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    #if ( GUCEF_PLATFORM == GUCEF_PLATFORM_LINUX )
    GUCEF_TESTFW_TESTCASE( "Test: The lock of a process that ends without a release is not held any more" )
        try
        {
            TESTFW::CScopedTestDir scratch( "gucefCORE_SingleInstance" );
            CORE::CSingleInstance parent( "launcher", scratch.GetPath() );
            pid_t pid = ::fork();
            ASSERT_TRUE( pid >= 0 );
            if ( 0 == pid )
            {
                // the child takes the lock and is gone without giving it up
                CORE::CSingleInstance child( "launcher", scratch.GetPath() );
                ::_exit( child.TryBecomePrimary() ? 0 : 1 );
            }
            int status = 0;
            ASSERT_TRUE( pid == ::waitpid( pid, &status, 0 ) );
            ASSERT_TRUE( WIFEXITED( status ) && 0 == WEXITSTATUS( status ) );
            ASSERT_TRUE( CORE::FileExists( CORE::CombinePath( scratch.GetPath(), "launcher.lock" ) ) );
            ASSERT_TRUE( parent.TryBecomePrimary() );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END
    #endif

    GUCEF_TESTFW_TESTCASE( "Test: Records that are older than the start of the primary, and what is not a record, are dropped" )
        try
        {
            TESTFW::CScopedTestDir scratch( "gucefCORE_SingleInstance" );
            CORE::CSingleInstance first( "launcher", scratch.GetPath() );
            CORE::CSingleInstance second( "launcher", scratch.GetPath() );

            // a primary that is gone left a request behind (made in the year 1970), and a part of one
            CORE::CString stale = CORE::CSingleInstance::MakeRecord( 1000, Args( "--product", "old" ) );
            stale += CORE::CSingleInstance::MakeRecord( 2000, Args( "--product", "older" ) );
            ASSERT_TRUE( CORE::WriteStringAsTextFile( CORE::CombinePath( scratch.GetPath(), "launcher.cmd" ), stale ) );
            ASSERT_TRUE( first.TryBecomePrimary() );
            ASSERT_TRUE( CORE::CombinePath( scratch.GetPath(), "launcher.cmd" ) == first.GetCommandFilePath() );
            ASSERT_TRUE( CORE::FileSize( first.GetCommandFilePath() ) > 0 );

            // one that is made now is kept, between the stale ones
            ASSERT_TRUE( second.ForwardArguments( Args( "--product", "new" ) ) );
            TArgumentsVector received;
            ASSERT_TRUE( first.PollForwardedArguments( received ) );
            ASSERT_TRUE( 1 == received.size() && Same( received[ 0 ], Args( "--product", "new" ) ) );
            ASSERT_TRUE( 0 == CommandFileSize( first ) );

            // not a record at all, a record that is cut short, a record with a length that is too large
            const char* const garbage[] = { "hello\nworld\n", "GSI1 99999999999999999999 1 3\nabc\n", "GSI1 9999999999999 2 3 3\nabc", "GSI1 9999999999999 1 4000000000\nabc\n", "GSI1 9999999999999 100000 1\n" };
            for ( size_t i=0; i<sizeof( garbage ) / sizeof( garbage[ 0 ] ); ++i )
            {
                received.clear();
                ASSERT_TRUE( CORE::WriteStringAsTextFile( first.GetCommandFilePath(), garbage[ i ] ) );
                ASSERT_FALSE( first.PollForwardedArguments( received ) );
                ASSERT_TRUE( received.empty() );
                ASSERT_TRUE( 0 == CommandFileSize( first ) );
            }

            // a good record in front of damage is kept
            CORE::CString mixed = CORE::CSingleInstance::MakeRecord( 9999999999999LL, Args( "good" ) ) + "GSI1 broken";
            ASSERT_TRUE( CORE::WriteStringAsTextFile( first.GetCommandFilePath(), mixed ) );
            ASSERT_TRUE( first.PollForwardedArguments( received ) && 1 == received.size() && Same( received[ 0 ], Args( "good" ) ) );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Test: A secondary refuses what is too large and a primary that does not poll cannot make the file grow without end" )
        try
        {
            TESTFW::CScopedTestDir scratch( "gucefCORE_SingleInstance" );
            CORE::CSingleInstance first( "launcher", scratch.GetPath() );
            CORE::CSingleInstance second( "launcher", scratch.GetPath() );
            ASSERT_TRUE( first.TryBecomePrimary() );

            CORE::CProcess::TStringVector tooMany;
            for ( UInt32 i=0; i<CORE::CSingleInstance::MaxArgumentsPerRecord + 1; ++i )
                tooMany.push_back( "x" );
            ASSERT_FALSE( second.ForwardArguments( tooMany ) );

            const CORE::CString megabyte = MakeFiller( CORE::CSingleInstance::MaxCommandFileSize, 'm' );
            ASSERT_FALSE( second.ForwardArguments( Args( megabyte.C_String() ) ) );
            ASSERT_TRUE( 0 == CommandFileSize( first ) );

            const CORE::CString piece = MakeFiller( 200000, 'p' );
            UInt32 accepted = 0;
            for ( UInt32 i=0; i<10; ++i )
            {
                if ( second.ForwardArguments( Args( piece.C_String() ) ) )
                    ++accepted;
            }
            ASSERT_TRUE( accepted >= 4 && accepted < 10 );
            ASSERT_TRUE( CommandFileSize( first ) <= CORE::CSingleInstance::MaxCommandFileSize );
            TArgumentsVector received;
            ASSERT_TRUE( first.PollForwardedArguments( received ) && accepted == received.size() );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Test: The name is made safe for a file name and the default folder is used when none is given" )
        try
        {
            ASSERT_TRUE( "My_Launcher_.x" == CORE::CSingleInstance::MakeFileSafeName( "My Launcher/.x" ) );
            ASSERT_TRUE( "instance" == CORE::CSingleInstance::MakeFileSafeName( CORE::CString::Empty ) );
            ASSERT_TRUE( "instance" == CORE::CSingleInstance::MakeFileSafeName( ".." ) );
            ASSERT_TRUE( "a_b" == CORE::CSingleInstance::MakeFileSafeName( "a\nb" ) );

            const CORE::CString name = TESTFW::UniqueTestName( "gucefCORE_SingleInstanceDefault" );
            CORE::CSingleInstance first( name );
            CORE::CSingleInstance second( name );
            ASSERT_TRUE( first.TryBecomePrimary() );
            ASSERT_FALSE( second.TryBecomePrimary() );
            ASSERT_TRUE( second.ForwardArguments( Args( "default folder" ) ) );
            TArgumentsVector received;
            ASSERT_TRUE( first.PollForwardedArguments( received ) && 1 == received.size() );
            const CORE::CString lockFile = first.GetLockFilePath();
            const CORE::CString commandFile = first.GetCommandFilePath();
            first.Release();
            CORE::DeleteFile( lockFile );
            CORE::DeleteFile( commandFile );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Test: An idle poll costs one look at the file and takes nothing" )
        try
        {
            TESTFW::CScopedTestDir scratch( "gucefCORE_SingleInstance" );
            CORE::CSingleInstance first( "launcher", scratch.GetPath() );
            ASSERT_TRUE( first.TryBecomePrimary() );
            TArgumentsVector received;

            const UInt32 polls = 100000;
            const UInt64 start = MT::PrecisionTickCount();
            UInt32 hits = 0;
            for ( UInt32 i=0; i<polls; ++i )
            {
                if ( first.PollForwardedArguments( received ) )
                    ++hits;
            }
            const UInt64 elapsedMs = ( MT::PrecisionTickCount() - start ) * 1000 / MT::PrecisionTimerResolution();
            ASSERT_TRUE( 0 == hits && received.empty() );
            GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "SingleInstance: " << polls << " idle polls took " << elapsedMs << " ms" );
            // one stat call is about a microsecond; a second for the lot is a generous bound that still catches a poll that opens and reads
            ASSERT_TRUE( elapsedMs < 1000 );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/
