/*
 *  gucefCORE_TestApp: GUCEF test application for the CORE module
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

#include <stdio.h>

#include "gucef_platform.h"

#if ( GUCEF_PLATFORM != GUCEF_PLATFORM_MSWIN )
  #include <sys/stat.h>
#endif

#ifndef GUCEF_CORE_CSYSTEMSERVICECONTROL_H
#include "gucefCORE_CSystemServiceControl.h"
#define GUCEF_CORE_CSYSTEMSERVICECONTROL_H
#endif /* GUCEF_CORE_CSYSTEMSERVICECONTROL_H ? */

#ifndef GUCEF_CORE_DVCPPFILEUTILS_H
#include "dvcppfileutils.h"
#define GUCEF_CORE_DVCPPFILEUTILS_H
#endif /* GUCEF_CORE_DVCPPFILEUTILS_H ? */

#ifndef GUCEF_MT_DVMTOSWRAP_H
#include "gucefMT_dvmtoswrap.h"
#define GUCEF_MT_DVMTOSWRAP_H
#endif /* GUCEF_MT_DVMTOSWRAP_H ? */

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_TEST_FRAMEWORK_H
#include "gucef_test_framework.h"
#define GUCEF_TEST_FRAMEWORK_H
#endif /* GUCEF_TEST_FRAMEWORK_H ? */

#ifndef GUCEF_TEST_UNIQUE_H
#include "gucef_test_unique.h"
#define GUCEF_TEST_UNIQUE_H
#endif /* GUCEF_TEST_UNIQUE_H ? */

#include "TestServiceControl.h"

using namespace GUCEF;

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
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/** Records the calls it gets; what Stop() and Start() return is set by the test */
class CRecordingServiceControl : public CORE::CIServiceControl
{
    public:

    CRecordingServiceControl( void ) : CORE::CIServiceControl(), m_stopResult( true ), m_startResult( true ) {}

    virtual bool GetState( const CORE::CString& name, TServiceState& state ) GUCEF_VIRTUAL_OVERRIDE
    {
        state = SERVICESTATE_UNKNOWN;
        return false;
    }

    virtual bool GetMainProcessId( const CORE::CString& name, CORE::TProcessId& processId ) GUCEF_VIRTUAL_OVERRIDE
    {
        processId = 0;
        return false;
    }

    virtual bool Start( const CORE::CString& name, UInt32 timeoutInMs ) GUCEF_VIRTUAL_OVERRIDE
    {
        m_calls.push_back( "start:" + name + ":" + CORE::ToString( timeoutInMs ) );
        return m_startResult;
    }

    virtual bool Stop( const CORE::CString& name, UInt32 timeoutInMs ) GUCEF_VIRTUAL_OVERRIDE
    {
        m_calls.push_back( "stop:" + name + ":" + CORE::ToString( timeoutInMs ) );
        return m_stopResult;
    }

