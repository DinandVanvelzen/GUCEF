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

#ifndef GUCEF_COMPUTEBRIDGEPHYSICS_CPHYSICSBRIDGEGLOBAL_H
#define GUCEF_COMPUTEBRIDGEPHYSICS_CPHYSICSBRIDGEGLOBAL_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_MT_CMUTEX_H
#include "gucefMT_CMutex.h"
#define GUCEF_MT_CMUTEX_H
#endif /* GUCEF_MT_CMUTEX_H ? */

#ifndef GUCEF_PHYSICS_CIPHYSICSSTEPACCELERATOR_H
#include "gucefPHYSICS_CIPhysicsStepAccelerator.h"
#define GUCEF_PHYSICS_CIPHYSICSSTEPACCELERATOR_H
#endif /* GUCEF_PHYSICS_CIPHYSICSSTEPACCELERATOR_H ? */

#ifndef GUCEF_COMPUTEBRIDGEPHYSICS_CCOMPUTECPUPHYSICSEXECUTOR_H
#include "computebridgePHYSICS_CComputeCpuPhysicsExecutor.h"
#define GUCEF_COMPUTEBRIDGEPHYSICS_CCOMPUTECPUPHYSICSEXECUTOR_H
#endif /* GUCEF_COMPUTEBRIDGEPHYSICS_CCOMPUTECPUPHYSICSEXECUTOR_H ? */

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
 *  CPU fork-join implementation of PHYSICS::CIPhysicsStepAccelerator using
 *  COMPUTE::CCpuParallelFor and bit-exact PHYSICS.* batch kernels.
 */
class COMPUTEBRIDGEPHYSICS_PUBLIC_CPP CPhysicsCpuStepAccelerator : public PHYSICS::CIPhysicsStepAccelerator
{
    public:

    explicit CPhysicsCpuStepAccelerator( const COMPUTE::TCpuParallelForPtr& parallelFor );
    virtual ~CPhysicsCpuStepAccelerator() GUCEF_VIRTUAL_OVERRIDE;

    virtual const char* GetName( void ) const GUCEF_VIRTUAL_OVERRIDE;
    virtual bool SupportsPipeline( UInt32 pipelineId ) const GUCEF_VIRTUAL_OVERRIDE;
    virtual PHYSICS::TPhysicsResult DispatchBatch( UInt32 kernelId, const void* args, UInt32 count ) GUCEF_VIRTUAL_OVERRIDE;

    COMPUTE::TCpuParallelForPtr GetParallelFor( void ) const { return m_parallelFor; }

    private:

    CPhysicsCpuStepAccelerator( const CPhysicsCpuStepAccelerator& src );
    CPhysicsCpuStepAccelerator& operator=( const CPhysicsCpuStepAccelerator& src );

    COMPUTE::TCpuParallelForPtr m_parallelFor;
};

/*-------------------------------------------------------------------------*/

/**
 *  Module global owning all resources registered by computebridgePHYSICS:
 *  the CPU parallel physics executor, the CPU step accelerator, and the
 *  MULTICORE bit-exact batch providers registered in MATH::CMathBatchDispatcher.
 */
class COMPUTEBRIDGEPHYSICS_PUBLIC_CPP CPhysicsBridgeGlobal
{
    public:

    static CPhysicsBridgeGlobal* Instance( void );
    static void Deinstance( void );

    bool Load( void );
    void Unload( void );
    bool IsLoaded( void ) const;

    UInt32 GetRegisteredProviderCount( void ) const;

    private:

    CPhysicsBridgeGlobal( void );
    ~CPhysicsBridgeGlobal();

    void RegisterMultiCoreProviders( void );

    CPhysicsBridgeGlobal( const CPhysicsBridgeGlobal& src );
    CPhysicsBridgeGlobal& operator=( const CPhysicsBridgeGlobal& src );

    MT::CMutex m_lock;
    CComputeCpuPhysicsExecutor* m_executor;
    CPhysicsCpuStepAccelerator* m_accelerator;
    PHYSICS::CIPhysicsParallelExecutor* m_previousExecutor;
    PHYSICS::CIPhysicsStepAccelerator* m_previousAccelerator;
    UInt32 m_registeredProviders;
    bool m_loaded;
    char m_providerOwner;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace COMPUTEBRIDGEPHYSICS */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_COMPUTEBRIDGEPHYSICS_CPHYSICSBRIDGEGLOBAL_H ? */
