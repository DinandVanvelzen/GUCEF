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

#ifndef GUCEF_PHYSICS_CIPHYSICSSTEPACCELERATOR_H
#define GUCEF_PHYSICS_CIPHYSICSSTEPACCELERATOR_H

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
//      TYPES                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

/** Pipeline flags supported by a physics step accelerator */
enum EPhysicsAcceleratorPipeline
{
    PHYSICSPIPELINE_NONE        = 0      ,
    PHYSICSPIPELINE_INTEGRATION = 1 << 0 ,
    PHYSICSPIPELINE_INERTIA     = 1 << 1 ,
    PHYSICSPIPELINE_BOUNDS      = 1 << 2 ,
    PHYSICSPIPELINE_NARROWPHASE = 1 << 3 ,
    PHYSICSPIPELINE_ALL         = 0x0FU
};
typedef UInt32 TPhysicsAcceleratorPipelines;

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  Optional accelerator interface installed by bridge plugins such as computebridgePHYSICS
 *  to offload large physics batch stages (integration, inertia updates, bounds updates,
 *  and batched narrowphase pairs) onto multi-core CPU or GPU compute pipelines.
 *  gucefPHYSICS itself has zero dependency on gucefCOMPUTE.
 */
class GUCEF_PHYSICS_PUBLIC_CPP CIPhysicsStepAccelerator
{
    public:

    virtual ~CIPhysicsStepAccelerator() {}

    /** Human-readable name of this accelerator (static lifetime recommended) */
    virtual const char* GetName( void ) const = 0;

    /** True when this accelerator handles the specified EPhysicsAcceleratorPipeline bit */
    virtual bool SupportsPipeline( UInt32 pipelineId ) const = 0;

    /** Dispatches a registered PHYSICS.* batch kernel by id (320..383) with its POD args struct */
    virtual TPhysicsResult DispatchBatch( UInt32 kernelId, const void* args, UInt32 count ) = 0;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace PHYSICS */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_PHYSICS_CIPHYSICSSTEPACCELERATOR_H ? */
