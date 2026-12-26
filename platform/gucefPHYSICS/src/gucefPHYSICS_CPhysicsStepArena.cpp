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

#include <stddef.h>

#include "gucefPHYSICS_CPhysicsStepArena.h"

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

bool
CPhysicsStepArena::IsPowerOfTwo( UInt32 value )
{
    return 0 != value && 0 == ( value & ( value - 1 ) );
}

/*-------------------------------------------------------------------------*/

CPhysicsStepArena::CPhysicsStepArena( void )
    : m_buffer( false )
    , m_offset( 0 )
    , m_highWaterMark( 0 )
    , m_requestedPeak( 0 )
    , m_overflowCount( 0 )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CPhysicsStepArena::CPhysicsStepArena( UInt32 initialCapacityBytes )
    : m_buffer( false )
    , m_offset( 0 )
    , m_highWaterMark( 0 )
    , m_requestedPeak( 0 )
    , m_overflowCount( 0 )
{GUCEF_TRACE;

    if ( initialCapacityBytes > 0 )
        m_buffer.SetBufferSize( initialCapacityBytes, false, true );
}

/*-------------------------------------------------------------------------*/

CPhysicsStepArena::~CPhysicsStepArena()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

bool
CPhysicsStepArena::EnsureCapacity( UInt32 capacityBytes )
{GUCEF_TRACE;

    if ( capacityBytes <= m_buffer.GetBufferSize() )
        return true;
    return m_buffer.SetBufferSize( capacityBytes, false, true );
}

/*-------------------------------------------------------------------------*/

bool
CPhysicsStepArena::GrowToHighWaterMark( void )
{GUCEF_TRACE;

    const UInt32 target = m_requestedPeak > m_highWaterMark ? m_requestedPeak : m_highWaterMark;
    return EnsureCapacity( target );
}

/*-------------------------------------------------------------------------*/

void
CPhysicsStepArena::Reset( void )
{
    m_offset = 0;
}

/*-------------------------------------------------------------------------*/

void
CPhysicsStepArena::Clear( void )
{GUCEF_TRACE;

    m_buffer.Clear( false );
    m_offset = 0;
    m_highWaterMark = 0;
    m_requestedPeak = 0;
    m_overflowCount = 0;
}

/*-------------------------------------------------------------------------*/

void*
CPhysicsStepArena::Allocate( UInt32 sizeBytes, UInt32 alignment )
{
    if ( 0 == sizeBytes || !IsPowerOfTwo( alignment ) )
        return GUCEF_NULL;

    const UInt32 capacity = m_buffer.GetBufferSize();
    const UInt32 alignMask = alignment - 1;

    if ( 0 == capacity )
    {
        /* Track worst-case aligned demand so GrowToHighWaterMark() reserves enough room */
        const UInt32 worstCase = ( sizeBytes <= GUCEF_UINT32MAX - alignMask ) ? ( sizeBytes + alignMask ) : GUCEF_UINT32MAX;
        if ( worstCase > m_requestedPeak )
            m_requestedPeak = worstCase;
        ++m_overflowCount;
        return GUCEF_NULL;
    }

    UInt8* basePtr = static_cast< UInt8* >( m_buffer.GetBufferPtr( 0 ) );
    if ( GUCEF_NULL == basePtr )
    {
        ++m_overflowCount;
        return GUCEF_NULL;
    }

    const size_t baseAddr = reinterpret_cast< size_t >( basePtr );
    const size_t currentAddr = baseAddr + static_cast< size_t >( m_offset );
    const size_t mask = static_cast< size_t >( alignMask );
    const size_t alignedAddr = ( currentAddr + mask ) & ~mask;
    const size_t alignedOffsetSize = alignedAddr - baseAddr;

    if ( alignedOffsetSize > static_cast< size_t >( GUCEF_UINT32MAX ) )
    {
        ++m_overflowCount;
        return GUCEF_NULL;
    }

    const UInt32 alignedOffset = static_cast< UInt32 >( alignedOffsetSize );
    if ( alignedOffset > GUCEF_UINT32MAX - sizeBytes )
    {
        m_requestedPeak = GUCEF_UINT32MAX;
        ++m_overflowCount;
        return GUCEF_NULL;
    }

    const UInt32 neededEnd = alignedOffset + sizeBytes;
    if ( neededEnd > m_requestedPeak )
        m_requestedPeak = neededEnd;

    if ( neededEnd > capacity )
    {
        ++m_overflowCount;
        return GUCEF_NULL;
    }

    m_offset = neededEnd;
    if ( m_offset > m_highWaterMark )
        m_highWaterMark = m_offset;

    return basePtr + alignedOffset;
}

/*-------------------------------------------------------------------------*/

UInt32
CPhysicsStepArena::GetCapacity( void ) const
{
    return m_buffer.GetBufferSize();
}

/*-------------------------------------------------------------------------*/

UInt32
CPhysicsStepArena::GetUsed( void ) const
{
    return m_offset;
}

/*-------------------------------------------------------------------------*/

UInt32
CPhysicsStepArena::GetHighWaterMark( void ) const
{
    return m_highWaterMark;
}

/*-------------------------------------------------------------------------*/

UInt32
CPhysicsStepArena::GetRequestedPeak( void ) const
{
    return m_requestedPeak;
}

/*-------------------------------------------------------------------------*/

UInt32
CPhysicsStepArena::GetOverflowCount( void ) const
{
    return m_overflowCount;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace PHYSICS */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
