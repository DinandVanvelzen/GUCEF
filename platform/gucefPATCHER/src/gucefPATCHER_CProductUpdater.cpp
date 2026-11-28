/*
 *  gucefPATCHER: GUCEF module providing release distribution and update services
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

#ifndef GUCEF_CORE_CASYNC_H
#include "gucefCORE_CASync.h"
#define GUCEF_CORE_CASYNC_H
#endif /* GUCEF_CORE_CASYNC_H ? */

#ifndef GUCEF_CORE_CDATETIME_H
#include "gucefCORE_CDateTime.h"
#define GUCEF_CORE_CDATETIME_H
#endif /* GUCEF_CORE_CDATETIME_H ? */

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_VFS_CVFS_H
#include "gucefVFS_CVFS.h"
#define GUCEF_VFS_CVFS_H
#endif /* GUCEF_VFS_CVFS_H ? */

#ifndef GUCEF_VFS_CVFSGLOBAL_H
#include "gucefVFS_CVfsGlobal.h"
#define GUCEF_VFS_CVFSGLOBAL_H
#endif /* GUCEF_VFS_CVFSGLOBAL_H ? */

#ifndef GUCEF_PATCHER_CCHANNELPOINTER_H
#include "gucefPATCHER_CChannelPointer.h"
#define GUCEF_PATCHER_CCHANNELPOINTER_H
#endif /* GUCEF_PATCHER_CCHANNELPOINTER_H ? */

#ifndef GUCEF_PATCHER_CVFSDOCUMENTFILE_H
#include "gucefPATCHER_CVfsDocumentFile.h"
#define GUCEF_PATCHER_CVFSDOCUMENTFILE_H
#endif /* GUCEF_PATCHER_CVFSDOCUMENTFILE_H ? */

#ifndef GUCEF_PATCHER_CRELEASEREPOSITORY_H
#include "gucefPATCHER_CReleaseRepository.h"
#define GUCEF_PATCHER_CRELEASEREPOSITORY_H
#endif /* GUCEF_PATCHER_CRELEASEREPOSITORY_H ? */

#ifndef GUCEF_PATCHER_CEXTERNALINSTALL_H
#include "gucefPATCHER_CExternalInstall.h"
#define GUCEF_PATCHER_CEXTERNALINSTALL_H
#endif /* GUCEF_PATCHER_CEXTERNALINSTALL_H ? */

#include "gucefPATCHER_CProductUpdater.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace PATCHER {

/*-------------------------------------------------------------------------//
//                                                                         //
//      GLOBAL VARS                                                        //
//                                                                         //
//-------------------------------------------------------------------------*/

const CORE::CString CProductUpdater::ReleaseDocumentDir = ".release";
const CORE::CString CProductUpdater::ManifestFileName = "manifest.json";
const CORE::CString CProductUpdater::PointerFileName = "pointer.json";
const CORE::CString CProductUpdater::TargetManifestFileName = "target-manifest.json";
const CORE::CString CProductUpdater::InstalledManifestFileName = "installed-manifest.json";

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

UInt64
NowMs( void )
{GUCEF_TRACE;

    return CORE::CSystemMonotonicClock::Instance().GetMonotonicTimeInMs();
}

/*-------------------------------------------------------------------------*/

UInt64
NowUtcMs( void )
{GUCEF_TRACE;

    return CORE::CDateTime::NowUTCDateTime().ToUnixEpochBasedTicksInMillisecs();
}

/*-------------------------------------------------------------------------*/

VFS::CVFS&
Vfs( void )
{GUCEF_TRACE;

    return VFS::CVfsGlobal::Instance()->GetVfs();
}

/*-------------------------------------------------------------------------*/

CORE::CString
PatchFile( const CORE::CString& root, const CORE::CString& name )
{GUCEF_TRACE;

    return CApplyTransaction::GetPatchDir( root ) + '/' + name;
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CProductUpdater::SJobResult::SJobResult( void )
    : jobId( 0 )
    , kind( JOB_NONE )
    , success( false )
    , cancelled( false )
    , outcome( OUTCOME_NONE )
    , phase( PHASE_IDLE )
    , error()
    , product()
    , channel()
    , installedSequence( 0 )
    , targetSequence( 0 )
    , targetVersion()
    , source()
    , hasManifest( false )
    , manifest()
    , hasPlan( false )
    , plan()
    , scan()
    , transfer()
    , damagedFiles()
    , packs()
    , packsMaintained( 0 )
    , recoverResult( CApplyTransaction::RECOVER_NOTHING_TO_DO )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CProductUpdater::SPrepared::SPrepared( void )
    : valid( false )
    , installedSequence( 0 )
    , externalFingerprint()
    , manifest()
    , manifestBytes()
    , manifestSha256()
    , source()
    , plan()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CProductUpdater::SJob::SJob( void )
    : settings()
    , root()
    , contentRoot()
    , state()
    , hasManifest( false )
    , manifest()
    , manifestBytes()
    , manifestSha256()
    , source()
    , scan()
    , plan()
    , result( GUCEF_NULL )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CProductUpdater::CProductUpdater( void )
    : CORE::CTSGNotifier( CORE::CCoreGlobal::Instance()->GetPulseGenerator(), true, false )
    , CProductUpdaterEvents()
    , IUpdateStageListener()
{GUCEF_TRACE;

    Initialize();
}

/*-------------------------------------------------------------------------*/

CProductUpdater::CProductUpdater( CORE::PulseGeneratorPtr pulseGenerator )
    : CORE::CTSGNotifier( pulseGenerator, true, false )
    , CProductUpdaterEvents()
    , IUpdateStageListener()
{GUCEF_TRACE;

    Initialize();
}

/*-------------------------------------------------------------------------*/

void
CProductUpdater::Initialize( void )
{GUCEF_TRACE;

    m_targetControl = &m_defaultTargetControl;
    m_healthProbe = GUCEF_NULL;
    m_healthClock = GUCEF_NULL;
    m_readHook = GUCEF_NULL;
    m_contentRegistry = GUCEF_NULL;
    m_activePackStage = GUCEF_NULL;
    m_testCrashAfterSteps = 0;
    m_testCancelAtPhase = PHASE_IDLE;
    m_busy = false;
    m_nextJobId = 0;
    m_jobId = 0;
    m_jobKind = JOB_NONE;
    m_asyncKind = JOB_NONE;
    m_phase = PHASE_IDLE;
    m_cancel = false;
    m_paused = false;
    m_hasJobSource = false;
    m_activeScanner = GUCEF_NULL;
    m_activeTransfer = GUCEF_NULL;
    m_lastProgressEventMs = 0;
}

/*-------------------------------------------------------------------------*/

CProductUpdater::~CProductUpdater()
{GUCEF_TRACE;

    // a job that runs on the job pool uses this object: it is told to stop and waited for
    RequestCancellation();
    m_queuedJobs.AwaitAll( -1 );
    SignalUpcomingDestruction();
}

/*-------------------------------------------------------------------------*/

void
CProductUpdater::SetSettings( const CProductUpdaterSettings& settings )
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_lock );
    m_settings = settings;
}

/*-------------------------------------------------------------------------*/

CProductUpdaterSettings
CProductUpdater::GetSettings( void ) const
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_lock );
    return m_settings;
}

/*-------------------------------------------------------------------------*/

void
CProductUpdater::SetTargetControl( IUpdateTargetControl* targetControl )
{GUCEF_TRACE;

    m_targetControl = GUCEF_NULL != targetControl ? targetControl : &m_defaultTargetControl;
}

/*-------------------------------------------------------------------------*/

void
CProductUpdater::SetHealthProbe( IUpdateHealthProbe* healthProbe )
{GUCEF_TRACE;

    m_healthProbe = healthProbe;
}

/*-------------------------------------------------------------------------*/

void
CProductUpdater::SetHealthClock( const CORE::CIMonotonicClock* clock )
{GUCEF_TRACE;

    m_healthClock = clock;
}

/*-------------------------------------------------------------------------*/

void
CProductUpdater::SetReadHook( ITransferReadHook* readHook )
{GUCEF_TRACE;

    m_readHook = readHook;
}

/*-------------------------------------------------------------------------*/

void
CProductUpdater::SetContentUpdateRegistry( const CContentUpdateRegistry* registry )
{GUCEF_TRACE;

    m_contentRegistry = registry;
}

/*-------------------------------------------------------------------------*/

void
CProductUpdater::SetTestApplyCrashAfterSteps( UInt32 steps )
{GUCEF_TRACE;

    m_testCrashAfterSteps = steps;
}

/*-------------------------------------------------------------------------*/

void
CProductUpdater::SetTestCancelAtPhase( TPhase phase )
{GUCEF_TRACE;

    m_testCancelAtPhase = phase;
}

/*-------------------------------------------------------------------------*/

bool CProductUpdater::Check( SJobResult& result )       { GUCEF_TRACE; return RunJob( JOB_CHECK, result ); }
bool CProductUpdater::Plan( SJobResult& result )        { GUCEF_TRACE; return RunJob( JOB_PLAN, result ); }
bool CProductUpdater::Prepare( SJobResult& result )     { GUCEF_TRACE; return RunJob( JOB_PREPARE, result ); }
bool CProductUpdater::Apply( SJobResult& result )       { GUCEF_TRACE; return RunJob( JOB_APPLY, result ); }
bool CProductUpdater::Commit( SJobResult& result )      { GUCEF_TRACE; return RunJob( JOB_COMMIT, result ); }
bool CProductUpdater::Rollback( SJobResult& result )    { GUCEF_TRACE; return RunJob( JOB_ROLLBACK, result ); }
bool CProductUpdater::Update( SJobResult& result )      { GUCEF_TRACE; return RunJob( JOB_UPDATE, result ); }
bool CProductUpdater::Verify( SJobResult& result )      { GUCEF_TRACE; return RunJob( JOB_VERIFY, result ); }
bool CProductUpdater::Repair( SJobResult& result )      { GUCEF_TRACE; return RunJob( JOB_REPAIR, result ); }
bool CProductUpdater::Recover( SJobResult& result )     { GUCEF_TRACE; return RunJob( JOB_RECOVER, result ); }

