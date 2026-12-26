/*
 *  gucefPHYSICS: GUCEF module providing rigid-body physics simulation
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

#ifndef GUCEF_CORE_DVOSWRAP_H
#include "DVOSWRAP.h"
#define GUCEF_CORE_DVOSWRAP_H
#endif /* GUCEF_CORE_DVOSWRAP_H ? */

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

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_PHYSICS_CPHYSICSWORKERTASKCONSUMER_H
#include "gucefPHYSICS_CPhysicsWorkerTaskConsumer.h"
#define GUCEF_PHYSICS_CPHYSICSWORKERTASKCONSUMER_H
#endif /* GUCEF_PHYSICS_CPHYSICSWORKERTASKCONSUMER_H ? */

#include "gucefPHYSICS_CPhysicsTaskPoolExecutor.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace PHYSICS {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

const CORE::CString CPhysicsTaskPoolExecutor::ThreadPoolName = "PhysicsWorkers";

/*-------------------------------------------------------------------------*/

CPhysicsTaskPoolExecutor::CParticipant::CParticipant( void )
    : m_done( 0 )
    , m_nextFree( GUCEF_NULL )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CPhysicsTaskPoolExecutor::CParticipant::~CParticipant()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CPhysicsTaskPoolExecutor::CJob::CJob( void )
    : m_body( GUCEF_NULL )
    , m_chunkCount( 0 )
    , m_nextChunk( 0 )
    , m_failed( 0 )
    , m_helpers( 0 )
    , m_closed( false )
    , m_owner( GUCEF_NULL )
    , m_next( GUCEF_NULL )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CPhysicsTaskPoolExecutor::CPhysicsTaskPoolExecutor( UInt32 workerCount )
    : m_jobLock()
    , m_jobs( GUCEF_NULL )
    , m_freeParticipants( GUCEF_NULL )
    , m_allParticipants()
    , m_wake( 0 )
    , m_workerLock()
    , m_workers()
    , m_workerCount( workerCount )
    , m_shutDown( 0 )
    , m_runningWorkers( 0 )
    , m_workerStartFailed( false )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CPhysicsTaskPoolExecutor::~CPhysicsTaskPoolExecutor()
{GUCEF_TRACE;

    Shutdown();
    for ( size_t i = 0; i < m_allParticipants.size(); ++i )
    {
        // GUCEF_ALLOC_JUSTIFIED: pooled non-copyable MT::CSemaphore participant slot owned by this executor
        GUCEF_DELETE m_allParticipants[ i ];
    }
    m_allParticipants.clear();
    m_freeParticipants = GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

UInt32
CPhysicsTaskPoolExecutor::GetDefaultWorkerCount( void )
{GUCEF_TRACE;

    const UInt32 cpus = CORE::GetLogicalCPUCount();
    return cpus > 1 ? cpus - 1 : 0;
}

/*-------------------------------------------------------------------------*/

void
CPhysicsTaskPoolExecutor::SetWorkerCount( UInt32 workerCount )
{GUCEF_TRACE;

    GUCEF::vector< TWorkerPtr > stopping;
    {
        MT::CScopeMutex lock( m_workerLock, GUCEF_MT_INFINITE_LOCK_TIMEOUT );
        m_workerCount.Store( workerCount, MT::MEMORDER_RELEASE );
        m_workerStartFailed = false;
        stopping.swap( m_workers );
    }
    StopWorkerSet( stopping );
}

/*-------------------------------------------------------------------------*/

void
CPhysicsTaskPoolExecutor::SetDefaultWorkerCount( void )
{GUCEF_TRACE;

    SetWorkerCount( GetDefaultWorkerCount() );
}

/*-------------------------------------------------------------------------*/

UInt32
CPhysicsTaskPoolExecutor::GetWorkerCount( void ) const
{
    return m_workerCount.Load( MT::MEMORDER_ACQUIRE );
}

/*-------------------------------------------------------------------------*/

UInt32
CPhysicsTaskPoolExecutor::GetMaxParticipantCount( void ) const
{
    return 1 + m_workerCount.Load( MT::MEMORDER_ACQUIRE );
}

/*-------------------------------------------------------------------------*/

UInt32
CPhysicsTaskPoolExecutor::GetRunningWorkerCount( void ) const
{
    return m_runningWorkers.Load( MT::MEMORDER_ACQUIRE );
}

/*-------------------------------------------------------------------------*/

bool
CPhysicsTaskPoolExecutor::EnsureWorkers( void )
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_workerLock, GUCEF_MT_INFINITE_LOCK_TIMEOUT );
    const UInt32 wanted = m_workerCount.Load( MT::MEMORDER_ACQUIRE );
    if ( 0 == wanted || m_workerStartFailed || 0 != m_shutDown.Load( MT::MEMORDER_ACQUIRE ) )
        return false;
    if ( m_workers.size() >= wanted )
        return true;

    CORE::ThreadPoolPtr pool = CORE::CCoreGlobal::Instance()->GetTaskManager().GetOrCreateThreadPool( ThreadPoolName );
    if ( pool.IsNULL() )
    {
        m_workerStartFailed = true;
        return false;
    }

    while ( m_workers.size() < wanted )
    {
        // GUCEF_ALLOC_JUSTIFIED: polymorphic CTaskConsumer owned by CTSharedPtr and registered with CORE::CThreadPool
        TWorkerPtr worker( GUCEF_NEW CPhysicsWorkerTaskConsumer( this, static_cast< UInt32 >( m_workers.size() ) ) );
        worker->SetLoopRunning( true );
        CORE::CFutureResult started = pool->StartTaskWithConsumer( worker );
        if ( started.HasNoFuture() )
        {
            worker->SetLoopRunning( false );
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "PhysicsTaskPoolExecutor: Failed to start worker " << m_workers.size() << " on pool " << ThreadPoolName <<
                ", continuing with " << m_workers.size() << " worker(s)" );
            m_workerStartFailed = true;
            break;
        }
        m_workers.push_back( worker );
    }
    return !m_workers.empty();
}

