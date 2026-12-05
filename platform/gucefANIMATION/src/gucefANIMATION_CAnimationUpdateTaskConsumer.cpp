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

#ifndef GUCEF_CORE_CTASK_H
#include "gucefCORE_CTask.h"
#define GUCEF_CORE_CTASK_H
#endif /* GUCEF_CORE_CTASK_H ? */

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_ANIMATION_CANIMATIONUPDATETASKDATA_H
#include "gucefANIMATION_CAnimationUpdateTaskData.h"
#define GUCEF_ANIMATION_CANIMATIONUPDATETASKDATA_H
#endif /* GUCEF_ANIMATION_CANIMATIONUPDATETASKDATA_H ? */

#ifndef GUCEF_ANIMATION_CANIMATIONUPDATEBATCH_H
#include "gucefANIMATION_CAnimationUpdateBatch.h"
#define GUCEF_ANIMATION_CANIMATIONUPDATEBATCH_H
#endif /* GUCEF_ANIMATION_CANIMATIONUPDATEBATCH_H ? */

#include "gucefANIMATION_CAnimationUpdateTaskConsumer.h"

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

const CORE::CString CAnimationUpdateTaskConsumer::TaskType = "AnimationUpdate";

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CAnimationUpdateTaskConsumer::CAnimationUpdateTaskConsumer( void )
    : CORE::CTaskConsumer()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CAnimationUpdateTaskConsumer::~CAnimationUpdateTaskConsumer()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CORE::CString
CAnimationUpdateTaskConsumer::GetType( void ) const
{GUCEF_TRACE;

    return TaskType;
}

/*-------------------------------------------------------------------------*/

bool
CAnimationUpdateTaskConsumer::OnTaskCycle( CORE::CTaskPtr task )
{GUCEF_TRACE;

    if ( task.IsNULL() )
        return true;
    CAnimationUpdateTaskData* data = static_cast< CAnimationUpdateTaskData* >( task->GetTaskData() );
    if ( GUCEF_NULL == data || GUCEF_NULL == data->batch )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "AnimationUpdateTaskConsumer: No batch to update" );
        return true;
    }
    data->ran = false;
    data->success = false;
    if ( task->IsCancellationRequested() )
        return true;

    data->success = data->batch->RunUpdate( data->dt );
    data->ran = true;
    return true;
}

/*-------------------------------------------------------------------------*/

void
CAnimationUpdateTaskConsumer::OnTaskEnded( CORE::CTaskPtr task, bool wasForced )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace ANIMATION */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
