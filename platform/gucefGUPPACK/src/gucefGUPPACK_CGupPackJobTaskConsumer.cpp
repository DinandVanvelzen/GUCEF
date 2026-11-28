/*
 *  gucefGUPPACK: GUCEF library for the guppack asset package format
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

#ifndef GUCEF_CORE_CCOREGLOBAL_H
#include "gucefCORE_CCoreGlobal.h"
#define GUCEF_CORE_CCOREGLOBAL_H
#endif /* GUCEF_CORE_CCOREGLOBAL_H ? */

#ifndef GUCEF_CORE_CTASKMANAGER_H
#include "gucefCORE_CTaskManager.h"
#define GUCEF_CORE_CTASKMANAGER_H
#endif /* GUCEF_CORE_CTASKMANAGER_H ? */

#ifndef GUCEF_CORE_CTFACTORY_H
#include "CTFactory.h"
#define GUCEF_CORE_CTFACTORY_H
#endif /* GUCEF_CORE_CTFACTORY_H ? */

#ifndef GUCEF_GUPPACK_CGUPPACKJOBDATA_H
#include "gucefGUPPACK_CGupPackJobData.h"
#define GUCEF_GUPPACK_CGUPPACKJOBDATA_H
#endif /* GUCEF_GUPPACK_CGUPPACKJOBDATA_H ? */

#ifndef GUCEF_GUPPACK_CGUPPACKGLOBAL_H
#include "gucefGUPPACK_CGupPackGlobal.h"
#define GUCEF_GUPPACK_CGUPPACKGLOBAL_H
#endif /* GUCEF_GUPPACK_CGUPPACKGLOBAL_H ? */

#include "gucefGUPPACK_CGupPackJobTaskConsumer.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace GUPPACK {

/*-------------------------------------------------------------------------//
//                                                                         //
//      GLOBAL VARS                                                        //
//                                                                         //
//-------------------------------------------------------------------------*/

const CORE::CString CGupPackJobTaskConsumer::TaskType = "gucefGUPPACK::Job";

typedef CORE::CTFactory< CORE::CTaskConsumer, CGupPackJobTaskConsumer, MT::CMutex > TGupPackJobTaskConsumerFactory;

static TGupPackJobTaskConsumerFactory* g_factory = GUCEF_NULL;

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

void
CGupPackJobTaskConsumer::RegisterFactory( void )
{GUCEF_TRACE;

    if ( GUCEF_NULL != g_factory )
        return;
    g_factory = GUCEF_NEW TGupPackJobTaskConsumerFactory();
    CORE::CCoreGlobal::Instance()->GetTaskManager().RegisterTaskConsumerFactory( TaskType, g_factory );
}

/*-------------------------------------------------------------------------*/

void
CGupPackJobTaskConsumer::UnregisterFactory( void )
{GUCEF_TRACE;

    if ( GUCEF_NULL == g_factory )
        return;
    CORE::CCoreGlobal::Instance()->GetTaskManager().UnregisterTaskConsumerFactory( TaskType );
    GUCEF_DELETE g_factory;
    g_factory = GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

CORE::CFutureResult
CGupPackJobTaskConsumer::Queue( const TGupPackJobPtr& job )
{GUCEF_TRACE;

    // the global systems of the library register the factory of the consumers when they are made
    CGupPackGlobal::Instance();

    CORE::CFutureResultSource source;
    CGupPackJobData* data = GUCEF_NEW CGupPackJobData( job, source );
    CORE::CFutureResult queued = CORE::CCoreGlobal::Instance()->GetTaskManager().QueueTask( CORE::CTaskManager::DefaultThreadPoolName, TaskType, data, GUCEF_NULL, true );
    if ( queued.HasNoFuture() )
        source.Fail( CORE::TASKSTATUS_QUEUEING_FAILED, "The job could not be queued as a task" );
    return source.GetFuture();
}

/*-------------------------------------------------------------------------*/

CGupPackJobTaskConsumer::CGupPackJobTaskConsumer( void )
    : CORE::CTaskConsumer()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CGupPackJobTaskConsumer::~CGupPackJobTaskConsumer()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CORE::CString
CGupPackJobTaskConsumer::GetType( void ) const
{GUCEF_TRACE;

    return TaskType;
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CGupPackJobTaskConsumer::GetClassTypeName( void ) const
{GUCEF_TRACE;

    static const CORE::CString classTypeName = "GUCEF::GUPPACK::CGupPackJobTaskConsumer";
    return classTypeName;
}

/*-------------------------------------------------------------------------*/

bool
CGupPackJobTaskConsumer::OnTaskStart( CORE::CTaskPtr task )
{GUCEF_TRACE;

    return true;
}

/*-------------------------------------------------------------------------*/

bool
CGupPackJobTaskConsumer::OnTaskCycle( CORE::CTaskPtr task )
{GUCEF_TRACE;

    if ( task.IsNULL() )
        return true;
    CGupPackJobData* data = const_cast< CGupPackJobData* >( CORE::CICloneable::CloneableAs< CGupPackJobData >( task->GetTaskData() ) );
    if ( GUCEF_NULL == data || data->job.IsNULL() )
        return true;

    TGupPackJobPtr job = data->job;
    data->job.Unlink();
    if ( data->source.IsCancellationRequested() )
        data->source.Cancel();
    else if ( job->Run( data->source ) )
        data->source.Complete();
    else
        data->source.Cancel();
    return true;
}

/*-------------------------------------------------------------------------*/

void
CGupPackJobTaskConsumer::OnTaskEnded( CORE::CTaskPtr task ,
                                      bool wasForced      )
{GUCEF_TRACE;

    // a task that ended without running its job (a pool that stopped) still ends the future of the caller
    if ( !task.IsNULL() )
    {
        CGupPackJobData* data = const_cast< CGupPackJobData* >( CORE::CICloneable::CloneableAs< CGupPackJobData >( task->GetTaskData() ) );
        if ( GUCEF_NULL != data && !data->source.IsCompleted() )
            data->source.Cancel();
    }
    CORE::CTaskConsumer::OnTaskEnded( task, wasForced );
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace GUPPACK */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
