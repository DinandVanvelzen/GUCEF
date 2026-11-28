/*
 *  gucefPRODMAN: GUCEF module providing product management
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

#ifndef GUCEF_MT_CSCOPEMUTEX_H
#include "gucefMT_CScopeMutex.h"
#define GUCEF_MT_CSCOPEMUTEX_H
#endif /* GUCEF_MT_CSCOPEMUTEX_H ? */

#ifndef GUCEF_MT_DVMTOSWRAP_H
#include "gucefMT_dvmtoswrap.h"
#define GUCEF_MT_DVMTOSWRAP_H
#endif /* GUCEF_MT_DVMTOSWRAP_H ? */

#ifndef GUCEF_CORE_DVCPPOSWRAP_H
#include "DVCPPOSWRAP.h"
#define GUCEF_CORE_DVCPPOSWRAP_H
#endif /* GUCEF_CORE_DVCPPOSWRAP_H ? */

#ifndef GUCEF_CORE_CIMONOTONICCLOCK_H
#include "gucefCORE_CIMonotonicClock.h"
#define GUCEF_CORE_CIMONOTONICCLOCK_H
#endif /* GUCEF_CORE_CIMONOTONICCLOCK_H ? */

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#include "gucefPRODMAN_CServiceTargetControl.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace PRODMAN {

/*-------------------------------------------------------------------------//
//                                                                         //
//      GLOBAL VARS                                                        //
//                                                                         //
//-------------------------------------------------------------------------*/

const UInt32 CServiceTargetControl::ForcedStopConfirmTimeoutMs;

static const UInt32 ProcessPollIntervalMs = 10;

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

UInt64
MonotonicNowMs( void )
{GUCEF_TRACE;

    return CORE::CSystemMonotonicClock::Instance().GetMonotonicTimeInMs();
}

/*-------------------------------------------------------------------------*/

/** The processes whose image is below the directory, without the excluded one */
bool
ListProcesses( const CORE::CString& directory, CORE::TProcessId excluded, CORE::TProcessIdVector& pids )
{GUCEF_TRACE;

    pids.clear();
    CORE::TProcessIdVector found;
    if ( !CORE::FindProcessesByImagePath( directory, CORE::PROCESSIMAGEMATCH_UNDER_DIRECTORY, found ) )
        return false;
    for ( size_t i=0; i<found.size(); ++i )
        if ( found[ i ] != excluded )
            pids.push_back( found[ i ] );
    return true;
}

/*-------------------------------------------------------------------------*/

CORE::CString
PidsToString( const CORE::TProcessIdVector& pids )
{GUCEF_TRACE;

    CORE::CString text;
    for ( size_t i=0; i<pids.size(); ++i )
        text += ( 0 == i ? "" : ", " ) + CORE::ToString( (UInt64) pids[ i ] );
    return text;
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CServiceTargetControl::CServiceTargetControl( const CUpdateTargetSettings& settings, CORE::CIServiceControl* serviceControl )
    : PATCHER::IUpdateTargetControl()
    , m_settings( settings )
    , m_serviceControl( serviceControl )
    , m_excludedPid( 0 )
    , m_forcedStops( 0 )
    , m_lastOutcome()
    , m_lock()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CServiceTargetControl::~CServiceTargetControl()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

void
CServiceTargetControl::SetExcludedProcessId( CORE::TProcessId pid )
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_lock );
    m_excludedPid = pid;
}

/*-------------------------------------------------------------------------*/

const CUpdateTargetSettings&
CServiceTargetControl::GetSettings( void ) const
{GUCEF_TRACE;

    return m_settings;
}

/*-------------------------------------------------------------------------*/

UInt32
CServiceTargetControl::GetForcedStopCount( void ) const
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_lock );
    return m_forcedStops;
}

/*-------------------------------------------------------------------------*/

CORE::CString
CServiceTargetControl::GetLastOutcome( void ) const
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_lock );
    return m_lastOutcome;
}

/*-------------------------------------------------------------------------*/

void
CServiceTargetControl::SetOutcome( const CORE::CString& outcome, bool forced )
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_lock );
    m_lastOutcome = outcome;
    if ( forced )
        ++m_forcedStops;
}

/*-------------------------------------------------------------------------*/

