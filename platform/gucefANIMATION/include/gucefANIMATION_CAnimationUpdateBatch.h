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

#ifndef GUCEF_ANIMATION_CANIMATIONUPDATEBATCH_H
#define GUCEF_ANIMATION_CANIMATIONUPDATEBATCH_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_MT_CTATOMIC_H
#include "gucefMT_CTAtomic.h"
#define GUCEF_MT_CTATOMIC_H
#endif /* GUCEF_MT_CTATOMIC_H ? */

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

#ifndef GUCEF_CORE_CFUTURERESULT_H
#include "gucefCORE_CFutureResult.h"
#define GUCEF_CORE_CFUTURERESULT_H
#endif /* GUCEF_CORE_CFUTURERESULT_H ? */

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

class CAnimationGraphInstance;
class CAnimationUpdateTaskConsumer;
class CPose;

/**
 *  Updates many graph instances at once: Update() and Evaluate() of every instance into a
 *  pose the batch keeps per instance, through a CIAnimationParallelExecutor, then the buffered events of every
 *  instance, in the order of the batch, on the owner thread.
 *
 *  - The batch has an owner thread: the thread of its first mutation (Add(), Update(), BeginUpdateAsync(), ...).
 *    Debug builds assert that later calls come from that thread. The instances are handed to the threads of the
 *    executor during the run and back to the owner thread for the events (CAnimationGraphInstance::ReleaseOwnerThread()).
 *  - Instances are independent: the poses and events do not depend on the executor, the chunk size or the number of
 *    workers. Chunks are runs of GetChunkSize() consecutive instances; below GetParallelMinimumInstances() instances
 *    the whole update runs on the calling thread.
 *  - Update( dt ) is the synchronous form: it returns after the poses are evaluated and the events dispatched.
 *  - BeginUpdateAsync( dt ) queues one task (CAnimationUpdateTaskConsumer) through the task manager and returns its
 *    future; FinishUpdate() on the owner thread waits for it and dispatches the events. Between the two the batch
 *    refuses every mutation (false, with an error logged) and the caller must not touch the instances.
 *  - Once warm (instances added, one update done) Update() allocates nothing with the serial executor or a started
 *    task pool executor. BeginUpdateAsync() allocates the task.
 *  The instances stay owned by the caller and must outlive their membership; observers must not destroy an instance
 *  during the dispatch of a batch (if one does, the batch drops it).
 */
class GUCEF_ANIMATION_PUBLIC_CPP CAnimationUpdateBatch
{
    public:

    /** The pool of the update task of BeginUpdateAsync(): "AnimationUpdate" */
    static const CORE::CString DefaultThreadPoolName;

    /** Instances per chunk by default */
    static const UInt32 DefaultChunkSize = 4;

    /** Below this number of instances an update runs on the calling thread */
    static const UInt32 DefaultParallelMinimumInstances = 8;

    /** @param executor not owned, must outlive the batch; NULL for the serial executor of the module */
    explicit CAnimationUpdateBatch( CIAnimationParallelExecutor* executor = GUCEF_NULL );

    /** Waits for an update in progress; its events are dropped */
    ~CAnimationUpdateBatch();

    /** NULL for the serial executor of the module; refused during an asynchronous update */
    bool SetExecutor( CIAnimationParallelExecutor* executor );

    CIAnimationParallelExecutor& GetExecutor( void ) const;

    /** At least 1; refused during an asynchronous update */
    bool SetChunkSize( UInt32 instancesPerChunk );

    UInt32 GetChunkSize( void ) const;

    bool SetParallelMinimumInstances( UInt32 instances );

    UInt32 GetParallelMinimumInstances( void ) const;

    /**
     *  Adds an instantiated instance with a pose of the bone count of its skeleton. Allocates.
     *  Refused for an instance that is not instantiated or already in the batch, and during an asynchronous update.
     */
    bool Add( CAnimationGraphInstance& instance );

    /** Refused for an instance that is not in the batch and during an asynchronous update */
    bool Remove( CAnimationGraphInstance& instance );

    /** Refused during an asynchronous update */
    bool Clear( void );

