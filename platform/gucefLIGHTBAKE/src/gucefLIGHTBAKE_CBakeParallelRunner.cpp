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

#ifndef GUCEF_MT_DVMTOSWRAP_H
#include "gucefMT_dvmtoswrap.h"
#define GUCEF_MT_DVMTOSWRAP_H
#endif /* GUCEF_MT_DVMTOSWRAP_H ? */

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

    MT::CTAtomic< UInt32 > nextItem( 0 );
    if ( 0 == itemCount )
        return 0;

    UInt32 workers = workerCount;
    if ( 0 == workers )
        workers = (UInt32) CORE::GetLogicalCPUCount();
    if ( workers < 1 )
        workers = 1;
    if ( workers > itemCount )
        workers = itemCount;

    // the worker tasks share the counter; they are done when the futures are ready
    typedef CORE::CTSharedPtr< CBakeWorkerTask, MT::CMutex > TWorkerTaskPtr;
    GUCEF::vector< CORE::CFutureResult > futures;
    CORE::ThreadPoolPtr pool = CORE::CCoreGlobal::Instance()->GetTaskManager().GetThreadPool();
    if ( workers > 1 && !pool.IsNULL() )
    {
        for ( UInt32 i=0; i<workers; ++i )
        {
            TWorkerTaskPtr task( GUCEF_NEW CBakeWorkerTask( processor, nextItem, itemCount, cancelFlag ) );
            CORE::CFutureResult future = pool->StartTaskWithConsumer( task );
            if ( future.HasAFuture() )
                futures.push_back( future );
        }
    }

    // the calling thread works as well: it also covers a pool that cannot start the tasks
    CBakeWorkerTask local( processor, nextItem, itemCount, cancelFlag );
    local.Work();

    for ( size_t i=0; i<futures.size(); ++i )
    {
        while ( !futures[ i ].IsReady() )
            MT::ThreadDelay( 1 );
    }

    const UInt32 taken = nextItem.Load();
    return taken > itemCount ? itemCount : taken;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace LIGHTBAKE */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
