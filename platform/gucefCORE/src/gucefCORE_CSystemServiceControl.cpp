/*
 *  gucefCORE: GUCEF module providing O/S abstraction and generic solutions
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

#include "gucef_platform.h"

#if ( GUCEF_PLATFORM == GUCEF_PLATFORM_MSWIN )
  #include <windows.h>
  #include <winsvc.h>               /* the service control manager */
#endif

/** The systems that are controlled through a command line tool: systemctl (systemd) or launchctl (launchd) */
#if ( ( GUCEF_PLATFORM == GUCEF_PLATFORM_LINUX ) || ( GUCEF_PLATFORM == GUCEF_PLATFORM_ANDROID ) || ( GUCEF_PLATFORM == GUCEF_PLATFORM_MACOS ) )
  #define GUCEF_CORE_SERVICECONTROL_POSIX 1
  #include <unistd.h>               /* getuid() */
#endif

#ifndef GUCEF_MT_DVMTOSWRAP_H
#include "gucefMT_dvmtoswrap.h"
#define GUCEF_MT_DVMTOSWRAP_H
#endif /* GUCEF_MT_DVMTOSWRAP_H ? */

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#include "gucefCORE_CSystemServiceControl.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace CORE {

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

/*-------------------------------------------------------------------------*/

/** How often the state is looked at while waiting for a state, in milliseconds */
static const UInt32 StatePollIntervalInMs = 100;

/** The exit code of launchctl for a job that is not loaded in the domain: "Could not find service" */
static const Int32 LaunchdExitCodeNotFound = 113;

/*-------------------------------------------------------------------------*/

bool
IsStopState( CIServiceControl::TServiceState state )
{GUCEF_TRACE;

    return CIServiceControl::SERVICESTATE_STOPPED == state       ||
           CIServiceControl::SERVICESTATE_NOT_INSTALLED == state ||
           CIServiceControl::SERVICESTATE_FAILED == state        ;
}

/*-------------------------------------------------------------------------*/

#if defined( GUCEF_CORE_SERVICECONTROL_POSIX )

/** The value of "Name=value" in the text of 'systemctl show'; false when the property is not in the text */
bool
FindProperty( const CString::StringVector& lines, const CString& name, CString& value )
{GUCEF_TRACE;

    const CString prefix = name + '=';
    for ( CString::StringVector::const_iterator i = lines.begin(); i != lines.end(); ++i )
    {
        const CString& line = (*i);
        // the prefix is the name of a property: compared as bytes with the line, which may hold anything
        if ( ::strncmp( line.C_String(), prefix.C_String(), ( prefix.ByteSize() > 0 ? prefix.ByteSize() - 1 : 0 ) ) == 0 )
        {
            value = line.CutChars( prefix.Length(), true );
            return true;
        }
    }
    return false;
}

/**
 *  Reads the text of 'launchctl print <domain>/<label>': the first "state = ..." line gives the state of the job, the
 *  first "pid = ..." line its process and "last exit status = ..." how the job ended the last time.
 *  @return false when there is no state line in the text
 */
bool
ParseLaunchdPrint( const CString& text, CIServiceControl::TServiceState& state, TProcessId& processId )
{GUCEF_TRACE;

    state = CIServiceControl::SERVICESTATE_UNKNOWN;
    processId = 0;

    bool haveState = false;
    bool havePid = false;
    CString stateText;
    CString exitStatusText;

    const CString::StringVector lines = text.ParseElements( '\n', false );
    for ( CString::StringVector::const_iterator i = lines.begin(); i != lines.end(); ++i )
    {
        const CString line = (*i).Trim( true ).Trim( false );
        if ( !haveState && line.StartsWith( "state = " ) )
        {
            stateText = line.CutChars( 8, true );
            haveState = true;
        }
        else
        if ( !havePid && line.StartsWith( "pid = " ) )
        {
            processId = (TProcessId) StringToUInt32( line.CutChars( 6, true ), 0 );
            havePid = true;
        }
        else
        if ( exitStatusText.IsNULLOrEmpty() && line.StartsWith( "last exit status = " ) )
            exitStatusText = line.CutChars( 19, true );
    }
    if ( !haveState )
        return false;

    if ( stateText == "running" )
        state = CIServiceControl::SERVICESTATE_RUNNING;
    else
    if ( stateText == "spawn scheduled" || stateText == "spawning" )
        state = CIServiceControl::SERVICESTATE_START_PENDING;
    else
    if ( !exitStatusText.IsNULLOrEmpty() && exitStatusText != "0" && exitStatusText != "(never exited)" )
        state = CIServiceControl::SERVICESTATE_FAILED;     // not running, and it ended with an error the last time
    else
        state = CIServiceControl::SERVICESTATE_STOPPED;    // "not running", "waiting" for its trigger

    if ( CIServiceControl::SERVICESTATE_RUNNING != state )
        processId = 0;
    return true;
}

