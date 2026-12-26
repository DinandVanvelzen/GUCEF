/*
 *  GUPPatchingService_TestApp: Application for testing GUPPatchingService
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

#if ( GUCEF_PLATFORM != GUCEF_PLATFORM_MSWIN )
  #define COEXISTENCE_POSIX 1
  #include <unistd.h>
  #include <sys/stat.h>
  #include <dirent.h>
#endif

#ifndef GUCEF_MT_DVMTOSWRAP_H
#include "gucefMT_dvmtoswrap.h"
#define GUCEF_MT_DVMTOSWRAP_H
#endif /* GUCEF_MT_DVMTOSWRAP_H ? */

#ifndef GUCEF_CORE_DVCPPFILEUTILS_H
#include "dvcppfileutils.h"
#define GUCEF_CORE_DVCPPFILEUTILS_H
#endif /* GUCEF_CORE_DVCPPFILEUTILS_H ? */

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_TEST_FRAMEWORK_H
#include "gucef_test_framework.h"
#define GUCEF_TEST_FRAMEWORK_H
#endif /* GUCEF_TEST_FRAMEWORK_H ? */

#ifndef GUCEF_TEST_CHILD_PROCESS_H
#include "gucef_test_child_process.h"
#define GUCEF_TEST_CHILD_PROCESS_H
#endif /* GUCEF_TEST_CHILD_PROCESS_H ? */

#include "TestGupFixture.h"
#include "TestServiceCoexistence.h"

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
using namespace GupTest;

#ifdef COEXISTENCE_POSIX

