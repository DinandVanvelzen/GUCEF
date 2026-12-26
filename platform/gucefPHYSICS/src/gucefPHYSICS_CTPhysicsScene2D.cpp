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

#include "gucefPHYSICS_CTPhysicsScene2D.h"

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
CTPhysicsScene2D< T, TPosition >::CTPhysicsScene2D( void )
    : m_world()
{
}

template < typename T, typename TPosition >
CTPhysicsScene2D< T, TPosition >::~CTPhysicsScene2D()
{
}

template < typename T, typename TPosition >
SPhysicsObjectId
CTPhysicsScene2D< T, TPosition >::AddBody( const TBodyDesc& desc )
{
    return m_world.AddBody( desc );
}

template < typename T, typename TPosition >
bool
CTPhysicsScene2D< T, TPosition >::RemoveBody( const SPhysicsObjectId& id )
{
    return m_world.RemoveBody( id );
}

template < typename T, typename TPosition >
SPhysicsObjectId
CTPhysicsScene2D< T, TPosition >::AddJoint( const TJointDesc& desc )
{
    return m_world.AddJoint( desc );
}

template < typename T, typename TPosition >
UInt32
CTPhysicsScene2D< T, TPosition >::AddAreaEffector( const TAreaEffector& eff )
{
    return m_world.AddAreaEffector( eff );
}

template < typename T, typename TPosition >
void
CTPhysicsScene2D< T, TPosition >::Step( const T& dt )
{
    m_world.Step( dt );
}

template < typename T, typename TPosition >
bool
CTPhysicsScene2D< T, TPosition >::RayCast( const TPosVector2& origin,
                                           const TVector2& dir,
                                           const T& maxDist,
                                           TRayHit& outHit,
                                           UInt64 layerMask ) const
{
    return m_world.RayCast( origin, dir, maxDist, outHit, layerMask );
}

template < typename T, typename TPosition >
void
CTPhysicsScene2D< T, TPosition >::OverlapCircle( const TPosVector2& center,
                                                 const T& radius,
                                                 GUCEF::vector< SPhysicsObjectId >& outBodies,
                                                 UInt64 layerMask ) const
{
    m_world.OverlapCircle( center, radius, outBodies, layerMask );
}

template < typename T, typename TPosition >
UInt64
CTPhysicsScene2D< T, TPosition >::ComputeStateHash( void ) const
{
    return m_world.ComputeStateHash();
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      EXPLICIT INSTANTIATIONS                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

GUCEF_PHYSICS_INSTANTIATE_TEMPLATE_CLASS_PREFIX CTPhysicsScene2D< Float32, Float32 >;
GUCEF_PHYSICS_INSTANTIATE_TEMPLATE_CLASS_PREFIX CTPhysicsScene2D< Float32, Float64 >;
GUCEF_PHYSICS_INSTANTIATE_TEMPLATE_CLASS_PREFIX CTPhysicsScene2D< Float64, Float64 >;
GUCEF_PHYSICS_INSTANTIATE_TEMPLATE_CLASS_PREFIX CTPhysicsScene2D< MATH::TFixed32_32, MATH::TFixed32_32 >;

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace PHYSICS */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