CORE::CFutureResult CProductUpdater::CheckAsync( void )     { GUCEF_TRACE; return RunJobAsync( JOB_CHECK ); }
CORE::CFutureResult CProductUpdater::PlanAsync( void )      { GUCEF_TRACE; return RunJobAsync( JOB_PLAN ); }
CORE::CFutureResult CProductUpdater::PrepareAsync( void )   { GUCEF_TRACE; return RunJobAsync( JOB_PREPARE ); }
CORE::CFutureResult CProductUpdater::ApplyAsync( void )     { GUCEF_TRACE; return RunJobAsync( JOB_APPLY ); }
CORE::CFutureResult CProductUpdater::CommitAsync( void )    { GUCEF_TRACE; return RunJobAsync( JOB_COMMIT ); }
CORE::CFutureResult CProductUpdater::RollbackAsync( void )  { GUCEF_TRACE; return RunJobAsync( JOB_ROLLBACK ); }
CORE::CFutureResult CProductUpdater::UpdateAsync( void )    { GUCEF_TRACE; return RunJobAsync( JOB_UPDATE ); }
CORE::CFutureResult CProductUpdater::VerifyAsync( void )    { GUCEF_TRACE; return RunJobAsync( JOB_VERIFY ); }
CORE::CFutureResult CProductUpdater::RepairAsync( void )    { GUCEF_TRACE; return RunJobAsync( JOB_REPAIR ); }
CORE::CFutureResult CProductUpdater::RecoverAsync( void )   { GUCEF_TRACE; return RunJobAsync( JOB_RECOVER ); }

/*-------------------------------------------------------------------------*/

bool
CProductUpdater::IsBusy( void ) const
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_lock );
    return m_busy;
}

/*-------------------------------------------------------------------------*/

void
CProductUpdater::RequestCancellation( void )
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_lock );
    if ( !m_busy )
        return;
    m_cancel = true;
    if ( GUCEF_NULL != m_activeScanner )
        m_activeScanner->RequestCancellation();
    if ( GUCEF_NULL != m_activeTransfer )
        m_activeTransfer->RequestCancellation();
    if ( GUCEF_NULL != m_activePackStage )
        m_activePackStage->RequestCancellation();
}

/*-------------------------------------------------------------------------*/

void
CProductUpdater::Pause( void )
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_lock );
    m_paused = true;
    if ( GUCEF_NULL != m_activeTransfer )
        m_activeTransfer->Pause();
}

/*-------------------------------------------------------------------------*/

void
CProductUpdater::Resume( void )
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_lock );
    m_paused = false;
    if ( GUCEF_NULL != m_activeTransfer )
        m_activeTransfer->Resume();
}

/*-------------------------------------------------------------------------*/

bool
CProductUpdater::IsPaused( void ) const
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_lock );
    return m_paused;
}

/*-------------------------------------------------------------------------*/

CProductUpdater::SProgress
CProductUpdater::GetProgress( void ) const
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_lock );
    return m_progress;
}

/*-------------------------------------------------------------------------*/

CProductUpdater::SJobResult
CProductUpdater::GetLastResult( void ) const
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_lock );
    return m_lastResult;
}

/*-------------------------------------------------------------------------*/

CTransferStage::TSourceHealthVector
CProductUpdater::GetSourceHealth( void ) const
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_lock );
    return m_sourceHealth;
}

/*-------------------------------------------------------------------------*/

bool
CProductUpdater::HasPreparedRelease( UInt64* sequence ) const
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_lock );
    if ( GUCEF_NULL != sequence )
        *sequence = m_prepared.valid ? m_prepared.manifest.sequence : 0;
    return m_prepared.valid;
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CProductUpdater::GetClassTypeName( void ) const
{GUCEF_TRACE;

    static const CORE::CString classTypeName = "GUCEF::PATCHER::CProductUpdater";
    return classTypeName;
}

/*-------------------------------------------------------------------------*/

bool
CProductUpdater::BeginJob( TJobKind kind )
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_lock );
    if ( m_busy )
        return false;
    m_busy = true;
    m_cancel = false;
    m_jobId = ++m_nextJobId;
    m_jobKind = kind;
    m_phase = PHASE_IDLE;
    m_progress = SProgress();
    m_progress.jobId = m_jobId;
    m_progress.kind = kind;
    m_progress.running = true;
    m_lastProgressEventMs = 0;
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CProductUpdater::RunJob( TJobKind kind, SJobResult& result )
{GUCEF_TRACE;

    result = SJobResult();
    result.kind = kind;
    if ( !BeginJob( kind ) )
    {
        result.outcome = OUTCOME_FAILED;
        result.error = "the updater runs another job";
        return false;
    }
    ExecuteJob( kind, result );
    return result.success;
}

/*-------------------------------------------------------------------------*/

CORE::CFutureResult
CProductUpdater::RunJobAsync( TJobKind kind )
{GUCEF_TRACE;

    if ( !BeginJob( kind ) )
        return CORE::CFutureResult( CORE::TASKSTATUS_TASK_WITH_TYPE_EXISTS );

    CORE::CFutureResultSource source;
    CORE::CString poolName;
    {
        MT::CScopeMutex lock( m_lock );
        m_jobSource = source;
        m_hasJobSource = true;
        m_asyncKind = kind;
        poolName = m_settings.jobThreadPoolName.IsNULLOrEmpty() ? CProductUpdaterSettings::DefaultJobThreadPoolName : m_settings.jobThreadPoolName;
    }

    CORE::ThreadPoolPtr pool = CORE::CCoreGlobal::Instance()->GetTaskManager().GetOrCreateThreadPool( poolName, true );
    if ( !pool.IsNULL() && pool->GetDesiredMinNrOfWorkerThreads() < 2 )
        pool->SetDesiredMinNrOfWorkerThreads( 2 );
    CORE::CFutureResult queued( CORE::TASKSTATUS_QUEUEING_FAILED );
    if ( !pool.IsNULL() )
    {
        CORE::CASync async( pool );
        queued = async.QueueMemberCallback( this, &CProductUpdater::RunQueuedJob );
    }
    if ( queued.HasNoFuture() )
    {
        // the job cannot run on the pool: it ends here, with its events, as a failure
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, "ProductUpdater: A job cannot be queued on the thread pool \"" << poolName << "\"" );
        SJobResult result;
        result.kind = kind;
        result.jobId = m_jobId;
        result.outcome = OUTCOME_FAILED;
        result.error = "the job cannot be queued on the thread pool \"" + poolName + "\"";
        RaiseJobEvent( UpdateStartedEvent, result );
        RaiseJobEvent( UpdateFailedEvent, result );
        {
            MT::CScopeMutex lock( m_lock );
            m_lastResult = result;
            m_progress.running = false;
            m_hasJobSource = false;
            m_busy = false;
        }
        source.Fail( CORE::TASKSTATUS_QUEUEING_FAILED, result.error );
        return source.GetFuture();
    }
    m_queuedJobs.RemoveReady();
    m_queuedJobs.Add( queued );
    return source.GetFuture();
}

/*-------------------------------------------------------------------------*/

bool
CProductUpdater::RunQueuedJob( void )
{GUCEF_TRACE;

    TJobKind kind = JOB_NONE;
    CORE::CFutureResultSource source;
    {
        MT::CScopeMutex lock( m_lock );
        kind = m_asyncKind;
        source = m_jobSource;
    }

    SJobResult result;
    result.kind = kind;
    ExecuteJob( kind, result );

    // the future ends after the job, so a waiter sees the result and the updater free
    if ( result.success )
        source.Complete( GUCEF_NEW TJobResultData( result ), true );
    else
    if ( result.cancelled )
        source.Cancel();
    else
        source.Fail( CORE::TASKSTATUS_EXCEPTION_DURING_RUN, result.error );
    return true;
}

/*-------------------------------------------------------------------------*/

void
CProductUpdater::ExecuteJob( TJobKind kind, SJobResult& result )
{GUCEF_TRACE;

    SJob job;
    {
        MT::CScopeMutex lock( m_lock );
        job.settings = m_settings;
        result.jobId = m_jobId;
    }
    job.result = &result;
    result.kind = kind;
    job.root = CReleaseRepository::NormaliseVfsPath( job.settings.installRoot );
    job.contentRoot = CApplyTransaction::GetContentRoot( job.root, job.settings.applyMode );
    result.product = job.settings.product;
    result.channel = job.settings.channel;

    GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "ProductUpdater: Job " << result.jobId << " (" << JobKindToString( kind ) << ") starts for \"" << job.root << "\"" );
    RaiseJobEvent( UpdateStartedEvent, result );

    bool ok = false;
    try
    {
        ok = DoJob( job );
    }
    catch ( const std::exception& e )
    {
        result.error = CORE::CString( "an exception ended the job: " ) + e.what();
        ok = false;
    }
    catch ( ... )
    {
        result.error = "an exception ended the job";
        ok = false;
    }

    {
        MT::CScopeMutex lock( m_lock );
        result.phase = m_phase;
        m_activeScanner = GUCEF_NULL;
        m_activeTransfer = GUCEF_NULL;
    }
    const bool cancelled = !ok && IsCancelled();
    result.success = ok;
    result.cancelled = cancelled;
    if ( cancelled )
    {
        result.outcome = OUTCOME_CANCELLED;
        if ( result.error.IsNULLOrEmpty() )
            result.error = "the job was cancelled";
    }
    else
    if ( !ok && OUTCOME_ROLLED_BACK != result.outcome )
    {
        result.outcome = OUTCOME_FAILED;
        if ( result.error.IsNULLOrEmpty() )
            result.error = "the job failed";
    }

    SetPhase( PHASE_DONE );
    UpdateProgress( true );
    if ( ok )
    {
        GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "ProductUpdater: Job " << result.jobId << " (" << JobKindToString( kind ) << ") completed: " << OutcomeToString( result.outcome ) );
    }
    else
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, "ProductUpdater: Job " << result.jobId << " (" << JobKindToString( kind ) << ") " <<
            ( cancelled ? "was cancelled" : "failed" ) << " in phase " << PhaseToString( result.phase ) << ": " << result.error );
    }

    // exactly one terminal event, whatever happened
    RaiseJobEvent( cancelled ? UpdateCancelledEvent : ( ok ? UpdateCompletedEvent : UpdateFailedEvent ), result );

    MT::CScopeMutex lock( m_lock );
    m_lastResult = result;
    m_progress.running = false;
    m_hasJobSource = false;
    m_jobSource = CORE::CFutureResultSource();
    m_busy = false;
}

