/*
 *  AssetConverterLib: the task that performs a build step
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

#ifndef ASSETCONVERTERLIB_CPACKBUILDSTEPTASKDATA_H
#include "AssetConverterLib_CPackBuildStepTaskData.h"
#define ASSETCONVERTERLIB_CPACKBUILDSTEPTASKDATA_H
#endif /* ASSETCONVERTERLIB_CPACKBUILDSTEPTASKDATA_H ? */

#ifndef GUCEF_CORE_CTASK_H
#include "gucefCORE_CTask.h"
#define GUCEF_CORE_CTASK_H
#endif /* GUCEF_CORE_CTASK_H ? */

#include "AssetConverterLib_CPackBuildStepTaskConsumer.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETCONVERTER {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CONSTANTS                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

const CORE::CString CPackBuildStepTaskConsumer::TaskType = "PackBuildStep";

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CPackBuildStepTaskConsumer::CPackBuildStepTaskConsumer( void )
    : CORE::CTaskConsumer()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CPackBuildStepTaskConsumer::~CPackBuildStepTaskConsumer()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

bool
CPackBuildStepTaskConsumer::OnTaskCycle( CORE::CTaskPtr task )
{GUCEF_TRACE;

    CPackBuildStepTaskData* data = static_cast< CPackBuildStepTaskData* >( task->GetTaskData() );
    if ( GUCEF_NULL != data && !data->GetExecutor().IsNULL() )
        data->GetResult().SetIsSuccess( data->GetExecutor()->Execute( data->GetContext(), data->GetResult() ) );
    return true;
}

/*-------------------------------------------------------------------------*/

void
CPackBuildStepTaskConsumer::OnTaskEnded( CORE::CTaskPtr task, bool wasForced )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CORE::CString
CPackBuildStepTaskConsumer::GetType( void ) const
{GUCEF_TRACE;

    return TaskType;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETCONVERTER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
