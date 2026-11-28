/*
 *  gucefLabLink: links the machines of a home network to its k3s cluster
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

#ifndef GUCEF_MT_CSCOPEMUTEX_H
#include "gucefMT_CScopeMutex.h"
#define GUCEF_MT_CSCOPEMUTEX_H
#endif /* GUCEF_MT_CSCOPEMUTEX_H ? */

#ifndef GUCEF_MT_DVMTOSWRAP_H
#include "gucefMT_dvmtoswrap.h"
#define GUCEF_MT_DVMTOSWRAP_H
#endif /* GUCEF_MT_DVMTOSWRAP_H ? */

#ifndef GUCEF_CORE_CCOREGLOBAL_H
#include "gucefCORE_CCoreGlobal.h"
#define GUCEF_CORE_CCOREGLOBAL_H
#endif /* GUCEF_CORE_CCOREGLOBAL_H ? */

#ifndef GUCEF_CORE_CTASKMANAGER_H
#include "gucefCORE_CTaskManager.h"
#define GUCEF_CORE_CTASKMANAGER_H
#endif /* GUCEF_CORE_CTASKMANAGER_H ? */

#ifndef GUCEF_CORE_CTHREADPOOL_H
#include "gucefCORE_CThreadPool.h"
#define GUCEF_CORE_CTHREADPOOL_H
#endif /* GUCEF_CORE_CTHREADPOOL_H ? */

#ifndef GUCEF_CORE_CASYNC_H
#include "gucefCORE_CASync.h"
#define GUCEF_CORE_CASYNC_H
#endif /* GUCEF_CORE_CASYNC_H ? */

#ifndef GUCEF_CORE_CPROCESS_H
#include "gucefCORE_CProcess.h"
#define GUCEF_CORE_CPROCESS_H
#endif /* GUCEF_CORE_CPROCESS_H ? */

#ifndef GUCEF_CORE_CDATANODE_H
#include "CDataNode.h"
#define GUCEF_CORE_CDATANODE_H
#endif /* GUCEF_CORE_CDATANODE_H ? */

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

#include "gucefLabLink_Protocol.h"
#include "gucefLabLink_CiRegistryFile.h"
#include "gucefLabLink_FleetRequests.h"
#include "gucefLabLink_PatchEnroller.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

using namespace GUCEF;

namespace GUCEFLabLink {

/*-------------------------------------------------------------------------//
//                                                                         //
//      GLOBAL VARS                                                        //
//                                                                         //
//-------------------------------------------------------------------------*/

const char* CPatchEnroller::ThreadPoolName = "gucefLabLink.enroll";
const char* CPatchEnroller::CodeEnvironmentVariable = "GUCEF_PAIRING_CODE";

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/** A program of the update service run to its end on a thread of the pool; what it gave is read once it is done */
class CPatchEnroller::CProgramJob
{
    public:

    CORE::CString exe;
    CORE::CProcess::TStringVector args;
    CORE::CProcess::TStringMap environment;     /**< holds the pairing code of a pair: wiped as soon as the program ran */
    UInt32 timeoutMs;
    bool isPair;

    CProgramJob( void ) : exe(), args(), environment(), timeoutMs( 0 ), isPair( false ), m_lock(), m_done( false ), m_started( false ), m_exitCode( -1 ), m_output() {}

    /** The task: runs the program */
    bool Run( void )
    {GUCEF_TRACE;

        std::string output;
        Int32 exitCode = -1;
        const bool started = RunProgram( exe, args, environment, timeoutMs, output, exitCode );
        // the code is in the environment of the program only: it is not kept longer than the program
        environment.clear();
        MT::CScopeMutex lock( m_lock );
        m_started = started;
        m_exitCode = exitCode;
        m_output = output;
        m_done = true;
        return true;
    }

    bool IsDone( void ) const
    {GUCEF_TRACE;

        MT::CScopeMutex lock( m_lock );
        return m_done;
    }

    bool GetResult( bool& started, Int32& exitCode, std::string& output ) const
    {GUCEF_TRACE;

        MT::CScopeMutex lock( m_lock );
        started = m_started;
        exitCode = m_exitCode;
        output = m_output;
        return m_done;
    }

    private:

    CProgramJob( const CProgramJob& src );
    CProgramJob& operator=( const CProgramJob& src );