/*-------------------------------------------------------------------------*/

bool
CProductUpdater::JobFail( SJob& job, const CORE::CString& error )
{GUCEF_TRACE;

    if ( job.result->error.IsNULLOrEmpty() )
        job.result->error = error;
    return false;
}

/*-------------------------------------------------------------------------*/

bool
CProductUpdater::IsCancelled( void )
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_lock );
    if ( !m_cancel && m_hasJobSource && m_jobSource.IsCancellationRequested() )
    {
        m_cancel = true;
        if ( GUCEF_NULL != m_activeScanner )
            m_activeScanner->RequestCancellation();
        if ( GUCEF_NULL != m_activeTransfer )
            m_activeTransfer->RequestCancellation();
    }
    return m_cancel;
}

/*-------------------------------------------------------------------------*/

void
CProductUpdater::SetPhase( TPhase phase )
{GUCEF_TRACE;

    {
        MT::CScopeMutex lock( m_lock );
        m_phase = phase;
        m_progress.phase = phase;
        m_progress.bytesDone = 0;
        m_progress.bytesTotal = 0;
        m_progress.filesDone = 0;
        m_progress.filesTotal = 0;
        m_progress.bytesPerSecond = 0.0;
        m_progress.etaMs = -1;
    }
    if ( PHASE_IDLE != m_testCancelAtPhase && phase == m_testCancelAtPhase )
        RequestCancellation();
    if ( PHASE_DONE != phase )
        UpdateProgress( true );
}

/*-------------------------------------------------------------------------*/

void
CProductUpdater::InvalidatePrepared( void )
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_lock );
    m_prepared = SPrepared();
}

/*-------------------------------------------------------------------------*/

bool
CProductUpdater::DoJob( SJob& job )
{GUCEF_TRACE;

    SJobResult& result = *job.result;
    if ( job.root.IsNULLOrEmpty() )
        return JobFail( job, "the settings name no install root" );
    if ( job.settings.documentCodec.IsNULLOrEmpty() )
        job.settings.documentCodec = CProductUpdaterSettings::DefaultDocumentCodec;

    switch ( result.kind )
    {
        case JOB_CHECK:
        {
            bool newer = false;
            return StepLoadState( job ) && StepCheck( job, newer );
        }
        case JOB_PLAN:
        {
            bool newer = false;
            if ( !StepLoadState( job ) || !StepCheck( job, newer ) )
                return false;
            if ( !newer )
                return true;
            if ( !StepScanAndPlan( job, false ) )
                return false;
            result.outcome = OUTCOME_PLANNED;
            return true;
        }
        case JOB_PREPARE:
        {
            bool newer = false;
            if ( !PrepareJob( job, newer ) )
                return false;
            if ( newer )
                result.outcome = OUTCOME_PREPARED;
            return true;
        }
        case JOB_APPLY:
        case JOB_UPDATE:
        {
            bool newer = false;
            if ( !PrepareJob( job, newer ) )
                return false;
            if ( !newer )
                return true;
            return StepApply( job, true );
        }
        case JOB_VERIFY:
        case JOB_REPAIR:
        {
            if ( !StepLoadState( job ) )
                return false;
            if ( JOB_REPAIR == result.kind && !StepRefuseUnfinishedApply( job ) )
                return false;
            SetPhase( PHASE_CHECK );
            if ( !job.state.HasInstalledRelease() )
                return JobFail( job, "nothing is installed to verify" );
            if ( !LoadCurrentManifest( job ) )
                return false;
            if ( IsCancelled() )
                return false;
            if ( !StepScanAndPlan( job, true ) )
                return false;
            for ( size_t i=0; i<job.plan.operations.size(); ++i )
            {
                if ( CReleasePlanner::OPERATION_KEEP != job.plan.operations[ i ].type )
                    result.damagedFiles.push_back( job.plan.operations[ i ].path );
            }
            if ( result.damagedFiles.empty() )
            {
                result.outcome = OUTCOME_VERIFIED_INTACT;
                return true;
            }
            result.outcome = OUTCOME_VERIFIED_DAMAGED;
            if ( JOB_VERIFY == result.kind )
                return true;
            if ( !StepTransfer( job ) || !StepStoreTargetManifest( job ) )
                return false;
            if ( !StepApply( job, false ) )
                return false;
            result.outcome = OUTCOME_REPAIRED;
            return true;
        }
        case JOB_RECOVER:
        {
            if ( !StepLoadState( job ) )
                return false;
            StepRecoverPacks( job );
            return StepRecover( job, !job.settings.manualHealthDecision, true );
        }
        case JOB_COMMIT:
        case JOB_ROLLBACK:
        {
            return StepLoadState( job ) && StepRecover( job, true, JOB_COMMIT == result.kind );
        }
        default:
        {
            return JobFail( job, "the job is of an unknown kind" );
        }
    }
}

/*-------------------------------------------------------------------------*/

