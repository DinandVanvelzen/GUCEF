/*
 *  AssetWorkbenchLib: the task that runs a held or confirmed tool call again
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

#ifndef GUCEF_CORE_CCOREGLOBAL_H
#include "gucefCORE_CCoreGlobal.h"
#define GUCEF_CORE_CCOREGLOBAL_H
#endif /* GUCEF_CORE_CCOREGLOBAL_H ? */

#ifndef GUCEF_CORE_CTASKMANAGER_H
#include "gucefCORE_CTaskManager.h"
#define GUCEF_CORE_CTASKMANAGER_H
#endif /* GUCEF_CORE_CTASKMANAGER_H ? */

#ifndef GUCEF_MT_CSCOPEMUTEX_H
#include "gucefMT_CScopeMutex.h"
#define GUCEF_MT_CSCOPEMUTEX_H
#endif /* GUCEF_MT_CSCOPEMUTEX_H ? */

#ifndef GUCEF_COM_CMCPOPERATIONTASK_H
#include "gucefCOM_CMcpOperationTask.h"
#define GUCEF_COM_CMCPOPERATIONTASK_H
#endif /* GUCEF_COM_CMCPOPERATIONTASK_H ? */

#include "AssetWorkbenchLib_CWorkbenchAgentResumeTaskConsumer.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETWORKBENCH {

const CORE::CString CWorkbenchAgentResumeTaskConsumer::TaskType = "AssetWorkbench.AgentResume";

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

MT::CMutex g_factoryLock;
UInt32 g_factoryUsers = 0;
TWorkbenchAgentResumeTaskConsumerFactory* g_factory = GUCEF_NULL;

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

void
CWorkbenchAgentResumeTaskConsumer::AcquireFactory( void )
{GUCEF_TRACE;

    MT::CScopeMutex lock( g_factoryLock );
    if ( 0 == g_factoryUsers++ )
    {
        g_factory = GUCEF_NEW TWorkbenchAgentResumeTaskConsumerFactory();
        CORE::CCoreGlobal::Instance()->GetTaskManager().RegisterTaskConsumerFactory( TaskType, g_factory );
    }
}

/*-------------------------------------------------------------------------*/

void
CWorkbenchAgentResumeTaskConsumer::ReleaseFactory( void )
{GUCEF_TRACE;

    MT::CScopeMutex lock( g_factoryLock );
    if ( 0 == g_factoryUsers )
        return;
    if ( 0 == --g_factoryUsers )
    {
        CORE::CCoreGlobal::Instance()->GetTaskManager().UnregisterTaskConsumerFactory( TaskType );
        GUCEF_DELETE g_factory;
        g_factory = GUCEF_NULL;
    }
}

/*-------------------------------------------------------------------------*/

CWorkbenchAgentResumeTaskConsumer::CWorkbenchAgentResumeTaskConsumer( void )
    : CORE::CTaskConsumer()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CWorkbenchAgentResumeTaskConsumer::~CWorkbenchAgentResumeTaskConsumer()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

bool
CWorkbenchAgentResumeTaskConsumer::OnTaskCycle( CORE::CTaskPtr task )
{GUCEF_TRACE;

    if ( task.IsNULL() )
        return true;
    COM::CMcpOperationTaskData* data = CORE::CICloneable::CloneableAs< COM::CMcpOperationTaskData >( task->GetTaskData() );
    if ( GUCEF_NULL == data || data->context.IsNULL() || data->toolEntry.IsNULL() )
        return true;
    if ( !task->IsCancellationRequested() && !data->context->IsCancellationRequested() && !data->context->IsCompleted() )
        data->RunHandler();
    return true;
}

/*-------------------------------------------------------------------------*/

void
CWorkbenchAgentResumeTaskConsumer::OnTaskEnded( CORE::CTaskPtr task, bool wasForced )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CORE::CString
CWorkbenchAgentResumeTaskConsumer::GetType( void ) const
{GUCEF_TRACE;

    return TaskType;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETWORKBENCH */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
