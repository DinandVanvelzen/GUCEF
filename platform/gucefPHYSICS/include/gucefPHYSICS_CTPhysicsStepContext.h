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

#ifndef GUCEF_PHYSICS_CTPHYSICSSTEPCONTEXT_H
#define GUCEF_PHYSICS_CTPHYSICSSTEPCONTEXT_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_MATH_FIXEDPOINT_H
#include "gucefMATH_fixedpoint.h"
#define GUCEF_MATH_FIXEDPOINT_H
#endif /* GUCEF_MATH_FIXEDPOINT_H ? */

#ifndef GUCEF_PHYSICS_CPHYSICSSTEPARENA_H
#include "gucefPHYSICS_CPhysicsStepArena.h"
#define GUCEF_PHYSICS_CPHYSICSSTEPARENA_H
#endif /* GUCEF_PHYSICS_CPHYSICSSTEPARENA_H ? */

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
 *  Per-step scratch context owning one CPhysicsStepArena per executor participant
 *  (design §4.4, §8.2, §9). Steady-state steps only call ResetArenas() (zero allocations).
 */
template < typename T, typename TPosition = T >
class GUCEF_PHYSICS_TEMPLATE_PUBLIC CTPhysicsStepContext
{
    public:

    typedef T TValue;
    typedef TPosition TPositionValue;

    CTPhysicsStepContext( void );
    ~CTPhysicsStepContext();

    /** Ensures at least participantCount arenas exist without shrinking existing ones */
    void EnsureParticipants( UInt32 participantCount, UInt32 initialArenaBytes = 0 );

    /** Resets all participant arenas to offset 0 (zero allocations) */
    void ResetArenas( void );

    /** Grows any arena whose requested peak exceeded its capacity (call between steps) */
    void GrowArenasToHighWaterMark( void );

    UInt32 GetParticipantCount( void ) const { return static_cast< UInt32 >( m_arenas.size() ); }
    CPhysicsStepArena& GetArena( UInt32 participantIndex );
    const CPhysicsStepArena& GetArena( UInt32 participantIndex ) const;

    /** Sum of capacities across all participant arenas (for steady-state zero-alloc tests) */
    UInt64 GetTotalArenaCapacity( void ) const;

    T m_dt;
    T m_subStepDt;
    UInt32 m_subStepCount;

    private:

    CTPhysicsStepContext( const CTPhysicsStepContext& src );
    CTPhysicsStepContext& operator=( const CTPhysicsStepContext& src );

    GUCEF::vector< CPhysicsStepArena* > m_arenas;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      EXPORTED INSTANTIATIONS                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifdef GUCEF_PHYSICS_EXTERN_TEMPLATES_ENABLED
GUCEF_PHYSICS_EXTERN_TEMPLATE_CLASS_PREFIX CTPhysicsStepContext< Float32, Float32 >;
GUCEF_PHYSICS_EXTERN_TEMPLATE_CLASS_PREFIX CTPhysicsStepContext< Float32, Float64 >;
GUCEF_PHYSICS_EXTERN_TEMPLATE_CLASS_PREFIX CTPhysicsStepContext< Float64, Float64 >;
GUCEF_PHYSICS_EXTERN_TEMPLATE_CLASS_PREFIX CTPhysicsStepContext< MATH::TFixed32_32, MATH::TFixed32_32 >;
#endif /* GUCEF_PHYSICS_EXTERN_TEMPLATES_ENABLED ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace PHYSICS */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_PHYSICS_CTPHYSICSSTEPCONTEXT_H ? */