bool
CProductUpdater::StepLoadState( SJob& job )
{GUCEF_TRACE;

    CInstallStateStore store( job.root, job.settings.documentCodec );
    CInstallStateStore::TLoadSource loadSource = CInstallStateStore::LOADED_NONE;
    if ( !store.Load( job.state, loadSource ) )
        return JobFail( job, "the install state of \"" + job.root + "\" cannot be read: the install needs a repair" );
    if ( CInstallStateStore::LOADED_BACKUP == loadSource )
        GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "ProductUpdater: The install state of \"" << job.root << "\" was read from its backup copy" );
    if ( !StepReconcileExternal( job, store ) )
        return false;
    job.result->installedSequence = job.state.sequence;
    if ( job.result->product.IsNULLOrEmpty() )
        job.result->product = job.state.product;
    if ( job.result->channel.IsNULLOrEmpty() )
        job.result->channel = job.state.channel;
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CProductUpdater::StepReconcileExternal( SJob& job, CInstallStateStore& store )
{GUCEF_TRACE;

    // a layout of directories per version with a link to the active one is the layout of others (a package): only a
    // side by side install has an active release that others can swap, and an apply that is not over is not touched
    if ( CApplyJournal::MODE_SIDE_BY_SIDE != job.settings.applyMode )
        return true;
    if ( Vfs().FileExists( CApplyTransaction::GetJournalPath( job.root ) ) )
        return true;

    const CExternalInstall::SInspection inspection = CExternalInstall::Inspect( CApplyTransaction::GetCurrentDir( job.root ) );
    CInstallState reconciled = job.state;
    CExternalInstall::TVerdict verdict = CExternalInstall::VERDICT_NO_CHANGE;
    if ( !CExternalInstall::Reconcile( inspection, reconciled, verdict ) )
        return true;

    if ( !store.Save( reconciled ) )
        return JobFail( job, "the install state of \"" + job.root + "\" cannot be stored after the install was found " +
                        CExternalInstall::VerdictToString( verdict ) );
    GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "ProductUpdater: The active release of \"" << job.root << "\" is " << CExternalInstall::VerdictToString( verdict ) <<
        ": a " << CExternalInstall::KindToString( inspection.kind ) << " of " << inspection.fileCount << " files, the baseline is that install now" );
    job.state = reconciled;
    InvalidatePrepared();
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CProductUpdater::StepRefuseUnfinishedApply( SJob& job )
{GUCEF_TRACE;

    if ( Vfs().FileExists( CApplyTransaction::GetJournalPath( job.root ) ) )
        return JobFail( job, "an apply of \"" + job.root + "\" was interrupted: Recover() first" );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CProductUpdater::StepCheck( SJob& job, bool& newerAvailable )
{GUCEF_TRACE;

    SJobResult& result = *job.result;
    newerAvailable = false;
    SetPhase( PHASE_CHECK );

    TCheckData started;
    started.GetData().jobId = result.jobId;
    started.GetData().product = result.product;
    started.GetData().channel = result.channel;
    started.GetData().installedSequence = job.state.sequence;
    NotifyObserversFromThread( CheckStartedEvent, &started );

    VFS::CVFS& vfs = Vfs();
    CORE::CString errors;
    bool found = false;
    for ( size_t s=0; s<job.settings.sources.size() && !found; ++s )
    {
        if ( IsCancelled() )
            return false;
        const CORE::CString prefix = CReleaseRepository::NormaliseVfsPath( job.settings.sources[ s ] );
        const CORE::CString documents = CReleaseRepository::JoinVfsPath( prefix, ReleaseDocumentDir );
        CORE::CString error;

        CORE::CDynamicBuffer bytes;
        CReleaseManifest manifest;
        CVfsDocumentFile::TLoadResult loaded = CVfsDocumentFile::LoadBytes( vfs, documents + '/' + ManifestFileName, bytes );
        if ( CVfsDocumentFile::LOAD_OK != loaded )
            error = "has no readable manifest";
        else
        if ( !CVfsDocumentFile::FromBytes( bytes, job.settings.documentCodec, manifest ) )
            error = "has a manifest that does not parse";
        else
        {
            CReleaseValidationReport report;
            manifest.Validate( report );
            if ( !report.IsValid() )
                error = "has a manifest that does not validate: " + report.GetFirstErrorDescription();
            else
            if ( !job.settings.product.IsNULLOrEmpty() && job.settings.product != manifest.product )
                error = "holds the product \"" + manifest.product + "\", not \"" + job.settings.product + "\"";
            else
            if ( !job.settings.channel.IsNULLOrEmpty() && job.settings.channel != manifest.channel )
                error = "holds the channel \"" + manifest.channel + "\", not \"" + job.settings.channel + "\"";
            else
            if ( job.state.HasInstalledRelease() && ( job.state.product != manifest.product || job.state.channel != manifest.channel ) )
                error = "holds " + manifest.product + "/" + manifest.channel + ", the install has " + job.state.product + "/" + job.state.channel;
        }

        const CORE::CString manifestSha256 = error.IsNULLOrEmpty() ? CVfsDocumentFile::Sha256Hex( bytes ) : CORE::CString::Empty;
        if ( error.IsNULLOrEmpty() )
        {
            // the pointer, when the view has one, names this very manifest
            const CORE::CString pointerPath = documents + '/' + PointerFileName;
            if ( vfs.FileExists( pointerPath ) )
            {
                CChannelPointer pointer;
                if ( CVfsDocumentFile::LOAD_OK != CVfsDocumentFile::Load( vfs, pointerPath, job.settings.documentCodec, pointer ) )
                    error = "has a pointer that cannot be read";
                else
                if ( !pointer.IsConsistentWith( manifest, manifestSha256 ) )
                    error = "has a pointer that names another manifest";
            }
        }

        if ( !error.IsNULLOrEmpty() )
        {
            GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "ProductUpdater: The source \"" << prefix << "\" " << error );
            errors += ( errors.IsNULLOrEmpty() ? "" : "; " ) + ( "\"" + prefix + "\" " + error );
            continue;
        }

        job.manifest = manifest;
        job.manifestBytes = bytes;
        job.manifestSha256 = manifestSha256;
        job.source = prefix;
        job.hasManifest = true;
        found = true;
    }

    if ( !found )
    {
        const CORE::CString error = job.settings.sources.empty() ? CORE::CString( "the settings name no source" ) : "no source holds a sound release: " + errors;
        TCheckData failed;
        failed.GetData() = started.GetData();
        failed.GetData().error = error;
        NotifyObserversFromThread( CheckFailedEvent, &failed );
        return JobFail( job, error );
    }

    result.product = job.manifest.product;
    result.channel = job.manifest.channel;
    result.targetSequence = job.manifest.sequence;
    result.targetVersion = job.manifest.version;
    result.source = job.source;
    result.manifest = job.manifest;
    result.hasManifest = true;

    CInstallState::TSequenceVerdict verdict = job.state.AcceptsSequence( job.manifest.product, job.manifest.channel, job.manifest.sequence );
    TOutcome outcome = OUTCOME_UP_TO_DATE;
    if ( CInstallState::SEQUENCE_NEWER == verdict )
    {
        if ( job.state.IsSequenceBad( job.manifest.product, job.manifest.channel, job.manifest.sequence ) )
            outcome = OUTCOME_SEQUENCE_KNOWN_BAD;
        else
        {
            outcome = OUTCOME_UPDATE_AVAILABLE;
            newerAvailable = true;
        }
    }
    else
    if ( CInstallState::SEQUENCE_ROLLBACK == verdict )
    {
        outcome = OUTCOME_SOURCE_BEHIND;
    }
    result.outcome = outcome;

    GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "ProductUpdater: " << job.manifest.product << "/" << job.manifest.channel << " sequence " << job.manifest.sequence <<
        " from \"" << job.source << "\" over installed " << job.state.sequence << ": " << OutcomeToString( outcome ) );

    TCheckData completed;
    completed.GetData() = started.GetData();
    completed.GetData().verdict = outcome;
    completed.GetData().product = job.manifest.product;
    completed.GetData().channel = job.manifest.channel;
    completed.GetData().availableSequence = job.manifest.sequence;
    completed.GetData().availableVersion = job.manifest.version;
    completed.GetData().source = job.source;
    NotifyObserversFromThread( CheckCompletedEvent, &completed );
    return !IsCancelled();
}

/*-------------------------------------------------------------------------*/

bool
CProductUpdater::StepScanAndPlan( SJob& job, bool verifyMode )
{GUCEF_TRACE;

    SJobResult& result = *job.result;
    if ( IsCancelled() )
        return false;
    SetPhase( PHASE_SCAN );

    // the paths of the target are worth reading; other files without a record are not the product's
    CReleaseDocumentRules::TPathSet interest;
    for ( size_t c=0; c<job.manifest.components.size(); ++c )
        for ( size_t f=0; f<job.manifest.components[ c ].files.size(); ++f )
            interest.insert( job.manifest.components[ c ].files[ f ].path );

    CInstallScanner scanner;
    scanner.SetSettings( job.settings.GetScannerSettings( verifyMode ) );
    scanner.SetListener( this );
    scanner.SetPathsOfInterest( interest );
    {
        MT::CScopeMutex lock( m_lock );
        if ( m_hasJobSource )
            scanner.SetCancellationSource( m_jobSource );
        m_activeScanner = &scanner;
        if ( m_cancel )
            scanner.RequestCancellation();
    }
    const bool scanned = scanner.Scan( job.contentRoot, job.state, job.scan );
    {
        MT::CScopeMutex lock( m_lock );
        m_activeScanner = GUCEF_NULL;
    }
    result.scan = scanner.GetProgress();
    if ( !scanned )
        return JobFail( job, scanner.GetLastError() );
    RaiseLocalFileEvents( job );
    if ( IsCancelled() )
        return false;

    SetPhase( PHASE_PLAN );
    CReleasePlanner::SPolicy policy;
    if ( job.settings.protectStoreOwnedComponents )
        policy.ProtectStoreOwnedComponents( job.manifest );
    policy.deselectedOptionalComponents = job.settings.deselectedOptionalComponents;
    policy.excludedComponents = job.settings.excludedComponents;
    if ( job.settings.excludeStoreOwnedComponents )
        policy.ExcludeStoreOwnedComponents( job.manifest );
    policy.caseInsensitiveTarget = job.settings.caseInsensitiveTarget;
    CReleasePlanner::TKnownDigestMap known;
    CReleaseValidationReport report;
    if ( !CReleasePlanner::Plan( job.manifest, job.state, job.scan, policy, known, job.plan, &report ) )
        return JobFail( job, "the release cannot be planned: " + report.GetFirstErrorDescription() );
    result.plan = job.plan;
    result.hasPlan = true;

    TPlanData planData;
    planData.GetData().jobId = result.jobId;
    planData.GetData().targetSequence = job.manifest.sequence;
    planData.GetData().totals = job.plan.totals;
    planData.GetData().conflictCount = (UInt32) job.plan.conflicts.size();
    planData.GetData().noticeCount = (UInt32) job.plan.notices.size();
    NotifyObserversFromThread( PlanReadyEvent, &planData );

    if ( job.plan.HasConflicts() )
    {
        const CReleasePlanner::SIssue& first = job.plan.conflicts.front();
        return JobFail( job, "the plan has " + CORE::ToString( (UInt32) job.plan.conflicts.size() ) + " conflicts, the first is " +
                        CReleasePlanner::IssueKindToString( first.kind ) + " at \"" + first.path + "\"" );
    }
    return !IsCancelled();
}

/*-------------------------------------------------------------------------*/

void
CProductUpdater::RaiseLocalFileEvents( const SJob& job )
{GUCEF_TRACE;

    typedef GUCEF::map< CORE::CString, const CReleasePlanner::SScanResult*, CReleaseDocumentRules::SPathLess > TScanIndex;
    TScanIndex index;
    for ( size_t i=0; i<job.scan.size(); ++i )
        index[ job.scan[ i ].path ] = &job.scan[ i ];

    for ( size_t c=0; c<job.manifest.components.size(); ++c )
    {
        const CReleaseComponent& component = job.manifest.components[ c ];
        if ( job.settings.IsComponentLeftOut( component ) )
            continue;
        for ( size_t f=0; f<component.files.size(); ++f )
        {
            const CReleaseFileEntry& entry = component.files[ f ];
            TScanIndex::const_iterator i = index.find( entry.path );
            const CReleasePlanner::SScanResult* scan = i == index.end() ? GUCEF_NULL : (*i).second;
            if ( GUCEF_NULL == scan || !scan->exists )
            {
                RaiseFileEvent( LocalFileNotFoundEvent, entry.path, CORE::CString::Empty, 0, entry.size, entry.sha256, CORE::CString::Empty, CORE::CString::Empty );
                continue;
            }
            const bool known = !scan->sha256.IsNULLOrEmpty() && CReleasePlanner::UnknownDigest != scan->sha256;
            const CORE::CString actual = known ? scan->sha256 : CORE::CString::Empty;
            if ( known && scan->sha256 == entry.sha256 && scan->size == entry.size )
                RaiseFileEvent( LocalFileIsOkEvent, entry.path, CORE::CString::Empty, scan->size, entry.size, entry.sha256, actual, CORE::CString::Empty );
            else
                RaiseFileEvent( LocalFileHashMismatchEvent, entry.path, CORE::CString::Empty, scan->size, entry.size, entry.sha256, actual,
                                known ? CORE::CString( "the content differs" ) : CORE::CString( "the content is unknown" ) );
        }
    }
}

/*-------------------------------------------------------------------------*/

