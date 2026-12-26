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

#ifndef GUCEF_MT_DVMTOSWRAP_H
#include "gucefMT_dvmtoswrap.h"
#define GUCEF_MT_DVMTOSWRAP_H
#endif /* GUCEF_MT_DVMTOSWRAP_H ? */

#ifndef GUCEF_PHYSICS_CPHYSICSTASKPOOLEXECUTOR_H
#include "gucefPHYSICS_CPhysicsTaskPoolExecutor.h"
#define GUCEF_PHYSICS_CPHYSICSTASKPOOLEXECUTOR_H
#endif /* GUCEF_PHYSICS_CPHYSICSTASKPOOLEXECUTOR_H ? */

#include "gucefPHYSICS_CPhysicsWorkerTaskConsumer.h"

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

const CORE::CString CPhysicsWorkerTaskConsumer::TaskType = "GUCEF::PHYSICS::CPhysicsWorkerTaskConsumer";

/*-------------------------------------------------------------------------*/

CPhysicsWorkerTaskConsumer::CPhysicsWorkerTaskConsumer( CPhysicsTaskPoolExecutor* executor, UInt32 workerIndex )
    : CORE::CTaskConsumer()
    , m_executor( executor )
    , m_workerIndex( workerIndex )
    , m_loopRunning( 0 )
    , m_stopRequested( 0 )
    , m_threadId( 0 )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CPhysicsWorkerTaskConsumer::~CPhysicsWorkerTaskConsumer()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

UInt32
CPhysicsWorkerTaskConsumer::GetWorkerIndex( void ) const
{GUCEF_TRACE;

    return m_workerIndex;
}

/*-------------------------------------------------------------------------*/

bool
CPhysicsWorkerTaskConsumer::IsLoopRunning( void ) const
{GUCEF_TRACE;

    return 0 != m_loopRunning.Load( MT::MEMORDER_ACQUIRE );
}

/*-------------------------------------------------------------------------*/

void
CPhysicsWorkerTaskConsumer::RequestStop( void )
{GUCEF_TRACE;

    m_stopRequested.Store( 1, MT::MEMORDER_RELEASE );
}

/*-------------------------------------------------------------------------*/

bool
CPhysicsWorkerTaskConsumer::IsStopRequested( void ) const
{GUCEF_TRACE;

    return 0 != m_stopRequested.Load( MT::MEMORDER_ACQUIRE );
}

/*-------------------------------------------------------------------------*/

bool
CPhysicsWorkerTaskConsumer::IsRunningOn( TThreadId threadId ) const
{GUCEF_TRACE;

    return IsLoopRunning() && threadId == m_threadId.Load( MT::MEMORDER_ACQUIRE );
}

/*-------------------------------------------------------------------------*/

void
CPhysicsWorkerTaskConsumer::SetLoopRunning( bool running )
{GUCEF_TRACE;

    m_loopRunning.Store( running ? 1 : 0, MT::MEMORDER_RELEASE );
}

/*-------------------------------------------------------------------------*/

CORE::CString
CPhysicsWorkerTaskConsumer::GetType( void ) const
{GUCEF_TRACE;

    return TaskType;
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CPhysicsWorkerTaskConsumer::GetClassTypeName( void ) const
{GUCEF_TRACE;

    return TaskType;
}

/*-------------------------------------------------------------------------*/

bool
CPhysicsWorkerTaskConsumer::OnTaskCycle( CORE::CTaskPtr task )
{GUCEF_TRACE;

    (void) task;
    m_threadId.Store( MT::GetCurrentThreadID(), MT::MEMORDER_RELEASE );
    if ( GUCEF_NULL != m_executor )
        m_executor->WorkerLoop( *this );
    SetLoopRunning( false );
    return true;
}

/*-------------------------------------------------------------------------*/

void
CPhysicsWorkerTaskConsumer::OnTaskEnded( CORE::CTaskPtr task, bool wasForced )
{GUCEF_TRACE;

    (void) task;
    (void) wasForced;
    SetLoopRunning( false );
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace PHYSICS */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
