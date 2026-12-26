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

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_MT_DVMTOSWRAP_H
#include "gucefMT_dvmtoswrap.h"
#define GUCEF_MT_DVMTOSWRAP_H
#endif /* GUCEF_MT_DVMTOSWRAP_H ? */

#ifndef GUCEF_CORE_CCOREGLOBAL_H
#include "gucefCORE_CCoreGlobal.h"
#define GUCEF_CORE_CCOREGLOBAL_H
#endif /* GUCEF_CORE_CCOREGLOBAL_H ? */

#ifndef GUCEF_MATH_CMATHGLOBAL_H
#include "gucefMATH_CMathGlobal.h"
#define GUCEF_MATH_CMATHGLOBAL_H
#endif /* GUCEF_MATH_CMATHGLOBAL_H ? */

#ifndef GUCEF_GEOMETRY_CGEOMETRYGLOBAL_H
#include "gucefGEOMETRY_CGeometryGlobal.h"
#define GUCEF_GEOMETRY_CGEOMETRYGLOBAL_H
#endif /* GUCEF_GEOMETRY_CGEOMETRYGLOBAL_H ? */

#ifndef GUCEF_PHYSICS_CPHYSICSEVENTS_H
#include "gucefPHYSICS_CPhysicsEvents.h"
#define GUCEF_PHYSICS_CPHYSICSEVENTS_H
#endif /* GUCEF_PHYSICS_CPHYSICSEVENTS_H ? */

#ifndef GUCEF_PHYSICS_CBUILTINPHYSICSBACKEND_H
#include "gucefPHYSICS_CBuiltinPhysicsBackend.h"
#define GUCEF_PHYSICS_CBUILTINPHYSICSBACKEND_H
#endif /* GUCEF_PHYSICS_CBUILTINPHYSICSBACKEND_H ? */

#ifndef GUCEF_PHYSICS_PHYSICSBATCHKERNELS_H
#include "gucefPHYSICS_PhysicsBatchKernels.h"
#define GUCEF_PHYSICS_PHYSICSBATCHKERNELS_H
#endif /* GUCEF_PHYSICS_PHYSICSBATCHKERNELS_H ? */

#include "gucefPHYSICS_CPhysicsGlobal.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace PHYSICS {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

static MT::CTAtomic< CPhysicsGlobal* > g_instance;
static MT::CTAtomic< UInt32 > g_creating;

/*-------------------------------------------------------------------------*/

CPhysicsGlobal*
CPhysicsGlobal::Instance( void )
{
    CPhysicsGlobal* instance = g_instance.Load( MT::MEMORDER_ACQUIRE );
    if ( GUCEF_NULL != instance )
        return instance;
    return CreateInstance();
}

/*-------------------------------------------------------------------------*/

CPhysicsGlobal*
CPhysicsGlobal::CreateInstance( void )
{GUCEF_TRACE;

    UInt32 spins = 0;
    for ( ;; )
    {
        CPhysicsGlobal* instance = g_instance.Load( MT::MEMORDER_ACQUIRE );
        if ( GUCEF_NULL != instance )
            return instance;

        UInt32 idle = 0;
        if ( g_creating.CompareExchangeStrong( idle, 1, MT::MEMORDER_ACQ_REL, MT::MEMORDER_ACQUIRE ) )
        {
            instance = g_instance.Load( MT::MEMORDER_ACQUIRE );
            if ( GUCEF_NULL == instance )
            {
                try
                {
                    CORE::CCoreGlobal::Instance();
                    MATH::CMathGlobal::Instance();
                    GEOMETRY::CGeometryGlobal::Instance();

                    // GUCEF_ALLOC_JUSTIFIED: module global singleton managed by CPhysicsGlobal::Instance/Deinstance
                    instance = GUCEF_NEW CPhysicsGlobal();
                    instance->Initialize();
                }
                catch ( ... )
                {
                    // GUCEF_ALLOC_JUSTIFIED: cleanup on failed singleton initialization
                    GUCEF_DELETE instance;
                    g_creating.Store( 0, MT::MEMORDER_RELEASE );
                    throw;
                }
                g_instance.Store( instance, MT::MEMORDER_RELEASE );
            }
            g_creating.Store( 0, MT::MEMORDER_RELEASE );
            return instance;
        }

        if ( ++spins < 1000 )
            MT::AtomicCpuRelax();
        else
            MT::ThreadDelay( 1 );
    }
}

