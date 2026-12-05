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

#ifndef GUCEF_ANIMATION_CANIMATIONTASKPOOLEXECUTOR_H
#include "gucefANIMATION_CAnimationTaskPoolExecutor.h"
#define GUCEF_ANIMATION_CANIMATIONTASKPOOLEXECUTOR_H
#endif /* GUCEF_ANIMATION_CANIMATIONTASKPOOLEXECUTOR_H ? */

#include "gucefANIMATION_CAnimationWorkerTaskConsumer.h"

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

const CORE::CString CAnimationWorkerTaskConsumer::TaskType = "AnimationWorker";

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CAnimationWorkerTaskConsumer::CAnimationWorkerTaskConsumer( CAnimationTaskPoolExecutor* executor, UInt32 workerIndex )
    : CORE::CTaskConsumer()
    , m_executor( executor )
    , m_workerIndex( workerIndex )
    , m_loopRunning( 0 )
    , m_stopRequested( 0 )
    , m_threadId( 0 )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CAnimationWorkerTaskConsumer::~CAnimationWorkerTaskConsumer()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

UInt32
CAnimationWorkerTaskConsumer::GetWorkerIndex( void ) const
{GUCEF_TRACE;

    return m_workerIndex;
}

/*-------------------------------------------------------------------------*/

bool
CAnimationWorkerTaskConsumer::IsLoopRunning( void ) const
{GUCEF_TRACE;

    return 0 != m_loopRunning.Load( MT::MEMORDER_ACQUIRE );
}

/*-------------------------------------------------------------------------*/

void
CAnimationWorkerTaskConsumer::RequestStop( void )
{GUCEF_TRACE;

    m_stopRequested.Store( 1, MT::MEMORDER_RELEASE );
}

/*-------------------------------------------------------------------------*/

bool
CAnimationWorkerTaskConsumer::IsStopRequested( void ) const
{GUCEF_TRACE;

    return 0 != m_stopRequested.Load( MT::MEMORDER_ACQUIRE );
}

/*-------------------------------------------------------------------------*/

bool
CAnimationWorkerTaskConsumer::IsRunningOn( TThreadId threadId ) const
{GUCEF_TRACE;

    return IsLoopRunning() && threadId == m_threadId.Load( MT::MEMORDER_ACQUIRE );
}

/*-------------------------------------------------------------------------*/

void
CAnimationWorkerTaskConsumer::SetLoopRunning( bool running )
{GUCEF_TRACE;

    m_loopRunning.Store( running ? 1 : 0, MT::MEMORDER_RELEASE );
}

/*-------------------------------------------------------------------------*/

CORE::CString
CAnimationWorkerTaskConsumer::GetType( void ) const
{GUCEF_TRACE;

    return TaskType;
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CAnimationWorkerTaskConsumer::GetClassTypeName( void ) const
{GUCEF_TRACE;

    static const CORE::CString classTypeName = "GUCEF::ANIMATION::CAnimationWorkerTaskConsumer";
    return classTypeName;
}

/*-------------------------------------------------------------------------*/

bool
CAnimationWorkerTaskConsumer::OnTaskCycle( CORE::CTaskPtr task )
{GUCEF_TRACE;

    // the executor is not touched after the loop returns, which is what its StopWorkers() waits for
    m_threadId.Store( MT::GetCurrentThreadID(), MT::MEMORDER_RELEASE );
    m_executor->WorkerLoop( *this );
    SetLoopRunning( false );
    return true;
}

/*-------------------------------------------------------------------------*/

void
CAnimationWorkerTaskConsumer::OnTaskEnded( CORE::CTaskPtr task, bool wasForced )
{GUCEF_TRACE;

    // also when the cycle never ran
    SetLoopRunning( false );
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace ANIMATION */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
