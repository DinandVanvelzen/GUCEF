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

#ifndef GUCEF_PHYSICS_CPHYSICSSERIALEXECUTOR_H
#define GUCEF_PHYSICS_CPHYSICSSERIALEXECUTOR_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_PHYSICS_CIPHYSICSPARALLELEXECUTOR_H
#include "gucefPHYSICS_CIPhysicsParallelExecutor.h"
#define GUCEF_PHYSICS_CIPHYSICSPARALLELEXECUTOR_H
#endif /* GUCEF_PHYSICS_CIPHYSICSPARALLELEXECUTOR_H ? */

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
 *  Single-threaded physics executor: runs every chunk sequentially in index order on the calling thread
 *  with participantIndex = 0. Module default executor and reference for determinism tests.
 */
class GUCEF_PHYSICS_PUBLIC_CPP CPhysicsSerialExecutor : public CIPhysicsParallelExecutor
{
    public:

    CPhysicsSerialExecutor( void );
    virtual ~CPhysicsSerialExecutor() GUCEF_VIRTUAL_OVERRIDE;

    virtual TPhysicsResult Run( CBody& body, UInt32 chunkCount ) GUCEF_VIRTUAL_OVERRIDE;
    virtual UInt32 GetMaxParticipantCount( void ) const GUCEF_VIRTUAL_OVERRIDE;

    private:

    CPhysicsSerialExecutor( const CPhysicsSerialExecutor& src );
    CPhysicsSerialExecutor& operator=( const CPhysicsSerialExecutor& src );
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace PHYSICS */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_PHYSICS_CPHYSICSSERIALEXECUTOR_H ? */
