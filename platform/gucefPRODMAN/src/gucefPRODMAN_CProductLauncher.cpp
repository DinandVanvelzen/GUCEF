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

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_CORE_CCOREGLOBAL_H
#include "gucefCORE_CCoreGlobal.h"
#define GUCEF_CORE_CCOREGLOBAL_H
#endif /* GUCEF_CORE_CCOREGLOBAL_H ? */

#ifndef GUCEF_CORE_CTASKMANAGER_H
#include "gucefCORE_CTaskManager.h"
#define GUCEF_CORE_CTASKMANAGER_H
#endif /* GUCEF_CORE_CTASKMANAGER_H ? */

#ifndef GUCEF_CORE_CASYNC_H
#include "gucefCORE_CASync.h"
#define GUCEF_CORE_CASYNC_H
#endif /* GUCEF_CORE_CASYNC_H ? */

#ifndef GUCEF_CORE_CIMONOTONICCLOCK_H
#include "gucefCORE_CIMonotonicClock.h"
#define GUCEF_CORE_CIMONOTONICCLOCK_H
#endif /* GUCEF_CORE_CIMONOTONICCLOCK_H ? */

#ifndef GUCEF_CORE_DVCPPOSWRAP_H
#include "DVCPPOSWRAP.h"
#define GUCEF_CORE_DVCPPOSWRAP_H
#endif /* GUCEF_CORE_DVCPPOSWRAP_H ? */

#ifndef GUCEF_CORE_DVCPPFILEUTILS_H
#include "dvcppfileutils.h"
#define GUCEF_CORE_DVCPPFILEUTILS_H
#endif /* GUCEF_CORE_DVCPPFILEUTILS_H ? */

#ifndef GUCEF_VFS_CVFSGLOBAL_H
#include "gucefVFS_CVfsGlobal.h"
#define GUCEF_VFS_CVFSGLOBAL_H
#endif /* GUCEF_VFS_CVFSGLOBAL_H ? */

#ifndef GUCEF_VFS_CVFS_H
#include "gucefVFS_CVFS.h"
#define GUCEF_VFS_CVFS_H
#endif /* GUCEF_VFS_CVFS_H ? */

#ifndef GUCEF_PATCHER_CRELEASEREPOSITORY_H
#include "gucefPATCHER_CReleaseRepository.h"
#define GUCEF_PATCHER_CRELEASEREPOSITORY_H
#endif /* GUCEF_PATCHER_CRELEASEREPOSITORY_H ? */

#ifndef GUCEF_PATCHER_CAPPLYTRANSACTION_H
#include "gucefPATCHER_CApplyTransaction.h"
#define GUCEF_PATCHER_CAPPLYTRANSACTION_H
#endif /* GUCEF_PATCHER_CAPPLYTRANSACTION_H ? */

#include "gucefPRODMAN_CProductLauncher.h"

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

const CORE::CString CProductLauncher::DefaultThreadPoolName = "gucefPRODMAN.Launch";
const UInt32 CProductLauncher::WaitSliceMs;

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

