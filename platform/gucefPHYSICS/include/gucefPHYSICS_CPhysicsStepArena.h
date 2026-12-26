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

#ifndef GUCEF_PHYSICS_CPHYSICSSTEPARENA_H
#define GUCEF_PHYSICS_CPHYSICSSTEPARENA_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CDYNAMICBUFFER_H
#include "CDynamicBuffer.h"
#define GUCEF_CORE_CDYNAMICBUFFER_H
#endif /* GUCEF_CORE_CDYNAMICBUFFER_H ? */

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
 *  Per-participant linear scratch arena reset once per simulation step (design §9).
 *  Backed by CORE::CDynamicBuffer (respects GUCEF switchable memory management; no raw new/malloc).
 *  Allocate() never reallocates the backing buffer so previously returned pointers remain valid
 *  until Reset() or Clear(). Call GrowToHighWaterMark() or EnsureCapacity() between steps.
 */
class GUCEF_PHYSICS_PUBLIC_CPP CPhysicsStepArena
{
    public:

    static const UInt32 DefaultAlignment = 64;

    CPhysicsStepArena( void );
    explicit CPhysicsStepArena( UInt32 initialCapacityBytes );
    ~CPhysicsStepArena();

    /** Ensures at least capacityBytes are reserved without shrinking. Preserves offset when capacity already suffices. */
    bool EnsureCapacity( UInt32 capacityBytes );

    /** Ensures capacity covers the peak requested byte count (including any over-capacity attempts) */
    bool GrowToHighWaterMark( void );

    /** Resets the write cursor to 0 without releasing backing memory (zero allocations) */
    void Reset( void );

    /** Resets cursor, statistics and releases backing memory */
    void Clear( void );

    /**
     *  Allocates sizeBytes aligned to 'alignment' (must be a non-zero power of two).
     *  Returns GUCEF_NULL when sizeBytes == 0, alignment is invalid, or capacity is insufficient.
     */
    void* Allocate( UInt32 sizeBytes, UInt32 alignment = DefaultAlignment );

    UInt32 GetCapacity( void ) const;
    UInt32 GetUsed( void ) const;
    UInt32 GetHighWaterMark( void ) const;
    UInt32 GetRequestedPeak( void ) const;
    UInt32 GetOverflowCount( void ) const;

    private:

    static bool IsPowerOfTwo( UInt32 value );

    CPhysicsStepArena( const CPhysicsStepArena& src );
    CPhysicsStepArena& operator=( const CPhysicsStepArena& src );

    private:

    CORE::CDynamicBuffer m_buffer;
    UInt32 m_offset;
    UInt32 m_highWaterMark;
    UInt32 m_requestedPeak;
    UInt32 m_overflowCount;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace PHYSICS */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_PHYSICS_CPHYSICSSTEPARENA_H ? */
