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

#include "Launcher_CLauncherCommandLine.h"
#include "TestLauncherCommandLine.h"

using namespace GUCEF;

#define ERRORHERE       GUCEF_TESTFW_ERRORHERE
#define ASSERT_TRUE(t)  GUCEF_TESTFW_ASSERT_TRUE(t)
#define ASSERT_FALSE(t) GUCEF_TESTFW_ASSERT_FALSE(t)


static CORE::CString::StringVector
Args( const char* a0 = GUCEF_NULL, const char* a1 = GUCEF_NULL, const char* a2 = GUCEF_NULL, const char* a3 = GUCEF_NULL, const char* a4 = GUCEF_NULL, const char* a5 = GUCEF_NULL )
{
    CORE::CString::StringVector v;
    const char* all[] = { a0, a1, a2, a3, a4, a5 };
    for ( int i=0; i<6; ++i )
        if ( GUCEF_NULL != all[ i ] )
            v.push_back( all[ i ] );
    return v;
}

void
PerformLauncherCommandLineTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( "Launcher.LauncherCommandLine" );

    GUCEF_TESTFW_TESTCASE( "CommandLine: an empty command line is accepted and has no mode" )
    try
    {
        LAUNCHER::CLauncherCommandLine line;
        CORE::CString error;
        ASSERT_TRUE( line.Parse( CORE::CString::StringVector(), error ) );
        ASSERT_FALSE( line.IsShot() || line.GetPlay() || line.IsApplySelfUpdate() || line.GetHelp() || line.GetNoGuiUpdate() || line.GetConsole() || line.HasSize() );
        ASSERT_TRUE( line.GetMinimalLogLevel() < 0 && line.ToArguments().empty() );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "CommandLine: every option is read" )
    try
    {
        LAUNCHER::CLauncherCommandLine line;
        CORE::CString error;
        CORE::CString::StringVector arguments;
        arguments.push_back( "--config" ); arguments.push_back( "/tmp/a b/Launcher.json" );
        arguments.push_back( "--bootstrap" ); arguments.push_back( "boot.ini" );
        arguments.push_back( "--log" ); arguments.push_back( "l.txt" );
        arguments.push_back( "--console" );
        arguments.push_back( "--language" ); arguments.push_back( "de" );
        arguments.push_back( "--size" ); arguments.push_back( "3440x1440" );
        arguments.push_back( "--shot" ); arguments.push_back( "downloading" ); arguments.push_back( "out.png" );
        arguments.push_back( "--product" ); arguments.push_back( "mygame" );
        arguments.push_back( "--play" );
        arguments.push_back( "--no-gui-update" );
        ASSERT_TRUE( line.Parse( arguments, error ) );
        ASSERT_TRUE( line.GetConfigPath() == "/tmp/a b/Launcher.json" && line.GetBootstrapConfigPath() == "boot.ini" && line.GetLogFile() == "l.txt" );
        ASSERT_TRUE( line.GetConsole() && line.GetLanguage() == "de" && line.HasSize() && 3440 == line.GetWidth() && 1440 == line.GetHeight() );
        ASSERT_TRUE( line.IsShot() && line.GetShotState() == "downloading" && line.GetShotFile() == "out.png" );
        ASSERT_TRUE( line.GetProductId() == "mygame" && line.GetPlay() && line.GetNoGuiUpdate() && !line.IsApplySelfUpdate() );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "CommandLine: the helper of the self update, with the key=value forms it is started with" )
    try
    {
        LAUNCHER::CLauncherCommandLine line;
        CORE::CString error;
        ASSERT_TRUE( line.Parse( Args( "--apply-self-update", "launcher", "configPath=/x/Launcher.json", "bootstrapConfigPath=/x/b.ini", "logFile=/x/h.txt" ), error ) );
        ASSERT_TRUE( line.IsApplySelfUpdate() && line.GetSelfUpdateTarget() == "launcher" );
        ASSERT_TRUE( line.GetConfigPath() == "/x/Launcher.json" && line.GetBootstrapConfigPath() == "/x/b.ini" && line.GetLogFile() == "/x/h.txt" );
        ASSERT_TRUE( line.Parse( Args( "minimalLogLevel=3" ), error ) && 3 == line.GetMinimalLogLevel() );
        // the helper is a mode of its own
        LAUNCHER::CLauncherCommandLine other;
        ASSERT_FALSE( other.Parse( Args( "--apply-self-update", "launcher", "--play", "--product", "x" ), error ) );
        ASSERT_FALSE( error.IsNULLOrEmpty() );
        ASSERT_FALSE( other.Parse( Args( "--apply-self-update", "launcher", "--shot", "loading", "a.png" ), error ) );
        ASSERT_FALSE( other.Parse( Args( "--apply-self-update" ), error ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "CommandLine: a refused command line says why and changes nothing" )
    try
    {
        LAUNCHER::CLauncherCommandLine line;
        CORE::CString error;
        ASSERT_TRUE( line.Parse( Args( "--product", "first" ), error ) );
        const LAUNCHER::CLauncherCommandLine before( line );

        ASSERT_FALSE( line.Parse( Args( "--product", "second", "--bogus" ), error ) );
        ASSERT_TRUE( error.HasSubstr( "--bogus" ) >= 0 && line == before );
        ASSERT_FALSE( line.Parse( Args( "--config" ), error ) );                                         // no value
        ASSERT_FALSE( line.Parse( Args( "--config", "--console" ), error ) );                            // the value looks like an option
        ASSERT_FALSE( line.Parse( Args( "--play" ), error ) );                                           // without a product
        ASSERT_FALSE( line.Parse( Args( "--shot", "nonsense", "a.png" ), error ) );                      // unknown state
        ASSERT_TRUE( error.HasSubstr( "nonsense" ) >= 0 && error.HasSubstr( "loading" ) >= 0 );
        ASSERT_FALSE( line.Parse( Args( "--shot", "loading" ), error ) );                                // no file
        ASSERT_FALSE( line.Parse( Args( "--shot", "loading", "--console" ), error ) );
        ASSERT_FALSE( line.Parse( Args( "--size", "1280" ), error ) );
        ASSERT_FALSE( line.Parse( Args( "--size", "0x720" ), error ) );
        ASSERT_FALSE( line.Parse( Args( "--size", "99999x720" ), error ) );
        ASSERT_FALSE( line.Parse( Args( "--size", "12ax720" ), error ) );
        ASSERT_FALSE( line.Parse( Args( "stray" ), error ) );
        ASSERT_FALSE( line.Parse( Args( "unknownKey=1" ), error ) );
        ASSERT_FALSE( line.Parse( Args( "minimalLogLevel=-4" ), error ) );
        ASSERT_TRUE( line == before );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "CommandLine: the twelve shot states are the states of the design" )
    try
    {
        const CORE::CString::StringVector& states = LAUNCHER::CLauncherCommandLine::GetShotStates();
        ASSERT_TRUE( 12 == states.size() );
        static const char* const expected[] = { "loading", "product-list", "update-available", "downloading", "applying", "ready", "running", "failed", "offline", "store-managed", "news-present", "news-absent" };
        for ( UInt32 i=0; i<12; ++i )
        {
            ASSERT_TRUE( states[ i ] == expected[ i ] );
            ASSERT_TRUE( LAUNCHER::CLauncherCommandLine::IsKnownShotState( expected[ i ] ) );
            LAUNCHER::CLauncherCommandLine line;
            CORE::CString error;
            ASSERT_TRUE( line.Parse( Args( "--shot", expected[ i ], "x.png" ), error ) && line.IsShot() );
        }
        ASSERT_FALSE( LAUNCHER::CLauncherCommandLine::IsKnownShotState( "" ) || LAUNCHER::CLauncherCommandLine::IsKnownShotState( "Loading" ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "CommandLine: the arguments round trip, for the forward to the running instance and the helper" )
    try
    {
        LAUNCHER::CLauncherCommandLine line;
        CORE::CString error;
        CORE::CString::StringVector arguments;
        arguments.push_back( "--config" ); arguments.push_back( "C:\\Program Files\\x y\\Launcher.json" );
        arguments.push_back( "--product" ); arguments.push_back( "mygame" ); arguments.push_back( "--play" );
        arguments.push_back( "--size" ); arguments.push_back( "800x600" );
        arguments.push_back( "--no-gui-update" ); arguments.push_back( "--console" ); arguments.push_back( "--language" ); arguments.push_back( "pt-BR" );
        arguments.push_back( "minimalLogLevel=2" );
        ASSERT_TRUE( line.Parse( arguments, error ) );
        LAUNCHER::CLauncherCommandLine again;
        ASSERT_TRUE( again.Parse( line.ToArguments(), error ) );
        ASSERT_TRUE( again == line );

        LAUNCHER::CLauncherCommandLine helper;
        ASSERT_TRUE( helper.Parse( Args( "--apply-self-update", "launcher", "--config", "/a" ), error ) );
        LAUNCHER::CLauncherCommandLine helperAgain;
        ASSERT_TRUE( helperAgain.Parse( helper.ToArguments(), error ) && helperAgain == helper );

        LAUNCHER::CLauncherCommandLine shot;
        ASSERT_TRUE( shot.Parse( Args( "--shot", "failed", "/tmp/x y.png", "--size", "100x100" ), error ) );
        LAUNCHER::CLauncherCommandLine shotAgain;
        ASSERT_TRUE( shotAgain.Parse( shot.ToArguments(), error ) && shotAgain == shot );

        // copy and assignment
        LAUNCHER::CLauncherCommandLine copy( line );
        LAUNCHER::CLauncherCommandLine assigned;
        assigned = line;
        ASSERT_TRUE( copy == line && assigned == line && !( assigned != line ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "CommandLine: --help and the usage lines" )
    try
    {
        LAUNCHER::CLauncherCommandLine line;
        CORE::CString error;
        ASSERT_TRUE( line.Parse( Args( "--help" ), error ) && line.GetHelp() );
        CORE::CString::StringVector usage;
        LAUNCHER::CLauncherCommandLine::GetUsageLines( usage );
        ASSERT_TRUE( usage.size() > 8 );
        CORE::CString all;
        for ( size_t i=0; i<usage.size(); ++i )
            all += usage[ i ] + "\n";
        ASSERT_TRUE( all.HasSubstr( "--shot" ) >= 0 && all.HasSubstr( "--apply-self-update" ) >= 0 && all.HasSubstr( "news-absent" ) >= 0 );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}
