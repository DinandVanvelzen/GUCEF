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

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_MT_CTATOMIC_H
#include "gucefMT_CTAtomic.h"
#define GUCEF_MT_CTATOMIC_H
#endif /* GUCEF_MT_CTATOMIC_H ? */

#include "computebridgePHYSICS_CComputeCpuPhysicsExecutor.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace COMPUTEBRIDGEPHYSICS {

/*-------------------------------------------------------------------------//
//                                                                         //
//      INTERNAL ADAPTER BODY                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

/** Bridges PHYSICS::CIPhysicsParallelExecutor::CBody to COMPUTE::CCpuParallelFor::CBody */
class CPhysicsParallelForBodyAdapter : public COMPUTE::CCpuParallelFor::CBody
{
    public:

    CPhysicsParallelForBodyAdapter( PHYSICS::CIPhysicsParallelExecutor::CBody& body, UInt32 maxParticipants )
        : m_body( body )
        , m_maxParticipants( maxParticipants > 0U ? ( maxParticipants > 64U ? 64U : maxParticipants ) : 1U )
        , m_busyMask( 0ULL )
    {
    }

    virtual ~CPhysicsParallelForBodyAdapter() GUCEF_VIRTUAL_OVERRIDE {}

    virtual void ExecuteChunk( UInt32 chunkIndex, void*, UInt32 ) GUCEF_VIRTUAL_OVERRIDE
    {
        const UInt32 slot = AcquireParticipantSlot();
        m_body.ExecuteChunk( chunkIndex, slot );
        ReleaseParticipantSlot( slot );
    }

    private:

    UInt32 AcquireParticipantSlot( void )
    {
        for ( ;; )
        {
            UInt64 mask = m_busyMask.Load( MT::MEMORDER_ACQUIRE );
            for ( UInt32 i = 0; i < m_maxParticipants; ++i )
            {
                const UInt64 bit = ( static_cast< UInt64 >( 1ULL ) << i );
                if ( 0ULL == ( mask & bit ) )
                {
                    if ( m_busyMask.CompareExchangeStrong( mask, mask | bit, MT::MEMORDER_ACQ_REL, MT::MEMORDER_ACQUIRE ) )
                        return i;
                    break;
                }
            }
            /* Should never stall when m_maxParticipants >= concurrent threads; fallback safely */
            if ( m_maxParticipants == 1U )
                return 0U;
            MT::AtomicCpuRelax();
        }
    }

    void ReleaseParticipantSlot( UInt32 slot )
    {
        const UInt64 clearBit = ~( static_cast< UInt64 >( 1ULL ) << slot );
        for ( ;; )
        {
            UInt64 mask = m_busyMask.Load( MT::MEMORDER_ACQUIRE );
            if ( m_busyMask.CompareExchangeStrong( mask, mask & clearBit, MT::MEMORDER_ACQ_REL, MT::MEMORDER_ACQUIRE ) )
                return;
        }
    }

    PHYSICS::CIPhysicsParallelExecutor::CBody& m_body;
    UInt32 m_maxParticipants;
    MT::CTAtomic< UInt64 > m_busyMask;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CComputeCpuPhysicsExecutor::CComputeCpuPhysicsExecutor( const COMPUTE::TCpuParallelForPtr& parallelFor )
    : m_parallelFor( parallelFor )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CComputeCpuPhysicsExecutor::~CComputeCpuPhysicsExecutor()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

PHYSICS::TPhysicsResult
CComputeCpuPhysicsExecutor::Run( CBody& body, UInt32 chunkCount )
{GUCEF_TRACE;

    if ( 0U == chunkCount )
        return PHYSICS::PHYSICSRESULT_SUCCESS;

    if ( m_parallelFor.IsNULL() )
    {
        for ( UInt32 i = 0; i < chunkCount; ++i )
            body.ExecuteChunk( i, 0U );
        return PHYSICS::PHYSICSRESULT_SUCCESS;
    }

    const UInt32 maxParticipants = GetMaxParticipantCount();
    CPhysicsParallelForBodyAdapter adapter( body, maxParticipants );
    const COMPUTE::TComputeResult res = m_parallelFor->Run( adapter, chunkCount, 0U, COMPUTE::EXECUTIONPOLICY_DEFAULT );
    if ( COMPUTE::COMPUTERESULT_SUCCESS == res )
        return PHYSICS::PHYSICSRESULT_SUCCESS;
    if ( COMPUTE::COMPUTERESULT_OUT_OF_HOST_MEMORY == res )
        return PHYSICS::PHYSICSRESULT_OUT_OF_MEMORY;
    return PHYSICS::PHYSICSRESULT_BACKEND_ERROR;
}

/*-------------------------------------------------------------------------*/

UInt32
CComputeCpuPhysicsExecutor::GetMaxParticipantCount( void ) const
{
    if ( m_parallelFor.IsNULL() )
        return 1U;
    const UInt32 count = m_parallelFor->GetWorkerCount() + 1U;
    return ( count > 64U ) ? 64U : count;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace COMPUTEBRIDGEPHYSICS */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
