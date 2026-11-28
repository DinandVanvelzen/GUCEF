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

#ifndef GUCEF_CORE_FILEMANAGERLAUNCHER_H
#include "gucefCORE_FileManagerLauncher.h"
#define GUCEF_CORE_FILEMANAGERLAUNCHER_H
#endif /* GUCEF_CORE_FILEMANAGERLAUNCHER_H ? */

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

#ifndef GUCEF_TEST_UNIQUE_H
#include "gucef_test_unique.h"
#define GUCEF_TEST_UNIQUE_H
#endif /* GUCEF_TEST_UNIQUE_H ? */

#ifndef GUCEF_TEST_FRAMEWORK_H
#include "gucef_test_framework.h"
#define GUCEF_TEST_FRAMEWORK_H
#endif /* GUCEF_TEST_FRAMEWORK_H ? */

#include "TestFileManagerLauncher.h"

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

/*-------------------------------------------------------------------------*/

/** Records what it is given and shows nothing */
class CRecordingFileManagerHandler : public CORE::CIFileManagerHandler
{
    public:

    CRecordingFileManagerHandler( bool result )
        : CORE::CIFileManagerHandler()
        , m_result( result )
        , m_calls( 0 )
        , m_lastPath()
        , m_lastIsFile( false )
    {GUCEF_TRACE;
    }

    virtual bool ShowPath( const CORE::CString& nativePath, bool isFile ) GUCEF_VIRTUAL_OVERRIDE
    {GUCEF_TRACE;

        ++m_calls;
        m_lastPath = nativePath;
        m_lastIsFile = isFile;
        return m_result;
    }

    bool m_result;
    UInt32 m_calls;
    CORE::CString m_lastPath;
    bool m_lastIsFile;
};

/*-------------------------------------------------------------------------*/

/** Puts a handler in place and takes it out again, so one test that fails does not leave a handler that points at nothing */
class CScopedHandler
{
    public:

    explicit CScopedHandler( CORE::CIFileManagerHandler* handler ) : m_previous( CORE::SetFileManagerHandler( handler ) ) {}
    ~CScopedHandler() { CORE::SetFileManagerHandler( m_previous ); }

    private:

    CScopedHandler( const CScopedHandler& src );
    CScopedHandler& operator=( const CScopedHandler& src );

    CORE::CIFileManagerHandler* m_previous;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      TESTS                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

void
PerformFileManagerLauncherTests( void )
{GUCEF_TRACE;

    GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "COMMENCING FileManagerLauncher TESTS" );

    GUCEF_TESTFW_SUITE_SCOPE( "FileManagerLauncher" );