namespace {

const char* Product = "gup-svc";
const char* PackageDir = "aaaaaaaaaaaa";

/*-------------------------------------------------------------------------*/

/** Ends a child that is still running when the test leaves its scope */
class CChildGuard
{
    public:
    explicit CChildGuard( CORE::CProcess& child ) : m_child( child ) {}
    ~CChildGuard() { if ( m_child.IsRunning() ) m_child.Terminate( false ); }
    private:
    CChildGuard( const CChildGuard& );
    CChildGuard& operator=( const CChildGuard& );
    CORE::CProcess& m_child;
};

/*-------------------------------------------------------------------------*/

/** One service target of the product; without a health file an applied release is kept at once */
SConfigSpec
OneTarget( const CORE::CString& healthFile = CORE::CString::Empty, UInt32 healthTimeoutMs = 1500 )
{
    SConfigSpec spec;
    STargetSpec target;
    target.id = "svc";
    target.product = Product;
    target.serviceName = "gup-svc";
    target.healthFile = healthFile;
    target.healthTimeoutMs = healthTimeoutMs;
    spec.targets.push_back( target );
    return spec;
}

/*-------------------------------------------------------------------------*/

/** The script of the install scripts that this test runs: found above the build directory */
CORE::CString
FindScript( void )
{
    CORE::CString dir = CORE::RelativePath( "$MODULEDIR$" );
    for ( UInt32 i=0; i<12; ++i )
    {
        const CORE::CString candidate = CORE::CombinePath( dir, "infra/k3s/host-node/update-coexistence.sh" );
        if ( CORE::FileExists( candidate ) )
            return candidate;
        const CORE::CString parent = CORE::StripFilename( dir );
        if ( parent.IsNULLOrEmpty() || parent == dir )
            break;
        dir = parent;
    }
    GUCEF_ERROR_LOG( CORE::LOGLEVEL_CRITICAL, "GupTest: infra/k3s/host-node/update-coexistence.sh is not found above the test application" );
    return CORE::CString::Empty;
}

/*-------------------------------------------------------------------------*/

/** What a package makes: a version directory with the files of the release of the sequence, and the link "current" to it */
bool
MakePackage( CServiceWorld& world, const CORE::CString& versionDir, UInt64 sequence )
{
    const CORE::CString root = world.GetInstallDir( "svc" );
    const CORE::CString dir = CORE::CombinePath( root, versionDir );
    if ( !WriteTextFile( CORE::CombinePath( dir, "bin/service" ), "#!/bin/sh\necho " + CORE::CString( Product ) + " " + CORE::ToString( sequence ) + "\n" ) ||
         !WriteTextFile( CORE::CombinePath( dir, "data/config.txt" ), CServiceWorld::ConfigTextOf( Product, sequence ) ) ||
         !WriteTextFile( CORE::CombinePath( dir, GUPTEST_CAFE "/men\xC3\xBC \xE2\x82\xAC.txt" ), "pri\xC3\xA8re " + CORE::CString( Product ) + " " + CORE::ToString( sequence ) ) )
        return false;
    ::chmod( CORE::CombinePath( dir, "bin/service" ).C_String(), 0755 );
    ::unlink( CORE::CombinePath( root, "current" ).C_String() );
    return 0 == ::symlink( versionDir.C_String(), CORE::CombinePath( root, "current" ).C_String() );
}

/*-------------------------------------------------------------------------*/

bool
IsLink( const CORE::CString& path )
{
    struct stat info;
    return 0 == ::lstat( path.C_String(), &info ) && S_ISLNK( info.st_mode );
}

/*-------------------------------------------------------------------------*/

CORE::CString::StringVector
ListEntries( const CORE::CString& directory, const CORE::CString& prefix )
{
    CORE::CString::StringVector found;
    DIR* dir = ::opendir( directory.C_String() );
    if ( GUCEF_NULL == dir )
        return found;
    for ( struct dirent* entry = ::readdir( dir ); GUCEF_NULL != entry; entry = ::readdir( dir ) )
    {
        const CORE::CString name( entry->d_name );
        if ( name.StartsWith( prefix ) )
            found.push_back( name );
    }
    ::closedir( dir );
    return found;
}

/*-------------------------------------------------------------------------*/

/** Runs a shell script that sources the functions of the install scripts; its exit code and output */
bool
RunScript( const CORE::CString& body, Int32& exitCode, CORE::CString& output )
{
    const CORE::CString script = FindScript();
    if ( script.IsNULLOrEmpty() )
        return false;
    CORE::CProcess::TStringVector arguments;
    arguments.push_back( "-c" );
    arguments.push_back( ". \"" + script + "\"\n" + body );
    CORE::CProcess::TStringMap environment;
    TESTFW::KeepChildExitCodeUnderSanitizers( environment );
    CORE::CProcess child;
    if ( !child.LaunchWithPipes( "bash", arguments, false, true, true, CORE::CString(), environment ) )
        return false;
    output.Clear();
    exitCode = -1000;
    if ( !child.WaitForExit( 60000, exitCode ) )
    {
        child.Terminate( false );
        return false;
    }
    CORE::CProcessPipe* pipes[ 2 ] = { child.GetStdoutPipe(), child.GetStderrPipe() };
    for ( int p=0; p<2; ++p )
    {
        char buffer[ 4096 ];
        while ( GUCEF_NULL != pipes[ p ] && pipes[ p ]->WaitForData( 0 ) )
        {
            const UInt32 read = pipes[ p ]->ReadSome( buffer, sizeof( buffer ) );
            if ( 0 == read )
                break;
            CORE::CString piece;
            piece.Set( buffer, read );
            output += piece;
        }
    }
    return true;
}

/*-------------------------------------------------------------------------*/

CORE::CString
StatusValue( CServiceWorld& world, const CORE::CString& name )
{
    SToolRun run;
    CORE::CDataNode status;
    if ( 0 != world.Run( "status", CORE::CString::Empty, run ) || !ParseJsonOutput( run.output, status ) )
        return "(no status)";
    const CORE::CDataNode* target = FindStatusTarget( status, "svc" );
    return GUCEF_NULL == target ? CORE::CString( "(no target)" ) : target->GetAttributeValueOrChildValueByName( name ).AsString( CORE::CString::Empty, true );
}

/*-------------------------------------------------------------------------*/

bool
WaitFor( const CORE::CString& path, UInt32 timeoutMs )
{
    const UInt64 start = MT::PrecisionTickCount();
    while ( MT::PrecisionTimerTicksToMs( MT::PrecisionTickCount() - start ) < timeoutMs )
    {
        if ( CORE::FileExists( path ) )
            return true;
        MT::PrecisionDelay( 20 );
    }
    return false;
}

/*-------------------------------------------------------------------------*/

bool
WaitForRelease( CServiceWorld& world, UInt64 sequence, UInt32 timeoutMs )
{
    const UInt64 start = MT::PrecisionTickCount();
    while ( MT::PrecisionTimerTicksToMs( MT::PrecisionTickCount() - start ) < timeoutMs )
    {
        if ( ReadTextFile( world.GetInstalledFile( "svc", "data/config.txt" ) ) == CServiceWorld::ConfigTextOf( Product, sequence ) )
            return world.HasInstalledRelease( "svc", Product, sequence );
        MT::PrecisionDelay( 50 );
    }
    return false;
}

/*-------------------------------------------------------------------------*/

bool
WaitForCalls( CServiceWorld& world, const CORE::CString& expected, UInt32 timeoutMs )
{
    const UInt64 start = MT::PrecisionTickCount();
    while ( MT::PrecisionTimerTicksToMs( MT::PrecisionTickCount() - start ) < timeoutMs )
    {
        if ( world.GetControlCalls() == expected )
            return true;
        MT::PrecisionDelay( 20 );
    }
    GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "GupTest: the calls of the fake systemctl are \"" << world.GetControlCalls() << "\", not \"" << expected << "\"" );
    return false;
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      TESTS                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

static void
PerformAdoptionTests( void )
{
    GUCEF_TESTFW_TESTCASE( "GUPPatchingService: a product that a package installed is updated by the first release, the package install stays as the rollback and is not deleted" )
    try
    {
        CServiceWorld world( "CoexAdopt" );
        ASSERT_TRUE( world.IsReady() && world.AddService( "gup-svc", true ) && world.Publish( Product, 2 ) && world.WriteConfig( OneTarget() ) );
        ASSERT_TRUE( MakePackage( world, PackageDir, 1 ) && world.HasInstalledRelease( "svc", Product, 1 ) );
        const CORE::CString root = world.GetInstallDir( "svc" );

        // what is there is an install of others
        ASSERT_TRUE( StatusValue( world, "external" ) == "true" && StatusValue( world, "installedSequence" ) == "0" );
        SToolRun run;
        ASSERT_TRUE( 0 == world.Run( "check", "svc", run ) && run.Has( "an update is available" ) && run.Has( "kept as the rollback" ) );

        ASSERT_TRUE( 0 == world.Run( "update", "svc", run ) && run.Has( "installed sequence 2" ) );
        ASSERT_TRUE( world.HasInstalledRelease( "svc", Product, 2 ) && !IsLink( CORE::CombinePath( root, "current" ) ) );
        ASSERT_TRUE( world.GetControlCalls() == "stop:gup-svc,start:gup-svc" );
        ASSERT_TRUE( StatusValue( world, "external" ) == "false" && StatusValue( world, "installedSequence" ) == "2" );

        // the install of the package is kept where the package put it, it is the rollback, and nothing of it is deleted or copied
        ASSERT_TRUE( ReadTextFile( CORE::CombinePath( CORE::CombinePath( root, PackageDir ), "data/config.txt" ) ) == CServiceWorld::ConfigTextOf( Product, 1 ) );
        ASSERT_TRUE( 0 == ListEntries( CORE::CombinePath( root, "versions" ), "external-" ).size() );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_LONG_TESTCASE( "GUPPatchingService: a release that is not healthy over a package install is rolled back to it: its files are back as current" )
    try
    {
        CServiceWorld world( "CoexRollback" );
        ASSERT_TRUE( world.IsReady() && world.AddService( "gup-svc", true ) && world.Publish( Product, 2 ) && world.WriteConfig( OneTarget( "run/healthy" ) ) );
        ASSERT_TRUE( MakePackage( world, PackageDir, 1 ) );
        SToolRun run;
        ASSERT_TRUE( 1 == world.Run( "update", "svc", run ) && run.Has( "rolled back" ) );
        ASSERT_TRUE( world.HasInstalledRelease( "svc", Product, 1 ) && CORE::DirExists( CORE::CombinePath( CORE::CombinePath( world.GetInstallDir( "svc" ), PackageDir ), "bin" ) ) );
        ASSERT_TRUE( world.GetControlCalls() == "stop:gup-svc,start:gup-svc,stop:gup-svc,start:gup-svc" );
        ASSERT_TRUE( StatusValue( world, "external" ) == "true" );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

static void
PerformPackageUpgradeTests( void )
{
    GUCEF_TESTFW_TESTCASE( "GUPPatchingService: a package upgrade by the install scripts (their real functions) is taken as the baseline, the release is not installed again over it, a newer one is" )
        GUCEF_TESTFW_SKIP_IF( GUCEF_PLATFORM != GUCEF_PLATFORM_LINUX, "the install scripts are those of Linux nodes" );
    try
    {
        CServiceWorld world( "CoexUpgrade" );
        ASSERT_TRUE( world.IsReady() && world.AddService( "gup-svc", false ) && world.Publish( Product, 1 ) && world.WriteConfig( OneTarget() ) );
        SToolRun run;
        ASSERT_TRUE( 0 == world.Run( "update", "svc", run ) && world.HasInstalledRelease( "svc", Product, 1 ) );
        const CORE::CString root = world.GetInstallDir( "svc" );
        ASSERT_TRUE( !IsLink( CORE::CombinePath( root, "current" ) ) );
        world.ClearControlCalls();

        // the install step of an install script: lock, room for the link, a new version directory, the link, the prune
        const CORE::CString body =
            "ROOT=\"" + root + "\"\n"
            "for i in 1 2 3 4 5; do mkdir -p \"$ROOT/d0000000000$i\"; touch -d \"2020-01-0$i\" \"$ROOT/d0000000000$i\"; done\n"
            "mkdir -p \"$ROOT/notes\"\n"
            "gucef_update_lock \"$ROOT\" gucef-test 5 || exit 3\n"
            "gucef_make_room_for_link \"$ROOT\" || exit 4\n"
            "mkdir -p \"$ROOT/cccccccccccc/bin\" \"$ROOT/cccccccccccc/data\"\n"
            "echo package > \"$ROOT/cccccccccccc/bin/service\"; echo package > \"$ROOT/cccccccccccc/data/config.txt\"\n"
            "ln -sfn cccccccccccc \"$ROOT/current.new\"; mv -T \"$ROOT/current.new\" \"$ROOT/current\"\n"
            "gucef_prune_versions \"$ROOT\" 3 cccccccccccc\n";
        Int32 exitCode = -1;
        CORE::CString output;
        ASSERT_TRUE( RunScript( body, exitCode, output ) && 0 == exitCode );
        ASSERT_TRUE( output.HasSubstr( "kept as" ) >= 0 );

        // the script kept what is not its own: versions, .patch, notes; it pruned its own old version directories
        ASSERT_TRUE( CORE::DirExists( CORE::CombinePath( root, "versions" ) ) && CORE::DirExists( CORE::CombinePath( root, ".patch" ) ) && CORE::DirExists( CORE::CombinePath( root, "notes" ) ) );
        ASSERT_TRUE( CORE::DirExists( CORE::CombinePath( root, "d00000000005" ) ) && CORE::DirExists( CORE::CombinePath( root, "d00000000004" ) ) );
        ASSERT_FALSE( CORE::DirExists( CORE::CombinePath( root, "d00000000001" ) ) );
        ASSERT_TRUE( 1 == ListEntries( CORE::CombinePath( root, "versions" ), "package-" ).size() );
        ASSERT_TRUE( IsLink( CORE::CombinePath( root, "current" ) ) );

        // the next check takes the package install as the baseline; the release it knows is not installed over it
        ASSERT_TRUE( StatusValue( world, "external" ) == "true" && StatusValue( world, "installedSequence" ) == "0" );
        ASSERT_TRUE( 0 == world.Run( "update", "svc", run ) && run.Has( "up to date" ) );
        ASSERT_TRUE( world.GetControlCalls().IsNULLOrEmpty() && IsLink( CORE::CombinePath( root, "current" ) ) );

        // a newer release is installed over it, and the package version is the rollback
        ASSERT_TRUE( world.Publish( Product, 2 ) && 0 == world.Run( "update", "svc", run ) && world.HasInstalledRelease( "svc", Product, 2 ) );
        ASSERT_TRUE( world.GetControlCalls() == "stop:gup-svc,start:gup-svc" );
        ASSERT_TRUE( 0 == ListEntries( CORE::CombinePath( root, "versions" ), "external-" ).size() );
        ASSERT_TRUE( ReadTextFile( CORE::CombinePath( CORE::CombinePath( root, "cccccccccccc" ), "data/config.txt" ) ).StartsWith( "package" ) );

        // and the script, again, makes room for its link where the tool put a directory
        ASSERT_TRUE( RunScript( "ROOT=\"" + root + "\"\ngucef_update_lock \"$ROOT\" gucef-test 5 || exit 3\ngucef_make_room_for_link \"$ROOT\" || exit 4\n[ ! -e \"$ROOT/current\" ] || exit 5\n", exitCode, output ) && 0 == exitCode );
        ASSERT_TRUE( !CORE::DirExists( CORE::CombinePath( root, "current" ) ) && 2 == ListEntries( CORE::CombinePath( root, "versions" ), "package-" ).size() );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

static void
PerformLockTests( void )
{
    GUCEF_TESTFW_TESTCASE( "GUPPatchingService: an install script that holds the update lock keeps the tool from applying; the tool goes on when the script is done" )
        GUCEF_TESTFW_SKIP_IF( GUCEF_PLATFORM != GUCEF_PLATFORM_LINUX, "the install scripts are those of Linux nodes" );
    try
    {
        CServiceWorld world( "CoexLockScript" );
        ASSERT_TRUE( world.IsReady() && world.AddService( "gup-svc", true ) && world.Publish( Product, 1 ) && world.WriteConfig( OneTarget() ) );
        SToolRun run;
        ASSERT_TRUE( 0 == world.Run( "update", "svc", run ) && world.HasInstalledRelease( "svc", Product, 1 ) );
        ASSERT_TRUE( world.Publish( Product, 2 ) );
        world.ClearControlCalls();
        const CORE::CString root = world.GetInstallDir( "svc" );
        const CORE::CString ready = CORE::CombinePath( world.GetRoot(), "script-holds-the-lock" );

        // a script that has the install
        CORE::CProcess::TStringVector arguments;
        arguments.push_back( "-c" );
        arguments.push_back( ". \"" + FindScript() + "\"\ngucef_update_lock \"" + root + "\" gucef-test 5 || exit 3\ntouch \"" + ready + "\"\nsleep 60\n" );
        CORE::CProcess::TStringMap environment;
        TESTFW::KeepChildExitCodeUnderSanitizers( environment );
        CORE::CProcess holder;
        ASSERT_TRUE( holder.Launch( "bash", arguments, CORE::CString(), environment ) );
        CChildGuard guard( holder );
        ASSERT_TRUE( WaitFor( ready, 20000 ) );

        ASSERT_TRUE( 1 == world.Run( "update", "svc", run ) && run.Has( "update lock" ) );
        ASSERT_TRUE( world.HasInstalledRelease( "svc", Product, 1 ) && world.GetControlCalls().IsNULLOrEmpty() );

        // the script ends: its lock goes with it
        holder.Terminate( false );
        ASSERT_TRUE( 0 == world.Run( "update", "svc", run ) && world.HasInstalledRelease( "svc", Product, 2 ) );
        ASSERT_TRUE( world.GetControlCalls() == "stop:gup-svc,start:gup-svc" );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_LONG_TESTCASE( "GUPPatchingService: an install script waits, then refuses with a clear message, while the tool applies; the lock is free after the apply" )
        GUCEF_TESTFW_SKIP_IF( GUCEF_PLATFORM != GUCEF_PLATFORM_LINUX, "the install scripts are those of Linux nodes" );
    try
    {
        CServiceWorld world( "CoexLockTool" );
        // the release is not healthy: the apply holds the lock for the whole of the health timeout
        ASSERT_TRUE( world.IsReady() && world.AddService( "gup-svc", true ) && world.Publish( Product, 1 ) && world.WriteConfig( OneTarget() ) );
        SToolRun run;
        ASSERT_TRUE( 0 == world.Run( "update", "svc", run ) && world.HasInstalledRelease( "svc", Product, 1 ) );
        ASSERT_TRUE( world.Publish( Product, 2 ) && world.WriteConfig( OneTarget( "run/healthy", 5000 ) ) );
        const CORE::CString root = world.GetInstallDir( "svc" );

        CORE::CProcess::TStringMap environment;
        environment[ "GUCEF_CONSOLE_LOGGER" ] = "none";
        TESTFW::KeepChildExitCodeUnderSanitizers( environment );
        CORE::CProcess tool;
        ASSERT_TRUE( tool.Launch( FindTool(), world.Arguments( "update", "svc" ), CORE::CString(), environment ) );
        CChildGuard guard( tool );

        // the script tries the lock until the tool has it, and is refused
        Int32 exitCode = 0;
        CORE::CString output;
        bool refused = false;
        const UInt64 start = MT::PrecisionTickCount();
        while ( !refused && MT::PrecisionTimerTicksToMs( MT::PrecisionTickCount() - start ) < 20000 )
        {
            ASSERT_TRUE( RunScript( "gucef_update_lock \"" + root + "\" gucef-test 1\n", exitCode, output ) );
            refused = 0 != exitCode;
            if ( !refused )
                MT::PrecisionDelay( 50 );
        }
        ASSERT_TRUE( refused && output.HasSubstr( "update service" ) >= 0 && output.HasSubstr( "Nothing was changed" ) >= 0 );

        Int32 toolExit = -1;
        ASSERT_TRUE( tool.WaitForExit( 60000, toolExit ) && 1 == toolExit );
        ASSERT_TRUE( world.HasInstalledRelease( "svc", Product, 1 ) );
        ASSERT_TRUE( RunScript( "gucef_update_lock \"" + root + "\" gucef-test 5 || exit 3\n", exitCode, output ) && 0 == exitCode );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

static bool
WriteFakeSystemdRun( CServiceWorld& world, CORE::CString& path )
{
    // what systemd-run does for a transient unit: starts the command on its own and ends; the options before "--" are its own
    path = CORE::CombinePath( world.GetRoot(), "fake systemd-run" );
    const CORE::CString record = CORE::CombinePath( world.GetRoot(), "systemd-run.log" );
    if ( !WriteTextFile( path, "#!/bin/sh\n"
                               "while [ \"$1\" != \"--\" ]; do echo \"option $1\" >> \"" + record + "\"; shift; done\n"
                               "shift\n"
                               "echo \"command $*\" >> \"" + record + "\"\n"
                               "nohup \"$@\" > /dev/null 2>&1 &\n"
                               "exit 0\n" ) )
        return false;
    return 0 == ::chmod( path.C_String(), 0755 );
}

/*-------------------------------------------------------------------------*/

static SConfigSpec
SelfTarget( const CORE::CString& healthFile, const CORE::CString& launcher )
{
    SConfigSpec spec = OneTarget( healthFile );
    spec.targets[ 0 ].selfUpdate = true;
    spec.targets[ 0 ].updateOnStart = true;
    spec.refreshIntervalMs = 300;
    spec.selfUpdateSection = "{ \"launchCommand\": \"" + launcher + "\", \"copyToHelperDirectory\": false }";
    return spec;
}

/*-------------------------------------------------------------------------*/

static void
PerformSelfUpdateTests( void )
{
    GUCEF_TESTFW_LONG_TESTCASE( "GUPPatchingService: the resident service hands its own update to a helper outside its control group, which switches the release and starts the service" )
    try
    {
        CServiceWorld world( "SelfUpdate" );
        ASSERT_TRUE( world.IsReady() && world.AddService( "gup-svc", false ) );
        CORE::CString launcher;
        ASSERT_TRUE( WriteFakeSystemdRun( world, launcher ) );
        ASSERT_TRUE( world.Publish( Product, 1 ) && world.WriteConfig( SelfTarget( CORE::CString::Empty, launcher ) ) );

        // release 1 is installed by a verb: a verb is a process of its own and applies itself
        SToolRun run;
        ASSERT_TRUE( 0 == world.Run( "update", "svc", run ) && world.HasInstalledRelease( "svc", Product, 1 ) );
        ASSERT_TRUE( world.Publish( Product, 2 ) );
        world.ClearControlCalls();

        CORE::CProcess::TStringMap environment;
        environment[ "GUCEF_CONSOLE_LOGGER" ] = "none";
        TESTFW::KeepChildExitCodeUnderSanitizers( environment );
        CORE::CProcess::TStringVector arguments = world.Arguments( "" );
        arguments.push_back( "--console" );
        CORE::CProcess service;
        ASSERT_TRUE( service.Launch( FindTool(), arguments, CORE::CString(), environment ) );
        CChildGuard guard( service );

        // updateOnStart: the service prepares, hands the apply over and the helper does it
        ASSERT_TRUE( WaitForRelease( world, 2, 90000 ) );
        ASSERT_TRUE( WaitForCalls( world, "stop:gup-svc,start:gup-svc", 15000 ) );
        const CORE::CString record = ReadTextFile( CORE::CombinePath( world.GetRoot(), "systemd-run.log" ) );
        ASSERT_TRUE( record.HasSubstr( "option --collect" ) >= 0 && record.HasSubstr( "option --unit=gup-self-update-" ) >= 0 );
        ASSERT_TRUE( record.HasSubstr( "apply-self-update svc" ) >= 0 && record.HasSubstr( "configPath=" ) >= 0 );
        // the helper has a log of its own beside the settings
        ASSERT_TRUE( CORE::FileExists( CORE::CombinePath( CORE::StripFilename( world.GetConfigPath() ), "GUPPatchingService_apply-self-update_log.txt" ) ) );
        ASSERT_TRUE( world.HasInstalledRelease( "svc", Product, 2 ) && !IsLink( CORE::CombinePath( world.GetInstallDir( "svc" ), "current" ) ) );
        service.Terminate( true );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_LONG_TESTCASE( "GUPPatchingService: a self update whose new service is not healthy is rolled back by the helper: the old release runs again and is not tried again" )
    try
    {
        CServiceWorld world( "SelfUpdateRollback" );
        ASSERT_TRUE( world.IsReady() && world.AddService( "gup-svc", false ) );
        CORE::CString launcher;
        ASSERT_TRUE( WriteFakeSystemdRun( world, launcher ) );
        ASSERT_TRUE( world.Publish( Product, 1 ) && world.WriteConfig( SelfTarget( CORE::CString::Empty, launcher ) ) );
        SToolRun run;
        ASSERT_TRUE( 0 == world.Run( "update", "svc", run ) && world.HasInstalledRelease( "svc", Product, 1 ) );

        // the health file of the new service never appears
        ASSERT_TRUE( world.Publish( Product, 2 ) && world.WriteConfig( SelfTarget( "run/healthy", launcher ) ) );
        world.ClearControlCalls();

        CORE::CProcess::TStringMap environment;
        environment[ "GUCEF_CONSOLE_LOGGER" ] = "none";
        TESTFW::KeepChildExitCodeUnderSanitizers( environment );
        CORE::CProcess::TStringVector arguments = world.Arguments( "" );
        arguments.push_back( "--console" );
        CORE::CProcess service;
        ASSERT_TRUE( service.Launch( FindTool(), arguments, CORE::CString(), environment ) );
        CChildGuard guard( service );

        // stop, switch, start, unhealthy: stop, switch back, start
        ASSERT_TRUE( WaitForCalls( world, "stop:gup-svc,start:gup-svc,stop:gup-svc,start:gup-svc", 90000 ) );
        MT::PrecisionDelay( 500 );
        ASSERT_TRUE( world.HasInstalledRelease( "svc", Product, 1 ) && world.IsServiceRunning( "gup-svc" ) );
        service.Terminate( true );

        CORE::CDataNode status;
        ASSERT_TRUE( 0 == world.Run( "status", CORE::CString::Empty, run ) && ParseJsonOutput( run.output, status ) );
        const CORE::CDataNode* target = FindStatusTarget( status, "svc" );
        ASSERT_TRUE( GUCEF_NULL != target && target->GetAttributeValueOrChildValueByName( "installedSequence" ).AsString() == "1" );
        CORE::CString::StringVector bad;
        if ( GUCEF_NULL != target )
            target->GetStringListByName( "badSequences", bad );
        ASSERT_TRUE( 1 == bad.size() && bad[ 0 ] == "2" );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

#endif /* COEXISTENCE_POSIX ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

void
PerformServiceCoexistenceTests( void )
{
    GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "COMMENCING GUPPatchingService coexistence TESTS" );
    GUCEF_TESTFW_SUITE_SCOPE( "ServiceCoexistence" );

    #ifdef COEXISTENCE_POSIX
    PerformAdoptionTests();
    PerformPackageUpgradeTests();
    PerformLockTests();
    PerformSelfUpdateTests();
    #endif
}

/*-------------------------------------------------------------------------*/
