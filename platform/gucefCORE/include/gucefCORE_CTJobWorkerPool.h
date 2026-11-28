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

#ifndef GUCEF_CORE_CTJOBWORKERPOOL_H
#define GUCEF_CORE_CTJOBWORKERPOOL_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_MT_CTBOUNDEDQUEUE_H
#include "gucefMT_CTBoundedQueue.h"
#define GUCEF_MT_CTBOUNDEDQUEUE_H
#endif /* GUCEF_MT_CTBOUNDEDQUEUE_H ? */

#ifndef GUCEF_MT_CSEMAPHORE_H
#include "gucefMT_CSemaphore.h"
#define GUCEF_MT_CSEMAPHORE_H
#endif /* GUCEF_MT_CSEMAPHORE_H ? */

#ifndef GUCEF_CORE_CTSHAREDPTR_H
#include "CTSharedPtr.h"
#define GUCEF_CORE_CTSHAREDPTR_H
#endif /* GUCEF_CORE_CTSHAREDPTR_H ? */

#ifndef GUCEF_CORE_CTASKCONSUMER_H
#include "gucefCORE_CTaskConsumer.h"
#define GUCEF_CORE_CTASKCONSUMER_H
#endif /* GUCEF_CORE_CTASKCONSUMER_H ? */

#ifndef GUCEF_CORE_CTHREADPOOL_H
#include "gucefCORE_CThreadPool.h"
#define GUCEF_CORE_CTHREADPOOL_H
#endif /* GUCEF_CORE_CTHREADPOOL_H ? */

#ifndef GUCEF_CORE_CTASKMANAGER_H
#include "gucefCORE_CTaskManager.h"
#define GUCEF_CORE_CTASKMANAGER_H
#endif /* GUCEF_CORE_CTASKMANAGER_H ? */

#ifndef GUCEF_CORE_CCOREGLOBAL_H
#include "gucefCORE_CCoreGlobal.h"
#define GUCEF_CORE_CCOREGLOBAL_H
#endif /* GUCEF_CORE_CCOREGLOBAL_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace CORE {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  A fixed set of worker threads that take small jobs from a queue and hand them to a handler. Every worker
 *  is a task of a thread pool of the task manager, so that the threads are known to and managed by the task
 *  manager like all threads (they are listed, they can be asked to stop, the task manager stops them when
 *  the application ends); nothing here makes a thread of its own.
 *
 *  A job is a small value (a few numbers, a shared pointer) copied in and out of a queue of a fixed size, so that
 *  once the workers run nothing is allocated for a job: Submit() costs a lock and a copy. This is for work that
 *  comes in large numbers and is small; for work that is larger, or that needs a result, queue a task at the task
 *  manager instead.
 *
 *  Nothing waits for a job: Submit() says false when the queue is full or no worker runs, and the submitter does
 *  the work itself or does without. The handler is called on the worker threads, several at a time, and has to be
 *  safe for that. Jobs that did not start when the pool is stopped are dropped.
 */
template< typename T >
class CTJobWorkerPool
{
    public:

    class IJobHandler
    {
        public:

        virtual ~IJobHandler() {}

        virtual void HandleJob( T& job ) = 0;
    };

    /**
     *  @param handler not owned, has to outlive the pool
     *  @param queueCapacity how many jobs can wait
     */
    CTJobWorkerPool( IJobHandler* handler, UInt32 queueCapacity )
        : m_handler( handler )
        , m_queue( queueCapacity )
        , m_jobsAvailable( 0 )
        , m_workers()
        , m_threadPool()
    {
    }

    ~CTJobWorkerPool()
    {
        Stop();
    }

    /**
     *  Starts the workers as tasks of the thread pool of the task manager with the given name (made if it is not there).
     *  Returns how many started; it can be called again after Stop().
     */
    UInt32 Start( UInt32 workerCount, const CString& threadPoolName )
    {
        if ( !m_workers.empty() )
            return (UInt32) m_workers.size();
        m_threadPool = CCoreGlobal::Instance()->GetTaskManager().GetOrCreateThreadPool( threadPoolName );
        if ( m_threadPool.IsNULL() )
            return 0;
        for ( UInt32 i = 0; i < workerCount; ++i )
        {
            TWorkerPtr worker( GUCEF_NEW CWorker( *this ) );
            if ( !m_threadPool->StartTaskWithConsumer( worker ).HasNoFuture() )
                m_workers.push_back( worker );
        }
        return (UInt32) m_workers.size();
    }

    /** asks the workers to stop and waits for them; the jobs that did not start are dropped */
    void Stop( void )
    {
        if ( !m_threadPool.IsNULL() )
        {
            for ( size_t i = 0; i < m_workers.size(); ++i )
                m_threadPool->RequestTaskToStop( m_workers[ i ]->GetCurrentTaskId(), false );
            for ( size_t i = 0; i < m_workers.size(); ++i )
                m_threadPool->WaitForTaskToFinish( m_workers[ i ]->GetCurrentTaskId(), 10000 );
        }
        m_workers.clear();
        m_queue.Clear();
        m_threadPool = ThreadPoolPtr();
    }

    /** queues a copy of the job, false if the queue is full or no worker runs */
    bool Submit( const T& job )
    {
        if ( m_workers.empty() || !m_queue.Push( job ) )
            return false;
        m_jobsAvailable.Post();
        return true;
    }

    UInt32 GetWorkerCount( void ) const { return (UInt32) m_workers.size(); }

    UInt32 GetQueuedCount( void ) const { return m_queue.GetCount(); }

    private:

    CTJobWorkerPool( const CTJobWorkerPool& src );
    CTJobWorkerPool& operator=( const CTJobWorkerPool& src );

    class CWorker : public CTaskConsumer
    {
        public:


        explicit CWorker( CTJobWorkerPool& owner ) : CTaskConsumer(), m_owner( owner ) {}

        virtual CString GetType( void ) const GUCEF_VIRTUAL_OVERRIDE { return "GUCEF::CORE::CTJobWorkerPool::Worker"; }

        /**
         *  The worker is one long task: a cycle of a task has overhead of its own that a small job should not pay, so
         *  the worker waits for and does jobs inside this one cycle until the task manager asks the task to stop.
         */
        virtual bool OnTaskCycle( CTaskPtr task ) GUCEF_VIRTUAL_OVERRIDE
        {
            while ( !IsDeactivationRequested() )
            {
                // a timeout, so that a worker that is asked to stop notices it
                if ( 0 != m_owner.m_jobsAvailable.WaitOrTimeout( 50 ) )
                    continue;

                // one count of the semaphore stands for one job
                T job;
                if ( m_owner.m_queue.Pop( job ) )
                    m_owner.m_handler->HandleJob( job );
            }
            return true;        // done: the task ends
        }

        virtual void OnTaskEnded( CTaskPtr task, bool wasForced ) GUCEF_VIRTUAL_OVERRIDE {}

        private:

        CTJobWorkerPool& m_owner;
    };

    friend class CWorker;

    typedef CTSharedPtr< CWorker, MT::CMutex > TWorkerPtr;

    private:

    IJobHandler* m_handler;
    MT::CTBoundedQueue< T > m_queue;
    MT::CSemaphore m_jobsAvailable;
    GUCEF::vector< TWorkerPtr > m_workers;
    ThreadPoolPtr m_threadPool;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace CORE */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_CORE_CTJOBWORKERPOOL_H ? */