bool
CProductUpdater::StepTransfer( SJob& job )
{GUCEF_TRACE;

    SJobResult& result = *job.result;
    if ( IsCancelled() )
        return false;
    SetPhase( PHASE_TRANSFER );

    CTransferStage transfer;
    transfer.SetSettings( job.settings.GetTransferSettings() );
    {
        MT::CScopeMutex lock( m_lock );
        transfer.SetSourceHealth( m_sourceHealth );
    }
    transfer.SetSources( job.settings.sources );
    transfer.SetListener( this );
    transfer.SetReadHook( m_readHook );
    {
        MT::CScopeMutex lock( m_lock );
        if ( m_hasJobSource )
            transfer.SetCancellationSource( m_jobSource );
        if ( m_paused )
            transfer.Pause();
        if ( m_cancel )
            transfer.RequestCancellation();
        m_activeTransfer = &transfer;
    }
    const bool staged = transfer.Run( job.plan, job.root, job.manifest.sequence, job.settings.applyMode );
    {
        MT::CScopeMutex lock( m_lock );
        m_activeTransfer = GUCEF_NULL;
        m_sourceHealth = transfer.GetSourceHealth();
    }
    result.transfer = transfer.GetProgress();
    if ( !staged )
        return JobFail( job, transfer.GetLastError() );
    return !IsCancelled();
}

/*-------------------------------------------------------------------------*/

bool
CProductUpdater::StepPackDeltas( SJob& job )
{GUCEF_TRACE;

    SJobResult& result = *job.result;
    result.packs.clear();

    // a release that requires a kind of delivery that this engine cannot do is refused, with the reason, whatever the policy says
    for ( size_t c=0; c<job.manifest.components.size(); ++c )
    {
        const CReleaseComponent& component = job.manifest.components[ c ];
        if ( job.settings.IsComponentLeftOut( component ) )
            continue;
        for ( size_t p=0; p<component.packs.size(); ++p )
        {
            if ( component.packs[ p ].required && ( GUCEF_NULL == m_contentRegistry || !m_contentRegistry->IsRegistered( component.packs[ p ].kind ) ) )
                return JobFail( job, "the release requires the pack \"" + component.packs[ p ].target + "\" to be delivered by the kind \"" +
                                component.packs[ p ].kind + "\", for which this engine has no strategy" );
        }
    }
    if ( !job.settings.packDelta.enabled || GUCEF_NULL == m_contentRegistry )
        return !IsCancelled();
    if ( IsCancelled() )
        return false;

    // packs of the release that the plan fetches are made from deltas where a chain is cheaper than the base
    CPackDeltaStage stage;
    stage.SetRegistry( m_contentRegistry );
    stage.SetSettings( job.settings.packDelta );
    stage.SetTransferSettings( job.settings.GetTransferSettings() );
    stage.SetSources( job.settings.sources );
    stage.SetListener( this );
    stage.SetReadHook( m_readHook );
    {
        MT::CScopeMutex lock( m_lock );
        stage.SetExcludedBlobs( m_excludedPackBlobs );
        if ( m_hasJobSource )
            stage.SetCancellationSource( m_jobSource );
        if ( m_cancel )
            stage.RequestCancellation();
        m_activePackStage = &stage;
    }
    const bool ran = stage.Run( job.manifest, job.plan, job.root, job.contentRoot, job.manifest.sequence );
    {
        MT::CScopeMutex lock( m_lock );
        m_activePackStage = GUCEF_NULL;
        m_excludedPackBlobs = stage.GetExcludedBlobs();
    }
    stage.Cleanup( job.root, job.manifest.sequence );
    result.packs = stage.GetResults();
    for ( size_t i=0; i<result.packs.size(); ++i )
    {
        const CPackDeltaStage::CPackResult& pack = result.packs[ i ];
        TPackDeltaData data;
        data.GetData().jobId = result.jobId;
        data.GetData().component = pack.component;
        data.GetData().target = pack.target;
        data.GetData().kind = pack.kind;
        data.GetData().installedVersion = pack.installedVersion;
        data.GetData().targetVersion = pack.targetVersion;
        data.GetData().links = pack.linksPlanned;
        data.GetData().chainBytes = pack.chainBytes;
        data.GetData().baseBytes = pack.baseBytes;
        data.GetData().savedBytes = pack.GetSavedBytes();
        data.GetData().detail = pack.detail;
        if ( CPackDeltaPlanner::ACTION_APPLY_CHAIN == pack.action )
            NotifyObserversFromThread( PackDeltaPlannedEvent, &data );
        if ( pack.applied )
            NotifyObserversFromThread( PackDeltaAppliedEvent, &data );
        else
            NotifyObserversFromThread( PackDeltaFellBackEvent, &data );
    }
    if ( !ran )
    {
        if ( IsCancelled() )
            return false;
        return JobFail( job, stage.GetLastError() );
    }
    return !IsCancelled();
}

/*-------------------------------------------------------------------------*/

void
CProductUpdater::StepRecoverPacks( SJob& job )
{GUCEF_TRACE;

    // what an update of a pack by the library left when it was cut (a tool run by hand, an earlier crash)
    if ( !job.settings.packDelta.enabled || !job.settings.packDelta.recoverAtStart || GUCEF_NULL == m_contentRegistry )
        return;
    CORE::CDynamicBuffer bytes;
    CReleaseManifest installed;
    if ( CVfsDocumentFile::LOAD_OK != CVfsDocumentFile::LoadBytes( Vfs(), PatchFile( job.root, InstalledManifestFileName ), bytes ) ||
         !CVfsDocumentFile::FromBytes( bytes, job.settings.documentCodec, installed ) )
        return;
    CPackDeltaStage stage;
    stage.SetRegistry( m_contentRegistry );
    stage.RecoverPacks( installed, job.contentRoot );
}

/*-------------------------------------------------------------------------*/

void
CProductUpdater::StepMaintainPacks( SJob& job )
{GUCEF_TRACE;

    SJobResult& result = *job.result;
    result.packsMaintained = 0;
    if ( !job.settings.packDelta.maintainAfterUpdate || GUCEF_NULL == m_contentRegistry )
        return;
    VFS::CVFS& vfs = Vfs();
    for ( size_t c=0; c<job.manifest.components.size(); ++c )
    {
        const CReleaseComponent& component = job.manifest.components[ c ];
        if ( job.settings.IsComponentLeftOut( component ) )
            continue;
        for ( size_t p=0; p<component.packs.size(); ++p )
        {
            TContentUpdateStrategyPtr strategy;
            if ( !m_contentRegistry->TryGet( component.packs[ p ].kind, strategy ) || strategy.IsNULL() )
                continue;
            const CORE::CString path = CReleaseRepository::JoinVfsPath( job.contentRoot, component.packs[ p ].target );
            bool wanted = false;
            CContentUpdateOutcome outcome;
            if ( !strategy->EvaluateMaintenance( vfs, path, wanted, outcome ) || !wanted )
                continue;
            CContentUpdateOutcome done;
            if ( strategy->Maintain( vfs, path, done ) )
                ++result.packsMaintained;
            else
                GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "ProductUpdater: The maintenance of \"" << path << "\" failed: " << done.detail );
        }
    }
}

/*-------------------------------------------------------------------------*/

