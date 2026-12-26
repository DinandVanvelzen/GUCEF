/*
 *  gucefPHYSICS: GUCEF module providing rigid-body physics simulation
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

#ifndef GUCEF_PHYSICS_CPHYSICSWORKERTASKCONSUMER_H
#define GUCEF_PHYSICS_CPHYSICSWORKERTASKCONSUMER_H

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

#ifndef GUCEF_PHYSICS_MACROS_H
#include "gucefPHYSICS_macros.h"
#define GUCEF_PHYSICS_MACROS_H
#endif /* GUCEF_PHYSICS_MACROS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace PHYSICS {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

class CPhysicsTaskPoolExecutor;

/**
 *  Dedicated worker task hosted on the CORE thread pool "PhysicsWorkers" for CPhysicsTaskPoolExecutor.
 *  Its single task cycle executes the executor's worker loop until stopped or deactivated by the pool.
 */
class GUCEF_PHYSICS_PUBLIC_CPP CPhysicsWorkerTaskConsumer : public CORE::CTaskConsumer
{
    public:

    static const CORE::CString TaskType;    /**< "GUCEF::PHYSICS::CPhysicsWorkerTaskConsumer" */

    CPhysicsWorkerTaskConsumer( CPhysicsTaskPoolExecutor* executor, UInt32 workerIndex );
    virtual ~CPhysicsWorkerTaskConsumer() GUCEF_VIRTUAL_OVERRIDE;

    UInt32 GetWorkerIndex( void ) const;

    /** True from the moment the worker is scheduled until its loop exits */
    bool IsLoopRunning( void ) const;

    /** Requests the loop to exit after finishing the current chunk */
    void RequestStop( void );

    bool IsStopRequested( void ) const;

    /** True when this worker's loop is currently executing on threadId */
    bool IsRunningOn( TThreadId threadId ) const;

    virtual CORE::CString GetType( void ) const GUCEF_VIRTUAL_OVERRIDE;
    virtual const CORE::CString& GetClassTypeName( void ) const GUCEF_VIRTUAL_OVERRIDE;
    virtual bool OnTaskCycle( CORE::CTaskPtr task ) GUCEF_VIRTUAL_OVERRIDE;
    virtual void OnTaskEnded( CORE::CTaskPtr task, bool wasForced ) GUCEF_VIRTUAL_OVERRIDE;

    private:

    friend class CPhysicsTaskPoolExecutor;

    void SetLoopRunning( bool running );

    CPhysicsWorkerTaskConsumer( const CPhysicsWorkerTaskConsumer& src );
    CPhysicsWorkerTaskConsumer& operator=( const CPhysicsWorkerTaskConsumer& src );

    private:

    CPhysicsTaskPoolExecutor* m_executor;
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

}  /* namespace PHYSICS */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_PHYSICS_CPHYSICSWORKERTASKCONSUMER_H ? */
