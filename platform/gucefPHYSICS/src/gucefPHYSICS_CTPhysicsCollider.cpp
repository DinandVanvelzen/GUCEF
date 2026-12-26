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

#include "gucefPHYSICS_CTPhysicsCollider.h"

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
CTPhysicsCollider< T >::CTPhysicsCollider( void )
    : m_colliderId( SPhysicsObjectId::Invalid() )
    , m_bodyId( SPhysicsObjectId::Invalid() )
    , m_shape()
    , m_localTransform()
    , m_material()
    , m_filter( SPhysicsCollisionFilter::Default() )
    , m_flags( PHYSICSCOLLIDER_NONE )
    , m_userId( 0 )
    , m_broadphaseProxyKey( GUCEF_UINT32MAX )
    , m_active( false )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

template < typename T >
CTPhysicsCollider< T >::CTPhysicsCollider( const CTPhysicsCollider& src )
    : m_colliderId( src.m_colliderId )
    , m_bodyId( src.m_bodyId )
    , m_shape( src.m_shape )
    , m_localTransform( src.m_localTransform )
    , m_material( src.m_material )
    , m_filter( src.m_filter )
    , m_flags( src.m_flags )
    , m_userId( src.m_userId )
    , m_broadphaseProxyKey( src.m_broadphaseProxyKey )
    , m_active( src.m_active )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

template < typename T >
CTPhysicsCollider< T >::~CTPhysicsCollider()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

template < typename T >
CTPhysicsCollider< T >&
CTPhysicsCollider< T >::operator=( const CTPhysicsCollider& src )
{GUCEF_TRACE;

    if ( this != &src )
    {
        m_colliderId = src.m_colliderId;
        m_bodyId = src.m_bodyId;
        m_shape = src.m_shape;
        m_localTransform = src.m_localTransform;
        m_material = src.m_material;
        m_filter = src.m_filter;
        m_flags = src.m_flags;
        m_userId = src.m_userId;
        m_broadphaseProxyKey = src.m_broadphaseProxyKey;
        m_active = src.m_active;
    }
    return *this;
}

/*-------------------------------------------------------------------------*/

template < typename T >
void
CTPhysicsCollider< T >::Reset( void )
{GUCEF_TRACE;

    m_colliderId = SPhysicsObjectId::Invalid();
    m_bodyId = SPhysicsObjectId::Invalid();
    m_shape.Unlink();
    m_localTransform = TTransform3::Identity();
    m_material.ResetToDefaults();
    m_filter = SPhysicsCollisionFilter::Default();
    m_flags = PHYSICSCOLLIDER_NONE;
    m_userId = 0;
    m_broadphaseProxyKey = GUCEF_UINT32MAX;
    m_active = false;
}

/*-------------------------------------------------------------------------*/

template < typename T >
void
CTPhysicsCollider< T >::InitFromDesc( const SPhysicsObjectId& colliderId,
                                      const SPhysicsObjectId& bodyId,
                                      const CTPhysicsColliderDesc< T >& desc )
{GUCEF_TRACE;

    m_colliderId = colliderId;
    m_bodyId = bodyId;
    m_shape = desc.m_shape;
    m_localTransform = desc.m_localTransform;
    m_material = desc.m_material;
    m_filter = desc.m_filter;
    m_flags = desc.m_flags;
    m_userId = desc.m_userId;
    m_active = true;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      EXPLICIT INSTANTIATIONS                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

GUCEF_PHYSICS_INSTANTIATE_TEMPLATE_CLASS( CTPhysicsCollider< Float32 > )
GUCEF_PHYSICS_INSTANTIATE_TEMPLATE_CLASS( CTPhysicsCollider< Float64 > )
GUCEF_PHYSICS_INSTANTIATE_TEMPLATE_CLASS( CTPhysicsCollider< MATH::TFixed32_32 > )

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace PHYSICS */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
