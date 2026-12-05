/*
 *  AssetWorkbenchLib: the pool task of a photo: processing a tile, and finishing and writing the shot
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

#ifndef GUCEF_CORE_CTASK_H
#include "gucefCORE_CTask.h"
#define GUCEF_CORE_CTASK_H
#endif /* GUCEF_CORE_CTASK_H ? */

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#include "AssetWorkbenchLib_CPhotoboothTaskConsumer.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETWORKBENCH {

/*-------------------------------------------------------------------------//
//                                                                         //
//      GLOBAL VARS                                                        //
//                                                                         //
//-------------------------------------------------------------------------*/

const CORE::CString CPhotoboothTaskConsumer::TaskType = "AssetWorkbench.Photobooth";

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

UInt64
NowMs( void )
{
    const UInt64 resolution = MT::PrecisionTimerResolution();
    return 0 == resolution ? 0 : MT::PrecisionTickCount() * 1000 / resolution;
}

void
RunData( CPhotoboothTaskData& data )
{
    if ( data.control->IsCancelled() )
        return;
    if ( CPhotoboothTaskData::KIND_TILE == data.kind )
    {
        const UInt64 start = NowMs();
        data.succeeded = !data.overBlack.IsNULL() &&
                         data.shot->ProcessTile( data.tileIndex, *data.overBlack, data.overWhite.GetPointerAlways(), data.glowPixels, data.problem );
        data.processMs = (UInt32) ( NowMs() - start );
        data.control->NoteTileProcessed();
    }
    else
    {
        data.succeeded = data.shot->Finish( data.control.GetPointerAlways(), data.writeLock );
    }
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CPhotoboothTaskConsumer::CPhotoboothTaskConsumer( void )
    : CORE::CTaskConsumer()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CPhotoboothTaskConsumer::~CPhotoboothTaskConsumer()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CORE::CString
CPhotoboothTaskConsumer::GetType( void ) const
{GUCEF_TRACE;

    return TaskType;
}

/*-------------------------------------------------------------------------*/

bool
CPhotoboothTaskConsumer::OnTaskCycle( CORE::CTaskPtr task )
{GUCEF_TRACE;

    if ( task.IsNULL() )
        return true;
    CPhotoboothTaskData* data = static_cast< CPhotoboothTaskData* >( task->GetTaskData() );
    if ( GUCEF_NULL == data || data->shot.IsNULL() || data->control.IsNULL() )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "CPhotoboothTaskConsumer: There is no photo to work on" );
        return true;
    }
    try
    {
        RunData( *data );
    }
    catch ( const std::exception& e )
    {
        data->succeeded = false;
        data->problem = CORE::CString( "The photo cannot be processed: " ) + e.what();
        GUCEF_EXCEPTION_LOG( CORE::LOGLEVEL_IMPORTANT, "CPhotoboothTaskConsumer: " << data->problem );
    }
    catch ( ... )
    {
        data->succeeded = false;
        data->problem = "The photo cannot be processed";
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, "CPhotoboothTaskConsumer: " << data->problem );
    }
    data->overBlack.Unlink();
    data->overWhite.Unlink();
    return true;
}

/*-------------------------------------------------------------------------*/

void
CPhotoboothTaskConsumer::OnTaskEnded( CORE::CTaskPtr task, bool wasForced )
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