    UInt32 GetInstanceCount( void ) const GUCEF_ANIMATION_REALTIME_CONTEXT;

    /** NULL for an index out of range */
    CAnimationGraphInstance* GetInstance( UInt32 index ) const GUCEF_ANIMATION_REALTIME_CONTEXT;

    /** The index of the instance in the batch, -1 when it is not in it */
    Int32 FindInstance( const CAnimationGraphInstance& instance ) const GUCEF_ANIMATION_REALTIME_CONTEXT;

    /** The pose of the last update of an instance; NULL for an index out of range */
    const CPose* GetPose( UInt32 index ) const GUCEF_ANIMATION_REALTIME_CONTEXT;

    /** Whether the last update evaluated the pose of the instance */
    bool IsPoseValid( UInt32 index ) const GUCEF_ANIMATION_REALTIME_CONTEXT;

    /** The instances whose evaluation failed in the last update */
    UInt32 GetFailedEvaluationCount( void ) const GUCEF_ANIMATION_REALTIME_CONTEXT;

    /**
     *  Updates and evaluates every instance through the executor, then dispatches the events on the calling thread.
     *
     *  @return false during an asynchronous update, when an evaluation failed or a chunk threw
     */
    bool Update( Float32 dt );

    /**
     *  Queues the update and evaluation of every instance as one task on the pool and returns its future; the events
     *  stay buffered until FinishUpdate(). A future without future (TASKSTATUS_QUEUEING_FAILED) when an update is in
     *  progress already or the task could not be queued.
     *
     *  @param threadPoolName   DefaultThreadPoolName when empty; made with one thread when it does not exist
     */
    CORE::CFutureResult BeginUpdateAsync( Float32 dt, const CORE::CString& threadPoolName = CORE::CString::Empty );

    /** True between BeginUpdateAsync() and FinishUpdate() */
    bool IsUpdateInProgress( void ) const;

    /**
     *  On the owner thread: waits for the update of BeginUpdateAsync() and dispatches the events of every instance.
     *
     *  @return false without an update in progress, when the task did not run (cancelled), an evaluation failed or a
     *          chunk threw
     */
    bool FinishUpdate( void );

    private:

    friend class CAnimationUpdateTaskConsumer;

    /** The chunk body of the executor: Update() and Evaluate() of a run of instances */
    class CUpdateBody : public CIAnimationParallelExecutor::CBody
    {
        public:

        CUpdateBody( CAnimationUpdateBatch& batch );

        virtual void ExecuteChunk( UInt32 chunkIndex, UInt32 participantIndex ) GUCEF_VIRTUAL_OVERRIDE;

        Float32 dt;

        private:

        CAnimationUpdateBatch& m_batch;
    };

    struct SEntry
    {
        CAnimationGraphInstance* instance;
        CPose* pose;                        /**< owned */
        bool valid;

        SEntry( void ) : instance( GUCEF_NULL ), pose( GUCEF_NULL ), valid( false ) {}
    };

    typedef GUCEF::vector< SEntry > TEntryVector;

    /** Updates and evaluates every instance through the executor; any thread, no events */
    bool RunUpdate( Float32 dt );

    /** Hands the instances back to the calling thread and dispatches their events */
    bool DispatchEvents( void );

    /** False, with an error logged, during an asynchronous update; checks the owner thread in debug builds */
    bool CheckMutable( const char* action );

    void CheckOwner( void );

    CAnimationUpdateBatch( const CAnimationUpdateBatch& src );              /**< not implemented */
    CAnimationUpdateBatch& operator=( const CAnimationUpdateBatch& src );   /**< not implemented */

    private:

    CIAnimationParallelExecutor* m_executor;
    TEntryVector m_entries;
    CUpdateBody m_body;
    UInt32 m_chunkSize;
    UInt32 m_parallelMinimum;
    UInt32 m_failedEvaluations;
    MT::CTAtomic< UInt32 > m_inProgress;
    CORE::CFutureResult m_future;
    TThreadId m_owner;                      /**< debug builds: the thread that uses the batch */
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace ANIMATION */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_ANIMATION_CANIMATIONUPDATEBATCH_H ? */
