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

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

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

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_ANIMATION_CANIMATIONGLOBAL_H
#include "gucefANIMATION_CAnimationGlobal.h"
#define GUCEF_ANIMATION_CANIMATIONGLOBAL_H
#endif /* GUCEF_ANIMATION_CANIMATIONGLOBAL_H ? */

#ifndef GUCEF_ANIMATION_CANIMATIONGRAPHINSTANCE_H
#include "gucefANIMATION_CAnimationGraphInstance.h"
#define GUCEF_ANIMATION_CANIMATIONGRAPHINSTANCE_H
#endif /* GUCEF_ANIMATION_CANIMATIONGRAPHINSTANCE_H ? */

#ifndef GUCEF_ANIMATION_CANIMATIONSERIALEXECUTOR_H
#include "gucefANIMATION_CAnimationSerialExecutor.h"
#define GUCEF_ANIMATION_CANIMATIONSERIALEXECUTOR_H
#endif /* GUCEF_ANIMATION_CANIMATIONSERIALEXECUTOR_H ? */

#ifndef GUCEF_ANIMATION_CANIMATIONUPDATETASKCONSUMER_H
#include "gucefANIMATION_CAnimationUpdateTaskConsumer.h"
#define GUCEF_ANIMATION_CANIMATIONUPDATETASKCONSUMER_H
#endif /* GUCEF_ANIMATION_CANIMATIONUPDATETASKCONSUMER_H ? */

#ifndef GUCEF_ANIMATION_CANIMATIONUPDATETASKDATA_H
#include "gucefANIMATION_CAnimationUpdateTaskData.h"
#define GUCEF_ANIMATION_CANIMATIONUPDATETASKDATA_H
#endif /* GUCEF_ANIMATION_CANIMATIONUPDATETASKDATA_H ? */

#ifndef GUCEF_ANIMATION_CPOSE_H
#include "gucefANIMATION_CPose.h"
#define GUCEF_ANIMATION_CPOSE_H
#endif /* GUCEF_ANIMATION_CPOSE_H ? */

#include "gucefANIMATION_CAnimationUpdateBatch.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ANIMATION {

/*-------------------------------------------------------------------------//
//                                                                         //
//      GLOBAL VARS                                                        //
//                                                                         //
//-------------------------------------------------------------------------*/

const CORE::CString CAnimationUpdateBatch::DefaultThreadPoolName = "AnimationUpdate";

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CAnimationUpdateBatch::CUpdateBody::CUpdateBody( CAnimationUpdateBatch& batch )
    : CIAnimationParallelExecutor::CBody()
    , dt( 0.0f )
    , m_batch( batch )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

void
CAnimationUpdateBatch::CUpdateBody::ExecuteChunk( UInt32 chunkIndex, UInt32 /*participantIndex*/ )
{
    // the path of every instance of every update: no tracing, no allocation, no lock
    const UInt32 count = static_cast< UInt32 >( m_batch.m_entries.size() );
    const UInt32 begin = chunkIndex * m_batch.m_chunkSize;
    UInt32 end = begin + m_batch.m_chunkSize;
    if ( end > count )
        end = count;
    for ( UInt32 i=begin; i<end; ++i )
    {
        SEntry& entry = m_batch.m_entries[ i ];
        // this thread uses the instance until the run is joined
        entry.instance->ReleaseOwnerThread();
        entry.instance->Update( dt );
        entry.valid = entry.instance->Evaluate( *entry.pose );
    }
}

/*-------------------------------------------------------------------------*/

CAnimationUpdateBatch::CAnimationUpdateBatch( CIAnimationParallelExecutor* executor )
    : m_executor( executor )
    , m_entries()
    , m_body( *this )
    , m_chunkSize( DefaultChunkSize )
    , m_parallelMinimum( DefaultParallelMinimumInstances )
    , m_failedEvaluations( 0 )
    , m_inProgress( 0 )
    , m_future( CORE::TASKSTATUS_QUEUEING_FAILED )
    , m_owner( 0 )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CAnimationUpdateBatch::~CAnimationUpdateBatch()
{GUCEF_TRACE;

    if ( 0 != m_inProgress.Load( MT::MEMORDER_ACQUIRE ) )
    {
        // the task refers to this batch: it must be done before the batch goes
        try
        {
            m_future.Await();
        }
        catch ( ... )
        {
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_CRITICAL, "AnimationUpdateBatch: The update task did not end before the batch was destroyed" );
        }
    }
    for ( size_t i=0; i<m_entries.size(); ++i )
        GUCEF_DELETE m_entries[ i ].pose;
    m_entries.clear();
}