    mutable MT::CMutex m_lock;
    bool m_done;
    bool m_started;
    Int32 m_exitCode;
    std::string m_output;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CPatchEnroller::CPatchEnroller( const CEnrollSettings& settings )
    : m_settings( settings )
    , m_phase( PHASE_IDLE )
    , m_job( GUCEF_NULL )
    , m_future( GUCEF_NULL )
    , m_hasStatus( false )
    , m_paired( false )
    , m_hubFingerprint()
    , m_restartResultPending( false )
    , m_restartResultDone( false )
    , m_restartResultDetail()
    , m_pairResultPending( false )
    , m_pairResultPaired( false )
    , m_pairResultDetail()
    , m_nextLookInMs( 0 )
    , m_retrySecs( settings.retryMinSecs )
    , m_outcome()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CPatchEnroller::~CPatchEnroller()
{GUCEF_TRACE;

    // a program that runs ends within its own time limit; the job is not left behind with a pool that calls it
    const UInt64 resolution = MT::PrecisionTimerResolution();
    const UInt64 start = MT::PrecisionTickCount();
    while ( GUCEF_NULL != m_job && !m_job->IsDone() )
    {
        if ( 0 != resolution && ( MT::PrecisionTickCount() - start ) * 1000 / resolution > (UInt64) m_settings.childTimeoutMs + 15000 )
            break;
        MT::PrecisionDelay( 5 );
    }
    if ( GUCEF_NULL == m_job || m_job->IsDone() )
        Release();
}

/*-------------------------------------------------------------------------*/

void
CPatchEnroller::Release( void )
{GUCEF_TRACE;

    GUCEF_DELETE m_future;
    m_future = GUCEF_NULL;
    GUCEF_DELETE m_job;
    m_job = GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

bool
CPatchEnroller::IsServiceInstalled( CORE::CString& reason ) const
{GUCEF_TRACE;

    if ( !m_settings.enabled )
    {
        reason = "switched off";
        return false;
    }
    if ( m_settings.serviceCommand.IsNULLOrEmpty() || !CORE::FileExists( m_settings.serviceCommand ) )
    {
        reason = "the update service is not installed here (" + m_settings.serviceCommand + " is not there)";
        return false;
    }
    if ( m_settings.serviceConfig.IsNULLOrEmpty() || !CORE::FileExists( m_settings.serviceConfig ) )
    {
        reason = "the update service has no settings here (" + m_settings.serviceConfig + " is not there)";
        return false;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CPatchEnroller::Queue( CProgramJob* job )
{GUCEF_TRACE;

    CORE::ThreadPoolPtr pool = CORE::CCoreGlobal::Instance()->GetTaskManager().GetOrCreateThreadPool( ThreadPoolName, true );
    CORE::CFutureResult queued( CORE::TASKSTATUS_QUEUEING_FAILED );
    if ( !pool.IsNULL() )
    {
        // a program holds a worker for as long as it runs: the pool has one for it at least
        if ( pool->GetDesiredMinNrOfWorkerThreads() < 1 )
            pool->SetDesiredMinNrOfWorkerThreads( 1 );
        CORE::CASync async( pool );
        queued = async.QueueMemberCallback( job, &CProgramJob::Run );
    }
    if ( queued.HasNoFuture() )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "gucefLabLink: The update service cannot be run: no task on the thread pool " << ThreadPoolName );
        GUCEF_DELETE job;
        return false;
    }
    GUCEF_DELETE m_future;
    m_future = GUCEF_NEW CORE::CFutureResult( queued );
    m_job = job;
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CPatchEnroller::StartStatus( UInt64 nowInMs )
{GUCEF_TRACE;

    if ( PHASE_IDLE != m_phase )
        return false;
    CProgramJob* job = GUCEF_NEW CProgramJob();
    job->exe = m_settings.serviceCommand;
    job->args.push_back( "status" );
    job->args.push_back( "configPath=" + m_settings.serviceConfig );
    job->environment[ "GUCEF_CONSOLE_LOGGER" ] = "stderr";
    job->timeoutMs = m_settings.childTimeoutMs;
    Release();
    if ( !Queue( job ) )
    {
        m_outcome = "the update service cannot be asked: no thread of the pool";
        ScheduleRetry( nowInMs );
        return false;
    }
    m_phase = PHASE_STATUS;
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CPatchEnroller::ParseStatus( const CORE::CString& output, bool& paired, CORE::CString& fingerprint )
{GUCEF_TRACE;

    paired = false;
    fingerprint.Clear();
    // the JSON codec is a plugin of the directory of the program: loaded on first use, as the hub database and the CI registry do
    if ( !CCiRegistryFile::IsJsonCodecAvailable() )
        return false;
    // the JSON object in the text: ending at the last brace, starting at the first brace that makes a document with the section hub
    // (braces are ASCII, so the bytes are looked at: a log line around the document may hold more than ASCII)
    const char* chars = output.C_String();
    const UInt32 bytes = output.ByteSize() > 0 ? output.ByteSize() - 1 : 0;
    UInt32 last = bytes;
    for ( UInt32 i=bytes; i>0; --i )
    {
        if ( '}' == chars[ i - 1 ] )
        {
            last = i - 1;
            break;
        }
    }
    const CORE::CDataNode* hub = GUCEF_NULL;
    CORE::CDataNode document;
    for ( UInt32 first=0; first<last && GUCEF_NULL == hub; ++first )
    {
        if ( '{' != chars[ first ] )
            continue;
        document.Clear();
        if ( CFleetRequests::FromJson( CORE::CString( chars + first, last - first + 1 ), document ) )
            hub = document.FindChild( "hub" );
    }
    if ( GUCEF_NULL == hub )
        return false;
    paired = hub->GetAttributeValueOrChildValueByName( "paired" ).AsBool( false, true );
    fingerprint = hub->GetAttributeValueOrChildValueByName( "hubKeyFingerprint" ).AsString( CORE::CString::Empty, true );
    return true;
}

/*-------------------------------------------------------------------------*/

void
CPatchEnroller::Poll( UInt64 nowInMs )
{GUCEF_TRACE;

    if ( PHASE_IDLE == m_phase || GUCEF_NULL == m_job || !m_job->IsDone() )
        return;
    bool started = false;
    Int32 exitCode = -1;
    std::string output;
    m_job->GetResult( started, exitCode, output );
    const CORE::CString text( output.c_str() );
    const TPhase ended = m_phase;
    Release();
    m_phase = PHASE_IDLE;

    if ( PHASE_STATUS == ended )
    {
        bool paired = false;
        CORE::CString fingerprint;
        if ( !started || 0 != exitCode || !ParseStatus( text, paired, fingerprint ) )
        {
            m_outcome = "the update service did not tell its state (" + ( started ? "exit code " + CORE::ToString( exitCode ) : CORE::CString( "not started" ) ) + ")";
            GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "gucefLabLink: " << m_outcome << ": " << text );
            ScheduleRetry( nowInMs );
            return;
        }
        m_hasStatus = true;
        m_paired = paired;
        m_hubFingerprint = fingerprint;
        return;
    }

    if ( PHASE_RESTART == ended )
    {
        m_restartResultPending = true;
        m_restartResultDone = started && 0 == exitCode;
        m_restartResultDetail = started ? "exit code " + CORE::ToString( exitCode ) + ": " + text : CORE::CString( "not started" );
        return;
    }

    // a pairing: the program says what went wrong on its own; it never says the code
    m_pairResultPending = true;
    m_pairResultPaired = started && 0 == exitCode;
    m_pairResultDetail = text;
    if ( !m_pairResultPaired )
        m_pairResultDetail = ( started ? "exit code " + CORE::ToString( exitCode ) : CORE::CString( "not started" ) ) + ": " + text;
}

/*-------------------------------------------------------------------------*/

CPatchEnroller::TPhase
CPatchEnroller::GetPhase( void ) const
{GUCEF_TRACE;

    return m_phase;
}

/*-------------------------------------------------------------------------*/

bool
CPatchEnroller::IsDue( UInt64 nowInMs ) const
{GUCEF_TRACE;

    return PHASE_IDLE == m_phase && nowInMs >= m_nextLookInMs;
}

/*-------------------------------------------------------------------------*/

bool CPatchEnroller::HasStatus( void ) const { return m_hasStatus; }
bool CPatchEnroller::IsPaired( void ) const { return m_paired; }
const CORE::CString& CPatchEnroller::GetHubFingerprint( void ) const { return m_hubFingerprint; }
const CORE::CString& CPatchEnroller::GetOutcome( void ) const { return m_outcome; }
void CPatchEnroller::SetOutcome( const CORE::CString& outcome ) { m_outcome = outcome; }

/*-------------------------------------------------------------------------*/

bool
CPatchEnroller::StartPair( const CEnrollGrant& grant, const CORE::CString& hubHost, UInt64 nowInMs )
{GUCEF_TRACE;

    if ( PHASE_IDLE != m_phase || grant.code.IsNULLOrEmpty() || hubHost.IsNULLOrEmpty() || 0 == grant.pairingPort || 0 == grant.sessionPort )
        return false;
    CProgramJob* job = GUCEF_NEW CProgramJob();
    job->exe = m_settings.serviceCommand;
    job->args.push_back( "pair" );
    job->args.push_back( "--hub" );
    job->args.push_back( hubHost + ":" + CORE::ToString( (UInt32) grant.pairingPort ) );
    job->args.push_back( "--code-env" );
    job->args.push_back( CodeEnvironmentVariable );
    if ( !grant.deviceName.IsNULLOrEmpty() )
    {
        job->args.push_back( "--name" );
        job->args.push_back( grant.deviceName );
    }
    if ( !grant.hubKey.IsNULLOrEmpty() )
    {
        job->args.push_back( "--hub-key" );
        job->args.push_back( grant.hubKey );
    }
    job->args.push_back( "--save-hub" );
    job->args.push_back( hubHost + ":" + CORE::ToString( (UInt32) grant.sessionPort ) );
    job->args.push_back( "configPath=" + m_settings.serviceConfig );
    job->environment[ "GUCEF_CONSOLE_LOGGER" ] = "stderr";
    job->environment[ CodeEnvironmentVariable ] = grant.code;
    job->timeoutMs = m_settings.childTimeoutMs;
    job->isPair = true;
    Release();
    if ( !Queue( job ) )
    {
        m_outcome = "the update service cannot be paired: no thread of the pool";
        ScheduleRetry( nowInMs );
        return false;
    }
    m_phase = PHASE_PAIR;
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CPatchEnroller::StartRestart( UInt64 nowInMs )
{GUCEF_TRACE;

    if ( PHASE_IDLE != m_phase || m_settings.restartCommand.IsNULLOrEmpty() || m_settings.restartUnit.IsNULLOrEmpty() || !CORE::FileExists( m_settings.restartCommand ) )
        return false;
    CProgramJob* job = GUCEF_NEW CProgramJob();
    job->exe = m_settings.restartCommand;
    job->args.push_back( "restart" );
    job->args.push_back( m_settings.restartUnit );
    job->environment[ "GUCEF_CONSOLE_LOGGER" ] = "stderr";
    job->timeoutMs = m_settings.childTimeoutMs;
    Release();
    if ( !Queue( job ) )
        return false;
    m_phase = PHASE_RESTART;
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CPatchEnroller::TakeRestartResult( bool& restarted, CORE::CString& detail )
{GUCEF_TRACE;

    if ( !m_restartResultPending )
        return false;
    m_restartResultPending = false;
    restarted = m_restartResultDone;
    detail = m_restartResultDetail;
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CPatchEnroller::TakePairResult( bool& paired, CORE::CString& detail )
{GUCEF_TRACE;

    if ( !m_pairResultPending )
        return false;
    m_pairResultPending = false;
    paired = m_pairResultPaired;
    detail = m_pairResultDetail;
    m_pairResultDetail.Clear();
    return true;
}

/*-------------------------------------------------------------------------*/

void
CPatchEnroller::Forget( void )
{GUCEF_TRACE;

    m_hasStatus = false;
    m_paired = false;
    m_hubFingerprint.Clear();
}

/*-------------------------------------------------------------------------*/

void
CPatchEnroller::ScheduleCheck( UInt64 nowInMs )
{GUCEF_TRACE;

    m_nextLookInMs = nowInMs + 1000 * (UInt64) m_settings.checkIntervalSecs;
    m_retrySecs = m_settings.retryMinSecs;
    Forget();
}

/*-------------------------------------------------------------------------*/

void
CPatchEnroller::ScheduleWait( UInt64 nowInMs, UInt32 seconds )
{GUCEF_TRACE;

    m_nextLookInMs = nowInMs + 1000 * (UInt64) ( seconds < 1 ? 1 : seconds );
    Forget();
}

/*-------------------------------------------------------------------------*/

void
CPatchEnroller::ScheduleRetry( UInt64 nowInMs )
{GUCEF_TRACE;

    m_nextLookInMs = nowInMs + 1000 * (UInt64) m_retrySecs;
    m_retrySecs = m_retrySecs * 2 > m_settings.retryMaxSecs ? m_settings.retryMaxSecs : m_retrySecs * 2;
    Forget();
}

/*-------------------------------------------------------------------------*/

UInt64
CPatchEnroller::GetWaitInMs( UInt64 nowInMs ) const
{GUCEF_TRACE;

    return nowInMs >= m_nextLookInMs ? 0 : m_nextLookInMs - nowInMs;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace GUCEFLabLink */

/*-------------------------------------------------------------------------*/
