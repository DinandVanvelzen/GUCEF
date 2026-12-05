/*
 *  gucefASSETSTORE: GUCEF module for online asset stores and the primary asset store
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

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_ASSETSTORE_CASSETSTORAGESCANSCHEDULETASKDATA_H
#include "gucefASSETSTORE_CAssetStorageScanScheduleTaskData.h"
#define GUCEF_ASSETSTORE_CASSETSTORAGESCANSCHEDULETASKDATA_H
#endif /* GUCEF_ASSETSTORE_CASSETSTORAGESCANSCHEDULETASKDATA_H ? */

#ifndef GUCEF_ASSETSTORE_CLOCALASSETSTORESERVICE_H
#include "gucefASSETSTORE_CLocalAssetStoreService.h"
#define GUCEF_ASSETSTORE_CLOCALASSETSTORESERVICE_H
#endif /* GUCEF_ASSETSTORE_CLOCALASSETSTORESERVICE_H ? */

#include "gucefASSETSTORE_CAssetStorageScanScheduleTaskConsumer.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETSTORE {

/*-------------------------------------------------------------------------//
//                                                                         //
//      GLOBAL VARS                                                        //
//                                                                         //
//-------------------------------------------------------------------------*/

const CORE::CString CAssetStorageScanScheduleTaskConsumer::TaskType = "GUCEF::ASSETSTORE::AssetStorageScanScheduledRun";

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CAssetStorageScanScheduleTaskConsumer::CAssetStorageScanScheduleTaskConsumer( void )
    : CORE::CTaskConsumer()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CAssetStorageScanScheduleTaskConsumer::~CAssetStorageScanScheduleTaskConsumer()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CORE::CString
CAssetStorageScanScheduleTaskConsumer::GetType( void ) const
{GUCEF_TRACE;

    return TaskType;
}

/*-------------------------------------------------------------------------*/

bool
CAssetStorageScanScheduleTaskConsumer::OnTaskStart( CORE::CTaskPtr task )
{GUCEF_TRACE;

    // the run is the start of the sync; a run that could not start it fails at its start, with the reason
    if ( !CORE::CTaskConsumer::OnTaskStart( task ) )
        return false;
    const CAssetStorageScanScheduleTaskData* data = task.IsNULL() ? GUCEF_NULL : CORE::CICloneable::CloneableAs< CAssetStorageScanScheduleTaskData >( task->GetTaskData() );
    if ( GUCEF_NULL == data )
    {
        if ( !task.IsNULL() )
            task->SetTaskStatusExtraInfo( "failed: the run names no service" );
        return false;
    }
    CORE::CString jobId;
    CORE::CString message;
    const TAssetStoreStatus status = CLocalAssetStoreService::StartScheduledScan( data->serviceKey, jobId, message );
    if ( ASSETSTORE_STATUS_OK != status && ASSETSTORE_STATUS_ALREADY_EXISTS != status )
    {
        task->SetTaskStatusExtraInfo( "failed: " + message );
        GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "AssetStorageScanScheduleTaskConsumer: The scheduled storage scan was not started: " << message );
        return false;
    }
    task->SetTaskStatusExtraInfo( ( ASSETSTORE_STATUS_OK == status ? "started " : "runs already: " ) + jobId );
    GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "AssetStorageScanScheduleTaskConsumer: The scheduled storage scan " << ( ASSETSTORE_STATUS_OK == status ? "is job " : "runs already as job " ) << jobId );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CAssetStorageScanScheduleTaskConsumer::OnTaskCycle( CORE::CTaskPtr task )
{GUCEF_TRACE;

    return true;
}

/*-------------------------------------------------------------------------*/

void
CAssetStorageScanScheduleTaskConsumer::OnTaskEnded( CORE::CTaskPtr task, bool wasForced )
{GUCEF_TRACE;

    CORE::CTaskConsumer::OnTaskEnded( task, wasForced );
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CAssetStorageScanScheduleTaskConsumer::GetClassTypeName( void ) const
{GUCEF_TRACE;

    static const CORE::CString classTypeName = "GUCEF::ASSETSTORE::CAssetStorageScanScheduleTaskConsumer";
    return classTypeName;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETSTORE */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