    GUCEF_TESTFW_TESTCASE( "Test: The path checks refuse empty paths, control characters and paths that are too long" )
        try
        {
            ASSERT_TRUE( CORE::IsShowablePath( "/home/user/My Games" ) );
            ASSERT_TRUE( CORE::IsShowablePath( "C:\\Users\\Dinand\\Games" ) );
            ASSERT_FALSE( CORE::IsShowablePath( CORE::CString::Empty ) );
            ASSERT_FALSE( CORE::IsShowablePath( "/home/user\n/x" ) );
            ASSERT_FALSE( CORE::IsShowablePath( "/home/user\r" ) );
            ASSERT_FALSE( CORE::IsShowablePath( "/home/\x01" ) );
            ASSERT_FALSE( CORE::IsShowablePath( "/home/\x7f" ) );
            CORE::CString longPath = "/";
            for ( UInt32 i=0; i<5000; ++i )
                longPath += 'a';
            ASSERT_FALSE( CORE::IsShowablePath( longPath ) );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Test: The command of Linux opens the folder, for a file the folder it is in" )
        try
        {
            CORE::CString exe;
            CORE::CProcess::TStringVector args;
            ASSERT_TRUE( CORE::MakeFileManagerCommand( "/games/my game", false, GUCEF_PLATFORM_LINUX, exe, args ) );
            ASSERT_TRUE( "xdg-open" == exe && 1 == args.size() && "/games/my game" == args[ 0 ] );
            ASSERT_TRUE( CORE::MakeFileManagerCommand( "/games/my game/game.cfg", true, GUCEF_PLATFORM_LINUX, exe, args ) );
            ASSERT_TRUE( "xdg-open" == exe && 1 == args.size() && "/games/my game" == args[ 0 ] );
            ASSERT_TRUE( CORE::MakeFileManagerCommand( "/game.cfg", true, GUCEF_PLATFORM_LINUX, exe, args ) );
            ASSERT_TRUE( 1 == args.size() && "/" == args[ 0 ] );
            ASSERT_TRUE( CORE::MakeFileManagerCommand( "game.cfg", true, GUCEF_PLATFORM_LINUX, exe, args ) );
            ASSERT_TRUE( 1 == args.size() && "." == args[ 0 ] );
            // a path that looks like an option is not one
            ASSERT_TRUE( CORE::MakeFileManagerCommand( "-rf", false, GUCEF_PLATFORM_LINUX, exe, args ) );
            ASSERT_TRUE( 1 == args.size() && "./-rf" == args[ 0 ] );
            // a refused path makes no command and leaves nothing in the outputs
            ASSERT_FALSE( CORE::MakeFileManagerCommand( "/a\nb", false, GUCEF_PLATFORM_LINUX, exe, args ) );
            ASSERT_TRUE( exe.IsNULLOrEmpty() && args.empty() );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Test: The commands of Windows and macOS select a file and open a folder" )
        try
        {
            CORE::CString exe;
            CORE::CProcess::TStringVector args;
            ASSERT_TRUE( CORE::MakeFileManagerCommand( "C:\\Games\\My Game\\game.exe", true, GUCEF_PLATFORM_MSWIN, exe, args ) );
            ASSERT_TRUE( "explorer.exe" == exe && 1 == args.size() && "/select,C:\\Games\\My Game\\game.exe" == args[ 0 ] );
            ASSERT_TRUE( CORE::MakeFileManagerCommand( "C:\\Games\\My Game", false, GUCEF_PLATFORM_MSWIN, exe, args ) );
            ASSERT_TRUE( "explorer.exe" == exe && 1 == args.size() && "C:\\Games\\My Game" == args[ 0 ] );

            ASSERT_TRUE( CORE::MakeFileManagerCommand( "/Users/me/Games/game.app", true, GUCEF_PLATFORM_APPLE_MACOS, exe, args ) );
            ASSERT_TRUE( "open" == exe && 2 == args.size() && "-R" == args[ 0 ] && "/Users/me/Games/game.app" == args[ 1 ] );
            ASSERT_TRUE( CORE::MakeFileManagerCommand( "/Users/me/Games", false, GUCEF_PLATFORM_APPLE_MACOS, exe, args ) );
            ASSERT_TRUE( "open" == exe && 1 == args.size() && "/Users/me/Games" == args[ 0 ] );
            ASSERT_TRUE( CORE::MakeFileManagerCommand( "-a", false, GUCEF_PLATFORM_APPLE_MACOS, exe, args ) );
            ASSERT_TRUE( 1 == args.size() && "./-a" == args[ 0 ] );

            // a platform without a file manager helper makes no command
            ASSERT_FALSE( CORE::MakeFileManagerCommand( "/games", false, GUCEF_PLATFORM_ANDROID, exe, args ) );
            ASSERT_TRUE( exe.IsNULLOrEmpty() && args.empty() );

            // the command of this platform is one of the above
            ASSERT_TRUE( CORE::MakeFileManagerCommand( "/games", false, exe, args ) || GUCEF_PLATFORM_LINUX != GUCEF_PLATFORM );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Test: A handler takes the place of the platform code and gets a folder or a file as it is" )
        try
        {
            TESTFW::CScopedTestDir scratch( "gucefCORE_FileManager" );
            const CORE::CString file = CORE::CombinePath( scratch.GetPath(), "game.cfg" );
            ASSERT_TRUE( CORE::WriteStringAsTextFile( file, "a=1" ) );

            CRecordingFileManagerHandler handler( true );
            CScopedHandler scope( &handler );
            ASSERT_TRUE( &handler == CORE::GetFileManagerHandler() );

            ASSERT_TRUE( CORE::ShowPathInFileManager( scratch.GetPath() ) );
            ASSERT_TRUE( 1 == handler.m_calls && scratch.GetPath() == handler.m_lastPath && !handler.m_lastIsFile );
            ASSERT_TRUE( CORE::ShowPathInFileManager( file ) );
            ASSERT_TRUE( 2 == handler.m_calls && file == handler.m_lastPath && handler.m_lastIsFile );

            // what the handler says is what the caller hears
            handler.m_result = false;
            ASSERT_FALSE( CORE::ShowPathInFileManager( scratch.GetPath() ) );
            ASSERT_TRUE( 3 == handler.m_calls );

            // refused before the handler sees it
            ASSERT_FALSE( CORE::ShowPathInFileManager( CORE::CString::Empty ) );
            ASSERT_FALSE( CORE::ShowPathInFileManager( scratch.GetPath() + "\n" ) );
            ASSERT_TRUE( 3 == handler.m_calls );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Test: A path that does not exist is refused when no handler decides, and the handler goes away again" )
        try
        {
            {
                CRecordingFileManagerHandler handler( true );
                CScopedHandler scope( &handler );
                ASSERT_TRUE( &handler == CORE::GetFileManagerHandler() );
            }
            ASSERT_TRUE( GUCEF_NULL == CORE::GetFileManagerHandler() );
            ASSERT_FALSE( CORE::ShowPathInFileManager( CORE::CombinePath( CORE::TempDir(), "gucef_no_such_folder_for_the_file_manager_test" ) ) );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/