bool
CServiceTargetControl::StopTarget( CORE::CString& reason )
{GUCEF_TRACE;

    reason.Clear();
    switch ( m_settings.kind )
    {
        case CUpdateTargetSettings::TARGETKIND_SERVICE: return StopService( reason );
        case CUpdateTargetSettings::TARGETKIND_PROCESS: return StopProcesses( reason );
        default:
        {
            SetOutcome( "nothing to stop for a target of the kind " + CORE::CString( CUpdateTargetSettings::TargetKindToString( m_settings.kind ) ), false );
            return true;
        }
    }
}

/*-------------------------------------------------------------------------*/

bool
CServiceTargetControl::StartTarget( CORE::CString& reason )
{GUCEF_TRACE;

    reason.Clear();
    if ( CUpdateTargetSettings::TARGETKIND_SERVICE != m_settings.kind )
    {
        // a process is started by its owner, a stdio client by its clients: the updater only switches the files
        SetOutcome( "nothing to start for a target of the kind " + CORE::CString( CUpdateTargetSettings::TargetKindToString( m_settings.kind ) ), false );
        return true;
    }
    if ( GUCEF_NULL == m_serviceControl )
    {
        reason = "the target \"" + m_settings.id + "\" is a service but there is no service control";
        SetOutcome( reason, false );
        return false;
    }
    if ( !m_serviceControl->Start( m_settings.serviceName, m_settings.startTimeoutMs ) )
    {
        reason = "the service \"" + m_settings.serviceName + "\" of the target \"" + m_settings.id + "\" did not start within " +
                 CORE::ToString( m_settings.startTimeoutMs ) + " ms";
        SetOutcome( reason, false );
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, "ServiceTargetControl: " << reason );
        return false;
    }
    SetOutcome( "the service \"" + m_settings.serviceName + "\" runs", false );
    GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "ServiceTargetControl: The service \"" << m_settings.serviceName << "\" of the target \"" << m_settings.id << "\" runs" );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CServiceTargetControl::StopService( CORE::CString& reason )
{GUCEF_TRACE;

    const CORE::CString& name = m_settings.serviceName;
    if ( GUCEF_NULL == m_serviceControl )
    {
        reason = "the target \"" + m_settings.id + "\" is a service but there is no service control";
        SetOutcome( reason, false );
        return false;
    }
    if ( m_serviceControl->Stop( name, m_settings.gracefulStopTimeoutMs ) )
    {
        SetOutcome( "the service \"" + name + "\" stopped", false );
        GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "ServiceTargetControl: The service \"" << name << "\" of the target \"" << m_settings.id << "\" stopped" );
        return true;
    }

    const CORE::CString notStopped = "the service \"" + name + "\" of the target \"" + m_settings.id + "\" did not stop within " +
                                     CORE::ToString( m_settings.gracefulStopTimeoutMs ) + " ms";
    if ( !m_settings.forceAfterTimeout )
    {
        reason = notStopped + " and the settings do not allow a forced stop";
        SetOutcome( reason, false );
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, "ServiceTargetControl: " << reason );
        return false;
    }

    CORE::TProcessId pid = 0;
    if ( !m_serviceControl->GetMainProcessId( name, pid ) || 0 == pid )
    {
        // no main process: it may have ended right after the timeout
        CORE::CIServiceControl::TServiceState state = CORE::CIServiceControl::SERVICESTATE_UNKNOWN;
        if ( m_serviceControl->GetState( name, state ) &&
             ( CORE::CIServiceControl::SERVICESTATE_STOPPED == state || CORE::CIServiceControl::SERVICESTATE_NOT_INSTALLED == state ||
               CORE::CIServiceControl::SERVICESTATE_FAILED == state ) )
        {
            SetOutcome( "the service \"" + name + "\" stopped late", false );
            return true;
        }
        reason = notStopped + " and its main process is not known, so it cannot be ended by force";
        SetOutcome( reason, false );
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, "ServiceTargetControl: " << reason );
        return false;
    }

    GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "ServiceTargetControl: " << notStopped << ", its main process " << (UInt64) pid << " is ended by force" );
    if ( !CORE::TerminateProcessById( pid, false, 0, m_settings.forcedStopWaitMs ) )
    {
        reason = notStopped + " and its main process " + CORE::ToString( (UInt64) pid ) + " could not be ended by force (not permitted, or it did not end in " +
                 CORE::ToString( m_settings.forcedStopWaitMs ) + " ms)";
        SetOutcome( reason, false );
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, "ServiceTargetControl: " << reason );
        return false;
    }

    // the service manager sees its main process gone: a stop now settles the state it reports
    if ( !m_serviceControl->Stop( name, ForcedStopConfirmTimeoutMs ) )
    {
        reason = notStopped + "; its main process " + CORE::ToString( (UInt64) pid ) + " was ended by force but the service manager does not report the service stopped";
        SetOutcome( reason, true );
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, "ServiceTargetControl: " << reason );
        return false;
    }
    SetOutcome( "the service \"" + name + "\" was stopped by ending its main process " + CORE::ToString( (UInt64) pid ) + " by force", true );
    GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "ServiceTargetControl: The service \"" << name << "\" was stopped by force" );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CServiceTargetControl::StopProcesses( CORE::CString& reason )
{GUCEF_TRACE;

    const CORE::CString& directory = m_settings.processImageDirectory;
    CORE::TProcessId excluded = 0;
    {
        MT::CScopeMutex lock( m_lock );
        excluded = m_excludedPid;
    }

    // never the updater itself, also when its own program is in the directory of the target
    if ( 0 == excluded )
        excluded = CORE::GetOwnProcessId();

    CORE::TProcessIdVector pids;
    if ( !ListProcesses( directory, excluded, pids ) )
    {
        reason = "the processes of the target \"" + m_settings.id + "\" below \"" + directory + "\" cannot be listed";
        SetOutcome( reason, false );
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, "ServiceTargetControl: " << reason );
        return false;
    }
    if ( pids.empty() )
    {
        SetOutcome( "no process of the target runs", false );
        return true;
    }

    GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "ServiceTargetControl: Stopping the processes " << PidsToString( pids ) << " of the target \"" << m_settings.id << "\"" );
    for ( size_t i=0; i<pids.size(); ++i )
        CORE::RequestProcessGracefulStop( pids[ i ] );

    // a process counts as stopped once it is no longer found by its image: a process that ended but was not reaped yet
    // (a child of the caller) has no image any more
    const UInt64 deadline = MonotonicNowMs() + m_settings.gracefulStopTimeoutMs;
    CORE::TProcessIdVector running = pids;
    for ( ;; )
    {
        if ( !ListProcesses( directory, excluded, running ) )
            running = pids;
        if ( running.empty() || MonotonicNowMs() >= deadline )
            break;
        MT::PrecisionDelay( ProcessPollIntervalMs );
    }

    bool forced = false;
    if ( !running.empty() )
    {
        if ( !m_settings.forceAfterTimeout )
        {
            reason = "the processes " + PidsToString( running ) + " of the target \"" + m_settings.id + "\" did not stop within " +
                     CORE::ToString( m_settings.gracefulStopTimeoutMs ) + " ms and the settings do not allow a forced stop";
            SetOutcome( reason, false );
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, "ServiceTargetControl: " << reason );
            return false;
        }
        GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "ServiceTargetControl: The processes " << PidsToString( running ) << " of the target \"" << m_settings.id << "\" are ended by force" );
        forced = true;
        for ( size_t i=0; i<running.size(); ++i )
            CORE::TerminateProcessById( running[ i ], false, 0, m_settings.forcedStopWaitMs );
    }

    // confirmed by looking again: nothing of the target may run while its files are switched
    CORE::TProcessIdVector left;
    if ( !ListProcesses( directory, excluded, left ) )
    {
        reason = "the processes of the target \"" + m_settings.id + "\" cannot be listed to confirm the stop";
        SetOutcome( reason, forced );
        return false;
    }
    if ( !left.empty() )
    {
        reason = "the processes " + PidsToString( left ) + " of the target \"" + m_settings.id + "\" still run after the stop";
        SetOutcome( reason, forced );
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, "ServiceTargetControl: " << reason );
        return false;
    }
    SetOutcome( forced ? CORE::CString( "the processes were ended by force" ) : CORE::CString( "the processes stopped" ), forced );
    return true;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace PRODMAN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
