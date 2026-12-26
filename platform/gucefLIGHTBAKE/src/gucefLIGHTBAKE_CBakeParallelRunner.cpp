/*
 *  gucefLIGHTBAKE: GUCEF module providing baked lighting: UV atlas generation, path traced lightmaps, light probes and reflection probes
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

#ifndef GUCEF_CORE_DVOSWRAP_H
#include "DVOSWRAP.h"
#define GUCEF_CORE_DVOSWRAP_H
#endif /* GUCEF_CORE_DVOSWRAP_H ? */

#include "gucefLIGHTBAKE_CBakeWorkerTask.h"
#include "gucefLIGHTBAKE_CBakeParallelRunner.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace LIGHTBAKE {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CBakeParallelRunner::CBakeParallelRunner( void )
{GUCEF_TRACE;
}

/*-------------------------------------------------------------------------*/

UInt32
CBakeParallelRunner::Run( UInt32 itemCount, CIBakeWorkProcessor& processor, UInt32 workerCount, const MT::CTAtomic< bool >* cancelFlag ) const
{GUCEF_TRACE;

    if ( 0 == itemCount )
        return 0;

    UInt32 workers = workerCount;
    if ( 0 == workers )
        workers = (UInt32) CORE::GetLogicalCPUCount();
    if ( workers < 1 )
        workers = 1;
    if ( workers > itemCount )
        workers = itemCount;

    // the run waits for the items that are worked on, never for a task: one that has no thread yet, or whose thread ended by an exception
    // or a stop of the pool, may never get to an end that a future shows
    TBakeWorkSharePtr share( GUCEF_NEW CBakeWorkShare( processor, itemCount, cancelFlag ) );
    typedef CORE::CTSharedPtr< CBakeWorkerTask, MT::CMutex > TWorkerTaskPtr;
    CORE::ThreadPoolPtr pool = CORE::CCoreGlobal::Instance()->GetTaskManager().GetThreadPool();
    if ( workers > 1 && !pool.IsNULL() )
    {
        for ( UInt32 i=0; i<workers; ++i )
        {
            TWorkerTaskPtr task( GUCEF_NEW CBakeWorkerTask( share ) );
            pool->StartTaskWithConsumer( task );
        }
    }

    // the calling thread works as well: it also covers a pool that cannot start the tasks
    share->Work();
    share->Close();
    return share->GetProcessedItemCount();
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace LIGHTBAKE */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
