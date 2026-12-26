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


#ifndef GUCEF_LIGHTBAKE_CBAKEPARALLELRUNNER_H
#define GUCEF_LIGHTBAKE_CBAKEPARALLELRUNNER_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_MT_CTATOMIC_H
#include "gucefMT_CTAtomic.h"
#define GUCEF_MT_CTATOMIC_H
#endif /* GUCEF_MT_CTATOMIC_H ? */

#ifndef GUCEF_LIGHTBAKE_CIBAKEWORKPROCESSOR_H
#include "gucefLIGHTBAKE_CIBakeWorkProcessor.h"
#define GUCEF_LIGHTBAKE_CIBAKEWORKPROCESSOR_H
#endif /* GUCEF_LIGHTBAKE_CIBAKEWORKPROCESSOR_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace LIGHTBAKE {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  Runs work items on the thread pool of the task manager: it starts a number of worker tasks that share
 *  the items, works on them in the calling thread as well, and returns when all items are done. Without a usable pool, or with one
 *  whose threads are all busy, the items run on the calling thread, so a task of the pool can call it.
 */
class GUCEF_LIGHTBAKE_PUBLIC_CPP CBakeParallelRunner
{
    public:

    CBakeParallelRunner( void );

    /**
     *  Processes the items 0 ... itemCount - 1 with 'workerCount' tasks (0: one per logical CPU). A set cancel flag
     *  stops the taking of new items. Returns the number of items that were processed: an item that throws is logged and does not count.
     */
    UInt32 Run( UInt32 itemCount, CIBakeWorkProcessor& processor, UInt32 workerCount, const MT::CTAtomic< bool >* cancelFlag ) const;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace LIGHTBAKE */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_LIGHTBAKE_CBAKEPARALLELRUNNER_H ? */
