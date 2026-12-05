/*
 *  gucefAUTH_PluginsTestApp: Application for testing the gucefAUTH plugins and the glue libraries of the stores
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

#include <string.h>

#ifndef GUCEF_PLATFORM_H
#include "gucef_platform.h"
#define GUCEF_PLATFORM_H
#endif /* GUCEF_PLATFORM_H ? */

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_CORE_DVCPPOSWRAP_H
#include "DVCPPOSWRAP.h"
#define GUCEF_CORE_DVCPPOSWRAP_H
#endif /* GUCEF_CORE_DVCPPOSWRAP_H ? */

#ifndef GUCEF_CORE_DVCPPFILEUTILS_H
#include "dvcppfileutils.h"
#define GUCEF_CORE_DVCPPFILEUTILS_H
#endif /* GUCEF_CORE_DVCPPFILEUTILS_H ? */

#ifndef GUCEF_PLUGINGLUE_STEAM_H
#include "pluginglueSTEAM.h"
#define GUCEF_PLUGINGLUE_STEAM_H
#endif /* GUCEF_PLUGINGLUE_STEAM_H ? */

#ifndef GUCEF_PLUGINGLUE_STEAM_TEXTUTILS_H
#include "pluginglueSTEAM_TextUtils.h"
#define GUCEF_PLUGINGLUE_STEAM_TEXTUTILS_H
#endif /* GUCEF_PLUGINGLUE_STEAM_TEXTUTILS_H ? */

#ifndef GUCEF_TEST_FRAMEWORK_H
#include "gucef_test_framework.h"
#define GUCEF_TEST_FRAMEWORK_H
#endif /* GUCEF_TEST_FRAMEWORK_H ? */

#include "TestFakeSteamHost.h"
#include "TestSteamGlue.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      MACROS                                                             //
//                                                                         //
//-------------------------------------------------------------------------*/

using namespace GUCEF;
using namespace GUCEF::AUTHPLUGIN::STEAM;

#define ERRORHERE       GUCEF_TESTFW_ERRORHERE
#define ASSERT_TRUE(t)  GUCEF_TESTFW_ASSERT_TRUE(t)
#define ASSERT_FALSE(t) GUCEF_TESTFW_ASSERT_FALSE(t)

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

static const CORE::CString ClientFolder = "/home/test/.steam/steam";
static const CORE::CString SecondLibrary = "/mnt/games/SteamLibrary";

/** The text of an appmanifest file */
static CORE::CString
MakeManifest( UInt32 appId, const CORE::CString& name, const CORE::CString& installDir, UInt32 flags, UInt64 buildId )
{
    return "\"AppState\"\n{\n"
           "\t\"appid\"\t\t\"" + CORE::UInt32ToString( appId ) + "\"\n"
           "\t\"Universe\"\t\t\"1\"\n"
           "\t\"name\"\t\t\"" + name + "\"\n"
           "\t\"StateFlags\"\t\t\"" + CORE::UInt32ToString( flags ) + "\"\n"
           "\t\"installdir\"\t\t\"" + installDir + "\"\n"
           "\t\"LastUpdated\"\t\t\"1700000000\"\n"
           "\t\"SizeOnDisk\"\t\t\"123456789\"\n"
           "\t\"buildid\"\t\t\"" + CORE::UInt64ToString( buildId ) + "\"\n"
           "\t\"TargetBuildID\"\t\t\"" + CORE::UInt64ToString( buildId + 1 ) + "\"\n"
           "}\n";
}

/** The text as the key values format has it in quotes: every backslash is written twice */
static CORE::CString
EscapeBackslashes( const CORE::CString& text )
{
    CORE::CString result;
    for ( const char* p = text.C_String(); '\0' != *p; ++p )
    {
        if ( '\\' == *p )
            result += "\\\\";
        else
            result += CORE::CString( p, 1 );
    }
    return result;
}

/** The text of a libraryfolders.vdf of the current layout */
static CORE::CString
MakeLibraryFolders( const CORE::CString::StringVector& paths, const CORE::CString& lineEnd )
{
    CORE::CString text = "\"libraryfolders\"" + lineEnd + "{" + lineEnd;
    for ( size_t i=0; i<paths.size(); ++i )
    {
        text += "\t\"" + CORE::UInt32ToString( (UInt32) i ) + "\"" + lineEnd + "\t{" + lineEnd;
        text += "\t\t\"path\"\t\t\"" + EscapeBackslashes( paths[ i ] ) + "\"" + lineEnd;
        text += "\t\t\"label\"\t\t\"\"" + lineEnd;
        text += "\t\t\"apps\"" + lineEnd + "\t\t{" + lineEnd + "\t\t\t\"228980\"\t\t\"123\"" + lineEnd + "\t\t}" + lineEnd;
        text += "\t}" + lineEnd;
    }
    return text + "}" + lineEnd;
}

/** A Linux machine with a client that has the folder, its own library and one more library */
static void
MakeClientWithLibraries( CFakeHostView& view )
{
    view.AddDir( ClientFolder + "/config" );
    view.AddDir( ClientFolder + "/steamapps" );
    view.AddDir( SecondLibrary + "/steamapps" );
    CORE::CString::StringVector paths;
    paths.push_back( ClientFolder );
    paths.push_back( SecondLibrary );
    view.AddFile( ClientFolder + "/steamapps/libraryfolders.vdf", MakeLibraryFolders( paths, "\n" ) );
}