/*-------------------------------------------------------------------------*/

void
CPhysicsTaskPoolExecutor::StopWorkers( void )
{GUCEF_TRACE;

    GUCEF::vector< TWorkerPtr > stopping;
    {
        MT::CScopeMutex lock( m_workerLock, GUCEF_MT_INFINITE_LOCK_TIMEOUT );
        stopping.swap( m_workers );
    }
    StopWorkerSet( stopping );
}

/*-------------------------------------------------------------------------*/

void
CPhysicsTaskPoolExecutor::StopWorkerSet( GUCEF::vector< TWorkerPtr >& workers )
{GUCEF_TRACE;

    if ( workers.empty() )
        return;

    for ( size_t i = 0; i < workers.size(); ++i )
        workers[ i ]->RequestStop();
    for ( size_t i = 0; i < workers.size(); ++i )
        m_wake.Post();

    const TThreadId self = MT::GetCurrentThreadID();
    for ( size_t i = 0; i < workers.size(); ++i )
    {
        if ( workers[ i ]->IsRunningOn( self ) )
            continue;
        UInt32 waitedInMs = 0;
        while ( workers[ i ]->IsLoopRunning() )
        {
            MT::PrecisionDelay( 1 );
            if ( ++waitedInMs == 10000 )
            {
                GUCEF_ERROR_LOG( CORE::LOGLEVEL_CRITICAL, "PhysicsTaskPoolExecutor: Worker " << workers[ i ]->GetWorkerIndex() << " did not stop after 10 s, still waiting" );
            }
        }
    }
    workers.clear();
}

/*-------------------------------------------------------------------------*/

void
CPhysicsTaskPoolExecutor::Shutdown( void )
{GUCEF_TRACE;

    m_shutDown.Store( 1, MT::MEMORDER_RELEASE );
    StopWorkers();
}

/*-------------------------------------------------------------------------*/

CPhysicsTaskPoolExecutor::CParticipant*
CPhysicsTaskPoolExecutor::AcquireParticipant( void )
{GUCEF_TRACE;

    {
        MT::CScopeMutex lock( m_jobLock, GUCEF_MT_INFINITE_LOCK_TIMEOUT );
        if ( GUCEF_NULL != m_freeParticipants )
        {
            CParticipant* participant = m_freeParticipants;
            m_freeParticipants = participant->m_nextFree;
            participant->m_nextFree = GUCEF_NULL;
            return participant;
        }
    }

    // GUCEF_ALLOC_JUSTIFIED: pooled non-copyable MT::CSemaphore participant slot reused across Run calls
    CParticipant* participant = GUCEF_NEW CParticipant();
    MT::CScopeMutex lock( m_jobLock, GUCEF_MT_INFINITE_LOCK_TIMEOUT );
    m_allParticipants.push_back( participant );
    return participant;
}

/*-------------------------------------------------------------------------*/

void
CPhysicsTaskPoolExecutor::ReleaseParticipant( CParticipant* participant )
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_jobLock, GUCEF_MT_INFINITE_LOCK_TIMEOUT );
    participant->m_nextFree = m_freeParticipants;
    m_freeParticipants = participant;
}

/*-------------------------------------------------------------------------*/

