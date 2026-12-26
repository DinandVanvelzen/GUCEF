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


#ifndef GUCEF_LIGHTBAKE_CBAKEWORKSHARE_H
#define GUCEF_LIGHTBAKE_CBAKEWORKSHARE_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_MT_CTATOMIC_H
#include "gucefMT_CTAtomic.h"
#define GUCEF_MT_CTATOMIC_H
#endif /* GUCEF_MT_CTATOMIC_H ? */

#ifndef GUCEF_MT_CMUTEX_H
#include "gucefMT_CMutex.h"
#define GUCEF_MT_CMUTEX_H
#endif /* GUCEF_MT_CMUTEX_H ? */

#ifndef GUCEF_CORE_CTSHAREDPTR_H
#include "CTSharedPtr.h"
#define GUCEF_CORE_CTSHAREDPTR_H
#endif /* GUCEF_CORE_CTSHAREDPTR_H ? */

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
 *  The items of one parallel run, shared by the thread that asked for it and the tasks that help. A task that gets a thread
 *  after the run was closed finds no work and does not touch the processor, so the run never waits for a task that is still queued.
 */
class GUCEF_LIGHTBAKE_PUBLIC_CPP CBakeWorkShare
{
    public:

    CBakeWorkShare( CIBakeWorkProcessor& processor, UInt32 itemCount, const MT::CTAtomic< bool >* cancelFlag );

    ~CBakeWorkShare();

    /** Takes items until none are left, the cancel flag is set or the run is closed. An exception of an item is logged and ends that item only */
    void Work( void );

    /** Ends the run: keeps out who comes later and returns when nobody works on an item. The processor may go after it */
    void Close( void );

    /** The number of items that were processed to their end */
    UInt32 GetProcessedItemCount( void ) const;

    private:

    CBakeWorkShare( const CBakeWorkShare& src );
    CBakeWorkShare& operator=( const CBakeWorkShare& src );

    bool Enter( void );
    void Leave( void );

    CIBakeWorkProcessor* m_processor;
    MT::CTAtomic< UInt32 > m_nextItem;
    MT::CTAtomic< UInt32 > m_processedItemCount;
    UInt32 m_itemCount;
    const MT::CTAtomic< bool >* m_cancelFlag;
    UInt32 m_workerCount;       /**< who is inside Work(), guarded by the lock */
    bool m_isClosed;            /**< guarded by the lock */
    MT::CMutex m_lock;
};

/*-------------------------------------------------------------------------*/

typedef CORE::CTSharedPtr< CBakeWorkShare, MT::CMutex > TBakeWorkSharePtr;

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace LIGHTBAKE */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_LIGHTBAKE_CBAKEWORKSHARE_H ? */
