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

#include "gucefPHYSICS_CTPhysicsScene.h"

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
CTPhysicsScene< T, TPosition >::CTPhysicsScene( void )
    : CORE::CNotifier()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

template < typename T, typename TPosition >
CTPhysicsScene< T, TPosition >::~CTPhysicsScene()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

template < typename T, typename TPosition >
TPhysicsResult
CTPhysicsScene< T, TPosition >::CreateCharacter( const TCharSettings& settings,
                                                 const TPosVector3& initialPos,
                                                 SPhysicsObjectId& outCharId )
{
    (void) settings;
    (void) initialPos;
    outCharId = SPhysicsObjectId::Invalid();
    return PHYSICSRESULT_UNSUPPORTED;
}

/*-------------------------------------------------------------------------*/

template < typename T, typename TPosition >
TPhysicsResult
CTPhysicsScene< T, TPosition >::MoveCharacter( const SPhysicsObjectId& charId,
                                               const TVector3& desiredVelocity,
                                               const T& dt,
                                               TCharMoveResult& outResult )
{
    (void) charId;
    (void) desiredVelocity;
    (void) dt;
    outResult = TCharMoveResult();
    return PHYSICSRESULT_UNSUPPORTED;
}

/*-------------------------------------------------------------------------*/

template < typename T, typename TPosition >
TPhysicsResult
CTPhysicsScene< T, TPosition >::DestroyCharacter( const SPhysicsObjectId& charId )
{
    (void) charId;
    return PHYSICSRESULT_UNSUPPORTED;
}

/*-------------------------------------------------------------------------*/

template < typename T, typename TPosition >
TPhysicsResult
CTPhysicsScene< T, TPosition >::ComputeStateHash( UInt64& outHash ) const
{
    outHash = 0ULL;
    return PHYSICSRESULT_UNSUPPORTED;
}

/*-------------------------------------------------------------------------*/

template < typename T, typename TPosition >
TPhysicsResult
CTPhysicsScene< T, TPosition >::WriteState( CORE::CDynamicBuffer& out ) const
{
    (void) out;
    return PHYSICSRESULT_UNSUPPORTED;
}

/*-------------------------------------------------------------------------*/

template < typename T, typename TPosition >
TPhysicsResult
CTPhysicsScene< T, TPosition >::ReadState( const CORE::CDynamicBuffer& in )
{
    (void) in;
    return PHYSICSRESULT_UNSUPPORTED;
}

/*-------------------------------------------------------------------------*/

template < typename T, typename TPosition >
TPhysicsResult
CTPhysicsScene< T, TPosition >::GetDebugDraw( TDebugDraw& out, UInt32 flags ) const
{
    (void) flags;
    out.Clear();
    return PHYSICSRESULT_UNSUPPORTED;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      EXPLICIT INSTANTIATIONS                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

GUCEF_PHYSICS_INSTANTIATE_TEMPLATE_CLASS_PREFIX CTPhysicsScene< Float32, Float32 >;
GUCEF_PHYSICS_INSTANTIATE_TEMPLATE_CLASS_PREFIX CTPhysicsScene< Float32, Float64 >;
GUCEF_PHYSICS_INSTANTIATE_TEMPLATE_CLASS_PREFIX CTPhysicsScene< Float64, Float64 >;
GUCEF_PHYSICS_INSTANTIATE_TEMPLATE_CLASS_PREFIX CTPhysicsScene< MATH::TFixed32_32, MATH::TFixed32_32 >;

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace PHYSICS */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