/*-------------------------------------------------------------------------*/

void
CAnimationUpdateBatch::CheckOwner( void )
{
    #ifdef GUCEF_ANIMATION_DEBUG_MODE
    const TThreadId current = MT::GetCurrentThreadID();
    if ( 0 == m_owner )
        m_owner = current;
    GUCEF_ANIMATION_ASSERT( m_owner == current );
    #endif
}

/*-------------------------------------------------------------------------*/

bool
CAnimationUpdateBatch::CheckMutable( const char* action )
{GUCEF_TRACE;

    CheckOwner();
    if ( 0 != m_inProgress.Load( MT::MEMORDER_ACQUIRE ) )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "AnimationUpdateBatch: " << action << " refused: an asynchronous update is in progress, call FinishUpdate() first" );
        return false;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CAnimationUpdateBatch::SetExecutor( CIAnimationParallelExecutor* executor )
{GUCEF_TRACE;

    if ( !CheckMutable( "SetExecutor" ) )
        return false;
    m_executor = executor;
    return true;
}

/*-------------------------------------------------------------------------*/

CIAnimationParallelExecutor&
CAnimationUpdateBatch::GetExecutor( void ) const
{GUCEF_TRACE;

    if ( GUCEF_NULL != m_executor )
        return *m_executor;
    return CAnimationGlobal::Instance()->GetSerialExecutor();
}

/*-------------------------------------------------------------------------*/

bool
CAnimationUpdateBatch::SetChunkSize( UInt32 instancesPerChunk )
{GUCEF_TRACE;

    if ( 0 == instancesPerChunk || !CheckMutable( "SetChunkSize" ) )
        return false;
    m_chunkSize = instancesPerChunk;
    return true;
}

/*-------------------------------------------------------------------------*/

UInt32
CAnimationUpdateBatch::GetChunkSize( void ) const
{GUCEF_TRACE;

    return m_chunkSize;
}

/*-------------------------------------------------------------------------*/

bool
CAnimationUpdateBatch::SetParallelMinimumInstances( UInt32 instances )
{GUCEF_TRACE;

    if ( !CheckMutable( "SetParallelMinimumInstances" ) )
        return false;
    m_parallelMinimum = instances;
    return true;
}

/*-------------------------------------------------------------------------*/

UInt32
CAnimationUpdateBatch::GetParallelMinimumInstances( void ) const
{GUCEF_TRACE;

    return m_parallelMinimum;
}

/*-------------------------------------------------------------------------*/