UInt32
CPhysicsTaskPoolExecutor::ResolveCallingParticipantIndex( void ) const
{
    const TThreadId self = MT::GetCurrentThreadID();
    MT::CScopeMutex lock( m_workerLock, GUCEF_MT_INFINITE_LOCK_TIMEOUT );
    for ( size_t i = 0; i < m_workers.size(); ++i )
    {
        if ( m_workers[ i ]->IsRunningOn( self ) )
            return m_workers[ i ]->GetWorkerIndex() + 1;
    }
    return 0;
}

/*-------------------------------------------------------------------------*/

void
CPhysicsTaskPoolExecutor::RunChunks( CJob& job, UInt32 participantIndex )
{GUCEF_TRACE;

    for ( ;; )
    {
        const UInt32 chunk = job.m_nextChunk.FetchAdd( 1, MT::MEMORDER_ACQ_REL );
        if ( chunk >= job.m_chunkCount )
            return;
        try
        {
            job.m_body->ExecuteChunk( chunk, participantIndex );
        }
        catch ( ... )
        {
            job.m_failed.Store( 1, MT::MEMORDER_RELEASE );
        }
    }
}

/*-------------------------------------------------------------------------*/

TPhysicsResult
CPhysicsTaskPoolExecutor::Run( CBody& body, UInt32 chunkCount )
{GUCEF_TRACE;

    if ( 0 == chunkCount )
        return PHYSICSRESULT_SUCCESS;

    const UInt32 callerParticipant = ResolveCallingParticipantIndex();

    if ( 1 == chunkCount || !EnsureWorkers() )
    {
        for ( UInt32 i = 0; i < chunkCount; ++i )
        {
            try
            {
                body.ExecuteChunk( i, callerParticipant );
            }
            catch ( ... )
            {
                return PHYSICSRESULT_BACKEND_ERROR;
            }
        }
        return PHYSICSRESULT_SUCCESS;
    }

    CParticipant* participant = AcquireParticipant();

    CJob job;
    job.m_body = &body;
    job.m_chunkCount = chunkCount;
    job.m_owner = participant;

    {
        MT::CScopeMutex lock( m_jobLock, GUCEF_MT_INFINITE_LOCK_TIMEOUT );
        job.m_next = m_jobs;
        m_jobs = &job;
    }

    const UInt32 workers = GetWorkerCount();
    const UInt32 wakeCount = ( chunkCount - 1 < workers ) ? ( chunkCount - 1 ) : workers;
    for ( UInt32 i = 0; i < wakeCount; ++i )
        m_wake.Post();

    RunChunks( job, callerParticipant );

    bool mustWait = false;
    {
        MT::CScopeMutex lock( m_jobLock, GUCEF_MT_INFINITE_LOCK_TIMEOUT );
        CJob** link = &m_jobs;
        while ( GUCEF_NULL != *link && *link != &job )
            link = &( ( *link )->m_next );
        if ( GUCEF_NULL != *link )
            *link = job.m_next;
        job.m_closed = true;
        mustWait = job.m_helpers > 0;
    }

    if ( mustWait )
        participant->m_done.Wait();

    ReleaseParticipant( participant );
    return 0 != job.m_failed.Load( MT::MEMORDER_ACQUIRE ) ? PHYSICSRESULT_BACKEND_ERROR : PHYSICSRESULT_SUCCESS;
}

/*-------------------------------------------------------------------------*/

void
CPhysicsTaskPoolExecutor::WorkerLoop( CPhysicsWorkerTaskConsumer& worker )
{GUCEF_TRACE;

    const UInt32 participantIndex = worker.GetWorkerIndex() + 1;
    m_runningWorkers.FetchAdd( 1, MT::MEMORDER_ACQ_REL );

    while ( !worker.IsStopRequested() && !worker.IsDeactivationRequested() )
    {
        CJob* job = GUCEF_NULL;
        {
            MT::CScopeMutex lock( m_jobLock, GUCEF_MT_INFINITE_LOCK_TIMEOUT );
            CJob* candidate = m_jobs;
            while ( GUCEF_NULL != candidate )
            {
                if ( candidate->m_nextChunk.Load( MT::MEMORDER_ACQUIRE ) < candidate->m_chunkCount )
                {
                    job = candidate;
                    ++job->m_helpers;
                    break;
                }
                candidate = candidate->m_next;
            }
        }

        if ( GUCEF_NULL == job )
        {
            m_wake.WaitOrTimeout( 250 );
            continue;
        }

        RunChunks( *job, participantIndex );

        MT::CScopeMutex lock( m_jobLock, GUCEF_MT_INFINITE_LOCK_TIMEOUT );
        --job->m_helpers;
        if ( job->m_closed && 0 == job->m_helpers )
            job->m_owner->m_done.Post();
    }

    m_runningWorkers.FetchSub( 1, MT::MEMORDER_ACQ_REL );
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace PHYSICS */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