bool
CProductUpdater::StepStoreTargetManifest( SJob& job )
{GUCEF_TRACE;

    // the release being applied, as its bytes: a recovery after a crash commits with it
    if ( !CVfsDocumentFile::StoreBytesAtomically( Vfs(), PatchFile( job.root, TargetManifestFileName ), job.manifestBytes ) )
        return JobFail( job, "the manifest of the release cannot be kept in \"" + CApplyTransaction::GetPatchDir( job.root ) + "\"" );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CProductUpdater::PrepareJob( SJob& job, bool& newerAvailable )
{GUCEF_TRACE;

    SJobResult& result = *job.result;
    newerAvailable = false;
    if ( !StepLoadState( job ) || !StepRefuseUnfinishedApply( job ) )
        return false;
    StepRecoverPacks( job );

    // what this object prepared before, when the install is still as it was then
    if ( JOB_APPLY == result.kind )
    {
        SPrepared prepared;
        {
            MT::CScopeMutex lock( m_lock );
            prepared = m_prepared;
        }
        if ( prepared.valid && prepared.installedSequence == job.state.sequence && prepared.externalFingerprint == job.state.externalFingerprint )
        {
            job.manifest = prepared.manifest;
            job.manifestBytes = prepared.manifestBytes;
            job.manifestSha256 = prepared.manifestSha256;
            job.source = prepared.source;
            job.plan = prepared.plan;
            job.hasManifest = true;
            result.product = job.manifest.product;
            result.channel = job.manifest.channel;
            result.targetSequence = job.manifest.sequence;
            result.targetVersion = job.manifest.version;
            result.source = job.source;
            result.manifest = job.manifest;
            result.hasManifest = true;
            result.plan = job.plan;
            result.hasPlan = true;
            result.outcome = OUTCOME_UPDATE_AVAILABLE;
            newerAvailable = true;
            return !IsCancelled();
        }
    }

    InvalidatePrepared();
    if ( !StepCheck( job, newerAvailable ) )
        return false;
    if ( !newerAvailable )
        return true;
    if ( !StepScanAndPlan( job, false ) )
        return false;
    if ( job.state.IsExternal() && PlanIsAlreadyInstalled( job ) )
    {
        // others installed this very release (a package of the same build): nothing to change, and not to restart
        GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "ProductUpdater: The install of others in \"" << job.root << "\" holds sequence " << job.manifest.sequence <<
            " of " << job.manifest.product << " already: it is accepted as it is" );
        job.state.RecordAcceptedSequence( job.manifest.product, job.manifest.channel, job.manifest.sequence );
        CInstallStateStore store( job.root, job.settings.documentCodec );
        if ( !store.Save( job.state ) )
            return JobFail( job, "the install state of \"" + job.root + "\" cannot be stored" );
        newerAvailable = false;
        result.outcome = OUTCOME_UP_TO_DATE;
        return !IsCancelled();
    }
    if ( !StepPackDeltas( job ) || !StepTransfer( job ) || !StepStoreTargetManifest( job ) )
        return false;

    MT::CScopeMutex lock( m_lock );
    m_prepared.valid = true;
    m_prepared.installedSequence = job.state.sequence;
    m_prepared.externalFingerprint = job.state.externalFingerprint;
    m_prepared.manifest = job.manifest;
    m_prepared.manifestBytes = job.manifestBytes;
    m_prepared.manifestSha256 = job.manifestSha256;
    m_prepared.source = job.source;
    m_prepared.plan = job.plan;
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CProductUpdater::PlanIsAlreadyInstalled( const SJob& job ) const
{GUCEF_TRACE;

    const CReleasePlanner::STotals& totals = job.plan.totals;
    if ( 0 == totals.keepCount || 0 != totals.fetchCount || 0 != totals.localCopyCount || 0 != totals.moveCount ||
         0 != totals.deleteCount || job.plan.HasConflicts() )
        return false;

    // files of others have no record, so the plan asks to set the attributes of every file the release gives some: they
    // are the same when the file has them already (the executable bit); other attributes are not looked at
    VFS::CVFS& vfs = Vfs();
    for ( size_t i=0; i<job.plan.operations.size(); ++i )
    {
        const CReleasePlanner::SOperation& operation = job.plan.operations[ i ];
        if ( CReleasePlanner::OPERATION_SET_ATTRIBUTES != operation.type )
            continue;
        if ( !operation.entry.attributes.empty() )
            return false;
        CORE::CResourceMetaData metaData;
        if ( !vfs.GetFileMetaData( CReleaseRepository::JoinVfsPath( job.contentRoot, operation.path ), metaData ) ||
             !metaData.hasIsExecutable || metaData.isExecutable != operation.entry.executable )
            return false;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CProductUpdater::StopTarget( SJob& job, CORE::CString& reason )
{GUCEF_TRACE;

    reason.Clear();
    if ( m_targetControl->StopTarget( reason ) )
        return true;
    if ( reason.IsNULLOrEmpty() )
        reason = "the target does not stop";
    GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, "ProductUpdater: The target of \"" << job.root << "\" cannot be stopped: " << reason );
    return false;
}

/*-------------------------------------------------------------------------*/

bool
CProductUpdater::StartTarget( SJob& job, CORE::CString& reason )
{GUCEF_TRACE;

    reason.Clear();
    if ( m_targetControl->StartTarget( reason ) )
        return true;
    if ( reason.IsNULLOrEmpty() )
        reason = "the target does not start";
    GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, "ProductUpdater: The target of \"" << job.root << "\" cannot be started: " << reason );
    return false;
}

/*-------------------------------------------------------------------------*/

bool
CProductUpdater::StepApply( SJob& job, bool withHealthGate )
{GUCEF_TRACE;

    SJobResult& result = *job.result;
    if ( IsCancelled() )
        return false;
    SetPhase( PHASE_APPLY );
    RaiseApplyEvent( ApplyStartedEvent, job, (UInt32) job.plan.operations.size(), CORE::CString::Empty );

    // others may have swapped the active release since it was read (a package upgrade that ignored the lock)
    if ( CApplyJournal::MODE_SIDE_BY_SIDE == job.settings.applyMode )
    {
        const CExternalInstall::SInspection inspection = CExternalInstall::Inspect( CApplyTransaction::GetCurrentDir( job.root ), job.state.IsExternal() );
        CInstallState reconciled = job.state;
        CExternalInstall::TVerdict verdict = CExternalInstall::VERDICT_NO_CHANGE;
        if ( CExternalInstall::Reconcile( inspection, reconciled, verdict ) )
        {
            InvalidatePrepared();
            return JobFail( job, "the active release of \"" + job.root + "\" was " + CExternalInstall::VerdictToString( verdict ) +
                            " while the update was prepared: nothing was applied, the next run takes it as it is" );
        }
    }

    CORE::CString reason;
    if ( !StopTarget( job, reason ) )
        return JobFail( job, "the target cannot be stopped for the apply: " + reason );

    CApplyTransaction transaction;
    transaction.SetCodec( job.settings.documentCodec );
    if ( m_testCrashAfterSteps > 0 )
        transaction.SetTestCrashAfterSteps( m_testCrashAfterSteps );

    if ( !transaction.Begin( job.plan, job.manifest, job.state, job.root, CORE::CString::Empty, job.settings.applyMode ) )
    {
        if ( transaction.HasCrashed() )
            return JobFail( job, "the apply stopped as if the process died (test)" );
        const CORE::CString error = transaction.GetLastError();
        InvalidatePrepared();
        CORE::CString startReason;
        StartTarget( job, startReason );
        return JobFail( job, "the apply cannot begin: " + error );
    }
    InvalidatePrepared();

    if ( !transaction.Apply() )
    {
        if ( transaction.HasCrashed() )
            return JobFail( job, "the apply stopped as if the process died (test)" );
        const CORE::CString error = transaction.GetLastError();
        const CApplyJournal& journal = transaction.GetJournal();
        const CORE::CString failedPath = journal.cursor < journal.operations.size() ? journal.operations[ journal.cursor ].path : CORE::CString::Empty;
        RaiseFileEvent( FileReplacementFailedEvent, failedPath, CORE::CString::Empty, 0, 0, CORE::CString::Empty, CORE::CString::Empty, error );
        RaiseApplyEvent( RolledBackEvent, job, (UInt32) journal.operations.size(), error );
        Vfs().DeleteFile( PatchFile( job.root, TargetManifestFileName ), true );
        CORE::CString startReason;
        StartTarget( job, startReason );
        result.outcome = OUTCOME_ROLLED_BACK;
        return JobFail( job, "the apply failed and was rolled back: " + error );
    }

    // the files are in place
    for ( size_t i=0; i<job.plan.operations.size(); ++i )
    {
        const CReleasePlanner::SOperation& operation = job.plan.operations[ i ];
        if ( CReleasePlanner::OPERATION_FETCH == operation.type || CReleasePlanner::OPERATION_LOCAL_COPY == operation.type ||
             CReleasePlanner::OPERATION_MOVE == operation.type )
            RaiseFileEvent( FileReplacedEvent, operation.path, operation.sourcePath, operation.entry.size, operation.entry.size,
                            operation.entry.sha256, operation.entry.sha256, CReleasePlanner::OperationTypeToString( operation.type ) );
    }

    if ( !StartTarget( job, reason ) )
    {
        // a release that does not start is not healthy
        RollbackApplied( job, transaction, withHealthGate, "the target does not start: " + reason );
        return JobFail( job, "the target does not start after the apply, the apply was rolled back: " + reason );
    }
    if ( IsCancelled() )
    {
        RollbackApplied( job, transaction, false, "the job was cancelled" );
        return false;
    }

    if ( !withHealthGate )
    {
        SetPhase( PHASE_COMMIT );
        if ( !CommitApplied( job, transaction ) )
            return false;
        result.outcome = OUTCOME_COMMITTED;
        return true;
    }
    if ( job.settings.manualHealthDecision )
    {
        result.outcome = OUTCOME_AWAITING_DECISION;
        return true;
    }

    SetPhase( PHASE_HEALTH );
    CORE::CString healthDetail;
    THealthDecision decision = RunHealthGate( job, healthDetail );
    if ( HEALTH_KEEP == decision )
    {
        SetPhase( PHASE_COMMIT );
        if ( !CommitApplied( job, transaction ) )
            return false;
        result.outcome = OUTCOME_COMMITTED;
        return true;
    }
    if ( HEALTH_CANCELLED == decision )
    {
        RollbackApplied( job, transaction, false, "the job was cancelled" );
        return false;
    }
    if ( !RollbackApplied( job, transaction, true, "the release is not healthy: " + healthDetail ) )
        return false;
    return JobFail( job, "the release is not healthy, the apply was rolled back: " + healthDetail );
}

/*-------------------------------------------------------------------------*/

CProductUpdater::THealthDecision
CProductUpdater::RunHealthGate( SJob& job, CORE::CString& detail )
{GUCEF_TRACE;

    detail.Clear();
    if ( GUCEF_NULL == m_healthProbe )
    {
        detail = "there is no health probe";
        return HEALTH_KEEP;
    }

    const CORE::CIMonotonicClock& clock = GUCEF_NULL != m_healthClock ? *m_healthClock : CORE::CSystemMonotonicClock::Instance();
    CHealthGate gate;
    m_healthProbe->Reset();
    for ( ;; )
    {
        CHealthGate::TDecision decision = gate.Evaluate( *m_healthProbe, job.settings.healthSettleMs, job.settings.healthTimeoutMs, clock );
        if ( CHealthGate::DECISION_KEEP == decision )
        {
            detail = gate.GetDetail();
            GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "ProductUpdater: Sequence " << job.manifest.sequence << " is healthy: " << gate.GetDetail() );
            return HEALTH_KEEP;
        }
        if ( CHealthGate::DECISION_ROLLBACK == decision )
        {
            detail = gate.GetDetail();
            GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "ProductUpdater: Sequence " << job.manifest.sequence << " is not healthy: " << gate.GetDetail() );
            return HEALTH_ROLLBACK;
        }
        if ( IsCancelled() )
            return HEALTH_CANCELLED;
        MT::ThreadDelay( job.settings.healthPollIntervalMs > 0 ? job.settings.healthPollIntervalMs : 1 );
    }
}

/*-------------------------------------------------------------------------*/

