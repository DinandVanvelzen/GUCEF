/*
 *  computebridgePHYSICS: GUCEF compute bridge plugin for gucefPHYSICS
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

#ifndef GUCEF_COMPUTEBRIDGEPHYSICS_CCOMPUTECPUPHYSICSEXECUTOR_H
#define GUCEF_COMPUTEBRIDGEPHYSICS_CCOMPUTECPUPHYSICSEXECUTOR_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_PHYSICS_CIPHYSICSPARALLELEXECUTOR_H
#include "gucefPHYSICS_CIPhysicsParallelExecutor.h"
#define GUCEF_PHYSICS_CIPHYSICSPARALLELEXECUTOR_H
#endif /* GUCEF_PHYSICS_CIPHYSICSPARALLELEXECUTOR_H ? */

#ifndef GUCEF_COMPUTE_CCPUPARALLELFOR_H
#include "gucefCOMPUTE_CCpuParallelFor.h"
#define GUCEF_COMPUTE_CCPUPARALLELFOR_H
#endif /* GUCEF_COMPUTE_CCPUPARALLELFOR_H ? */

#ifndef GUCEF_COMPUTEBRIDGEPHYSICS_MACROS_H
#include "computebridgePHYSICS_macros.h"
#define GUCEF_COMPUTEBRIDGEPHYSICS_MACROS_H
#endif /* GUCEF_COMPUTEBRIDGEPHYSICS_MACROS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace COMPUTEBRIDGEPHYSICS {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  Adapts COMPUTE::CCpuParallelFor to PHYSICS::CIPhysicsParallelExecutor so
 *  gucefPHYSICS shares the unified ComputeCpu worker pool with zero module coupling.
 */
class COMPUTEBRIDGEPHYSICS_PUBLIC_CPP CComputeCpuPhysicsExecutor : public PHYSICS::CIPhysicsParallelExecutor
{
    public:

    explicit CComputeCpuPhysicsExecutor( const COMPUTE::TCpuParallelForPtr& parallelFor );
    virtual ~CComputeCpuPhysicsExecutor() GUCEF_VIRTUAL_OVERRIDE;

    virtual PHYSICS::TPhysicsResult Run( CBody& body, UInt32 chunkCount ) GUCEF_VIRTUAL_OVERRIDE;
    virtual UInt32 GetMaxParticipantCount( void ) const GUCEF_VIRTUAL_OVERRIDE;

    private:

    CComputeCpuPhysicsExecutor( const CComputeCpuPhysicsExecutor& src );
    CComputeCpuPhysicsExecutor& operator=( const CComputeCpuPhysicsExecutor& src );

    COMPUTE::TCpuParallelForPtr m_parallelFor;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace COMPUTEBRIDGEPHYSICS */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_COMPUTEBRIDGEPHYSICS_CCOMPUTECPUPHYSICSEXECUTOR_H ? */