/** Puts an app in a library of the fake machine: the manifest and the folder of the game */
static void
AddApp( CFakeHostView& view, const CORE::CString& library, UInt32 appId, const CORE::CString& name, const CORE::CString& installDir, UInt32 flags )
{
    view.AddFile( library + "/steamapps/" + CSteamAppManifest::MakeFileName( appId ), MakeManifest( appId, name, installDir, flags, 1000 + appId ) );
    view.AddDir( library + "/steamapps/common/" + installDir );
}

static CORE::CString
MakeTestDirectory( const CORE::CString& name )
{GUCEF_TRACE;

    CORE::CString dir = CORE::CombinePath( CORE::CombinePath( CORE::RelativePath( "$CURWORKDIR$" ), "authtemp" ), name );
    if ( CORE::DirExists( dir ) )
        CORE::DeleteDir( dir, true );
    return dir;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      TESTS                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

void
PerformSteamGlueTests( void )
{GUCEF_TRACE;

    GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "COMMENCING SteamGlue TESTS" );

    GUCEF_TESTFW_SUITE_SCOPE( "SteamGlue" );

    GUCEF_TESTFW_TESTCASE( "Test: Key values: CRLF line ends, escaped backslashes, unknown escapes, key case, a comment without a final line end, byte order mark with CRLF" )
        try
        {
            CSteamKeyValues kv;
            ASSERT_TRUE( kv.Parse( "\"A\"\r\n{\r\n\t\"path\"\t\"D:\\\\SteamLibrary\"\r\n\t\"k\" \"x\\qy\"\r\n\t\"Dup\" \"first\"\r\n\t\"dup\" \"second\"\r\n}// no line end after this" ) );
            const CSteamKeyValues::TIndex a = kv.FindChild( CSteamKeyValues::RootIndex, "a" );
            ASSERT_TRUE( CSteamKeyValues::NoIndex != a );
            ASSERT_TRUE( "D:\\SteamLibrary" == kv.GetChildValue( a, "PATH" ) );     // \\ is one backslash, the key is not case sensitive
            ASSERT_TRUE( "x\\qy" == kv.GetChildValue( a, "k" ) );                     // an escape that is not known stays as it was written
            ASSERT_TRUE( "first" == kv.GetChildValue( a, "DUP" ) );                   // the first of equal keys

            ASSERT_TRUE( kv.Parse( CORE::CString( "\xEF\xBB\xBF" ) + "\"B\"\r\n{\r\n\t\"x\"\t\t\"1\"\r\n}\r\n" ) );
            ASSERT_TRUE( "1" == kv.GetChildValue( kv.FindChild( CSteamKeyValues::RootIndex, "B" ), "x" ) );

            ASSERT_TRUE( kv.Parse( "// nothing but a comment" ) && 0 == kv.GetEntryCount() );
            ASSERT_TRUE( kv.Parse( CORE::CString( "\xEF\xBB\xBF" ) ) && 0 == kv.GetEntryCount() );
            ASSERT_TRUE( kv.Parse( "" ) && 0 == kv.GetEntryCount() );

            // text that is cut short or wrong is refused as a whole, what came before stays readable
            ASSERT_FALSE( kv.Parse( "\"A\" { \"k\" \"v\" \"open\" \"never closed" ) );
            ASSERT_TRUE( "v" == kv.GetChildValue( kv.FindChild( CSteamKeyValues::RootIndex, "A" ), "k" ) );
            ASSERT_FALSE( kv.Parse( "\"A\" { \"k\" \"v\" } }" ) );
            ASSERT_FALSE( kv.Parse( "\"A\" { \"k\" \"v\"" ) );
            ASSERT_FALSE( kv.Parse( "\"A\" {" ) );
            ASSERT_FALSE( kv.Parse( "\"key without a value\"" ) );
        }
        catch( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Test: libraryfolders.vdf: the current layout, the old layout, CRLF, byte order mark, escaped Windows paths and entries that are no library" )
        try
        {
            CORE::CString::StringVector folders;
            CORE::CString::StringVector paths;
            paths.push_back( "/home/test/.steam/steam" );
            paths.push_back( "/mnt/games/SteamLibrary" );
            paths.push_back( "/mnt/more games/Steam Library" );
            ASSERT_TRUE( CSteamLibraryScanner::ParseLibraryFolders( MakeLibraryFolders( paths, "\n" ), folders ) );
            ASSERT_TRUE( 3 == folders.size() && paths[ 2 ] == folders[ 2 ] );

            ASSERT_TRUE( CSteamLibraryScanner::ParseLibraryFolders( CORE::CString( "\xEF\xBB\xBF" ) + MakeLibraryFolders( paths, "\r\n" ), folders ) );
            ASSERT_TRUE( 3 == folders.size() && paths[ 0 ] == folders[ 0 ] );

            // old clients: the folders are values, and the block has statistics next to them that are not libraries
            ASSERT_TRUE( CSteamLibraryScanner::ParseLibraryFolders( "\"LibraryFolders\"\n{\n\t\"TimeNextStatsReport\"\t\t\"1700000000\"\n\t\"ContentStatsID\"\t\t\"-123456\"\n\t\"1\"\t\t\"D:\\\\Games\\\\SteamLibrary\"\n\t\"2\"\t\t\"E:\\\\Lib\"\n}\n", folders ) );
            ASSERT_TRUE( 2 == folders.size() && "D:\\Games\\SteamLibrary" == folders[ 0 ] && "E:\\Lib" == folders[ 1 ] );

            // a library without a path is left out
            ASSERT_TRUE( CSteamLibraryScanner::ParseLibraryFolders( "\"libraryfolders\" { \"0\" { \"label\" \"x\" } \"1\" { \"path\" \"/p\" } }", folders ) );
            ASSERT_TRUE( 1 == folders.size() && "/p" == folders[ 0 ] );

            // something else entirely
            ASSERT_FALSE( CSteamLibraryScanner::ParseLibraryFolders( "\"users\" { \"0\" { \"path\" \"/p\" } }", folders ) );
            ASSERT_TRUE( folders.empty() );
            ASSERT_FALSE( CSteamLibraryScanner::ParseLibraryFolders( "", folders ) );
            ASSERT_FALSE( CSteamLibraryScanner::ParseLibraryFolders( "garbage }}} {{{ \"", folders ) );

            // a file with too many libraries gives no more than the limit
            CORE::CString::StringVector many;
            for ( UInt32 i=0; i<CSteamLibraryScanner::MaxLibraries + 20; ++i )
                many.push_back( "/lib/" + CORE::UInt32ToString( i ) );
            ASSERT_TRUE( CSteamLibraryScanner::ParseLibraryFolders( MakeLibraryFolders( many, "\n" ), folders ) );
            ASSERT_TRUE( CSteamLibraryScanner::MaxLibraries == folders.size() );
        }
        catch( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Test: Library discovery: the client folder first, listed libraries, duplicates with other separators and case, drives that are not there" )
        try
        {
            {
                CFakeHostView view;
                MakeClientWithLibraries( view );
                CSteamLibraryScanner scanner( &view );
                CORE::CString::StringVector libraries;
                ASSERT_TRUE( scanner.GetLibraryFolders( ClientFolder, libraries ) );
                ASSERT_TRUE( 2 == libraries.size() && ClientFolder == libraries[ 0 ] && SecondLibrary == libraries[ 1 ] );
                ASSERT_FALSE( scanner.GetLibraryFolders( "", libraries ) && !libraries.empty() );
                ASSERT_FALSE( scanner.GetLibraryFolders( "/nowhere/Steam", libraries ) );
            }
            {
                // the same library twice with a trailing separator, one that is not connected, one that has no steamapps folder
                CFakeHostView view;
                view.AddDir( ClientFolder + "/steamapps" );
                view.AddDir( SecondLibrary + "/steamapps" );
                view.AddDir( "/mnt/empty" );
                CORE::CString::StringVector paths;
                paths.push_back( SecondLibrary + "/" );
                paths.push_back( SecondLibrary );
                paths.push_back( "/mnt/gone/SteamLibrary" );
                paths.push_back( "/mnt/empty" );
                view.AddFile( ClientFolder + "/steamapps/libraryfolders.vdf", MakeLibraryFolders( paths, "\r\n" ) );
                CSteamLibraryScanner scanner( &view );
                CORE::CString::StringVector libraries;
                ASSERT_TRUE( scanner.GetLibraryFolders( ClientFolder, libraries ) );
                ASSERT_TRUE( 2 == libraries.size() && ClientFolder == libraries[ 0 ] && SecondLibrary + "/" == libraries[ 1 ] );
            }
            {
                // Windows: separators and letter case do not make another library, and the file of the config folder counts too
                CFakeHostView view( STEAMHOST_WINDOWS, "C:/Users/test" );
                const CORE::CString client = "C:/Program Files (x86)/Steam";
                view.AddDir( client + "/steamapps" );
                view.AddDir( "D:\\SteamLibrary/steamapps" );
                view.AddDir( "E:\\More/steamapps" );
                CORE::CString::StringVector paths;
                paths.push_back( "C:\\Program Files (x86)\\Steam" );
                paths.push_back( "D:\\SteamLibrary" );
                view.AddFile( client + "/steamapps/libraryfolders.vdf", MakeLibraryFolders( paths, "\n" ) );
                CORE::CString::StringVector more;
                more.push_back( "D:\\SteamLibrary\\" );
                more.push_back( "E:\\More" );
                view.AddFile( client + "/config/libraryfolders.vdf", MakeLibraryFolders( more, "\n" ) );
                CSteamLibraryScanner scanner( &view );
                CORE::CString::StringVector libraries;
                ASSERT_TRUE( scanner.GetLibraryFolders( client, libraries ) );
                ASSERT_TRUE( 3 == libraries.size() && "E:\\More" == libraries[ 2 ] );
            }
        }
        catch( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Test: appmanifest files: apps are found by id and by install path in several libraries, and nothing leaves steamapps/common" )
        try
        {
            CFakeHostView view;
            MakeClientWithLibraries( view );
            AddApp( view, ClientFolder, 480, "Spacewar", "Spacewar", 4 );
            AddApp( view, SecondLibrary, 228980, "Common Redistributables", "Steamworks Shared", 4 );
            AddApp( view, SecondLibrary, 730, "Game Two", "Game Two", 4 );
            view.AddFile( SecondLibrary + "/steamapps/appmanifest_x.acf", "garbage" );
            view.AddFile( SecondLibrary + "/steamapps/appmanifest_5.txt", MakeManifest( 5, "Not a manifest", "x", 4, 1 ) );
            view.AddFile( SecondLibrary + "/steamapps/libraryfolders.vdf", "\"libraryfolders\" {}" );
            // a manifest whose id is not the one of its file name, and one that wants out of the library
            view.AddFile( SecondLibrary + "/steamapps/appmanifest_100.acf", MakeManifest( 200, "Liar", "Liar", 4, 1 ) );
            AddApp( view, SecondLibrary, 666, "Escape", "../../etc", 4 );
            view.AddFile( SecondLibrary + "/steamapps/appmanifest_667.acf", MakeManifest( 667, "Escape2", "a/b", 4, 1 ) );

            CSteamLibraryScanner scanner( &view );
            CSteamAppManifest manifest;
            ASSERT_TRUE( scanner.FindApp( ClientFolder, 480, manifest ) );
            ASSERT_TRUE( 480 == manifest.appId && "Spacewar" == manifest.name && ClientFolder == manifest.libraryFolder );
            ASSERT_TRUE( ClientFolder + "/steamapps/common/Spacewar" == manifest.GetInstallPath() );
            ASSERT_TRUE( 1480 == manifest.buildId && 1481 == manifest.targetBuildId && 1700000000ULL == manifest.lastUpdated && 123456789ULL == manifest.sizeOnDisk );
            ASSERT_TRUE( scanner.FindApp( ClientFolder, 228980, manifest ) );
            ASSERT_TRUE( SecondLibrary == manifest.libraryFolder && SecondLibrary + "/steamapps/common/Steamworks Shared" == manifest.GetInstallPath() );
            ASSERT_FALSE( scanner.FindApp( ClientFolder, 12345, manifest ) );
            ASSERT_FALSE( scanner.FindApp( ClientFolder, 0, manifest ) );
            ASSERT_FALSE( scanner.FindApp( ClientFolder, 100, manifest ) );

            ASSERT_TRUE( scanner.FindApp( ClientFolder, 666, manifest ) );
            ASSERT_TRUE( manifest.installDir.IsNULLOrEmpty() && manifest.GetInstallPath().IsNULLOrEmpty() );
            ASSERT_TRUE( scanner.FindApp( ClientFolder, 667, manifest ) );
            ASSERT_TRUE( manifest.installDir.IsNULLOrEmpty() && manifest.GetInstallPath().IsNULLOrEmpty() );

            // by the folder of the game: the folder itself and anything below it, not a folder that only starts the same
            ASSERT_TRUE( scanner.FindAppByInstallPath( ClientFolder, SecondLibrary + "/steamapps/common/Game Two", manifest ) && 730 == manifest.appId );
            ASSERT_TRUE( scanner.FindAppByInstallPath( ClientFolder, SecondLibrary + "/steamapps/common/Game Two/bin/x64", manifest ) && 730 == manifest.appId );
            ASSERT_TRUE( scanner.FindAppByInstallPath( ClientFolder, SecondLibrary + "/steamapps/common/Game Two/", manifest ) && 730 == manifest.appId );
            ASSERT_FALSE( scanner.FindAppByInstallPath( ClientFolder, SecondLibrary + "/steamapps/common/Game Two Deluxe", manifest ) );
            ASSERT_FALSE( scanner.FindAppByInstallPath( ClientFolder, SecondLibrary + "/steamapps/common", manifest ) );
            ASSERT_FALSE( scanner.FindAppByInstallPath( ClientFolder, "", manifest ) );

            TSteamAppManifestVector all;
            scanner.GetInstalledApps( ClientFolder, all );
            ASSERT_TRUE( 5 == all.size() );      // 480, 228980, 730, 666 and 667; the others are no manifests or not readable ones

            UInt32 id = 0;
            ASSERT_TRUE( CSteamAppManifest::ParseFileName( "appmanifest_480.acf", id ) && 480 == id );
            ASSERT_TRUE( CSteamAppManifest::ParseFileName( "AppManifest_4294967295.ACF", id ) && 4294967295U == id );
            ASSERT_FALSE( CSteamAppManifest::ParseFileName( "appmanifest_.acf", id ) );
            ASSERT_FALSE( CSteamAppManifest::ParseFileName( "appmanifest_0.acf", id ) );
            ASSERT_FALSE( CSteamAppManifest::ParseFileName( "appmanifest_4294967296.acf", id ) );
            ASSERT_FALSE( CSteamAppManifest::ParseFileName( "appmanifest_12a.acf", id ) );
            ASSERT_FALSE( CSteamAppManifest::ParseFileName( "appmanifest_12.acf.bak", id ) );
            ASSERT_FALSE( CSteamAppManifest::ParseFileName( "libraryfolders.vdf", id ) );
            ASSERT_TRUE( "appmanifest_480.acf" == CSteamAppManifest::MakeFileName( 480 ) );
        }
        catch( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Test: appmanifest StateFlags give the state of the app, and a manifest that is wrong gives less, never an error" )
        try
        {
            struct SCase { UInt32 flags; TSteamAppState state; };
            const SCase cases[] =
            {
                { 4, STEAMAPPSTATE_INSTALLED }, { 4 | 64, STEAMAPPSTATE_INSTALLED }, { 4 | 2, STEAMAPPSTATE_UPDATE_REQUIRED },
                { 4 | 1024, STEAMAPPSTATE_UPDATING }, { 4 | 256, STEAMAPPSTATE_UPDATING }, { 4 | 512, STEAMAPPSTATE_UPDATING },
                { 4 | 1048576, STEAMAPPSTATE_UPDATING }, { 4 | 2 | 1024, STEAMAPPSTATE_UPDATING },
                { 2, STEAMAPPSTATE_INSTALLING }, { 1024, STEAMAPPSTATE_INSTALLING }, { 2 | 1048576, STEAMAPPSTATE_INSTALLING },
                { 0, STEAMAPPSTATE_NOT_INSTALLED }, { 1, STEAMAPPSTATE_NOT_INSTALLED },
                { 4 | 32, STEAMAPPSTATE_BROKEN }, { 4 | 128, STEAMAPPSTATE_BROKEN }, { 32, STEAMAPPSTATE_BROKEN },
                { 2048 | 4, STEAMAPPSTATE_UNINSTALLING }, { 2048, STEAMAPPSTATE_UNINSTALLING },
                { 8, STEAMAPPSTATE_UNKNOWN }, { 16, STEAMAPPSTATE_UNKNOWN }
            };
            for ( size_t i=0; i<sizeof( cases ) / sizeof( cases[ 0 ] ); ++i )
            {
                CSteamAppManifest manifest;
                ASSERT_TRUE( manifest.Parse( MakeManifest( 480, "x", "x", cases[ i ].flags, 1 ) ) );
                ASSERT_TRUE( cases[ i ].flags == manifest.stateFlags );
                ASSERT_TRUE( cases[ i ].state == manifest.GetState() );
                ASSERT_TRUE( ( 0 != ( cases[ i ].flags & 64 ) ) == manifest.IsRunningFlagSet() );
            }

            CSteamAppManifest manifest;
            ASSERT_FALSE( manifest.Parse( "" ) );
            ASSERT_FALSE( manifest.Parse( "\"users\" { \"appid\" \"5\" }" ) );
            ASSERT_FALSE( manifest.Parse( "\"AppState\" { \"name\" \"no id\" }" ) );
            ASSERT_FALSE( manifest.Parse( "\"AppState\" { \"appid\" \"abc\" }" ) );
            ASSERT_FALSE( manifest.Parse( "\"AppState\" { \"appid\" \"0\" }" ) );
            ASSERT_FALSE( manifest.Parse( "\"AppState\" { \"appid\" \"4294967296\" }" ) );
            ASSERT_TRUE( 0 == manifest.appId && manifest.name.IsNULLOrEmpty() );

            // numbers that do not fit are zero, control characters of the name are gone, text cut short gives what was read
            ASSERT_TRUE( manifest.Parse( "\"AppState\" { \"appid\" \"5\" \"StateFlags\" \"99999999999\" \"buildid\" \"18446744073709551616\" \"SizeOnDisk\" \"-1\" \"name\" \"A\\tB\\nC\" \"installdir\" \"x\" " ) );
            ASSERT_TRUE( 5 == manifest.appId && 0 == manifest.stateFlags && 0 == manifest.buildId && 0 == manifest.sizeOnDisk );
            ASSERT_TRUE( "ABC" == manifest.name && "x" == manifest.installDir );
            ASSERT_TRUE( STEAMAPPSTATE_NOT_INSTALLED == manifest.GetState() );

            // the library of a manifest survives its own parsing and Clear() takes it away again
            manifest.Clear();
            manifest.libraryFolder = "/lib";
            ASSERT_TRUE( manifest.Parse( MakeManifest( 7, "n", "d", 4, 1 ) ) && "/lib" == manifest.libraryFolder && "/lib/steamapps/common/d" == manifest.GetInstallPath() );
            manifest.Clear();
            ASSERT_TRUE( manifest.libraryFolder.IsNULLOrEmpty() && 0 == manifest.appId );
        }
        catch( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Test: Launched by Steam: SteamAppId and SteamGameId of the environment, and steam_appid.txt next to the game" )
        try
        {
            CSteamLaunchInfo info;
            {
                CFakeHostView view;
                CSteamLaunchDetector detector( &view );
                ASSERT_FALSE( detector.Detect( "/games/x", info ) );
                ASSERT_TRUE( !info.launchedBySteam && STEAMLAUNCH_NONE == info.source && 0 == info.appId );

                view.env[ "SteamAppId" ] = "228980";
                ASSERT_TRUE( detector.Detect( "", info ) );
                ASSERT_TRUE( info.launchedBySteam && STEAMLAUNCH_ENVIRONMENT == info.source && 228980 == info.appId && 0 == info.gameId );

                view.env[ "SteamGameId" ] = "  228980\r\n";
                ASSERT_TRUE( detector.Detect( "", info ) && info.launchedBySteam && 228980 == info.appId && 228980 == info.gameId );
            }
            {
                CFakeHostView view;
                CSteamLaunchDetector detector( &view );
                view.env[ "SteamGameId" ] = "730";
                ASSERT_TRUE( detector.Detect( "", info ) && info.launchedBySteam && 730 == info.appId && 730 == info.gameId );
                // a game id wider than 32 bits (a shortcut or a mod) is not an app id
                view.env[ "SteamGameId" ] = "12345678901234567";
                ASSERT_TRUE( detector.Detect( "", info ) && info.launchedBySteam && 0 == info.appId && 12345678901234567ULL == info.gameId );
            }
            {
                CFakeHostView view;
                CSteamLaunchDetector detector( &view );
                const char* wrong[] = { "abc", "-5", "12 34", "0", "", "1e3", "99999999999999999999999", "0x10" };
                for ( size_t i=0; i<sizeof( wrong ) / sizeof( wrong[ 0 ] ); ++i )
                {
                    view.env[ "SteamAppId" ] = wrong[ i ];
                    view.env[ "SteamGameId" ] = wrong[ i ];
                    ASSERT_FALSE( detector.Detect( "", info ) );
                    ASSERT_FALSE( info.launchedBySteam );
                }
            }
            {
                // the file says which app this is, and does not say that Steam started it
                CFakeHostView view;
                CSteamLaunchDetector detector( &view );
                view.AddFile( "/games/x/steam_appid.txt", "480\r\n" );
                ASSERT_TRUE( detector.Detect( "/games/x", info ) );
                ASSERT_TRUE( !info.launchedBySteam && STEAMLAUNCH_APPIDFILE == info.source && 480 == info.appId );
                ASSERT_FALSE( detector.Detect( "/games/y", info ) );
                ASSERT_FALSE( detector.Detect( "", info ) );
                view.AddFile( "/games/z/steam_appid.txt", "not a number" );
                ASSERT_FALSE( detector.Detect( "/games/z", info ) );
                // the environment wins over the file
                view.env[ "SteamAppId" ] = "730";
                ASSERT_TRUE( detector.Detect( "/games/x", info ) && info.launchedBySteam && STEAMLAUNCH_ENVIRONMENT == info.source && 730 == info.appId );
            }
        }
        catch( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Test: Steam Deck markers: environment, os-release and board data, and Linux machines that are no Deck" )
        try
        {
            CSteamDeckInfo info;
            {
                CFakeHostView view;
                CSteamDeckDetector detector( &view );
                ASSERT_FALSE( detector.Detect( info ) );
                ASSERT_TRUE( !info.IsSteamDeck() && !info.IsSteamOs() && !info.IsGameMode() );

                view.env[ "SteamDeck" ] = "1";
                ASSERT_TRUE( detector.Detect( info ) && info.IsSteamDeck() && info.steamDeckVariable && !info.IsGameMode() );
                view.env[ "SteamGamepadUI" ] = "1";
                ASSERT_TRUE( detector.Detect( info ) && info.IsGameMode() );
                view.env[ "SteamDeck" ] = "0";
                view.env.erase( "SteamGamepadUI" );
                ASSERT_FALSE( detector.Detect( info ) );
            }
            {
                CFakeHostView view;
                CSteamDeckDetector detector( &view );
                view.env[ "SteamOS" ] = "1";
                ASSERT_TRUE( detector.Detect( info ) && info.IsSteamOs() && !info.IsSteamDeck() );
            }
            {
                CFakeHostView view;
                CSteamDeckDetector detector( &view );
                view.AddFile( "/sys/devices/virtual/dmi/id/board_vendor", "Valve\n" );
                view.AddFile( "/sys/devices/virtual/dmi/id/board_name", "Jupiter\n" );
                ASSERT_TRUE( detector.Detect( info ) && info.IsSteamDeck() && info.boardVendorValve && "Jupiter" == info.boardName && !info.steamDeckVariable );
                view.AddFile( "/sys/devices/virtual/dmi/id/board_name", "Galileo\n" );
                ASSERT_TRUE( detector.Detect( info ) && info.IsSteamDeck() && "Galileo" == info.boardName );
                // the vendor makes other boards too
                view.AddFile( "/sys/devices/virtual/dmi/id/board_name", "Index\n" );
                ASSERT_FALSE( detector.Detect( info ) );
                ASSERT_FALSE( info.IsSteamDeck() );
                // the right board of another vendor is no Deck
                view.AddFile( "/sys/devices/virtual/dmi/id/board_vendor", "ASUSTeK\n" );
                view.AddFile( "/sys/devices/virtual/dmi/id/board_name", "Jupiter\n" );
                ASSERT_FALSE( detector.Detect( info ) );
            }
            {
                CFakeHostView view;
                CSteamDeckDetector detector( &view );
                view.AddFile( "/etc/os-release", "NAME=\"SteamOS\"\nID=steamos\nVARIANT_ID=steamdeck\nBUILD_ID=20240101.1\n" );
                ASSERT_TRUE( detector.Detect( info ) && info.IsSteamOs() && info.osReleaseSteamOs && !info.IsSteamDeck() );
                view.AddFile( "/etc/os-release", "ID='steamos'\r\n" );
                ASSERT_TRUE( detector.Detect( info ) && info.osReleaseSteamOs );
                view.AddFile( "/etc/os-release", "NAME=Arch Linux\nID=arch\nID_LIKE=steamos\n" );
                ASSERT_FALSE( detector.Detect( info ) );
                view.AddFile( "/etc/os-release", "SOMETHING_ID=steamos\n" );
                ASSERT_FALSE( detector.Detect( info ) );
                view.AddFile( "/etc/os-release", "NAME=x\nVARIANT_ID=\"steamdeck\"" );
                ASSERT_TRUE( detector.Detect( info ) && info.osReleaseSteamOs );
            }
            {
                // only Linux has Decks
                CFakeHostView windows( STEAMHOST_WINDOWS, "C:/Users/test" );
                windows.env[ "SteamDeck" ] = "1";
                CFakeHostView mac( STEAMHOST_MACOS, "/Users/test" );
                mac.env[ "SteamDeck" ] = "1";
                ASSERT_FALSE( CSteamDeckDetector( &windows ).Detect( info ) );
                ASSERT_FALSE( CSteamDeckDetector( &mac ).Detect( info ) );
                ASSERT_TRUE( !info.steamDeckVariable );
            }
        }
        catch( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Test: Steam app status: installed, updating, running and broken apps from the manifest, the registry of the client and the environment" )
        try
        {
            CSteamAppStatus status;
            {
                CFakeHostView view;
                MakeClientWithLibraries( view );
                AddApp( view, ClientFolder, 480, "Spacewar", "Spacewar", 4 );
                CSteamAppDetector detector( &view );
                ASSERT_TRUE( detector.Detect( 480, "", status ) );
                ASSERT_TRUE( status.installed && !status.running && !status.launchedBySteam && "480" == status.appId && "Spacewar" == status.name );
                ASSERT_TRUE( STEAMAPPSTATE_INSTALLED == status.state && 1480 == status.buildId );
                ASSERT_TRUE( ClientFolder + "/steamapps/common/Spacewar" == status.installPath && ClientFolder == status.libraryFolder );

                // by the folder of the game, without an id
                ASSERT_TRUE( detector.Detect( 0, ClientFolder + "/steamapps/common/Spacewar", status ) && "480" == status.appId && status.installed );

                // not known to Steam
                ASSERT_FALSE( detector.Detect( 12345, "", status ) );
                ASSERT_TRUE( !status.installed && !status.running && "12345" == status.appId && STEAMAPPSTATE_NOT_INSTALLED == status.state );
                ASSERT_FALSE( detector.Detect( 0, "/somewhere/else", status ) );
                ASSERT_FALSE( detector.Detect( 0, "", status ) );
            }
            {
                // the client marks the app as running: in the manifest, in registry.vdf
                CFakeHostView view;
                MakeClientWithLibraries( view );
                AddApp( view, SecondLibrary, 730, "Game Two", "Game Two", 4 | 64 );
                CSteamAppDetector detector( &view );
                ASSERT_TRUE( detector.Detect( 730, "", status ) && status.installed && status.running );

                AddApp( view, SecondLibrary, 730, "Game Two", "Game Two", 4 );
                ASSERT_TRUE( detector.Detect( 730, "", status ) && status.installed && !status.running );
                view.AddFile( "/home/test/.steam/registry.vdf", "\"Registry\"\n{\n\t\"HKCU\"\n\t{\n\t\t\"Software\"\n\t\t{\n\t\t\t\"Valve\"\n\t\t\t{\n\t\t\t\t\"Steam\"\n\t\t\t\t{\n\t\t\t\t\t\"apps\"\n\t\t\t\t\t{\n\t\t\t\t\t\t\"730\"\n\t\t\t\t\t\t{\n\t\t\t\t\t\t\t\"Running\"\t\t\"1\"\n\t\t\t\t\t\t}\n\t\t\t\t\t\t\"480\"\n\t\t\t\t\t\t{\n\t\t\t\t\t\t\t\"Running\"\t\t\"0\"\n\t\t\t\t\t\t}\n\t\t\t\t\t}\n\t\t\t\t}\n\t\t\t}\n\t\t}\n\t}\n}\n" );
                ASSERT_TRUE( detector.Detect( 730, "", status ) && status.running );
                AddApp( view, SecondLibrary, 480, "Spacewar", "Spacewar", 4 );
                ASSERT_TRUE( detector.Detect( 480, "", status ) && status.installed && !status.running );
            }
            {
                // Windows: the registry of the user says it
                CFakeHostView view( STEAMHOST_WINDOWS, "C:/Users/test" );
                const CORE::CString client = "C:/Program Files (x86)/Steam";
                view.registryStrings[ "Software\\Valve\\Steam|SteamPath" ] = client;
                view.AddDir( client + "/config" );
                view.AddDir( client + "/steamapps" );
                AddApp( view, client, 480, "Spacewar", "Spacewar", 4 );
                CSteamAppDetector detector( &view );
                ASSERT_TRUE( detector.Detect( 480, "", status ) && status.installed && !status.running );
                view.registryDwords[ "Software\\Valve\\Steam\\Apps\\480|Running" ] = "1";
                ASSERT_TRUE( detector.Detect( 480, "", status ) && status.running );
                view.registryDwords[ "Software\\Valve\\Steam\\Apps\\480|Running" ] = "0";
                ASSERT_TRUE( detector.Detect( 480, "", status ) && !status.running );
            }
            {
                // updating, not installed yet, broken, folder gone
                CFakeHostView view;
                MakeClientWithLibraries( view );
                AddApp( view, ClientFolder, 1, "Updating", "Updating", 4 | 1024 );
                AddApp( view, ClientFolder, 2, "Installing", "Installing", 2 | 1048576 );
                AddApp( view, ClientFolder, 3, "Broken", "Broken", 4 | 32 );
                view.AddFile( ClientFolder + "/steamapps/appmanifest_4.acf", MakeManifest( 4, "Gone", "Gone", 4, 1 ) );
                CSteamAppDetector detector( &view );
                ASSERT_TRUE( detector.Detect( 1, "", status ) && status.installed && STEAMAPPSTATE_UPDATING == status.state );
                ASSERT_TRUE( detector.Detect( 2, "", status ) && !status.installed && STEAMAPPSTATE_INSTALLING == status.state );
                ASSERT_TRUE( detector.Detect( 3, "", status ) && !status.installed && STEAMAPPSTATE_BROKEN == status.state );
                ASSERT_TRUE( detector.Detect( 4, "", status ) && !status.installed );
            }
            {
                // Steam started this process: it is the app, running, also when the files of the client say nothing
                CFakeHostView view;
                view.env[ "SteamAppId" ] = "480";
                CSteamAppDetector detector( &view );
                ASSERT_TRUE( detector.Detect( 0, "/games/spacewar", status ) );
                ASSERT_TRUE( status.launchedBySteam && status.installed && status.running && "480" == status.appId && "/games/spacewar" == status.installPath );
                ASSERT_TRUE( STEAMAPPSTATE_UNKNOWN == status.state );
                // another app than the one that started this process is not running because of it
                ASSERT_TRUE( detector.Detect( 730, "", status ) && status.launchedBySteam && !status.running );

                CFakeHostView clientView;
                MakeClientWithLibraries( clientView );
                AddApp( clientView, ClientFolder, 480, "Spacewar", "Spacewar", 4 );
                clientView.env[ "SteamAppId" ] = "480";
                CSteamAppDetector clientDetector( &clientView );
                ASSERT_TRUE( clientDetector.Detect( 0, "", status ) && status.installed && status.running && STEAMAPPSTATE_INSTALLED == status.state );
            }
        }
        catch( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Test: The Windows client folder comes from the machine registry (32 bit view) next to the registry of the user and the program files folders" )
        try
        {
            CFakeHostView view( STEAMHOST_WINDOWS, "C:/Users/test" );
            CSteamLocalDetector detector( &view );
            CORE::CString::StringVector folders;
            detector.GetCandidateInstallFolders( folders );
            ASSERT_TRUE( folders.empty() );

            view.machineRegistryStrings[ "SOFTWARE\\Valve\\Steam|InstallPath" ] = "D:/Steam";
            view.env[ "ProgramFiles(x86)" ] = "C:/Program Files (x86)";
            detector.GetCandidateInstallFolders( folders );
            ASSERT_TRUE( 2 == folders.size() && "D:/Steam" == folders[ 0 ] && "C:/Program Files (x86)/Steam" == folders[ 1 ] );

            view.registryStrings[ "Software\\Valve\\Steam|SteamPath" ] = "E:/Games/Steam";
            detector.GetCandidateInstallFolders( folders );
            ASSERT_TRUE( 3 == folders.size() && "E:/Games/Steam" == folders[ 0 ] && "D:/Steam" == folders[ 1 ] );

            // the key of the machine alone finds the client
            view.registryStrings.clear();
            view.AddDir( "D:/Steam/config" );
            CSteamLocalInfo info;
            ASSERT_TRUE( detector.Detect( info ) && info.installed && "D:/Steam" == info.installPath );

            // the other platforms have no machine registry
            CFakeHostView linuxView;
            linuxView.machineRegistryStrings[ "SOFTWARE\\Valve\\Steam|InstallPath" ] = "D:/Steam";
            CORE::CString::StringVector linuxFolders;
            CSteamLocalDetector( &linuxView ).GetCandidateInstallFolders( linuxFolders );
            ASSERT_TRUE( 3 == linuxFolders.size() && "/home/test/.steam/steam" == linuxFolders[ 0 ] );
        }
        catch( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Test: The view of the real machine lists folders (without . and ..), refuses missing ones and has a machine registry on Windows only" )
        try
        {
            const CORE::CString dir = MakeTestDirectory( "steamglue_list" );
            ASSERT_TRUE( CORE::CreateDirs( dir + "/steamapps/common" ) );
            ASSERT_TRUE( CORE::WriteStringAsTextFile( dir + "/steamapps/appmanifest_480.acf", MakeManifest( 480, "Spacewar", "Spacewar", 4, 1 ) ) );
            ASSERT_TRUE( CORE::WriteStringAsTextFile( dir + "/steamapps/libraryfolders.vdf", "\"libraryfolders\" {}" ) );

            const CSystemSteamHostView& view = CSystemSteamHostView::Instance();
            CORE::CString::StringVector names;
            ASSERT_TRUE( view.ListDirectory( dir + "/steamapps", names ) );
            ASSERT_TRUE( 3 == names.size() );
            bool hasManifest = false, hasCommon = false, hasDots = false;
            for ( size_t i=0; i<names.size(); ++i )
            {
                hasManifest = hasManifest || "appmanifest_480.acf" == names[ i ];
                hasCommon = hasCommon || "common" == names[ i ];
                hasDots = hasDots || "." == names[ i ] || ".." == names[ i ];
            }
            ASSERT_TRUE( hasManifest && hasCommon && !hasDots );
            ASSERT_FALSE( view.ListDirectory( dir + "/nothing", names ) );
            ASSERT_TRUE( names.empty() );
            ASSERT_FALSE( view.ListDirectory( "", names ) );
            ASSERT_FALSE( view.ListDirectory( dir + "/steamapps/libraryfolders.vdf", names ) );     // a file is no folder

            // the real machine is read through the scanner with the same result as the fake machine
            CSteamLibraryScanner scanner( &view );
            CSteamAppManifest manifest;
            ASSERT_TRUE( scanner.FindApp( dir, 480, manifest ) && "Spacewar" == manifest.name );
            TSteamAppManifestVector all;
            scanner.GetInstalledApps( dir, all );
            ASSERT_TRUE( 1 == all.size() );

            CORE::CString value;
            if ( STEAMHOST_WINDOWS != view.GetPlatform() )
                ASSERT_FALSE( view.ReadMachineRegistryString( "SOFTWARE\\Valve\\Steam", "InstallPath", value ) );
            CORE::DeleteDir( dir, true );
        }
        catch( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/