CInstallState
CProductUpdater::BuildCommittedState( const SJob& job ) const
{GUCEF_TRACE;

    // what is installed now: the target, with the stamps the files have and the digests the stage verified
    VFS::CVFS& vfs = Vfs();
    CInstallState state = job.state;
    state.ClearFiles();
    state.product = job.manifest.product;
    state.channel = job.manifest.channel;
    state.sequence = job.manifest.sequence;
    state.version = job.manifest.version;
    state.manifestSha256 = job.manifestSha256;
    state.externalOrigin.Clear();
    state.externalFingerprint.Clear();
    const UInt64 now = NowUtcMs();
    for ( size_t c=0; c<job.manifest.components.size(); ++c )
    {
        const CReleaseComponent& component = job.manifest.components[ c ];
        if ( job.settings.IsComponentLeftOut( component ) )
            continue;
        for ( size_t f=0; f<component.files.size(); ++f )
        {
            const CReleaseFileEntry& entry = component.files[ f ];
            CORE::CResourceMetaData metaData;
            if ( !vfs.GetFileMetaData( CReleaseRepository::JoinVfsPath( job.contentRoot, entry.path ), metaData ) ||
                 !metaData.hasResourceSizeInBytes || metaData.resourceSizeInBytes != entry.size )
                continue;
            CInstallState::SFileRecord record;
            record.path = entry.path;
            record.size = entry.size;
            record.modifiedUtc = metaData.hasModifiedDateTime ? metaData.modifiedDateTime.ToUnixEpochBasedTicksInMillisecs() : 0;
            record.sha256 = entry.sha256;
            record.verifiedAtUtc = now;
            record.component = component.name;
            record.executable = entry.executable;
            record.attributes = entry.attributes;
            state.SetFile( record );
        }
    }
    state.RecordAcceptedSequence( job.manifest.product, job.manifest.channel, job.manifest.sequence );
    return state;
}

/*-------------------------------------------------------------------------*/

bool
CProductUpdater::CommitApplied( SJob& job, CApplyTransaction& transaction )
{GUCEF_TRACE;

    VFS::CVFS& vfs = Vfs();
    const CInstallState newState = BuildCommittedState( job );
    const UInt64 previousSequence = transaction.GetJournal().previousSequence;
    if ( !transaction.Commit( newState ) )
    {
        if ( transaction.HasCrashed() )
            return JobFail( job, "the commit stopped as if the process died (test)" );
        return JobFail( job, "the commit failed, Recover() decides: " + transaction.GetLastError() );
    }
    job.state = newState;

    // the release that is installed now, for verify and repair
    const CORE::CString targetManifest = PatchFile( job.root, TargetManifestFileName );
    const CORE::CString installedManifest = PatchFile( job.root, InstalledManifestFileName );
    if ( !vfs.FileExists( targetManifest ) || !vfs.MoveFileAtomically( targetManifest, installedManifest, true ) )
    {
        if ( !CVfsDocumentFile::StoreBytesAtomically( vfs, installedManifest, job.manifestBytes ) )
            GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "ProductUpdater: The manifest of the installed release cannot be kept in \"" << job.root << "\"" );
    }

    // a repair side by side retired the damaged copy of the release it repaired: it goes
    if ( CApplyJournal::MODE_SIDE_BY_SIDE == job.settings.applyMode && previousSequence == job.manifest.sequence )
    {
        const CORE::CString retired = CApplyTransaction::GetVersionDir( job.root, previousSequence );
        if ( vfs.DirExists( retired ) && !vfs.DeleteDir( retired, true ) )
            GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "ProductUpdater: The damaged copy \"" << retired << "\" cannot be removed" );
    }
    if ( !transaction.PruneBackups( job.root, job.settings.applyMode, job.settings.keepVersions ) )
        GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "ProductUpdater: The backups of \"" << job.root << "\" cannot all be pruned: " << transaction.GetLastError() );

    RaiseApplyEvent( ApplyCompletedEvent, job, (UInt32) transaction.GetJournal().operations.size(), CORE::CString::Empty );
    StepMaintainPacks( job );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CProductUpdater::RollbackApplied( SJob& job, CApplyTransaction& transaction, bool recordBad, const CORE::CString& why )
{GUCEF_TRACE;

    SJobResult& result = *job.result;
    CORE::CString reason;
    StopTarget( job, reason );
    if ( !transaction.Rollback() )
    {
        if ( transaction.HasCrashed() )
            return JobFail( job, "the rollback stopped as if the process died (test)" );
        return JobFail( job, "the rollback failed, Recover() goes on with it: " + transaction.GetLastError() );
    }
    Vfs().DeleteFile( PatchFile( job.root, TargetManifestFileName ), true );
    StartTarget( job, reason );

    if ( recordBad )
    {
        // the sequence is not tried again until a higher one is published
        CInstallStateStore store( job.root, job.settings.documentCodec );
        CInstallState state;
        CInstallStateStore::TLoadSource loadSource = CInstallStateStore::LOADED_NONE;
        if ( store.Load( state, loadSource ) )
        {
            if ( state.RecordBadSequence( job.manifest.product, job.manifest.channel, job.manifest.sequence ) && !store.Save( state ) )
                GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, "ProductUpdater: The bad sequence " << job.manifest.sequence << " cannot be recorded in \"" << job.root << "\"" );
            job.state = state;
        }
    }
    InvalidatePrepared();
    result.outcome = OUTCOME_ROLLED_BACK;
    RaiseApplyEvent( RolledBackEvent, job, (UInt32) transaction.GetJournal().operations.size(), why );
    GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "ProductUpdater: Sequence " << job.manifest.sequence << " of " << job.manifest.product << " was rolled back" <<
        ( recordBad ? " and recorded as bad" : "" ) << ": " << why );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CProductUpdater::LoadCurrentManifest( SJob& job )
{GUCEF_TRACE;

    SJobResult& result = *job.result;
    VFS::CVFS& vfs = Vfs();

    // the copy the commit kept, then a source that holds that very release
    CORE::CString::StringVector candidates;
    candidates.push_back( PatchFile( job.root, InstalledManifestFileName ) );
    for ( size_t s=0; s<job.settings.sources.size(); ++s )
        candidates.push_back( CReleaseRepository::JoinVfsPath( CReleaseRepository::NormaliseVfsPath( job.settings.sources[ s ] ), ReleaseDocumentDir ) + '/' + ManifestFileName );

    for ( size_t i=0; i<candidates.size(); ++i )
    {
        CORE::CDynamicBuffer bytes;
        CReleaseManifest manifest;
        if ( CVfsDocumentFile::LOAD_OK != CVfsDocumentFile::LoadBytes( vfs, candidates[ i ], bytes ) ||
             !CVfsDocumentFile::FromBytes( bytes, job.settings.documentCodec, manifest ) || !manifest.IsValid() )
            continue;
        const CORE::CString sha256 = CVfsDocumentFile::Sha256Hex( bytes );
        if ( manifest.product != job.state.product || manifest.channel != job.state.channel || manifest.sequence != job.state.sequence ||
             ( !job.state.manifestSha256.IsNULLOrEmpty() && sha256 != job.state.manifestSha256 ) )
            continue;
        job.manifest = manifest;
        job.manifestBytes = bytes;
        job.manifestSha256 = sha256;
        job.source = i == 0 ? CORE::CString::Empty : CReleaseRepository::NormaliseVfsPath( job.settings.sources[ i - 1 ] );
        job.hasManifest = true;
        result.product = manifest.product;
        result.channel = manifest.channel;
        result.targetSequence = manifest.sequence;
        result.targetVersion = manifest.version;
        result.manifest = manifest;
        result.hasManifest = true;
        return true;
    }
    return JobFail( job, "the manifest of the installed sequence " + CORE::ToString( job.state.sequence ) + " is neither kept in the install nor held by a source" );
}

/*-------------------------------------------------------------------------*/

