/*
 *  AssetWorkbenchLib: the task consumer of a session job of the workbench tools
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

#ifndef ASSETWORKBENCHLIB_CWORKBENCHSESSIONJOBTASKCONSUMER_H
#define ASSETWORKBENCHLIB_CWORKBENCHSESSIONJOBTASKCONSUMER_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CTASKCONSUMER_H
#include "gucefCORE_CTaskConsumer.h"
#define GUCEF_CORE_CTASKCONSUMER_H
#endif /* GUCEF_CORE_CTASKCONSUMER_H ? */

#ifndef GUCEF_CORE_CFUTURERESULT_H
#include "gucefCORE_CFutureResult.h"
#define GUCEF_CORE_CFUTURERESULT_H
#endif /* GUCEF_CORE_CFUTURERESULT_H ? */

#ifndef ASSETWORKBENCHLIB_CWORKBENCHTOOLRUNTIME_H
#include "AssetWorkbenchLib_CWorkbenchToolRuntime.h"
#define ASSETWORKBENCHLIB_CWORKBENCHTOOLRUNTIME_H
#endif /* ASSETWORKBENCHLIB_CWORKBENCHTOOLRUNTIME_H ? */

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
 *  Carries out a session job of the workbench tools (asset_open, rig_edit with automatic weights) as a run of the job scheduler
 *  of the asset tools:
 *
 *  - OnTaskStart() posts the turns of the tool call to the inbox of the main thread (a CWorkbenchToolCommand with the future
 *    of the job as its completion target); the main thread runs the tool, turn after turn, until it is done;
 *  - every cycle reports the progress the main thread left in CWorkbenchSessionJobTable into the run, and ends when the future
 *    is ready: the tool result is kept in the table for the job bridge, a tool error is named as the failure of the run
 *    ("assetjob!<code>:<message>", which the job tools show as a failed job);
 *  - a cancellation of the run asks the future to cancel (the main thread then stops the work, automatic weights are not
 *    committed) and returns false: the delegator ends the task CANCELLED and the run CANCELLED;
 *  - a cancellation that comes after the main thread has carried the work out cannot take it back. OnTaskEnding() therefore
 *    waits for the main thread's answer before the run ends: when the work was done, the run says so
 *    (CAssetToolJobTaskConsumer::CompletedReference) and the job is shown completed with its result, so the report and
 *    the document agree.
 */
class ASSETWORKBENCHLIB_PUBLIC_CPP CWorkbenchSessionJobTaskConsumer : public CORE::CTaskConsumer
{
    public:

    /** For the factory template only: a task without a runtime fails at its start */
    CWorkbenchSessionJobTaskConsumer( void );

    CWorkbenchSessionJobTaskConsumer( const CWorkbenchToolRuntimePtr& runtime, const CORE::CString& taskTypeName );

    virtual ~CWorkbenchSessionJobTaskConsumer() GUCEF_VIRTUAL_OVERRIDE;

    virtual CORE::CString GetType( void ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual bool OnTaskStart( CORE::CTaskPtr task ) GUCEF_VIRTUAL_OVERRIDE;

    virtual bool OnTaskCycle( CORE::CTaskPtr task ) GUCEF_VIRTUAL_OVERRIDE;

    virtual void OnTaskEnding( CORE::CTaskPtr task, bool willBeForced ) GUCEF_VIRTUAL_OVERRIDE;

    virtual void OnTaskEnded( CORE::CTaskPtr task, bool wasForced ) GUCEF_VIRTUAL_OVERRIDE;

    virtual const CORE::CString& GetClassTypeName( void ) const GUCEF_VIRTUAL_OVERRIDE;

    private:

    CWorkbenchSessionJobTaskConsumer( const CWorkbenchSessionJobTaskConsumer& src );
    CWorkbenchSessionJobTaskConsumer& operator=( const CWorkbenchSessionJobTaskConsumer& src );

    /** Asks the work on the main thread to stop, once */
    void CancelWork( void );

    void ReportProgress( void );

    CWorkbenchToolRuntimePtr m_runtime;
    CORE::CString m_taskTypeName;
    CORE::CString m_kind;
    CORE::CString m_resultKey;
    CORE::CFutureResult m_future;
    bool m_cancelSent;
    bool m_ended;
    UInt64 m_lastDone;
    UInt64 m_lastTotal;
    CORE::CString m_lastNote;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETWORKBENCH */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* ASSETWORKBENCHLIB_CWORKBENCHSESSIONJOBTASKCONSUMER_H ? */