bool
CAnimationUpdateBatch::Add( CAnimationGraphInstance& instance )
{GUCEF_TRACE;

    if ( !CheckMutable( "Add" ) )
        return false;
    if ( !instance.IsInstantiated() || instance.GetSkeleton().IsNULL() )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "AnimationUpdateBatch: Refused an instance that is not instantiated" );
        return false;
    }
    if ( FindInstance( instance ) >= 0 )
        return false;

    SEntry entry;
    entry.instance = &instance;
    entry.pose = GUCEF_NEW CPose( instance.GetSkeleton()->GetBoneCount() );
    try
    {
        m_entries.push_back( entry );
    }
    catch ( ... )
    {
        GUCEF_DELETE entry.pose;
        throw;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CAnimationUpdateBatch::Remove( CAnimationGraphInstance& instance )
{GUCEF_TRACE;

    if ( !CheckMutable( "Remove" ) )
        return false;
    const Int32 index = FindInstance( instance );
    if ( index < 0 )
        return false;
    GUCEF_DELETE m_entries[ index ].pose;
    m_entries.erase( m_entries.begin() + index );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CAnimationUpdateBatch::Clear( void )
{GUCEF_TRACE;

    if ( !CheckMutable( "Clear" ) )
        return false;
    for ( size_t i=0; i<m_entries.size(); ++i )
        GUCEF_DELETE m_entries[ i ].pose;
    m_entries.clear();
    m_failedEvaluations = 0;
    return true;
}

/*-------------------------------------------------------------------------*/

UInt32
CAnimationUpdateBatch::GetInstanceCount( void ) const GUCEF_ANIMATION_REALTIME_CONTEXT
{
    return static_cast< UInt32 >( m_entries.size() );
}

/*-------------------------------------------------------------------------*/

CAnimationGraphInstance*
CAnimationUpdateBatch::GetInstance( UInt32 index ) const GUCEF_ANIMATION_REALTIME_CONTEXT
{
    return index < m_entries.size() ? m_entries[ index ].instance : GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

Int32
CAnimationUpdateBatch::FindInstance( const CAnimationGraphInstance& instance ) const GUCEF_ANIMATION_REALTIME_CONTEXT
{
    for ( size_t i=0; i<m_entries.size(); ++i )
    {
        if ( m_entries[ i ].instance == &instance )
            return static_cast< Int32 >( i );
    }
    return -1;
}

/*-------------------------------------------------------------------------*/

const CPose*
CAnimationUpdateBatch::GetPose( UInt32 index ) const GUCEF_ANIMATION_REALTIME_CONTEXT
{
    return index < m_entries.size() ? m_entries[ index ].pose : GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

bool
CAnimationUpdateBatch::IsPoseValid( UInt32 index ) const GUCEF_ANIMATION_REALTIME_CONTEXT
{
    return index < m_entries.size() && m_entries[ index ].valid;
}

/*-------------------------------------------------------------------------*/

UInt32
CAnimationUpdateBatch::GetFailedEvaluationCount( void ) const GUCEF_ANIMATION_REALTIME_CONTEXT
{
    return m_failedEvaluations;
}

/*-------------------------------------------------------------------------*/

bool
CAnimationUpdateBatch::RunUpdate( Float32 dt )
{
    // no tracing: this runs every frame, possibly on a thread of a pool
    const UInt32 count = static_cast< UInt32 >( m_entries.size() );
    const UInt32 chunkCount = ( count + m_chunkSize - 1 ) / m_chunkSize;
    m_body.dt = dt;

    bool success = true;
    if ( count < m_parallelMinimum || chunkCount < 2 )
    {
        for ( UInt32 chunk=0; chunk<chunkCount; ++chunk )
        {
            try
            {
                m_body.ExecuteChunk( chunk, 0 );
            }
            catch ( ... )
            {
                success = false;
            }
        }
    }
    else
    {
        success = GetExecutor().Run( m_body, chunkCount );
    }

    UInt32 failed = 0;
    for ( UInt32 i=0; i<count; ++i )
    {
        if ( !m_entries[ i ].valid )
            ++failed;
    }
    m_failedEvaluations = failed;
    return success && 0 == failed;
}

/*-------------------------------------------------------------------------*/

bool
CAnimationUpdateBatch::DispatchEvents( void )
{
    size_t i = 0;
    while ( i < m_entries.size() )
    {
        CAnimationGraphInstance* instance = m_entries[ i ].instance;
        instance->ReleaseOwnerThread();
        if ( !instance->DispatchEvents() )
        {
            // an observer destroyed the instance
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "AnimationUpdateBatch: An instance was destroyed while its events were dispatched, it leaves the batch" );
            GUCEF_DELETE m_entries[ i ].pose;
            m_entries.erase( m_entries.begin() + i );
            continue;
        }
        ++i;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CAnimationUpdateBatch::Update( Float32 dt )
{
    CheckOwner();
    if ( 0 != m_inProgress.Load( MT::MEMORDER_ACQUIRE ) )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "AnimationUpdateBatch: Update refused: an asynchronous update is in progress, call FinishUpdate() first" );
        return false;
    }
    const bool success = RunUpdate( dt );
    DispatchEvents();
    return success;
}

/*-------------------------------------------------------------------------*/

CORE::CFutureResult
CAnimationUpdateBatch::BeginUpdateAsync( Float32 dt, const CORE::CString& threadPoolName )
{GUCEF_TRACE;

    if ( !CheckMutable( "BeginUpdateAsync" ) )
        return CORE::CFutureResult( CORE::TASKSTATUS_QUEUEING_FAILED );

    const CORE::CString poolName = threadPoolName.IsNULLOrEmpty() ? DefaultThreadPoolName : threadPoolName;
    try
    {
        // the module global registers the factory of the task consumer
        CAnimationGlobal::Instance();
        CORE::ThreadPoolPtr pool = CORE::CCoreGlobal::Instance()->GetTaskManager().GetOrCreateThreadPool( poolName );
        if ( !pool.IsNULL() )
        {
            if ( 0 == pool->GetDesiredMinNrOfWorkerThreads() )
                pool->SetDesiredMinNrOfWorkerThreads( 1 );
            CAnimationUpdateTaskData taskData( this, dt );
            // set before queueing: the task may run before QueueTask() returns
            m_inProgress.Store( 1, MT::MEMORDER_RELEASE );
            CORE::CFutureResult future = pool->QueueTask( CAnimationUpdateTaskConsumer::TaskType, &taskData );
            if ( future.HasNoFuture() && !future.IsReady() )
            {
                m_inProgress.Store( 0, MT::MEMORDER_RELEASE );
                GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "AnimationUpdateBatch: Failed to queue the update on pool \"" << poolName << "\"" );
                return future;
            }
            m_future = future;
            return future;
        }
    }
    catch ( const std::exception& e )
    {
        m_inProgress.Store( 0, MT::MEMORDER_RELEASE );
        GUCEF_EXCEPTION_LOG( CORE::LOGLEVEL_NORMAL, "AnimationUpdateBatch: Failed to queue the update on pool \"" << poolName << "\": " << e.what() );
    }
    return CORE::CFutureResult( CORE::TASKSTATUS_QUEUEING_FAILED );
}

/*-------------------------------------------------------------------------*/

bool
CAnimationUpdateBatch::IsUpdateInProgress( void ) const
{GUCEF_TRACE;

    return 0 != m_inProgress.Load( MT::MEMORDER_ACQUIRE );
}

/*-------------------------------------------------------------------------*/

bool
CAnimationUpdateBatch::FinishUpdate( void )
{GUCEF_TRACE;

    CheckOwner();
    if ( 0 == m_inProgress.Load( MT::MEMORDER_ACQUIRE ) )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "AnimationUpdateBatch: FinishUpdate without an update in progress" );
        return false;
    }

    bool ran = false;
    bool success = false;
    try
    {
        CORE::CTaskPtr task = m_future.GetResult();
        if ( !task.IsNULL() && task->GetTaskType() == CAnimationUpdateTaskConsumer::TaskType )
        {
            const CAnimationUpdateTaskData* data = static_cast< const CAnimationUpdateTaskData* >( task->GetTaskData() );
            if ( GUCEF_NULL != data )
            {
                ran = data->ran;
                success = data->success;
            }
        }
    }
    catch ( const std::exception& e )
    {
        // still in progress: the task refers to the batch
        GUCEF_EXCEPTION_LOG( CORE::LOGLEVEL_NORMAL, "AnimationUpdateBatch: Waiting for the update failed: " << e.what() );
        return false;
    }

    m_future = CORE::CFutureResult( CORE::TASKSTATUS_QUEUEING_FAILED );
    m_inProgress.Store( 0, MT::MEMORDER_RELEASE );
    if ( !ran )
    {
        for ( size_t i=0; i<m_entries.size(); ++i )
            m_entries[ i ].instance->ReleaseOwnerThread();
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "AnimationUpdateBatch: The update task did not run" );
        return false;
    }
    DispatchEvents();
    return success;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace ANIMATION */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
