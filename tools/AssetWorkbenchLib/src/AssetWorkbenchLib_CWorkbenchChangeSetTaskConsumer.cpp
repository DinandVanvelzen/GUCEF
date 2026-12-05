/*
 *  AssetWorkbenchLib: runs the work on the working copies of store assets on a thread of a pool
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

#include <exception>

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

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

#include "AssetWorkbenchLib_CWorkbenchChangeSetTaskConsumer.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETWORKBENCH {

const CORE::CString CWorkbenchChangeSetTaskConsumer::TaskType = "AssetWorkbench.ChangeSet";

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

MT::CMutex g_factoryLock;
UInt32 g_factoryUsers = 0;
TWorkbenchChangeSetTaskConsumerFactory* g_factory = GUCEF_NULL;

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

void
CWorkbenchChangeSetTaskConsumer::AcquireFactory( void )
{GUCEF_TRACE;

    MT::CScopeMutex lock( g_factoryLock );
    if ( 0 == g_factoryUsers++ )
    {
        g_factory = GUCEF_NEW TWorkbenchChangeSetTaskConsumerFactory();
        CORE::CCoreGlobal::Instance()->GetTaskManager().RegisterTaskConsumerFactory( TaskType, g_factory );
    }
}

/*-------------------------------------------------------------------------*/

void
CWorkbenchChangeSetTaskConsumer::ReleaseFactory( void )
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

CWorkbenchChangeSetTaskConsumer::CWorkbenchChangeSetTaskConsumer( void )
    : CORE::CTaskConsumer()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CWorkbenchChangeSetTaskConsumer::~CWorkbenchChangeSetTaskConsumer()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CORE::CString
CWorkbenchChangeSetTaskConsumer::GetType( void ) const
{GUCEF_TRACE;

    return TaskType;
}

/*-------------------------------------------------------------------------*/

void
CWorkbenchChangeSetTaskConsumer::Run( CWorkbenchChangeSetTaskData& data )
{GUCEF_TRACE;

    if ( CWorkbenchChangeSetTaskData::KIND_FETCH == data.kind && !data.service.IsNULL() )
    {
        data.succeeded = CWorkbenchChangeSet::FetchRevision( *data.service, data.assetId, data.revision, data.vfsFolder, data.written, data.problem );
        return;
    }
    if ( CWorkbenchChangeSetTaskData::KIND_MAKE_CURRENT == data.kind && !data.service.IsNULL() )
    {
        CWorkbenchChangeSet::SPackPublication outcome;
        data.succeeded = CWorkbenchChangeSet::MakeCurrent( *data.service, data.assetId, data.revision, data.request.notes, data.request.caller,
                                                           data.request.machine, data.request.authorClient, outcome );
        data.result.code = outcome.code;
        data.result.message = outcome.message;
        data.result.packs.push_back( outcome );
        if ( !data.succeeded )
            data.problem = outcome.message;
        return;
    }
    if ( CWorkbenchChangeSetTaskData::KIND_COMPARE == data.kind && !data.service.IsNULL() )
    {
        data.succeeded = CWorkbenchChangeSet::FetchComparison( *data.service, data.assetId, data.revision, data.vfsFolder, data.written,
                                                               data.currentWritten, data.currentRevision, data.problem );
        return;
    }
    if ( data.changes.IsNULL() || data.service.IsNULL() )
    {
        data.succeeded = false;
        data.problem = "There is no change set or no service to work with";
        return;
    }
    CWorkbenchChangeSet& changes = *data.changes;
    ASSETSTORE::CIAssetStoreService& service = *data.service;
    switch ( data.kind )
    {
        case CWorkbenchChangeSetTaskData::KIND_PUBLISH:
        {
            data.succeeded = changes.Publish( service, data.request, data.result );
            if ( !data.succeeded )
                data.problem = data.result.message;
            break;
        }
        case CWorkbenchChangeSetTaskData::KIND_REFRESH:
        {
            data.ended = changes.Refresh( service );
            data.succeeded = true;
            break;
        }
        case CWorkbenchChangeSetTaskData::KIND_RESOLVE:
        {
            data.succeeded = changes.ResolvePending( service, data.problem );
            break;
        }
        case CWorkbenchChangeSetTaskData::KIND_REBASE:
        {
            data.succeeded = changes.Rebase( service, data.serviceKey, data.servicePath, data.problem );
            break;
        }
        case CWorkbenchChangeSetTaskData::KIND_EDIT_FROM:
        {
            data.succeeded = false;
            if ( ( data.servicePath.IsNULLOrEmpty() || data.assetPath.IsNULLOrEmpty() ) &&
                 !CWorkbenchChangeSet::FindPlaceOfAsset( service, data.assetId, data.servicePath, data.assetPath, data.problem ) )
                break;
            if ( !data.replacePending )
            {
                data.pendingChanges = changes.CountChanges( data.serviceKey, data.servicePath );
                if ( data.pendingChanges > 0 )
                {
                    data.problem = "the working copy of " + data.assetPath + " has " + CORE::UInt32ToString( data.pendingChanges ) +
                                   ( 1 == data.pendingChanges ? " change that is" : " changes that are" ) + " not published";
                    break;
                }
            }
            data.succeeded = changes.StartFromRevision( service, data.serviceKey, data.servicePath, data.assetPath, data.assetId, data.revision,
                                                        data.currentRevision, data.problem );
            break;
        }
        default:
        {
            data.succeeded = false;
            data.problem = "The task does not know what to do";
            break;
        }
    }
}

/*-------------------------------------------------------------------------*/

bool
CWorkbenchChangeSetTaskConsumer::OnTaskCycle( CORE::CTaskPtr task )
{GUCEF_TRACE;

    if ( task.IsNULL() )
        return true;
    CWorkbenchChangeSetTaskData* data = static_cast< CWorkbenchChangeSetTaskData* >( task->GetTaskData() );
    if ( GUCEF_NULL == data )
        return true;
    try
    {
        Run( *data );
    }
    catch ( const std::exception& e )
    {
        data->succeeded = false;
        data->problem = CORE::CString( "The work on the working copies failed: " ) + e.what();
        GUCEF_EXCEPTION_LOG( CORE::LOGLEVEL_IMPORTANT, "WorkbenchChangeSetTaskConsumer: " << data->problem );
    }
    catch ( ... )
    {
        data->succeeded = false;
        data->problem = "The work on the working copies failed";
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, "WorkbenchChangeSetTaskConsumer: " << data->problem );
    }
    // the outcome stays with the future; the change set and the service are not kept by it
    data->changes.Unlink();
    data->service.Unlink();
    data->done = true;
    return true;
}

/*-------------------------------------------------------------------------*/

void
CWorkbenchChangeSetTaskConsumer::OnTaskEnded( CORE::CTaskPtr task, bool wasForced )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETWORKBENCH */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
