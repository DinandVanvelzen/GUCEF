/*
 *  gucefANIMATION: GUCEF module providing skeletal animation: skeletons, poses, clips and retargeting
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

#ifndef GUCEF_ANIMATION_CANIMATIONWORKERTASKCONSUMER_H
#define GUCEF_ANIMATION_CANIMATIONWORKERTASKCONSUMER_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_MT_CTATOMIC_H
#include "gucefMT_CTAtomic.h"
#define GUCEF_MT_CTATOMIC_H
#endif /* GUCEF_MT_CTATOMIC_H ? */

#ifndef GUCEF_CORE_CTASKCONSUMER_H
#include "gucefCORE_CTaskConsumer.h"
#define GUCEF_CORE_CTASKCONSUMER_H
#endif /* GUCEF_CORE_CTASKCONSUMER_H ? */

#ifndef GUCEF_ANIMATION_MACROS_H
#include "gucefANIMATION_macros.h"
#define GUCEF_ANIMATION_MACROS_H
#endif /* GUCEF_ANIMATION_MACROS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ANIMATION {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

class CAnimationTaskPoolExecutor;

/**
 *  A worker of CAnimationTaskPoolExecutor: a dedicated task of the task manager whose one cycle runs the worker loop
 *  of the executor until the executor stops it or its thread pool asks the task to end (application shutdown). The
 *  loop waits for runs and helps with their chunks. Created and owned by the executor, which starts it with
 *  StartTaskWithConsumer(); it is never made by a factory because it needs its executor.
 */
class GUCEF_ANIMATION_PUBLIC_CPP CAnimationWorkerTaskConsumer : public CORE::CTaskConsumer
{
    public:

    static const CORE::CString TaskType;    /**< "AnimationWorker" */

    CAnimationWorkerTaskConsumer( CAnimationTaskPoolExecutor* executor, UInt32 workerIndex );

    virtual ~CAnimationWorkerTaskConsumer() GUCEF_VIRTUAL_OVERRIDE;

    UInt32 GetWorkerIndex( void ) const;

    /** True from the start of the task until its loop ended */
    bool IsLoopRunning( void ) const;

    /** Asks the loop to end after the chunks it works on */
    void RequestStop( void );

    bool IsStopRequested( void ) const;

    /** True when the loop of this worker runs on the given thread */
    bool IsRunningOn( TThreadId threadId ) const;

    virtual CORE::CString GetType( void ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual const CORE::CString& GetClassTypeName( void ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual bool OnTaskCycle( CORE::CTaskPtr task ) GUCEF_VIRTUAL_OVERRIDE;

    virtual void OnTaskEnded( CORE::CTaskPtr task, bool wasForced ) GUCEF_VIRTUAL_OVERRIDE;

    private:

    friend class CAnimationTaskPoolExecutor;

    void SetLoopRunning( bool running );

    CAnimationWorkerTaskConsumer( const CAnimationWorkerTaskConsumer& src );            /**< not implemented */
    CAnimationWorkerTaskConsumer& operator=( const CAnimationWorkerTaskConsumer& src ); /**< not implemented */

    private:

    CAnimationTaskPoolExecutor* m_executor;
    UInt32 m_workerIndex;
    MT::CTAtomic< UInt32 > m_loopRunning;
    MT::CTAtomic< UInt32 > m_stopRequested;
    MT::CTAtomic< TThreadId > m_threadId;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace ANIMATION */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_ANIMATION_CANIMATIONWORKERTASKCONSUMER_H ? */
