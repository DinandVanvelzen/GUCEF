/*
 *  gucefANIMATION: GUCEF module providing skeletal animation: skeletons, poses, clips and retargeting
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

#ifndef GUCEF_ANIMATION_CANIMATIONTASKPOOLEXECUTOR_H
#define GUCEF_ANIMATION_CANIMATIONTASKPOOLEXECUTOR_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_MT_CMUTEX_H
#include "gucefMT_CMutex.h"
#define GUCEF_MT_CMUTEX_H
#endif /* GUCEF_MT_CMUTEX_H ? */

#ifndef GUCEF_MT_CSEMAPHORE_H
#include "gucefMT_CSemaphore.h"
#define GUCEF_MT_CSEMAPHORE_H
#endif /* GUCEF_MT_CSEMAPHORE_H ? */

#ifndef GUCEF_MT_CTATOMIC_H
#include "gucefMT_CTAtomic.h"
#define GUCEF_MT_CTATOMIC_H
#endif /* GUCEF_MT_CTATOMIC_H ? */

#ifndef GUCEF_CORE_CTSHAREDPTR_H
#include "CTSharedPtr.h"
#define GUCEF_CORE_CTSHAREDPTR_H
#endif /* GUCEF_CORE_CTSHAREDPTR_H ? */

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

#ifndef GUCEF_ANIMATION_CIANIMATIONPARALLELEXECUTOR_H
#include "gucefANIMATION_CIAnimationParallelExecutor.h"
#define GUCEF_ANIMATION_CIANIMATIONPARALLELEXECUTOR_H
#endif /* GUCEF_ANIMATION_CIANIMATIONPARALLELEXECUTOR_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ANIMATION {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

class CAnimationWorkerTaskConsumer;

/**
 *  The multi-core executor of the module: dedicated worker tasks
 *  (CAnimationWorkerTaskConsumer) on a thread pool of the task manager, "AnimationWorkers" by default, started on the
 *  first run. Every thread is a task of the task manager; the executor creates none of its own.
 *
 *  Run() is fork-join with calling-thread participation, as COMPUTE::CCpuParallelFor:
 *   - chunks are claimed with an atomic counter: per chunk there is no allocation, no task manager call and no lock;
 *   - the bookkeeping of a run comes from a pool that grows to the number of concurrent callers and is then reused,
 *     so steady use allocates nothing;
 *   - a thread that runs a dispatch takes part in it, so progress never depends on a free worker, also when a chunk
 *     starts a run of its own;
 *   - a single chunk, an executor without workers (one logical CPU) and a shut down executor run every chunk on the
 *     calling thread.
 *  Participant 0 is the calling thread, worker i is participant i + 1. Thread-safe; several threads may run at once.
 *  Change the worker count only while no run is in progress.
 */
class GUCEF_ANIMATION_PUBLIC_CPP CAnimationTaskPoolExecutor : public CIAnimationParallelExecutor
{
    public:

    static const CORE::CString DefaultThreadPoolName;  /**< "AnimationWorkers" */

    /**
     *  @param workerCount      0 for the logical CPUs minus one
     *  @param threadPoolName   the pool of the worker tasks, DefaultThreadPoolName when empty; made when it does not exist
     */
    explicit CAnimationTaskPoolExecutor( UInt32 workerCount = 0, const CORE::CString& threadPoolName = CORE::CString::Empty );

    /** Stops the workers and waits for their loops to end */
    virtual ~CAnimationTaskPoolExecutor() GUCEF_VIRTUAL_OVERRIDE;

    virtual bool Run( CBody& body, UInt32 chunkCount ) GUCEF_VIRTUAL_OVERRIDE;

    /** The workers plus the calling thread */
    virtual UInt32 GetMaxParticipantCount( void ) const GUCEF_VIRTUAL_OVERRIDE;

    /** 0 for the logical CPUs minus one. Running workers are stopped; the new number starts on the next run */
    void SetWorkerCount( UInt32 workerCount );

    /** The number of workers runs use (resolved) */
    UInt32 GetWorkerCount( void ) const;

    /** The workers whose loops run right now */
    UInt32 GetRunningWorkerCount( void ) const;

    const CORE::CString& GetThreadPoolName( void ) const;

    /** Starts the workers ahead of the first run; false when no worker could be started */
    bool StartWorkers( void );

    /** Stops the workers; a later run starts them again. Called on a worker it does not wait for that worker */
    void StopWorkers( void );

    /** Stops the workers for good: later runs execute on their calling thread only (the module unloads) */
    void Shutdown( void );

    /** The logical CPUs minus one, at least 0 */
    static UInt32 GetDefaultWorkerCount( void );

    private:

    friend class CAnimationWorkerTaskConsumer;

    /** The bookkeeping of one caller of Run(): reused between runs */
    struct SParticipant
    {
        MT::CSemaphore done;
        SParticipant* nextFree;

        SParticipant( void );
    };

    struct SJob
    {
        CBody* body;
        UInt32 chunkCount;
        MT::CTAtomic< UInt32 > nextChunk;
        MT::CTAtomic< UInt32 > failed;
        UInt32 helpers;                 /**< guarded by m_jobLock */
        bool closed;                    /**< guarded by m_jobLock */
        SParticipant* owner;
        SJob* next;                     /**< guarded by m_jobLock */

        SJob( void );
    };

    typedef CORE::CTSharedPtr< CAnimationWorkerTaskConsumer, MT::CMutex > TWorkerPtr;
    typedef GUCEF::vector< TWorkerPtr > TWorkerVector;

    bool EnsureWorkers( void );
    void StopWorkerSet( TWorkerVector& workers );
    SParticipant* AcquireParticipant( void );
    void ReleaseParticipant( SParticipant* participant );
    static void RunChunks( SJob& job, UInt32 participantIndex );
    void WorkerLoop( CAnimationWorkerTaskConsumer& worker );

    CAnimationTaskPoolExecutor( const CAnimationTaskPoolExecutor& src );            /**< not implemented */
    CAnimationTaskPoolExecutor& operator=( const CAnimationTaskPoolExecutor& src ); /**< not implemented */

    private:

    CORE::CString m_threadPoolName;
    MT::CMutex m_jobLock;
    SJob* m_jobs;                               /**< open jobs, guarded by m_jobLock */
    SParticipant* m_freeParticipants;           /**< guarded by m_jobLock */
    GUCEF::vector< SParticipant* > m_allParticipants;
    MT::CSemaphore m_wake;
    MT::CMutex m_workerLock;
    TWorkerVector m_workers;                    /**< guarded by m_workerLock */
    MT::CTAtomic< UInt32 > m_workerCount;
    MT::CTAtomic< UInt32 > m_shutDown;
    MT::CTAtomic< UInt32 > m_runningWorkers;
    bool m_workerStartFailed;                   /**< guarded by m_workerLock */
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace ANIMATION */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_ANIMATION_CANIMATIONTASKPOOLEXECUTOR_H ? */
