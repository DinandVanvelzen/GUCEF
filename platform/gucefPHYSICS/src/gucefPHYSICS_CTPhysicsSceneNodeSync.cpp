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

#ifndef GUCEF_PHYSICS_CTPHYSICSSCENE_H
#include "gucefPHYSICS_CTPhysicsScene.h"
#define GUCEF_PHYSICS_CTPHYSICSSCENE_H
#endif /* GUCEF_PHYSICS_CTPHYSICSSCENE_H ? */

#include "gucefPHYSICS_CTPhysicsSceneNodeSync.h"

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
CTPhysicsSceneNodeSync< T, TPosition >::CTPhysicsSceneNodeSync( void )
    : m_bodyIds()
    , m_nodes()
    , m_scratchTransforms()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

template < typename T, typename TPosition >
CTPhysicsSceneNodeSync< T, TPosition >::CTPhysicsSceneNodeSync( const CTPhysicsSceneNodeSync& src )
    : m_bodyIds( src.m_bodyIds )
    , m_nodes( src.m_nodes )
    , m_scratchTransforms()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

template < typename T, typename TPosition >
CTPhysicsSceneNodeSync< T, TPosition >::~CTPhysicsSceneNodeSync()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

template < typename T, typename TPosition >
CTPhysicsSceneNodeSync< T, TPosition >&
CTPhysicsSceneNodeSync< T, TPosition >::operator=( const CTPhysicsSceneNodeSync& src )
{
    if ( this != &src )
    {
        m_bodyIds = src.m_bodyIds;
        m_nodes = src.m_nodes;
        m_scratchTransforms.clear();
    }
    return *this;
}

/*-------------------------------------------------------------------------*/

template < typename T, typename TPosition >
bool
CTPhysicsSceneNodeSync< T, TPosition >::RegisterBinding( const SPhysicsObjectId& bodyId, TSpace* node )
{
    if ( !bodyId.IsValid() || GUCEF_NULL == node )
        return false;
    for ( size_t i = 0; i < m_bodyIds.size(); ++i )
    {
        if ( m_bodyIds[ i ] == bodyId )
        {
            m_nodes[ i ] = node;
            return true;
        }
    }
    m_bodyIds.push_back( bodyId );
    m_nodes.push_back( node );
    return true;
}

/*-------------------------------------------------------------------------*/

template < typename T, typename TPosition >
bool
CTPhysicsSceneNodeSync< T, TPosition >::UnregisterBinding( const SPhysicsObjectId& bodyId )
{
    for ( size_t i = 0; i < m_bodyIds.size(); ++i )
    {
        if ( m_bodyIds[ i ] == bodyId )
        {
            m_bodyIds.erase( m_bodyIds.begin() + static_cast< ptrdiff_t >( i ) );
            m_nodes.erase( m_nodes.begin() + static_cast< ptrdiff_t >( i ) );
            return true;
        }
    }
    return false;
}

/*-------------------------------------------------------------------------*/

template < typename T, typename TPosition >
void
CTPhysicsSceneNodeSync< T, TPosition >::Clear( void )
{
    m_bodyIds.clear();
    m_nodes.clear();
    m_scratchTransforms.clear();
}

/*-------------------------------------------------------------------------*/

template < typename T, typename TPosition >
UInt32
CTPhysicsSceneNodeSync< T, TPosition >::SyncOut( const TScene& scene )
{
    const UInt32 count = static_cast< UInt32 >( m_bodyIds.size() );
    if ( 0U == count )
        return 0U;

    m_scratchTransforms.resize( count );
    const UInt32 copied = scene.GetTransforms( &m_bodyIds[ 0 ], count, &m_scratchTransforms[ 0 ] );
    UInt32 synced = 0U;
    for ( UInt32 i = 0U; i < copied && i < count; ++i )
    {
        TSpace* node = m_nodes[ i ];
        if ( GUCEF_NULL == node )
            continue;
        const TTransform& xf = m_scratchTransforms[ i ];
        typename TSpace::TTransform nodeXf;
        nodeXf.position = xf.position;
        nodeXf.rotation = MATH::CTQuaternion< TPosition >::FromXYZW(
            static_cast< TPosition >( xf.rotation.x ),
            static_cast< TPosition >( xf.rotation.y ),
            static_cast< TPosition >( xf.rotation.z ),
            static_cast< TPosition >( xf.rotation.w ) );
        nodeXf.scale = MATH::CTVector3D< TPosition >(
            static_cast< TPosition >( xf.scale.x ),
            static_cast< TPosition >( xf.scale.y ),
            static_cast< TPosition >( xf.scale.z ) );
        node->SetLocalTransform( nodeXf );
        ++synced;
    }
    return synced;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      EXPLICIT INSTANTIATIONS                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

GUCEF_PHYSICS_INSTANTIATE_TEMPLATE_CLASS_PREFIX CTPhysicsSceneNodeSync< Float32, Float32 >;
GUCEF_PHYSICS_INSTANTIATE_TEMPLATE_CLASS_PREFIX CTPhysicsSceneNodeSync< Float32, Float64 >;
GUCEF_PHYSICS_INSTANTIATE_TEMPLATE_CLASS_PREFIX CTPhysicsSceneNodeSync< Float64, Float64 >;
GUCEF_PHYSICS_INSTANTIATE_TEMPLATE_CLASS_PREFIX CTPhysicsSceneNodeSync< MATH::TFixed32_32, MATH::TFixed32_32 >;

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace PHYSICS */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
