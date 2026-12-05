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

#ifndef GUCEF_ANIMATION_CANIMATIONSERIALEXECUTOR_H
#define GUCEF_ANIMATION_CANIMATIONSERIALEXECUTOR_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_ANIMATION_CIANIMATIONPARALLELEXECUTOR_H
#include "gucefANIMATION_CIAnimationParallelExecutor.h"
#define GUCEF_ANIMATION_CIANIMATIONPARALLELEXECUTOR_H
#endif /* GUCEF_ANIMATION_CIANIMATIONPARALLELEXECUTOR_H ? */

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

/**
 *  The executor that runs every chunk on the calling thread, in chunk order: the default of batches, the one for
 *  targets without threads and the reference in tests. Stateless, so one instance serves any number of threads.
 */
class GUCEF_ANIMATION_PUBLIC_CPP CAnimationSerialExecutor : public CIAnimationParallelExecutor
{
    public:

    CAnimationSerialExecutor( void );

    virtual ~CAnimationSerialExecutor() GUCEF_VIRTUAL_OVERRIDE;

    virtual bool Run( CBody& body, UInt32 chunkCount ) GUCEF_VIRTUAL_OVERRIDE;

    /** 1 */
    virtual UInt32 GetMaxParticipantCount( void ) const GUCEF_VIRTUAL_OVERRIDE;

    private:

    CAnimationSerialExecutor( const CAnimationSerialExecutor& src );            /**< not implemented */
    CAnimationSerialExecutor& operator=( const CAnimationSerialExecutor& src ); /**< not implemented */
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace ANIMATION */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_ANIMATION_CANIMATIONSERIALEXECUTOR_H ? */
