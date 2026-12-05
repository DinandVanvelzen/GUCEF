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

#ifndef GUCEF_ANIMATION_CIANIMATIONPARALLELEXECUTOR_H
#define GUCEF_ANIMATION_CIANIMATIONPARALLELEXECUTOR_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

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

/**
 *  Fork-join execution of data-parallel work for CAnimationUpdateBatch, with the semantics
 *  of COMPUTE::CCpuParallelFor: Run() executes chunks 0 to chunkCount - 1 of a body, the calling thread takes part,
 *  and it returns when every chunk is done. Chunk boundaries are the caller's: which participant runs a chunk never
 *  changes what the chunk computes.
 *
 *  Implementations: CAnimationSerialExecutor (the calling thread only, the default) and CAnimationTaskPoolExecutor
 *  (dedicated worker tasks of the task manager). An application that uses gucefCOMPUTE adapts CCpuParallelFor in a
 *  few lines of its own.
 */
class GUCEF_ANIMATION_PUBLIC_CPP CIAnimationParallelExecutor
{
    public:

    /** The work of one run, called concurrently from several threads with distinct chunk indices */
    class GUCEF_ANIMATION_PUBLIC_CPP CBody
    {
        public:

        CBody( void );

        virtual ~CBody();

        /**
         *  Executes chunk 'chunkIndex'. 'participantIndex' is below GetMaxParticipantCount() of the executor and unique
         *  among the threads of one run at a time (0 is the calling thread), so a body can keep scratch per participant.
         *  Should not throw; a chunk that throws makes Run() return false, the other chunks still run.
         */
        virtual void ExecuteChunk( UInt32 chunkIndex, UInt32 participantIndex ) = 0;

        private:

        CBody( const CBody& src );              /**< not implemented */
        CBody& operator=( const CBody& src );   /**< not implemented */
    };

    CIAnimationParallelExecutor( void );

    virtual ~CIAnimationParallelExecutor();

    /**
     *  Executes every chunk of the body and returns when all are done; the calling thread participates. Several threads
     *  may run at once on one executor, each with its own body.
     *
     *  @return false when a chunk threw
     */
    virtual bool Run( CBody& body, UInt32 chunkCount ) = 0;

    /** The most threads that take part in one run, the calling thread included; at least 1 */
    virtual UInt32 GetMaxParticipantCount( void ) const = 0;

    private:

    CIAnimationParallelExecutor( const CIAnimationParallelExecutor& src );            /**< not implemented */
    CIAnimationParallelExecutor& operator=( const CIAnimationParallelExecutor& src ); /**< not implemented */
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace ANIMATION */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_ANIMATION_CIANIMATIONPARALLELEXECUTOR_H ? */