#endif

/*-------------------------------------------------------------------------*/

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CSystemServiceControl::CSystemServiceControl( void )
    : CIServiceControl()
    , m_scope( SCOPE_SYSTEM )
    , m_flavor( FLAVOR_AUTOMATIC )
    , m_controlCommand( "systemctl" )
{GUCEF_TRACE;

    #if ( GUCEF_PLATFORM == GUCEF_PLATFORM_MACOS )
    m_controlCommand = "launchctl";
    #endif
}

/*-------------------------------------------------------------------------*/

CSystemServiceControl::~CSystemServiceControl()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

void
CSystemServiceControl::SetScope( TScope scope )
{GUCEF_TRACE;

    m_scope = scope;
}

/*-------------------------------------------------------------------------*/

CSystemServiceControl::TScope
CSystemServiceControl::GetScope( void ) const
{GUCEF_TRACE;

    return m_scope;
}

/*-------------------------------------------------------------------------*/

void
CSystemServiceControl::SetFlavor( TFlavor flavor )
{GUCEF_TRACE;

    m_flavor = flavor;
    if ( FLAVOR_LAUNCHD == flavor && m_controlCommand == "systemctl" )
        m_controlCommand = "launchctl";
    else
    if ( FLAVOR_SYSTEMD == flavor && m_controlCommand == "launchctl" )
        m_controlCommand = "systemctl";
}

/*-------------------------------------------------------------------------*/

CSystemServiceControl::TFlavor
CSystemServiceControl::GetFlavor( void ) const
{GUCEF_TRACE;

    return m_flavor;
}

/*-------------------------------------------------------------------------*/

bool
CSystemServiceControl::IsLaunchd( void ) const
{GUCEF_TRACE;

    if ( FLAVOR_LAUNCHD == m_flavor )
        return true;
    if ( FLAVOR_SYSTEMD == m_flavor )
        return false;

    #if ( GUCEF_PLATFORM == GUCEF_PLATFORM_MACOS )
    return true;
    #else
    return false;
    #endif
}

/*-------------------------------------------------------------------------*/

void
CSystemServiceControl::SetControlCommand( const CString& command )
{GUCEF_TRACE;

    m_controlCommand = command;
}

/*-------------------------------------------------------------------------*/

const CString&
CSystemServiceControl::GetControlCommand( void ) const
{GUCEF_TRACE;

    return m_controlCommand;
}

/*-------------------------------------------------------------------------*/

#if defined( GUCEF_CORE_SERVICECONTROL_POSIX )

