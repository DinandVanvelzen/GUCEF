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

#ifndef GUCEF_PHYSICS_CIPHYSICSPARALLELEXECUTOR_H
#define GUCEF_PHYSICS_CIPHYSICSPARALLELEXECUTOR_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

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

/**
 *  Fork-join parallel executor interface for physics stages (design §8.2).
 *  Semantics match COMPUTE::CCpuParallelFor: the calling thread participates in executing
 *  chunks, Run() returns only after every chunk has completed, and participantIndex
 *  uniquely identifies each participant's scratch arena in [0, GetMaxParticipantCount()).
 */
class GUCEF_PHYSICS_PUBLIC_CPP CIPhysicsParallelExecutor
{
    public:

    /** Work unit invoked concurrently across participants with distinct chunk indices */
    class GUCEF_PHYSICS_PUBLIC_CPP CBody
    {
        public:

        CBody( void ) {}
        virtual ~CBody() {}

        /** Executes chunk 'chunkIndex'. 'participantIndex' addresses per-participant scratch. Must not throw. */
        virtual void ExecuteChunk( UInt32 chunkIndex, UInt32 participantIndex ) = 0;

        private:

        CBody( const CBody& src );
        CBody& operator=( const CBody& src );
    };

    virtual ~CIPhysicsParallelExecutor() {}

    /** Executes chunks [0, chunkCount) and returns when all are complete; calling thread participates */
    virtual TPhysicsResult Run( CBody& body, UInt32 chunkCount ) = 0;

    /** Maximum number of concurrent participants, calling thread included (always >= 1) */
    virtual UInt32 GetMaxParticipantCount( void ) const = 0;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace PHYSICS */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_PHYSICS_CIPHYSICSPARALLELEXECUTOR_H ? */