/** A path of the plan as a VFS path below the content root: forward slashes, no leading or trailing one */
CORE::CString
JoinBelow( const CORE::CString& root, const CORE::CString& relative )
{GUCEF_TRACE;

    CORE::CString path = relative.ReplaceChar( '\\', '/' );
    while ( path.StartsWith( "./" ) )
        path = path.CutChars( 2, true );
    if ( path.IsNULLOrEmpty() || "." == path )
        return root;
    return root + '/' + path;
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CProductLauncher::SResolved::SResolved( void )
    : contentRoot()
    , executable()
    , arguments()
    , workingDirectory()
    , environment()
    , waitForExit( false )
    , detach( true )
    , exitTimeoutMs( 0 )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CProductLauncher::SResult::SResult( void )
    : started( false )
    , processId( 0 )
    , exited( false )
    , exitCode( 0 )
    , timedOut( false )
    , cancelled( false )
    , executable()
    , error()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CProductLauncher::CProductLauncher( const CORE::CString& threadPoolName )
    : m_threadPoolName( threadPoolName.IsNULLOrEmpty() ? DefaultThreadPoolName : threadPoolName )
    , m_process()
    , m_processLock()
    , m_lock()
    , m_source()
    , m_future( CORE::TASKSTATUS_UNDEFINED )
    , m_resolved()
    , m_result()
    , m_hasResult( false )
    , m_busy( false )
    , m_cancel( false )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CProductLauncher::~CProductLauncher()
{GUCEF_TRACE;

    RequestCancellation();
    Await( -1 );
}

/*-------------------------------------------------------------------------*/

bool
CProductLauncher::Resolve( const CUpdateTargetSettings& target ,
                           const CORE::CString& platform       ,
                           const CORE::CString& architecture   ,
                           SResolved& resolved                 ,
                           CORE::CString& error                )
{GUCEF_TRACE;

    resolved = SResolved();
    const CORE::CString who = "the target \"" + target.id + "\" ";
    if ( target.launch.IsEmpty() )
    {
        error = who + "has no launch plan";
        return false;
    }
    CORE::CString why;
    if ( !target.launch.IsValid( why ) )
    {
        error = who + "has an invalid launch plan: " + why;
        return false;
    }
    CLaunchDescriptor::SPlan plan;
    if ( !target.launch.Resolve( platform, architecture, plan, why ) )
    {
        error = who + why;
        return false;
    }

    resolved.contentRoot = PATCHER::CApplyTransaction::GetContentRoot( PATCHER::CReleaseRepository::NormaliseVfsPath( target.installRoot ), target.applyMode );
    VFS::CVFS& vfs = VFS::CVfsGlobal::Instance()->GetVfs();
    const CORE::CString executableVfsPath = JoinBelow( resolved.contentRoot, plan.executable );
    if ( !vfs.GetNativePath( executableVfsPath, resolved.executable, false ) )
    {
        error = who + "has an install (\"" + target.installRoot + "\") that is not a directory of the file system: the executable \"" + plan.executable + "\" has no native path";
        return false;
    }
    if ( !CORE::FileExists( resolved.executable ) )
    {
        error = who + "has no executable \"" + plan.executable + "\" in its install: \"" + resolved.executable + "\" is not a file";
        return false;
    }
    if ( !vfs.GetNativePath( JoinBelow( resolved.contentRoot, plan.workingDirectory ), resolved.workingDirectory, false ) || !CORE::DirExists( resolved.workingDirectory ) )
    {
        error = who + "has the working directory \"" + plan.workingDirectory + "\" in its launch plan, which is not a directory of its install";
        return false;
    }
    resolved.arguments = plan.arguments;
    resolved.environment = plan.environment;
    resolved.waitForExit = plan.waitForExit;
    resolved.detach = plan.detach;
    resolved.exitTimeoutMs = plan.exitTimeoutMs;
    error.Clear();
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CProductLauncher::Resolve( const CUpdateTargetSettings& target, SResolved& resolved, CORE::CString& error )
{GUCEF_TRACE;

    return Resolve( target, CORE::GetPlatformName(), CORE::GetArchitectureName(), resolved, error );
}

/*-------------------------------------------------------------------------*/

CORE::CFutureResult
CProductLauncher::LaunchAsync( const CUpdateTargetSettings& target, CORE::CString* reason, bool detachUnlessWaiting )
{GUCEF_TRACE;

    {
        MT::CScopeMutex lock( m_lock );
        if ( m_busy )
        {
            if ( GUCEF_NULL != reason )
                *reason = "a launch of this launcher is under way";
            return CORE::CFutureResult( CORE::TASKSTATUS_TASK_WITH_TYPE_EXISTS );
        }
        m_busy = true;
        m_cancel = false;
        m_resolved = SResolved();
        m_result = SResult();
        m_hasResult = false;
        m_source = CORE::CFutureResultSource();
        m_future = m_source.GetFuture();
    }

    // the plan is resolved here, on the thread of the caller: a plan that is wrong ends the launch without the pool
    CORE::CString error;
    SResolved resolved;
    if ( !Resolve( target, resolved, error ) )
    {
        SResult result;
        result.error = error;
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, "ProductLauncher: " << error );
        Finish( result, false );
        MT::CScopeMutex lock( m_lock );
        return m_future;
    }
    if ( detachUnlessWaiting && !resolved.waitForExit )
        resolved.detach = true;
    {
        MT::CScopeMutex lock( m_lock );
        m_resolved = resolved;
    }

    CORE::ThreadPoolPtr pool = CORE::CCoreGlobal::Instance()->GetTaskManager().GetOrCreateThreadPool( m_threadPoolName, true );
    CORE::CFutureResult queued( CORE::TASKSTATUS_QUEUEING_FAILED );
    if ( !pool.IsNULL() )
    {
        // a wait for the exit holds a worker for as long as the product runs: the pool has one for it at least
        if ( pool->GetDesiredMinNrOfWorkerThreads() < 1 )
            pool->SetDesiredMinNrOfWorkerThreads( 1 );
        CORE::CASync async( pool );
        queued = async.QueueMemberCallback( this, &CProductLauncher::RunLaunch );
    }
    if ( queued.HasNoFuture() )
    {
        SResult result;
        result.executable = resolved.executable;
        result.error = "the launch cannot be queued on the thread pool \"" + m_threadPoolName + "\"";
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, "ProductLauncher: " << result.error );
        Finish( result, false );
    }
    MT::CScopeMutex lock( m_lock );
    return m_future;
}

/*-------------------------------------------------------------------------*/

