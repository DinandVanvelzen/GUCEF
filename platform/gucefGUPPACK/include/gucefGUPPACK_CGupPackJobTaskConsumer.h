/*
 *  gucefGUPPACK: GUCEF library for the guppack asset package format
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

#ifndef GUCEF_GUPPACK_CGUPPACKJOBTASKCONSUMER_H
#define GUCEF_GUPPACK_CGUPPACKJOBTASKCONSUMER_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CTASKCONSUMER_H
#include "gucefCORE_CTaskConsumer.h"
#define GUCEF_CORE_CTASKCONSUMER_H
#endif /* GUCEF_CORE_CTASKCONSUMER_H ? */

#ifndef GUCEF_GUPPACK_IGUPPACKJOB_H
#include "gucefGUPPACK_IGupPackJob.h"
#define GUCEF_GUPPACK_IGUPPACKJOB_H
#endif /* GUCEF_GUPPACK_IGUPPACKJOB_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace GUPPACK {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  The task consumer that runs the asynchronous updates of the library (the application of a delta, a compaction) on a
 *  thread of the task manager of gucefCORE, so that the library has no thread of its own for them. The task data is a
 *  CGupPackJobData. The factory is registered when the global systems of the library are made.
 */
class GUCEF_GUPPACK_EXPORT_CPP CGupPackJobTaskConsumer : public CORE::CTaskConsumer
{
    public:

    static const CORE::CString TaskType;    /**< "gucefGUPPACK::Job" */

    /** queues the job as a task and gives the future that ends when the job did; a future without a future when the task could not be queued */
    static CORE::CFutureResult Queue( const TGupPackJobPtr& job );

    /** registers and unregisters the factory of the consumers with the task manager; called by the global systems of the library */
    static void RegisterFactory( void );
    static void UnregisterFactory( void );

    CGupPackJobTaskConsumer( void );

    virtual ~CGupPackJobTaskConsumer() GUCEF_VIRTUAL_OVERRIDE;

    virtual bool OnTaskStart( CORE::CTaskPtr task ) GUCEF_VIRTUAL_OVERRIDE;

    virtual bool OnTaskCycle( CORE::CTaskPtr task ) GUCEF_VIRTUAL_OVERRIDE;

    virtual void OnTaskEnded( CORE::CTaskPtr task ,
                              bool wasForced      ) GUCEF_VIRTUAL_OVERRIDE;

    virtual CORE::CString GetType( void ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual const CORE::CString& GetClassTypeName( void ) const GUCEF_VIRTUAL_OVERRIDE;

    private:

    CGupPackJobTaskConsumer( const CGupPackJobTaskConsumer& src );
    CGupPackJobTaskConsumer& operator=( const CGupPackJobTaskConsumer& src );
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace GUPPACK */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_GUPPACK_CGUPPACKJOBTASKCONSUMER_H ? */
