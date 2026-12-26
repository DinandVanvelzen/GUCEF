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

#ifndef GUCEF_PHYSICS_CPHYSICSSTATEHASHER_H
#include "gucefPHYSICS_CPhysicsStateHasher.h"
#define GUCEF_PHYSICS_CPHYSICSSTATEHASHER_H
#endif /* GUCEF_PHYSICS_CPHYSICSSTATEHASHER_H ? */

#include "gucefPHYSICS_CTPhysicsGeometryCollection.h"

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

template < typename T >
CTPhysicsGeometryCollection< T >::CTPhysicsGeometryCollection( void )
    : m_density( TKind::FromFloat64( 1000.0 ) )
    , m_chunks()
{
}

template < typename T >
CTPhysicsGeometryCollection< T >::~CTPhysicsGeometryCollection()
{
}

template < typename T >
void
CTPhysicsGeometryCollection< T >::Clear( void )
{
    m_chunks.clear();
}

template < typename T >
void
CTPhysicsGeometryCollection< T >::SetDensity( const T& density )
{
    if ( density > TMathTraits::Zero() )
        m_density = density;
}

template < typename T >
UInt32
CTPhysicsGeometryCollection< T >::AddChunk( const TChunk& chunk )
{
    const UInt32 idx = static_cast< UInt32 >( m_chunks.size() );
    TChunk copy = chunk;
    copy.m_chunkIndex = idx;
    if ( copy.m_shape.GetPointerAlways() != GUCEF_NULL && copy.m_restMassProperties.m_mass <= TMathTraits::Zero() )
    {
        copy.m_restMassProperties = copy.m_shape->GetUnitMassProperties().ScaledByDensity( m_density );
        if ( copy.m_volume <= TMathTraits::Zero() )
            copy.m_volume = copy.m_shape->GetUnitMassProperties().m_mass;
    }
    m_chunks.push_back( copy );
    return idx;
}

template < typename T >
bool
CTPhysicsGeometryCollection< T >::SetParentChild( UInt32 parentIdx, UInt32 childIdx )
{
    if ( parentIdx >= m_chunks.size() || childIdx >= m_chunks.size() || parentIdx == childIdx )
        return false;
    m_chunks[ parentIdx ].m_isLeaf = false;
    m_chunks[ parentIdx ].m_childIndices.push_back( childIdx );
    m_chunks[ childIdx ].m_parentIndex = static_cast< Int32 >( parentIdx );
    return true;
}

template < typename T >
const typename CTPhysicsGeometryCollection< T >::TChunk&
CTPhysicsGeometryCollection< T >::GetChunk( UInt32 idx ) const
{
    return m_chunks[ idx ];
}

template < typename T >
void
CTPhysicsGeometryCollection< T >::CollectLeafChunkIndices( GUCEF::vector< UInt32 >& outLeaves ) const
{
    outLeaves.clear();
    for ( size_t i = 0; i < m_chunks.size(); ++i )
    {
        if ( m_chunks[ i ].m_isLeaf )
            outLeaves.push_back( static_cast< UInt32 >( i ) );
    }
}

template < typename T >
T
CTPhysicsGeometryCollection< T >::ComputeTotalRestVolume( void ) const
{
    T sum = TMathTraits::Zero();
    for ( size_t i = 0; i < m_chunks.size(); ++i )
    {
        if ( m_chunks[ i ].m_isLeaf )
            sum += m_chunks[ i ].m_volume;
    }
    return sum;
}

template < typename T >
T
CTPhysicsGeometryCollection< T >::ComputeTotalRestMass( void ) const
{
    T sum = TMathTraits::Zero();
    for ( size_t i = 0; i < m_chunks.size(); ++i )
    {
        if ( m_chunks[ i ].m_isLeaf )
            sum += m_chunks[ i ].m_restMassProperties.m_mass;
    }
    return sum;
}

template < typename T >
UInt64
CTPhysicsGeometryCollection< T >::ComputeHash( void ) const
{
    CPhysicsStateHasher hasher;
    hasher.UpdateScalar( m_density );
    hasher.UpdateUInt32( static_cast< UInt32 >( m_chunks.size() ) );
    for ( size_t i = 0; i < m_chunks.size(); ++i )
    {
        const TChunk& ch = m_chunks[ i ];
        hasher.UpdateUInt32( ch.m_chunkIndex );
        hasher.UpdateInt32( ch.m_parentIndex );
        hasher.UpdateBool( ch.m_isLeaf );
        hasher.UpdateScalar( ch.m_volume );
        hasher.UpdateScalar( ch.m_restLocalTransform.position.x );
        hasher.UpdateScalar( ch.m_restLocalTransform.position.y );
        hasher.UpdateScalar( ch.m_restLocalTransform.position.z );
        hasher.UpdateScalar( ch.m_restMassProperties.m_mass );
        hasher.UpdateUInt32( static_cast< UInt32 >( ch.m_faceMeta.size() ) );
    }
    return hasher.GetHash();
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      EXPLICIT INSTANTIATIONS                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

GUCEF_PHYSICS_INSTANTIATE_TEMPLATE_CLASS( CTPhysicsGeometryCollection< Float32 > )
GUCEF_PHYSICS_INSTANTIATE_TEMPLATE_CLASS( CTPhysicsGeometryCollection< Float64 > )
GUCEF_PHYSICS_INSTANTIATE_TEMPLATE_CLASS( CTPhysicsGeometryCollection< MATH::TFixed32_32 > )

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace PHYSICS */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