bool
CProductLauncher::RunLaunch( void )
{GUCEF_TRACE;

    SResolved plan;
    {
        MT::CScopeMutex lock( m_lock );
        plan = m_resolved;
    }
    SResult result;
    result.executable = plan.executable;

    // CORE::CProcess takes its own types of the arguments and the environment
    CORE::CProcess::TStringVector arguments;
    for ( size_t i=0; i<plan.arguments.size(); ++i )
        arguments.push_back( plan.arguments[ i ] );
    CORE::CProcess::TStringMap environment;
    for ( CORE::CString::StringMap::const_iterator e = plan.environment.begin(); e != plan.environment.end(); ++e )
        environment[ (*e).first ] = (*e).second;

    bool launched = false;
    {
        MT::CScopeMutex processLock( m_processLock );
        // a product that outlives the launcher has nothing of ours: no terminal, no sockets, no streams
        m_process.SetIsolateFromParent( plan.detach );
        launched = m_process.Launch( plan.executable, arguments, plan.workingDirectory, environment, plan.detach );
        if ( launched )
            result.processId = m_process.GetProcessId();
    }
    if ( !launched )
    {
        result.error = "the process \"" + plan.executable + "\" cannot be started";
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, "ProductLauncher: " << result.error );
        Finish( result, false );
        return true;
    }
    result.started = true;
    GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "ProductLauncher: Started \"" << plan.executable << "\" as the process " << result.processId <<
        ( plan.detach ? ", detached" : "" ) );
    {
        MT::CScopeMutex lock( m_lock );
        m_result = result;
        m_hasResult = true;
    }

    if ( !plan.waitForExit )
    {
        Finish( result, true );
        return true;
    }

    // the wait is in slices: a cancellation and the time limit are looked at between them. The pause is outside the lock: a mutex that is
    // taken again right after its release would keep the other users of the process object waiting for as long as the process runs
    const UInt64 start = MonotonicNowMs();
    for ( ;; )
    {
        bool cancel = false;
        {
            MT::CScopeMutex lock( m_lock );
            cancel = m_cancel || m_source.IsCancellationRequested();
        }
        Int32 exitCode = 0;
        bool ended = false;
        {
            MT::CScopeMutex processLock( m_processLock );
            if ( !cancel && ( 0 == plan.exitTimeoutMs || MonotonicNowMs() - start < plan.exitTimeoutMs ) )
            {
                ended = !m_process.IsRunning() && m_process.WaitForExit( 0, exitCode );
            }
            else
            {
                result.cancelled = cancel;
                result.timedOut = !cancel;
                m_process.Terminate( true, 2000 );
                ended = m_process.WaitForExit( 5000, exitCode );
            }
        }
        if ( ended )
        {
            result.exited = true;
            result.exitCode = exitCode;
            break;
        }
        MT::ThreadDelay( WaitSliceMs );
    }

    if ( result.timedOut )
    {
        result.error = "the process " + CORE::ToString( result.processId ) + " did not end within " + CORE::ToString( plan.exitTimeoutMs ) + " ms and was ended";
        GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "ProductLauncher: " << result.error );
        Finish( result, false );
    }
    else
    if ( result.cancelled )
    {
        result.error = "the wait for the process " + CORE::ToString( result.processId ) + " was cancelled and the process was ended";
        Finish( result, false );
    }
    else
    {
        GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "ProductLauncher: The process " << result.processId << " ended with the exit code " << result.exitCode );
        Finish( result, true );
    }
    return true;
}

/*-------------------------------------------------------------------------*/

void
CProductLauncher::Finish( const SResult& result, bool success )
{GUCEF_TRACE;

    CORE::CFutureResultSource source;
    {
        MT::CScopeMutex lock( m_lock );
        m_result = result;
        m_hasResult = true;
        m_busy = false;
        source = m_source;
    }
    // the result is readable before the future ends, and the launcher is free for the next launch
    if ( success )
        source.Complete( GUCEF_NEW TResultData( result ), true );
    else
    if ( result.cancelled )
        source.Cancel();
    else
        source.Fail( CORE::TASKSTATUS_EXCEPTION_DURING_RUN, result.error );
}

/*-------------------------------------------------------------------------*/

bool
CProductLauncher::IsBusy( void ) const
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_lock );
    return m_busy;
}

/*-------------------------------------------------------------------------*/

bool
CProductLauncher::IsRunning( void )
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_processLock );
    return m_process.IsRunning();
}

/*-------------------------------------------------------------------------*/

UInt32
CProductLauncher::GetProcessId( void ) const
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_processLock );
    return m_process.GetProcessId();
}

/*-------------------------------------------------------------------------*/

bool
CProductLauncher::GetLastResult( SResult& result ) const
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_lock );
    if ( !m_hasResult )
        return false;
    result = m_result;
    return true;
}

/*-------------------------------------------------------------------------*/

void
CProductLauncher::RequestCancellation( void )
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_lock );
    m_cancel = true;
}

/*-------------------------------------------------------------------------*/

bool
CProductLauncher::Terminate( bool graceful, UInt32 gracePeriodInMs )
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_processLock );
    if ( !m_process.IsRunning() )
        return true;
    return m_process.Terminate( graceful, gracePeriodInMs );
}

/*-------------------------------------------------------------------------*/

bool
CProductLauncher::Await( Int32 timeoutMs )
{GUCEF_TRACE;

    const UInt64 start = MonotonicNowMs();
    while ( IsBusy() )
    {
        if ( timeoutMs >= 0 && MonotonicNowMs() - start >= (UInt64) timeoutMs )
            return false;
        MT::PrecisionDelay( 1 );
    }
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