/*-------------------------------------------------------------------------*/

void
CPhysicsGlobal::Deinstance( void )
{GUCEF_TRACE;

    CPhysicsGlobal* instance = g_instance.Exchange( GUCEF_NULL, MT::MEMORDER_ACQ_REL );
    // GUCEF_ALLOC_JUSTIFIED: module global singleton teardown at module unload
    GUCEF_DELETE instance;
}

/*-------------------------------------------------------------------------*/

CPhysicsGlobal::CPhysicsGlobal( void )
    : m_serialExecutor()
    , m_defaultExecutor( &m_serialExecutor )
    , m_stepAccelerator( GUCEF_NULL )
    , m_backendRegistry()
    , m_eventsRegistered( false )
    , m_batchKernelOwner( 0 )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CPhysicsGlobal::~CPhysicsGlobal()
{GUCEF_TRACE;

    m_stepAccelerator.Store( GUCEF_NULL, MT::MEMORDER_RELEASE );
    CPhysicsBatchKernels::UnregisterBuiltInKernels( MATH::CMathGlobal::Instance()->GetBatchDispatcher(), &m_batchKernelOwner );
    m_backendRegistry.UnregisterAll();
    m_defaultExecutor.Store( &m_serialExecutor, MT::MEMORDER_RELEASE );
}

/*-------------------------------------------------------------------------*/

void
CPhysicsGlobal::Initialize( void )
{GUCEF_TRACE;

    CPhysicsEvents::RegisterEvents();
    m_eventsRegistered = true;

    CPhysicsBatchKernels::RegisterBuiltInKernels( MATH::CMathGlobal::Instance()->GetBatchDispatcher(), &m_batchKernelOwner );

    // GUCEF_ALLOC_JUSTIFIED: module-owned built-in physics backend managed by registry shared ptr
    TPhysicsBackendPtr builtin( GUCEF_NEW CBuiltinPhysicsBackend() );
    m_backendRegistry.RegisterBackend( builtin, true );
}

/*-------------------------------------------------------------------------*/

CIPhysicsParallelExecutor&
CPhysicsGlobal::GetDefaultExecutor( void )
{
    CIPhysicsParallelExecutor* executor = m_defaultExecutor.Load( MT::MEMORDER_ACQUIRE );
    if ( GUCEF_NULL != executor )
        return *executor;
    return m_serialExecutor;
}

/*-------------------------------------------------------------------------*/

CIPhysicsParallelExecutor*
CPhysicsGlobal::SetDefaultExecutor( CIPhysicsParallelExecutor* executor )
{GUCEF_TRACE;

    CIPhysicsParallelExecutor* next = ( GUCEF_NULL != executor ) ? executor : &m_serialExecutor;
    return m_defaultExecutor.Exchange( next, MT::MEMORDER_ACQ_REL );
}

/*-------------------------------------------------------------------------*/

bool
CPhysicsGlobal::AreEventsRegistered( void ) const
{
    return m_eventsRegistered;
}

/*-------------------------------------------------------------------------*/

CPhysicsBackendRegistry&
CPhysicsGlobal::GetBackendRegistry( void )
{
    return m_backendRegistry;
}

/*-------------------------------------------------------------------------*/

const CPhysicsBackendRegistry&
CPhysicsGlobal::GetBackendRegistry( void ) const
{
    return m_backendRegistry;
}

/*-------------------------------------------------------------------------*/

CIPhysicsStepAccelerator*
CPhysicsGlobal::GetStepAccelerator( void ) const
{
    return m_stepAccelerator.Load( MT::MEMORDER_ACQUIRE );
}

/*-------------------------------------------------------------------------*/

CIPhysicsStepAccelerator*
CPhysicsGlobal::SetStepAccelerator( CIPhysicsStepAccelerator* accelerator )
{GUCEF_TRACE;

    return m_stepAccelerator.Exchange( accelerator, MT::MEMORDER_ACQ_REL );
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace PHYSICS */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
