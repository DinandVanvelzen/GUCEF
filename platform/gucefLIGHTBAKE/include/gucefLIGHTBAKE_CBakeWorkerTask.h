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


#ifndef GUCEF_LIGHTBAKE_CBAKEWORKERTASK_H
#define GUCEF_LIGHTBAKE_CBAKEWORKERTASK_H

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
 *  A task of the thread pool that takes work items from a shared counter until none are left or the
 *  cancel flag is set, and hands each to the processor. One cycle does all of it.
 */
class GUCEF_LIGHTBAKE_PUBLIC_CPP CBakeWorkerTask : public CORE::CTaskConsumer
{
    public:

    CBakeWorkerTask( CIBakeWorkProcessor& processor, MT::CTAtomic< UInt32 >& nextItem, UInt32 itemCount, const MT::CTAtomic< bool >* cancelFlag );

    virtual ~CBakeWorkerTask() GUCEF_VIRTUAL_OVERRIDE;

    virtual CORE::CString GetType( void ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual const CORE::CString& GetClassTypeName( void ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual bool OnTaskCycle( CORE::CTaskPtr task ) GUCEF_VIRTUAL_OVERRIDE;

    virtual void OnTaskEnded( CORE::CTaskPtr task, bool wasForced ) GUCEF_VIRTUAL_OVERRIDE;

    /** Takes items in the calling thread until none are left: the cycle of the task, also used without a pool */
    void Work( void );

    private:

    CBakeWorkerTask( const CBakeWorkerTask& src );
    CBakeWorkerTask& operator=( const CBakeWorkerTask& src );

    CIBakeWorkProcessor* m_processor;
    MT::CTAtomic< UInt32 >* m_nextItem;
    UInt32 m_itemCount;
    const MT::CTAtomic< bool >* m_cancelFlag;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace LIGHTBAKE */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_LIGHTBAKE_CBAKEWORKERTASK_H ? */
