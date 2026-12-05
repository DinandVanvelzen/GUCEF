/*
 *  AssetWorkbenchLib: the task that runs a held or confirmed tool call again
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

#ifndef ASSETWORKBENCHLIB_CWORKBENCHAGENTRESUMETASKCONSUMER_H
#define ASSETWORKBENCHLIB_CWORKBENCHAGENTRESUMETASKCONSUMER_H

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

#ifndef ASSETWORKBENCHLIB_MACROS_H
#include "AssetWorkbenchLib_macros.h"
#define ASSETWORKBENCHLIB_MACROS_H
#endif /* ASSETWORKBENCHLIB_MACROS_H ? */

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
 *  Runs the handler of a tool call once more, from its CMcpOperationTaskData, and ends. The task of the server that ran the call
 *  first waits for the completion of the request context, so this one does not: a handler that answers DEFERRED again (a held
 *  call that now asks for a confirmation) leaves the thread free for the run that follows the answer.
 */
class ASSETWORKBENCHLIB_PUBLIC_CPP CWorkbenchAgentResumeTaskConsumer : public CORE::CTaskConsumer
{
    public:

    static const CORE::CString TaskType;

    CWorkbenchAgentResumeTaskConsumer( void );

    virtual ~CWorkbenchAgentResumeTaskConsumer() GUCEF_VIRTUAL_OVERRIDE;

    virtual bool OnTaskCycle( CORE::CTaskPtr task ) GUCEF_VIRTUAL_OVERRIDE;

    virtual void OnTaskEnded( CORE::CTaskPtr task, bool wasForced ) GUCEF_VIRTUAL_OVERRIDE;

    virtual CORE::CString GetType( void ) const GUCEF_VIRTUAL_OVERRIDE;

    /** The factory is registered with the task manager while any user holds it */
    static void AcquireFactory( void );
    static void ReleaseFactory( void );

    private:

    CWorkbenchAgentResumeTaskConsumer( const CWorkbenchAgentResumeTaskConsumer& src );
    CWorkbenchAgentResumeTaskConsumer& operator=( const CWorkbenchAgentResumeTaskConsumer& src );
};

typedef CORE::CTFactory< CORE::CTaskConsumer, CWorkbenchAgentResumeTaskConsumer, MT::CMutex > TWorkbenchAgentResumeTaskConsumerFactory;

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETWORKBENCH */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* ASSETWORKBENCHLIB_CWORKBENCHAGENTRESUMETASKCONSUMER_H ? */