bool
CProductUpdater::LoadTargetManifest( SJob& job, UInt64 sequence )
{GUCEF_TRACE;

    CORE::CDynamicBuffer bytes;
    CReleaseManifest manifest;
    if ( CVfsDocumentFile::LOAD_OK != CVfsDocumentFile::LoadBytes( Vfs(), PatchFile( job.root, TargetManifestFileName ), bytes ) ||
         !CVfsDocumentFile::FromBytes( bytes, job.settings.documentCodec, manifest ) || !manifest.IsValid() || manifest.sequence != sequence )
        return false;
    job.manifest = manifest;
    job.manifestBytes = bytes;
    job.manifestSha256 = CVfsDocumentFile::Sha256Hex( bytes );
    job.hasManifest = true;
    job.result->product = manifest.product;
    job.result->channel = manifest.channel;
    job.result->targetSequence = manifest.sequence;
    job.result->targetVersion = manifest.version;
    job.result->manifest = manifest;
    job.result->hasManifest = true;
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CProductUpdater::StepRecover( SJob& job, bool decide, bool keep )
{GUCEF_TRACE;

    SJobResult& result = *job.result;
    SetPhase( PHASE_RECOVER );
    VFS::CVFS& vfs = Vfs();
    const bool callerDecides = JOB_COMMIT == result.kind || JOB_ROLLBACK == result.kind;

    CApplyTransaction transaction;
    transaction.SetCodec( job.settings.documentCodec );
    CApplyTransaction::TRecoverResult recovered = transaction.Recover( job.root );
    result.recoverResult = recovered;
    const UInt64 targetSequence = transaction.HasJournal() ? transaction.GetJournal().targetSequence : 0;
    result.targetSequence = targetSequence;

    if ( callerDecides && CApplyTransaction::RECOVER_NEEDS_DECISION != recovered )
    {
        if ( CApplyTransaction::RECOVER_FAILED == recovered )
            return JobFail( job, "the journal of the install cannot be recovered: " + transaction.GetLastError() );
        return JobFail( job, "no apply awaits a decision in \"" + job.root + "\"" );
    }

    switch ( recovered )
    {
        case CApplyTransaction::RECOVER_NOTHING_TO_DO:
        {
            result.outcome = OUTCOME_NOTHING_TO_RECOVER;
            return true;
        }
        case CApplyTransaction::RECOVER_DISCARDED_STAGE:
        {
            vfs.DeleteFile( PatchFile( job.root, TargetManifestFileName ), true );
            result.outcome = OUTCOME_RECOVERED_DISCARDED_STAGE;
            return true;
        }
        case CApplyTransaction::RECOVER_ROLLED_BACK:
        {
            vfs.DeleteFile( PatchFile( job.root, TargetManifestFileName ), true );
            RaiseApplyEvent( RolledBackEvent, job, (UInt32) transaction.GetJournal().operations.size(), "an interrupted apply was rolled back" );
            result.outcome = OUTCOME_RECOVERED_ROLLED_BACK;
            return true;
        }
        case CApplyTransaction::RECOVER_FINISHED_COMMIT:
        {
            // the state was stored: the manifest of the release goes where the installed one is kept
            if ( !StepLoadState( job ) )
                return false;
            const CORE::CString targetManifest = PatchFile( job.root, TargetManifestFileName );
            if ( LoadTargetManifest( job, job.state.sequence ) )
                vfs.MoveFileAtomically( targetManifest, PatchFile( job.root, InstalledManifestFileName ), true );
            else
                vfs.DeleteFile( targetManifest, true );
            result.outcome = OUTCOME_RECOVERED_COMMITTED;
            return true;
        }
        case CApplyTransaction::RECOVER_NEEDS_DECISION:
        {
            break;
        }
        case CApplyTransaction::RECOVER_FAILED:
        default:
        {
            return JobFail( job, "the journal of the install cannot be recovered: " + transaction.GetLastError() );
        }
    }

    // the files of the release are in place, the health is not known
    if ( !LoadTargetManifest( job, targetSequence ) )
    {
        GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "ProductUpdater: The release " << targetSequence << " applied in \"" << job.root << "\" is not known any more: it is rolled back" );
        job.manifest.product = transaction.GetJournal().product;
        job.manifest.channel = transaction.GetJournal().channel;
        job.manifest.sequence = targetSequence;
        if ( !RollbackApplied( job, transaction, false, "the manifest of the applied release is not there" ) )
            return false;
        result.outcome = OUTCOME_RECOVERED_ROLLED_BACK;
        return true;
    }
    if ( !decide )
    {
        result.outcome = OUTCOME_AWAITING_DECISION;
        return true;
    }

    bool keepIt = keep;
    CORE::CString why = callerDecides ? CORE::CString( "the caller decided" ) : CORE::CString::Empty;
    if ( !callerDecides )
    {
        // the health gate decides, on a running target
        CORE::CString reason;
        if ( !StartTarget( job, reason ) )
        {
            keepIt = false;
            why = "the target does not start: " + reason;
        }
        else
        {
            SetPhase( PHASE_HEALTH );
            CORE::CString healthDetail;
            THealthDecision decision = RunHealthGate( job, healthDetail );
            if ( HEALTH_CANCELLED == decision )
                return false;   // the decision stays open: a later Recover() makes it
            keepIt = HEALTH_KEEP == decision;
            why = "the release is not healthy: " + healthDetail;
        }
    }

    if ( keepIt )
    {
        SetPhase( PHASE_COMMIT );
        if ( !CommitApplied( job, transaction ) )
            return false;
        result.outcome = callerDecides ? OUTCOME_COMMITTED : OUTCOME_RECOVERED_COMMITTED;
        return true;
    }
    if ( !RollbackApplied( job, transaction, true, why ) )
        return false;
    result.outcome = callerDecides ? OUTCOME_ROLLED_BACK : OUTCOME_RECOVERED_ROLLED_BACK;
    return true;
}

/*-------------------------------------------------------------------------*/

void
CProductUpdater::RaiseJobEvent( const CORE::CEvent& eventId, const SJobResult& result )
{GUCEF_TRACE;

    TJobData data;
    data.GetData().jobId = result.jobId;
    data.GetData().kind = result.kind;
    data.GetData().phase = result.phase;
    data.GetData().outcome = result.outcome;
    data.GetData().product = result.product;
    data.GetData().channel = result.channel;
    data.GetData().installedSequence = result.installedSequence;
    data.GetData().targetSequence = result.targetSequence;
    data.GetData().error = result.error;
    NotifyObserversFromThread( eventId, &data );
}

/*-------------------------------------------------------------------------*/

void
CProductUpdater::RaiseFileEvent( const CORE::CEvent& eventId          ,
                                 const CORE::CString& path            ,
                                 const CORE::CString& source          ,
                                 UInt64 bytesDone                     ,
                                 UInt64 bytesTotal                    ,
                                 const CORE::CString& expected        ,
                                 const CORE::CString& actual          ,
                                 const CORE::CString& detail          )
{GUCEF_TRACE;

    TFileData data;
    {
        MT::CScopeMutex lock( m_lock );
        data.GetData().jobId = m_jobId;
    }
    data.GetData().path = path;
    data.GetData().source = source;
    data.GetData().bytesDone = bytesDone;
    data.GetData().bytesTotal = bytesTotal;
    data.GetData().expectedSha256 = expected;
    data.GetData().actualSha256 = actual;
    data.GetData().detail = detail;
    NotifyObserversFromThread( eventId, &data );
}

/*-------------------------------------------------------------------------*/

void
CProductUpdater::RaiseApplyEvent( const CORE::CEvent& eventId, const SJob& job, UInt32 actionCount, const CORE::CString& detail )
{GUCEF_TRACE;

    TApplyData data;
    data.GetData().jobId = job.result->jobId;
    data.GetData().previousSequence = job.state.sequence;
    data.GetData().targetSequence = job.manifest.sequence;
    data.GetData().actionCount = actionCount;
    data.GetData().detail = detail;
    NotifyObserversFromThread( eventId, &data );
}

/*-------------------------------------------------------------------------*/

void
CProductUpdater::UpdateProgress( bool force )
{GUCEF_TRACE;

    SProgress progress;
    {
        MT::CScopeMutex lock( m_lock );
        if ( GUCEF_NULL != m_activeScanner )
        {
            const CInstallScanner::SProgress scan = m_activeScanner->GetProgress();
            m_progress.bytesDone = scan.bytesHashed;
            m_progress.bytesTotal = scan.bytesToHash;
            m_progress.filesDone = scan.filesDone;
            m_progress.filesTotal = scan.filesListed;
            m_progress.bytesPerSecond = scan.elapsedMs > 0 ? (Float64) scan.bytesHashed * 1000.0 / (Float64) scan.elapsedMs : 0.0;
        }
        else
        if ( GUCEF_NULL != m_activeTransfer )
        {
            const CTransferStage::SProgress transfer = m_activeTransfer->GetProgress();
            m_progress.bytesDone = transfer.bytesDone;
            m_progress.bytesTotal = transfer.bytesTotal;
            m_progress.filesDone = transfer.filesDone;
            m_progress.filesTotal = transfer.filesTotal;
            m_progress.bytesPerSecond = transfer.bytesPerSecond;
        }
        m_progress.etaMs = -1;
        if ( m_progress.bytesPerSecond > 0.0 && m_progress.bytesTotal >= m_progress.bytesDone )
            m_progress.etaMs = (Int64) ( (Float64) ( m_progress.bytesTotal - m_progress.bytesDone ) * 1000.0 / m_progress.bytesPerSecond );

        const UInt64 now = NowMs();
        const UInt32 interval = m_settings.progressIntervalMs;
        if ( !force && now - m_lastProgressEventMs < interval )
            return;
        m_lastProgressEventMs = now;
        progress = m_progress;
    }
    TProgressData data( progress );
    NotifyObserversFromThread( UpdateProgressEvent, &data );
    if ( PHASE_SCAN == progress.phase )
        NotifyObserversFromThread( ScanProgressEvent, &data );
}

/*-------------------------------------------------------------------------*/

void
CProductUpdater::OnStageFileEvent( const SFileEvent& fileEvent )
{GUCEF_TRACE;

    switch ( fileEvent.kind )
    {
        case FILE_TRANSFER_STARTED:
        {
            RaiseFileEvent( BlobStartedEvent, fileEvent.path, fileEvent.source, fileEvent.bytesDone, fileEvent.bytesTotal, fileEvent.digest, CORE::CString::Empty, fileEvent.detail );
            break;
        }
        case FILE_TRANSFER_PROGRESS:
        {
            RaiseFileEvent( BlobProgressEvent, fileEvent.path, fileEvent.source, fileEvent.bytesDone, fileEvent.bytesTotal, fileEvent.digest, CORE::CString::Empty, fileEvent.detail );
            break;
        }
        case FILE_TRANSFER_VERIFIED:
        case FILE_TRANSFER_ALREADY_STAGED:
        {
            RaiseFileEvent( BlobVerifiedEvent, fileEvent.path, fileEvent.source, fileEvent.bytesTotal, fileEvent.bytesTotal, fileEvent.digest, fileEvent.digest,
                            FILE_TRANSFER_ALREADY_STAGED == fileEvent.kind ? CORE::CString( "staged already" ) : fileEvent.detail );
            break;
        }
        case FILE_TRANSFER_FAILED:
        {
            RaiseFileEvent( BlobFailedEvent, fileEvent.path, fileEvent.source, fileEvent.bytesDone, fileEvent.bytesTotal, fileEvent.digest, CORE::CString::Empty, fileEvent.detail );
            break;
        }
        case SOURCE_DEMOTED:
        {
            RaiseFileEvent( SourceDemotedEvent, fileEvent.path, fileEvent.source, 0, 0, CORE::CString::Empty, CORE::CString::Empty, fileEvent.detail );
            break;
        }
        default:
        {
            // the scan findings are raised against the target once the scan is done
            break;
        }
    }
}

/*-------------------------------------------------------------------------*/

void
CProductUpdater::OnStageProgress( void )
{GUCEF_TRACE;

    if ( IsCancelled() )
        return;
    UpdateProgress( false );
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace PATCHER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
