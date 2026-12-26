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

#ifndef GUCEF_PHYSICS_CPHYSICSGLOBAL_H
#define GUCEF_PHYSICS_CPHYSICSGLOBAL_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_MT_CTATOMIC_H
#include "gucefMT_CTAtomic.h"
#define GUCEF_MT_CTATOMIC_H
#endif /* GUCEF_MT_CTATOMIC_H ? */

#ifndef GUCEF_PHYSICS_CPHYSICSSERIALEXECUTOR_H
#include "gucefPHYSICS_CPhysicsSerialExecutor.h"
#define GUCEF_PHYSICS_CPHYSICSSERIALEXECUTOR_H
#endif /* GUCEF_PHYSICS_CPHYSICSSERIALEXECUTOR_H ? */

#ifndef GUCEF_PHYSICS_CPHYSICSBACKENDREGISTRY_H
#include "gucefPHYSICS_CPhysicsBackendRegistry.h"
#define GUCEF_PHYSICS_CPHYSICSBACKENDREGISTRY_H
#endif /* GUCEF_PHYSICS_CPHYSICSBACKENDREGISTRY_H ? */

#ifndef GUCEF_PHYSICS_CIPHYSICSSTEPACCELERATOR_H
#include "gucefPHYSICS_CIPhysicsStepAccelerator.h"
#define GUCEF_PHYSICS_CIPHYSICSSTEPACCELERATOR_H
#endif /* GUCEF_PHYSICS_CIPHYSICSSTEPACCELERATOR_H ? */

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

class CModule;

/**
 *  Singular singleton owning all global gucefPHYSICS systems (design §3.6).
 *  Instance() initializes CORE::CCoreGlobal, MATH::CMathGlobal and GEOMETRY::CGeometryGlobal
 *  first, then registers CPhysicsEvents and initializes the built-in serial default executor.
 */
class GUCEF_PHYSICS_PUBLIC_CPP CPhysicsGlobal
{
    public:

    /**
     *  Returns the module global instance, creating it thread-safely on first use.
     *  After initialisation completes, every call is a single acquire load.
     */
    static CPhysicsGlobal* Instance( void );

    /**
     *  Returns the currently installed default parallel executor (never NULL; defaults to
     *  the built-in CPhysicsSerialExecutor owned by this global).
     */
    CIPhysicsParallelExecutor& GetDefaultExecutor( void );

    /**
     *  Installs a custom default parallel executor, or restores the built-in serial executor
     *  when NULL is passed. Returns the previously installed executor.
     */
    CIPhysicsParallelExecutor* SetDefaultExecutor( CIPhysicsParallelExecutor* executor );

    /** True when CPhysicsEvents::RegisterEvents() has run */
    bool AreEventsRegistered( void ) const;

    /** Returns the global registry of physics backends (auto-contains "builtin") */
    CPhysicsBackendRegistry& GetBackendRegistry( void );
    const CPhysicsBackendRegistry& GetBackendRegistry( void ) const;

    /** Optional step accelerator installed by bridge plugins such as computebridgePHYSICS */
    CIPhysicsStepAccelerator* GetStepAccelerator( void ) const;
    CIPhysicsStepAccelerator* SetStepAccelerator( CIPhysicsStepAccelerator* accelerator );

    private:

    friend class CModule;

    static void Deinstance( void );
    static CPhysicsGlobal* CreateInstance( void );

    CPhysicsGlobal( void );
    ~CPhysicsGlobal();

    void Initialize( void );

    CPhysicsGlobal( const CPhysicsGlobal& src );
    CPhysicsGlobal& operator=( const CPhysicsGlobal& src );

    private:

    CPhysicsSerialExecutor m_serialExecutor;
    MT::CTAtomic< CIPhysicsParallelExecutor* > m_defaultExecutor;
    MT::CTAtomic< CIPhysicsStepAccelerator* > m_stepAccelerator;
    CPhysicsBackendRegistry m_backendRegistry;
    bool m_eventsRegistered;
    char m_batchKernelOwner;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace PHYSICS */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_PHYSICS_CPHYSICSGLOBAL_H ? */
