/*
 *  AssetWorkbenchLib: what a thread of a pool is asked to do with the working copies of store assets, and what came of it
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

#include "AssetWorkbenchLib_CWorkbenchChangeSetTaskData.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETWORKBENCH {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CWorkbenchChangeSetTaskData::CWorkbenchChangeSetTaskData( void )
    : CORE::CICloneable()
    , kind( KIND_PUBLISH )
    , changes()
    , service()
    , request()
    , serviceKey()
    , servicePath()
    , assetId()
    , revision( 0 )
    , vfsFolder()
    , assetPath()
    , replacePending( true )
    , done( false )
    , succeeded( false )
    , problem()
    , result()
    , ended( false )
    , written()
    , currentWritten()
    , currentRevision( -1 )
    , pendingChanges( 0 )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CWorkbenchChangeSetTaskData::CWorkbenchChangeSetTaskData( const CWorkbenchChangeSetTaskData& src )
    : CORE::CICloneable( src )
    , kind( src.kind )
    , changes( src.changes )
    , service( src.service )
    , request( src.request )
    , serviceKey( src.serviceKey )
    , servicePath( src.servicePath )
    , assetId( src.assetId )
    , revision( src.revision )
    , vfsFolder( src.vfsFolder )
    , assetPath( src.assetPath )
    , replacePending( src.replacePending )
    , done( src.done )
    , succeeded( src.succeeded )
    , problem( src.problem )
    , result( src.result )
    , ended( src.ended )
    , written( src.written )
    , currentWritten( src.currentWritten )
    , currentRevision( src.currentRevision )
    , pendingChanges( src.pendingChanges )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CWorkbenchChangeSetTaskData::~CWorkbenchChangeSetTaskData()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CWorkbenchChangeSetTaskData&
CWorkbenchChangeSetTaskData::operator=( const CWorkbenchChangeSetTaskData& src )
{GUCEF_TRACE;

    if ( &src != this )
    {
        kind = src.kind;
        changes = src.changes;
        service = src.service;
        request = src.request;
        serviceKey = src.serviceKey;
        servicePath = src.servicePath;
        assetId = src.assetId;
        revision = src.revision;
        vfsFolder = src.vfsFolder;
        assetPath = src.assetPath;
        replacePending = src.replacePending;
        done = src.done;
        succeeded = src.succeeded;
        problem = src.problem;
        result = src.result;
        ended = src.ended;
        written = src.written;
        currentWritten = src.currentWritten;
        currentRevision = src.currentRevision;
        pendingChanges = src.pendingChanges;
    }
    return *this;
}

/*-------------------------------------------------------------------------*/

const CWorkbenchChangeSetTaskData*
CWorkbenchChangeSetTaskData::FromFuture( const CORE::CFutureResult& future )
{GUCEF_TRACE;

    if ( future.HasNoFuture() || !future.IsReady() )
        return GUCEF_NULL;
    CORE::CTaskPtr task = future.GetResult( 0 );
    return task.IsNULL() ? GUCEF_NULL : CORE::CICloneable::CloneableAs< CWorkbenchChangeSetTaskData >( task->GetTaskData() );
}

/*-------------------------------------------------------------------------*/

const char*
CWorkbenchChangeSetTaskData::GetKindName( TKind kind )
{GUCEF_TRACE;

    switch ( kind )
    {
        case KIND_PUBLISH: return "publish";
        case KIND_REFRESH: return "refresh";
        case KIND_RESOLVE: return "resolve";
        case KIND_REBASE: return "rebase";
        case KIND_FETCH: return "fetch";
        case KIND_MAKE_CURRENT: return "make-current";
        case KIND_COMPARE: return "compare";
        case KIND_EDIT_FROM: return "edit-from";
        default: return "unknown";
    }
}

/*-------------------------------------------------------------------------*/

CORE::CICloneable*
CWorkbenchChangeSetTaskData::Clone( void ) const
{GUCEF_TRACE;

    return GUCEF_NEW CWorkbenchChangeSetTaskData( *this );
}

/*-------------------------------------------------------------------------*/

const char*
CWorkbenchChangeSetTaskData::GetCloneableTypeName( void ) const
{GUCEF_TRACE;

    return CloneableTypeName();
}

/*-------------------------------------------------------------------------*/

const char*
CWorkbenchChangeSetTaskData::CloneableTypeName( void )
{GUCEF_TRACE;

    return "GUCEF::ASSETWORKBENCH::CWorkbenchChangeSetTaskData";
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETWORKBENCH */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
