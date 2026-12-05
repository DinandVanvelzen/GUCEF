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

#ifndef ASSETWORKBENCHLIB_CWORKBENCHCHANGESETTASKCONSUMER_H
#define ASSETWORKBENCHLIB_CWORKBENCHCHANGESETTASKCONSUMER_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CTASKCONSUMER_H
#include "gucefCORE_CTaskConsumer.h"
#define GUCEF_CORE_CTASKCONSUMER_H
#endif /* GUCEF_CORE_CTASKCONSUMER_H ? */

#ifndef GUCEF_CORE_CTFACTORY_H
#include "CTFactory.h"
#define GUCEF_CORE_CTFACTORY_H
#endif /* GUCEF_CORE_CTFACTORY_H ? */

#ifndef ASSETWORKBENCHLIB_CWORKBENCHCHANGESETTASKDATA_H
#include "AssetWorkbenchLib_CWorkbenchChangeSetTaskData.h"
#define ASSETWORKBENCHLIB_CWORKBENCHCHANGESETTASKDATA_H
#endif /* ASSETWORKBENCHLIB_CWORKBENCHCHANGESETTASKDATA_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETWORKBENCH {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  Runs the CWorkbenchChangeSetTaskData of the Async forms of CWorkbenchChangeSet: the synchronous form of the work on this
 *  thread, which asks the service while the thread of the interface goes on. What came of it is in the task data; the change set
 *  and the service are let go when the work is done.
 */
class ASSETWORKBENCHLIB_PUBLIC_CPP CWorkbenchChangeSetTaskConsumer : public CORE::CTaskConsumer
{
    public:

    static const CORE::CString TaskType;

    CWorkbenchChangeSetTaskConsumer( void );

    virtual ~CWorkbenchChangeSetTaskConsumer() GUCEF_VIRTUAL_OVERRIDE;

    virtual bool OnTaskCycle( CORE::CTaskPtr task ) GUCEF_VIRTUAL_OVERRIDE;

    virtual void OnTaskEnded( CORE::CTaskPtr task, bool wasForced ) GUCEF_VIRTUAL_OVERRIDE;

    virtual CORE::CString GetType( void ) const GUCEF_VIRTUAL_OVERRIDE;

    /** The factory is registered with the task manager while any user holds it */
    static void AcquireFactory( void );
    static void ReleaseFactory( void );

    private:

    CWorkbenchChangeSetTaskConsumer( const CWorkbenchChangeSetTaskConsumer& src );
    CWorkbenchChangeSetTaskConsumer& operator=( const CWorkbenchChangeSetTaskConsumer& src );

    static void Run( CWorkbenchChangeSetTaskData& data );
};

typedef CORE::CTFactory< CORE::CTaskConsumer, CWorkbenchChangeSetTaskConsumer, MT::CMutex > TWorkbenchChangeSetTaskConsumerFactory;

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETWORKBENCH */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* ASSETWORKBENCHLIB_CWORKBENCHCHANGESETTASKCONSUMER_H ? */
