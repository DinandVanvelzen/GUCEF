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

#ifndef GUCEF_PHYSICS_CPHYSICSTASKPOOLEXECUTOR_H
#define GUCEF_PHYSICS_CPHYSICSTASKPOOLEXECUTOR_H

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

#ifndef GUCEF_PHYSICS_CIPHYSICSPARALLELEXECUTOR_H
#include "gucefPHYSICS_CIPhysicsParallelExecutor.h"
#define GUCEF_PHYSICS_CIPHYSICSPARALLELEXECUTOR_H
#endif /* GUCEF_PHYSICS_CIPHYSICSPARALLELEXECUTOR_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace PHYSICS {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

class CPhysicsWorkerTaskConsumer;

/**
 *  Parallel physics executor backed by dedicated worker tasks on the named CORE thread pool "PhysicsWorkers"
 *  (design §8.3). Uses atomic chunk claiming, calling-thread participation (participantIndex = 0 for the
 *  caller, workerIndex + 1 for each worker), and safe nested Run() support without deadlock.
 *
 *  Pass workerCount = 0 to Run() on the calling thread only (no worker tasks started).
 *  Passing DefaultWorkerCountSentinel (or calling SetDefaultWorkerCount()) selects logical CPUs minus one.
 */
class GUCEF_PHYSICS_PUBLIC_CPP CPhysicsTaskPoolExecutor : public CIPhysicsParallelExecutor
{
    public:

    static const CORE::CString ThreadPoolName;    /**< "PhysicsWorkers" */

    /** Explicit workerCount = 0 means serial; use SetDefaultWorkerCount() or GetDefaultWorkerCount() for CPUs - 1 */
    explicit CPhysicsTaskPoolExecutor( UInt32 workerCount = 0 );
    virtual ~CPhysicsTaskPoolExecutor() GUCEF_VIRTUAL_OVERRIDE;

    virtual TPhysicsResult Run( CBody& body, UInt32 chunkCount ) GUCEF_VIRTUAL_OVERRIDE;
    virtual UInt32 GetMaxParticipantCount( void ) const GUCEF_VIRTUAL_OVERRIDE;

    /**
     *  Sets the desired worker count (0 = calling thread only, no worker threads).
     *  Existing workers are stopped cleanly before the new count takes effect on the next Run().
     */
    void SetWorkerCount( UInt32 workerCount );

    /** Configures worker count to GetDefaultWorkerCount() (logical CPUs minus one, at least 0) */
    void SetDefaultWorkerCount( void );

    /** Configured worker count (excluding the calling thread) */
    UInt32 GetWorkerCount( void ) const;

    /** Number of worker tasks whose loops are currently active */
    UInt32 GetRunningWorkerCount( void ) const;

    /** Stops all active workers; a subsequent Run() starts them again if workerCount > 0 */
    void StopWorkers( void );

    /** Permanently stops all workers; later Run() calls execute on the calling thread only */
    void Shutdown( void );

    /** Logical CPUs minus one, clamped to at least 0 */
    static UInt32 GetDefaultWorkerCount( void );

    private:

    friend class CPhysicsWorkerTaskConsumer;

    class CParticipant
    {
        public:

        MT::CSemaphore m_done;
        CParticipant* m_nextFree;

        CParticipant( void );
        ~CParticipant();

        private:

        CParticipant( const CParticipant& src );
        CParticipant& operator=( const CParticipant& src );
    };

    class CJob
    {
        public:

        CBody* m_body;
        UInt32 m_chunkCount;
        MT::CTAtomic< UInt32 > m_nextChunk;
        MT::CTAtomic< UInt32 > m_failed;
        UInt32 m_helpers;               /**< guarded by m_jobLock */
        bool m_closed;                  /**< guarded by m_jobLock */
        CParticipant* m_owner;
        CJob* m_next;                   /**< guarded by m_jobLock */

        CJob( void );
    };

    typedef CORE::CTSharedPtr< CPhysicsWorkerTaskConsumer, MT::CMutex > TWorkerPtr;

    bool EnsureWorkers( void );
    void StopWorkerSet( GUCEF::vector< TWorkerPtr >& workers );
    CParticipant* AcquireParticipant( void );
    void ReleaseParticipant( CParticipant* participant );
    UInt32 ResolveCallingParticipantIndex( void ) const;
    static void RunChunks( CJob& job, UInt32 participantIndex );
    void WorkerLoop( CPhysicsWorkerTaskConsumer& worker );

    CPhysicsTaskPoolExecutor( const CPhysicsTaskPoolExecutor& src );
    CPhysicsTaskPoolExecutor& operator=( const CPhysicsTaskPoolExecutor& src );

    private:

    MT::CMutex m_jobLock;
    CJob* m_jobs;                                   /**< open jobs, guarded by m_jobLock */
    CParticipant* m_freeParticipants;               /**< guarded by m_jobLock */
    GUCEF::vector< CParticipant* > m_allParticipants;
    MT::CSemaphore m_wake;
    mutable MT::CMutex m_workerLock;
    GUCEF::vector< TWorkerPtr > m_workers;          /**< guarded by m_workerLock */
    MT::CTAtomic< UInt32 > m_workerCount;
    MT::CTAtomic< UInt32 > m_shutDown;
    MT::CTAtomic< UInt32 > m_runningWorkers;
    bool m_workerStartFailed;                       /**< guarded by m_workerLock */
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace PHYSICS */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_PHYSICS_CPHYSICSTASKPOOLEXECUTOR_H ? */