    CORE::CString::StringVector m_calls;
    bool m_stopResult;
    bool m_startResult;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      TESTS                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

#if ( GUCEF_PLATFORM != GUCEF_PLATFORM_MSWIN )

/**
 *  Writes a command that behaves like systemctl on the units in a directory: a unit exists when 'name.unit' is there,
 *  its state is in 'name.state'. The content of 'name.unit' selects a behaviour: "slow" (start goes through
 *  'activating' for a while), "stuck" (start never gets to 'active'), "failstart" (start fails)
 */
static bool
WriteFakeSystemctl( const CORE::CString& scriptPath, const CORE::CString& stateDir )
{
    FILE* file = ::fopen( scriptPath.C_String(), "wb" );
    if ( GUCEF_NULL == file )
        return false;

    const CORE::CString text =
        "#!/bin/sh\n"
        "S=\"" + stateDir + "\"\n"
        "if [ \"$1\" = \"--user\" ]; then echo user > \"$S/user_flag\"; shift; fi\n"
        "verb=$1; shift\n"
        "case $verb in\n"
        "  show)\n"
        "    while [ \"$1\" = \"-p\" ]; do shift 2; done\n"
        "    name=$1\n"
        "    if [ ! -f \"$S/$name.unit\" ]; then echo LoadState=not-found; echo ActiveState=inactive; echo MainPID=0; exit 0; fi\n"
        "    active=inactive; [ -f \"$S/$name.state\" ] && active=$(cat \"$S/$name.state\")\n"
        "    pid=0; [ \"$active\" = active ] && pid=4242\n"
        "    echo LoadState=loaded; echo ActiveState=$active; echo MainPID=$pid\n"
        "    ;;\n"
        "  start)\n"
        "    name=$1; mode=$(cat \"$S/$name.unit\")\n"
        "    if [ \"$mode\" = failstart ]; then echo 'Job failed' >&2; exit 1; fi\n"
        "    if [ \"$mode\" = stuck ]; then echo activating > \"$S/$name.state\"; exit 0; fi\n"
        "    if [ \"$mode\" = slow ]; then echo activating > \"$S/$name.state\"; ( sleep 0.4; echo active > \"$S/$name.state\" ) >/dev/null 2>&1 & exit 0; fi\n"
        "    echo active > \"$S/$name.state\"\n"
        "    ;;\n"
        "  stop)\n"
        "    name=$1; echo inactive > \"$S/$name.state\"\n"
        "    ;;\n"
        "  *) exit 3 ;;\n"
        "esac\n";
    const size_t written = ::fwrite( text.C_String(), 1, text.Length(), file );
    ::fclose( file );
    if ( written != text.Length() )
        return false;
    return 0 == ::chmod( scriptPath.C_String(), 0700 );
}

/*-------------------------------------------------------------------------*/

static bool
WriteTextFile( const CORE::CString& path, const CORE::CString& text )
{
    FILE* file = ::fopen( path.C_String(), "wb" );
    if ( GUCEF_NULL == file )
        return false;
    const size_t written = ::fwrite( text.C_String(), 1, text.Length(), file );
    ::fclose( file );
    return written == text.Length();
}

/**
 *  Writes a command that behaves like launchctl on the jobs in a directory: a job is loaded when 'label.job' is there,
 *  its state is in 'label.state' ("running", "not running", "spawn scheduled"), the last exit status in 'label.exit'.
 *  The content of 'label.job' selects a behaviour: "slow" (kickstart goes through 'spawn scheduled' for a while),
 *  "stuck" (it never gets to 'running'), "failstart" (kickstart fails). Every call is appended to 'calls.log'.
 */
static bool
WriteFakeLaunchctl( const CORE::CString& scriptPath, const CORE::CString& stateDir )
{
    FILE* file = ::fopen( scriptPath.C_String(), "wb" );
    if ( GUCEF_NULL == file )
        return false;

    const CORE::CString text =
        "#!/bin/sh\n"
        "S=\"" + stateDir + "\"\n"
        "echo \"$*\" >> \"$S/calls.log\"\n"
        "verb=$1; shift\n"
        "case $verb in\n"
        "  print)\n"
        "    name=${1#*/}; name=${name#*/}\n"
        "    case $1 in gui/*/*) name=${1#gui/*/} ;; system/*) name=${1#system/} ;; esac\n"
        "    if [ ! -f \"$S/$name.job\" ]; then echo \"Could not find service \\\"$name\\\" in domain for $1\" >&2; exit 113; fi\n"
        "    st='not running'; [ -f \"$S/$name.state\" ] && st=$(cat \"$S/$name.state\")\n"
        "    ex='(never exited)'; [ -f \"$S/$name.exit\" ] && ex=$(cat \"$S/$name.exit\")\n"
        "    echo \"$1 = {\"\n"
        "    printf '\\tactive count = 1\\n\\tpath = /Library/LaunchDaemons/%s.plist\\n' \"$name\"\n"
        "    printf '\\tstate = %s\\n' \"$st\"\n"
        "    printf '\\tprogram = /usr/local/bin/%s\\n' \"$name\"\n"
        "    [ \"$st\" = running ] && printf '\\tpid = 4343\\n'\n"
        "    printf '\\tlast exit status = %s\\n' \"$ex\"\n"
        "    echo '}'\n"
        "    ;;\n"
        "  kickstart)\n"
        "    case $1 in gui/*/*) name=${1#gui/*/} ;; system/*) name=${1#system/} ;; esac\n"
        "    if [ ! -f \"$S/$name.job\" ]; then echo 'Could not find service' >&2; exit 113; fi\n"
        "    mode=$(cat \"$S/$name.job\")\n"
        "    if [ \"$mode\" = failstart ]; then echo 'Kickstart failed' >&2; exit 1; fi\n"
        "    if [ \"$mode\" = stuck ]; then echo 'spawn scheduled' > \"$S/$name.state\"; exit 0; fi\n"
        "    if [ \"$mode\" = slow ]; then echo 'spawn scheduled' > \"$S/$name.state\"; ( sleep 0.4; echo running > \"$S/$name.state\" ) >/dev/null 2>&1 & exit 0; fi\n"
        "    echo running > \"$S/$name.state\"\n"
        "    ;;\n"
        "  stop)\n"
        "    name=$1; echo 'not running' > \"$S/$name.state\"\n"
        "    ;;\n"
        "  *) exit 64 ;;\n"
        "esac\n";
    const size_t written = ::fwrite( text.C_String(), 1, text.ByteSize() > 0 ? text.ByteSize() - 1 : 0, file );
    ::fclose( file );
    if ( written != ( text.ByteSize() > 0 ? text.ByteSize() - 1 : 0 ) )
        return false;
    return 0 == ::chmod( scriptPath.C_String(), 0700 );
}

#endif

/*-------------------------------------------------------------------------*/

static CORE::CString
RepeatedChar( char c, UInt32 count )
{
    CORE::CString text;
    for ( UInt32 i=0; i<count; ++i )
        text += c;
    return text;
}

/*-------------------------------------------------------------------------*/

static void
PerformInterfaceTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "ServiceControl: Service names are validated before they reach a command" )
    try
    {
        ASSERT_TRUE( CORE::CIServiceControl::IsValidServiceName( "gucef-mcp" ) );
        ASSERT_TRUE( CORE::CIServiceControl::IsValidServiceName( "gucef-mcp.service" ) );
        ASSERT_TRUE( CORE::CIServiceControl::IsValidServiceName( "getty@tty1.service" ) );
        ASSERT_TRUE( CORE::CIServiceControl::IsValidServiceName( "Service_1" ) );
        ASSERT_TRUE( CORE::CIServiceControl::IsValidServiceName( "dbus:x" ) );

        ASSERT_FALSE( CORE::CIServiceControl::IsValidServiceName( "" ) );
        ASSERT_FALSE( CORE::CIServiceControl::IsValidServiceName( "-p" ) );
        ASSERT_FALSE( CORE::CIServiceControl::IsValidServiceName( "--user" ) );
        ASSERT_FALSE( CORE::CIServiceControl::IsValidServiceName( "a b" ) );
        ASSERT_FALSE( CORE::CIServiceControl::IsValidServiceName( "a;b" ) );
        ASSERT_FALSE( CORE::CIServiceControl::IsValidServiceName( "a/b" ) );
        ASSERT_FALSE( CORE::CIServiceControl::IsValidServiceName( "a\nb" ) );
        ASSERT_FALSE( CORE::CIServiceControl::IsValidServiceName( "$(x)" ) );
        ASSERT_FALSE( CORE::CIServiceControl::IsValidServiceName( RepeatedChar( 'a', 257 ) ) );
        ASSERT_TRUE( CORE::CIServiceControl::IsValidServiceName( RepeatedChar( 'a', 256 ) ) );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "ServiceControl: States have names" )
    try
    {
        ASSERT_TRUE( CORE::CString( "Running" ) == CORE::CIServiceControl::StateToString( CORE::CIServiceControl::SERVICESTATE_RUNNING ) );
        ASSERT_TRUE( CORE::CString( "NotInstalled" ) == CORE::CIServiceControl::StateToString( CORE::CIServiceControl::SERVICESTATE_NOT_INSTALLED ) );
        ASSERT_TRUE( CORE::CString( "Unknown" ) == CORE::CIServiceControl::StateToString( CORE::CIServiceControl::SERVICESTATE_UNKNOWN ) );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "ServiceControl: Restart stops, then starts, and does not start when the stop failed" )
    try
    {
        CRecordingServiceControl control;
        ASSERT_TRUE( control.Restart( "x", 1234 ) );
        ASSERT_TRUE( 2 == control.m_calls.size() );
        ASSERT_TRUE( control.m_calls[ 0 ] == "stop:x:1234" );
        ASSERT_TRUE( control.m_calls[ 1 ] == "start:x:1234" );

        control.m_calls.clear();
        control.m_stopResult = false;
        ASSERT_FALSE( control.Restart( "x", 10 ) );
        ASSERT_TRUE( 1 == control.m_calls.size() );

        control.m_calls.clear();
        control.m_stopResult = true;
        control.m_startResult = false;
        ASSERT_FALSE( control.Restart( "x", 10 ) );
        ASSERT_TRUE( 2 == control.m_calls.size() );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

#if ( GUCEF_PLATFORM != GUCEF_PLATFORM_MSWIN )

static void
PerformSystemControlTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "ServiceControl: A command that does not exist fails without hanging" )
    try
    {
        CORE::CSystemServiceControl control;
        control.SetControlCommand( "gucef_this_command_does_not_exist_anywhere" );
        CORE::CIServiceControl::TServiceState state = CORE::CIServiceControl::SERVICESTATE_RUNNING;
        ASSERT_FALSE( control.GetState( "x", state ) );
        ASSERT_TRUE( CORE::CIServiceControl::SERVICESTATE_UNKNOWN == state );
        ASSERT_FALSE( control.Start( "x", 500 ) );
        ASSERT_FALSE( control.Stop( "x", 500 ) );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    #if ( ( GUCEF_PLATFORM == GUCEF_PLATFORM_LINUX ) || ( GUCEF_PLATFORM == GUCEF_PLATFORM_ANDROID ) )

    GUCEF_TESTFW_TESTCASE( "ServiceControl: Units are controlled through the command, states and process ids are read from its output" )
    try
    {
        TESTFW::CScopedTestDir scratch( "gucefCORE_TestApp_ServiceControl" );
        const CORE::CString scriptPath = CORE::CombinePath( scratch.GetPath(), "fakectl" );
        ASSERT_TRUE( WriteFakeSystemctl( scriptPath, scratch.GetPath() ) );
        ASSERT_TRUE( WriteTextFile( CORE::CombinePath( scratch.GetPath(), "plain.unit" ), "plain" ) );

        CORE::CSystemServiceControl control;
        control.SetFlavor( CORE::CSystemServiceControl::FLAVOR_SYSTEMD );
        control.SetControlCommand( scriptPath );
        ASSERT_TRUE( control.GetControlCommand() == scriptPath );

        CORE::CIServiceControl::TServiceState state = CORE::CIServiceControl::SERVICESTATE_UNKNOWN;
        CORE::TProcessId pid = 0;

        // not installed: a valid answer, not a failure
        ASSERT_TRUE( control.GetState( "ghost", state ) );
        ASSERT_TRUE( CORE::CIServiceControl::SERVICESTATE_NOT_INSTALLED == state );
        ASSERT_TRUE( control.Stop( "ghost", 2000 ) );
        ASSERT_FALSE( control.GetMainProcessId( "ghost", pid ) );

        ASSERT_TRUE( control.GetState( "plain", state ) );
        ASSERT_TRUE( CORE::CIServiceControl::SERVICESTATE_STOPPED == state );
        ASSERT_FALSE( control.GetMainProcessId( "plain", pid ) );
        ASSERT_TRUE( control.Stop( "plain", 2000 ) );

        ASSERT_TRUE( control.Start( "plain", 5000 ) );
        ASSERT_TRUE( control.GetState( "plain", state ) );
        ASSERT_TRUE( CORE::CIServiceControl::SERVICESTATE_RUNNING == state );
        ASSERT_TRUE( control.GetMainProcessId( "plain", pid ) );
        ASSERT_TRUE( 4242 == pid );

        // a service that runs is not started again
        ASSERT_TRUE( control.Start( "plain", 5000 ) );

        ASSERT_TRUE( control.Stop( "plain", 5000 ) );
        ASSERT_TRUE( control.GetState( "plain", state ) );
        ASSERT_TRUE( CORE::CIServiceControl::SERVICESTATE_STOPPED == state );

        // the system scope does not pass the user option
        ASSERT_FALSE( CORE::FileExists( CORE::CombinePath( scratch.GetPath(), "user_flag" ) ) );
        control.SetScope( CORE::CSystemServiceControl::SCOPE_USER );
        ASSERT_TRUE( CORE::CSystemServiceControl::SCOPE_USER == control.GetScope() );
        ASSERT_TRUE( control.GetState( "plain", state ) );
        ASSERT_TRUE( CORE::FileExists( CORE::CombinePath( scratch.GetPath(), "user_flag" ) ) );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "ServiceControl: Start waits for a service that takes its time, and gives up on one that never gets there" )
    try
    {
        TESTFW::CScopedTestDir scratch( "gucefCORE_TestApp_ServiceControlWait" );
        const CORE::CString scriptPath = CORE::CombinePath( scratch.GetPath(), "fakectl" );
        ASSERT_TRUE( WriteFakeSystemctl( scriptPath, scratch.GetPath() ) );
        ASSERT_TRUE( WriteTextFile( CORE::CombinePath( scratch.GetPath(), "slowone.unit" ), "slow" ) );
        ASSERT_TRUE( WriteTextFile( CORE::CombinePath( scratch.GetPath(), "stuckone.unit" ), "stuck" ) );
        ASSERT_TRUE( WriteTextFile( CORE::CombinePath( scratch.GetPath(), "failone.unit" ), "failstart" ) );

        CORE::CSystemServiceControl control;
        control.SetFlavor( CORE::CSystemServiceControl::FLAVOR_SYSTEMD );
        control.SetControlCommand( scriptPath );

        CORE::CIServiceControl::TServiceState state = CORE::CIServiceControl::SERVICESTATE_UNKNOWN;

        UInt64 start = MT::PrecisionTickCount();
        ASSERT_TRUE( control.Start( "slowone", 10000 ) );
        ASSERT_TRUE( MT::PrecisionTimerTicksToMs( MT::PrecisionTickCount() - start ) >= 300 );
        ASSERT_TRUE( control.GetState( "slowone", state ) );
        ASSERT_TRUE( CORE::CIServiceControl::SERVICESTATE_RUNNING == state );

        ASSERT_FALSE( control.Start( "stuckone", 600 ) );
        ASSERT_TRUE( control.GetState( "stuckone", state ) );
        ASSERT_TRUE( CORE::CIServiceControl::SERVICESTATE_START_PENDING == state );

        ASSERT_FALSE( control.Start( "failone", 2000 ) );

        // restart through the interface
        ASSERT_TRUE( control.Restart( "slowone", 10000 ) );
        ASSERT_TRUE( control.GetState( "slowone", state ) );
        ASSERT_TRUE( CORE::CIServiceControl::SERVICESTATE_RUNNING == state );

        // names that are no names never reach the command
        ASSERT_FALSE( control.Start( "-p", 500 ) );
        ASSERT_FALSE( control.Stop( "a b", 500 ) );
        ASSERT_FALSE( control.GetState( "", state ) );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "ServiceControl: Jobs of launchd are controlled through the command, states and process ids are read from the output of print" )
    try
    {
        TESTFW::CScopedTestDir scratch( "gucefCORE_TestApp_ServiceControlLaunchd" );
        const CORE::CString scriptPath = CORE::CombinePath( scratch.GetPath(), "fakelaunchctl" );
        ASSERT_TRUE( WriteFakeLaunchctl( scriptPath, scratch.GetPath() ) );
        ASSERT_TRUE( WriteTextFile( CORE::CombinePath( scratch.GetPath(), "com.example.plain.job" ), "plain" ) );

        CORE::CSystemServiceControl control;
        control.SetFlavor( CORE::CSystemServiceControl::FLAVOR_LAUNCHD );
        ASSERT_TRUE( CORE::CSystemServiceControl::FLAVOR_LAUNCHD == control.GetFlavor() );
        ASSERT_TRUE( control.GetControlCommand() == "launchctl" );          // the default command follows the flavor
        control.SetControlCommand( scriptPath );

        CORE::CIServiceControl::TServiceState state = CORE::CIServiceControl::SERVICESTATE_UNKNOWN;
        CORE::TProcessId pid = 0;

        // a job that is not loaded is not installed, which is an answer and no failure
        ASSERT_TRUE( control.GetState( "com.example.ghost", state ) );
        ASSERT_TRUE( CORE::CIServiceControl::SERVICESTATE_NOT_INSTALLED == state );
        ASSERT_TRUE( control.Stop( "com.example.ghost", 2000 ) );
        ASSERT_FALSE( control.Start( "com.example.ghost", 2000 ) );
        ASSERT_FALSE( control.GetMainProcessId( "com.example.ghost", pid ) );

        ASSERT_TRUE( control.GetState( "com.example.plain", state ) );
        ASSERT_TRUE( CORE::CIServiceControl::SERVICESTATE_STOPPED == state );
        ASSERT_FALSE( control.GetMainProcessId( "com.example.plain", pid ) );

        ASSERT_TRUE( control.Start( "com.example.plain", 5000 ) );
        ASSERT_TRUE( control.GetState( "com.example.plain", state ) );
        ASSERT_TRUE( CORE::CIServiceControl::SERVICESTATE_RUNNING == state );
        ASSERT_TRUE( control.GetMainProcessId( "com.example.plain", pid ) );
        ASSERT_TRUE( 4343 == pid );

        // a job that runs is not started again
        ASSERT_TRUE( control.Start( "com.example.plain", 5000 ) );

        ASSERT_TRUE( control.Stop( "com.example.plain", 5000 ) );
        ASSERT_TRUE( control.GetState( "com.example.plain", state ) );
        ASSERT_TRUE( CORE::CIServiceControl::SERVICESTATE_STOPPED == state );

        // the commands that were given: the system domain, kickstart to start and stop to stop
        CORE::CString calls;
        ASSERT_TRUE( CORE::LoadTextFileAsString( CORE::CombinePath( scratch.GetPath(), "calls.log" ), calls, false ) );
        ASSERT_TRUE( calls.HasSubstr( "print system/com.example.plain" ) >= 0 );
        ASSERT_TRUE( calls.HasSubstr( "kickstart system/com.example.plain" ) >= 0 );
        ASSERT_TRUE( calls.HasSubstr( "stop com.example.plain" ) >= 0 );
        ASSERT_TRUE( calls.HasSubstr( "--user" ) < 0 );

        // a job that stopped with an error
        ASSERT_TRUE( WriteTextFile( CORE::CombinePath( scratch.GetPath(), "com.example.plain.exit" ), "78" ) );
        ASSERT_TRUE( control.GetState( "com.example.plain", state ) );
        ASSERT_TRUE( CORE::CIServiceControl::SERVICESTATE_FAILED == state );
        ASSERT_TRUE( control.Stop( "com.example.plain", 2000 ) );

        // the user scope names the job in the session of the user
        control.SetScope( CORE::CSystemServiceControl::SCOPE_USER );
        ASSERT_TRUE( control.GetState( "com.example.plain", state ) );
        ASSERT_TRUE( CORE::LoadTextFileAsString( CORE::CombinePath( scratch.GetPath(), "calls.log" ), calls, false ) );
        ASSERT_TRUE( calls.HasSubstr( "print gui/" ) >= 0 );
        ASSERT_TRUE( calls.HasSubstr( "/com.example.plain" ) >= 0 );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "ServiceControl: Start of a job of launchd waits for a job that takes its time, and gives up on one that never gets there" )
    try
    {
        TESTFW::CScopedTestDir scratch( "gucefCORE_TestApp_ServiceControlLaunchdWait" );
        const CORE::CString scriptPath = CORE::CombinePath( scratch.GetPath(), "fakelaunchctl" );
        ASSERT_TRUE( WriteFakeLaunchctl( scriptPath, scratch.GetPath() ) );
        ASSERT_TRUE( WriteTextFile( CORE::CombinePath( scratch.GetPath(), "slowone.job" ), "slow" ) );
        ASSERT_TRUE( WriteTextFile( CORE::CombinePath( scratch.GetPath(), "stuckone.job" ), "stuck" ) );
        ASSERT_TRUE( WriteTextFile( CORE::CombinePath( scratch.GetPath(), "failone.job" ), "failstart" ) );

        CORE::CSystemServiceControl control;
        control.SetFlavor( CORE::CSystemServiceControl::FLAVOR_LAUNCHD );
        control.SetControlCommand( scriptPath );

        CORE::CIServiceControl::TServiceState state = CORE::CIServiceControl::SERVICESTATE_UNKNOWN;

        UInt64 start = MT::PrecisionTickCount();
        ASSERT_TRUE( control.Start( "slowone", 10000 ) );
        ASSERT_TRUE( MT::PrecisionTimerTicksToMs( MT::PrecisionTickCount() - start ) >= 300 );
        ASSERT_TRUE( control.GetState( "slowone", state ) );
        ASSERT_TRUE( CORE::CIServiceControl::SERVICESTATE_RUNNING == state );

        ASSERT_FALSE( control.Start( "stuckone", 600 ) );
        ASSERT_TRUE( control.GetState( "stuckone", state ) );
        ASSERT_TRUE( CORE::CIServiceControl::SERVICESTATE_START_PENDING == state );

        ASSERT_FALSE( control.Start( "failone", 2000 ) );

        // restart through the interface
        ASSERT_TRUE( control.Restart( "slowone", 10000 ) );
        ASSERT_TRUE( control.GetState( "slowone", state ) );
        ASSERT_TRUE( CORE::CIServiceControl::SERVICESTATE_RUNNING == state );

        // names that are no names never reach the command
        ASSERT_FALSE( control.Start( "-p", 500 ) );
        ASSERT_FALSE( control.GetState( "a b", state ) );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    #endif
}

#endif

/*-------------------------------------------------------------------------*/

void
PerformServiceControlTests( void )
{GUCEF_TRACE;

    GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "COMMENCING ServiceControl TESTS" );

    GUCEF_TESTFW_SUITE_SCOPE( "ServiceControl" );

    PerformInterfaceTests();

    #if ( GUCEF_PLATFORM != GUCEF_PLATFORM_MSWIN )
    PerformSystemControlTests();
    #endif
}

/*-------------------------------------------------------------------------*/