bool
CSystemServiceControl::RunControlCommand( const CProcess::TStringVector& arguments ,
                                          UInt32 timeoutInMs                       ,
                                          CString& output                          ,
                                          Int32& exitCode                          )
{GUCEF_TRACE;

    CProcess::TStringVector fullArguments;
    if ( SCOPE_USER == m_scope && !IsLaunchd() )
        fullArguments.push_back( "--user" );
    fullArguments.insert( fullArguments.end(), arguments.begin(), arguments.end() );

    CProcess process;
    if ( !process.LaunchWithPipes( m_controlCommand, fullArguments, false, true, true ) )
    {
        GUCEF_ERROR_LOG( LOGLEVEL_NORMAL, "CSystemServiceControl: Failed to run \"" << m_controlCommand << "\"" );
        return false;
    }

    output.Clear();
    CProcessPipe* outPipe = process.GetStdoutPipe();
    CProcessPipe* errPipe = process.GetStderrPipe();
    bool outOpen = GUCEF_NULL != outPipe;
    bool errOpen = GUCEF_NULL != errPipe;
    CString errorText;
    char buffer[ 4096 ];

    const UInt64 startTicks = MT::PrecisionTickCount();
    while ( outOpen || errOpen )
    {
        if ( MT::PrecisionTimerTicksToMs( MT::PrecisionTickCount() - startTicks ) >= timeoutInMs )
        {
            GUCEF_ERROR_LOG( LOGLEVEL_NORMAL, "CSystemServiceControl: \"" << m_controlCommand << "\" did not finish in " << timeoutInMs << " ms" );
            process.Terminate( false );
            return false;
        }

        if ( outOpen && outPipe->WaitForData( 20 ) )
        {
            const UInt32 got = outPipe->ReadSome( buffer, sizeof( buffer ) );
            if ( 0 == got )
                outOpen = false;
            else
                output.Append( buffer, got );
        }
        if ( errOpen && errPipe->WaitForData( 0 ) )
        {
            const UInt32 got = errPipe->ReadSome( buffer, sizeof( buffer ) );
            if ( 0 == got )
                errOpen = false;
            else
            if ( errorText.Length() < 4096 )
                errorText.Append( buffer, got );
        }
    }

    const UInt64 usedMs = MT::PrecisionTimerTicksToMs( MT::PrecisionTickCount() - startTicks );
    const UInt32 remainingMs = usedMs >= timeoutInMs ? 1 : (UInt32) ( timeoutInMs - usedMs );
    if ( !process.WaitForExit( remainingMs, exitCode ) )
    {
        process.Terminate( false );
        return false;
    }

    if ( 0 != exitCode && !errorText.IsNULLOrEmpty() )
        GUCEF_DEBUG_LOG( LOGLEVEL_NORMAL, "CSystemServiceControl: \"" << m_controlCommand << "\" ended with " << exitCode << ": " << errorText );
    return true;
}

/*-------------------------------------------------------------------------*/

CString
CSystemServiceControl::MakeLaunchdTarget( const CString& serviceName ) const
{GUCEF_TRACE;

    // the system domain for the jobs of the system, the graphical session of the user for the jobs of the user
    if ( SCOPE_USER == m_scope )
        return "gui/" + UInt32ToString( (UInt32) ::getuid() ) + "/" + serviceName;
    return "system/" + serviceName;
}

/*-------------------------------------------------------------------------*/

