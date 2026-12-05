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

#ifndef GUCEF_ANIMATION_CANIMATIONLOADTASKDATA_H
#include "gucefANIMATION_CAnimationLoadTaskData.h"
#define GUCEF_ANIMATION_CANIMATIONLOADTASKDATA_H
#endif /* GUCEF_ANIMATION_CANIMATIONLOADTASKDATA_H ? */

#ifndef GUCEF_ANIMATION_CANIMATIONRESOURCELOADER_H
#include "gucefANIMATION_CAnimationResourceLoader.h"
#define GUCEF_ANIMATION_CANIMATIONRESOURCELOADER_H
#endif /* GUCEF_ANIMATION_CANIMATIONRESOURCELOADER_H ? */

#include "gucefANIMATION_CAnimationLoadTaskConsumer.h"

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

const CORE::CString CAnimationLoadTaskConsumer::TaskType = "AnimationLoad";

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CAnimationLoadTaskConsumer::CAnimationLoadTaskConsumer( void )
    : CORE::CTaskConsumer()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CAnimationLoadTaskConsumer::~CAnimationLoadTaskConsumer()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CORE::CString
CAnimationLoadTaskConsumer::GetType( void ) const
{GUCEF_TRACE;

    return TaskType;
}

/*-------------------------------------------------------------------------*/

bool
CAnimationLoadTaskConsumer::OnTaskCycle( CORE::CTaskPtr task )
{GUCEF_TRACE;

    if ( task.IsNULL() )
        return true;
    CAnimationLoadTaskData* data = static_cast< CAnimationLoadTaskData* >( task->GetTaskData() );
    if ( GUCEF_NULL == data )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "AnimationLoadTaskConsumer: No task data to work on" );
        return true;
    }

    data->success = false;
    if ( task->IsCancellationRequested() )
    {
        data->reason = "cancelled";
        return true;
    }

    try
    {
        CAnimationResourceLoader loader;
        if ( ANIMATIONDEFINITIONKIND_SKELETON == data->kind )
            data->success = loader.LoadSkeleton( data->vfsPath, data->skeleton, &data->reason );
        else
            data->success = loader.LoadClip( data->vfsPath, data->clip, &data->reason );
    }
    catch ( const std::exception& e )
    {
        GUCEF_EXCEPTION_LOG( CORE::LOGLEVEL_NORMAL, "AnimationLoadTaskConsumer: Loading \"" << data->vfsPath << "\" threw: " << e.what() );
        data->reason = "the load threw an exception";
    }
    if ( !data->success )
        task->SetTaskStatusExtraInfo( data->reason );
    return true;
}

/*-------------------------------------------------------------------------*/

void
CAnimationLoadTaskConsumer::OnTaskEnded( CORE::CTaskPtr task, bool wasForced )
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
