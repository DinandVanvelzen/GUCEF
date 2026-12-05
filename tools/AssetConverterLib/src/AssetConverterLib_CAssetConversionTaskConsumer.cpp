/*
 *  AssetConverterLib: the task that converts one asset on a thread pool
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

#ifndef GUCEF_TIMEOUT_EXCEPTION_H
#include "gucef_timeout_exception.h"
#define GUCEF_TIMEOUT_EXCEPTION_H
#endif /* GUCEF_TIMEOUT_EXCEPTION_H ? */

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_CORE_CTASK_H
#include "gucefCORE_CTask.h"
#define GUCEF_CORE_CTASK_H
#endif /* GUCEF_CORE_CTASK_H ? */

#ifndef ASSETCONVERTERLIB_CASSETCONVERSIONJOB_H
#include "AssetConverterLib_CAssetConversionJob.h"
#define ASSETCONVERTERLIB_CASSETCONVERSIONJOB_H
#endif /* ASSETCONVERTERLIB_CASSETCONVERSIONJOB_H ? */

#ifndef ASSETCONVERTERLIB_CASSETPIPELINE_H
#include "AssetConverterLib_CAssetPipeline.h"
#define ASSETCONVERTERLIB_CASSETPIPELINE_H
#endif /* ASSETCONVERTERLIB_CASSETPIPELINE_H ? */

#include "AssetConverterLib_CAssetConversionTaskConsumer.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETCONVERTER {

/*-------------------------------------------------------------------------//
//                                                                         //
//      GLOBAL VARS                                                        //
//                                                                         //
//-------------------------------------------------------------------------*/

const CORE::CString CAssetConversionTaskConsumer::TaskType = "AssetConversion";
const CORE::CString CAssetConversionTaskConsumer::LockTimeoutInfo = "lock timeout";

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CAssetConversionTaskConsumer::CAssetConversionTaskConsumer( void )
    : CORE::CTaskConsumer()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CAssetConversionTaskConsumer::~CAssetConversionTaskConsumer()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CORE::CString
CAssetConversionTaskConsumer::GetType( void ) const
{GUCEF_TRACE;

    return TaskType;
}

/*-------------------------------------------------------------------------*/

bool
CAssetConversionTaskConsumer::OnTaskCycle( CORE::CTaskPtr task )
{GUCEF_TRACE;

    if ( task.IsNULL() )
        return true;
    CAssetConversionJob* job = CORE::CICloneable::CloneableAs< CAssetConversionJob >( task->GetTaskData() );
    if ( GUCEF_NULL == job )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "AssetConversionTaskConsumer: No job to work on" );
        return true;
    }
    if ( task->IsCancellationRequested() )
        return true;
    job->report.SetCancellationSource( task.GetPointerAlways() );
    try
    {
        CAssetPipeline::ConvertAsset( *job );
    }
    catch ( const timeout_exception& )
    {
        // the task ends: the delegator would carry out the cycle again, on the job as the first attempt left it and
        // for as long as the lock stays busy. The run sees it (EndedInLockTimeout()) and passes it to its caller
        job->report.SetCancellationSource( GUCEF_NULL );
        task->SetTaskStatusExtraInfo( LockTimeoutInfo );
        GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "AssetConversionTaskConsumer: The conversion of " << job->assetPath << " met a busy lock" );
        return true;
    }
    catch ( ... )
    {
        job->report.SetCancellationSource( GUCEF_NULL );
        throw;
    }
    job->report.SetCancellationSource( GUCEF_NULL );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CAssetConversionTaskConsumer::EndedInLockTimeout( const CORE::CFutureResult& future )
{GUCEF_TRACE;

    if ( future.HasNoFuture() || !future.IsReady() )
        return false;
    CORE::CTaskPtr task = future.GetResult();
    return !task.IsNULL() && LockTimeoutInfo == task->GetTaskStatusExtraInfo();
}

/*-------------------------------------------------------------------------*/

void
CAssetConversionTaskConsumer::OnTaskEnded( CORE::CTaskPtr /* task */, bool /* wasForced */ )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETCONVERTER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
