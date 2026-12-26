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

#include "gucefPHYSICS_CTPhysicsStepContext.h"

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

template < typename T, typename TPosition >
CTPhysicsStepContext< T, TPosition >::CTPhysicsStepContext( void )
    : m_dt( MATH::CTNumericTraits< T >::Zero() )
    , m_subStepDt( MATH::CTNumericTraits< T >::Zero() )
    , m_subStepCount( 0 )
    , m_arenas()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

template < typename T, typename TPosition >
CTPhysicsStepContext< T, TPosition >::~CTPhysicsStepContext()
{GUCEF_TRACE;

    for ( size_t i = 0; i < m_arenas.size(); ++i )
    {
        // GUCEF_ALLOC_JUSTIFIED: destructor freeing owned non-copyable CPhysicsStepArena instances
        GUCEF_DELETE m_arenas[ i ];
        m_arenas[ i ] = GUCEF_NULL;
    }
    m_arenas.clear();
}

/*-------------------------------------------------------------------------*/

template < typename T, typename TPosition >
void
CTPhysicsStepContext< T, TPosition >::EnsureParticipants( UInt32 participantCount, UInt32 initialArenaBytes )
{GUCEF_TRACE;

    if ( participantCount < 1 )
        participantCount = 1;

    while ( static_cast< UInt32 >( m_arenas.size() ) < participantCount )
    {
        // GUCEF_ALLOC_JUSTIFIED: owns non-copyable per-participant CPhysicsStepArena instances freed in destructor
        CPhysicsStepArena* arena = GUCEF_NEW CPhysicsStepArena( initialArenaBytes );
        m_arenas.push_back( arena );
    }
}

/*-------------------------------------------------------------------------*/

template < typename T, typename TPosition >
void
CTPhysicsStepContext< T, TPosition >::ResetArenas( void )
{GUCEF_TRACE;

    for ( size_t i = 0; i < m_arenas.size(); ++i )
        m_arenas[ i ]->Reset();
}

/*-------------------------------------------------------------------------*/

template < typename T, typename TPosition >
void
CTPhysicsStepContext< T, TPosition >::GrowArenasToHighWaterMark( void )
{GUCEF_TRACE;

    for ( size_t i = 0; i < m_arenas.size(); ++i )
        m_arenas[ i ]->GrowToHighWaterMark();
}

/*-------------------------------------------------------------------------*/

template < typename T, typename TPosition >
CPhysicsStepArena&
CTPhysicsStepContext< T, TPosition >::GetArena( UInt32 participantIndex )
{
    GUCEF_PHYSICS_ASSERT( participantIndex < static_cast< UInt32 >( m_arenas.size() ) );
    return *m_arenas[ participantIndex ];
}

/*-------------------------------------------------------------------------*/

template < typename T, typename TPosition >
const CPhysicsStepArena&
CTPhysicsStepContext< T, TPosition >::GetArena( UInt32 participantIndex ) const
{
    GUCEF_PHYSICS_ASSERT( participantIndex < static_cast< UInt32 >( m_arenas.size() ) );
    return *m_arenas[ participantIndex ];
}

/*-------------------------------------------------------------------------*/

template < typename T, typename TPosition >
UInt64
CTPhysicsStepContext< T, TPosition >::GetTotalArenaCapacity( void ) const
{
    UInt64 total = 0;
    for ( size_t i = 0; i < m_arenas.size(); ++i )
        total += static_cast< UInt64 >( m_arenas[ i ]->GetCapacity() );
    return total;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      EXPLICIT INSTANTIATIONS                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

GUCEF_PHYSICS_INSTANTIATE_TEMPLATE_CLASS_PREFIX CTPhysicsStepContext< Float32, Float32 >;
GUCEF_PHYSICS_INSTANTIATE_TEMPLATE_CLASS_PREFIX CTPhysicsStepContext< Float32, Float64 >;
GUCEF_PHYSICS_INSTANTIATE_TEMPLATE_CLASS_PREFIX CTPhysicsStepContext< Float64, Float64 >;
GUCEF_PHYSICS_INSTANTIATE_TEMPLATE_CLASS_PREFIX CTPhysicsStepContext< MATH::TFixed32_32, MATH::TFixed32_32 >;

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace PHYSICS */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