bool
CSystemServiceControl::QueryUnit( const CString& serviceName ,
                                  TServiceState& state       ,
                                  TProcessId& processId      )
{GUCEF_TRACE;

    state = SERVICESTATE_UNKNOWN;
    processId = 0;
    if ( !IsValidServiceName( serviceName ) )
        return false;

    if ( IsLaunchd() )
    {
        // 'launchctl print' of the job in its domain: the exit code 113 is "could not find service"
        CProcess::TStringVector launchdArguments;
        launchdArguments.push_back( "print" );
        launchdArguments.push_back( MakeLaunchdTarget( serviceName ) );

        CString launchdOutput;
        Int32 launchdExitCode = 0;
        if ( !RunControlCommand( launchdArguments, 15000, launchdOutput, launchdExitCode ) )
            return false;
        if ( LaunchdExitCodeNotFound == launchdExitCode )
        {
            state = SERVICESTATE_NOT_INSTALLED;
            return true;
        }
        if ( 0 != launchdExitCode )
            return false;
        return ParseLaunchdPrint( launchdOutput, state, processId );
    }

    CProcess::TStringVector arguments;
    arguments.push_back( "show" );
    arguments.push_back( "-p" );
    arguments.push_back( "LoadState" );
    arguments.push_back( "-p" );
    arguments.push_back( "ActiveState" );
    arguments.push_back( "-p" );
    arguments.push_back( "MainPID" );
    arguments.push_back( serviceName );

    CString output;
    Int32 exitCode = 0;
    if ( !RunControlCommand( arguments, 15000, output, exitCode ) || 0 != exitCode )
        return false;

    const CString::StringVector lines = output.ParseElements( '\n', false );
    CString loadState, activeState, mainPid;
    FindProperty( lines, "LoadState", loadState );
    FindProperty( lines, "ActiveState", activeState );
    FindProperty( lines, "MainPID", mainPid );

    if ( loadState == "not-found" )
        state = SERVICESTATE_NOT_INSTALLED;
    else
    if ( activeState == "active" || activeState == "reloading" )
        state = SERVICESTATE_RUNNING;
    else
    if ( activeState == "activating" )
        state = SERVICESTATE_START_PENDING;
    else
    if ( activeState == "deactivating" )
        state = SERVICESTATE_STOP_PENDING;
    else
    if ( activeState == "inactive" )
        state = SERVICESTATE_STOPPED;
    else
    if ( activeState == "failed" )
        state = SERVICESTATE_FAILED;
    else
        return false;

    processId = (TProcessId) StringToUInt32( mainPid, 0 );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CSystemServiceControl::WaitForState( const CString& serviceName ,
                                     bool wantRunning           ,
                                     UInt32 timeoutInMs         )
{GUCEF_TRACE;

    const UInt64 startTicks = MT::PrecisionTickCount();
    for (;;)
    {
        TServiceState state = SERVICESTATE_UNKNOWN;
        TProcessId processId = 0;
        if ( QueryUnit( serviceName, state, processId ) )
        {
            if ( wantRunning ? SERVICESTATE_RUNNING == state : IsStopState( state ) )
                return true;
        }
        if ( MT::PrecisionTimerTicksToMs( MT::PrecisionTickCount() - startTicks ) >= timeoutInMs )
            return false;
        MT::PrecisionDelay( StatePollIntervalInMs );
    }
}

#endif

/*-------------------------------------------------------------------------*/

bool
CSystemServiceControl::GetState( const CString& serviceName, TServiceState& state )
{GUCEF_TRACE;

    state = SERVICESTATE_UNKNOWN;

    #if defined( GUCEF_CORE_SERVICECONTROL_POSIX )

    TProcessId processId = 0;
    return QueryUnit( serviceName, state, processId );

    #elif ( GUCEF_PLATFORM == GUCEF_PLATFORM_MSWIN )

    if ( !IsValidServiceName( serviceName ) )
        return false;

    SC_HANDLE manager = ::OpenSCManagerA( GUCEF_NULL, GUCEF_NULL, SC_MANAGER_CONNECT );
    if ( GUCEF_NULL == manager )
        return false;

    bool success = false;
    SC_HANDLE service = ::OpenServiceA( manager, serviceName.C_String(), SERVICE_QUERY_STATUS );
    if ( GUCEF_NULL == service )
    {
        if ( ERROR_SERVICE_DOES_NOT_EXIST == ::GetLastError() )
        {
            state = SERVICESTATE_NOT_INSTALLED;
            success = true;
        }
    }
    else
    {
        SERVICE_STATUS_PROCESS status;
        DWORD needed = 0;
        if ( ::QueryServiceStatusEx( service, SC_STATUS_PROCESS_INFO, (LPBYTE) &status, sizeof( status ), &needed ) )
        {
            success = true;
            switch ( status.dwCurrentState )
            {
                case SERVICE_STOPPED          : state = SERVICESTATE_STOPPED; break;
                case SERVICE_START_PENDING    : state = SERVICESTATE_START_PENDING; break;
                case SERVICE_CONTINUE_PENDING : state = SERVICESTATE_START_PENDING; break;
                case SERVICE_RUNNING          : state = SERVICESTATE_RUNNING; break;
                case SERVICE_STOP_PENDING     : state = SERVICESTATE_STOP_PENDING; break;
                case SERVICE_PAUSE_PENDING    : state = SERVICESTATE_RUNNING; break;
                case SERVICE_PAUSED           : state = SERVICESTATE_PAUSED; break;
                default                       : success = false; break;
            }
        }
        ::CloseServiceHandle( service );
    }
    ::CloseServiceHandle( manager );
    return success;

    #else

    GUCEF_WARNING_LOG( LOGLEVEL_NORMAL, "CSystemServiceControl::GetState: Platform has no supported implementation" );
    return false;

    #endif
}

/*-------------------------------------------------------------------------*/

bool
CSystemServiceControl::GetMainProcessId( const CString& serviceName, TProcessId& processId )
{GUCEF_TRACE;

    processId = 0;

    #if defined( GUCEF_CORE_SERVICECONTROL_POSIX )

    TServiceState state = SERVICESTATE_UNKNOWN;
    if ( !QueryUnit( serviceName, state, processId ) )
        return false;
    return SERVICESTATE_RUNNING == state && 0 != processId;

    #elif ( GUCEF_PLATFORM == GUCEF_PLATFORM_MSWIN )

    if ( !IsValidServiceName( serviceName ) )
        return false;

    SC_HANDLE manager = ::OpenSCManagerA( GUCEF_NULL, GUCEF_NULL, SC_MANAGER_CONNECT );
    if ( GUCEF_NULL == manager )
        return false;

    bool success = false;
    SC_HANDLE service = ::OpenServiceA( manager, serviceName.C_String(), SERVICE_QUERY_STATUS );
    if ( GUCEF_NULL != service )
    {
        SERVICE_STATUS_PROCESS status;
        DWORD needed = 0;
        if ( ::QueryServiceStatusEx( service, SC_STATUS_PROCESS_INFO, (LPBYTE) &status, sizeof( status ), &needed ) )
        {
            processId = (TProcessId) status.dwProcessId;
            success = SERVICE_RUNNING == status.dwCurrentState && 0 != status.dwProcessId;
        }
        ::CloseServiceHandle( service );
    }
    ::CloseServiceHandle( manager );
    return success;

    #else

    GUCEF_WARNING_LOG( LOGLEVEL_NORMAL, "CSystemServiceControl::GetMainProcessId: Platform has no supported implementation" );
    return false;

    #endif
}

/*-------------------------------------------------------------------------*/

bool
CSystemServiceControl::Start( const CString& serviceName, UInt32 timeoutInMs )
{GUCEF_TRACE;

    #if defined( GUCEF_CORE_SERVICECONTROL_POSIX )

    if ( !IsValidServiceName( serviceName ) )
        return false;

    TServiceState state = SERVICESTATE_UNKNOWN;
    TProcessId processId = 0;
    if ( QueryUnit( serviceName, state, processId ) && SERVICESTATE_RUNNING == state )
        return true;

    // a job that is loaded is started with 'kickstart', which does not wait for it
    CProcess::TStringVector arguments;
    if ( IsLaunchd() )
    {
        arguments.push_back( "kickstart" );
        arguments.push_back( MakeLaunchdTarget( serviceName ) );
    }
    else
    {
        arguments.push_back( "start" );
        arguments.push_back( serviceName );
    }
    CString output;
    Int32 exitCode = 0;
    if ( !RunControlCommand( arguments, timeoutInMs, output, exitCode ) || 0 != exitCode )
        return false;

    return WaitForState( serviceName, true, timeoutInMs );

    #elif ( GUCEF_PLATFORM == GUCEF_PLATFORM_MSWIN )

    if ( !IsValidServiceName( serviceName ) )
        return false;

    SC_HANDLE manager = ::OpenSCManagerA( GUCEF_NULL, GUCEF_NULL, SC_MANAGER_CONNECT );
    if ( GUCEF_NULL == manager )
        return false;

    bool started = false;
    SC_HANDLE service = ::OpenServiceA( manager, serviceName.C_String(), SERVICE_QUERY_STATUS | SERVICE_START );
    if ( GUCEF_NULL != service )
    {
        if ( ::StartServiceA( service, 0, GUCEF_NULL ) || ERROR_SERVICE_ALREADY_RUNNING == ::GetLastError() )
            started = true;
        else
            GUCEF_ERROR_LOG( LOGLEVEL_NORMAL, "CSystemServiceControl: Failed to start service \"" << serviceName << "\", error " << (UInt32) ::GetLastError() );
        ::CloseServiceHandle( service );
    }
    ::CloseServiceHandle( manager );
    if ( !started )
        return false;

    const UInt64 startTicks = MT::PrecisionTickCount();
    for (;;)
    {
        TServiceState state = SERVICESTATE_UNKNOWN;
        if ( GetState( serviceName, state ) && SERVICESTATE_RUNNING == state )
            return true;
        if ( MT::PrecisionTimerTicksToMs( MT::PrecisionTickCount() - startTicks ) >= timeoutInMs )
            return false;
        MT::PrecisionDelay( StatePollIntervalInMs );
    }

    #else

    GUCEF_WARNING_LOG( LOGLEVEL_NORMAL, "CSystemServiceControl::Start: Platform has no supported implementation" );
    return false;

    #endif
}

/*-------------------------------------------------------------------------*/

bool
CSystemServiceControl::Stop( const CString& serviceName, UInt32 timeoutInMs )
{GUCEF_TRACE;

    #if defined( GUCEF_CORE_SERVICECONTROL_POSIX )

    if ( !IsValidServiceName( serviceName ) )
        return false;

    TServiceState state = SERVICESTATE_UNKNOWN;
    TProcessId processId = 0;
    if ( QueryUnit( serviceName, state, processId ) && IsStopState( state ) )
        return true;

    // 'stop' of launchctl ends the job as it runs; a job that is kept alive by its definition is started again by launchd
    CProcess::TStringVector arguments;
    arguments.push_back( "stop" );
    arguments.push_back( serviceName );
    CString output;
    Int32 exitCode = 0;
    if ( !RunControlCommand( arguments, timeoutInMs, output, exitCode ) || 0 != exitCode )
        return false;

    return WaitForState( serviceName, false, timeoutInMs );

    #elif ( GUCEF_PLATFORM == GUCEF_PLATFORM_MSWIN )

    if ( !IsValidServiceName( serviceName ) )
        return false;

    TServiceState state = SERVICESTATE_UNKNOWN;
    if ( GetState( serviceName, state ) && IsStopState( state ) )
        return true;

    SC_HANDLE manager = ::OpenSCManagerA( GUCEF_NULL, GUCEF_NULL, SC_MANAGER_CONNECT );
    if ( GUCEF_NULL == manager )
        return false;

    bool requested = false;
    SC_HANDLE service = ::OpenServiceA( manager, serviceName.C_String(), SERVICE_QUERY_STATUS | SERVICE_STOP );
    if ( GUCEF_NULL != service )
    {
        SERVICE_STATUS status;
        if ( ::ControlService( service, SERVICE_CONTROL_STOP, &status ) || ERROR_SERVICE_NOT_ACTIVE == ::GetLastError() )
            requested = true;
        else
            GUCEF_ERROR_LOG( LOGLEVEL_NORMAL, "CSystemServiceControl: Failed to stop service \"" << serviceName << "\", error " << (UInt32) ::GetLastError() );
        ::CloseServiceHandle( service );
    }
    ::CloseServiceHandle( manager );
    if ( !requested )
        return false;

    const UInt64 startTicks = MT::PrecisionTickCount();
    for (;;)
    {
        if ( GetState( serviceName, state ) && IsStopState( state ) )
            return true;
        if ( MT::PrecisionTimerTicksToMs( MT::PrecisionTickCount() - startTicks ) >= timeoutInMs )
            return false;
        MT::PrecisionDelay( StatePollIntervalInMs );
    }

    #else

    GUCEF_WARNING_LOG( LOGLEVEL_NORMAL, "CSystemServiceControl::Stop: Platform has no supported implementation" );
    return false;

    #endif
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace CORE */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
